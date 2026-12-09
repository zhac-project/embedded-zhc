// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Inovelli VZM36 — fan canopy module: light on endpoint 1, fan on endpoint 2.
// W6-T7b4: z2m's definition — inovelli.m.light({splitValuesByEndpoint}) (state / brightness from endpoint 1 only),
// inovelli.m.fan({endpointId: 2}) (fan_state, fan_mode, breezeMode), the VZM36 parameters per endpoint
// (<name>_1 / <name>_2: endpoint_map labels "1" / "2"; smartBulbMode / outputMode take each endpoint's words,
// endpoint-1-only parameters refused on endpoint 2), configure as z2m (binds, onOff reporting, parameter reads).
// The unsuffixed parameter keys of the old definition are gone (z2m has none): rules need the new names.
// z2m-source: inovelli.ts #VZM36.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/inovelli/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::inovelli {
namespace {
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

// A parameter whose words (or existence) differ per endpoint: the writer of the endpoint the hub sends to
// (ctx.tz_endpoint; unknown = endpoint 1, the default). No writer for that endpoint = refused (z2m has no key).
struct EpPair { const TzConverter* ep1; const TzConverter* ep2; };
bool tz_by_endpoint(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* p = static_cast<const EpPair*>(self.user_config);
    const TzConverter* c = ctx.tz_endpoint == 2 ? p->ep2 : p->ep1;
    return c && c->fn(key, in, *c, def, ctx, out, n);
}
constexpr TzConverter by_endpoint(const char* key, const EpPair* p) {
    return TzConverter{.key = key, .cluster = "manuSpecificInovelli", .cluster_id = 0xFC31, .command_id = 0x02,
                       .fn = &tz_by_endpoint, .user_config = p};
}

constexpr const char* kV_higherOutputInNonNeutral_1[] = { "Disabled (default)", "Enabled" };
constexpr ZclWriteLookup kLk_higherOutputInNonNeutral_1[] = { {"Disabled (default)", 0}, {"Enabled", 1} };
constexpr const char* kV_dimmingMode_1[] = { "Leading edge", "Trailing edge" };
constexpr ZclWriteLookup kLk_dimmingMode_1[] = { {"Leading edge", 0}, {"Trailing edge", 1} };
constexpr const char* kV_smartBulbMode_1[] = { "Disabled", "Smart Bulb Mode" };
constexpr ZclWriteLookup kLk_smartBulbMode_1[] = { {"Disabled", 0}, {"Smart Bulb Mode", 1} };
constexpr const char* kV_outputMode_1[] = { "Dimmer", "On/Off" };
constexpr ZclWriteLookup kLk_outputMode_1[] = { {"Dimmer", 0}, {"On/Off", 1} };
constexpr const char* kV_smartBulbMode_2[] = { "Disabled", "Smart Fan Mode" };
constexpr ZclWriteLookup kLk_smartBulbMode_2[] = { {"Disabled", 0}, {"Smart Fan Mode", 1} };
constexpr const char* kV_outputMode_2[] = { "Ceiling Fan (3-Speed)", "Exhaust Fan (On/Off)" };
constexpr ZclWriteLookup kLk_outputMode_2[] = { {"Ceiling Fan (3-Speed)", 0}, {"Exhaust Fan (On/Off)", 1} };
constexpr ZclAttrRow kRowsEp1[] = { {0x0001, "dimmingSpeedUpRemote"}, {0x0003, "rampRateOffToOnRemote"}, {0x0005, "dimmingSpeedDownRemote"}, {0x0007, "rampRateOnToOffRemote"}, {0x0009, "minimumLevel"}, {0x000A, "maximumLevel"}, {0x000C, "autoTimerOff"}, {0x000E, "defaultLevelRemote"}, {0x000F, "stateAfterPowerRestored"}, {0x0017, "quickStartTime"}, {0x0018, "quickStartLevel"}, {0x0019, "higherOutputInNonNeutral", 1, kLk_higherOutputInNonNeutral_1, sizeof(kLk_higherOutputInNonNeutral_1) / sizeof(kLk_higherOutputInNonNeutral_1[0])}, {0x001A, "dimmingMode", 1, kLk_dimmingMode_1, sizeof(kLk_dimmingMode_1) / sizeof(kLk_dimmingMode_1[0])}, {0x0034, "smartBulbMode", 1, kLk_smartBulbMode_1, sizeof(kLk_smartBulbMode_1) / sizeof(kLk_smartBulbMode_1[0])}, {0x005F, "ledColorWhenOn"}, {0x0061, "ledIntensityWhenOn"}, {0x0102, "outputMode", 1, kLk_outputMode_1, sizeof(kLk_outputMode_1) / sizeof(kLk_outputMode_1[0])} };
constexpr ZclAttrRow kRowsEp2[] = { {0x0001, "dimmingSpeedUpRemote"}, {0x0003, "rampRateOffToOnRemote"}, {0x0005, "dimmingSpeedDownRemote"}, {0x0007, "rampRateOnToOffRemote"}, {0x0009, "minimumLevel"}, {0x000A, "maximumLevel"}, {0x000C, "autoTimerOff"}, {0x000E, "defaultLevelRemote"}, {0x000F, "stateAfterPowerRestored"}, {0x0017, "quickStartTime"}, {0x0034, "smartBulbMode", 1, kLk_smartBulbMode_2, sizeof(kLk_smartBulbMode_2) / sizeof(kLk_smartBulbMode_2[0])}, {0x0102, "outputMode", 1, kLk_outputMode_2, sizeof(kLk_outputMode_2) / sizeof(kLk_outputMode_2[0])} };
constexpr ZclAttrMap kMapEp1{kRowsEp1, sizeof(kRowsEp1) / sizeof(kRowsEp1[0]), 0x122F};
constexpr ZclAttrMap kMapEp2{kRowsEp2, sizeof(kRowsEp2) / sizeof(kRowsEp2[0]), 0x122F};
constexpr FzConverter kFzParamsEp1 = on_endpoint(zcl_attr_fz("manuSpecificInovelli", &kMapEp1), 1);
constexpr FzConverter kFzParamsEp2 = on_endpoint(zcl_attr_fz("manuSpecificInovelli", &kMapEp2), 2);
// z2m fzLocal.on_off_for_endpoint(1, "state") / fzLocal.brightness (endpoint 1).
constexpr FzConverter kFzLightState = on_endpoint(FzConverter{
    .family = FrameFamily::Zcl, .cluster = "genOnOff",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = {.zcl_fn = ::zhc::generic::fz_on_off}, .user_config = nullptr}, 1);
constexpr FzConverter kFzLightLevel = on_endpoint(FzConverter{
    .family = FrameFamily::Zcl, .cluster = "genLevelCtrl",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = {.zcl_fn = ::zhc::generic::fz_brightness}, .user_config = nullptr}, 1);

constexpr ZclWriteSpec kSp_dimmingSpeedUpRemote{"dimmingSpeedUpRemote", 0x0001, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_dimmingSpeedUpRemote = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_dimmingSpeedUpRemote);
constexpr ZclWriteSpec kSp_rampRateOffToOnRemote{"rampRateOffToOnRemote", 0x0003, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_rampRateOffToOnRemote = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_rampRateOffToOnRemote);
constexpr ZclWriteSpec kSp_dimmingSpeedDownRemote{"dimmingSpeedDownRemote", 0x0005, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_dimmingSpeedDownRemote = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_dimmingSpeedDownRemote);
constexpr ZclWriteSpec kSp_rampRateOnToOffRemote{"rampRateOnToOffRemote", 0x0007, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_rampRateOnToOffRemote = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_rampRateOnToOffRemote);
constexpr ZclWriteSpec kSp_minimumLevel{"minimumLevel", 0x0009, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_minimumLevel = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_minimumLevel);
constexpr ZclWriteSpec kSp_maximumLevel{"maximumLevel", 0x000A, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_maximumLevel = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_maximumLevel);
constexpr ZclWriteSpec kSp_autoTimerOff{"autoTimerOff", 0x000C, 0x21, 0x122F, nullptr, 0};
constexpr TzConverter kTz_autoTimerOff = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_autoTimerOff);
constexpr ZclWriteSpec kSp_defaultLevelRemote{"defaultLevelRemote", 0x000E, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_defaultLevelRemote = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_defaultLevelRemote);
constexpr ZclWriteSpec kSp_stateAfterPowerRestored{"stateAfterPowerRestored", 0x000F, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_stateAfterPowerRestored = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_stateAfterPowerRestored);
constexpr ZclWriteSpec kSp_quickStartTime{"quickStartTime", 0x0017, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTz_quickStartTime = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_quickStartTime);
constexpr ZclWriteSpec kSp_quickStartLevel{"quickStartLevel", 0x0018, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzIn_quickStartLevel = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_quickStartLevel);
constexpr EpPair kP_quickStartLevel{&kTzIn_quickStartLevel, nullptr};
constexpr TzConverter kTz_quickStartLevel = by_endpoint("quickStartLevel", &kP_quickStartLevel);
constexpr ZclWriteSpec kSp_ledColorWhenOn{"ledColorWhenOn", 0x005F, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzIn_ledColorWhenOn = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_ledColorWhenOn);
constexpr EpPair kP_ledColorWhenOn{&kTzIn_ledColorWhenOn, nullptr};
constexpr TzConverter kTz_ledColorWhenOn = by_endpoint("ledColorWhenOn", &kP_ledColorWhenOn);
constexpr ZclWriteSpec kSp_ledIntensityWhenOn{"ledIntensityWhenOn", 0x0061, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzIn_ledIntensityWhenOn = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSp_ledIntensityWhenOn);
constexpr EpPair kP_ledIntensityWhenOn{&kTzIn_ledIntensityWhenOn, nullptr};
constexpr TzConverter kTz_ledIntensityWhenOn = by_endpoint("ledIntensityWhenOn", &kP_ledIntensityWhenOn);
constexpr ZclWriteSpec kSp_higherOutputInNonNeutral_1{"higherOutputInNonNeutral", 0x0019, 0x10, 0x122F, kLk_higherOutputInNonNeutral_1, sizeof(kLk_higherOutputInNonNeutral_1) / sizeof(kLk_higherOutputInNonNeutral_1[0])};
constexpr TzConverter kTzIn_higherOutputInNonNeutral_1 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_higherOutputInNonNeutral_1);
constexpr EpPair kP_higherOutputInNonNeutral{&kTzIn_higherOutputInNonNeutral_1, nullptr};
constexpr TzConverter kTz_higherOutputInNonNeutral = by_endpoint("higherOutputInNonNeutral", &kP_higherOutputInNonNeutral);
constexpr ZclWriteSpec kSp_dimmingMode_1{"dimmingMode", 0x001A, 0x20, 0x122F, kLk_dimmingMode_1, sizeof(kLk_dimmingMode_1) / sizeof(kLk_dimmingMode_1[0])};
constexpr TzConverter kTzIn_dimmingMode_1 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_dimmingMode_1);
constexpr EpPair kP_dimmingMode{&kTzIn_dimmingMode_1, nullptr};
constexpr TzConverter kTz_dimmingMode = by_endpoint("dimmingMode", &kP_dimmingMode);
constexpr ZclWriteSpec kSp_smartBulbMode_1{"smartBulbMode", 0x0034, 0x10, 0x122F, kLk_smartBulbMode_1, sizeof(kLk_smartBulbMode_1) / sizeof(kLk_smartBulbMode_1[0])};
constexpr TzConverter kTzIn_smartBulbMode_1 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_smartBulbMode_1);
constexpr ZclWriteSpec kSp_smartBulbMode_2{"smartBulbMode", 0x0034, 0x10, 0x122F, kLk_smartBulbMode_2, sizeof(kLk_smartBulbMode_2) / sizeof(kLk_smartBulbMode_2[0])};
constexpr TzConverter kTzIn_smartBulbMode_2 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_smartBulbMode_2);
constexpr EpPair kP_smartBulbMode{&kTzIn_smartBulbMode_1, &kTzIn_smartBulbMode_2};
constexpr TzConverter kTz_smartBulbMode = by_endpoint("smartBulbMode", &kP_smartBulbMode);
constexpr ZclWriteSpec kSp_outputMode_1{"outputMode", 0x0102, 0x10, 0x122F, kLk_outputMode_1, sizeof(kLk_outputMode_1) / sizeof(kLk_outputMode_1[0])};
constexpr TzConverter kTzIn_outputMode_1 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_outputMode_1);
constexpr ZclWriteSpec kSp_outputMode_2{"outputMode", 0x0102, 0x10, 0x122F, kLk_outputMode_2, sizeof(kLk_outputMode_2) / sizeof(kLk_outputMode_2[0])};
constexpr TzConverter kTzIn_outputMode_2 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSp_outputMode_2);
constexpr EpPair kP_outputMode{&kTzIn_outputMode_1, &kTzIn_outputMode_2};
constexpr TzConverter kTz_outputMode = by_endpoint("outputMode", &kP_outputMode);

