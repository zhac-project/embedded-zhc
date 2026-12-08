// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS000F_power — switch with power monitoring.
// z2m-source: tuya.ts #TS000F_power
//   tuyaBase() + fz on_off / electrical_measurement / metering / tuya power_on_behavior_1 / switch_type; tz on_off /
//   power_on_behavior_1 / switch_type. configure: magic packet; bind genOnOff + 0x0B04 + 0x0702; rmsVoltage {5, 1 h, 5}
//   / rmsCurrent {5, 1 h, 50} / currentSummDelivered {5, 1 h, 257} (no activePower report, = z2m); acCurrentDivisor
//   1000 + metering divisor 100 (pinned here).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_generic/metering.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure saveClusterAttributeKeyValue: acCurrentDivisor 1000, seMetering divisor 100.
constexpr ::zhc::generic::MeterPin kPinRows[] = { {0x0603, 1, 1000, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kPins{kPinRows, sizeof(kPinRows) / sizeof(kPinRows[0])};
constexpr FzConverter kFzElectrical = ::zhc::generic::electrical_measurement_fz(&kPins);
constexpr FzConverter kFzMetering = ::zhc::generic::metering_fz(&kPins);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzElectrical,
    &kFzMetering,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kEnum1[] = { "toggle", "state", "momentary" };
constexpr const char* kModels[] = { "TS000F" };
constexpr const char* kManus[] = {
    "_TZ3000_xkap8wtb",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {1, 0x0B04}, {1, 0x0702} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Aubess", "WHD02"},
};
}  // namespace

extern const PreparedDefinition kDef_TS000F_power{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS000F_power", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
