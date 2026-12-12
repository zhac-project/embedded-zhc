// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_ycke4deo).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_ycke4deo_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8400e3d3e17f;

static constexpr const auto& kEntries__TZE204_ycke4deo = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_TS0601_cover_10;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ycke4deo{ kEntries__TZE204_ycke4deo, sizeof(kEntries__TZE204_ycke4deo)/sizeof(kEntries__TZE204_ycke4deo[0]) };
constexpr FzConverter kFzDp__TZE204_ycke4deo{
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
    .user_config       = &kMap__TZE204_ycke4deo,
};
const FzConverter* const kFz__TZE204_ycke4deo[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ycke4deo,
};
constexpr TzConverter kTzDp__TZE204_ycke4deo{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ycke4deo,
};
const TzConverter* const kTz__TZE204_ycke4deo[] = { &kTzDp__TZE204_ycke4deo };
constexpr const char* kM__TZE204_ycke4deo[] = { "TS0601" };
constexpr const char* kN__TZE204_ycke4deo[] = { "_TZE204_ycke4deo" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_ycke4deo_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE204_ycke4deo_2[] = {"normal", "reversed"};
constexpr Expose kAutoExposes__TZE204_ycke4deo[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_ycke4deo_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_ycke4deo_2, 2, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE204_ycke4deo = ::zhc::tuya::z2m_white_labels::kTS0601_cover_10;
extern const PreparedDefinition kDefGen__TZE204_ycke4deo{
    .zigbee_models=kM__TZE204_ycke4deo,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ycke4deo,.manufacturer_names_count=1,
    .model="TS0601_cover_10",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_ycke4deo,.exposes_count=sizeof(kAutoExposes__TZE204_ycke4deo)/sizeof(kAutoExposes__TZE204_ycke4deo[0]),
    .white_labels=kWL_kDefGen__TZE204_ycke4deo, .white_labels_count=sizeof(kWL_kDefGen__TZE204_ycke4deo)/sizeof(kWL_kDefGen__TZE204_ycke4deo[0]),
    .from_zigbee=kFz__TZE204_ycke4deo,
    .from_zigbee_count=sizeof(kFz__TZE204_ycke4deo)/sizeof(kFz__TZE204_ycke4deo[0]),
    .to_zigbee=kTz__TZE204_ycke4deo,
    .to_zigbee_count=sizeof(kTz__TZE204_ycke4deo)/sizeof(kTz__TZE204_ycke4deo[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
