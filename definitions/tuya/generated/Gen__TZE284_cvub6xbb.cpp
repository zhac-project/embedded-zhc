// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_cvub6xbb).
// Hand-fixed (z2m v26.139.0, tuya.ts #TGM50-ZB): DP19 local_temperature_calibration
// is divideBy10, as on the _TZE204_mwomyz5n hand def.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_cvub6xbb_preset_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_105bbff3b179;

static constexpr const auto& kEnum__TZE284_cvub6xbb_running_state_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2cce4939179a;

static constexpr const auto& kEnum__TZE284_cvub6xbb_sensor_dp106 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ff5c4fc27184;

static constexpr const auto& kEnum__TZE284_cvub6xbb_backlight_mode_dp110 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2f9884ab2966;

static constexpr const auto& kEntries__TZE284_cvub6xbb = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_6a80a3162e56;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_cvub6xbb{ kEntries__TZE284_cvub6xbb, sizeof(kEntries__TZE284_cvub6xbb)/sizeof(kEntries__TZE284_cvub6xbb[0]) };
constexpr FzConverter kFzDp__TZE284_cvub6xbb{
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
    .user_config       = &kMap__TZE284_cvub6xbb,
};
const FzConverter* const kFz__TZE284_cvub6xbb[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_cvub6xbb,
};
constexpr TzConverter kTzDp__TZE284_cvub6xbb{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_cvub6xbb,
};
const TzConverter* const kTz__TZE284_cvub6xbb[] = { &kTzDp__TZE284_cvub6xbb };
constexpr const char* kM__TZE284_cvub6xbb[] = { "TS0601" };
constexpr const char* kN__TZE284_cvub6xbb[] = { "_TZE284_cvub6xbb" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_cvub6xbb_1[] = {"internal", "external", "both"};
constexpr const char* kAutoOpts__TZE284_cvub6xbb_2[] = {"off", "heat"};
constexpr const char* kAutoOpts__TZE284_cvub6xbb_3[] = {"manual", "auto", "eco"};
constexpr const char* kAutoOpts__TZE284_cvub6xbb_5[] = {"idle", "heat"};
constexpr const char* kAutoOpts__TZE284_cvub6xbb_8[] = {"off", "always_low", "always_mid", "always_high"};
constexpr Expose kAutoExposes__TZE284_cvub6xbb[] = {
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sensor", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_cvub6xbb_1, 3, ExposeCategory::Config},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_cvub6xbb_2, 2},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_cvub6xbb_3, 3},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 350, 5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_cvub6xbb_5, 2},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"local_temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -99, 99, 1, 1},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_cvub6xbb_8, 4},
    {"frost_protection", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"max_temperature_limit", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 150, 900, 5, 1},
    {"temperature_delta", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 5, 100, 5, 1},
    {"factory_reset", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_cvub6xbb{
    .zigbee_models=kM__TZE284_cvub6xbb,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_cvub6xbb,.manufacturer_names_count=1,
    .model="TGM50-ZB",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_cvub6xbb,.exposes_count=sizeof(kAutoExposes__TZE284_cvub6xbb)/sizeof(kAutoExposes__TZE284_cvub6xbb[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_cvub6xbb,
    .from_zigbee_count=sizeof(kFz__TZE284_cvub6xbb)/sizeof(kFz__TZE284_cvub6xbb[0]),
    .to_zigbee=kTz__TZE284_cvub6xbb,
    .to_zigbee_count=sizeof(kTz__TZE284_cvub6xbb)/sizeof(kTz__TZE284_cvub6xbb[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
