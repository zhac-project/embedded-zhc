// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Nova Digital NFZB-2 2-gang switch with backlight, countdown and
// inching (z2m v26.92.0 parity, added v26.82.0).
// z2m-source: nova_digital.ts #NFZB-2  (fingerprint TS0002 / _TZ3210_5ksufhqi)
//   tuya.modernExtend.tuyaBase()
//   tuya.modernExtend.tuyaOnOff({powerOutageMemory, backlightModeOffOn, indicatorMode, onOffCountdown,
//                                inchingSwitch, endpoints: ["l1", "l2"]})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff + reporting.onOff on 1 and 2.
//
// One of the three devices the family-modelID coverage bug hid: it shares the
// TS0002 modelID with existing defs but is a distinct device by manufacturer.
//
// Per gang: state_lN and countdown_lN (genOnOff onTime / offWaitTime, set by onWithTimedOff).
// Device-wide and bare, as z2m exposes them: power_outage_memory (genOnOff 0x8002),
// backlight_mode (0x5000 tuyaBacklightSwitch, binary ON / OFF), indicator_mode (0x8001).
// Inching (W6-T3, definitions/tuya/inching.hpp): z2m's set-only composite inching_control_set as one object
// value, or the flat inching_control_N / inching_time_N with the sibling from the same message or the kept
// state (a flat key with an unknown sibling is refused — nothing is invented).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nova_digital {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    ZHC_TUYA_INCHING_TZ_2,
};
constexpr const char* kModels[] = { "TS0002" };
constexpr const char* kManus[]  = { "_TZ3210_5ksufhqi" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip[] = { "power_outage_memory", "backlight_mode", "indicator_mode" };
constexpr const char* kPomOpts[] = { "on", "off", "restore" };
constexpr const char* kIndicatorOpts[] = { "off", "off/on", "on/off", "on" };
// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define GANG(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"countdown_" l, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, \
     0, 43200, 1}
constexpr Expose kExposes[] = {
    GANG("l1"), GANG("l2"),
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage",
     kPomOpts, sizeof(kPomOpts) / sizeof(kPomOpts[0]), ExposeCategory::Config},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, "Mode of the backlight", nullptr, 0,
     ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode",
     kIndicatorOpts, sizeof(kIndicatorOpts) / sizeof(kIndicatorOpts[0]), ExposeCategory::Config},
    ZHC_TUYA_INCHING_EXPOSES_2,
};
#undef GANG
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_dbdfe188fa2a;
}  // namespace

extern const PreparedDefinition kDef_NFZB_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="NFZB-2", .vendor="Nova Digital",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::nova_digital
