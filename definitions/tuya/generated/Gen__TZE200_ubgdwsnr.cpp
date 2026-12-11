// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS110E / _TZE200_ubgdwsnr).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_ubgdwsnr[] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(2, "brightness_l1"),
    { 7, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::scale_0_254(8, "brightness_l2"),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_ubgdwsnr{ kEntries__TZE200_ubgdwsnr, 4 };
constexpr FzConverter kFzDp__TZE200_ubgdwsnr{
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
    .user_config       = &kMap__TZE200_ubgdwsnr,
};
const FzConverter* const kFz__TZE200_ubgdwsnr[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_ubgdwsnr,
};
constexpr TzConverter kTzDp__TZE200_ubgdwsnr{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_ubgdwsnr,
};
const TzConverter* const kTz__TZE200_ubgdwsnr[] = { &kTzDp__TZE200_ubgdwsnr };
constexpr const char* kM__TZE200_ubgdwsnr[] = { "TS110E" };
constexpr const char* kN__TZE200_ubgdwsnr[] = { "_TZE200_ubgdwsnr" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE200_ubgdwsnr[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_ubgdwsnr{
    .zigbee_models=kM__TZE200_ubgdwsnr,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_ubgdwsnr,.manufacturer_names_count=1,
    .model="TS110E__TZE200_ubgdwsnr",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_ubgdwsnr,.exposes_count=sizeof(kAutoExposes__TZE200_ubgdwsnr)/sizeof(kAutoExposes__TZE200_ubgdwsnr[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_ubgdwsnr,
    .from_zigbee_count=sizeof(kFz__TZE200_ubgdwsnr)/sizeof(kFz__TZE200_ubgdwsnr[0]),
    .to_zigbee=kTz__TZE200_ubgdwsnr,
    .to_zigbee_count=sizeof(kTz__TZE200_ubgdwsnr)/sizeof(kTz__TZE200_ubgdwsnr[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
