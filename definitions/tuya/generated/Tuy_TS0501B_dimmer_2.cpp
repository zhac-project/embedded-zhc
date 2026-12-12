// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0501B_dimmer_2 (TS0501B, _TZB210_g01ie5wu).
// Zigbee dimmer
// z2m-source: tuya.ts #TS0501B_dimmer_2.
// z2m = tuyaLight({minBrightness: "command", effect: false}) (tuya.ts:5884): state, brightness (also from genLevelCtrl 0xF000,
// tuyaFz.brightness), min_brightness 1..255 (write only: the device does not report it), do_not_disturb; no effect, no battery.
// min_brightness_command (lib/tuya.ts:3275-3287): lightingColorCtrl command tuyaSetMinimumBrightness 0xE0 {minimum: uint16 LE},
// no default-response flag. A value outside the exposed 1..255 is refused (z2m would send it). configureReporting is off: no
// binds, no reporting; light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max (kConfigReadLightColor).
// Was wired to the battery-sensor-shaped tables: battery / voltage rows, no state writer, no brightness.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"

namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels_TS0501B_dimmer_2[] = { "TS0501B" };
constexpr const char* kManus_TS0501B_dimmer_2[] = { "_TZB210_g01ie5wu" };

bool tz_min_brightness_command(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                               std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "min_brightness" || out.size() < 5) return false;
    double v;
    if      (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) v = in.f;
    else return false;
    if (!(v >= 1 && v <= 255) || v != static_cast<double>(static_cast<unsigned>(v))) return false;   // also not NaN
    out[0] = 0x01; out[1] = 0x00; out[2] = 0xE0;                              // cluster-specific, tuyaSetMinimumBrightness
    out[3] = static_cast<std::uint8_t>(v); out[4] = 0x00;                     // minimum, uint16 LE
    out_size = 5;
    return true;
}
constexpr TzConverter kTzMinBrightness{
    .key = "min_brightness", .cluster = "lightingColorCtrl", .cluster_id = 0x0300, .command_id = 0xE0,
    .fn = &tz_min_brightness_command, .user_config = nullptr };

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::tuya::kTzTuyaDoNotDisturb, &kTzMinBrightness };
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0,
     ExposeCategory::State, 1, 255, 0},
    ::zhc::tuya::kExposeDoNotDisturb,
};
}  // namespace

extern const PreparedDefinition kDef_TS0501B_dimmer_2{
    .zigbee_models=kModels_TS0501B_dimmer_2, .zigbee_models_count=sizeof(kModels_TS0501B_dimmer_2)/sizeof(kModels_TS0501B_dimmer_2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS0501B_dimmer_2, .manufacturer_names_count=sizeof(kManus_TS0501B_dimmer_2)/sizeof(kManus_TS0501B_dimmer_2[0]),
    .model="TS0501B_dimmer_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
    .reports=nullptr, .reports_count=0,
    .config_steps=::zhc::generic::kConfigReadLightColor, .config_steps_count=::zhc::generic::kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

}  // namespace zhc::devices::tuya
