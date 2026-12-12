// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601_floor_thermostat_006, electric floor thermostat with
// internal and external sensors, TS0601 _TZE204_6a4vxfnv / _TZE204_0hhou4yj
// (ELECTSMART EST-120Z / EST-D100Z). z2m v26.125.0 moved 6a4vxfnv here from
// TS0601_floor_thermostat; the generated copy of that old def decoded this
// hardware wrongly (calibration /100, child_lock on the eco DP, probe
// temperature as local_temperature).
// DPs: 1 system_mode (Bool heat/off), 2 preset tv02Preset (auto, manual,
// holiday), 16 setpoint /10, 24 internal sensor /10, 27 calibration raw,
// 36 running_state, 39 child_lock, 40 eco_mode, 43 sensor IN/AL/OU, 102
// external sensor /10, 103 deadzone /10. local_temperature follows the
// active sensor: DP24 feeds it unless sensor = OU, DP102 only when it is OU;
// the sensor is cached per device in DeviceRuntimeState::scratch[0] (before
// any DP43 report since boot, the hub's persisted `sensor`; with neither it
// is taken as IN, as upstream does with unset state).
// The weekly schedule DPs 110 (Monday) .. 105 (Saturday) and 101 (Sunday) are
// thermostatScheduleDayMultiDP (tuya.ts:23202-23208, day byte 0): four
// transitions per day, written whole (raw_write.hpp).
// A DP43 report republishes local_temperature from the active sensor's last
// reading (z2m tuya.ts:23172-23182 `publish?.({local_temperature})`): the two
// readings are kept beside the sensor in scratch (kept since boot only; z2m
// keeps them in meta.state across a restart).
// Time base 1970.
// z2m-source: tuya.ts #TS0601_floor_thermostat_006.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {

constexpr std::size_t  kSensorSlot = 0;   // DeviceRuntimeState::scratch index
// Last readings in tenths of a degree: scratch[kSeenSlot] bit 0 = internal kept, bit 1 = external kept;
// [kIntSlot, +1] and [kExtSlot, +1] hold the int16 (little endian).
constexpr std::size_t  kSeenSlot = 1, kIntSlot = 2, kExtSlot = 4;
constexpr std::uint8_t kSeenInternal = 1, kSeenExternal = 2;
// scratch holds DP43's wire value + 1 (0 = not reported since boot); until
// then the host's persisted `sensor` decides, as z2m's meta.state does across
// a restart (security review 2026-11-03 F-04).
constexpr std::uint8_t kSensorOu   = 2;
constexpr const char*  kSensorLabels[] = { "IN", "AL", "OU" };   // wire order

// Neither reported nor kept: IN, as upstream with an unset sensor. Not
// cached, so a value the host restores after this frame still counts.
bool sensor_is_ou(RuntimeContext& ctx) {
    auto* st = ctx.device_state();
    const int s = st && st->scratch[kSensorSlot] ? st->scratch[kSensorSlot] - 1
                                                 : ctx.state_index("sensor", kSensorLabels, 3);
    if (st && s >= 0) st->scratch[kSensorSlot] = static_cast<std::uint8_t>(s + 1);
    return s == kSensorOu;
}

void keep_reading(RuntimeContext& ctx, std::size_t slot, std::uint8_t seen_bit, std::int32_t tenths) {
    auto* st = ctx.device_state();
    if (!st) return;
    const auto v = static_cast<std::uint16_t>(static_cast<std::int16_t>(tenths));
    st->scratch[slot] = static_cast<std::uint8_t>(v & 0xFF);
    st->scratch[slot + 1] = static_cast<std::uint8_t>(v >> 8);
    st->scratch[kSeenSlot] = static_cast<std::uint8_t>(st->scratch[kSeenSlot] | seen_bit);
}

