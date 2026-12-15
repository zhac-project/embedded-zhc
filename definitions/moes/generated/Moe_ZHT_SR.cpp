// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes ZHT-SR — Smart ring thermostat
// z2m-source: moes.ts #ZHT-SR (line 1539, fingerprint TS0601 / _TZE204_lpedvtvr)
//
// Phase-2 fix (2026-04-27 / Phase-2 cleanup): replaced the misclassified
// Battery+OnOff stub with a real Tuya DP map matching z2m's
// `meta.tuyaDatapoints` table. The earlier port spuriously decoded random
// frames as `state=true` because it referenced kFzOnOff on a TS0601 (Tuya
// MCU) device that doesn't speak ZCL OnOff at all.
//
// DP map ported from z2m source (lines ~1605-1635). Special cases:
//   * DP 101 local_temperature_calibration: z2m localTemperatureCalibration_256 (lib/tuya.ts:1682), an 8-bit wrap and no divisor:
//     from v > 200 ? v - 256 : v, to v < 0 ? 256 + v : v (-3 is 253). F3b (owner 2026-12-15, z2m is the reference): it was
//     decoded and encoded /256, a misreading of the converter's name.
//   * DP 47 running_state is reversed lookup (heat:0, idle:1) — encoded as
//     enum.
//   * DP 39 child_lock uses lockUnlock semantics; emitted as Bool, the
//     receiving side maps to LOCK/UNLOCK.
#include <cmath>
#include <span>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum_ZHT_SR_preset[] = {
    { 0, "Manual"           },
    { 1, "Temporary manual" },
    { 2, "Program"          },
    { 3, "Eco"              },
};

static constexpr const auto& kEnum_ZHT_SR_sensor_mode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f342a18bc2fc;

static constexpr const auto& kEnum_ZHT_SR_running_state = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0ec3430de470;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum_ZHT_SR_screen_time[] = {
    { 0, "10_seconds" },
    { 1, "20_seconds" },
    { 2, "30_seconds" },
    { 3, "40_seconds" },
    { 4, "50_seconds" },
    { 5, "60_seconds" },
};

