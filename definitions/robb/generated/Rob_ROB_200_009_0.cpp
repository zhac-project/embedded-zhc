// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Robb ROB_200-009-0 — hand-rewritten from a wrong on/off bundle.
// Zigbee 2 button wall switch (Sunricher SR-ZG9001K2-DIM white-label).
// z2m-source: robb.ts #ROB_200-009-0.
//
// Actions: on, off, stop, brightness_move_up, brightness_move_down, brightness_stop. (z2m suffixes them with `_1` because of multiEndpoint:true; we emit unsuffixed because runtime endpoint labelling is the consumer's job.)
// No to_zigbee path — this is a battery-powered remote/scene controller,
// the device is the genOnOff/genLevelCtrl client and we never write back.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::robb {
namespace {
static constexpr const auto& kFz_ROB_200_009_0 = ::zhc::shared_tables::kTbl_FzPtr_cdb660ffd97a;

constexpr const char* kModels_ROB_200_009_0[] = { "ROB_200-009-0" };
}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;


static constexpr const auto& kWhiteLabels_ROB_200_009_0 = ::zhc::shared_tables::kTbl_WhiteLabel_9456c8980154;
extern const PreparedDefinition kDef_ROB_200_009_0{
    .zigbee_models=kModels_ROB_200_009_0, .zigbee_models_count=sizeof(kModels_ROB_200_009_0)/sizeof(kModels_ROB_200_009_0[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ROB_200-009-0", .vendor="Robb",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_ROB_200_009_0, .white_labels_count=sizeof(kWhiteLabels_ROB_200_009_0)/sizeof(kWhiteLabels_ROB_200_009_0[0]),
    .from_zigbee=kFz_ROB_200_009_0, .from_zigbee_count=sizeof(kFz_ROB_200_009_0)/sizeof(kFz_ROB_200_009_0[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::robb
