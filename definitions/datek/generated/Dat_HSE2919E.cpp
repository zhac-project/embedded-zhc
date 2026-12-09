// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Datek HSE2919E — hand-upgraded for full z2m parity.
// Eva water leak sensor — battery + temperature (ep2) + IAS water-leak.
// `endpoint: (device) => ({default: 1})` is informational in z2m; the
// foundation parser already routes attribute reports per endpoint, so
// no `endpoint_map` is needed here.
// z2m-source: datek.ts #HSE2919E.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::datek {
namespace {
static constexpr const auto& kFz_HSE2919E = ::zhc::shared_tables::kTbl_FzPtr_67916bea1233;

constexpr const char* kModels_HSE2919E[] = { "Water Sensor" };

}  // namespace


// --- hand-curated exposes/bindings (z2m parity) ---
static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_90bde3143442;

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0500},  // ssIasZone
    {2, 0x0402},  // msTemperatureMeasurement (endpoint 2 per z2m configure)
};
// --- end hand-curated block ---

extern const PreparedDefinition kDef_HSE2919E{
    .zigbee_models=kModels_HSE2919E, .zigbee_models_count=sizeof(kModels_HSE2919E)/sizeof(kModels_HSE2919E[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HSE2919E", .vendor="Datek",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HSE2919E, .from_zigbee_count=sizeof(kFz_HSE2919E)/sizeof(kFz_HSE2919E[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::datek
