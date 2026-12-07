// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Makegood MG-GPO01 — graduated from generated/.
// Double Zigbee power point
// z2m-source: makegood.ts #MG-GPO01
//   fingerprint TS011F _TZ3210_bep7ccew, _TZ3210_qlmnxmac (Melery white label)
//   m.deviceEndpoints({right: 1, left: 2}), m.identify(), tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({endpoints: ["right", "left"], powerOutageMemory, indicatorMode, childLock,
//                                onOffCountdown, electricalMeasurements})
//   meta {multiEndpoint, multiEndpointSkip: [power, current, voltage, energy]}
//   configure: tuya.configureMagicPacket; bind genOnOff + haElectricalMeasurement + seMetering on 1;
//              onOff(1); rmsVoltage / rmsCurrent / activePower {5, 3600, 1}, currentSummDelivered
//              {5, 3600, 5}; bind genOnOff on 2; saves acCurrentDivisor 1000, seMetering divisor 100.
//
// state_<side> and countdown_<side> (genOnOff onTime / offWaitTime, set by onWithTimedOff) per
// socket; power_outage_memory, indicator_mode, child_lock and the meter (endpoint 1) bare, as z2m
// exposes them. identify is a round-level class; z2m's fz.power_on_behavior here feeds a key it
// never exposes. The hub sends the magic packet after the binds and reports.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::makegood {
namespace {
const FzConverter* const kFz_MG_GPO01[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaChildLock,
    &::zhc::tuya::kFzTuyaPlugElectrical,
    &::zhc::tuya::kFzTuyaPlugMetering,
};
const TzConverter* const kTz_MG_GPO01[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const char* kModels_MG_GPO01[] = { "TS011F" };
constexpr const char* kManus_MG_GPO01[] = { "_TZ3210_bep7ccew", "_TZ3210_qlmnxmac" };

constexpr ::zhc::EndpointLabel kEndpoints_MG_GPO01[] = { {"right", 1}, {"left", 2} };
constexpr const char* kSkip_MG_GPO01[] = {
    "power", "current", "voltage", "energy", "power_outage_memory", "indicator_mode", "child_lock",
};
constexpr const char* kPomOpts[] = { "on", "off", "restore" };
constexpr const char* kIndicatorOpts[] = { "off", "off/on", "on/off", "on" };
// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define GPO_COUNTDOWN(name) \
    {name, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1}
constexpr Expose kExposes_MG_GPO01[] = {
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    GPO_COUNTDOWN("countdown_right"),
    GPO_COUNTDOWN("countdown_left"),
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage",
     kPomOpts, sizeof(kPomOpts) / sizeof(kPomOpts[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode",
     kIndicatorOpts, sizeof(kIndicatorOpts) / sizeof(kIndicatorOpts[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
};
#undef GPO_COUNTDOWN
constexpr BindingSpec kBindings_MG_GPO01[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0006} };
constexpr ReportingSpec kReports_MG_GPO01[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},      // onOff
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 1, 0},      // rmsVoltage
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 1, 0},      // rmsCurrent
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},      // activePower
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 5, 0},      // currentSummDelivered
};
}  // namespace

extern const PreparedDefinition kDef_MG_GPO01{
    .zigbee_models=kModels_MG_GPO01, .zigbee_models_count=sizeof(kModels_MG_GPO01)/sizeof(kModels_MG_GPO01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_MG_GPO01, .manufacturer_names_count=sizeof(kManus_MG_GPO01)/sizeof(kManus_MG_GPO01[0]),
    .model="MG-GPO01", .vendor="Makegood",
    .meta=nullptr, .exposes=kExposes_MG_GPO01, .exposes_count=sizeof(kExposes_MG_GPO01)/sizeof(kExposes_MG_GPO01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_MG_GPO01, .from_zigbee_count=sizeof(kFz_MG_GPO01)/sizeof(kFz_MG_GPO01[0]),
    .to_zigbee=kTz_MG_GPO01, .to_zigbee_count=sizeof(kTz_MG_GPO01)/sizeof(kTz_MG_GPO01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_MG_GPO01, .bindings_count=sizeof(kBindings_MG_GPO01)/sizeof(kBindings_MG_GPO01[0]),
    .reports=kReports_MG_GPO01, .reports_count=sizeof(kReports_MG_GPO01)/sizeof(kReports_MG_GPO01[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_MG_GPO01, .endpoint_map_count=sizeof(kEndpoints_MG_GPO01)/sizeof(kEndpoints_MG_GPO01[0]),
    .endpoint_skip_keys=kSkip_MG_GPO01, .endpoint_skip_keys_count=sizeof(kSkip_MG_GPO01)/sizeof(kSkip_MG_GPO01[0]),
};

}  // namespace zhc::devices::makegood
