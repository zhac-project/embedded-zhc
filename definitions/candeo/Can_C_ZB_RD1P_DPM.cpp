// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-ZB-RD1P-DPM — GRADUATED from generated/.
//
// z2m v26.99.0 parity: upstream folded the v2 hardware revision into
// this entry as an extra fingerprint rather than a separate def —
// `C-ZB-RD1Pv2-DPM` reports a different modelID but is functionally
// identical. (The v2 DIM variant went the other way and got its own
// entry; see Can_C_ZB_RD1Pv2_DIM.cpp.) Graduated out of generated/ so
// the added zigbeeModel survives the next generator run.
//
// Upstream also dropped `m.deviceEndpoints` from this entry in the same
// release, but the endpoints it declared are still the ones the device
// uses and the knob converters key off them, so the endpoint_map stays.
// Zigbee rotary dimmer pro (dual purpose mode)
// z2m-source: candeo.ts #C-ZB-RD1P-DPM.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/candeo/_shared.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_RD1P_DPM[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::candeo::kFzRd1pKnobPress,
    &::zhc::candeo::kFzRd1pKnobRotation,
    &::zhc::generic::kFzLevelConfig,
};
const TzConverter* const kTz_C_ZB_RD1P_DPM[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};

constexpr Expose kAutoExposes[] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"action",            ExposeType::Enum,    Access::State,    nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeOnTransitionTime,
    ::zhc::generic::kExposeOffTransitionTime,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {2, 0x0006},
    {2, 0x0008}
,
    ZHC_METER_BIND,
};

constexpr ::zhc::EndpointLabel kEndpoints_C_ZB_RD1P_DPM[] = { {"l1", 1}, {"l2", 2} };
// z2m has no deviceEndpoints here and publishes the meter keys bare (W6-T3b fix 1).
constexpr const char* kMeterGlobal_C_ZB_RD1P_DPM[] = { "power", "current", "energy" };

constexpr ReportingSpec kMeterReports_Def_C_ZB_RD1P_DPM[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 5, 300, 10),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 5, 900, 10),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 5, 600, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 5, 1800, 50),
};
constexpr ConfigStep kMeterSteps_Def_C_ZB_RD1P_DPM[] = {
    ZHC_METER_READS_DEFAULT,
};
}  // namespace

constexpr FingerprintPair kFp_C_ZB_RD1P_DPM[] = {
    {"C-ZB-RD1P-DPM", "Candeo"},
    {"C-ZB-RD1Pv2-DPM", "Candeo"},
};

extern const PreparedDefinition kDef_C_ZB_RD1P_DPM{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-RD1P-DPM", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_RD1P_DPM, .from_zigbee_count=sizeof(kFz_C_ZB_RD1P_DPM)/sizeof(kFz_C_ZB_RD1P_DPM[0]),
    .to_zigbee=kTz_C_ZB_RD1P_DPM, .to_zigbee_count=sizeof(kTz_C_ZB_RD1P_DPM)/sizeof(kTz_C_ZB_RD1P_DPM[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_C_ZB_RD1P_DPM,
    .reports_count=sizeof(kMeterReports_Def_C_ZB_RD1P_DPM)/sizeof(kMeterReports_Def_C_ZB_RD1P_DPM[0]),
    .config_steps=kMeterSteps_Def_C_ZB_RD1P_DPM,
    .config_steps_count=sizeof(kMeterSteps_Def_C_ZB_RD1P_DPM)/sizeof(kMeterSteps_Def_C_ZB_RD1P_DPM[0]),
    .endpoint_map       = kEndpoints_C_ZB_RD1P_DPM,
    .endpoint_map_count = sizeof(kEndpoints_C_ZB_RD1P_DPM)/sizeof(kEndpoints_C_ZB_RD1P_DPM[0]),
    .endpoint_skip_keys = kMeterGlobal_C_ZB_RD1P_DPM,
    .endpoint_skip_keys_count = sizeof(kMeterGlobal_C_ZB_RD1P_DPM)/sizeof(kMeterGlobal_C_ZB_RD1P_DPM[0]),
    .fingerprints=kFp_C_ZB_RD1P_DPM, .fingerprints_count=sizeof(kFp_C_ZB_RD1P_DPM)/sizeof(kFp_C_ZB_RD1P_DPM[0]),
};

}  // namespace zhc::devices::candeo
