// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601_pir Haozee PIR sensor (TS0601 / _TZE200_f1pvdgoh, _TZE200_me6wtiqs, _TZE200_ghynnvos; `\0B` / _TZE200_f1pvdgoh,
// which the hub renders `?B`), z2m tuya.ts:17792-17828 (tuyaBase({dp: true})). Was three placeholder definitions that decoded nothing
// (a `state` / `battery` / `voltage` list, a genOnOff bind). z2m: DP1 occupancy (trueFalse0: `value === 0`), DP4 battery (raw),
// DP101 illuminance (raw); exposes occupancy, illuminance, battery; binds nothing; the magic packet at configure.
// z2m lists battery for every id but _TZE200_ghynnvos (Conecto COZIGPMS; its exposes are a function of the manufacturer, tuya.ts:17799-17806):
// that id is the second definition below, the same datapoint map and no battery expose. z2m decodes DP4 for every manufacturer.
// White labels: Immax 07527L (_TZE200_me6wtiqs), Conecto COZIGPMS (_TZE200_ghynnvos).
// z2m-source: tuya.ts #TS0601_pir.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kWhiteLabels_TS0601_pir = ::zhc::shared_tables::kTbl_WhiteLabel_8d3ecaf3e1d0;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary_inv(1,"occupancy"),
    ::zhc::tuya::dp::numeric(4,"battery",1),
    ::zhc::tuya::dp::numeric(101,"illuminance",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_f1pvdgoh","_TZE200_me6wtiqs"};
constexpr const char* kNg[]={"_TZE200_ghynnvos"};
// z2m: e.occupancy(), e.illuminance(), e.battery().
constexpr Expose kExp[] = {
    { "occupancy",   ExposeType::Binary,  Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0 },
    { "illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0 },
    { "battery",     ExposeType::Numeric, Access::State, "%",  "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0 },
};
// _TZE200_ghynnvos: the same list without battery (tuya.ts:17802-17804).
constexpr Expose kExpGhynnvos[] = { kExp[0], kExp[1] };
}

constexpr FingerprintPair kFp_TS0601_pir[] = { {"?B", "_TZE200_f1pvdgoh"} };
extern const PreparedDefinition kDefTS0601_pir{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_pir",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels_TS0601_pir,.white_labels_count=sizeof(kWhiteLabels_TS0601_pir)/sizeof(kWhiteLabels_TS0601_pir[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .fingerprints=kFp_TS0601_pir, .fingerprints_count=sizeof(kFp_TS0601_pir)/sizeof(kFp_TS0601_pir[0]),
};

// _TZE200_ghynnvos (Conecto COZIGPMS): z2m's TS0601_pir without the battery expose; DP4 still decodes.
extern const PreparedDefinition kDefTS0601_pir_ghynnvos{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kNg,.manufacturer_names_count=sizeof(kNg)/sizeof(kNg[0]),.model="TS0601_pir",
    .vendor="Tuya",.meta=nullptr,.exposes=kExpGhynnvos,.exposes_count=sizeof(kExpGhynnvos)/sizeof(kExpGhynnvos[0]),
    .white_labels=kWhiteLabels_TS0601_pir,.white_labels_count=sizeof(kWhiteLabels_TS0601_pir)/sizeof(kWhiteLabels_TS0601_pir[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
};
}
