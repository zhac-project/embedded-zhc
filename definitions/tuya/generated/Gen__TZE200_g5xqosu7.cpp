// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_g5xqosu7).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_g5xqosu7_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum__TZE200_g5xqosu7_reverse_direction_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778;

static constexpr const auto& kEnum__TZE200_g5xqosu7_motor_working_mode_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c;

// z2m lookup {SET: true, RESET: false} on BOOL DPs 103-105 (exposed, but the
// generator dropped the rows).
static constexpr const auto& kEnum__TZE200_g5xqosu7_stroke_limit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb;

static constexpr const auto& kEntries__TZE200_g5xqosu7 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_4fbf1df2d5b2;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_g5xqosu7{ kEntries__TZE200_g5xqosu7, sizeof(kEntries__TZE200_g5xqosu7)/sizeof(kEntries__TZE200_g5xqosu7[0]) };
constexpr FzConverter kFzDp__TZE200_g5xqosu7{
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
    .user_config       = &kMap__TZE200_g5xqosu7,
};
const FzConverter* const kFz__TZE200_g5xqosu7[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_g5xqosu7,
};
constexpr TzConverter kTzDp__TZE200_g5xqosu7{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_g5xqosu7,
};
const TzConverter* const kTz__TZE200_g5xqosu7[] = { &kTzDp__TZE200_g5xqosu7 };
constexpr const char* kM__TZE200_g5xqosu7[] = { "TS0601" };
constexpr const char* kN__TZE200_g5xqosu7[] = { "_TZE200_g5xqosu7" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_g5xqosu7_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE200_g5xqosu7_2[] = {"forward", "back"};
constexpr const char* kAutoOpts__TZE200_g5xqosu7_4[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE200_g5xqosu7_5[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE200_g5xqosu7_6[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE200_g5xqosu7_7[] = {"continuous", "intermittently"};
constexpr Expose kAutoExposes__TZE200_g5xqosu7[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_2, 2},
    {"motor_fault", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"upper_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_4, 2, ExposeCategory::Config},
    {"middle_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_5, 2, ExposeCategory::Config},
    {"lower_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_6, 2, ExposeCategory::Config},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_g5xqosu7_7, 2, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE200_g5xqosu7 = ::zhc::tuya::z2m_white_labels::kTS0601_cover_8;
extern const PreparedDefinition kDefGen__TZE200_g5xqosu7{
    .zigbee_models=kM__TZE200_g5xqosu7,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_g5xqosu7,.manufacturer_names_count=1,
    .model="TS0601_cover_8",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_g5xqosu7,.exposes_count=sizeof(kAutoExposes__TZE200_g5xqosu7)/sizeof(kAutoExposes__TZE200_g5xqosu7[0]),
    .white_labels=kWL_kDefGen__TZE200_g5xqosu7, .white_labels_count=sizeof(kWL_kDefGen__TZE200_g5xqosu7)/sizeof(kWL_kDefGen__TZE200_g5xqosu7[0]),
    .from_zigbee=kFz__TZE200_g5xqosu7,
    .from_zigbee_count=sizeof(kFz__TZE200_g5xqosu7)/sizeof(kFz__TZE200_g5xqosu7[0]),
    .to_zigbee=kTz__TZE200_g5xqosu7,
    .to_zigbee_count=sizeof(kTz__TZE200_g5xqosu7)/sizeof(kTz__TZE200_g5xqosu7[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .power_source_override=0x01 };
}  // namespace zhc::devices::tuya
