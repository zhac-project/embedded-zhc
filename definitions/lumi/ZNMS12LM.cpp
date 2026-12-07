// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNMS12LM door lock S2.
// z2m-source: lumi.ts #ZNMS12LM (lumi.lock.acn02).
// z2m: lumi_basic (battery % on meta {min 3000, max 4200} mV), lumi_door_lock_report
// (0xFFF6 status → action / state / reverse, open / failed / bell / language; the
// 0xFF01 users branch is not decoded, see the lock converter) and lumi_door_lock_low_battery (genPowerCfg batteryAlarmMask → battery_low).
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::lumi::LumiBasicOpts kBasicOpts{false, nullptr, false, 3000, 4200};
constexpr FzConverter kFzBasic{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &::zhc::lumi::fz_lumi_basic },
    .user_config       = &kBasicOpts,
};
// lumi_door_lock_low_battery: batteryAlarmMask (0x0035).
constexpr ::zhc::generic::ZclAttrRow kLowBatteryRows[] = {
    {0x0035, "battery_low", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool}};
constexpr ::zhc::generic::ZclAttrMap kLowBatteryMap{kLowBatteryRows, std::size(kLowBatteryRows)};
constexpr FzConverter kFzLowBattery = ::zhc::generic::zcl_attr_fz("genPowerCfg", &kLowBatteryMap);

const FzConverter* const kFz[] = { &kFzBasic, &::zhc::lumi::kFzLumiDoorLockReport, &kFzLowBattery };
constexpr const char* kModels[] = { "lumi.lock.acn02" };
// state / reverse: z2m's binary values "UNLOCK" (value_on) / "LOCK" (value_off), published
// as the binary true / false (the hub's binary convention, HA payload_on "1").
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"state", ExposeType::Binary, Access::State, nullptr, "true = unlocked (z2m UNLOCK), false = locked", nullptr, 0},
    {"reverse", ExposeType::Binary, Access::State, nullptr,
     "true = reverse lock off (z2m UNLOCK), false = reverse locked", nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::lumi::kLumiLockActions,
     std::size(::zhc::lumi::kLumiLockActions)},
};
}  // namespace

extern const PreparedDefinition kDefZNMS12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNMS12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
};
}  // namespace zhc::devices::lumi
