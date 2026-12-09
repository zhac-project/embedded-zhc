// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Vesternet VES-ZB-SWI-005 — hand-curated.
// Zigbee switch — adds power_on_behavior over the auto-stub.
// z2m-source: vesternet.ts #VES-ZB-SWI-005.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::vesternet {
namespace {
static constexpr const auto& kFz_VES_ZB_SWI_005 = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_VES_ZB_SWI_005 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_VES_ZB_SWI_005[] = { "HK-SL-RELAY-A" };

}  // namespace


// --- hand-curated exposes / bindings ---
constexpr const char* kPowerOnBehaviorZ2m[] = { "off", "on", "previous" };   // z2m power_on_behavior values (W3-T2 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorZ2m, sizeof(kPowerOnBehaviorZ2m) / sizeof(kPowerOnBehaviorZ2m[0]), ExposeCategory::Config},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
// --- end ---


constexpr WhiteLabel kWhiteLabels_VES_ZB_SWI_005[] = {
    {"Sunricher","SR-ZG9100A-S"},
};
extern const PreparedDefinition kDef_VES_ZB_SWI_005{
    .zigbee_models=kModels_VES_ZB_SWI_005, .zigbee_models_count=sizeof(kModels_VES_ZB_SWI_005)/sizeof(kModels_VES_ZB_SWI_005[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VES-ZB-SWI-005", .vendor="Vesternet",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_VES_ZB_SWI_005, .white_labels_count=sizeof(kWhiteLabels_VES_ZB_SWI_005)/sizeof(kWhiteLabels_VES_ZB_SWI_005[0]),
    .from_zigbee=kFz_VES_ZB_SWI_005, .from_zigbee_count=sizeof(kFz_VES_ZB_SWI_005)/sizeof(kFz_VES_ZB_SWI_005[0]),
    .to_zigbee=kTz_VES_ZB_SWI_005, .to_zigbee_count=sizeof(kTz_VES_ZB_SWI_005)/sizeof(kTz_VES_ZB_SWI_005[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::vesternet
