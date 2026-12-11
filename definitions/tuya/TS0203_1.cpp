// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0203_1 — door sensor with scene switch.
// z2m-source: tuya.ts #TS0203_1
//   tuyaBase({dp}) + fz ias_contact_alarm_1 / battery / ias_contact_alarm_1_report; DP 101 action {single 0, double 1,
//   hold 2}. configure: magic packet.
//   kFzIasZoneAlarmContactTB = ias_contact_alarm_1 + ias_contact_alarm_1_report: contact = !bit 0, tamper, battery_low from the
//   status change, a zoneStatus report and a read response.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kActions = ::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48;
static constexpr const auto& kDpEntries = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d3831ee794b4;
constexpr ::zhc::tuya::TuyaDatapointMap kDpMap{kDpEntries, sizeof(kDpEntries) / sizeof(kDpEntries[0])};
constexpr FzConverter kFzDp{ .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
    .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID,
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints }, .user_config = &kDpMap };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasZoneAlarmContactTB,
    &::zhc::generic::kFzBattery,
    &kFzDp,
};
constexpr const char* kEnum0[] = { "single", "double", "hold" };
constexpr const char* kModels[] = { "TS0203" };
constexpr const char* kManus[] = {
    "_TZ3210_jowhpxop",
};
constexpr Expose kExposes[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, "Indicates if the contact is closed (= true) or open (= false)", nullptr, 0, ExposeCategory::State},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is tampered", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Diagnostic},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Linkoze", "LKDSZ001"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0203_1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0203_1", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
