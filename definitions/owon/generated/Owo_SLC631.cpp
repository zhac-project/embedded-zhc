// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Owon SLC631 — auto-generated.
// Smart plug with doorbell press indicator
// z2m-source: owon.ts #SLC631
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3}})
//   m.onOff({endpointNames: ["l1", "l2", "l3"], powerOnBehavior: false})
//   m.iasZoneAlarm({zoneType: "contact", zoneAttributes: ["alarm_2"]})
//   configure: if endpoint 2 exists, bind ssIasZone on it and write its iasCieAddr.
//
// state_l1 / state_l2 / state_l3 per channel; `contact` = !alarm_2 (zoneType contact inverts),
// device-wide and bare, nothing else from the zone (the port also published tamper / battery_low,
// which z2m leaves out). Configure: onOff binds genOnOff and reports onOff {0, 65000, 1} on 1-3;
// the ssIasZone bind on 2 is optional (z2m skips it when the device has no endpoint 2). The
// iasCieAddr write is the hub's own IAS enrolment.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::owon {
namespace {
const FzConverter* const kFz_SLC631[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzIasContactAlarm2Only,
};
const TzConverter* const kTz_SLC631[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_SLC631[] = { "SLC631" };
constexpr ::zhc::EndpointLabel kEndpoints_SLC631[] = { {"l1", 1}, {"l2", 2}, {"l3", 3} };
constexpr const char* kSkip_SLC631[] = { "contact" };
constexpr Expose kExposes_SLC631[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"contact",  ExposeType::Binary, Access::State,    nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_SLC631[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {2, 0x0500},  // ssIasZone — optional (the last bindings_optional_count rows)
};
constexpr ReportingSpec kReports_SLC631[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_SLC631{
    .zigbee_models=kModels_SLC631, .zigbee_models_count=sizeof(kModels_SLC631)/sizeof(kModels_SLC631[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SLC631", .vendor="Owon",
    .meta=nullptr, .exposes=kExposes_SLC631, .exposes_count=sizeof(kExposes_SLC631)/sizeof(kExposes_SLC631[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SLC631, .from_zigbee_count=sizeof(kFz_SLC631)/sizeof(kFz_SLC631[0]),
    .to_zigbee=kTz_SLC631, .to_zigbee_count=sizeof(kTz_SLC631)/sizeof(kTz_SLC631[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SLC631, .bindings_count=sizeof(kBindings_SLC631)/sizeof(kBindings_SLC631[0]),
    .bindings_optional_count=1,
    .reports=kReports_SLC631, .reports_count=sizeof(kReports_SLC631)/sizeof(kReports_SLC631[0]),
    .endpoint_map=kEndpoints_SLC631, .endpoint_map_count=sizeof(kEndpoints_SLC631)/sizeof(kEndpoints_SLC631[0]),
    .endpoint_skip_keys=kSkip_SLC631, .endpoint_skip_keys_count=sizeof(kSkip_SLC631)/sizeof(kSkip_SLC631[0]),
};

}  // namespace zhc::devices::owon
