// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Yokis TLC4-UP — parity-extended 2026-04-28.
// Keyring Design series 4-button remote control
// z2m-source: yokis.ts #TLC4-UP.
//
// Runtime gap: manuSpecificYokis* clusters not implemented (see Yok_E2BP_UP.cpp).
// TODO 2026-04-28: wire manuSpecificYokis* converters from
//   definitions/yokis/_shared.hpp (kFzYokis{Input,Entry,Channel,LightControl,
//   Dimmer,SubSystem,PilotWire} + matching kTz*) — see Yok_MTR500E_UP.cpp /
//   Yok_TLC2_UP.cpp / Yok_MFP_UP.cpp for canonical wiring patterns.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yokis {
namespace {
static constexpr const auto& kFz_TLC4_UP = ::zhc::shared_tables::kTbl_FzPtr_e46048aecd4e;
static constexpr const auto& kTz_TLC4_UP = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_TLC4_UP[] = { "TLC4-UP" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_d869c6d7c670;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_09401479b8fb;
}  // namespace

extern const PreparedDefinition kDef_TLC4_UP{
    .zigbee_models=kModels_TLC4_UP, .zigbee_models_count=sizeof(kModels_TLC4_UP)/sizeof(kModels_TLC4_UP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TLC4-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TLC4_UP, .from_zigbee_count=sizeof(kFz_TLC4_UP)/sizeof(kFz_TLC4_UP[0]),
    .to_zigbee=kTz_TLC4_UP, .to_zigbee_count=sizeof(kTz_TLC4_UP)/sizeof(kTz_TLC4_UP[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::yokis
