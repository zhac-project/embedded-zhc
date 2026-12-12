// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZM-35H-Q — PIR motion sensor.
// z2m-source: tuya.ts #ZM-35H-Q
//   fz ias_occupancy_alarm_1 + battery + fzLocal.ZM35HQ_attr; tz tzLocal.ZM35HQ_attr; configure: magic packet.
// Task 54: legacy fz ZM35HQ_battery (lib/legacy.ts:1225-1236): manuSpecificTuya DP4 -> `battery` (raw %), next to the genPowerCfg battery.
// Not ported: m.quirkCheckinInterval (the hub has its own battery availability rule).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/zm35hq.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaDpMapEntry kDpEntries[] = { ::zhc::tuya::dp::numeric(4, "battery") };
constexpr ::zhc::tuya::TuyaDatapointMap kDpMap{ kDpEntries, sizeof(kDpEntries)/sizeof(kDpEntries[0]) };
constexpr FzConverter kFzDp{ .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
    .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID,
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints }, .user_config = &kDpMap };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzIasOccupancyAlarm1Report,   // fzLocal.ZM35HQ_attr's zoneStatus branch
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasZoneConfig,
    &kFzDp,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_0563d594bd9d;
constexpr const char* kEnum0[] = { "low", "medium", "high" };
constexpr const char* kEnum1[] = { "30", "60", "120" };
constexpr const char* kModels[] = { "TS0202" };
constexpr const char* kManus[] = {
    "_TZ3040_fwxuzcf4", "_TZ3040_msl6wxk9",
};
constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0, ExposeCategory::State},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "PIR sensor sensitivity", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"keep_time", ExposeType::Enum, Access::StateSet, nullptr, "PIR keep time in seconds", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Aubess", "40ZH-O"},
};
}  // namespace

extern const PreparedDefinition kDef_ZM_35H_Q{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZM-35H-Q", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .tuya_legacy_datapoints = true,   // z2m reads DP4 with legacy.fromZigbee.ZM35HQ_battery: no TSN retransmit filter (lib/legacy.ts:1225-1236)
};
}  // namespace zhc::devices::tuya
