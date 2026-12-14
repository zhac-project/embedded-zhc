// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Namron 4512752/4512753 "Touch thermostat 16A 2.0" (Tuya TS0601 /
// _TZE204_p3lqqy2r). Graduated from generated/ to resolve a duplicate-fingerprint
// collision: a second generated def (kDef_D4512752_4512753) claimed the same
// TS0601 + _TZE204_p3lqqy2r match keys but lowered ONLY metering/electrical
// converters — no Tuya datapoint decoder, so it dropped the device's entire
// core surface (local_temperature, current_heating_setpoint, mode, sensor,
// child_lock, …). That stub was removed; this full-DP def is the sole match.
// `.model` set to the human-facing "4512752/4512753" (was "TS0601__TZE204_p3lqqy2r").
// z2m-source: namron.ts #4512752/4512753 — tuya.modernExtend.tuyaBase({dp:true}).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::namron {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_p3lqqy2r_preset_dp2[] = {
    { 0, "manual" },
    { 1, "home" },
    { 2, "away" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_p3lqqy2r_sensor_dp102[] = {
    { 0, "air_sensor" },
    { 1, "floor_sensor" },
    { 2, "both" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_p3lqqy2r_mode_dp108[] = {
    { 0, "regulator" },
    { 1, "thermostat" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE204_p3lqqy2r_regulator_period_dp109[] = {
    { 0, "15min" },
    { 1, "30min" },
    { 2, "45min" },
    { 3, "60min" },
    { 4, "90min" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_p3lqqy2r[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p3lqqy2r_preset_dp2, sizeof(kEnum__TZE204_p3lqqy2r_preset_dp2)/sizeof(kEnum__TZE204_p3lqqy2r_preset_dp2[0]) },
    { 16, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 24, "local_temperature", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 28, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },   // z2m: valueConverter.raw (whole degrees), not /100
    { 30, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "local_temperature_floor", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "sensor", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p3lqqy2r_sensor_dp102, sizeof(kEnum__TZE204_p3lqqy2r_sensor_dp102)/sizeof(kEnum__TZE204_p3lqqy2r_sensor_dp102[0]) },
    { 103, "hysteresis", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "window_detection", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 107, "max_temperature_protection", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p3lqqy2r_mode_dp108, sizeof(kEnum__TZE204_p3lqqy2r_mode_dp108)/sizeof(kEnum__TZE204_p3lqqy2r_mode_dp108[0]) },
    { 109, "regulator_period", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE204_p3lqqy2r_regulator_period_dp109, sizeof(kEnum__TZE204_p3lqqy2r_regulator_period_dp109)/sizeof(kEnum__TZE204_p3lqqy2r_regulator_period_dp109[0]) },
    { 110, "regulator_set_point", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 120, "current", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 121, "voltage", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 122, "power", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 123, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_p3lqqy2r{ kEntries__TZE204_p3lqqy2r, 17 };
constexpr FzConverter kFzDp__TZE204_p3lqqy2r{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE204_p3lqqy2r,
};
const FzConverter* const kFz__TZE204_p3lqqy2r[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_p3lqqy2r,
};
constexpr TzConverter kTzDp__TZE204_p3lqqy2r{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_p3lqqy2r,
};
const TzConverter* const kTz__TZE204_p3lqqy2r[] = { &kTzDp__TZE204_p3lqqy2r };
constexpr const char* kM__TZE204_p3lqqy2r[] = { "TS0601" };
constexpr const char* kN__TZE204_p3lqqy2r[] = { "_TZE204_p3lqqy2r" };
}  // namespace

// Exposes: z2m's list for the keys this definition decodes (access round 2026-12-14), without the generator's placeholder `state` / `action` rows. z2m also lists
// system_mode (DP1) and running_state (DP104), which no datapoint row here decodes (not listed).
constexpr const char* kEnum_TZE204_p3lqqy2r_mode[] = { "regulator", "thermostat" };
constexpr const char* kEnum_TZE204_p3lqqy2r_regulator_period[] = { "15min", "30min", "45min", "60min", "90min" };
constexpr const char* kEnum_TZE204_p3lqqy2r_preset[] = { "manual", "home", "away" };
constexpr const char* kEnum_TZE204_p3lqqy2r_sensor[] = { "air_sensor", "floor_sensor", "both" };
constexpr Expose kExp_TZE204_p3lqqy2r[] = {
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Controls how the operating mode of the device. Possible values: regulator (open-loop controller), thermostat (control with target temperature)", kEnum_TZE204_p3lqqy2r_mode, 2},
    {"regulator_period", ExposeType::Enum, Access::StateSet, nullptr, "Regulator cycle duration. Not applicable when in thermostat mode.", kEnum_TZE204_p3lqqy2r_regulator_period, 5},
    {"regulator_set_point", ExposeType::Numeric, Access::StateSet, "%", "Desired heating set point (%) when in regulator mode.", nullptr, 0, ExposeCategory::State, 0, 95},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device (similar to system_mode)", kEnum_TZE204_p3lqqy2r_preset, 3},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 5, 35, 1},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, "Select temperature sensor to use", kEnum_TZE204_p3lqqy2r_sensor, 3, ExposeCategory::Config},
    {"local_temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured with internal sensor", nullptr, 0, ExposeCategory::State, 0, 0, 1},
    {"local_temperature_floor", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Current temperature measured on the external sensor (floor)", nullptr, 0, ExposeCategory::State, 0, 0, 1},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"window_detection", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables window detection on the device", nullptr, 0},
    {"hysteresis", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "The offset from the target temperature in which the temperature has to change for the heating state to change. This is to prevent erratically turning on/off when the temperature is close to the target.", nullptr, 0, ExposeCategory::State, 1, 9, 1},
    {"max_temperature_protection", ExposeType::Numeric, Access::StateSet, "\xc2\xb0""C", "Max guarding temperature", nullptr, 0, ExposeCategory::State, 20, 95, 1},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefNam__TZE204_p3lqqy2r{
    .zigbee_models=kM__TZE204_p3lqqy2r,.zigbee_models_count=sizeof(kM__TZE204_p3lqqy2r)/sizeof(kM__TZE204_p3lqqy2r[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_p3lqqy2r,.manufacturer_names_count=1,
    .model="4512752/4512753",.vendor="Namron",
    .meta=nullptr,.exposes=kExp_TZE204_p3lqqy2r,.exposes_count=sizeof(kExp_TZE204_p3lqqy2r)/sizeof(kExp_TZE204_p3lqqy2r[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_p3lqqy2r,
    .from_zigbee_count=sizeof(kFz__TZE204_p3lqqy2r)/sizeof(kFz__TZE204_p3lqqy2r[0]),
    .to_zigbee=kTz__TZE204_p3lqqy2r,
    .to_zigbee_count=sizeof(kTz__TZE204_p3lqqy2r)/sizeof(kTz__TZE204_p3lqqy2r[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::namron
