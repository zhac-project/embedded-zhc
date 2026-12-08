// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sengled E22-N1E — hand-rewritten 2026-04-28.
// Smart LED multicolor BR30 bulb
// z2m-source: sengled.ts #E22-N1E.
// Mapping: sengledLight({colorTemp: {range: [154, 500]}, color: {modes: ["xy"]}}) -> ColorCTLight bundle.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/sengled/_shared.hpp"

namespace zhc::devices::sengled {
namespace {
constexpr const char* kModels_E22_N1E[] = { "E22-N1E" };
constexpr ReportingSpec kMeterReports_Def_E22_N1E[] = {
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ConfigStep kMeterSteps_Def_E22_N1E[] = {
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace

extern const PreparedDefinition kDef_E22_N1E{
    .zigbee_models=kModels_E22_N1E, .zigbee_models_count=sizeof(kModels_E22_N1E)/sizeof(kModels_E22_N1E[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E22-N1E", .vendor="Sengled",
    .meta=nullptr, .exposes=kExposesSengledColorCTLight, .exposes_count=kExposesSengledColorCTLightCount,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzSengledColorCTLight, .from_zigbee_count=kFzSengledColorCTLightCount,
    .to_zigbee=kTzSengledColorCTLight, .to_zigbee_count=kTzSengledColorCTLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsSengledColorCTLight, .bindings_count=kBindingsSengledColorCTLightCount,
    .bindings_optional_count=1,
    .reports=kMeterReports_Def_E22_N1E,
    .reports_count=sizeof(kMeterReports_Def_E22_N1E)/sizeof(kMeterReports_Def_E22_N1E[0]),
    .config_steps=kMeterSteps_Def_E22_N1E,
    .config_steps_count=sizeof(kMeterSteps_Def_E22_N1E)/sizeof(kMeterSteps_Def_E22_N1E[0]),
};

}  // namespace zhc::devices::sengled
