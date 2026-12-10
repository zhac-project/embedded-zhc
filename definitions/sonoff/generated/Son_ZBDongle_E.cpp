// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF ZBDongle-E, Zigbee 3.0 USB Dongle Plus (EFR32MG21) with router firmware, hand-kept (was auto-generated);
// SONOFF + MiBoxer parity round (2026-12-10, task 7).
// z2m: fz.linkquality_from_basic + fzLocal.router_config, exposes light_indicator_level (e.numeric, state only, "Brightness of
// the indicator light") and m.forcePowerSource Mains (single phase) -> power_source_override.
// z2m's router_config reads genLevelCtrl currentLevel into result.light_indicator_level but never returns it, so z2m publishes no
// value for the expose. Here the level is published (the converter's evident intent; the expose would otherwise be dead).
// No on/off state, tz or bind.
// z2m-source: sonoff.ts #ZBDongle-E.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr const char* kModels[] = { "DONGLE-E_R" };
constexpr ::zhc::generic::ZclAttrRow kRows[] = { { 0x0000, "light_indicator_level" } };   // genLevelCtrl currentLevel
constexpr ::zhc::generic::ZclAttrMap kMap{ kRows, sizeof(kRows) / sizeof(kRows[0]) };
constexpr FzConverter kFzLevel = ::zhc::generic::zcl_attr_fz("genLevelCtrl", &kMap);
const FzConverter* const kFz[] = { &kFzLevel };
constexpr Expose kExposes[] = {
    {"light_indicator_level", ExposeType::Numeric, Access::State, nullptr, "Brightness of the indicator light", nullptr, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ZBDongle_E{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBDongle-E", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .power_source_override=1,   // ZCL Basic 0x0007 = Mains (single phase)
};

}  // namespace zhc::devices::sonoff
