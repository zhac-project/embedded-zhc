// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: MullerLicht 404078 — auto-generated.
// tint Smart Socket Tower Outdoor
// z2m-source: muller_licht.ts #404078.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/muller_licht/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::muller_licht {
namespace {

constexpr const char* kModels_D404078[] = { "Power Socket" };

// W3: not the MullerLichtOnOff bundle's light settings — z2m m.onOff({powerOnBehavior: false}).
const ::zhc::Expose kExposes_D404078[] = {
    { "state", ::zhc::ExposeType::Binary, ::zhc::Access::StateSet,
      nullptr, nullptr, nullptr, 0 },
};
static constexpr const auto& kFz_D404078 = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz_D404078 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
}  // namespace

extern const PreparedDefinition kDef_D404078{
    .zigbee_models=kModels_D404078, .zigbee_models_count=sizeof(kModels_D404078)/sizeof(kModels_D404078[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="404078", .vendor="MullerLicht",
    .meta=nullptr, .exposes=kExposes_D404078, .exposes_count=sizeof(kExposes_D404078) / sizeof(kExposes_D404078[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D404078, .from_zigbee_count=sizeof(kFz_D404078) / sizeof(kFz_D404078[0]),
    .to_zigbee=kTz_D404078, .to_zigbee_count=sizeof(kTz_D404078) / sizeof(kTz_D404078[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindingsMullerLichtOnOff, .bindings_count=kBindingsMullerLichtOnOffCount,
};

}  // namespace zhc::devices::muller_licht
