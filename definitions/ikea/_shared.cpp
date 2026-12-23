// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/light.hpp"
namespace zhc::devices::ikea {
const ::zhc::FzConverter* const kFzIkeaLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzColorOptions,
};
static_assert(kFzIkeaLightCount == std::size(kFzIkeaLight));
const ::zhc::TzConverter* const kTzIkeaLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
static_assert(kTzIkeaLightCount == std::size(kTzIkeaLight));
const ::zhc::Expose kExposesIkeaLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorOptionsExecuteIfOff,
};
static_assert(kExposesIkeaLightCount == std::size(kExposesIkeaLight));

// ── White bulbs and drivers (`ikeaLight()` without colorTemp) ───────
// z2m exposes no colour temperature on them: state, brightness and the
// light settings only (levelConfig execute_if_off + current_level_startup).
const ::zhc::FzConverter* const kFzIkeaWhiteLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
static_assert(kFzIkeaWhiteLightCount == std::size(kFzIkeaWhiteLight));
const ::zhc::TzConverter* const kTzIkeaWhiteLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
static_assert(kTzIkeaWhiteLightCount == std::size(kTzIkeaWhiteLight));
const ::zhc::Expose kExposesIkeaWhiteLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
};
static_assert(kExposesIkeaWhiteLightCount == std::size(kExposesIkeaWhiteLight));
const ::zhc::BindingSpec kBindingsIkeaLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 }, { 1, 0x0300 },
};
static_assert(kBindingsIkeaLightCount == std::size(kBindingsIkeaLight));
// White bulbs / drivers: no lightingColorCtrl (z2m's white ikeaLight sets up nothing on it; W3-T2).
const ::zhc::BindingSpec kBindingsIkeaWhiteLight[] = {
    { 1, 0x0006 }, { 1, 0x0008 },
};
static_assert(kBindingsIkeaWhiteLightCount == std::size(kBindingsIkeaWhiteLight));

// ── Color/CT bulbs (`ikeaLight({color: true})`) ─────────────────────
//
// Adds the generic ColorControl decoder (`kFzColor` — hue / saturation
// / xy / mode / enhanced_hue) and the wildcard color setter
// (`kTzColor` claims `color_x` / `color_y` / `hue` / `saturation`).
// Bindings reuse `kBindingsIkeaLight` since IKEA color bulbs already
// bind 0x0300 there — only the converter arrays + exposes change.
const ::zhc::FzConverter* const kFzIkeaColorLight[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzColorOptions,
};
static_assert(kFzIkeaColorLightCount == std::size(kFzIkeaColorLight));
const ::zhc::TzConverter* const kTzIkeaColorLight[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
static_assert(kTzIkeaColorLightCount == std::size(kTzIkeaColorLight));
const ::zhc::Expose kExposesIkeaColorLight[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorOptionsExecuteIfOff,
};
static_assert(kExposesIkeaColorLightCount == std::size(kExposesIkeaColorLight));

// ── kReportsIkeaLight — tunable-white IKEA bulbs ────────────────────
//
// Mirrors z2m's `m.light()` defaults. Field order:
//   { endpoint, cluster_id, attr_id, attr_type, min_s, max_s, change, mfg }
// attr_type byte: 0x10=bool, 0x20=u8, 0x21=u16, 0x30=enum8.
const ::zhc::ReportingSpec kReportsIkeaLight[] = {
    // genOnOff       onOff             bool   0..3600s
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    // genLevelCtrl   currentLevel      u8     5..3600s
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
    // genColorCtrl   colorTemperature  u16    5..3600s, rc=1 mired
    { 1, 0x0300, 0x0007, 0x21, 5,    3600, 1, 0 },
    // genColorCtrl   colorMode         enum8  0..3600s
    { 1, 0x0300, 0x0008, 0x30, 0,    3600, 1, 0 },
};
static_assert(kReportsIkeaLightCount == std::size(kReportsIkeaLight));

// ── kReportsIkeaWhiteLight — white bulbs / drivers: on/off and level only (no colour temperature) ──
const ::zhc::ReportingSpec kReportsIkeaWhiteLight[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
};
static_assert(kReportsIkeaWhiteLightCount == std::size(kReportsIkeaWhiteLight));

// ── kReportsIkeaColorLight — full-colour IKEA bulbs ────────────────
//
// Adds currentX/currentY for full-colour bulbs (z2m's
// `m.colorCtrl({color: true})` adds these to the configureReporting set).
const ::zhc::ReportingSpec kReportsIkeaColorLight[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },
    { 1, 0x0300, 0x0007, 0x21, 5,    3600, 1, 0 },
    { 1, 0x0300, 0x0008, 0x30, 0,    3600, 1, 0 },
    // genColorCtrl   currentX          u16    5..3600s
    { 1, 0x0300, 0x0003, 0x21, 5,    3600, 1, 0 },
    // genColorCtrl   currentY          u16    5..3600s
    { 1, 0x0300, 0x0004, 0x21, 5,    3600, 1, 0 },
};
static_assert(kReportsIkeaColorLightCount == std::size(kReportsIkeaColorLight));

