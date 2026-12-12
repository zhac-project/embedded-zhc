// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_cover_8
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_r0jdjrvi).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_r0jdjrvi_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum__TZE204_r0jdjrvi_reverse_direction_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778;

static constexpr const auto& kEnum__TZE204_r0jdjrvi_motor_working_mode_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c;

// z2m lookup {SET: true, RESET: false} on BOOL DPs 103-105 (exposed, but the
// generator dropped the rows).
static constexpr const auto& kEnum__TZE204_r0jdjrvi_stroke_limit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb;

static constexpr const auto& kEntries__TZE204_r0jdjrvi = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_4fbf1df2d5b2;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_r0jdjrvi{ kEntries__TZE204_r0jdjrvi, sizeof(kEntries__TZE204_r0jdjrvi)/sizeof(kEntries__TZE204_r0jdjrvi[0]) };
constexpr FzConverter kFzDp__TZE204_r0jdjrvi{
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
    .user_config       = &kMap__TZE204_r0jdjrvi,
};
const FzConverter* const kFz__TZE204_r0jdjrvi[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_r0jdjrvi,
};
constexpr TzConverter kTzDp__TZE204_r0jdjrvi{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_r0jdjrvi,
};
const TzConverter* const kTz__TZE204_r0jdjrvi[] = { &kTzDp__TZE204_r0jdjrvi };
constexpr const char* kM__TZE204_r0jdjrvi[] = { "TS0601" };
constexpr const char* kN__TZE204_r0jdjrvi[] = { "_TZE204_r0jdjrvi", "_TZE28C1000000_alh14edn" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_2[] = {"forward", "back"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_4[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_5[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_6[] = {"SET", "RESET"};
constexpr const char* kAutoOpts__TZE204_r0jdjrvi_7[] = {"continuous", "intermittently"};
constexpr Expose kAutoExposes__TZE204_r0jdjrvi[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_2, 2},
    {"motor_fault", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"upper_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_4, 2, ExposeCategory::Config},
    {"middle_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_5, 2, ExposeCategory::Config},
    {"lower_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_6, 2, ExposeCategory::Config},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_r0jdjrvi_7, 2, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE204_r0jdjrvi = ::zhc::tuya::z2m_white_labels::kTS0601_cover_8;
extern const PreparedDefinition kDefGen__TZE204_r0jdjrvi{
    .zigbee_models=kM__TZE204_r0jdjrvi,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_r0jdjrvi,.manufacturer_names_count=sizeof(kN__TZE204_r0jdjrvi)/sizeof(kN__TZE204_r0jdjrvi[0]),
    .model="TS0601_cover_8",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_r0jdjrvi,.exposes_count=sizeof(kAutoExposes__TZE204_r0jdjrvi)/sizeof(kAutoExposes__TZE204_r0jdjrvi[0]),
    .white_labels=kWL_kDefGen__TZE204_r0jdjrvi, .white_labels_count=sizeof(kWL_kDefGen__TZE204_r0jdjrvi)/sizeof(kWL_kDefGen__TZE204_r0jdjrvi[0]),
    .from_zigbee=kFz__TZE204_r0jdjrvi,
    .from_zigbee_count=sizeof(kFz__TZE204_r0jdjrvi)/sizeof(kFz__TZE204_r0jdjrvi[0]),
    .to_zigbee=kTz__TZE204_r0jdjrvi,
    .to_zigbee_count=sizeof(kTz__TZE204_r0jdjrvi)/sizeof(kTz__TZE204_r0jdjrvi[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .power_source_override=0x01 };
}  // namespace zhc::devices::tuya
