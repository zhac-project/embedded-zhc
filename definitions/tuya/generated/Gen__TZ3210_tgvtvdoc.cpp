// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0207 / _TZ3210_tgvtvdoc).
// z2m-source: tuya.ts #RB-SRAIN01 (C5D: m.battery fz + genPowerCfg bind + reporting).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZ3210_tgvtvdoc = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_ee7dc96b20e6;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ3210_tgvtvdoc{ kEntries__TZ3210_tgvtvdoc, 6 };
constexpr FzConverter kFzDp__TZ3210_tgvtvdoc{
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
    .user_config       = &kMap__TZ3210_tgvtvdoc,
};
// z2m m.iasZoneAlarm({zoneType: "rain", zoneAttributes: ["alarm_1"]}): `rain` = bit 0 and nothing else, from the status change, a zoneStatus
// report and a read response.
constexpr ::zhc::generic::IasZoneAlarmCfg kIasCfg__TZ3210_tgvtvdoc{ "rain", nullptr, ::zhc::generic::kIasAlarm1, false };
constexpr FzConverter kFzIas__TZ3210_tgvtvdoc = ::zhc::generic::ias_zone_alarm_fz(&kIasCfg__TZ3210_tgvtvdoc);
const FzConverter* const kFz__TZ3210_tgvtvdoc[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzIas__TZ3210_tgvtvdoc,
    &kFzDp__TZ3210_tgvtvdoc,
    &::zhc::generic::kFzBattery,
};
constexpr TzConverter kTzDp__TZ3210_tgvtvdoc{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZ3210_tgvtvdoc,
};
const TzConverter* const kTz__TZ3210_tgvtvdoc[] = { &kTzDp__TZ3210_tgvtvdoc };
constexpr const char* kM__TZ3210_tgvtvdoc[] = { "TS0207" };
constexpr const char* kN__TZ3210_tgvtvdoc[] = { "_TZ3210_tgvtvdoc" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZ3210_tgvtvdoc = ::zhc::shared_tables::kTbl_Expose_fdfec72ed7c9;
// --- end auto-generated exposes ---
}  // namespace
// z2m m.battery(): batteryPercentageRemaining {1_HOUR, MAX, 10}.
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x21, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
};

extern const PreparedDefinition kDefGen__TZ3210_tgvtvdoc{
    .zigbee_models=kM__TZ3210_tgvtvdoc,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ3210_tgvtvdoc,.manufacturer_names_count=1,
    .model="RB-SRAIN01",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZ3210_tgvtvdoc,.exposes_count=sizeof(kAutoExposes__TZ3210_tgvtvdoc)/sizeof(kAutoExposes__TZ3210_tgvtvdoc[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZ3210_tgvtvdoc,
    .from_zigbee_count=sizeof(kFz__TZ3210_tgvtvdoc)/sizeof(kFz__TZ3210_tgvtvdoc[0]),
    .to_zigbee=kTz__TZ3210_tgvtvdoc,
    .to_zigbee_count=sizeof(kTz__TZ3210_tgvtvdoc)/sizeof(kTz__TZ3210_tgvtvdoc[0]),
    .configure=nullptr,
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
    .power_source_when_unknown=0x03,
};
}  // namespace zhc::devices::tuya
