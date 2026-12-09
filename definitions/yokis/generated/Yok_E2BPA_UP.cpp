// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Yokis E2BPA-UP — parity-extended 2026-04-28.
// Flush-mounted independent 2-channel transmitter (mains-powered)
// z2m-source: yokis.ts #E2BPA-UP.
//
// Same shape as E2BP-UP minus battery; mains-powered antenna variant.
// Runtime gap: manuSpecificYokis* clusters not implemented (see Yok_E2BP_UP.cpp).
// TODO 2026-04-28: wire manuSpecificYokis* converters from
//   definitions/yokis/_shared.hpp (kFzYokis{Input,Entry,Channel,LightControl,
//   Dimmer,SubSystem,PilotWire} + matching kTz*) — see Yok_MTR500E_UP.cpp /
//   Yok_TLC2_UP.cpp / Yok_MFP_UP.cpp for canonical wiring patterns.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yokis {
namespace {
static constexpr const auto& kFz_E2BPA_UP = ::zhc::shared_tables::kTbl_FzPtr_e46048aecd4e;
static constexpr const auto& kTz_E2BPA_UP = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_E2BPA_UP[] = { "E2BPA-UP" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_d869c6d7c670;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b14bbd607c90;
}  // namespace

extern const PreparedDefinition kDef_E2BPA_UP{
    .zigbee_models=kModels_E2BPA_UP, .zigbee_models_count=sizeof(kModels_E2BPA_UP)/sizeof(kModels_E2BPA_UP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2BPA-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E2BPA_UP, .from_zigbee_count=sizeof(kFz_E2BPA_UP)/sizeof(kFz_E2BPA_UP[0]),
    .to_zigbee=kTz_E2BPA_UP, .to_zigbee_count=sizeof(kTz_E2BPA_UP)/sizeof(kTz_E2BPA_UP[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::yokis
