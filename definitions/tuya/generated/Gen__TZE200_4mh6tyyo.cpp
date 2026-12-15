// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_4mh6tyyo).
// z2m-source: tuya.ts #TS0601_dimmer_1_gang_1 (C5D: fz.on_off + fz.brightness, binds + reporting).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_4mh6tyyo_light_type_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;

static constexpr const auto& kEnum__TZE200_4mh6tyyo_power_on_behavior_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE200_4mh6tyyo_backlight_mode_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d;

static constexpr const auto& kEntries__TZE200_4mh6tyyo = ::zhc::tuya::kF3Rows_5ebda9600ed1;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_4mh6tyyo{ kEntries__TZE200_4mh6tyyo, 10 };
constexpr FzConverter kFzDp__TZE200_4mh6tyyo{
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
    .user_config       = &kMap__TZE200_4mh6tyyo,
};
const FzConverter* const kFz__TZE200_4mh6tyyo[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_4mh6tyyo,
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
};
constexpr TzConverter kTzDp__TZE200_4mh6tyyo{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_4mh6tyyo,
};
const TzConverter* const kTz__TZE200_4mh6tyyo[] = { &kTzDp__TZE200_4mh6tyyo };
constexpr const char* kM__TZE200_4mh6tyyo[] = { "TS0601" };
constexpr const char* kN__TZE200_4mh6tyyo[] = { "_TZE200_4mh6tyyo" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_4mh6tyyo_5[] = {"off", "previous", "on"};
constexpr const char* kAutoOpts__TZE200_4mh6tyyo_6[] = {"led", "incandescent", "halogen"};
constexpr const char* kAutoOpts__TZE200_4mh6tyyo_7[] = {"off", "normal", "inverted"};
constexpr Expose kAutoExposes__TZE200_4mh6tyyo[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_4mh6tyyo_5, 3, ExposeCategory::Config},
    {"light_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_4mh6tyyo_6, 3},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE200_4mh6tyyo_7, 3, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

// z2m configure for _TZE200_ykgar0ow / _TZE200_4mh6tyyo: bind genOnOff + genLevelCtrl,
// reporting.onOff {max: 0} and reporting.brightness {max: 0} (change-only reports).
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_37c6131bdf1c;

static constexpr const auto& kWhiteLabels_Gen_TZE200_4mh6tyyo = ::zhc::shared_tables::kTbl_WhiteLabel_14e1c2039615;
extern const PreparedDefinition kDefGen__TZE200_4mh6tyyo{
    .zigbee_models=kM__TZE200_4mh6tyyo,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_4mh6tyyo,.manufacturer_names_count=1,
    .model="TS0601_dimmer_1_gang_1",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_4mh6tyyo,.exposes_count=sizeof(kAutoExposes__TZE200_4mh6tyyo)/sizeof(kAutoExposes__TZE200_4mh6tyyo[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_4mh6tyyo, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_4mh6tyyo)/sizeof(kWhiteLabels_Gen_TZE200_4mh6tyyo[0]),
    .from_zigbee=kFz__TZE200_4mh6tyyo,
    .from_zigbee_count=sizeof(kFz__TZE200_4mh6tyyo)/sizeof(kFz__TZE200_4mh6tyyo[0]),
    .to_zigbee=kTz__TZE200_4mh6tyyo,
    .to_zigbee_count=sizeof(kTz__TZE200_4mh6tyyo)/sizeof(kTz__TZE200_4mh6tyyo[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
};
}  // namespace zhc::devices::tuya
