// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_vrfecyku).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/motion_sensors.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_vrfecyku = ::zhc::tuya::kMirHe200Rows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_vrfecyku{ kEntries__TZE200_vrfecyku, sizeof(kEntries__TZE200_vrfecyku)/sizeof(kEntries__TZE200_vrfecyku[0]) };
constexpr FzConverter kFzDp__TZE200_vrfecyku{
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
    .user_config       = &kMap__TZE200_vrfecyku,
};
const FzConverter* const kFz__TZE200_vrfecyku[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_vrfecyku,
};
constexpr TzConverter kTzDp__TZE200_vrfecyku{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_vrfecyku,
};
const TzConverter* const kTz__TZE200_vrfecyku[] = { &kTzDp__TZE200_vrfecyku };
constexpr const char* kM__TZE200_vrfecyku[] = { "TS0601" };
constexpr const char* kN__TZE200_vrfecyku[] = { "_TZE200_vrfecyku" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_vrfecyku_4[] = {"standing_still", "moving_forward", "moving_backward"};
constexpr const char* kAutoOpts__TZE200_vrfecyku_6[] = {"default", "area", "toilet", "bedroom", "parlour", "office", "hotel"};
constexpr const char* kAutoOpts__TZE200_vrfecyku_7[] = {"ON", "OFF"};
constexpr const char* kAutoOpts__TZE200_vrfecyku_10[] = {"none", "maybe_fall", "fall"};
constexpr Expose kAutoExposes__TZE200_vrfecyku[] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_speed", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"motion_direction", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_vrfecyku_4, 3},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"radar_scene", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vrfecyku_6, 7},
    {"tumble_switch", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vrfecyku_7, 2},
    {"fall_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"tumble_alarm_time", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 1},
    {"fall_down_status", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_vrfecyku_10, 3},
    {"static_dwell_alarm", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_vrfecyku{
    .zigbee_models=kM__TZE200_vrfecyku,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_vrfecyku,.manufacturer_names_count=1,
    .model="MIR-HE200-TY",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_vrfecyku,.exposes_count=sizeof(kAutoExposes__TZE200_vrfecyku)/sizeof(kAutoExposes__TZE200_vrfecyku[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_vrfecyku,
    .from_zigbee_count=sizeof(kFz__TZE200_vrfecyku)/sizeof(kFz__TZE200_vrfecyku[0]),
    .to_zigbee=kTz__TZE200_vrfecyku,
    .to_zigbee_count=sizeof(kTz__TZE200_vrfecyku)/sizeof(kTz__TZE200_vrfecyku[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .config_steps=::zhc::tuya::kMirConfigSteps,
    .config_steps_count=sizeof(::zhc::tuya::kMirConfigSteps)/sizeof(::zhc::tuya::kMirConfigSteps[0]),
    .config_callbacks=::zhc::tuya::kMirConfigCallbacks,
    .config_callbacks_count=sizeof(::zhc::tuya::kMirConfigCallbacks)/sizeof(::zhc::tuya::kMirConfigCallbacks[0]),
    .configure_first = true,   // z2m: tuyaBase's magic packet precedes the definition's own configure; a failing step must not withhold it
};
}  // namespace zhc::devices::tuya
