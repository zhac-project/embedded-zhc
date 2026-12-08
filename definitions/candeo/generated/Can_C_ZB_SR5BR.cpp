// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-ZB-SR5BR — 5 button rotary remote.
// W6-T7a: candeoRotaryRemoteControl (0xFF03) decoded (candeo/_shared kFzCandeoRotaryRemote) → action with z2m's
// words; bind 0xFF03 as z2m; no voltage expose (z2m has none).
// Zigbee scene switch remote - 5 button rotary
// z2m-source: candeo.ts #C-ZB-SR5BR.
#include "definitions/candeo/_shared.hpp"


namespace zhc::devices::candeo {
namespace {
const FzConverter* const kFz_C_ZB_SR5BR[] = {
    &::zhc::candeo::kFzCandeoRotaryRemote,
    &::zhc::generic::kFzBattery
};
constexpr const char* kActions[] = {
    "button_1_click", "button_1_double_click", "button_1_hold", "button_1_release",
    "button_2_click", "button_2_double_click", "button_2_hold", "button_2_release",
    "button_3_click", "button_3_double_click", "button_3_hold", "button_3_release",
    "button_4_click", "button_4_double_click", "button_4_hold", "button_4_release",
    "centre_button_click", "centre_button_double_click", "centre_button_hold", "centre_button_release",
    "started_rotating_left", "continued_rotating_left", "stopped_rotating_left", "started_rotating_right",
    "continued_rotating_right", "stopped_rotating_right" };

constexpr Expose kAutoExposes[] = {
    {"battery",           ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0xFF03}, {1, 0x0001}
};

}  // namespace

constexpr FingerprintPair kFp_C_ZB_SR5BR[] = { {"C-ZB-SR5BR", "Candeo"} };

extern const PreparedDefinition kDef_C_ZB_SR5BR{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-ZB-SR5BR", .vendor="Candeo",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_C_ZB_SR5BR, .from_zigbee_count=sizeof(kFz_C_ZB_SR5BR)/sizeof(kFz_C_ZB_SR5BR[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_C_ZB_SR5BR, .fingerprints_count=sizeof(kFp_C_ZB_SR5BR)/sizeof(kFp_C_ZB_SR5BR[0]),
};

}  // namespace zhc::devices::candeo
