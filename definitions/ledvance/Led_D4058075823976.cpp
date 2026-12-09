// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ledvance 4058075823976 LED tube T8 EM 1200 mm, graduated from the
// generated on/off copy: z2m v26.114.0 (#13323) makes it a dimmable light
// (ledvanceLight(): on/off + brightness).
// z2m-source: ledvance.ts #4058075823976.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ledvance/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ledvance {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_88b2b36a52a5;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_bf935a93a904;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_a34bfa628862;
constexpr const char* kM[] = { "TUBE_T8_CON_1200_16W_840ZBV" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
}  // namespace

extern const PreparedDefinition kDefLedvance_4058075823976{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4058075823976", .vendor="Ledvance",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::ledvance
