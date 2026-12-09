// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Spotmau SP-PS3-02 — per-channel hand port (z2m v26.139.0 parity).
// Smart wall switch - 3 gang
// z2m-source: spotmau.ts #SP-PS3-02
//   m.deviceEndpoints({endpoints: {left: 16, center: 17, right: 18}}), m.onOff({endpointNames})
//
// Per channel: state_<label> and power_on_behavior_<label>. Configure: m.onOff binds genOnOff and
// reports onOff {0, 65000, 1} on every channel (the port bound endpoint 1, which the switch has not
// got for its relays).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::spotmau {
namespace {
static constexpr const auto& kFz_SP_PS3_02 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_SP_PS3_02 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_SP_PS3_02[] = { "1719SP-PS3-02" };

static constexpr const auto& kEndpoints_SP_PS3_02 = ::zhc::shared_tables::kTbl_EndpointLabel_fac4c62c6ab9;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_SP_PS3_02[] = {CHANNEL("left"), CHANNEL("center"), CHANNEL("right")};
#undef CHANNEL
static constexpr const auto& kBindings_SP_PS3_02 = ::zhc::shared_tables::kTbl_BindingSpec_7f4cd19b1134;
static constexpr const auto& kReports_SP_PS3_02 = ::zhc::shared_tables::kTbl_ReportingSpec_10815a91b10a;
}  // namespace

extern const PreparedDefinition kDef_SP_PS3_02{
    .zigbee_models=kModels_SP_PS3_02, .zigbee_models_count=sizeof(kModels_SP_PS3_02)/sizeof(kModels_SP_PS3_02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SP-PS3-02", .vendor="Spotmau",
    .meta=nullptr, .exposes=kExposes_SP_PS3_02, .exposes_count=sizeof(kExposes_SP_PS3_02)/sizeof(kExposes_SP_PS3_02[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SP_PS3_02, .from_zigbee_count=sizeof(kFz_SP_PS3_02)/sizeof(kFz_SP_PS3_02[0]),
    .to_zigbee=kTz_SP_PS3_02, .to_zigbee_count=sizeof(kTz_SP_PS3_02)/sizeof(kTz_SP_PS3_02[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SP_PS3_02, .bindings_count=sizeof(kBindings_SP_PS3_02)/sizeof(kBindings_SP_PS3_02[0]),
    .reports=kReports_SP_PS3_02, .reports_count=sizeof(kReports_SP_PS3_02)/sizeof(kReports_SP_PS3_02[0]),
    .endpoint_map=kEndpoints_SP_PS3_02, .endpoint_map_count=sizeof(kEndpoints_SP_PS3_02)/sizeof(kEndpoints_SP_PS3_02[0]),
    .default_endpoint=16,   // a key without a channel goes to the first one (no endpoint 1 relay)
};

}  // namespace zhc::devices::spotmau
