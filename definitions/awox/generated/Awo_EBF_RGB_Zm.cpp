// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Awox EBF_RGB_Zm — hand-rewritten to use awox/_shared ColorCTLight bundle.
// LED with adjustable color temp on main ring; extra RGB strip for full colors.
// z2m: m.light({colorTemp:{range:[153,370]}, color:{modes:["xy","hs"]}}) + m.commandsOnOff().
// W6-T6b: m.commandsOnOff() — action on / off / toggle from the genOnOff commands, and its genOnOff bind
// (z2m's configure dump binds genOnOff only).
// z2m-source: awox.ts #EBF_RGB_Zm.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/awox/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::awox {
namespace {

constexpr const char* kModels_EBF_RGB_Zm[] = { "EBF_RGB_Zm" };
const FzConverter* const kFz_EBF_RGB_Zm[] = { ZHC_AWOX_COLOR_CT_LIGHT_FZ, ZHC_FZ_COMMANDS_ON_OFF };
constexpr const char* kActions_EBF_RGB_Zm[] = { "on", "off", "toggle" };
const Expose kExp_EBF_RGB_Zm[] = {
    ZHC_AWOX_COLOR_CT_LIGHT_EXPOSES,
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_EBF_RGB_Zm,
     sizeof(kActions_EBF_RGB_Zm) / sizeof(kActions_EBF_RGB_Zm[0])},
};
static constexpr const auto& kBind_EBF_RGB_Zm = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

}  // namespace


constexpr WhiteLabel kWhiteLabels_EBF_RGB_Zm[] = {
    {"EGLO","900566"},
};
extern const PreparedDefinition kDef_EBF_RGB_Zm{
    .zigbee_models=kModels_EBF_RGB_Zm,
    .zigbee_models_count=sizeof(kModels_EBF_RGB_Zm)/sizeof(kModels_EBF_RGB_Zm[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="EBF_RGB_Zm", .vendor="Awox",
    .meta=nullptr,
    .exposes=kExp_EBF_RGB_Zm, .exposes_count=sizeof(kExp_EBF_RGB_Zm)/sizeof(kExp_EBF_RGB_Zm[0]),
    .white_labels=kWhiteLabels_EBF_RGB_Zm, .white_labels_count=sizeof(kWhiteLabels_EBF_RGB_Zm)/sizeof(kWhiteLabels_EBF_RGB_Zm[0]),
    .from_zigbee=kFz_EBF_RGB_Zm, .from_zigbee_count=sizeof(kFz_EBF_RGB_Zm)/sizeof(kFz_EBF_RGB_Zm[0]),
    .to_zigbee=kTzAwoxColorCTLight, .to_zigbee_count=kTzAwoxColorCTLightCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_EBF_RGB_Zm, .bindings_count=sizeof(kBind_EBF_RGB_Zm)/sizeof(kBind_EBF_RGB_Zm[0]),
};

}  // namespace zhc::devices::awox
