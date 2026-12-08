// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Nous A11Z — hand-rewritten from z2m.
// 3-channel power strip with total energy monitoring (TS011F, _TZ3210_6cmeijtd).
// z2m-source: nous.ts #A11Z
//   m.deviceEndpoints({l1: 1, l2: 2, l3: 3}), tuya.clusters.addTuyaCommonPrivateCluster(),
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({powerOnBehavior2, onOffCountdown, indicatorMode, childLock,
//                                switchTypeButton, endpoints: ["l1", "l2", "l3"]})
//   m.electricityMeter({current / 1000, voltage, power, energy / 100,
//                       fzElectricalMeasurement: tuya.fz.TS011F_electrical_measurement})
//   m.identify(); meta {multiEndpoint, multiEndpointSkip: [energy, current, voltage, power]}
//   configure: tuya.configureMagicPacket.
//
// Per outlet: state_lN, countdown_lN (genOnOff onTime / offWaitTime, set by onWithTimedOff) and
// power_on_behavior_lN (manuSpecificTuya3 0xD010, as z2m's power_on_behavior_2 fz postfixes it).
// Device-wide and bare: switch_type_button (0xD030 release / press), indicator_mode (genOnOff
// 0x8001), child_lock (0x8000) and the meter on endpoint 1. The magic packet goes after the binds
// (hub order). electricityMeter's reporting (divisor-dependent changes) is not ported, nor
// TS011F_electrical_measurement's 5 s hold-back of a zero reading; identify is a round-level class.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::nous {
namespace {
const FzConverter* const kFz_A11Z[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSwitchTypeButton,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaChildLock,
    &::zhc::tuya::kFzTuyaPlugElectrical,
    &::zhc::tuya::kFzTuyaPlugMetering,
};
const TzConverter* const kTz_A11Z[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchTypeButton,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const char* kModels_A11Z[] = { "TS011F" };
constexpr const char* kManus_A11Z[] = { "_TZ3210_6cmeijtd" };
constexpr ::zhc::EndpointLabel kEndpoints_A11Z[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kSkip_A11Z[] = {
    "energy", "current", "voltage", "power", "switch_type_button", "indicator_mode", "child_lock",
};
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kSwitchTypeButton[] = { "release", "press" };
constexpr const char* kIndicatorOpts[] = { "off", "off/on", "on/off", "on" };
// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define OUTLET(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"countdown_" l, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, \
     0, 43200, 1}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExp_A11Z[] = {
    OUTLET("l1"), OUTLET("l2"), OUTLET("l3"),
    {"switch_type_button", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypeButton,
     sizeof(kSwitchTypeButton) / sizeof(kSwitchTypeButton[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kIndicatorOpts,
     sizeof(kIndicatorOpts) / sizeof(kIndicatorOpts[0]), ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
    {"power",   ExposeType::Numeric, Access::State, "W",   nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V",   nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A",   nullptr, nullptr, 0},
    {"energy",  ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
#undef OUTLET
constexpr BindingSpec kBind_A11Z[] = {
    { 1, 0x0006 },  // genOnOff EP1
    { 2, 0x0006 },  // genOnOff EP2
    { 3, 0x0006 },  // genOnOff EP3
    ZHC_METER_BIND,
};
constexpr ReportingSpec kMeterReports_Def_A11Z[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 5),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 10),
};
constexpr ConfigStep kMeterSteps_Def_A11Z[] = {
    {::zhc::ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs,
     sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0},   // = kConfigStepsTuyaMagicPacket (tuyaBase configure)
};
}  // namespace

extern const PreparedDefinition kDef_A11Z{
    .zigbee_models=kModels_A11Z, .zigbee_models_count=sizeof(kModels_A11Z)/sizeof(kModels_A11Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_A11Z, .manufacturer_names_count=sizeof(kManus_A11Z)/sizeof(kManus_A11Z[0]),
    .model="A11Z", .vendor="Nous",
    .meta=nullptr, .exposes=kExp_A11Z, .exposes_count=sizeof(kExp_A11Z)/sizeof(kExp_A11Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_A11Z, .from_zigbee_count=sizeof(kFz_A11Z)/sizeof(kFz_A11Z[0]),
    .to_zigbee=kTz_A11Z, .to_zigbee_count=sizeof(kTz_A11Z)/sizeof(kTz_A11Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_A11Z, .bindings_count=sizeof(kBind_A11Z)/sizeof(kBind_A11Z[0]),
    .bindings_optional_count=2,
    .reports=kMeterReports_Def_A11Z,
    .reports_count=sizeof(kMeterReports_Def_A11Z)/sizeof(kMeterReports_Def_A11Z[0]),
    .config_steps=kMeterSteps_Def_A11Z,
    .config_steps_count=sizeof(kMeterSteps_Def_A11Z)/sizeof(kMeterSteps_Def_A11Z[0]),
    .endpoint_map=kEndpoints_A11Z, .endpoint_map_count=sizeof(kEndpoints_A11Z)/sizeof(kEndpoints_A11Z[0]),
    .endpoint_skip_keys=kSkip_A11Z, .endpoint_skip_keys_count=sizeof(kSkip_A11Z)/sizeof(kSkip_A11Z[0]),
};

}  // namespace zhc::devices::nous
