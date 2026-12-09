// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Adurosmart 81855 — hand-rewritten to use Adu_Light bundle.
// ERIA smart plug (dimmer).
// z2m extend: m.light({configureReporting: true}).
// z2m-source: adurosmart.ts #81855.
#include "definitions/_generic/_shared.hpp"
#include "definitions/adurosmart/_shared.hpp"

namespace zhc::devices::adurosmart {
namespace {
// dimmableLight() = m.light({powerOnBehavior: false}) (state, brightness, effect) + adurosmart onOffReporting
// (bind genOnOff, report onOff 0 / 300 / 1) — z2m's configure dump binds genOnOff only (W6-T7c).
const TzConverter* const kTz_D81855[] = { &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzEffect };
constexpr Expose kExposes_D81855[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     ::zhc::generic::kIdentifyEffectValues, sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0])},
};
constexpr BindingSpec kBindings_D81855[] = { {1, 0x0006} };
constexpr ReportingSpec kReports_D81855[] = { {1, 0x0006, 0x0000, 0x10, 0, 300, 1, 0} };
}  // namespace

constexpr FingerprintPair kFp_D81855[] = {
    {"BDP3001", "AduroSmart ERIA"},
    {"BDP3001", "AduroSmart Eria"},
    {"BDP3", "AduroSmart ERIA"},
    {"BDP3", "AduroSmart Eria"},
};

extern const PreparedDefinition kDef_D81855{
    .zigbee_models=nullptr,
    .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="81855", .vendor="Adurosmart",
    .meta=nullptr,
    .exposes=kExposes_D81855, .exposes_count=sizeof(kExposes_D81855)/sizeof(kExposes_D81855[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzAduLight, .from_zigbee_count=kFzAduLightCount,
    .to_zigbee=kTz_D81855, .to_zigbee_count=sizeof(kTz_D81855)/sizeof(kTz_D81855[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D81855, .bindings_count=sizeof(kBindings_D81855)/sizeof(kBindings_D81855[0]),
    .reports=kReports_D81855, .reports_count=sizeof(kReports_D81855)/sizeof(kReports_D81855[0]),
    .fingerprints=kFp_D81855, .fingerprints_count=sizeof(kFp_D81855)/sizeof(kFp_D81855[0]),
};

}  // namespace zhc::devices::adurosmart
