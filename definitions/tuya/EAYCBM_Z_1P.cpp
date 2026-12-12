// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: EARU EAYCBM-Z-1P smart circuit breaker with energy metering
// (`_TZE204_davzgqq0`; white label EAYCBM-Z-2P with RCD), new upstream in
// z2m v26.133.0.
//
//   dp6   phaseVariant2 — upstream's NARROW read (low two bytes of current
//         and power), reproduced as on ZBN-DJ-63.
//   dp17  thresholdBlocks([[4, "leakage"]]) and dp18 eaycbmThresholds
//         ([[1, over_current], [3, over_voltage], [4, under_voltage]]) — the
//         same 4-byte [code, on, value_be16] records dp::thresholds decodes,
//         publishing `<name>_breaker` / `<name>_threshold`.
//
// WRITES: the six dp18 keys (over_current / over_voltage / under_voltage,
// breaker + threshold) write through the Raw writer of tuya/raw_write.hpp
// (z2m thresholdBlocks.to, lib/tuya.ts:1599-1612): every write sends the three
// records of dp18 in table order, each value from the same message or the kept
// state; a value that is not known refuses the write, as z2m's converter
// throws. leakage_breaker / leakage_threshold (dp17) stay read-only: z2m
// exposes them ea.STATE ("the device ignores DP 17 writes").
//
//   dp19  `breaker_id` (z2m `raw` into e.text("breaker_id", STATE), tuya.ts:3352,3367): a string datapoint, dp::text, read only (Task 50).
//
// queryOnDeviceAnnounce (z2m tuya.ts:3318): the 2P variant only reports dp17/18
// when queried, so an Announce sends the dataQuery (on_event_query_on_announce).
//
// z2m-source: tuya.ts #EAYCBM-Z-1P.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/raw_write.hpp"

namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaThresholdDef kLeakageDefs[] = {
    { 4, "leakage_breaker", "leakage_threshold" },
};
constexpr ::zhc::tuya::TuyaThresholdTable kLeakage{ kLeakageDefs, 1 };

constexpr ::zhc::tuya::TuyaThresholdDef kEaycbmDefs[] = {
    { 1, "over_current_breaker",  "over_current_threshold"  },
    { 3, "over_voltage_breaker",  "over_voltage_threshold"  },
    { 4, "under_voltage_breaker", "under_voltage_threshold" },
};
constexpr ::zhc::tuya::TuyaThresholdTable kEaycbm{
    kEaycbmDefs, sizeof(kEaycbmDefs)/sizeof(kEaycbmDefs[0]) };

struct cfg_eaycbm {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(1, "energy", 100),
        ::zhc::tuya::dp::phase_variant2(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
        ::zhc::tuya::dp::binary(16, "state"),
        ::zhc::tuya::dp::thresholds(17, &kLeakage),
        ::zhc::tuya::dp::threshold_blocks(18, &kEaycbm),
        ::zhc::tuya::dp::text(19, "breaker_id"),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_eaycbm>;

constexpr Expose kExposes[] = {
    { "state",   ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0 },
    { "energy",  ExposeType::Numeric, ::zhc::Access::State, "kWh", nullptr, nullptr, 0 },
    { "power",   ExposeType::Numeric, ::zhc::Access::State, "W",   nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, ::zhc::Access::State, "V",   nullptr, nullptr, 0 },
    { "current", ExposeType::Numeric, ::zhc::Access::State, "A",   nullptr, nullptr, 0 },
    // Protection — written as the three dp18 records (see the header note); leakage stays read-only.
    { "over_current_breaker",    ExposeType::Binary,  ::zhc::Access::StateSet, nullptr,
      "Switch off when current exceeds the threshold", nullptr, 0 },
    { "over_current_threshold",  ExposeType::Numeric, ::zhc::Access::StateSet, "A",
      "Overcurrent threshold", nullptr, 0, ExposeCategory::State, 1, 63, 1 },
    { "over_voltage_breaker",    ExposeType::Binary,  ::zhc::Access::StateSet, nullptr,
      "Switch off when voltage exceeds the threshold", nullptr, 0 },
    { "over_voltage_threshold",  ExposeType::Numeric, ::zhc::Access::StateSet, "V",
      "Overvoltage threshold", nullptr, 0, ExposeCategory::State, 230, 300, 1 },
    { "under_voltage_breaker",   ExposeType::Binary,  ::zhc::Access::StateSet, nullptr,
      "Switch off when voltage drops below the threshold", nullptr, 0 },
    { "under_voltage_threshold", ExposeType::Numeric, ::zhc::Access::StateSet, "V",
      "Undervoltage threshold", nullptr, 0, ExposeCategory::State, 80, 220, 1 },
    { "leakage_breaker",   ExposeType::Binary,  ::zhc::Access::State, nullptr,
      "Residual current protection enabled (EAYCBM-Z-2P with RCD only)", nullptr, 0 },
    { "leakage_threshold", ExposeType::Numeric, ::zhc::Access::State, "mA",
      "Residual current trip threshold (EAYCBM-Z-2P with RCD only)", nullptr, 0 },
    { "breaker_id", ExposeType::String, ::zhc::Access::State, nullptr, "Breaker identifier", nullptr, 0 },
};

constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[]  = { "_TZE204_davzgqq0" };
constexpr WhiteLabel kWL[] = { {"EARU", "EAYCBM-Z-2P"} };

}  // namespace

extern const PreparedDefinition kDef_EAYCBM_Z_1P{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="EAYCBM-Z-1P", .vendor="EARU",
    .meta=nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL, .white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::tuya