// z2m localTemperatureCalibration_256 (see the header): the same shape as calibration_4096.hpp with 256 / 200 (the header stays unedited: it is
// included by the shared tables). tz_tuya_datapoints sends the wrapped number as the s32 value datapoint through the row below.
bool fz_calibration_256(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    Value v{}; v.type = ValueType::Int; v.i = raw.i > 200 ? raw.i - 256 : raw.i;
    out.put(e.out_key, v);
    return true;
}
bool tz_calibration_256(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                        std::span<std::uint8_t> out, std::size_t& out_size) {
    double v = 0;
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = in.f;
    else return false;
    if (!std::isfinite(v)) return false;
    // z2m `to` is v < 0 ? 256 + v : v and the frame builder rounds the sum (Math.round: a half goes up).
    const double sum = std::floor((v < 0 ? 256.0 + v : v) + 0.5);
    if (!(sum >= -2147483648.0 && sum <= 2147483647.0)) return false;
    Value w{}; w.type = ValueType::Int; w.i = static_cast<std::int64_t>(sum);
    return ::zhc::tuya::tz_tuya_datapoints(key, w, self, def, ctx, out, out_size);
}

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_ZHT_SR[] = {
    { 1,   "system_mode",                    ::zhc::TuyaDpType::Bool,    1,   nullptr, 0, 0 },
    { 2,   "preset",                         ::zhc::TuyaDpType::Enum,    1,
        kEnum_ZHT_SR_preset, sizeof(kEnum_ZHT_SR_preset)/sizeof(kEnum_ZHT_SR_preset[0]), 0 },
    ::zhc::tuya::dp::lookup_twin(2, "preset", kEnum_ZHT_SR_preset, sizeof(kEnum_ZHT_SR_preset)/sizeof(kEnum_ZHT_SR_preset[0]), ::zhc::TuyaDpType::Numeric),
    { 16,  "local_temperature",              ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 18,  "min_temperature_limit",          ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 32,  "sensor_mode",                    ::zhc::TuyaDpType::Enum,    1,
        kEnum_ZHT_SR_sensor_mode, sizeof(kEnum_ZHT_SR_sensor_mode)/sizeof(kEnum_ZHT_SR_sensor_mode[0]), 0 },
    ::zhc::tuya::dp::lookup_twin(32, "sensor_mode", kEnum_ZHT_SR_sensor_mode, sizeof(kEnum_ZHT_SR_sensor_mode)/sizeof(kEnum_ZHT_SR_sensor_mode[0]), ::zhc::TuyaDpType::Numeric),
    { 34,  "max_temperature_limit",          ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 39,  "child_lock",                     ::zhc::TuyaDpType::Bool,    1,   nullptr, 0, 0 },
    { 47,  "running_state",                  ::zhc::TuyaDpType::Enum,    1,
        kEnum_ZHT_SR_running_state, sizeof(kEnum_ZHT_SR_running_state)/sizeof(kEnum_ZHT_SR_running_state[0]), 0 },
    ::zhc::tuya::dp::lookup_twin(47, "running_state", kEnum_ZHT_SR_running_state, sizeof(kEnum_ZHT_SR_running_state)/sizeof(kEnum_ZHT_SR_running_state[0]), ::zhc::TuyaDpType::Numeric),
    { 48,  "backlight_brightness",           ::zhc::TuyaDpType::Numeric, 1,   nullptr, 0, 0 },
    { 50,  "current_heating_setpoint",       ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 101, "local_temperature_calibration",  ::zhc::TuyaDpType::Numeric, 1,   nullptr, 0, 0, 0.0f, &fz_calibration_256 },
    { 109, "floor_temperature",              ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 110, "deadzone_temperature",           ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 111, "high_protect_temperature",       ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 112, "low_protect_temperature",        ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 113, "eco_temperature",                ::zhc::TuyaDpType::Numeric, 10,  nullptr, 0, 0 },
    { 114, "screen_time",                    ::zhc::TuyaDpType::Enum,    1,
        kEnum_ZHT_SR_screen_time, sizeof(kEnum_ZHT_SR_screen_time)/sizeof(kEnum_ZHT_SR_screen_time[0]), 0 },
    ::zhc::tuya::dp::lookup_twin(114, "screen_time", kEnum_ZHT_SR_screen_time, sizeof(kEnum_ZHT_SR_screen_time)/sizeof(kEnum_ZHT_SR_screen_time[0]), ::zhc::TuyaDpType::Numeric),
    { 115, "rgb_light",                      ::zhc::TuyaDpType::Bool,    1,   nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZHT_SR{
    kEntries_ZHT_SR,
    sizeof(kEntries_ZHT_SR)/sizeof(kEntries_ZHT_SR[0])
};

constexpr FzConverter kFzDp_ZHT_SR{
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
    .user_config       = &kMap_ZHT_SR,
};
constexpr TzConverter kTzDp_ZHT_SR{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZHT_SR,
};

const FzConverter* const kFz_ZHT_SR[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_ZHT_SR,
};
constexpr TzConverter kTzCalibration_ZHT_SR{
    .key = "local_temperature_calibration", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_calibration_256, .user_config = &kMap_ZHT_SR };
const TzConverter* const kTz_ZHT_SR[] = { &kTzCalibration_ZHT_SR, &kTzDp_ZHT_SR };

constexpr const char* kModels_ZHT_SR[] = { "TS0601" };
constexpr const char* kManus_ZHT_SR[] = { "_TZE204_lpedvtvr" };

constexpr Expose kExp_ZHT_SR[] = {
    { "current_heating_setpoint",       ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "local_temperature",              ExposeType::Numeric, ::zhc::Access::State,    "°C", nullptr, nullptr, 0 },
    { "local_temperature_calibration",  ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "system_mode",                    ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "running_state",                  ExposeType::Enum,    ::zhc::Access::State,    nullptr, nullptr, nullptr, 0 },
    { "preset",                         ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "eco_temperature",                ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "child_lock",                     ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "deadzone_temperature",           ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "max_temperature_limit",          ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "min_temperature_limit",          ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "sensor_mode",                    ExposeType::Enum,    ::zhc::Access::State,    nullptr, nullptr, nullptr, 0 },
    { "floor_temperature",              ExposeType::Numeric, ::zhc::Access::State,    "°C", nullptr, nullptr, 0 },
    { "high_protect_temperature",       ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "low_protect_temperature",        ExposeType::Numeric, ::zhc::Access::StateSet, "°C", nullptr, nullptr, 0 },
    { "backlight_brightness",           ExposeType::Numeric, ::zhc::Access::StateSet, "%",  nullptr, nullptr, 0 },
    { "screen_time",                    ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "rgb_light",                      ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};

static constexpr const auto& kBind_ZHT_SR = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;

}  // namespace
extern const PreparedDefinition kDef_ZHT_SR{
    .zigbee_models=kModels_ZHT_SR, .zigbee_models_count=sizeof(kModels_ZHT_SR)/sizeof(kModels_ZHT_SR[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZHT_SR, .manufacturer_names_count=sizeof(kManus_ZHT_SR)/sizeof(kManus_ZHT_SR[0]),
    .model="ZHT-SR", .vendor="Moes",
    .meta=nullptr, .exposes=kExp_ZHT_SR, .exposes_count=sizeof(kExp_ZHT_SR)/sizeof(kExp_ZHT_SR[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZHT_SR, .from_zigbee_count=sizeof(kFz_ZHT_SR)/sizeof(kFz_ZHT_SR[0]),
    .to_zigbee=kTz_ZHT_SR, .to_zigbee_count=sizeof(kTz_ZHT_SR)/sizeof(kTz_ZHT_SR[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind_ZHT_SR, .bindings_count=sizeof(kBind_ZHT_SR)/sizeof(kBind_ZHT_SR[0]),
};

}  // namespace zhc::devices::moes