// The last reading of the sensor in control; false before the first one since boot.
bool kept_reading(RuntimeContext& ctx, bool external, float& out) {
    auto* st = ctx.device_state();
    if (!st || !(st->scratch[kSeenSlot] & (external ? kSeenExternal : kSeenInternal))) return false;
    const std::size_t slot = external ? kExtSlot : kIntSlot;
    out = static_cast<float>(static_cast<std::int16_t>(st->scratch[slot] | (st->scratch[slot + 1] << 8))) / 10.0f;
    return true;
}

void put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f;
    out.put(key, v);
}

// DP24 internal sensor: internal_temperature, and local_temperature unless
// the external sensor (OU) is in control.
bool expand_internal(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    const float t = static_cast<float>(raw.i) / 10.0f;
    keep_reading(ctx, kIntSlot, kSeenInternal, static_cast<std::int32_t>(raw.i));
    put_float(out, "internal_temperature", t);
    if (!sensor_is_ou(ctx)) put_float(out, "local_temperature", t);
    return true;
}

// DP102 external sensor: external_temperature_input, and local_temperature
// when the external sensor is in control.
bool expand_external(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    const float t = static_cast<float>(raw.i) / 10.0f;
    keep_reading(ctx, kExtSlot, kSeenExternal, static_cast<std::int32_t>(raw.i));
    put_float(out, "external_temperature_input", t);
    if (sensor_is_ou(ctx)) put_float(out, "local_temperature", t);
    return true;
}

static constexpr const auto& kSensor = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f342a18bc2fc;

// DP43 sensor: publishes the label and caches the wire value + 1.
bool expand_sensor(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Uint || raw.u > kSensorOu) return false;
    if (auto* st = ctx.device_state()) st->scratch[kSensorSlot] = static_cast<std::uint8_t>(raw.u + 1);
    Value v{}; v.type = ValueType::StringRef; v.str = kSensor[raw.u].label;
    out.put(e.out_key, v);
    float active = 0.0f;
    if (kept_reading(ctx, raw.u == kSensorOu, active)) put_float(out, "local_temperature", active);
    return true;
}

static constexpr const auto& kSystemMode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b965c9594bf1;
constexpr ::zhc::tuya::TuyaEnumEntry kPreset[] = { {0, "auto"}, {1, "manual"}, {2, "holiday"}, {3, "holiday"} };
static constexpr const auto& kRunning = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, kSystemMode, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
        ::zhc::tuya::dp::enum_lookup(2, "preset", kPreset, 4),
        ::zhc::tuya::dp::numeric(16, "current_heating_setpoint", 10),
        { 24, "internal_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0, 0.0f, &expand_internal, nullptr },
        ::zhc::tuya::dp::numeric(27, "local_temperature_calibration", 1),
        ::zhc::tuya::dp::enum_lookup(36, "running_state", kRunning, 2),
        ::zhc::tuya::dp::binary(39, "child_lock"),
        ::zhc::tuya::dp::binary(40, "eco_mode"),
        { 43, "sensor", ::zhc::TuyaDpType::Enum, 1, kSensor, 3, 0, 0.0f, &expand_sensor, nullptr },
        { 102, "external_temperature_input", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0, 0.0f, &expand_external, nullptr },
        ::zhc::tuya::dp::numeric(103, "deadzone_temperature", 10),
        ::zhc::tuya::dp::schedule_day(110, "schedule_monday", 4, 0),
        ::zhc::tuya::dp::schedule_day(109, "schedule_tuesday", 4, 0),
        ::zhc::tuya::dp::schedule_day(108, "schedule_wednesday", 4, 0),
        ::zhc::tuya::dp::schedule_day(107, "schedule_thursday", 4, 0),
        ::zhc::tuya::dp::schedule_day(106, "schedule_friday", 4, 0),
        ::zhc::tuya::dp::schedule_day(105, "schedule_saturday", 4, 0),
        ::zhc::tuya::dp::schedule_day(101, "schedule_sunday", 4, 0),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;

constexpr const char* kSystemModeOpts[] = { "off", "heat" };
constexpr const char* kPresetOpts[] = { "manual", "auto" };
constexpr const char* kRunningOpts[] = { "idle", "heat" };
constexpr const char* kSensorOpts[] = { "IN", "OU", "AL" };
constexpr Expose kExp[] = {
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSystemModeOpts, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPresetOpts, 2},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kRunningOpts, 2},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature of the active control sensor", nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, -90, 90, 1, 1},
    {"internal_temperature", ExposeType::Numeric, Access::State, "°C", "Temperature reported by the internal sensor", nullptr, 0},
    {"external_temperature_input", ExposeType::Numeric, Access::State, "°C", "Temperature reported by the external floor sensor", nullptr, 0},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr,
     "IN: internal sensor; OU: external sensor; AL: internal control with external floor limit", kSensorOpts, 3},
    {"eco_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"deadzone_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Heating hysteresis", nullptr, 0, ExposeCategory::Config, 5, 50, 5, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE204_6a4vxfnv", "_TZE204_0hhou4yj" };
