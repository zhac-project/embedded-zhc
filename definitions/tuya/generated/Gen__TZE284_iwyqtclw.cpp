// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_iwyqtclw).
// z2m-source: tuya.ts #M9Pro
// Edited by hand for z2m parity (Tuya round 2026-12-11); the generator is retired.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_iwyqtclw_mode_l1_dp18 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f3868e2441cb;

static constexpr const auto& kEnum__TZE284_iwyqtclw_mode_l2_dp19 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f3868e2441cb;

static constexpr const auto& kEnum__TZE284_iwyqtclw_mode_l3_dp20 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_f3868e2441cb;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_iwyqtclw_mode_l4_dp21[] = {
    { 0, "switch" },
    { 1, "scene" },
    { 2, "smart_light" },
    { 3, "curtain" },
    { 4, "thermostat" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_iwyqtclw_show_screen_dp37[] = {
    { 0, "motion" },
    { 1, "on_press" },
    { 2, "on" },
};

static constexpr const auto& kEnum__TZE284_iwyqtclw_power_on_behavior_dp38 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_iwyqtclw_power_on_behavior_l1_dp39 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_iwyqtclw_power_on_behavior_l2_dp40 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_iwyqtclw_power_on_behavior_l3_dp41 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

static constexpr const auto& kEnum__TZE284_iwyqtclw_power_on_behavior_l4_dp42 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_iwyqtclw_scene_switch_dp102[] = {
    { 0, "switch_1" },
    { 1, "switch_2" },
    { 2, "switch_3" },
    { 3, "switch_4" },
    { 4, "switch_5" },
    { 5, "switch_6" },
    { 6, "switch_7" },
    { 7, "switch_8" },
    { 8, "switch_9" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_iwyqtclw[] = {
    ::zhc::tuya::dp::static_label(1, "action", "scene_1"),
    ::zhc::tuya::dp::static_label(2, "action", "scene_2"),
    ::zhc::tuya::dp::static_label(3, "action", "scene_3"),
    ::zhc::tuya::dp::static_label(4, "action", "scene_4"),
    ::zhc::tuya::dp::static_label(17, "action", "scene_0"),
    { 18, "mode_l1", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_mode_l1_dp18, sizeof(kEnum__TZE284_iwyqtclw_mode_l1_dp18)/sizeof(kEnum__TZE284_iwyqtclw_mode_l1_dp18[0]) },
    { 19, "mode_l2", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_mode_l2_dp19, sizeof(kEnum__TZE284_iwyqtclw_mode_l2_dp19)/sizeof(kEnum__TZE284_iwyqtclw_mode_l2_dp19[0]) },
    { 20, "mode_l3", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_mode_l3_dp20, sizeof(kEnum__TZE284_iwyqtclw_mode_l3_dp20)/sizeof(kEnum__TZE284_iwyqtclw_mode_l3_dp20[0]) },
    { 21, "mode_l4", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_mode_l4_dp21, sizeof(kEnum__TZE284_iwyqtclw_mode_l4_dp21)/sizeof(kEnum__TZE284_iwyqtclw_mode_l4_dp21[0]) },
    { 24, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 25, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 26, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 27, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 36, "show_weather", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 37, "show_screen", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_show_screen_dp37, sizeof(kEnum__TZE284_iwyqtclw_show_screen_dp37)/sizeof(kEnum__TZE284_iwyqtclw_show_screen_dp37[0]) },
    { 38, "power_on_behavior", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_power_on_behavior_dp38, sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_dp38)/sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_dp38[0]) },
    { 39, "power_on_behavior_l1", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_power_on_behavior_l1_dp39, sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l1_dp39)/sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l1_dp39[0]) },
    { 40, "power_on_behavior_l2", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_power_on_behavior_l2_dp40, sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l2_dp40)/sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l2_dp40[0]) },
    { 41, "power_on_behavior_l3", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_power_on_behavior_l3_dp41, sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l3_dp41)/sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l3_dp41[0]) },
    { 42, "power_on_behavior_l4", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_power_on_behavior_l4_dp42, sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l4_dp42)/sizeof(kEnum__TZE284_iwyqtclw_power_on_behavior_l4_dp42[0]) },
    { 101, "backlight", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "scene_switch", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_iwyqtclw_scene_switch_dp102, sizeof(kEnum__TZE284_iwyqtclw_scene_switch_dp102)/sizeof(kEnum__TZE284_iwyqtclw_scene_switch_dp102[0]) },
    { 119, "curtain_switch_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 120, "curtain_switch_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 121, "curtain_switch_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 122, "curtain_switch_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 123, "dimmer_switch_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 124, "dimmer_switch_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 125, "dimmer_switch_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 126, "dimmer_switch_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 127, "thermostat", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_iwyqtclw{ kEntries__TZE284_iwyqtclw, 31 };
// z2m fzLocal.TS0601_smart_thermostat_command (tuya.ts:2362-2389, `fromZigbee` :28953): the panel sends manuSpecificTuya
// commandDataRequest (0xEF00 cmd 0x00; decode_frame with tuya_accepts_data_request) and z2m reads the raw bytes of the FIRST datapoint only:
// DP1 `thermostat` = data[0] ? ON : OFF (a Bool, as the DP127 `thermostat` row), DP2 `current_heating_setpoint` = data[3], DP5 `fan_mode` =
// data[0]. Any other datapoint, or a first datapoint too short for its byte, publishes nothing (z2m returns undefined).
bool fz_m9pro_thermostat_command(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&,
                                 const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (dps.empty()) return false;
    const TuyaDpRecord& r = dps[0];
    Value v{};
    if (r.dp_id == 1) {
        v.type = ValueType::Bool; v.b = !r.value.empty() && r.value[0] != 0;
        out.put("thermostat", v);
        return true;
    }
    if (r.dp_id == 2 && r.value.size() > 3) {
        v.type = ValueType::Uint; v.u = r.value[3];
        out.put("current_heating_setpoint", v);
        return true;
    }
    if (r.dp_id == 5 && !r.value.empty()) {
        v.type = ValueType::Uint; v.u = r.value[0];
        out.put("fan_mode", v);
        return true;
    }
    return false;
}
// From the device, so client to server (herdsman reads command 0 of the cluster in that direction only).
constexpr FzConverter kFzM9ProThermostatCommand{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x00,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .tuya_fn = &fz_m9pro_thermostat_command },
    .user_config       = nullptr,
};
constexpr FzConverter kFzDp__TZE284_iwyqtclw{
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
    .user_config       = &kMap__TZE284_iwyqtclw,
};
const FzConverter* const kFz__TZE284_iwyqtclw[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_iwyqtclw,
    &kFzM9ProThermostatCommand,
};
constexpr TzConverter kTzDp__TZE284_iwyqtclw{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_iwyqtclw,
};
const TzConverter* const kTz__TZE284_iwyqtclw[] = { &kTzDp__TZE284_iwyqtclw };
constexpr const char* kM__TZE284_iwyqtclw[] = { "TS0601" };
constexpr const char* kN__TZE284_iwyqtclw[] = { "_TZE284_iwyqtclw" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_iwyqtclw_4[] = {"switch", "scene", "smart_light", "curtain"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_5[] = {"switch", "scene", "smart_light", "curtain"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_6[] = {"switch", "scene", "smart_light", "curtain"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_7[] = {"switch", "scene", "smart_light", "curtain", "thermostat"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_44[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_45[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_46[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_47[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_48[] = {"off", "on", "previous"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_51[] = {"motion", "on_press", "on"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_56[] = {"switch_1", "switch_2", "switch_3", "switch_4", "switch_5", "switch_6", "switch_7", "switch_8", "switch_9"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_58[] = {"sunny", "heavy_rain", "cloudy", "sandstorm", "light_snow", "snow", "freezing_fog", "rainstorm", "shower", "dust", "spit", "sleet", "yin", "freezing_rain", "rain", "fog", "heavy_shower", "heavy_snow", "heavy_downpour", "blizzard", "hailstone", "snow_shower", "haze", "thunder_shower"};
constexpr const char* kAutoOpts__TZE284_iwyqtclw_59[] = {"scene_0", "scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6", "scene_7", "scene_8"};
constexpr Expose kAutoExposes__TZE284_iwyqtclw[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"mode_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_4, 4},
    {"mode_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_5, 4},
    {"mode_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_6, 4},
    {"mode_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_7, 5},
    {"name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"scene_name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_switch_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_switch_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_switch_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"dimmer_switch_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"brightness_l2", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"brightness_l3", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"brightness_l4", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp_l1", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp_l2", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp_l3", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"color_temp_l4", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"curtain_name_l1", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_name_l2", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_name_l3", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_name_l4", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_switch_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_switch_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_switch_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"curtain_switch_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"group_id_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10000, 0},
    {"group_id_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10000, 0},
    {"group_id_l3", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10000, 0},
    {"group_id_l4", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10000, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_44, 3, ExposeCategory::Config},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_45, 3, ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_46, 3, ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_47, 3, ExposeCategory::Config},
    {"power_on_behavior_l4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_48, 3, ExposeCategory::Config},
    {"show_weather", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"show_screen", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_51, 3},
    {"thermostat", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"thermostat_name", ExposeType::String, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 16, 32, 0},
    {"fan_mode", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 3, 0},
    {"scene_switch", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_56, 9},
    {"temperature_1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, -65, 99, 0},
    {"condition_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_58, 24},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_iwyqtclw_59, 9, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_iwyqtclw{
    .zigbee_models=kM__TZE284_iwyqtclw,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_iwyqtclw,.manufacturer_names_count=1,
    .model="TS0601__TZE284_iwyqtclw",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_iwyqtclw,.exposes_count=sizeof(kAutoExposes__TZE284_iwyqtclw)/sizeof(kAutoExposes__TZE284_iwyqtclw[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_iwyqtclw,
    .from_zigbee_count=sizeof(kFz__TZE284_iwyqtclw)/sizeof(kFz__TZE284_iwyqtclw[0]),
    .to_zigbee=kTz__TZE284_iwyqtclw,
    .to_zigbee_count=sizeof(kTz__TZE284_iwyqtclw)/sizeof(kTz__TZE284_iwyqtclw[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_accepts_data_request=true };
}  // namespace zhc::devices::tuya
