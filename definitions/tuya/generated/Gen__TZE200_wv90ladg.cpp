// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #HT-08
// ETOP HT-08: wall-mount thermostat. z2m legacy `etop_thermostat` converters (tuya.ts:12646-12677; lib/legacy.ts:2329-2376 fz, :5279-5313 and :5395-5425 tz), ported in
// tuya/etop_thermostat.hpp (shared with HT-10). Flat exposes, no climate composite (owner ruling). The write controls heating: the encode is
// host-tested against z2m's own converters, the device behaviour is UNVERIFIED (no hardware). Task 43: this was a "fill in DP map" placeholder
// (`TS0601__TZE200_wv90ladg`: state / battery / voltage, no writer).
// Not ported: the `weekly_schedule` of z2m's schedule converters (DP101-107, in no expose; the hub has no object values); `meta.timeout`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/etop_thermostat.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_wv90ladg" };
constexpr const char* kSystemModeWords[] = {"off", "heat", "auto"};
constexpr const char* kRunningWords[] = {"idle", "heat"};
// z2m's exposes in its order, the climate composite listed flat (tuya.ts:12646-12677; descriptions from lib/exposes.ts).
constexpr Expose kExp[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0},
    {"away_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable away mode", nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device", nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModeWords, sizeof(kSystemModeWords)/sizeof(kSystemModeWords[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningWords, sizeof(kRunningWords)/sizeof(kRunningWords[0])},
};
// z2m lists the old firmware by its model id with a trailing NUL (`v90ladg\u0000`); the hub ends a Basic text at the NUL, so the pair carries it without.
constexpr FingerprintPair kFp[] = { {"v90ladg", "_TYST11_wv90ladg"} };
}
extern const PreparedDefinition kDefGen__TZE200_wv90ladg{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="HT-08",.vendor="ETOP",
    .meta=nullptr,.exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=::zhc::tuya::etop::kFzList, .from_zigbee_count=sizeof(::zhc::tuya::etop::kFzList)/sizeof(::zhc::tuya::etop::kFzList[0]),
    .to_zigbee=::zhc::tuya::etop::kTzList, .to_zigbee_count=sizeof(::zhc::tuya::etop::kTzList)/sizeof(::zhc::tuya::etop::kTzList[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
