// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_atuj3i0w).
// z2m-source: tuya.ts #M8Pro
// Edited by hand for z2m parity (Tuya round 2026-12-11); the generator is retired.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/text_codecs.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_atuj3i0w_mode_l1_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5e21c98b521e;

static constexpr const auto& kEnum__TZE284_atuj3i0w_mode_l2_dp19 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5e21c98b521e;

static constexpr const auto& kEnum__TZE284_atuj3i0w_mode_l3_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5e21c98b521e;

static constexpr const auto& kEnum__TZE284_atuj3i0w_mode_l4_dp21 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5e21c98b521e;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_atuj3i0w_indicator_switch_dp37[] = {
    { 0, "status" },
    { 1, "switch_position" },
    { 2, "off" },
};

// z2m convLocal.name (tuya.ts:547-560): DP103-106 name_lN and DP107-110 scene_name_lN carry the text as 4 hex digits per UTF-8 byte (text_codecs.hpp).
constexpr ::zhc::tuya::TextRow kNames__TZE284_atuj3i0w[8] = {
    { 103, "name_l1", ::zhc::tuya::TextCodec::Hex4Utf8 }, { 104, "name_l2", ::zhc::tuya::TextCodec::Hex4Utf8 },
    { 105, "name_l3", ::zhc::tuya::TextCodec::Hex4Utf8 }, { 106, "name_l4", ::zhc::tuya::TextCodec::Hex4Utf8 },
    { 107, "scene_name_l1", ::zhc::tuya::TextCodec::Hex4Utf8 }, { 108, "scene_name_l2", ::zhc::tuya::TextCodec::Hex4Utf8 },
    { 109, "scene_name_l3", ::zhc::tuya::TextCodec::Hex4Utf8 }, { 110, "scene_name_l4", ::zhc::tuya::TextCodec::Hex4Utf8 },
};
constexpr ::zhc::tuya::TextTable kNameTable__TZE284_atuj3i0w{ kNames__TZE284_atuj3i0w, 8 };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_atuj3i0w[] = {
    ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[0]), ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[1]),
    ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[2]), ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[3]),
    ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[4]), ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[5]),
    ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[6]), ::zhc::tuya::text_codec_row(&kNames__TZE284_atuj3i0w[7]),
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 25, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 18, "mode_l1", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_atuj3i0w_mode_l1_dp18, sizeof(kEnum__TZE284_atuj3i0w_mode_l1_dp18)/sizeof(kEnum__TZE284_atuj3i0w_mode_l1_dp18[0]) },
    { 19, "mode_l2", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_atuj3i0w_mode_l2_dp19, sizeof(kEnum__TZE284_atuj3i0w_mode_l2_dp19)/sizeof(kEnum__TZE284_atuj3i0w_mode_l2_dp19[0]) },
    { 20, "mode_l3", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_atuj3i0w_mode_l3_dp20, sizeof(kEnum__TZE284_atuj3i0w_mode_l3_dp20)/sizeof(kEnum__TZE284_atuj3i0w_mode_l3_dp20[0]) },
    { 21, "mode_l4", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_atuj3i0w_mode_l4_dp21, sizeof(kEnum__TZE284_atuj3i0w_mode_l4_dp21)/sizeof(kEnum__TZE284_atuj3i0w_mode_l4_dp21[0]) },
    ::zhc::tuya::dp::static_label(1, "action", "scene_1"),
    ::zhc::tuya::dp::static_label(2, "action", "scene_2"),
    ::zhc::tuya::dp::static_label(3, "action", "scene_3"),
    ::zhc::tuya::dp::static_label(4, "action", "scene_4"),
    { 101, "backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 36, "backlight_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "indicator_switch", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_atuj3i0w_indicator_switch_dp37, sizeof(kEnum__TZE284_atuj3i0w_indicator_switch_dp37)/sizeof(kEnum__TZE284_atuj3i0w_indicator_switch_dp37[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_atuj3i0w{ kEntries__TZE284_atuj3i0w, sizeof(kEntries__TZE284_atuj3i0w)/sizeof(kEntries__TZE284_atuj3i0w[0]) };
constexpr FzConverter kFzDp__TZE284_atuj3i0w{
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
    .user_config       = &kMap__TZE284_atuj3i0w,
};
const FzConverter* const kFz__TZE284_atuj3i0w[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_atuj3i0w,
};
constexpr TzConverter kTzDp__TZE284_atuj3i0w{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_atuj3i0w,
};
constexpr TzConverter kTzNames__TZE284_atuj3i0w{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &::zhc::tuya::tz_text_codec, .user_config = &kNameTable__TZE284_atuj3i0w };
const TzConverter* const kTz__TZE284_atuj3i0w[] = { &kTzNames__TZE284_atuj3i0w, &kTzDp__TZE284_atuj3i0w };
constexpr const char* kM__TZE284_atuj3i0w[] = { "TS0601" };
constexpr const char* kN__TZE284_atuj3i0w[] = { "_TZE284_atuj3i0w" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_atuj3i0w_12[] = {"switch_1", "scene_1", "smart_light_1"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_13[] = {"switch_1", "scene_1", "smart_light_1"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_14[] = {"switch_1", "scene_1", "smart_light_1"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_15[] = {"switch_1", "scene_1", "smart_light_1"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_17[] = {"status", "switch_position", "off"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_20[] = {"sunny", "heavy_rain", "cloudy", "sandstorm", "light_snow", "snow", "freezing_fog", "rainstorm", "shower", "dust", "spit", "sleet", "yin", "freezing_rain", "rain", "fog", "heavy_shower", "heavy_snow", "heavy_downpour", "blizzard", "hailstone", "snow_shower", "haze", "thunder_shower"};
constexpr const char* kAutoOpts__TZE284_atuj3i0w_21[] = {"scene_1", "scene_2", "scene_3", "scene_4"};
constexpr Expose kAutoExposes__TZE284_atuj3i0w[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_12, 3},
    {"mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_13, 3},
    {"mode_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_14, 3},
    {"mode_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_15, 3},
    {"backlight", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"indicator_switch", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_17, 3},
    {"backlight_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"temperature_1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, -65, 99, 0},
    {"condition_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_20, 24},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_atuj3i0w_21, 4, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_atuj3i0w{
    .zigbee_models=kM__TZE284_atuj3i0w,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_atuj3i0w,.manufacturer_names_count=1,
    .model="M8Pro",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_atuj3i0w,.exposes_count=sizeof(kAutoExposes__TZE284_atuj3i0w)/sizeof(kAutoExposes__TZE284_atuj3i0w[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_atuj3i0w,
    .from_zigbee_count=sizeof(kFz__TZE284_atuj3i0w)/sizeof(kFz__TZE284_atuj3i0w[0]),
    .to_zigbee=kTz__TZE284_atuj3i0w,
    .to_zigbee_count=sizeof(kTz__TZE284_atuj3i0w)/sizeof(kTz__TZE284_atuj3i0w[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
