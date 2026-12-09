// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Neo NAS-TH07B2 — temperature & humidity sensor (SNZB-02 clone).
// Graduated from generated/ during the neo z2m<->embedded-zhc parity pass.
// This is the only neo device on standard ZCL clusters (model "SNZB-02",
// _TZ3000_utwgoauk), NOT Tuya-DP. z2m wires `m.temperature() + m.humidity()
// + m.battery()` (msTemperatureMeasurement 0x0402 / msRelativeHumidity 0x0405
// / genPowerCfg 0x0001). The generated def only carried kFzBattery + a
// {battery,voltage} expose set, so temperature & humidity never decoded.
// Added the standard temperature + humidity converters, exposes and binds.
// z2m-source: neo.ts #NAS-TH07B2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::neo {
namespace {
static constexpr const auto& kFz_NAS_TH07B2 = ::zhc::shared_tables::kTbl_FzPtr_1768e48a367b;

constexpr const char* kModels_NAS_TH07B2[] = { "SNZB-02" };
constexpr const char* kManus_NAS_TH07B2[] = { "_TZ3000_utwgoauk" };

static constexpr const auto& kExposes_NAS_TH07B2 = ::zhc::shared_tables::kTbl_Expose_66ac55520f66;

static constexpr const auto& kBindings_NAS_TH07B2 = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;
}  // namespace

extern const PreparedDefinition kDef_NAS_TH07B2{
    .zigbee_models=kModels_NAS_TH07B2, .zigbee_models_count=sizeof(kModels_NAS_TH07B2)/sizeof(kModels_NAS_TH07B2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_NAS_TH07B2, .manufacturer_names_count=sizeof(kManus_NAS_TH07B2)/sizeof(kManus_NAS_TH07B2[0]),
    .model="NAS-TH07B2", .vendor="Neo",
    .meta=nullptr, .exposes=kExposes_NAS_TH07B2, .exposes_count=sizeof(kExposes_NAS_TH07B2)/sizeof(kExposes_NAS_TH07B2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_NAS_TH07B2, .from_zigbee_count=sizeof(kFz_NAS_TH07B2)/sizeof(kFz_NAS_TH07B2[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_NAS_TH07B2, .bindings_count=sizeof(kBindings_NAS_TH07B2)/sizeof(kBindings_NAS_TH07B2[0]),
};

}  // namespace zhc::devices::neo
