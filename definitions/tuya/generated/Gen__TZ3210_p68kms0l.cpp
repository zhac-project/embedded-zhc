// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0207 / _TZ3210_p68kms0l).
// z2m-source: tuya.ts #RB-SRAIN01 (C5D: m.battery fz + genPowerCfg bind + reporting).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZ3210_p68kms0l[] = {
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "illuminance_raw", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 102, "illuminance_average_20min", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "illuminance_maximum_today", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 104, "cleaning_reminder", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 105, "rain_intensity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ3210_p68kms0l{ kEntries__TZ3210_p68kms0l, 6 };
constexpr FzConverter kFzDp__TZ3210_p68kms0l{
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
    .user_config       = &kMap__TZ3210_p68kms0l,
};
const FzConverter* const kFz__TZ3210_p68kms0l[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZ3210_p68kms0l,
    &::zhc::generic::kFzBattery,
};
constexpr TzConverter kTzDp__TZ3210_p68kms0l{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZ3210_p68kms0l,
};
const TzConverter* const kTz__TZ3210_p68kms0l[] = { &kTzDp__TZ3210_p68kms0l };
constexpr const char* kM__TZ3210_p68kms0l[] = { "TS0207" };
constexpr const char* kN__TZ3210_p68kms0l[] = { "_TZ3210_p68kms0l" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZ3210_p68kms0l[] = {
    {"illuminance_raw", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"illuminance_average_20min", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"illuminance_maximum_today", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"cleaning_reminder", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"rain_intensity", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"rain", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace
// z2m m.battery(): batteryPercentageRemaining {1_HOUR, MAX, 10}.
constexpr BindingSpec kZ2mBinds[] = { {1, 0x0001} };
constexpr ReportingSpec kZ2mReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x21, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
};

extern const PreparedDefinition kDefGen__TZ3210_p68kms0l{
    .zigbee_models=kM__TZ3210_p68kms0l,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ3210_p68kms0l,.manufacturer_names_count=1,
    .model="TS0207__TZ3210_p68kms0l",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZ3210_p68kms0l,.exposes_count=sizeof(kAutoExposes__TZ3210_p68kms0l)/sizeof(kAutoExposes__TZ3210_p68kms0l[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZ3210_p68kms0l,
    .from_zigbee_count=sizeof(kFz__TZ3210_p68kms0l)/sizeof(kFz__TZ3210_p68kms0l[0]),
    .to_zigbee=kTz__TZ3210_p68kms0l,
    .to_zigbee_count=sizeof(kTz__TZ3210_p68kms0l)/sizeof(kTz__TZ3210_p68kms0l[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
};
}  // namespace zhc::devices::tuya
