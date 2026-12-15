// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_0nauxa0p).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_0nauxa0p_light_type_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;

static constexpr const auto& kEnum__TZE200_0nauxa0p_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE200_0nauxa0p_backlight_mode_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d;

static constexpr const auto& kEntries__TZE200_0nauxa0p = ::zhc::tuya::kF3Rows_5ebda9600ed1;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_0nauxa0p{ kEntries__TZE200_0nauxa0p, 10 };
constexpr FzConverter kFzDp__TZE200_0nauxa0p{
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
    .user_config       = &kMap__TZE200_0nauxa0p,
};
const FzConverter* const kFz__TZE200_0nauxa0p[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_0nauxa0p,
};
constexpr TzConverter kTzDp__TZE200_0nauxa0p{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_0nauxa0p,
};
const TzConverter* const kTz__TZE200_0nauxa0p[] = { &kTzDp__TZE200_0nauxa0p };
constexpr const char* kM__TZE200_0nauxa0p[] = { "TS0601" };
constexpr const char* kN__TZE200_0nauxa0p[] = { "_TZE200_0nauxa0p" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_0nauxa0p_5[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE200_0nauxa0p_6[] = {"led", "incandescent", "halogen"};
constexpr const char* kAutoOpts__TZE200_0nauxa0p_7[] = {"off", "normal", "inverted"};
constexpr Expose kAutoExposes__TZE200_0nauxa0p[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_0nauxa0p_5, 3, ExposeCategory::Config},
    {"light_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_0nauxa0p_6, 3},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_0nauxa0p_7, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_0nauxa0p = ::zhc::shared_tables::kTbl_WhiteLabel_14e1c2039615;
extern const PreparedDefinition kDefGen__TZE200_0nauxa0p{
    .zigbee_models=kM__TZE200_0nauxa0p,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_0nauxa0p,.manufacturer_names_count=1,
    .model="TS0601_dimmer_1_gang_1",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_0nauxa0p,.exposes_count=sizeof(kAutoExposes__TZE200_0nauxa0p)/sizeof(kAutoExposes__TZE200_0nauxa0p[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_0nauxa0p, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_0nauxa0p)/sizeof(kWhiteLabels_Gen_TZE200_0nauxa0p[0]),
    .from_zigbee=kFz__TZE200_0nauxa0p,
    .from_zigbee_count=sizeof(kFz__TZE200_0nauxa0p)/sizeof(kFz__TZE200_0nauxa0p[0]),
    .to_zigbee=kTz__TZE200_0nauxa0p,
    .to_zigbee_count=sizeof(kTz__TZE200_0nauxa0p)/sizeof(kTz__TZE200_0nauxa0p[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
