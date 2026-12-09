// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Schneider Electric CCTFR6000 Wiser underfloor heating controller,
// graduated from the generated on/off copy (white labels CCTFR6600 / CCTFR6610).
// z2m-source: schneider_electric.ts #CCTFR6000
//   m.deviceEndpoints({endpoints: {"1": 1, … "8": 8}}), addCycleTimeCluster(),
//   m.onOff({powerOnBehavior: false, endpointNames: ["1".."8"]}),
//   m.numeric demand_percentage / cycle_time on schneiderCycleTime (0xFF16, manufacturer 0x105E) per channel
//
// Each channel (endpoints 1-8) is its own key: state_N, demand_percentage_N (0-100 %), cycle_time_N
// (300-3200 s). Configure: genOnOff bound and onOff {0, 65000, 1} reported on every channel.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::schneider {
namespace {
constexpr std::uint16_t kSchneiderManu = 0x105E;
constexpr ::zhc::generic::ZclAttrRow kCycleRows[] = { { 0x0000, "demand_percentage" }, { 0x0010, "cycle_time" } };
constexpr ::zhc::generic::ZclAttrMap kCycleMap{ kCycleRows, 2, kSchneiderManu };
constexpr FzConverter kFzCycle = ::zhc::generic::zcl_attr_fz("schneiderCycleTime", &kCycleMap);
constexpr ::zhc::generic::ZclWriteSpec kDemandSpec{"demand_percentage", 0x0000, 0x20, kSchneiderManu, nullptr, 0, 0, 1, INT32_MIN, 100};
constexpr ::zhc::generic::ZclWriteSpec kCycleSpec{ "cycle_time", 0x0010, 0x21, kSchneiderManu, nullptr, 0 };
constexpr TzConverter kTzDemand = ::zhc::generic::zcl_write_tz("schneiderCycleTime", 0xFF16, &kDemandSpec);
constexpr TzConverter kTzCycle = ::zhc::generic::zcl_write_tz("schneiderCycleTime", 0xFF16, &kCycleSpec);
const FzConverter* const kFz_CCTFR6000[] = {
    &::zhc::generic::kFzOnOff,
    &kFzCycle,
};
const TzConverter* const kTz_CCTFR6000[] = {
    &::zhc::generic::kTzOnOff,
    &kTzDemand,
    &kTzCycle,
};
constexpr const char* kModels_CCTFR6000[] = { "UFH" };
constexpr ::zhc::EndpointLabel kEndpoints_CCTFR6000[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8} };
constexpr Expose kExposes_CCTFR6000[] = {
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"demand_percentage_1", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_2", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_3", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_4", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_5", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_6", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_7", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"demand_percentage_8", ExposeType::Numeric, Access::StateSet, "%", "Heating demand as share of the cycle time; the relay only closes while the channel is ON and the demand is above 0", nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"cycle_time_1", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_2", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_3", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_4", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_5", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_6", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_7", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
    {"cycle_time_8", ExposeType::Numeric, Access::StateSet, "s", "Length of the time-proportional switching cycle", nullptr, 0, ExposeCategory::Config, 300, 3200, 1},
};
constexpr BindingSpec kBindings_CCTFR6000[] = { {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006}, {6, 0x0006}, {7, 0x0006}, {8, 0x0006} };
constexpr ReportingSpec kReports_CCTFR6000[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {6, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {7, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {8, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr WhiteLabel kWhiteLabels_CCTFR6000[] = { {"Schneider Electric", "CCTFR6600"}, {"Schneider Electric", "CCTFR6610"} };
}  // namespace

extern const PreparedDefinition kDefSchneider_CCTFR6000{
    .zigbee_models=kModels_CCTFR6000, .zigbee_models_count=sizeof(kModels_CCTFR6000)/sizeof(kModels_CCTFR6000[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CCTFR6000", .vendor="Schneider",
    .meta=nullptr, .exposes=kExposes_CCTFR6000, .exposes_count=sizeof(kExposes_CCTFR6000)/sizeof(kExposes_CCTFR6000[0]),
    .white_labels=kWhiteLabels_CCTFR6000, .white_labels_count=sizeof(kWhiteLabels_CCTFR6000)/sizeof(kWhiteLabels_CCTFR6000[0]),
    .from_zigbee=kFz_CCTFR6000, .from_zigbee_count=sizeof(kFz_CCTFR6000)/sizeof(kFz_CCTFR6000[0]),
    .to_zigbee=kTz_CCTFR6000, .to_zigbee_count=sizeof(kTz_CCTFR6000)/sizeof(kTz_CCTFR6000[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_CCTFR6000, .bindings_count=sizeof(kBindings_CCTFR6000)/sizeof(kBindings_CCTFR6000[0]),
    .reports=kReports_CCTFR6000, .reports_count=sizeof(kReports_CCTFR6000)/sizeof(kReports_CCTFR6000[0]),
    .endpoint_map=kEndpoints_CCTFR6000, .endpoint_map_count=sizeof(kEndpoints_CCTFR6000)/sizeof(kEndpoints_CCTFR6000[0]),
};

}  // namespace zhc::devices::schneider
