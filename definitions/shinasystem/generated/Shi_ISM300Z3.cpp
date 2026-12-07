// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Shinasystem ISM300Z3 — per-channel hand port (z2m v26.139.0 parity).
// SiHAS IOT smart inner switch 3 gang
// z2m-source: shinasystem.ts #ISM300Z3
//   m.onOff({endpointNames: ["l1", "l2", "l3"], powerOnBehavior: false}), m.deviceEndpoints({l1: 1, l2: 2, l3: 3})
//   m.enumLookup operation_mode / rf_pairing / switch_3way_mode on genOnOff 0x9000 / 0x9001 / 0x900F (uint8),
//   endpointName "l1"
//
// state_l1..l3; the three settings are read and written on endpoint 1 only (operation_mode_l1, …).
// Configure: m.onOff binds genOnOff and reports onOff {0, 65000, 1} on every channel.
#include "definitions/_generic/_shared.hpp"
#include "definitions/shinasystem/_shared.hpp"

namespace zhc::devices::shinasystem {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kOpModes[] = { {"auto", 0}, {"push", 1}, {"latch", 2} };
constexpr ::zhc::generic::ZclWriteLookup kRfPairing[] = { {"none", 0}, {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr ::zhc::generic::ZclWriteLookup k3Way[] = { {"disable", 0}, {"enable", 1} };
constexpr ::zhc::generic::ZclAttrRow kSettingRows[] = {
    { 0x9000, "operation_mode", 1, kOpModes, sizeof(kOpModes) / sizeof(kOpModes[0]) },
    { 0x9001, "rf_pairing", 1, kRfPairing, sizeof(kRfPairing) / sizeof(kRfPairing[0]) },
    { 0x900F, "switch_3way_mode", 1, k3Way, sizeof(k3Way) / sizeof(k3Way[0]) },
};
constexpr ::zhc::generic::ZclAttrMap kSettingMap{ kSettingRows, sizeof(kSettingRows) / sizeof(kSettingRows[0]) };
// endpointName "l1": z2m decodes the settings from endpoint 1 only.
constexpr FzConverter kFzSettings = [] {
    FzConverter c = ::zhc::generic::zcl_attr_fz("genOnOff", &kSettingMap);
    c.endpoint = 1;
    return c;
}();

const FzConverter* const kFz_ISM300Z3[] = {
    &::zhc::generic::kFzOnOff,
    &kFzSettings,
};
const TzConverter* const kTz_ISM300Z3[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::shinasystem::kTzSihasOperationMode,
    &::zhc::shinasystem::kTzSihasRfPairing,
    &::zhc::shinasystem::kTzSihasSwitch3WayMode,
};
constexpr const char* kModels_ISM300Z3[] = { "ISM300Z3" };

constexpr ::zhc::EndpointLabel kEndpoints_ISM300Z3[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kOpModeValues[] = { "auto", "push", "latch" };
constexpr const char* kRfPairingValues[] = { "none", "l1", "l2", "l3" };
constexpr const char* k3WayValues[] = { "disable", "enable" };
constexpr Expose kExposes_ISM300Z3[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode_l1", ExposeType::Enum, Access::StateSet, nullptr,
     "switch type: \"auto\" - toggle by S/W, \"push\" - for momentary S/W, \"latch\" - sync S/W.", kOpModeValues,
     sizeof(kOpModeValues) / sizeof(kOpModeValues[0])},
    {"rf_pairing_l1", ExposeType::Enum, Access::StateSet, nullptr,
     "Enable RF pairing mode each button l1, l2, l3. It is supported only in repeat mode.", kRfPairingValues,
     sizeof(kRfPairingValues) / sizeof(kRfPairingValues[0])},
    {"switch_3way_mode_l1", ExposeType::Enum, Access::StateSet, nullptr,
     "If the 3-way switch setting is enabled, the 1st and 3rd switches are used. At this time, connect the remote "
     "switch to SW3.", k3WayValues, sizeof(k3WayValues) / sizeof(k3WayValues[0])},
};
constexpr BindingSpec kBindings_ISM300Z3[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006} };
constexpr ReportingSpec kReports_ISM300Z3[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ISM300Z3{
    .zigbee_models=kModels_ISM300Z3, .zigbee_models_count=sizeof(kModels_ISM300Z3)/sizeof(kModels_ISM300Z3[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ISM300Z3", .vendor="Shinasystem",
    .meta=nullptr, .exposes=kExposes_ISM300Z3, .exposes_count=sizeof(kExposes_ISM300Z3)/sizeof(kExposes_ISM300Z3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ISM300Z3, .from_zigbee_count=sizeof(kFz_ISM300Z3)/sizeof(kFz_ISM300Z3[0]),
    .to_zigbee=kTz_ISM300Z3, .to_zigbee_count=sizeof(kTz_ISM300Z3)/sizeof(kTz_ISM300Z3[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ISM300Z3, .bindings_count=sizeof(kBindings_ISM300Z3)/sizeof(kBindings_ISM300Z3[0]),
    .reports=kReports_ISM300Z3, .reports_count=sizeof(kReports_ISM300Z3)/sizeof(kReports_ISM300Z3[0]),
    .endpoint_map=kEndpoints_ISM300Z3, .endpoint_map_count=sizeof(kEndpoints_ISM300Z3)/sizeof(kEndpoints_ISM300Z3[0]),
};

}  // namespace zhc::devices::shinasystem