constexpr WhiteLabel kWhiteLabels[] = { {"ELECTSMART", "EST-120Z"}, {"ELECTSMART", "EST-D100Z"} };
}  // namespace

extern const PreparedDefinition kDef_TS0601_floor_thermostat_006{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="TS0601_floor_thermostat_006",.vendor="Tuya",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_time_start=1 };

}  // namespace zhc::devices::tuya

// TS0601_floor_thermostat_jrtvxwvy, floor heating thermostat, TS0601
// _TZE204_jrtvxwvy (z2m v26.139.0): DP1 system_mode (Bool heat/off), DP2
// preset {manual 0, program 1}, DP3 running_state {idle 0, heat 1}, DP16
// setpoint /10, DP24 local_temperature /10, DP27 calibration raw, DP40
// child_lock, DP43 sensor {internal 0, external 1, both 2}.
// tuyaBase({dp, timeStart 2000}); configure = magic packet. Flat exposes.
// z2m-source: tuya.ts #TS0601_floor_thermostat_jrtvxwvy.
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kJPreset = ::zhc::shared_tables::kTbl_TuyaEnumEntry_974c1cb01525;
static constexpr const auto& kJRunning = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427;
static constexpr const auto& kJSensor = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;
struct cfg_j {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, kSystemMode, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
        ::zhc::tuya::dp::enum_lookup(2, "preset", kJPreset, 2),
        ::zhc::tuya::dp::enum_lookup(3, "running_state", kJRunning, 2),
        ::zhc::tuya::dp::numeric(16, "current_heating_setpoint", 10),
        ::zhc::tuya::dp::numeric(24, "local_temperature", 10),
        ::zhc::tuya::dp::numeric(27, "local_temperature_calibration", 1),
        ::zhc::tuya::dp::binary(40, "child_lock"),
        ::zhc::tuya::dp::enum_lookup(43, "sensor", kJSensor, 3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FXJ = ::zhc::tuya::factory::TuyaRw<cfg_j>;
constexpr const char* kJPresetOpts[] = { "manual", "program" };
constexpr const char* kJSensorOpts[] = { "internal", "external", "both" };
constexpr Expose kExpJ[] = {
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSystemModeOpts, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kJPresetOpts, 2},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kRunningOpts, 2},
    // 5 to 45 °C in 0.5 steps; the integer step field cannot carry 0.5.
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 450, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::Config, -9, 9, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Temperature sensor used for control", kJSensorOpts, 3},
};
constexpr const char* kNJ[] = { "_TZE204_jrtvxwvy" };
}  // namespace

extern const PreparedDefinition kDef_TS0601_floor_thermostat_jrtvxwvy{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNJ,.manufacturer_names_count=sizeof(kNJ)/sizeof(kNJ[0]),
    .model="TS0601_floor_thermostat_jrtvxwvy",.vendor="Tuya",.meta=nullptr,
    .exposes=kExpJ,.exposes_count=sizeof(kExpJ)/sizeof(kExpJ[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FXJ::fz_list,.from_zigbee_count=FXJ::fz_count,
    .to_zigbee=FXJ::tz_list,.to_zigbee_count=FXJ::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_time_start=2 };

}  // namespace zhc::devices::tuya
