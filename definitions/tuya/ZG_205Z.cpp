// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya ZG-205Z 5.8 GHz human presence sensor (TS0601 / _TZE204_dapwryy7), z2m tuya.ts:23944-24059 (tuyaBase({dp: true})). It sat on a stub
// (TS0601_hires_radar, SYNTHESIS S4 #38: DP112 presence, DP106 radar_sensitivity, DP19 target_distance, DP101 detection_range_max, DP102 detection_delay,
// DP103 fading_time, one `state` expose, a genOnOff bind, no writer) that belongs to another radar. z2m's datapoints:
//   DP1 one enum {none 0, presence 1, peaceful 2, small_movement 3, large_movement 4} -> TWO keys: presence_state = the word, presence = (word != none);
//   DP101 target_distance /100, DP102 illuminance, DP103 none_delay_time, DP104 indicator (bool), DP107 / DP108 move_detection_max / _min /100,
//   DP109 / DP110 breath_detection_max / _min /100, DP114 / DP115 small_move_detection_max / _min /100, DP116 move_sensitivity,
//   DP117 small_move_sensitivity, DP118 breath_sensitivity. DP1 has only a `from` in z2m: both of its keys are read only.
// z2m-source: tuya.ts #ZG-205Z.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kPresenceState[] = { {0, "none"}, {1, "presence"}, {2, "peaceful"}, {3, "small_movement"}, {4, "large_movement"} };
// kTuyaDpFlagEnumBool: true when the value is listed (every state but none), false otherwise.
constexpr ::zhc::tuya::TuyaEnumEntry kPresent[] = { {1, "presence"}, {2, "peaceful"}, {3, "small_movement"}, {4, "large_movement"} };
constexpr std::uint16_t kReadOnly = ::zhc::tuya::kTuyaDpFlagDecodeOnly;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 1, "presence_state", ::zhc::TuyaDpType::Enum, 1, kPresenceState, sizeof(kPresenceState)/sizeof(kPresenceState[0]), kReadOnly },
        { 1, "presence", ::zhc::TuyaDpType::Enum, 1, kPresent, sizeof(kPresent)/sizeof(kPresent[0]),
          static_cast<std::uint16_t>(::zhc::tuya::kTuyaDpFlagEnumBool | kReadOnly) },
        ::zhc::tuya::dp::numeric(101, "target_distance", 100),
        ::zhc::tuya::dp::numeric(102, "illuminance", 1),
        ::zhc::tuya::dp::numeric(103, "none_delay_time", 1),
        ::zhc::tuya::dp::binary(104, "indicator"),
        ::zhc::tuya::dp::numeric(107, "move_detection_max", 100),
        ::zhc::tuya::dp::numeric(108, "move_detection_min", 100),
        ::zhc::tuya::dp::numeric(109, "breath_detection_max", 100),
        ::zhc::tuya::dp::numeric(110, "breath_detection_min", 100),
        ::zhc::tuya::dp::numeric(114, "small_move_detection_max", 100),
        ::zhc::tuya::dp::numeric(115, "small_move_detection_min", 100),
        ::zhc::tuya::dp::numeric(116, "move_sensitivity", 1),
        ::zhc::tuya::dp::numeric(117, "small_move_sensitivity", 1),
        ::zhc::tuya::dp::numeric(118, "breath_sensitivity", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE204_dapwryy7" };
// z2m's own list, order and wording (tuya.ts:23950-24020); a 0.01 step is value_decimals 2 (bounds and step count in hundredths).
constexpr const char* kOptsState[] = { "none", "presence", "peaceful", "small_movement", "large_movement" };
constexpr Expose kExp[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"presence_state", ExposeType::Enum, Access::State, nullptr, "The presence state", kOptsState, 5},
    {"target_distance", ExposeType::Numeric, Access::State, "m", "Target distance", nullptr, 0, ExposeCategory::State, 0, 1000, 1, 2},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"indicator", ExposeType::Binary, Access::StateSet, nullptr, "LED Indicator", nullptr, 0},
    {"none_delay_time", ExposeType::Numeric, Access::StateSet, "Sec", "Hold delay time", nullptr, 0, ExposeCategory::State, 0, 28800, 1},
    {"move_detection_max", ExposeType::Numeric, Access::StateSet, "m", "Move detection max distance", nullptr, 0, ExposeCategory::State, 0, 1000, 1, 2},
    {"move_detection_min", ExposeType::Numeric, Access::StateSet, "m", "Move detection min distance", nullptr, 0, ExposeCategory::State, 0, 1000, 1, 2},
    {"small_move_detection_max", ExposeType::Numeric, Access::StateSet, "m", "Small move detection max distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"small_move_detection_min", ExposeType::Numeric, Access::StateSet, "m", "Small move detection min distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"breath_detection_max", ExposeType::Numeric, Access::StateSet, "m", "Breath detection max distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"breath_detection_min", ExposeType::Numeric, Access::StateSet, "m", "Breath detection min distance", nullptr, 0, ExposeCategory::State, 0, 600, 1, 2},
    {"move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Move sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"breath_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Breath sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"small_move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Small Move sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 1},
};
}  // namespace

extern const PreparedDefinition kDef_ZG_205Z{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="ZG-205Z",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
};
}  // namespace zhc::devices::tuya
