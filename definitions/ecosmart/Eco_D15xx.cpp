// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: EcoSmart D1531 / D1532 / D1533 / D1523 white bulbs (m.light(): state, brightness, effect,
// power_on_behavior; no configure).
// Their modelIDs are 32-byte strings that start with NUL bytes. z2m matches them whole as herdsman decodes them
// (UTF-8, an invalid sequence as U+FFFD). The hub keeps such an id in the form zigbee_mgr's
// zigbee_copy_model_id gives it: a NUL-led id whole, each control character (NUL included) as '?' and each
// U+FFFD as '~'. The ids below are z2m's in that form; the fifteen are pairwise distinct, as z2m's are.
// (Replaces the generated stubs, whose ids held the escapes as literal text and never matched.)
// z2m-source: ecosmart.ts #D1531 #D1532 #D1533 #D1523
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::ecosmart {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = { &g::kFzOnOff, &g::kFzBrightness, &g::kFzPowerOnBehavior1 };
const TzConverter* const kTz[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzPowerOnBehavior1, &g::kTzEffect, &g::kTzBrightnessMove,
    &g::kTzBrightnessStep };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr,
     "Triggers an effect on the light (e.g. make light blink for a few seconds)", g::kIdentifyEffectValues,
     sizeof(g::kIdentifyEffectValues) / sizeof(g::kIdentifyEffectValues[0])},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr,
     "Controls the behavior when the device is powered on after power loss", g::kPowerOnBehaviorValues,
     sizeof(g::kPowerOnBehaviorValues) / sizeof(g::kPowerOnBehaviorValues[0]), ExposeCategory::Config},
};
#define TAIL "????????????????????????"   // the 24 NUL / control bytes every id ends with
constexpr const char* kD1531[] = { "??????^I" TAIL, "????^~~&" TAIL };
constexpr const char* kD1532[] = { "????? ~P" TAIL };
constexpr const char* kD1533[] = {
    "????T??Z" TAIL, "??????]~" TAIL, "????\"~T?" TAIL, "??????^~" TAIL, "?????~\"~" TAIL, "????~ ~P" TAIL,
    "??????^?" TAIL };
constexpr const char* kD1523[] = {
    "????~V??" TAIL, "????~~\"~" TAIL, "????~?\"~" TAIL, "????r ~P" TAIL, "????b ~P" TAIL };
#undef TAIL
}  // namespace

#define ECO_DEF(name, models, model_str)                                                                     \
    extern const PreparedDefinition name{                                                                    \
        .zigbee_models=models, .zigbee_models_count=sizeof(models)/sizeof(models[0]),                         \
        .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,          \
        .model=model_str, .vendor="EcoSmart", .meta=nullptr,                                                  \
        .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]), .white_labels=nullptr,                   \
        .white_labels_count=0, .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),               \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), .configure=nullptr, .on_event=nullptr, \
    };
ECO_DEF(kDef_D1531, kD1531, "D1531")
ECO_DEF(kDef_D1532, kD1532, "D1532")
ECO_DEF(kDef_D1533, kD1533, "D1533")
ECO_DEF(kDef_D1523, kD1523, "D1523")
#undef ECO_DEF

}  // namespace zhc::devices::ecosmart
