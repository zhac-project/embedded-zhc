// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Moes ZHT-002 thermostat (TS0601 / _TZE204_xalsoe3m), z2m v26.125.0
// parity. Graduated from tuya/generated/Gen__TZE204_xalsoe3m.cpp.
//
// z2m v26.106.0 (#13106, "heat only") and v26.110.0 (#13200):
//   * DP1 now also drives the climate `system_mode` {off, heat} next to the
//     on/off `state` (one boolean, two rows; ZHC fires both);
//   * DP47 is `running_state` {idle, heat}, it was `valve_state`.
// DP2 (manual / auto schedule) is `schedule_mode` since v26.125.0; before, it
// was decoded under `system_mode` and overwrote the climate mode from DP1.
// Calibration (DP19) is upstream's 12-bit `localTemperatureCalibration`
// (v > 4000 ? v - 4096 : v; a negative write goes out as 4096 + v) — W6-T6a2.
// DP68 `programming_mode` (W6-T6a2, z2m v26.139.0 zht002ProgrammingModeConverter): z2m publishes the raw Buffer,
// i.e. {"type":"Buffer","data":[…]} (JSON text here); a write is an object keyed "0".."47" merged into the kept value
// (a kept Buffer by its data index, as z2m's in-memory spread), every missing / zero / non-number slot 0, 48 bytes.
// z2m-source: tuya.ts #ZHT-002.
#include <cmath>
#include <cstdio>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kSysMode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c6300a48af75;
static constexpr const auto& kSchedule = ::zhc::shared_tables::kTbl_TuyaEnumEntry_47ccb84f546d;
constexpr ::zhc::tuya::TuyaEnumEntry kSensor[]   = { {0,"IN"}, {2,"AL"}, {1,"OU"} };
static constexpr const auto& kRunning = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427;
using Payload = FixedPayload<ZHC_FIXED_PAYLOAD_CAP>;

