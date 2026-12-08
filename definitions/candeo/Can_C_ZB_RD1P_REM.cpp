// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-ZB-RD1P-REM — knob remote on EP2, metering on EP1.
// Zigbee rotary dimmer pro (remote mode)
// z2m-source: candeo.ts #C-ZB-RD1P-REM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/candeo/_shared.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_RD1P_REM[] = {
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::candeo::kFzRd1pKnobPress,
    &::zhc::candeo::kFzRd1pKnobRotation
};

constexpr Expose kAutoExposes[] = {
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    {"action",            ExposeType::Enum,    Access::State,    nullptr, nullptr, nullptr, 0}
};

constexpr BindingSpec kAutoBindings[] = {
    {2, 0x0006},
    {2, 0x0008}
,
    ZHC_METER_BIND,
};

constexpr ::zhc::EndpointLabel kEndpoints_C_ZB_RD1P_REM[] = { {"l1", 1}, {"l2", 2} };
// z2m has no deviceEndpoints here and publishes the meter keys bare (W6-T3b fix 1).
constexpr const char* kMeterGlobal_C_ZB_RD1P_REM[] = { "power", "current", "energy" };

constexpr ReportingSpec kMeterReports_Def_C_ZB_RD1P_REM[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 5, 300, 10),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 5, 900, 10),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 5, 600, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 5, 1800, 50),
};
constexpr ConfigStep kMeterSteps_Def_C_ZB_RD1P_REM[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace

constexpr FingerprintPair kFp_C_ZB_RD1P_REM[] = {
    {"C-ZB-RD1P-REM", "Candeo"},
    {"C-ZB-RD1Pv2-REM", "Candeo"},
};

extern const PreparedDefinition kDef_C_ZB_RD1P_REM{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-RD1P-REM", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_RD1P_REM, .from_zigbee_count=sizeof(kFz_C_ZB_RD1P_REM)/sizeof(kFz_C_ZB_RD1P_REM[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_C_ZB_RD1P_REM,
    .reports_count=sizeof(kMeterReports_Def_C_ZB_RD1P_REM)/sizeof(kMeterReports_Def_C_ZB_RD1P_REM[0]),
    .config_steps=kMeterSteps_Def_C_ZB_RD1P_REM,
    .config_steps_count=sizeof(kMeterSteps_Def_C_ZB_RD1P_REM)/sizeof(kMeterSteps_Def_C_ZB_RD1P_REM[0]),
    .endpoint_map       = kEndpoints_C_ZB_RD1P_REM,
    .endpoint_map_count = sizeof(kEndpoints_C_ZB_RD1P_REM)/sizeof(kEndpoints_C_ZB_RD1P_REM[0]),
    .endpoint_skip_keys = kMeterGlobal_C_ZB_RD1P_REM,
    .endpoint_skip_keys_count = sizeof(kMeterGlobal_C_ZB_RD1P_REM)/sizeof(kMeterGlobal_C_ZB_RD1P_REM[0]),
    .fingerprints=kFp_C_ZB_RD1P_REM, .fingerprints_count=sizeof(kFp_C_ZB_RD1P_REM)/sizeof(kFp_C_ZB_RD1P_REM[0]),
};

}  // namespace zhc::devices::candeo
