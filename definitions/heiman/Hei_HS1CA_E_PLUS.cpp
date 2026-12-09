// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Heiman HS1CA-E-PLUS — carbon monoxide detector.
// Ported (Tier 1, generic converters only): battery/voltage, temperature,
// IAS CO alarm (key "carbon_monoxide") with battery_low, the "co" numeric
// (msCarbonMonoxide 0x040C, key "co", ppm), and the tz.warning siren control.
// Deferred: the "test" sub-flag, and all heimanClusterSpecial (0xFC90)
// extras — device mute/state, indicator light, initiate-test-mode, sensor fault
// state, interconnectable, temperature offset, endoflife/alarm_state/preheating
// enums, and the reported/rejoined/rebooted counters.
// z2m-source: heiman.ts #HS1CA-E-PLUS.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kFz_HS1CA_E_PLUS = ::zhc::shared_tables::kTbl_FzPtr_6c535e75ee98;
static constexpr const auto& kTz_HS1CA_E_PLUS = ::zhc::shared_tables::kTbl_TzPtr_14e892a6e0ee;
constexpr const char* kModels_HS1CA_E_PLUS[] = { "HS1CA-E-PLUS" };

}  // namespace


static constexpr const auto& kExposes_HS1CA_E_PLUS = ::zhc::shared_tables::kTbl_Expose_04fda46a5114;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b3a9bc683fe0;

extern const PreparedDefinition kDef_HS1CA_E_PLUS{
    .zigbee_models=kModels_HS1CA_E_PLUS, .zigbee_models_count=sizeof(kModels_HS1CA_E_PLUS)/sizeof(kModels_HS1CA_E_PLUS[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1CA-E-PLUS", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS1CA_E_PLUS, .exposes_count=sizeof(kExposes_HS1CA_E_PLUS)/sizeof(kExposes_HS1CA_E_PLUS[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS1CA_E_PLUS, .from_zigbee_count=sizeof(kFz_HS1CA_E_PLUS)/sizeof(kFz_HS1CA_E_PLUS[0]),
    .to_zigbee=kTz_HS1CA_E_PLUS, .to_zigbee_count=sizeof(kTz_HS1CA_E_PLUS)/sizeof(kTz_HS1CA_E_PLUS[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::heiman
