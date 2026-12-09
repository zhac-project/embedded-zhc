// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Orvibo T21W2Z — uses orvibo/_shared.
// Smart light switch - 2 gang
// z2m-source: orvibo.ts #T21W2Z.
#include "definitions/_generic/_shared.hpp"
#include "definitions/orvibo/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::orvibo {
namespace {
static constexpr const auto& kFz_T21W2Z = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
const TzConverter* const kTz_T21W2Z[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::orvibo::kTzOrviboPowerOnBehavior,
};
constexpr const char* kModels_T21W2Z[] = { "074b3ffba5a045b7afd94c47079dd553" };

static constexpr const auto& kEndpoints_T21W2Z = ::zhc::shared_tables::kTbl_EndpointLabel_c4892391eaba;

}  // namespace

constexpr const char* kEnum_T21W2Z_2[] = { "off", "previous" };

constexpr Expose kAutoExposes[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_T21W2Z_2, 2},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_063fd4dea2cb;

extern const PreparedDefinition kDef_T21W2Z{
    .zigbee_models=kModels_T21W2Z, .zigbee_models_count=sizeof(kModels_T21W2Z)/sizeof(kModels_T21W2Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="T21W2Z", .vendor="Orvibo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_T21W2Z, .from_zigbee_count=sizeof(kFz_T21W2Z)/sizeof(kFz_T21W2Z[0]),
    .to_zigbee=kTz_T21W2Z, .to_zigbee_count=sizeof(kTz_T21W2Z)/sizeof(kTz_T21W2Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_T21W2Z,
    .endpoint_map_count = sizeof(kEndpoints_T21W2Z)/sizeof(kEndpoints_T21W2Z[0]),
};

}  // namespace zhc::devices::orvibo
