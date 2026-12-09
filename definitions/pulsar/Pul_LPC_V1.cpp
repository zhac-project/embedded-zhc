// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Pulsar LLC LPC-V1 leak protection controller
// (z2m v26.92.0 parity, added v26.82.0).
// z2m-source: pulsar.ts #LPC-V1
//   m.iasZoneAlarm({zoneType: "water_leak", zoneAttributes: ["alarm_1", "alarm_2", "tamper", "battery_low"]})
//   m.deviceEndpoints({endpoints: {"2": 2, "3": 3, "4": 4, "5": 5}})
//   m.onOff({endpointNames: ["2", "3", "4", "5"], powerOnBehavior: false})
//
// Two halves: an IAS Zone water-leak sensor and four relay outputs on endpoints 2..5 that drive
// the shut-off valves. With both alarm bits in zoneAttributes z2m splits the alarm into
// water_leak_alarm_1 (zoneStatus bit 0) and water_leak_alarm_2 (bit 1), next to tamper /
// battery_low. Each output is state_<endpoint>. Configure: onOff binds genOnOff and reports onOff
// {0, 65000, 1} on 2-5. z2m binds no ssIasZone: herdsman enrols the zone at interview (CIE address
// write + enroll response). The port's optional ssIasZone bind stays until the hub's interview
// enrolment (C11) is HW-verified — Safety device, W6-T3 fix round 1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::pulsar {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasWaterLeakAlarm1,
    &::zhc::generic::kFzIasWaterLeakAlarm2,
    &::zhc::generic::kFzOnOff,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels[] = { "LPC-V1" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5} };
constexpr const char* kSkip[] = { "water_leak_alarm_1", "water_leak_alarm_2" };
constexpr Expose kExposes[] = {
    {"water_leak_alarm_1", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak (alarm_1)", nullptr, 0},
    {"water_leak_alarm_2", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak (alarm_2)", nullptr, 0},
    {"tamper",      ExposeType::Binary, Access::State,    nullptr, "Tamper detected",     nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State,    nullptr, "Battery low",         nullptr, 0},
    {"state_2",     ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_3",     ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_4",     ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_5",     ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings[] = {
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
    {5, 0x0006},
    {1, 0x0500},  // ssIasZone — optional; kept until the hub enrols IAS zones at interview (C11), W6-T3 fix 1
};
constexpr ReportingSpec kReports[] = {
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_LPC_V1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="LPC-V1", .vendor="Pulsar LLC",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .bindings_optional_count=1,
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::pulsar
