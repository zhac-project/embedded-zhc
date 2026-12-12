// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_vm1gyrso).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dimmer_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_vm1gyrso_light_type_l1_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;

static constexpr const auto& kEnum__TZE200_vm1gyrso_light_type_l2_dp10 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;

static constexpr const auto& kEnum__TZE200_vm1gyrso_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE200_vm1gyrso_light_type_l3_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;

static constexpr const auto& kEnum__TZE200_vm1gyrso_backlight_mode_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d;

static constexpr const auto& kEntries__TZE200_vm1gyrso = ::zhc::tuya::kDimmer3Dp;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_vm1gyrso{ kEntries__TZE200_vm1gyrso, sizeof(kEntries__TZE200_vm1gyrso)/sizeof(kEntries__TZE200_vm1gyrso[0]) };
constexpr FzConverter kFzDp__TZE200_vm1gyrso{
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
    .user_config       = &kMap__TZE200_vm1gyrso,
};
const FzConverter* const kFz__TZE200_vm1gyrso[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_vm1gyrso,
};
constexpr TzConverter kTzDp__TZE200_vm1gyrso{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_vm1gyrso,
};
const TzConverter* const kTz__TZE200_vm1gyrso[] = { &kTzDp__TZE200_vm1gyrso };
constexpr const char* kM__TZE200_vm1gyrso[] = { "TS0601" };
constexpr const char* kN__TZE200_vm1gyrso[] = { "_TZE200_vm1gyrso" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_vm1gyrso_15[] = {"led", "incandescent", "halogen"};
constexpr const char* kAutoOpts__TZE200_vm1gyrso_16[] = {"led", "incandescent", "halogen"};
constexpr const char* kAutoOpts__TZE200_vm1gyrso_17[] = {"led", "incandescent", "halogen"};
constexpr const char* kAutoOpts__TZE200_vm1gyrso_18[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE200_vm1gyrso_19[] = {"off", "normal", "inverted"};
constexpr const char* kAutoOpts__TZE200_vm1gyrso_20[] = {"red", "blue", "green", "white", "yellow", "magenta", "cyan", "warm_white"};
constexpr Expose kAutoExposes__TZE200_vm1gyrso[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l3", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l3", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness_l3", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"countdown_l1", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l2", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"countdown_l3", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"light_type_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_15, 3},
    {"light_type_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_16, 3},
    {"light_type_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_17, 3},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_18, 3, ExposeCategory::Config},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_19, 3, ExposeCategory::Config},
    {"backlight_color", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_vm1gyrso_20, 8},
    {"backlight_brightness", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_vm1gyrso = ::zhc::shared_tables::kTbl_WhiteLabel_ae3f6e411ea0;
extern const PreparedDefinition kDefGen__TZE200_vm1gyrso{
    .zigbee_models=kM__TZE200_vm1gyrso,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_vm1gyrso,.manufacturer_names_count=1,
    .model="TS0601_dimmer_3",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_vm1gyrso,.exposes_count=sizeof(kAutoExposes__TZE200_vm1gyrso)/sizeof(kAutoExposes__TZE200_vm1gyrso[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_vm1gyrso, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_vm1gyrso)/sizeof(kWhiteLabels_Gen_TZE200_vm1gyrso[0]),
    .from_zigbee=kFz__TZE200_vm1gyrso,
    .from_zigbee_count=sizeof(kFz__TZE200_vm1gyrso)/sizeof(kFz__TZE200_vm1gyrso[0]),
    .to_zigbee=kTz__TZE200_vm1gyrso,
    .to_zigbee_count=sizeof(kTz__TZE200_vm1gyrso)/sizeof(kTz__TZE200_vm1gyrso[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
