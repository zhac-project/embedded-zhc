// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Leviton DL15S-1BZ — m.onOff() defaults add power_on_behavior.
// Lumina RF 15A switch, 120/277V
// z2m-source: leviton.ts #DL15S-1BZ.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::leviton {
namespace {
static constexpr const auto& kFz_DL15S_1BZ = ::zhc::shared_tables::kTbl_FzPtr_44fe1fdd1e05;
static constexpr const auto& kTz_DL15S_1BZ = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kModels_DL15S_1BZ[] = { "DL15S" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_a5a85444c1fd;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_DL15S_1BZ{
    .zigbee_models=kModels_DL15S_1BZ, .zigbee_models_count=sizeof(kModels_DL15S_1BZ)/sizeof(kModels_DL15S_1BZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DL15S-1BZ", .vendor="Leviton",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_DL15S_1BZ, .from_zigbee_count=sizeof(kFz_DL15S_1BZ)/sizeof(kFz_DL15S_1BZ[0]),
    .to_zigbee=kTz_DL15S_1BZ, .to_zigbee_count=sizeof(kTz_DL15S_1BZ)/sizeof(kTz_DL15S_1BZ[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::leviton
