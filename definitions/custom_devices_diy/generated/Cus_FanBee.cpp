// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: CustomDevicesDiy FanBee — auto-generated.
// Fan with valve
// W6-T7b2: z2m's fz.fan_speed / tz.fan_speed: `speed` (1..254) = genLevelCtrl currentLevel, set with moveToLevel
// (transtime 0, options 0 / 0). The old `fan_mode` (genFanCtrl fanMode + its bind) is gone: z2m's FanBee has no fan
// mode and the device is level-controlled.
// z2m-source: custom_devices_diy.ts #FanBee
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kSpeedRows[] = { {0x0000, "speed"} };
constexpr g::ZclAttrMap kSpeedMap{ kSpeedRows, sizeof(kSpeedRows) / sizeof(kSpeedRows[0]) };
constexpr FzConverter kFzSpeed = g::zcl_attr_fz("genLevelCtrl", &kSpeedMap);
// tz.fan_speed: moveToLevel {level, transtime 0, optionsMask 0, optionsOverride 0}; herdsman refuses a level outside
// uint8. ponytail: a fractional speed is refused (herdsman would truncate it).
bool tz_speed(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
              std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "speed" || out.size() < 8) return false;
    std::int64_t lvl = -1;
    if (in.type == ValueType::Uint && in.u <= 255) lvl = static_cast<std::int64_t>(in.u);
    else if (in.type == ValueType::Int && in.i >= 0 && in.i <= 255) lvl = in.i;
    else if (in.type == ValueType::Float && in.f >= 0.0f && in.f <= 255.0f && in.f == static_cast<float>(static_cast<int>(in.f)))
        lvl = static_cast<std::int64_t>(in.f);
    if (lvl < 0) return false;
    const std::uint8_t f[] = { 0x01, 0x00, 0x00, static_cast<std::uint8_t>(lvl), 0x00, 0x00, 0x00, 0x00 };
    for (std::size_t i = 0; i < sizeof(f); ++i) out[i] = f[i];
    out_size = sizeof(f);
    return true;
}
constexpr TzConverter kTzSpeed{ .key = "speed", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x00,
                                .fn = tz_speed, .user_config = nullptr };
const FzConverter* const kFz_FanBee[] = {
    &::zhc::generic::kFzOnOff,
    &kFzSpeed,
};
const TzConverter* const kTz_FanBee[] = {
    &::zhc::generic::kTzOnOff,
    &kTzSpeed,
};
constexpr const char* kModels_FanBee[] = { "FanBee1", "Fanbox2" };

}  // namespace


// z2m: exposes=[e.fan().withState().withSpeed()] -> state + speed (1..254).
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"speed", ExposeType::Numeric, Access::StateSet, nullptr, "Speed of this fan", nullptr, 0, ExposeCategory::State, 1, 254},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

extern const PreparedDefinition kDef_FanBee{
    .zigbee_models=kModels_FanBee, .zigbee_models_count=sizeof(kModels_FanBee)/sizeof(kModels_FanBee[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FanBee", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_FanBee, .from_zigbee_count=sizeof(kFz_FanBee)/sizeof(kFz_FanBee[0]),
    .to_zigbee=kTz_FanBee, .to_zigbee_count=sizeof(kTz_FanBee)/sizeof(kTz_FanBee[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::custom_devices_diy