const FzConverter* const kFz_VZM36[] = {
    &kFzLightState,
    &kFzLightLevel,
    &kFzInoFanStateEp2,
    &kFzInoFanModeEp2,
    &kFzInoBreezeModeEp2,
    &kFzParamsEp1,
    &kFzParamsEp2,
};
const TzConverter* const kTz_VZM36[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &kTzInoFanStateEp2,
    &kTzInoFanModeEp2,
    &kTzInoBreezeModeEp2,
    &kTz_dimmingSpeedUpRemote,
    &kTz_rampRateOffToOnRemote,
    &kTz_dimmingSpeedDownRemote,
    &kTz_rampRateOnToOffRemote,
    &kTz_minimumLevel,
    &kTz_maximumLevel,
    &kTz_autoTimerOff,
    &kTz_defaultLevelRemote,
    &kTz_stateAfterPowerRestored,
    &kTz_quickStartTime,
    &kTz_quickStartLevel,
    &kTz_ledColorWhenOn,
    &kTz_ledIntensityWhenOn,
    &kTz_higherOutputInNonNeutral,
    &kTz_dimmingMode,
    &kTz_smartBulbMode,
    &kTz_outputMode,
};
constexpr const char* kModels_VZM36[] = { "VZM36" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip[] = { "state", "brightness", "fan_state", "fan_mode", "breeze_mode" };

constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    ZHC_INO_FAN_EXPOSES,
    {"dimmingSpeedUpRemote_1", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims up when controlled from the hub. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 25 (2.5s)", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOffToOnRemote_1", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns on when controlled from the hub. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"dimmingSpeedDownRemote_1", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims down when controlled from the hub. A setting of 0 turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOnToOffRemote_1", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns off when controlled from the hub. A setting of 'instant' turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with rampRateOffToOnRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"minimumLevel_1", ExposeType::Numeric, Access::StateSet, nullptr, "The minimum level that the dimmer allows the bulb to be dimmed to. Useful when the user has an LED bulb that does not turn on or flickers at a lower level.", nullptr, 0, ExposeCategory::Config, 1, 254, 0},
    {"maximumLevel_1", ExposeType::Numeric, Access::StateSet, nullptr, "The maximum level that the dimmer allows the bulb to be dimmed to.Useful when the user has an LED bulb that reaches its maximum level before the dimmer value of 99 or when the user wants to limit the maximum brightness.", nullptr, 0, ExposeCategory::Config, 2, 255, 0},
    {"autoTimerOff_1", ExposeType::Numeric, Access::StateSet, "seconds", "Automatically turns the light off after this many seconds. When the light is turned on a timer is started. When the timer expires, the light is turned off. 0 = Auto off is disabled.", nullptr, 0, ExposeCategory::Config, 0, 32767, 0},
    {"defaultLevelRemote_1", ExposeType::Numeric, Access::StateSet, nullptr, "Default level for the light when it is turned on from the hub. A setting of 255 means that the light will return to the level that it was on before it was turned off.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"stateAfterPowerRestored_1", ExposeType::Numeric, Access::StateSet, nullptr, "The state the light should return to when power is restored after power failure. 0 = off, 1-254 = level, 255 = previous.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"quickStartTime_1", ExposeType::Numeric, Access::StateSet, nullptr, "Duration of full power output while lamp transitions from Off to On. In 60th of second. 0 = disable, 1 = 1/60s, 60 = 1s", nullptr, 0, ExposeCategory::Config, 0, 60, 0},
    {"quickStartLevel_1", ExposeType::Numeric, Access::StateSet, nullptr, "Level of power output during Quick Start Light time (P23).", nullptr, 0, ExposeCategory::Config, 1, 254, 0},
    {"higherOutputInNonNeutral_1", ExposeType::Enum, Access::StateSet, nullptr, "Increase level in non-neutral mode for light.", kV_higherOutputInNonNeutral_1, sizeof(kV_higherOutputInNonNeutral_1) / sizeof(kV_higherOutputInNonNeutral_1[0]), ExposeCategory::Config},
    {"dimmingMode_1", ExposeType::Enum, Access::StateSet, nullptr, "Switches the dimming mode from leading edge (default) to trailing edge. 1. Trailing Edge is only available on neutral single-pole and neutral multi-way with an aux/add-on switch (multi-way with a dumb/existing switch and non-neutral setups are not supported and will default back to Leading Edge).", kV_dimmingMode_1, sizeof(kV_dimmingMode_1) / sizeof(kV_dimmingMode_1[0]), ExposeCategory::Config},
    {"smartBulbMode_1", ExposeType::Enum, Access::StateSet, nullptr, "For use with Smart Bulbs that need constant power and are controlled via commands rather than power.", kV_smartBulbMode_1, sizeof(kV_smartBulbMode_1) / sizeof(kV_smartBulbMode_1[0]), ExposeCategory::Config},
    {"ledColorWhenOn_1", ExposeType::Numeric, Access::StateSet, nullptr, "Set the color of the LED Indicator when the load is on.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"ledIntensityWhenOn_1", ExposeType::Numeric, Access::StateSet, nullptr, "Set the intensity of the LED Indicator when the load is on.", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"outputMode_1", ExposeType::Enum, Access::StateSet, nullptr, "Use device as a Dimmer or an On/Off switch.", kV_outputMode_1, sizeof(kV_outputMode_1) / sizeof(kV_outputMode_1[0]), ExposeCategory::Config},
    {"dimmingSpeedUpRemote_2", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the fan ramps up when controlled from the hub. A setting of 0 turns the fan immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 25 (2.5s)", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOffToOnRemote_2", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the fan turns on when controlled from the hub. A setting of 0 turns the fan immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"dimmingSpeedDownRemote_2", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the fan ramps down when controlled from the hub. A setting of 0 turns the fan immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOnToOffRemote_2", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the fan turns off when controlled from the hub. A setting of 'instant' turns the fan immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with rampRateOffToOnRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"minimumLevel_2", ExposeType::Numeric, Access::StateSet, nullptr, "The minimum level that the fan can be set to.", nullptr, 0, ExposeCategory::Config, 1, 254, 0},
    {"maximumLevel_2", ExposeType::Numeric, Access::StateSet, nullptr, "The maximum level that the fan can be set to.", nullptr, 0, ExposeCategory::Config, 2, 255, 0},
    {"autoTimerOff_2", ExposeType::Numeric, Access::StateSet, "seconds", "Automatically turns the fan off after this many seconds. When the fan is turned on a timer is started. When the timer expires, the switch is turned off. 0 = Auto off is disabled.", nullptr, 0, ExposeCategory::Config, 0, 32767, 0},
    {"defaultLevelRemote_2", ExposeType::Numeric, Access::StateSet, nullptr, "Default level for the fan when it is turned on from the hub. A setting of 255 means that the fan will return to the level that it was on before it was turned off.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"stateAfterPowerRestored_2", ExposeType::Numeric, Access::StateSet, nullptr, "The state the fan should return to when power is restored after power failure. 0 = off, 1-254 = level, 255 = previous.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"quickStartTime_2", ExposeType::Numeric, Access::StateSet, nullptr, "Duration of full power output while fan transitions from Off to On. In 60th of second. 0 = disable, 1 = 1/60s, 60 = 1s", nullptr, 0, ExposeCategory::Config, 0, 60, 0},
    {"smartBulbMode_2", ExposeType::Enum, Access::StateSet, nullptr, "For use with Smart Fans that need constant power and are controlled via commands rather than power.", kV_smartBulbMode_2, sizeof(kV_smartBulbMode_2) / sizeof(kV_smartBulbMode_2[0]), ExposeCategory::Config},
    {"outputMode_2", ExposeType::Enum, Access::StateSet, nullptr, "Use device in ceiling fan (3-Speed) or in exhaust fan (On/Off) mode.", kV_outputMode_2, sizeof(kV_outputMode_2) / sizeof(kV_outputMode_2[0]), ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008}, {1, 0xFC31}, {2, 0xFC31},
};
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead1a[] = { 0x01, 0x00, 0x03, 0x00, 0x05, 0x00, 0x07, 0x00, 0x09, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x0E, 0x00, 0x0F, 0x00, 0x17, 0x00 };
constexpr std::uint8_t kRead1b[] = { 0x18, 0x00, 0x19, 0x00, 0x1A, 0x00, 0x34, 0x00, 0x5F, 0x00, 0x61, 0x00, 0x02, 0x01 };
constexpr std::uint8_t kRead2b[] = { 0x34, 0x00, 0x02, 0x01 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kRead1a, sizeof(kRead1a), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kRead1b, sizeof(kRead1b), 0, 0x122F},
    {ConfigStepOp::Read, 2, 0xFC31, 0x00, 0, kRead1a, sizeof(kRead1a), 0, 0x122F},
    {ConfigStepOp::Read, 2, 0xFC31, 0x00, 0, kRead2b, sizeof(kRead2b), 0, 0x122F},
};
}  // namespace

extern const PreparedDefinition kDef_VZM36{
    .zigbee_models=kModels_VZM36, .zigbee_models_count=sizeof(kModels_VZM36)/sizeof(kModels_VZM36[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VZM36", .vendor="Inovelli",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_VZM36, .from_zigbee_count=sizeof(kFz_VZM36)/sizeof(kFz_VZM36[0]),
    .to_zigbee=kTz_VZM36, .to_zigbee_count=sizeof(kTz_VZM36)/sizeof(kTz_VZM36[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .default_endpoint=1,
};

}  // namespace zhc::devices::inovelli