// ── IKEA remote command decoders (W6-T7a, z2m ikea.ts; see _shared.hpp) ──
namespace {
void put_action(::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* s) {
    ::zhc::Value v{}; v.type = ::zhc::ValueType::StringRef; v.str = s; out.put("action", v);
}
// [prefixed][button 1..2][initial_press, long_press, short_release, long_release, double_press]
constexpr const char* kDots[2][2][5] = {
    {{"1_initial_press", "1_long_press", "1_short_release", "1_long_release", "1_double_press"},
     {"2_initial_press", "2_long_press", "2_short_release", "2_long_release", "2_double_press"}},
    {{"dots_1_initial_press", "dots_1_long_press", "dots_1_short_release", "dots_1_long_release", "dots_1_double_press"},
     {"dots_2_initial_press", "dots_2_long_press", "dots_2_short_release", "dots_2_long_release", "dots_2_double_press"}},
};
constexpr bool kPrefixed = true;
constexpr bool kPlain = false;
bool dots(const ::zhc::FzConverter& self, int button, int kind, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (button < 1 || button > 2 || kind < 0) return false;
    put_action(out, kDots[*static_cast<const bool*>(self.user_config) ? 1 : 0][button - 1][kind]);
    return true;
}
// tradfriButton: the button is the endpoint's name ("1" / "2" in z2m's deviceEndpoints).
bool fz_dots_button(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter& self, const ::zhc::PreparedDefinition& def,
                    ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    int kind = -1;
    switch (msg.command_id) {
        case 1: kind = 0; break;   // commandAction1 initial_press
        case 2: kind = 1; break;   // commandAction2 long_press
        case 3: kind = 2; break;   // commandAction3 short_release
        case 4: kind = 3; break;   // commandAction4 long_release
        case 6: kind = 4; break;   // commandAction6 double_press
        default: return false;
    }
    int button = 0;
    for (std::uint8_t i = 0; i < def.endpoint_map_count; ++i)
        if (def.endpoint_map[i].endpoint == msg.src_endpoint && def.endpoint_map[i].label &&
            def.endpoint_map[i].label[1] == '\0')
            button = def.endpoint_map[i].label[0] - '0';
    return dots(self, button, kind, out);
}
// 0xFC7F raw (z2m reads the frame bytes as received: [5] button, [6] 1 / 2 / 3).
bool fz_dots_raw(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter& self, const ::zhc::PreparedDefinition&,
                 ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_data.size() < 7) return false;
    int kind = -1;
    switch (msg.raw_data[6]) {
        case 1: kind = 0; break;   // initial_press
        case 2: kind = 4; break;   // double_press
        case 3: kind = 1; break;   // long_press
        default: return false;
    }
    return dots(self, msg.raw_data[5], kind, out);
}
// 0xFF55 raw: z2m reads the last byte of the frame, 0 = closed.
bool fz_parasoll_raw(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                     ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.empty()) return false;
    ::zhc::Value v{}; v.type = ::zhc::ValueType::Bool; v.b = msg.raw_body.back() == 0; out.put("contact", v);
    return true;
}
bool fz_media_volume(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                     ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_action(out, msg.raw_body.size() >= 1 && msg.raw_body[0] == 1 ? "volume_down" : "volume_up");
    return true;
}
bool fz_media_volume_hold(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                          ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_action(out, msg.raw_body.size() >= 1 && msg.raw_body[0] == 1 ? "volume_down_hold" : "volume_up_hold");
    return true;
}
bool fz_media_track(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                    ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    put_action(out, msg.raw_body.size() >= 1 && msg.raw_body[0] == 1 ? "track_previous" : "track_next");
    return true;
}
bool fz_bilresa_double(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                       ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    put_action(out, b.size() >= 2 && (b[0] | (b[1] << 8)) == 257 ? "off_double" : "on_double");
    return true;
}
constexpr ::zhc::FzConverter cmd(const char* cluster, std::uint16_t id, ::zhc::FromZigbeeFn fn,
                                 const void* cfg = nullptr) {
    return ::zhc::FzConverter{.family = ::zhc::FrameFamily::Zcl, .cluster = cluster,
                              .type_mask = ::zhc::type_bit(::zhc::MessageType::Command), .command_id = id,
                              .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
                              .frame_flags_mask = 0, .frame_flags_value = 0,
                              .direction = ::zhc::Direction::ClientToServer, .fn = {.zcl_fn = fn}, .user_config = cfg};
}
}  // namespace
extern const ::zhc::FzConverter kFzIkeaDotsButton = cmd("tradfriButton", ::zhc::WILDCARD_CMD_ID, &fz_dots_button, &kPlain);
extern const ::zhc::FzConverter kFzIkeaDotsButtonPrefixed = cmd("tradfriButton", ::zhc::WILDCARD_CMD_ID, &fz_dots_button, &kPrefixed);
extern const ::zhc::FzConverter kFzIkeaDotsRaw = cmd("ikeaDots64639", ::zhc::WILDCARD_CMD_ID, &fz_dots_raw, &kPlain);
extern const ::zhc::FzConverter kFzIkeaDotsRawPrefixed = cmd("ikeaDots64639", ::zhc::WILDCARD_CMD_ID, &fz_dots_raw, &kPrefixed);
extern const ::zhc::FzConverter kFzIkeaParasollRaw = cmd("ikeaParasoll65365", ::zhc::WILDCARD_CMD_ID, &fz_parasoll_raw);
extern const ::zhc::FzConverter kFzIkeaMediaVolume = cmd("genLevelCtrl", 0x05, &fz_media_volume);
extern const ::zhc::FzConverter kFzIkeaMediaVolumeHold = cmd("genLevelCtrl", 0x01, &fz_media_volume_hold);
extern const ::zhc::FzConverter kFzIkeaMediaTrack = cmd("genLevelCtrl", 0x02, &fz_media_track);
extern const ::zhc::FzConverter kFzIkeaBilresaDouble = cmd("genScenes", 0x07, &fz_bilresa_double);
}
