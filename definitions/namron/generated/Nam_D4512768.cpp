// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Namron 4512768 — auto-generated.
// Zigbee 2 channel switch
// z2m-source: namron.ts #4512768
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}})
//   m.onOff({endpointNames: ["l1", "l2"]})
//   m.electricityMeter({endpointNames: ["l1", "l2"]})
//
// Each channel is its own key, as z2m names it: state_<label>, power_on_behavior_<label> and the
// meter (power / voltage / current / energy) per channel, voltage too (endpoint_suffix_globals
// takes it out of the device-global list).
// Configure: onOff binds genOnOff and reports onOff {0, 65000, 1} on both channels; the meter
// (electricityMeter) binds, reads each endpoint's acPower / acCurrent / acVoltage and seMetering
// multiplier / divisor and reports on every endpoint that lists the cluster, and the decoders scale
// each channel by its own pairs (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::namron {
namespace {
static constexpr const auto& kFz_D4512768 = ::zhc::shared_tables::kTbl_FzPtr_350728e09be3;
static constexpr const auto& kTz_D4512768 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_D4512768[] = { "4512768" };
static constexpr const auto& kEndpoints_D4512768 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"power_" l, ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0}, \
    {"voltage_" l, ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0}, \
    {"current_" l, ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0}, \
    {"energy_" l, ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0}
constexpr Expose kExposes_D4512768[] = { CHANNEL("l1"), CHANNEL("l2") };
#undef CHANNEL
static constexpr const auto& kBindings_D4512768 = ::zhc::shared_tables::kTbl_BindingSpec_9c24416d8ce1;
static constexpr const auto& kReports_D4512768 = ::zhc::shared_tables::kTbl_ReportingSpec_bfab3a8a009a;
static constexpr const auto& kSteps_D4512768 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_D4512768{
    .zigbee_models=kModels_D4512768, .zigbee_models_count=sizeof(kModels_D4512768)/sizeof(kModels_D4512768[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4512768", .vendor="Namron",
    .meta=nullptr, .exposes=kExposes_D4512768, .exposes_count=sizeof(kExposes_D4512768)/sizeof(kExposes_D4512768[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D4512768, .from_zigbee_count=sizeof(kFz_D4512768)/sizeof(kFz_D4512768[0]),
    .to_zigbee=kTz_D4512768, .to_zigbee_count=sizeof(kTz_D4512768)/sizeof(kTz_D4512768[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D4512768, .bindings_count=sizeof(kBindings_D4512768)/sizeof(kBindings_D4512768[0]),
    .bindings_optional_count=2,
    .reports=kReports_D4512768, .reports_count=sizeof(kReports_D4512768)/sizeof(kReports_D4512768[0]),
    .config_steps=kSteps_D4512768, .config_steps_count=sizeof(kSteps_D4512768)/sizeof(kSteps_D4512768[0]),
    .endpoint_map=kEndpoints_D4512768, .endpoint_map_count=sizeof(kEndpoints_D4512768)/sizeof(kEndpoints_D4512768[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
};

}  // namespace zhc::devices::namron
