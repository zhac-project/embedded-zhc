// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0501B_dimmer (TS0501B, _TZB210_rkgngb5o), a mains 0-10 V dimmer.
// Zigbee dimmer
// z2m-source: tuya.ts #TS0501B_dimmer.
// z2m = tuyaLight({colorTemp: {range: [153, 500]}, configureReporting: true, effect: false}) (tuya.ts:5876): state, brightness
// (also from genLevelCtrl 0xF000, tuyaFz.brightness), color_temp 153..500, do_not_disturb; no effect, no battery.
// Configure as z2m (configureReporting: true; lib/modernExtend.ts:1428-1437 + setupAttributes :185-232): light.ts configure reads
// colorCapabilities and colorTempPhysicalMin / Max, then per cluster bind + Configure Reporting + read: onOff {0, 65000, 1},
// currentLevel {5 s, 65000, 1}, colorTemperature {10 s, 65000, 1}. The definition has no tuyaBase: no magic packet.
// Was the battery-sensor-shaped stub: battery / voltage rows, no brightness, no state writer.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels_TS0501B_dimmer[] = { "TS0501B" };
constexpr const char* kManus_TS0501B_dimmer[] = { "_TZB210_rkgngb5o" };

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColorTemperature, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorTemp, &::zhc::tuya::kTzTuyaDoNotDisturb };
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    ::zhc::tuya::kExposeLightColorTemp153_500,
    ::zhc::tuya::kExposeDoNotDisturb,
};
// genOnOff, genLevelCtrl, lightingColorCtrl on endpoint 1.
static constexpr const auto& kBinds = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
// modernExtend.ts:1473-1481 (MIN = 0, MAX = 65000).
constexpr ReportingSpec kReports[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,  65000, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,  65000, 1, 0 },
    { 1, 0x0300, 0x0007, 0x21, 10, 65000, 1, 0 },
};
// setupAttributes' read after each Configure Reporting: onOff, currentLevel (attribute 0x0000), colorTemperature (0x0007).
constexpr std::uint8_t kReadLevel[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadColorTemp[] = { 0x07, 0x00 };
constexpr ConfigStep kSteps[] = {
    ::zhc::generic::kConfigReadLightColor[0],
    ::zhc::generic::kConfigReadLightColor[1],
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadLevel, sizeof(kReadLevel), 0 },
    { ConfigStepOp::Read, 1, 0x0008, 0x00, 0, kReadLevel, sizeof(kReadLevel), 0 },
    { ConfigStepOp::Read, 1, 0x0300, 0x00, 0, kReadColorTemp, sizeof(kReadColorTemp), 0 },
};

constexpr WhiteLabel kWhiteLabels_TS0501B_dimmer[] = {
    {"Tuya","L1(ZW)"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0501B_dimmer{
    .zigbee_models=kModels_TS0501B_dimmer, .zigbee_models_count=sizeof(kModels_TS0501B_dimmer)/sizeof(kModels_TS0501B_dimmer[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS0501B_dimmer, .manufacturer_names_count=sizeof(kManus_TS0501B_dimmer)/sizeof(kManus_TS0501B_dimmer[0]),
    .model="TS0501B_dimmer", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0501B_dimmer, .white_labels_count=sizeof(kWhiteLabels_TS0501B_dimmer)/sizeof(kWhiteLabels_TS0501B_dimmer[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBinds, .bindings_count=sizeof(kBinds)/sizeof(kBinds[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_when_unknown=0x01,
};

}  // namespace zhc::devices::tuya
