// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tuya TS0601_sos SOS panic button (z2m v26.139.0 tuya.ts:6725-6738), hand-edited from the generated stub: DP23 is
// valueConverter.static("emergency") (lib/tuya.ts:1784) — any report of it is the action "emergency", not the DP's number.
// z2m-source: tuya.ts #TS0601_sos.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_2baujqot[] = {
    ::zhc::tuya::dp::static_label(23, "action", "emergency"),
    { 3, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_2baujqot{ kEntries__TZE284_2baujqot, sizeof(kEntries__TZE284_2baujqot)/sizeof(kEntries__TZE284_2baujqot[0]) };
constexpr FzConverter kFzDp__TZE284_2baujqot{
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
    .user_config       = &kMap__TZE284_2baujqot,
};
const FzConverter* const kFz__TZE284_2baujqot[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_2baujqot,
};
constexpr TzConverter kTzDp__TZE284_2baujqot{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_2baujqot,
};
const TzConverter* const kTz__TZE284_2baujqot[] = { &kTzDp__TZE284_2baujqot };
constexpr const char* kM__TZE284_2baujqot[] = { "TS0601" };
constexpr const char* kN__TZE284_2baujqot[] = { "_TZE284_2baujqot" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_2baujqot_1[] = {"emergency"};
constexpr Expose kAutoExposes__TZE284_2baujqot[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_2baujqot_1, 1, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_2baujqot{
    .zigbee_models=kM__TZE284_2baujqot,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_2baujqot,.manufacturer_names_count=1,
    .model="TS0601__TZE284_2baujqot",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_2baujqot,.exposes_count=sizeof(kAutoExposes__TZE284_2baujqot)/sizeof(kAutoExposes__TZE284_2baujqot[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_2baujqot,
    .from_zigbee_count=sizeof(kFz__TZE284_2baujqot)/sizeof(kFz__TZE284_2baujqot[0]),
    .to_zigbee=kTz__TZE284_2baujqot,
    .to_zigbee_count=sizeof(kTz__TZE284_2baujqot)/sizeof(kTz__TZE284_2baujqot[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
