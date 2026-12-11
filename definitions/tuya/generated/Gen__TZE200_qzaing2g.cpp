// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_qzaing2g).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_qzaing2g[] = {
    { 16, "backlight_mode", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 21, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 22, "power", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 23, "voltage", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 101, "child_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 141, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(142, "brightness"),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_qzaing2g{ kEntries__TZE200_qzaing2g, 7 };
constexpr FzConverter kFzDp__TZE200_qzaing2g{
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
    .user_config       = &kMap__TZE200_qzaing2g,
};
const FzConverter* const kFz__TZE200_qzaing2g[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_qzaing2g,
};
constexpr TzConverter kTzDp__TZE200_qzaing2g{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_qzaing2g,
};
const TzConverter* const kTz__TZE200_qzaing2g[] = { &kTzDp__TZE200_qzaing2g };
constexpr const char* kM__TZE200_qzaing2g[] = { "TS0601" };
constexpr const char* kN__TZE200_qzaing2g[] = { "_TZE200_qzaing2g" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE200_qzaing2g[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_qzaing2g{
    .zigbee_models=kM__TZE200_qzaing2g,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_qzaing2g,.manufacturer_names_count=1,
    .model="TS0601__TZE200_qzaing2g",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_qzaing2g,.exposes_count=sizeof(kAutoExposes__TZE200_qzaing2g)/sizeof(kAutoExposes__TZE200_qzaing2g[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_qzaing2g,
    .from_zigbee_count=sizeof(kFz__TZE200_qzaing2g)/sizeof(kFz__TZE200_qzaing2g[0]),
    .to_zigbee=kTz__TZE200_qzaing2g,
    .to_zigbee_count=sizeof(kTz__TZE200_qzaing2g)/sizeof(kTz__TZE200_qzaing2g[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
