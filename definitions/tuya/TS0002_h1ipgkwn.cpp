// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya `_TZ3000_h1ipgkwn` 2-channel USB switch (TS0002 / _TZ3000_h1ipgkwn, _tas0zemd, _iwtv2jwo). Its
// generated copies were neutered stubs, so these fell to the bare TS0002 definition.
// z2m-source: tuya.ts #_TZ3000_h1ipgkwn
//   m.deviceEndpoints({l1: 1, l2: 2}), m.onOff({powerOnBehavior: true, endpointNames: ["l1", "l2"]})
//   configure (m.onOff): bind genOnOff + onOff {0, MAX, 1} on each endpoint. No tuyaBase: no magic packet.
//
// state_l1 / state_l2 and power_on_behavior_l1 / _l2 (genOnOff startUpOnOff 0x4003, off / on / toggle /
// previous). Not ported: m.onOff's startUpOnOff read and configureSetPowerSourceWhenUnknown.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels[] = { "TS0002" };
constexpr const char* kManus[] = { "_TZ3000_h1ipgkwn", "_TZ3000_tas0zemd", "_TZ3000_iwtv2jwo" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_2233c4d42053;
constexpr WhiteLabel kWhiteLabels[] = { {"Hej", "BDS03G2"} };
}  // namespace

extern const PreparedDefinition kDef_TS0002_h1ipgkwn{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="_TZ3000_h1ipgkwn", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
