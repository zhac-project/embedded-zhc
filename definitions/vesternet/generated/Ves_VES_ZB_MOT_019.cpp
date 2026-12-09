// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Vesternet VES-ZB-MOT-019 — hand-curated.
// Zigbee motor controller (closuresWindowCovering).
// NOTE: z2m sets `meta: {coverInverted: true}` — the generic
// `kTzCoverPosition` does NOT honour invertCover yet, so reported
// position values may be inverted vs the z2m UI. Tracked in
// docs/VESTERNET_PARITY.md.
// z2m-source: vesternet.ts #VES-ZB-MOT-019.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::vesternet {
namespace {
static constexpr const auto& kFz_VES_ZB_MOT_019 = ::zhc::shared_tables::kTbl_FzPtr_54ff2441546b;
static constexpr const auto& kTz_VES_ZB_MOT_019 = ::zhc::shared_tables::kTbl_TzPtr_95a6c5990caf;
constexpr const char* kModels_VES_ZB_MOT_019[] = { "HK-ZCC-A" };

}  // namespace


// --- hand-curated exposes / bindings ---
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_90d30210627a;
// --- end ---


constexpr WhiteLabel kWhiteLabels_VES_ZB_MOT_019[] = {
    {"Sunricher","SR-ZG9080A"},
};
extern const PreparedDefinition kDef_VES_ZB_MOT_019{
    .zigbee_models=kModels_VES_ZB_MOT_019, .zigbee_models_count=sizeof(kModels_VES_ZB_MOT_019)/sizeof(kModels_VES_ZB_MOT_019[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VES-ZB-MOT-019", .vendor="Vesternet",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_VES_ZB_MOT_019, .white_labels_count=sizeof(kWhiteLabels_VES_ZB_MOT_019)/sizeof(kWhiteLabels_VES_ZB_MOT_019[0]),
    .from_zigbee=kFz_VES_ZB_MOT_019, .from_zigbee_count=sizeof(kFz_VES_ZB_MOT_019)/sizeof(kFz_VES_ZB_MOT_019[0]),
    .to_zigbee=kTz_VES_ZB_MOT_019, .to_zigbee_count=sizeof(kTz_VES_ZB_MOT_019)/sizeof(kTz_VES_ZB_MOT_019[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::vesternet
