// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: KeenHome SV02 — smart vent. Identical converter set to SV01;
// z2m wires fz.cover_position_via_brightness + tz.cover_via_brightness
// (delivered via the keen_home _shared module) plus fz.battery /
// fz.temperature / fz.keen_home_smart_vent_pressure (the last is plain
// msPressureMeasurement attr 0x0000). `fz.ignore_onoff_report` claims
// no key, so no ZHC equivalent is needed.
// z2m-source: keen_home.ts #SV02.
#include "definitions/_generic/_shared.hpp"
#include "definitions/keen_home/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::keen_home {
namespace {
const FzConverter* const kFz_SV02[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::devices::keen_home::kFzKeenCoverPosition,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzPressure,
};
const TzConverter* const kTz_SV02[] = {
    &::zhc::devices::keen_home::kTzKeenCoverPosition,
};
constexpr const char* kModels_SV02[] = {
    "SV02-410-MP-1.3", "SV02-412-MP-1.3", "SV02-610-MP-1.0",
    "SV02-610-MP-1.3", "SV02-612-MP-1.2", "SV02-612-MP-1.3",
    "SV02-410-MP-1.0", "SV02-410-MP-1.2", "SV02-412-MP-1.2",
    "SV02-412-MP-1.0",
};

static constexpr const auto& kExp_SV02 = ::zhc::shared_tables::kTbl_Expose_4671bfa2e0c6;

static constexpr const auto& kBind_SV02 = ::zhc::shared_tables::kTbl_BindingSpec_bc949974a46c;
}  // namespace

extern const PreparedDefinition kDef_SV02{
    .zigbee_models=kModels_SV02,
    .zigbee_models_count=sizeof(kModels_SV02)/sizeof(kModels_SV02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SV02", .vendor="KeenHome",
    .meta=nullptr,
    .exposes=kExp_SV02, .exposes_count=sizeof(kExp_SV02)/sizeof(kExp_SV02[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SV02, .from_zigbee_count=sizeof(kFz_SV02)/sizeof(kFz_SV02[0]),
    .to_zigbee=kTz_SV02,   .to_zigbee_count=sizeof(kTz_SV02)/sizeof(kTz_SV02[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_SV02,
    .bindings_count=sizeof(kBind_SV02)/sizeof(kBind_SV02[0]),
};

}  // namespace zhc::devices::keen_home
