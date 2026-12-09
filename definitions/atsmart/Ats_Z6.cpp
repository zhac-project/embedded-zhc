// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Atsmart Z6 — per-channel hand port (z2m v26.139.0 parity).
// 3 gang smart wall switch (no neutral wire)
// z2m-source: atsmart.ts #Z6
//   m.deviceEndpoints({endpoints: {left: 1, center: 2, right: 3}})
//   m.onOff({endpointNames: ["left", "center", "right"]})
//
// Each channel is its own key, as z2m names it: state_<label> and power_on_behavior_<label>.
// Configure: onOff's setupAttributes binds genOnOff and reports onOff {0, 65000, 1} on every
// channel endpoint it finds. One definition covers Z601-Z604 and z2m does not tell their gang
// counts apart, so the center / right rows (endpoints 2 / 3) are optional: a model without
// them still gets the left gang configured.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::atsmart {
namespace {
static constexpr const auto& kFz_Z6 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_Z6 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_Z6[] = { "Z601", "Z602", "Z603", "Z604" };

static constexpr const auto& kEndpoints_Z6 = ::zhc::shared_tables::kTbl_EndpointLabel_cf64c38ebd0f;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr Expose kExposes_Z6[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior_left", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_center", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
    {"power_on_behavior_right", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_Z6 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;   // 2 / 3 optional
constexpr std::uint8_t kOptionalBinds_Z6 = 2;
constexpr ReportingSpec kReports_Z6[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0, kReportFlagOptional},
};
}  // namespace

extern const PreparedDefinition kDef_Z6{
    .zigbee_models=kModels_Z6, .zigbee_models_count=sizeof(kModels_Z6)/sizeof(kModels_Z6[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Z6", .vendor="Atsmart",
    .meta=nullptr, .exposes=kExposes_Z6, .exposes_count=sizeof(kExposes_Z6)/sizeof(kExposes_Z6[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_Z6, .from_zigbee_count=sizeof(kFz_Z6)/sizeof(kFz_Z6[0]),
    .to_zigbee=kTz_Z6, .to_zigbee_count=sizeof(kTz_Z6)/sizeof(kTz_Z6[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_Z6, .bindings_count=sizeof(kBindings_Z6)/sizeof(kBindings_Z6[0]),
    .bindings_optional_count=kOptionalBinds_Z6,
    .reports=kReports_Z6, .reports_count=sizeof(kReports_Z6)/sizeof(kReports_Z6[0]),
    .endpoint_map=kEndpoints_Z6, .endpoint_map_count=sizeof(kEndpoints_Z6)/sizeof(kEndpoints_Z6[0]),
};

}  // namespace zhc::devices::atsmart