bool programming_fz(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, Payload& out) {
    if (raw.type != ValueType::BytesRef) return false;
    ZHC_PSRAM_BSS static char buf[::zhc::kTextMax + 1];   // .bss (PSRAM on the hub)
    int n = std::snprintf(buf, sizeof buf, "%c{\"type\":\"Buffer\",\"data\":[", ::zhc::kJsonTextMark);
    for (std::size_t i = 0; i < raw.bytes.size(); ++i) {
        const int w = std::snprintf(buf + n, sizeof buf - static_cast<std::size_t>(n), "%s%u", i ? "," : "",
                                    static_cast<unsigned>(raw.bytes[i]));
        if (w < 0 || static_cast<std::size_t>(n + w) >= sizeof buf - 3) return false;
        n += w;
    }
    buf[n++] = ']'; buf[n++] = '}'; buf[n] = '\0';
    Value t{}; t.type = ValueType::StringRef; t.str = buf;
    out.put(e.out_key, t);
    return true;
}
// One slot of the merge: the set's member "i", else the kept value's (a Buffer's data[i] or member "i").
double slot(const ::zhc::JsonSpan& set, const ::zhc::JsonSpan* kept, std::size_t i) {
    char key[4];
    std::snprintf(key, sizeof key, "%u", static_cast<unsigned>(i));
    ::zhc::JsonSpan m{}, data{};
    double d = 0;
    if (::zhc::json_member(set, key, m)) return ::zhc::json_number(m, d) ? d : 0;
    if (!kept) return 0;
    if (::zhc::json_member(*kept, "data", data) && ::zhc::json_at(data, i, m)) return ::zhc::json_number(m, d) ? d : 0;
    if (::zhc::json_member(*kept, key, m)) return ::zhc::json_number(m, d) ? d : 0;
    return 0;
}
bool tz_programming(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    ::zhc::JsonSpan set{}, kept{};
    if (!::zhc::json_parse(in.str, ::zhc::kTextMax + 1, set) || set.kind() != '{') return false;
    ZHC_PSRAM_BSS static char k[::zhc::kTextMax + 2];
    const char* kt = nullptr;
    if (ctx.state_text && ctx.state_text(ctx.device_index, "programming_mode", k, sizeof k)) kt = k[0] == ::zhc::kJsonTextMark ? k + 1 : k;
    const bool have = kt && ::zhc::json_parse(kt, sizeof k - static_cast<std::size_t>(kt - k), kept) && kept.kind() == '{';
    if (out.size() < 9 + 48) return false;
    const std::uint8_t head[] = {0x01, 0x00, 0x00, 0x00, 0x01, 68, 0x00, 0x00, 48};
    for (std::size_t i = 0; i < sizeof head; ++i) out[i] = head[i];
    for (std::size_t i = 0; i < 48; ++i) {
        const double d = std::trunc(slot(set, have ? &kept : nullptr, i));   // `|| 0`, then Buffer.from (low byte)
        out[9 + i] = std::isfinite(d) ? static_cast<std::uint8_t>(static_cast<std::int64_t>(d)) : 0;
    }
    out_size = 9 + 48;
    return true;
}
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(1, "state"),
        { 1, "system_mode", ::zhc::TuyaDpType::Bool, 1, kSysMode, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
        ::zhc::tuya::dp::enum_lookup(2, "schedule_mode", kSchedule, 2),
        ::zhc::tuya::dp::numeric(16, "local_temperature", 10),
        ::zhc::tuya::dp::numeric(18, "min_temperature", 1),
        { 19, "local_temperature_calibration", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::fz_calibration_4096 },
        ::zhc::tuya::dp::enum_lookup(32, "sensor", kSensor, 3),
        ::zhc::tuya::dp::numeric(34, "max_temperature", 1),
        ::zhc::tuya::dp::binary(39, "child_lock"),
        ::zhc::tuya::dp::binary(40, "eco_mode"),
        ::zhc::tuya::dp::enum_lookup(47, "running_state", kRunning, 2),
        ::zhc::tuya::dp::numeric(50, "current_heating_setpoint", 1),
        ::zhc::tuya::dp::numeric(101, "max_temperature_limit", 1),
        ::zhc::tuya::dp::numeric(102, "deadzone_temperature", 1),
        { 68, "programming_mode", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &programming_fz },
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr ::zhc::tuya::TuyaDpMapEntry kCalibEntry[] = { ::zhc::tuya::dp::numeric(19, "local_temperature_calibration", 1) };
constexpr ::zhc::tuya::TuyaDatapointMap kCalibMap{ kCalibEntry, sizeof(kCalibEntry)/sizeof(kCalibEntry[0]) };
constexpr TzConverter kTzCalibration{
    .key = "local_temperature_calibration", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &::zhc::tuya::tz_calibration_4096, .user_config = &kCalibMap };
constexpr TzConverter kTzProgramming{
    .key = "programming_mode", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_programming, .user_config = nullptr };
// Keyed converters before the DP writer (it would send a negative calibration as s32).
const TzConverter* const kTz[] = { &kTzCalibration, &kTzProgramming, FX::tz_array[0] };
constexpr const char* kSysModeOpts[] = { "off", "heat" };
constexpr const char* kSensorOpts[]  = { "IN", "AL", "OU" };
constexpr const char* kScheduleOpts[] = { "manual", "auto" };
constexpr const char* kRunningOpts[] = { "idle", "heat" };
constexpr Expose kExp[] = {
    {"state",                         ExposeType::Binary,  Access::StateSet, nullptr, "Turn the thermostat ON/OFF", nullptr, 0},
    {"child_lock",                    ExposeType::Binary,  Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"eco_mode",                      ExposeType::Binary,  Access::StateSet, nullptr, "ECO mode (energy saving mode)", nullptr, 0},
    {"sensor",                        ExposeType::Enum,    Access::StateSet, nullptr, "Choose which sensor to use. Default: AL", kSensorOpts, 3},
    {"schedule_mode",                 ExposeType::Enum,    Access::StateSet, nullptr, "Manual = Manual or Schedule = Auto", kScheduleOpts, 2},
    {"min_temperature",               ExposeType::Numeric, Access::StateSet, "°C",    "Minimum temperature", nullptr, 0, ExposeCategory::State, 0, 20, 0},
    {"max_temperature",               ExposeType::Numeric, Access::StateSet, "°C",    "Maximum temperature", nullptr, 0, ExposeCategory::State, 20, 50, 0},
    {"local_temperature",             ExposeType::Numeric, Access::State,    "°C",    "Current temperature measured on the device", nullptr, 0},
    {"current_heating_setpoint",      ExposeType::Numeric, Access::StateSet, "°C",    "Temperature setpoint", nullptr, 0, ExposeCategory::State, 0, 50, 1},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C",    "Offset to add/subtract to the local temperature", nullptr, 0, ExposeCategory::State, -9, 9, 1},
    {"system_mode",                   ExposeType::Enum,    Access::StateSet, nullptr, "Mode of this device", kSysModeOpts, 2},
    {"running_state",                 ExposeType::Enum,    Access::State,    nullptr, "The current running state", kRunningOpts, 2},
    {"max_temperature_limit",         ExposeType::Numeric, Access::StateSet, nullptr, "Max temperature limit", nullptr, 0, ExposeCategory::State, 25, 70, 1},
    {"programming_mode",              ExposeType::String,  Access::StateSet, nullptr, "Schedule: Weekdays, Saturday and Sunday. 4 slots each with hour(h), minute(m), temperature(t).", nullptr, 0},
    {"deadzone_temperature",          ExposeType::Numeric, Access::StateSet, nullptr, "The difference between local temp and set temp that triggers heating", nullptr, 0, ExposeCategory::State, 1, 5, 1},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE204_xalsoe3m" };
}  // namespace

extern const PreparedDefinition kDef_ZHT_002{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="ZHT-002",
    .vendor="Moes",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .tuya_time_start=2 };

}  // namespace zhc::devices::tuya
