// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_ajuasrmx).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/radar_rows.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_ajuasrmx_current_status_dp108 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_11e8b7e43424;

static constexpr const auto& kEnum__TZE284_ajuasrmx_sensitivity_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_cdd0502b0adc;

static constexpr const auto& kEnum__TZE284_ajuasrmx_lux_mode_dp119 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_dffdce39dee7;

static constexpr const auto& kEnum__TZE284_ajuasrmx_lux_report_mode_dp120 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_56996e194e06;

// z2m tuya.ts:29103 MSA201Z: the shared 20 rows + DP1 state / presence (radar_rows.hpp, Task 56).
static constexpr const auto& kEntries__TZE284_ajuasrmx = ::zhc::tuya::kMsa201zRows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_ajuasrmx{ kEntries__TZE284_ajuasrmx, sizeof(kEntries__TZE284_ajuasrmx)/sizeof(kEntries__TZE284_ajuasrmx[0]) };
constexpr FzConverter kFzDp__TZE284_ajuasrmx{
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
    .user_config       = &kMap__TZE284_ajuasrmx,
};
const FzConverter* const kFz__TZE284_ajuasrmx[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_ajuasrmx,
};
constexpr TzConverter kTzDp__TZE284_ajuasrmx{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_ajuasrmx,
};
const TzConverter* const kTz__TZE284_ajuasrmx[] = { &kTzDp__TZE284_ajuasrmx };
constexpr const char* kM__TZE284_ajuasrmx[] = { "TS0601" };
constexpr const char* kN__TZE284_ajuasrmx[] = { "_TZE284_ajuasrmx" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_ajuasrmx_0[] = {"absence", "presence", "disabled"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_2[] = {"approaching", "departing", "clear"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_5[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_8[] = {"AI self-learning"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_9[] = {"small", "medium", "large"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_11[] = {"presence", "motion"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_17[] = {"factory reset"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_18[] = {"threshold", "report"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_20[] = {"timed", "difference"};
constexpr const char* kAutoOpts__TZE284_ajuasrmx_25[] = {"normal", "slight", "strong", "severe"};
constexpr Expose kAutoExposes__TZE284_ajuasrmx[] = {
    {"state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_0, 3},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_status", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_2, 3},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"hold_delay_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::Config, 0, 300, 1},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_5, 3, ExposeCategory::Config},
    {"trigger_distance", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 5, 40, 5, 1},
    {"forbidden_area", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::Config, 0, 18, 1, 1},
    {"ai_self_learning", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_8, 1, ExposeCategory::Config},
    {"fast_setting", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_9, 3, ExposeCategory::Config},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"sensor_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_11, 2, ExposeCategory::Config},
    {"single_mode", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"absence_circling_report", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"absence_circling_interval", ExposeType::Numeric, Access::StateSet, "min", nullptr, nullptr, 0, ExposeCategory::Config, 2, 30, 1},
    {"find_device", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"enable_sensor", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"factory_reset", ExposeType::Enum, Access::Set, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_17, 1, ExposeCategory::Config},
    {"lux_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_18, 2, ExposeCategory::Config},
    {"daylight_threshold", ExposeType::Numeric, Access::StateSet, "lux", nullptr, nullptr, 0, ExposeCategory::Config, 1, 3000, 1},
    {"lux_report_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_20, 2, ExposeCategory::Config},
    {"lux_timed_interval", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::Config, 5, 3600, 5},
    {"lux_difference_threshold", ExposeType::Numeric, Access::StateSet, "lux", nullptr, nullptr, 0, ExposeCategory::Config, 1, 2000, 1},
    {"lux_difference_value", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"interference_positions", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"home_environment", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_ajuasrmx_25, 4, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_ajuasrmx{
    .zigbee_models=kM__TZE284_ajuasrmx,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_ajuasrmx,.manufacturer_names_count=1,
    .model="MSA201Z",.vendor="Merrytek",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_ajuasrmx,.exposes_count=sizeof(kAutoExposes__TZE284_ajuasrmx)/sizeof(kAutoExposes__TZE284_ajuasrmx[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_ajuasrmx,
    .from_zigbee_count=sizeof(kFz__TZE284_ajuasrmx)/sizeof(kFz__TZE284_ajuasrmx[0]),
    .to_zigbee=kTz__TZE284_ajuasrmx,
    .to_zigbee_count=sizeof(kTz__TZE284_ajuasrmx)/sizeof(kTz__TZE284_ajuasrmx[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
