// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_quad_power1 — switch with 4 gangs.
// z2m-source: tuya.ts #TS011F_quad_power1
//   m.deviceEndpoints({1..4}) + m.onOff({powerOnBehavior: false, endpointNames 1-4}): bind + onOff {0, 1 h, 0} on 1-4.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_qiutut5y",
};
constexpr Expose kExposes[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_4", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_quad_power1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_quad_power1", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};
}  // namespace zhc::devices::tuya
