// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya WHD02 wall switch module (z2m v26.139.0): zigbeeModel AY301Z (AOYAN AY301Z white label) and 16
// TS0001 + 6 TS000F ids, which ZHAC used to give to the generic TS0001 / TS000F; replaces the never-matching
// generated stub Gen__TZ3000_hktqahrq.
// z2m: tuyaBase() + tuyaOnOff({switchType, onOffCountdown, inchingSwitch for _TZ3000_skueekg3 / TS0001}) +
//   the Tuya private cluster; configure = magic packet, bind genOnOff, reporting.onOff (endpoint 1).
//   state, countdown (onTime 0x4001 / onWithTimedOff), power_on_behavior (genOnOff 0x8002, tuyaOnOff's default
//   power_on_behavior_1), switch_type (0xE001 0xD030).
// Deferred: inching_control_set (manuSpecificTuya4 base64 composite; only _TZ3000_skueekg3 TS0001), as on
//   TS0001_bzzgvet0.cpp kDef_TS0001_udl7uyd2.
// z2m-source: tuya.ts #WHD02
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const char* kPowerOnOpts[] = { "off", "on", "previous" };
constexpr const char* kSwitchTypeOpts[] = { "toggle", "state", "momentary" };
constexpr Expose kExposes[] = {
    { "state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "countdown",         ExposeType::Numeric, Access::StateSet, "s",
      "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1 },
    { "power_on_behavior", ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kPowerOnOpts, 3,
      ExposeCategory::Config },
    { "switch_type",       ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kSwitchTypeOpts, 3,
      ExposeCategory::Config },
};
constexpr BindingSpec kBindings[] = { {1, 0x0006} };
constexpr WhiteLabel kWhiteLabels[] = { {"Tuya", "iHSW02"}, {"AOYAN", "AY301Z"}, {"Tuya", "QS-zigbee-S08-16A-RF"} };
constexpr const char* kModels[] = { "AY301Z" };
constexpr FingerprintPair kFp[] = {
    {"TS0001", "_TZ3000_hktqahrq"}, {"TS0001", "_TZ3000_q6a3tepg"}, {"TS0001", "_TZ3000_skueekg3"},
    {"TS0001", "_TZ3000_npzfdcof"}, {"TS0001", "_TZ3000_5ng23zjs"}, {"TS0001", "_TZ3000_rmjr4ufz"},
    {"TS0001", "_TZ3000_v7gnj3ad"}, {"TS0001", "_TZ3000_3a9beq8a"}, {"TS0001", "_TZ3000_ark8nv4y"},
    {"TS0001", "_TZ3000_mx3vgyea"}, {"TS0001", "_TZ3000_fdxihpp7"}, {"TS0001", "_TZ3000_qsp2pwtf"},
    {"TS0001", "_TZ3000_kycczpw8"}, {"TS0001", "_TZ3000_46t1rvdu"}, {"TS0001", "_TZ3000_bhcpnvud"},
    {"TS0001", "_TZ3000_i9oy2rdq"},
    {"TS000F", "_TZ3000_hktqahrq"}, {"TS000F", "_TZ3000_m9af2l6g"}, {"TS000F", "_TZ3000_mx3vgyea"},
    {"TS000F", "_TZ3000_skueekg3"}, {"TS000F", "_TZ3000_dlhhrhs8"}, {"TS000F", "_TZ3000_fdxihpp7"},
};
}  // namespace

extern const PreparedDefinition kDef_WHD02{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="WHD02", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=::zhc::tuya::kReportsOnOff_1ep, .reports_count=::zhc::tuya::kReportsOnOff_1ep_count,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::tuya
