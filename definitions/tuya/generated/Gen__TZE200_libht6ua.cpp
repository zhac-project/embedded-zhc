// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_libht6ua).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_libht6ua_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5db547cd40cf;

static constexpr const auto& kEnum__TZE200_libht6ua_opening_mode_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_73d1e1826580;

static constexpr const auto& kEnum__TZE200_libht6ua_work_state_dp7 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d665114fea3d;

static constexpr const auto& kEnum__TZE200_libht6ua_motor_direction_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ccde803e604d;

static constexpr const auto& kEnum__TZE200_libht6ua_set_upper_limit_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_be6ff5048ba6;

static constexpr const auto& kEntries__TZE200_libht6ua = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d3668f52dc03;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_libht6ua{ kEntries__TZE200_libht6ua, 10 };
constexpr FzConverter kFzDp__TZE200_libht6ua{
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
    .user_config       = &kMap__TZE200_libht6ua,
};
const FzConverter* const kFz__TZE200_libht6ua[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_libht6ua,
};
constexpr TzConverter kTzDp__TZE200_libht6ua{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_libht6ua,
};
const TzConverter* const kTz__TZE200_libht6ua[] = { &kTzDp__TZE200_libht6ua };
constexpr const char* kM__TZE200_libht6ua[] = { "TS0601" };
constexpr const char* kN__TZE200_libht6ua[] = { "_TZE200_libht6ua" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_libht6ua_1[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE200_libht6ua_5[] = {"tilt", "lift"};
constexpr const char* kAutoOpts__TZE200_libht6ua_6[] = {"left", "right"};
constexpr const char* kAutoOpts__TZE200_libht6ua_7[] = {"start", "stop"};
constexpr const char* kAutoOpts__TZE200_libht6ua_8[] = {"SET"};
constexpr Expose kAutoExposes__TZE200_libht6ua[] = {
    {"work_state", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_libht6ua_1, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"opening_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_libht6ua_5, 2},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_libht6ua_6, 2, ExposeCategory::Config},
    {"set_upper_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_libht6ua_7, 2},
    {"factory_reset", ExposeType::Enum, Access::StateSet, nullptr, "Remove limits", kAutoOpts__TZE200_libht6ua_8, 1, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_libht6ua = ::zhc::shared_tables::kTbl_WhiteLabel_93851f613101;
extern const PreparedDefinition kDefGen__TZE200_libht6ua{
    .zigbee_models=kM__TZE200_libht6ua,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_libht6ua,.manufacturer_names_count=1,
    .model="TS0601_cover_6",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_libht6ua,.exposes_count=sizeof(kAutoExposes__TZE200_libht6ua)/sizeof(kAutoExposes__TZE200_libht6ua[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_libht6ua, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_libht6ua)/sizeof(kWhiteLabels_Gen_TZE200_libht6ua[0]),
    .from_zigbee=kFz__TZE200_libht6ua,
    .from_zigbee_count=sizeof(kFz__TZE200_libht6ua)/sizeof(kFz__TZE200_libht6ua[0]),
    .to_zigbee=kTz__TZE200_libht6ua,
    .to_zigbee_count=sizeof(kTz__TZE200_libht6ua)/sizeof(kTz__TZE200_libht6ua[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
