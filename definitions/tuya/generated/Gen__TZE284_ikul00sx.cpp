// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_ikul00sx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_ikul00sx[] = {
    { 1, "fan_state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 104, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::brightness_steps(105, "brightness"),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_ikul00sx{ kEntries__TZE284_ikul00sx, sizeof(kEntries__TZE284_ikul00sx) / sizeof(kEntries__TZE284_ikul00sx[0]) };
constexpr FzConverter kFzDp__TZE284_ikul00sx{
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
    .user_config       = &kMap__TZE284_ikul00sx,
};
const FzConverter* const kFz__TZE284_ikul00sx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_ikul00sx,
};
constexpr TzConverter kTzDp__TZE284_ikul00sx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_ikul00sx,
};
const TzConverter* const kTz__TZE284_ikul00sx[] = { &kTzDp__TZE284_ikul00sx };
constexpr const char* kM__TZE284_ikul00sx[] = { "TS0601" };
constexpr const char* kN__TZE284_ikul00sx[] = { "_TZE284_ikul00sx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE284_ikul00sx[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"fan_state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"fan_speed", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 5, 1},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_ikul00sx{
    .zigbee_models=kM__TZE284_ikul00sx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_ikul00sx,.manufacturer_names_count=1,
    .model="TS0601_fan_5_levels_and_light_5_levels",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_ikul00sx,.exposes_count=sizeof(kAutoExposes__TZE284_ikul00sx)/sizeof(kAutoExposes__TZE284_ikul00sx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_ikul00sx,
    .from_zigbee_count=sizeof(kFz__TZE284_ikul00sx)/sizeof(kFz__TZE284_ikul00sx[0]),
    .to_zigbee=kTz__TZE284_ikul00sx,
    .to_zigbee_count=sizeof(kTz__TZE284_ikul00sx)/sizeof(kTz__TZE284_ikul00sx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
