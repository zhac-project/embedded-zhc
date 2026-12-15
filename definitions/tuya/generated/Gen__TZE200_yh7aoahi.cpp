// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_yh7aoahi).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_yh7aoahi_battery_state_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEntries__TZE200_yh7aoahi = ::zhc::tuya::kF3Rows_d72f32359f34;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_yh7aoahi{ kEntries__TZE200_yh7aoahi, 4 };
constexpr FzConverter kFzDp__TZE200_yh7aoahi{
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
    .user_config       = &kMap__TZE200_yh7aoahi,
};
const FzConverter* const kFz__TZE200_yh7aoahi[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_yh7aoahi,
};
constexpr TzConverter kTzDp__TZE200_yh7aoahi{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_yh7aoahi,
};
const TzConverter* const kTz__TZE200_yh7aoahi[] = { &kTzDp__TZE200_yh7aoahi };
constexpr const char* kM__TZE200_yh7aoahi[] = { "TS0601" };
constexpr const char* kN__TZE200_yh7aoahi[] = { "_TZE200_yh7aoahi" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_yh7aoahi_2[] = {"low", "medium", "high"};
constexpr Expose kAutoExposes__TZE200_yh7aoahi[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_yh7aoahi_2, 3, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_yh7aoahi{
    .zigbee_models=kM__TZE200_yh7aoahi,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_yh7aoahi,.manufacturer_names_count=1,
    .model="TS0601_smoke_4",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_yh7aoahi,.exposes_count=sizeof(kAutoExposes__TZE200_yh7aoahi)/sizeof(kAutoExposes__TZE200_yh7aoahi[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_yh7aoahi,
    .from_zigbee_count=sizeof(kFz__TZE200_yh7aoahi)/sizeof(kFz__TZE200_yh7aoahi[0]),
    .to_zigbee=kTz__TZE200_yh7aoahi,
    .to_zigbee_count=sizeof(kTz__TZE200_yh7aoahi)/sizeof(kTz__TZE200_yh7aoahi[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
