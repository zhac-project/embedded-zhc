// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0002_basic 2-gang switch module — the 15 fingerprints z2m lists for it. Their generated
// per-fingerprint copies were neutered stubs, so they fell to the bare TS0002 definition.
// z2m-source: tuya.ts #TS0002_basic
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2"],
//       switchType: (m) => m !== "_TZ3210_jqg2a5yn",
//       powerOutageMemory: (m) => !["_TZ3210_6smingw0", "_TZ3210_jqg2a5yn"].includes(m),
//       onOffCountdown: (m) => ["_TZ3000_hznzbl0x", "_TZ3210_6smingw0", "_TZ3210_jqg2a5yn"].includes(m),
//       indicatorMode / backlightModeOffOn: (m) => ["_TZ3210_6smingw0", "_TZ3210_jqg2a5yn"].includes(m),
//       inchingSwitch: (m) => m === "_TZ3210_jqg2a5yn"})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff + reporting.onOff {0, 1 h, 0} on 1 and 2.
//
// The predicates only choose the exposes (every converter is registered for every manufacturer), so the four
// manufacturer groups share converters and configure and differ in their expose tables. state_lN and
// countdown_lN per gang; bare, as z2m exposes them: power_outage_memory (genOnOff moesStartUpOnOff 0x8002,
// on / off / restore; z2m's fz postfixes the endpoint — ruling W2-T1), switch_type (0xD030), backlight_mode
// (0x5000) and indicator_mode (0x8001). Inching: definitions/tuya/inching.hpp (W6-T3; writers on
// every TS0002_basic definition as z2m's toZigbee, exposes on _TZ3210_jqg2a5yn). Not ported:
// configureSetPowerSourceWhenUnknown.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    ZHC_TUYA_INCHING_TZ_2,
};
constexpr const char* kModels[] = { "TS0002" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip[] = { "power_outage_memory", "switch_type", "backlight_mode", "indicator_mode" };
constexpr BindingSpec kBindings[] = { {1, 0x0006}, {2, 0x0006} };
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};

constexpr const char* kPomValues[] = { "on", "off", "restore" };
constexpr const char* kSwitchTypes[] = { "toggle", "state", "momentary" };
constexpr const char* kIndicatorModes[] = { "off", "off/on", "on/off", "on" };
#define STATES \
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define POM \
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", \
     kPomValues, sizeof(kPomValues) / sizeof(kPomValues[0]), ExposeCategory::Config}
#define SWITCH_TYPE \
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the switch", kSwitchTypes, \
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config}
// tuyaExposes.countdown(): 0 … 43200 s, step 1. z2m's onOffCountdown predicate exposes ONE bare `countdown`
// (written to the default endpoint, l1); the decoder still publishes countdown_l1 / countdown_l2 as z2m's
// postfixWithEndpointName does (ledger 245).
#define COUNTDOWN \
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, \
     0, 43200, 1}
#define LEDS \
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kIndicatorModes, \
     sizeof(kIndicatorModes) / sizeof(kIndicatorModes[0]), ExposeCategory::Config}, \
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0, \
     ExposeCategory::Config}

// switch_type + power_outage_memory.
constexpr const char* kManusPlain[] = {
    "_TZ3000_01gpyda5", "_TZ3000_bvrlqyj7", "_TZ3000_7ed9cqgi", "_TZ3000_zmy4lslw", "_TZ3000_ruxexjfz",
    "_TZ3000_4xfqlgqo", "_TZ3000_hojntt34", "_TZ3000_eei0ubpy", "_TZ3000_qaa59zqd", "_TZ3000_lmlsduws",
    "_TZ3000_fbjdkph9", "_TZ3000_zbfya6h0",
};
constexpr Expose kExposesPlain[] = { STATES, POM, SWITCH_TYPE };
// … + countdown.
constexpr const char* kManusCountdown[] = { "_TZ3000_hznzbl0x" };
constexpr Expose kExposesCountdown[] = { STATES, POM, SWITCH_TYPE, COUNTDOWN };
// switch_type + countdown + indicator / backlight, no power-on setting.
constexpr const char* kManusLeds[] = { "_TZ3210_6smingw0" };
constexpr Expose kExposesLeds[] = { STATES, SWITCH_TYPE, COUNTDOWN, LEDS };
// countdown + indicator / backlight (+ inching).
constexpr const char* kManusInching[] = { "_TZ3210_jqg2a5yn" };
constexpr Expose kExposesInching[] = { STATES, COUNTDOWN, LEDS, ZHC_TUYA_INCHING_EXPOSES_2 };
#undef STATES
#undef POM
#undef SWITCH_TYPE
#undef COUNTDOWN
#undef LEDS

constexpr WhiteLabel kWhiteLabels[] = {
    {"OXT", "SWTZ22"},
    {"Moes", "ZM-104B-M"},
    {"pcblab.io", "RR620ZB"},
    {"Nous", "L13Z"},
    {"Mercator Ikuü", "SSW02"},
    {"Aubess", "TMZ02"},
    {"RSH", "TS0002_basic_2"},
    {"EKAZA", "EKAC-T3092Z"},
    {"Nova Digital", "NTZB-01"},
    {"Nova Digital", "SA-2"},
};
}  // namespace

#define TS0002_BASIC(var, manus_, exposes_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0002_basic", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]), \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]), \
    };
TS0002_BASIC(kDef_TS0002_basic, kManusPlain, kExposesPlain)
TS0002_BASIC(kDef_TS0002_basic_countdown, kManusCountdown, kExposesCountdown)
TS0002_BASIC(kDef_TS0002_basic_leds, kManusLeds, kExposesLeds)
TS0002_BASIC(kDef_TS0002_basic_inching, kManusInching, kExposesInching)
#undef TS0002_BASIC
}  // namespace zhc::devices::tuya
