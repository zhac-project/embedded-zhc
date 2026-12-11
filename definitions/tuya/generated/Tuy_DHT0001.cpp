// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya DHT0001 — auto-generated.
// Temperature and humidity sensor
// z2m-source: tuya.ts #DHT0001.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_DHT0001[] = { "Excellux" };
constexpr const char* kManus_DHT0001[] = { "DHT0001", "DHTA001" };
}  // namespace

namespace {
static constexpr const auto& kFz_min_DHT0001_Tuy_DHT0001 = ::zhc::shared_tables::kTbl_FzPtr_78b7cf9341b7;
static constexpr const auto& kExp_min_DHT0001_Tuy_DHT0001 = ::zhc::shared_tables::kTbl_Expose_328def7715b6;
static constexpr const auto& kBind_min_DHT0001_Tuy_DHT0001 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
}  // namespace

constexpr WhiteLabel kWhiteLabels_DHT0001[] = {
    {"Excellux","DHTA001"},
};
extern const PreparedDefinition kDef_DHT0001{
    .zigbee_models=kModels_DHT0001, .zigbee_models_count=sizeof(kModels_DHT0001)/sizeof(kModels_DHT0001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_DHT0001, .manufacturer_names_count=sizeof(kManus_DHT0001)/sizeof(kManus_DHT0001[0]),
    .model="DHT0001", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_DHT0001_Tuy_DHT0001, .exposes_count=sizeof(kExp_min_DHT0001_Tuy_DHT0001)/sizeof(kExp_min_DHT0001_Tuy_DHT0001[0]),
    .white_labels=kWhiteLabels_DHT0001, .white_labels_count=sizeof(kWhiteLabels_DHT0001)/sizeof(kWhiteLabels_DHT0001[0]),
    .from_zigbee=kFz_min_DHT0001_Tuy_DHT0001, .from_zigbee_count=sizeof(kFz_min_DHT0001_Tuy_DHT0001)/sizeof(kFz_min_DHT0001_Tuy_DHT0001[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
