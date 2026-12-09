// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0001 / _TZ3210_dse8ogfy).
// z2m-source: tuya.ts #TS0001_fingerbot (C5D: fz.on_off + tz.on_off, genOnOff bind).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZ3210_dse8ogfy_mode_dp101[] = {
    { 0, "click" },
    { 1, "switch" },
    { 2, "program" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZ3210_dse8ogfy_reverse_dp104_on[] = { { 1, "ON" } };   // EnumBool: the true raw value (W6-T7c2)
constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZ3210_dse8ogfy_reverse_dp104[] = {
    { 1, "ON" },
    { 0, "OFF" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZ3210_dse8ogfy[] = {
    { 101, "mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZ3210_dse8ogfy_mode_dp101, sizeof(kEnum__TZ3210_dse8ogfy_mode_dp101)/sizeof(kEnum__TZ3210_dse8ogfy_mode_dp101[0]) },
    { 102, "lower", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "delay", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "reverse", ::zhc::TuyaDpType::Enum, 1, kEnum__TZ3210_dse8ogfy_reverse_dp104_on, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 105, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "upper", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 109, "program", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ3210_dse8ogfy{ kEntries__TZ3210_dse8ogfy, 7 };
constexpr FzConverter kFzDp__TZ3210_dse8ogfy{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZ3210_dse8ogfy,
};
const FzConverter* const kFz__TZ3210_dse8ogfy[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZ3210_dse8ogfy,
    &::zhc::generic::kFzOnOff,
};
constexpr TzConverter kTzDp__TZ3210_dse8ogfy{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x04,   // z2m meta tuyaSendCommand "sendData" (W6-T7c2, T7c review I-3)
    .fn          = &::zhc::tuya::tz_tuya_send_data,
    .user_config = &kMap__TZ3210_dse8ogfy,
};
const TzConverter* const kTz__TZ3210_dse8ogfy[] = { &::zhc::generic::kTzOnOff, &kTzDp__TZ3210_dse8ogfy };
constexpr const char* kM__TZ3210_dse8ogfy[] = { "TS0001" };
constexpr const char* kN__TZ3210_dse8ogfy[] = { "_TZ3210_dse8ogfy" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZ3210_dse8ogfy_2[] = {"click", "switch", "program"};
constexpr Expose kAutoExposes__TZ3210_dse8ogfy[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ3210_dse8ogfy_2, 3},
    {"lower", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 50, 100, 1},
    {"upper", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 50, 1},
    {"delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"reverse", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"touch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

// z2m configure: reporting.bind(device.getEndpoint(1), ["genOnOff"]).
constexpr BindingSpec kZ2mBinds[] = { {1, 0x0006} };

constexpr WhiteLabel kWhiteLabels_Gen_TZ3210_dse8ogfy[] = {
    {"Adaprox","TS0001_fingerbot_1"},
};
extern const PreparedDefinition kDefGen__TZ3210_dse8ogfy{
    .zigbee_models=kM__TZ3210_dse8ogfy,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ3210_dse8ogfy,.manufacturer_names_count=1,
    .model="TS0001__TZ3210_dse8ogfy",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZ3210_dse8ogfy,.exposes_count=sizeof(kAutoExposes__TZ3210_dse8ogfy)/sizeof(kAutoExposes__TZ3210_dse8ogfy[0]),
    .white_labels=kWhiteLabels_Gen_TZ3210_dse8ogfy, .white_labels_count=sizeof(kWhiteLabels_Gen_TZ3210_dse8ogfy)/sizeof(kWhiteLabels_Gen_TZ3210_dse8ogfy[0]),
    .from_zigbee=kFz__TZ3210_dse8ogfy,
    .from_zigbee_count=sizeof(kFz__TZ3210_dse8ogfy)/sizeof(kFz__TZ3210_dse8ogfy[0]),
    .to_zigbee=kTz__TZ3210_dse8ogfy,
    .to_zigbee_count=sizeof(kTz__TZ3210_dse8ogfy)/sizeof(kTz__TZ3210_dse8ogfy[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
};
}  // namespace zhc::devices::tuya
