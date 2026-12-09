// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Halemeier HA-ZM12/24-4K — per-channel hand port (z2m v26.139.0 parity).
// 4-channel LED driver
// z2m-source: halemeier.ts #HA-ZM12/24-4K
//   m.light({endpointNames: ["l1", "l2", "l3", "l4"]})
//   m.deviceEndpoints({endpoints: {l1: 1, l2: 2, l3: 3, l4: 4}})
//
// Per channel, as z2m names them: state_<label>, brightness_<label>,
// effect_<label> (genIdentify triggerEffect) and power_on_behavior_<label>.
// m.light without configureReporting configures nothing; no bind (W6-T3 removed the port's).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::halemeier {
namespace {
static constexpr const auto& kFz_HA_ZM12_24_4K = ::zhc::shared_tables::kTbl_FzPtr_548986587103;
static constexpr const auto& kTz_HA_ZM12_24_4K = ::zhc::shared_tables::kTbl_TzPtr_38eea61561e7;
constexpr const char* kModels_HA_ZM12_24_4K[] = { "HA-ZM12/24-4K" };

static constexpr const auto& kEndpoints_HA_ZM12_24_4K = ::zhc::shared_tables::kTbl_EndpointLabel_9a8d3146e983;
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;
constexpr auto& kEffects = ::zhc::generic::kIdentifyEffectValues;
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}
#define SETTINGS(l) \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, nullptr, kEffects, \
     sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_HA_ZM12_24_4K[] = {
    CHANNEL("l1"), CHANNEL("l2"), CHANNEL("l3"), CHANNEL("l4"),
    SETTINGS("l1"), SETTINGS("l2"), SETTINGS("l3"), SETTINGS("l4"),
};
#undef CHANNEL
#undef SETTINGS
}  // namespace

extern const PreparedDefinition kDef_HA_ZM12_24_4K{
    .zigbee_models=kModels_HA_ZM12_24_4K, .zigbee_models_count=sizeof(kModels_HA_ZM12_24_4K)/sizeof(kModels_HA_ZM12_24_4K[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HA-ZM12/24-4K", .vendor="Halemeier",
    .meta=nullptr, .exposes=kExposes_HA_ZM12_24_4K, .exposes_count=sizeof(kExposes_HA_ZM12_24_4K)/sizeof(kExposes_HA_ZM12_24_4K[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HA_ZM12_24_4K, .from_zigbee_count=sizeof(kFz_HA_ZM12_24_4K)/sizeof(kFz_HA_ZM12_24_4K[0]),
    .to_zigbee=kTz_HA_ZM12_24_4K, .to_zigbee_count=sizeof(kTz_HA_ZM12_24_4K)/sizeof(kTz_HA_ZM12_24_4K[0]),
    .configure=nullptr, .on_event=nullptr,
        .endpoint_map=kEndpoints_HA_ZM12_24_4K, .endpoint_map_count=sizeof(kEndpoints_HA_ZM12_24_4K)/sizeof(kEndpoints_HA_ZM12_24_4K[0]),
};

}  // namespace zhc::devices::halemeier
