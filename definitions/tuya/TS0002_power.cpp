// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0002_power — 2 gang switch with power monitoring.
// z2m-source: tuya.ts #TS0002_power
//   tuyaBase() + tuyaOnOff({switchType, endpoints: [l1, l2], electricalMeasurements, onOffCountdown})
//   endpoint {l1: 1, l2: 2}, meta multiEndpointSkip [energy, current, voltage, power]
//   configure: read genBasic (= the magic packet read); bind genOnOff + haElectricalMeasurement + seMetering
//   on 1, reporting rmsVoltage {5, 1 h, 5} / rmsCurrent {5, 1 h, 50} / activePower {5, 1 h, 10} /
//   currentSummDelivered {5, 1 h, 257} on 1, acCurrentDivisor 1000 and metering divisor 100 saved (pinned
//   here); bind genOnOff on 2.
// power_on_behavior bare (tuyaOnOff's default power_on_behavior_1, genOnOff 0x8002); countdown per gang.
// Not ported: configureSetPowerSourceWhenUnknown.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure saveClusterAttributeKeyValue: acCurrentDivisor 1000, seMetering divisor 100.
constexpr ::zhc::generic::MeterPin kPinRows[] = { {0x0603, 1, 1000, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kPins{kPinRows, sizeof(kPinRows) / sizeof(kPinRows[0])};
constexpr FzConverter kFzElectrical = ::zhc::generic::electrical_measurement_fz(&kPins);
constexpr FzConverter kFzMetering = ::zhc::generic::metering_fz(&kPins);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
    &kFzElectrical,
    &kFzMetering,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kModels[] = { "TS0002" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kManus[] = {
    "_TZ3000_aaifmpuq", "_TZ3000_irrmjcgi", "_TZ3000_huvxrx4i", "_TZ3000_pxfjrzyj", "_TZ3000_hopb2kjm",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
};
constexpr const char* kSkip[] = { "current", "energy", "power", "power_on_behavior", "switch_type", "voltage" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0006} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Tuya", "XSH01B"},
    {"Nous", "B3Z"},
};
}  // namespace

#define DEF_TS0002_POWER(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0002_power", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]), \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=skip_, .endpoint_skip_keys_count=skip_count_, \
    };
DEF_TS0002_POWER(kDef_TS0002_power, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
#undef DEF_TS0002_POWER
}  // namespace zhc::devices::tuya
