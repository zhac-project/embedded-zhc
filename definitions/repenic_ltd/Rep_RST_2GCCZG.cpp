// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Repenic Ltd. RST-2GCCZG 2-channel smart plug with power monitoring (new in z2m
// v26.139.0). Endpoints l1 / l2: state, power_on_behavior and the electricity meter (power,
// current, energy) per channel. voltage stays a single bare key (always-global in this library;
// z2m suffixes voltage_l1 / voltage_l2).
// Binds genOnOff / seMetering / haElectricalMeasurement per channel and reports onOff (0 / 3600);
// the metering reports z2m scales by the device's divisors are left to the device defaults.
// z2m-source: repenic_ltd.ts #RST-2GCCZG.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::repenic_ltd {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzPowerOnBehavior1, &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kPob[] = { "off", "on", "toggle", "previous" };
#define RST_CHANNEL(L)                                                                                      \
    {"state_" L, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},                       \
    {"power_on_behavior_" L, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,                    \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},                                               \
    {"power_" L, ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},                             \
    {"current_" L, ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},                           \
    {"energy_" L, ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0}
constexpr Expose kExp[] = {
    RST_CHANNEL("l1"), RST_CHANNEL("l2"),
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};
#undef RST_CHANNEL
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_9c24416d8ce1;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_7edb2dd37146;
constexpr const char* kModels[] = { "RST-2GCCZG" };
static constexpr const auto& kMeterSteps_Def_RST_2GCCZG = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_RST_2GCCZG{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RST-2GCCZG", .vendor="RepenicLtd",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_RST_2GCCZG,
    .config_steps_count=sizeof(kMeterSteps_Def_RST_2GCCZG)/sizeof(kMeterSteps_Def_RST_2GCCZG[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::repenic_ltd
