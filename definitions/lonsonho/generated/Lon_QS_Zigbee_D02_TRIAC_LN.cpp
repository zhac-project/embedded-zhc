// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Lonsonho QS-Zigbee-D02-TRIAC-LN — auto-generated.
// 1 gang smart dimmer switch module with neutral
// z2m-source: lonsonho.ts #QS-Zigbee-D02-TRIAC-LN.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lonsonho {
namespace {
static constexpr const auto& kFz_QS_Zigbee_D02_TRIAC_LN = ::zhc::shared_tables::kTbl_FzPtr_88b2b36a52a5;
static constexpr const auto& kTz_QS_Zigbee_D02_TRIAC_LN = ::zhc::shared_tables::kTbl_TzPtr_32b48ad4f011;
constexpr const char* kModels_QS_Zigbee_D02_TRIAC_LN[] = { "TS110F" };
constexpr const char* kManus_QS_Zigbee_D02_TRIAC_LN[] = { "_TYZB01_qezuin6k" };

// z2m: tuya.modernExtend.tuyaLight({minBrightness: "attribute"})
constexpr Expose kExposes_QS_Zigbee_D02_TRIAC_LN[] = {
    { "state",          ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness",     ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "min_brightness", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on", nullptr, 0, ExposeCategory::Config},
};
static constexpr const auto& kBindings_QS_Zigbee_D02_TRIAC_LN = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_D02_TRIAC_LN{
    .zigbee_models=kModels_QS_Zigbee_D02_TRIAC_LN, .zigbee_models_count=sizeof(kModels_QS_Zigbee_D02_TRIAC_LN)/sizeof(kModels_QS_Zigbee_D02_TRIAC_LN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_QS_Zigbee_D02_TRIAC_LN, .manufacturer_names_count=sizeof(kManus_QS_Zigbee_D02_TRIAC_LN)/sizeof(kManus_QS_Zigbee_D02_TRIAC_LN[0]),
    .model="QS-Zigbee-D02-TRIAC-LN", .vendor="Lonsonho",
    .meta=nullptr, .exposes=kExposes_QS_Zigbee_D02_TRIAC_LN, .exposes_count=sizeof(kExposes_QS_Zigbee_D02_TRIAC_LN)/sizeof(kExposes_QS_Zigbee_D02_TRIAC_LN[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_QS_Zigbee_D02_TRIAC_LN, .from_zigbee_count=sizeof(kFz_QS_Zigbee_D02_TRIAC_LN)/sizeof(kFz_QS_Zigbee_D02_TRIAC_LN[0]),
    .to_zigbee=kTz_QS_Zigbee_D02_TRIAC_LN, .to_zigbee_count=sizeof(kTz_QS_Zigbee_D02_TRIAC_LN)/sizeof(kTz_QS_Zigbee_D02_TRIAC_LN[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindings_QS_Zigbee_D02_TRIAC_LN,
    .bindings_count           = sizeof(kBindings_QS_Zigbee_D02_TRIAC_LN)/sizeof(kBindings_QS_Zigbee_D02_TRIAC_LN[0]),
};

}  // namespace zhc::devices::lonsonho
