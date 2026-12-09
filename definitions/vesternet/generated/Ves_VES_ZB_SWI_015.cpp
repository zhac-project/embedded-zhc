// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Vesternet VES-ZB-SWI-015 — hand-curated.
// Zigbee 2-channel switch with multi-EP demux ({l1:1, l2:2}) and
// power_on_behavior. Energy/Power/Voltage/Current report on EP1 only,
// per z2m exposes (no .withEndpoint() on those scalars).
// z2m-source: vesternet.ts #VES-ZB-SWI-015.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::vesternet {
namespace {
static constexpr const auto& kFz_VES_ZB_SWI_015 = ::zhc::shared_tables::kTbl_FzPtr_1dcd85013280;
static constexpr const auto& kTz_VES_ZB_SWI_015 = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_VES_ZB_SWI_015[] = { "ON/OFF(2CH)" };

// Multi-endpoint label map. The dispatcher suffixes Fz keys with `_l1`/
// `_l2` for genOnOff reports on the matching endpoint, and the adapter
// strips the suffix from outbound `state_l1` / `state_l2` Tz keys.
static constexpr const auto& kEndpoints_VES_ZB_SWI_015 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;

}  // namespace


// --- hand-curated exposes / bindings ---
constexpr const char* kPowerOnBehaviorZ2m[] = { "off", "on", "previous" };   // z2m power_on_behavior values (W3-T2 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorZ2m, sizeof(kPowerOnBehaviorZ2m) / sizeof(kPowerOnBehaviorZ2m[0]), ExposeCategory::Config},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_2689c244db98;
// --- end ---


constexpr WhiteLabel kWhiteLabels_VES_ZB_SWI_015[] = {
    {"Sunricher","SR-ZG9101SAC-HP-SWITCH-2CH"},
};
extern const PreparedDefinition kDef_VES_ZB_SWI_015{
    .zigbee_models=kModels_VES_ZB_SWI_015, .zigbee_models_count=sizeof(kModels_VES_ZB_SWI_015)/sizeof(kModels_VES_ZB_SWI_015[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VES-ZB-SWI-015", .vendor="Vesternet",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_VES_ZB_SWI_015, .white_labels_count=sizeof(kWhiteLabels_VES_ZB_SWI_015)/sizeof(kWhiteLabels_VES_ZB_SWI_015[0]),
    .from_zigbee=kFz_VES_ZB_SWI_015, .from_zigbee_count=sizeof(kFz_VES_ZB_SWI_015)/sizeof(kFz_VES_ZB_SWI_015[0]),
    .to_zigbee=kTz_VES_ZB_SWI_015, .to_zigbee_count=sizeof(kTz_VES_ZB_SWI_015)/sizeof(kTz_VES_ZB_SWI_015[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=nullptr, .reports_count=0,
    .config_steps=nullptr, .config_steps_count=0,
    .config_callbacks=nullptr, .config_callbacks_count=0,
    .endpoint_map=kEndpoints_VES_ZB_SWI_015,
    .endpoint_map_count=sizeof(kEndpoints_VES_ZB_SWI_015)/sizeof(kEndpoints_VES_ZB_SWI_015[0]),
};

}  // namespace zhc::devices::vesternet
