// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Samotech SM308-2CH — graduated 2026-06-10.
// Zigbee 2 channel in wall switch
// z2m-source: samotech.ts #SM308-2CH
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2}}), m.onOff({endpointNames: ["l1", "l2"]}),
//   m.electricityMeter(), meta {multiEndpointSkip: ["power", "energy", "voltage", "current"]}
//
// state_lN / power_on_behavior_lN per relay; the meter (seMetering + haElectricalMeasurement,
// electricityMeter cluster "both") is device-wide and bare. Configure: genOnOff bound + onOff
// {0, 65000, 1} on 1 / 2; the meter binds, reads its multiplier / divisor pairs and reports on every
// endpoint that lists the cluster, and the decoders scale by those pairs (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::samotech {
namespace {
static constexpr const auto& kFz_SM308_2CH = ::zhc::shared_tables::kTbl_FzPtr_350728e09be3;
static constexpr const auto& kTz_SM308_2CH = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SM308_2CH[] = { "SM308-2CH" };
static constexpr const auto& kEndpoints_SM308_2CH = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip_SM308_2CH[] = { "power", "energy", "voltage", "current" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_SM308_2CH[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
static constexpr const auto& kBindings_SM308_2CH = ::zhc::shared_tables::kTbl_BindingSpec_9c24416d8ce1;   // meter optional
static constexpr const auto& kReports_SM308_2CH = ::zhc::shared_tables::kTbl_ReportingSpec_bfab3a8a009a;
static constexpr const auto& kSteps_SM308_2CH = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_SM308_2CH{
    .zigbee_models=kModels_SM308_2CH, .zigbee_models_count=sizeof(kModels_SM308_2CH)/sizeof(kModels_SM308_2CH[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SM308-2CH", .vendor="Samotech",
    .meta=nullptr, .exposes=kExposes_SM308_2CH, .exposes_count=sizeof(kExposes_SM308_2CH)/sizeof(kExposes_SM308_2CH[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SM308_2CH, .from_zigbee_count=sizeof(kFz_SM308_2CH)/sizeof(kFz_SM308_2CH[0]),
    .to_zigbee=kTz_SM308_2CH, .to_zigbee_count=sizeof(kTz_SM308_2CH)/sizeof(kTz_SM308_2CH[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SM308_2CH, .bindings_count=sizeof(kBindings_SM308_2CH)/sizeof(kBindings_SM308_2CH[0]),
    .bindings_optional_count=2,
    .reports=kReports_SM308_2CH, .reports_count=sizeof(kReports_SM308_2CH)/sizeof(kReports_SM308_2CH[0]),
    .config_steps=kSteps_SM308_2CH, .config_steps_count=sizeof(kSteps_SM308_2CH)/sizeof(kSteps_SM308_2CH[0]),
    .endpoint_map=kEndpoints_SM308_2CH, .endpoint_map_count=sizeof(kEndpoints_SM308_2CH)/sizeof(kEndpoints_SM308_2CH[0]),
    .endpoint_skip_keys=kSkip_SM308_2CH, .endpoint_skip_keys_count=sizeof(kSkip_SM308_2CH)/sizeof(kSkip_SM308_2CH[0]),
};

}  // namespace zhc::devices::samotech
