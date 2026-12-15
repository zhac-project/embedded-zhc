// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Mercator SSWF01G — hand-rewritten (fan controller).
// AC fan controller.
//
// z2m: fromZigbee:[fz.on_off, fz.fan]
//   toZigbee:  [tz.fan_mode, tz.on_off]
//   exposes:   e.switch()  -> "state"
//              e.fan().withState("fan_state").withModes(
//                ["off","low","medium","high","on"])
//
// z2m fz.fan (converters/fromZigbee.ts) decodes hvacFanCtrl attr 0x0000
// (fanMode, enum8) and publishes BOTH:
//   fan_mode  : the enum key  (constants.fanMode: off/low/medium/high/on/...)
//   fan_state : "OFF" when fanMode == off (0), else "ON"
//
// The generic ::zhc::generic::kFzFanMode emits ONLY `fan_mode` (raw u8),
// so the `fan_state` expose this device declares was DEAD — nothing ever
// populated it. Fixed by an inlined vendor converter that, from the same
// 0x0000 report, emits `fan_mode` (z2m's word, constants.fanMode: off / low / medium /
// high / on / auto / smart) AND `fan_state` (Bool: false when off/0, true otherwise).
// Access round 2026-12-14: both are writable as z2m's tz.fan_mode (a fan_mode word, or
// fan_state ON / OFF = the words on / off): hvacFanCtrl fanMode 0x0000 enum8.
// Only one Mercator fan SKU exists, so the converter is inlined here
// rather than promoted to a shared file.
//
// z2m-source: mercator.ts #SSWF01G.
#include <cstring>
#include <iterator>
#include <span>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/switch_number.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::mercator {
namespace {

// z2m constants.fanMode (the raw value is the index).
constexpr const char* kFanModes[] = {"off", "low", "medium", "high", "on", "auto", "smart"};

// fz_mercator_fan — hvacFanCtrl (0x0202) attr 0x0000 (FanMode, enum8).
// Emits fan_mode (word) + fan_state (bool: off==0 -> false). Mirrors z2m
// fz.fan which returns {fan_mode, fan_state}.
bool fz_mercator_fan(const DecodedMessage& msg,
                     const FzConverter&,
                     const PreparedDefinition&,
                     RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");
    if (!v || v->type != ValueType::Uint || v->u >= std::size(kFanModes)) return false;
    Value mode{}; mode.type = ValueType::StringRef; mode.str = kFanModes[v->u];
    out.put("fan_mode", mode);
    Value state{}; state.type = ValueType::Bool; state.b = (v->u != 0);
    out.put("fan_state", state);
    return true;
}

const FzConverter kFzMercatorFan{
    .family            = FrameFamily::Zcl,
    .cluster           = "hvacFanCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_mercator_fan },
    .user_config       = nullptr,
};

const FzConverter* const kFz_SSWF01G[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMercatorFan,
};
// tz.fan_mode: key fan_mode (a word of the list below) or fan_state (ON -> `on`, OFF -> `off`, a Bool, or exactly 0 / 1 as the HA fan sends it): hvacFanCtrl fanMode (0x0000, enum8). The exposes list z2m's five words (z2m's converter also
// takes `auto` and `smart`; the device has no use for them); any other word is refused.
constexpr ::zhc::generic::ZclWriteLookup kFanLut[] = { {"off", 0}, {"low", 1}, {"medium", 2}, {"high", 3}, {"on", 4} };
constexpr ::zhc::generic::ZclWriteSpec kFanModeSpec{ "fan_mode", 0x0000, 0x30, 0, kFanLut, sizeof(kFanLut)/sizeof(kFanLut[0]) };
constexpr TzConverter kTzFanMode = ::zhc::generic::zcl_write_tz("hvacFanCtrl", 0x0202, &kFanModeSpec);
bool tz_fan_state(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                  std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    bool on;
    if (in.type == ValueType::Bool) on = in.b;
    else if (::zhc::switch_number(in, on)) {}   // exactly 0 / 1: the HA fan payload "1" / "0" (ha_discovery.cpp), final review I-1; any other number is refused
    else if (in.type == ValueType::StringRef && in.str && (std::strcmp(in.str, "ON") == 0 || std::strcmp(in.str, "on") == 0)) on = true;
    else if (in.type == ValueType::StringRef && in.str && (std::strcmp(in.str, "OFF") == 0 || std::strcmp(in.str, "off") == 0)) on = false;
    else return false;
    if (out.size() < 7) return false;
    const std::uint8_t f[] = {0x10, 0x00, 0x02, 0x00, 0x00, 0x30, static_cast<std::uint8_t>(on ? 4 : 0)};
    std::memcpy(out.data(), f, sizeof(f));
    out_size = sizeof(f);
    return true;
}
constexpr TzConverter kTzFanState{ .key = "fan_state", .cluster = "hvacFanCtrl", .cluster_id = 0x0202, .command_id = 0x02, .fn = tz_fan_state, .user_config = nullptr };
const TzConverter* const kTz_SSWF01G[] = { &::zhc::generic::kTzOnOff, &kTzFanMode, &kTzFanState };

constexpr const char* kModels_SSWF01G[] = { "TS0501" };
constexpr const char* kManus_SSWF01G[] = {
    "_TZ3210_lzqq3u4r",
    "_TZ3210_4whigl8i",
};

constexpr const char* kFanModeWords[] = {"off", "low", "medium", "high", "on"};
// z2m e.switch() + e.fan().withState("fan_state").withModes([...])
constexpr Expose kExposes_SSWF01G[] = {
    { "state",     ExposeType::Binary,  Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0 },
    { "fan_state", ExposeType::Binary,  Access::StateSet, nullptr, "On/off state of this fan", nullptr, 0 },
    { "fan_mode",  ExposeType::Enum,    Access::StateSet, nullptr, "Mode of this fan", kFanModeWords, 5 },
};

constexpr BindingSpec kBindings_SSWF01G[] = {
    { 1, 0x0006 },  // genOnOff
    { 1, 0x0202 },  // hvacFanCtrl
};

}  // namespace

extern const PreparedDefinition kDef_SSWF01G{
    .zigbee_models=kModels_SSWF01G, .zigbee_models_count=sizeof(kModels_SSWF01G)/sizeof(kModels_SSWF01G[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SSWF01G, .manufacturer_names_count=sizeof(kManus_SSWF01G)/sizeof(kManus_SSWF01G[0]),
    .model="SSWF01G", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SSWF01G, .exposes_count=sizeof(kExposes_SSWF01G)/sizeof(kExposes_SSWF01G[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SSWF01G, .from_zigbee_count=sizeof(kFz_SSWF01G)/sizeof(kFz_SSWF01G[0]),
    .to_zigbee=kTz_SSWF01G, .to_zigbee_count=sizeof(kTz_SSWF01G)/sizeof(kTz_SSWF01G[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SSWF01G, .bindings_count=sizeof(kBindings_SSWF01G)/sizeof(kBindings_SSWF01G[0]),
};

}  // namespace zhc::devices::mercator
