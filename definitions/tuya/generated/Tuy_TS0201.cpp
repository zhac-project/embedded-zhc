// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0201 — temperature + humidity + battery sensor.
// z2m-source: tuya.ts #TS0201.
//   fromZigbee: [fzLocal.TS0201_battery, fz.temperature, fzLocal.TS0201_humidity]
// TS0201_battery (tuya.ts:1912-1927) drops a message with batteryPercentageRemaining == 200 and a batteryVoltage under 30 (3.0 V) for every
// manufacturer but `_TZ3000_lqmvrwa2`, which is its own definition below (a converter cannot see the manufacturer name): plain fz.battery.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/battery.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"

namespace zhc::devices::tuya {
namespace {

// kTbl_FzPtr_b1744f3b84a6 (plain battery, temperature, humidity) serves other vendors' sensors and the `_TZ3000_lqmvrwa2` definition.
const FzConverter* const kFz_TS0201[] = {
    &::zhc::generic::kFzTuyaTs0201Battery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
};
static constexpr const auto& kFz_TS0201_sedea = ::zhc::shared_tables::kTbl_FzPtr_b1744f3b84a6;
constexpr const char* kManus_TS0201_sedea[] = { "_TZ3000_lqmvrwa2" };
// z2m whiteLabel SEDEA eTH730 is this fingerprint (`_TZ3000_lqmvrwa2`).

constexpr const char* kModels_TS0201[] = { "TS0201", "SNTZ003", "TY0201" };

// fzLocal.TS0201_humidity: these five report measuredValue /10 too low, z2m multiplies by 10 (so /10 here).
constexpr ::zhc::generic::ZclAttrRow kHumidity10Rows[] = { { 0x0000, "humidity", 10 } };
constexpr ::zhc::generic::ZclAttrMap kHumidity10Map{ kHumidity10Rows, 1, 0 };
constexpr FzConverter kFzHumidity10 = ::zhc::generic::zcl_attr_fz("msRelativeHumidity", &kHumidity10Map);
const FzConverter* const kFz_TS0201_humidity10[] = {
    &::zhc::generic::kFzTuyaTs0201Battery,
    &::zhc::generic::kFzTemperature,
    &kFzHumidity10,
};
constexpr const char* kModels_TS0201_humidity10[] = { "TS0201" };
constexpr const char* kManus_TS0201_humidity10[] = {
    "_TZ3210_ncw88jfq", "_TZ3000_ywagc4rj", "_TZ3000_isw9u95y", "_TZ3000_yupc0pb7", "_TZ3000_wol32olt" };

static constexpr const auto& kExposes_TS0201 = ::zhc::shared_tables::kTbl_Expose_66ac55520f66;

static constexpr const auto& kBindings_TS0201 = ::zhc::shared_tables::kTbl_BindingSpec_3b0ecc408c8a;
// UZ-05T reports manufacturerName "Wing" (z2m v26.133.0, #13838); the bare zigbeeModel
// match covers it, the white label only names it.

}  // namespace

static constexpr const auto& kWL_kDef_TS0201 = ::zhc::tuya::z2m_white_labels::kTS0201_generic;
extern const PreparedDefinition kDef_TS0201{
    .zigbee_models            = kModels_TS0201,
    .zigbee_models_count      = sizeof(kModels_TS0201)/sizeof(kModels_TS0201[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model                    = "TS0201",
    .vendor                   = "Tuya",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS0201,
    .exposes_count            = sizeof(kExposes_TS0201)/sizeof(kExposes_TS0201[0]),
    .white_labels=kWL_kDef_TS0201, .white_labels_count=sizeof(kWL_kDef_TS0201)/sizeof(kWL_kDef_TS0201[0]),
    .from_zigbee              = kFz_TS0201,
    .from_zigbee_count        = sizeof(kFz_TS0201)/sizeof(kFz_TS0201[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS0201,
    .bindings_count           = sizeof(kBindings_TS0201)/sizeof(kBindings_TS0201[0]),
};

// `_TZ3000_lqmvrwa2` (SEDEA eTH730): z2m's TS0201 without the TS0201_battery filter (the manufacturer is exempt, tuya.ts:1921), so plain fz.battery.
static constexpr const auto& kWL_kDef_TS0201_lqmvrwa2 = ::zhc::tuya::z2m_white_labels::kTS0201;
extern const PreparedDefinition kDef_TS0201_lqmvrwa2{
    .zigbee_models            = kModels_TS0201,
    .zigbee_models_count      = sizeof(kModels_TS0201)/sizeof(kModels_TS0201[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = kManus_TS0201_sedea,
    .manufacturer_names_count = sizeof(kManus_TS0201_sedea)/sizeof(kManus_TS0201_sedea[0]),
    .model                    = "TS0201",
    .vendor                   = "Tuya",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS0201,
    .exposes_count            = sizeof(kExposes_TS0201)/sizeof(kExposes_TS0201[0]),
    .white_labels=kWL_kDef_TS0201_lqmvrwa2, .white_labels_count=sizeof(kWL_kDef_TS0201_lqmvrwa2)/sizeof(kWL_kDef_TS0201_lqmvrwa2[0]),
    .from_zigbee              = kFz_TS0201_sedea,
    .from_zigbee_count        = sizeof(kFz_TS0201_sedea)/sizeof(kFz_TS0201_sedea[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS0201,
    .bindings_count           = sizeof(kBindings_TS0201)/sizeof(kBindings_TS0201[0]),
};

// Same sensor, the five TS0201_humidity manus (z2m v26.133.0 tuya.ts fzLocal.TS0201_humidity).
static constexpr const auto& kWL_kDef_TS0201_humidity10 = ::zhc::tuya::z2m_white_labels::kTS0201;
extern const PreparedDefinition kDef_TS0201_humidity10{
    .zigbee_models            = kModels_TS0201_humidity10,
    .zigbee_models_count      = 1,
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = kManus_TS0201_humidity10,
    .manufacturer_names_count = sizeof(kManus_TS0201_humidity10)/sizeof(kManus_TS0201_humidity10[0]),
    .model                    = "TS0201",
    .vendor                   = "Tuya",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS0201,
    .exposes_count            = sizeof(kExposes_TS0201)/sizeof(kExposes_TS0201[0]),
    .white_labels=kWL_kDef_TS0201_humidity10, .white_labels_count=sizeof(kWL_kDef_TS0201_humidity10)/sizeof(kWL_kDef_TS0201_humidity10[0]),
    .from_zigbee              = kFz_TS0201_humidity10,
    .from_zigbee_count        = sizeof(kFz_TS0201_humidity10)/sizeof(kFz_TS0201_humidity10[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS0201,
    .bindings_count           = sizeof(kBindings_TS0201)/sizeof(kBindings_TS0201[0]),
};

}  // namespace zhc::devices::tuya
