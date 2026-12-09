// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0004_fan_light_switch — fan / light switch (light + three fan speeds).
// z2m-source: tuya.ts #TS0004_fan_light_switch
//   tuyaBase(); fz on_off + TS0004_backlight_mode, tz on_off + TS0004_backlight_mode
//   exposes switch lights / low / medium / high, enum backlight_mode (red_when_on, pink_when_on,
//   red_on_blue_off, pink_on_blue_off); endpoint {lights: 1, high: 2, low: 3, medium: 4}
//   configure: magic packet; bind genOnOff on 1-4.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// tzLocal / fzLocal.TS0004_backlight_mode: genOnOff tuyaBacklightMode (0x8001), own labels.
constexpr ::zhc::generic::ZclWriteLookup kBacklightLut[] = {
    {"red_when_on", 0}, {"pink_when_on", 1}, {"red_on_blue_off", 2}, {"pink_on_blue_off", 3}};
constexpr ::zhc::generic::ZclAttrRow kBacklightRows[] = {
    {0x8001, "backlight_mode", 1, kBacklightLut, sizeof(kBacklightLut) / sizeof(kBacklightLut[0])}};
constexpr ::zhc::generic::ZclAttrMap kBacklightMap{kBacklightRows, 1};
constexpr ::zhc::generic::ZclWriteSpec kBacklightSpec{"backlight_mode", 0x8001, 0x30, 0, kBacklightLut,
                                                      sizeof(kBacklightLut) / sizeof(kBacklightLut[0])};
constexpr FzConverter kFzBacklight = ::zhc::generic::zcl_attr_fz("genOnOff", &kBacklightMap);
constexpr TzConverter kTzBacklight = ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kBacklightSpec);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &kFzBacklight,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzBacklight,
};
constexpr const char* kModels[] = { "TS0004" };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"lights", 1}, {"high", 2}, {"low", 3}, {"medium", 4} };
constexpr const char* kEnum0[] = { "red_when_on", "pink_when_on", "red_on_blue_off", "pink_on_blue_off" };
constexpr const char* kManus[] = {
    "_TZ3000_ncb6mkx8",
};
constexpr Expose kExposes[] = {
    {"state_lights", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_low", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_medium", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_high", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Backlight color mode", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
};
constexpr const char* kSkip[] = { "backlight_mode" };
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_226d2c4285c2;
}  // namespace

#define DEF_TS0004_FAN_LIGHT(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TS0004_fan_light_switch", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=nullptr, .white_labels_count=0, \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=skip_, .endpoint_skip_keys_count=skip_count_, \
    };
DEF_TS0004_FAN_LIGHT(kDef_TS0004_fan_light, kManus, kExposes, kSkip, sizeof(kSkip) / sizeof(kSkip[0]))
#undef DEF_TS0004_FAN_LIGHT
}  // namespace zhc::devices::tuya
