// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Write-path (tz) encode tests for the Ysrsai YSR-MINI-01_rgbcct
// tuyaLight control parity: color_power_on_behavior (0x0300/0xf9),
// do_not_disturb (0x0300/0xfa), and effect (genIdentify 0x0003/0x40 for
// the 6 standard effects + lightingColorCtrl 0x0300/0x44 colorLoopSet for
// colorloop / stop_colorloop). Exercises the REAL kDef_ converter wiring,
// including the two-converters-share-"effect" dispatcher fall-through.
// Also the colour write both this light and the Kurvia ZB-CL01 take through
// the generic kTzColor (color_hex -> moveToColor), as z2m's light colour does.
//
// Frame layout (per the _generic write_header convention):
//   [0]=FC=0x11 (cluster-specific, default-response suppressed)
//   [1]=TSN=0x00 (patched by the platform adapter)
//   [2]=command id
//   [3..]=payload body

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <span>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"

using namespace zhc;

namespace zhc::devices::ysrsai {
extern const PreparedDefinition kDef_YSR_MINI_01_rgbcct;
}
namespace zhc::devices::kurvia {
extern const PreparedDefinition kDef_ZB_CL01;
}

namespace {

Value str_val(const char* s) {
    Value v{};
    v.type = ValueType::StringRef;
    v.str  = s;
    return v;
}

// ── color_power_on_behavior → 0x0300 cmd 0xf9, mode = v*256 + 10 zeros ──
void test_color_power_on_initial() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "color_power_on_behavior", str_val("initial"),
                                ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0300);
    assert(r.command_id == 0xf9);
    // FC, TSN, cmd, mode(LE)=0*256=0x0000, then 10 zero bytes = 15 total.
    const std::uint8_t want[] = {
        0x11, 0x00, 0xf9, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    assert(r.frame_size == sizeof(want));
    assert(std::memcmp(frame, want, r.frame_size) == 0);
}

void test_color_power_on_previous() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "color_power_on_behavior", str_val("previous"),
                                ctx, frame);
    assert(r.ok);
    // mode = 1*256 = 0x0100 → LE bytes 0x00, 0x01.
    assert(r.frame_size == 15);
    assert(frame[3] == 0x00 && frame[4] == 0x01);
    for (std::size_t i = 5; i < 15; ++i) assert(frame[i] == 0x00);
}

void test_color_power_on_customized_uint_index() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    Value v{}; v.type = ValueType::Uint; v.u = 2;     // "customized"
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "color_power_on_behavior", v, ctx, frame);
    assert(r.ok);
    // mode = 2*256 = 0x0200 → LE 0x00, 0x02.
    assert(frame[3] == 0x00 && frame[4] == 0x02);
}

void test_color_power_on_bad_label_rejected() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "color_power_on_behavior", str_val("bogus"),
                                ctx, frame);
    assert(!r.ok);
}

// ── do_not_disturb → 0x0300 cmd 0xfa, 1-byte enable ──────────────────
void test_do_not_disturb_on() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    Value v{}; v.type = ValueType::Bool; v.b = true;
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "do_not_disturb", v, ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0300);
    assert(r.command_id == 0xfa);
    const std::uint8_t want[] = { 0x11, 0x00, 0xfa, 0x01 };
    assert(r.frame_size == sizeof(want));
    assert(std::memcmp(frame, want, r.frame_size) == 0);
}

void test_do_not_disturb_off() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    Value v{}; v.type = ValueType::Bool; v.b = false;
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "do_not_disturb", v, ctx, frame);
    assert(r.ok);
    assert(r.frame_size == 4);
    assert(frame[3] == 0x00);
}

// ── effect (genIdentify 0x0003 cmd 0x40 triggerEffect) ───────────────
void test_effect_blink() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "effect", str_val("blink"), ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0003);     // genIdentify
    assert(r.command_id == 0x40);       // triggerEffect
    // effect_id=0x00 (blink), variant=0x00.
    const std::uint8_t want[] = { 0x11, 0x00, 0x40, 0x00, 0x00 };
    assert(r.frame_size == sizeof(want));
    assert(std::memcmp(frame, want, r.frame_size) == 0);
}

void test_effect_breathe_and_ids() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    struct { const char* label; std::uint8_t id; } cases[] = {
        { "breathe",        0x01 },
        { "okay",           0x02 },
        { "channel_change", 0x0b },
        { "finish_effect",  0xfe },
        { "stop_effect",    0xff },
    };
    for (const auto& c : cases) {
        auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                    "effect", str_val(c.label), ctx, frame);
        assert(r.ok);
        assert(r.cluster_id == 0x0003 && r.command_id == 0x40);
        assert(r.frame_size == 5);
        assert(frame[3] == c.id && frame[4] == 0x00);
    }
}

// ── effect colorloop / stop_colorloop (0x0300 cmd 0x44 colorLoopSet) ──
// Exercises the dispatcher fall-through: the genIdentify converter
// returns false for these labels, so the colorLoopSet converter claims.
void test_effect_colorloop() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "effect", str_val("colorloop"), ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0300);     // lightingColorCtrl, NOT genIdentify
    assert(r.command_id == 0x44);       // colorLoopSet
    // updateFlags=0x06, action=0x01, dir=0x01, time(LE)=0x0001, startHue=0x0000.
    const std::uint8_t want[] = {
        0x11, 0x00, 0x44, 0x06, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00,
    };
    assert(r.frame_size == sizeof(want));
    assert(std::memcmp(frame, want, r.frame_size) == 0);
}

void test_effect_stop_colorloop() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "effect", str_val("stop_colorloop"), ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0300 && r.command_id == 0x44);
    // updateFlags=0x01, action=0x00, dir=0x00, time=0x0000, startHue=0x0000.
    const std::uint8_t want[] = {
        0x11, 0x00, 0x44, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    assert(r.frame_size == sizeof(want));
    assert(std::memcmp(frame, want, r.frame_size) == 0);
}

void test_effect_bad_label_rejected() {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(devices::ysrsai::kDef_YSR_MINI_01_rgbcct,
                                "effect", str_val("not_an_effect"), ctx, frame);
    assert(!r.ok);     // neither converter claims it
}

// ── the wrong power_on_behavior must be GONE ─────────────────────────
void test_power_on_behavior_removed() {
    const auto& d = devices::ysrsai::kDef_YSR_MINI_01_rgbcct;
    for (std::uint8_t i = 0; i < d.exposes_count; ++i) {
        assert(std::strcmp(d.exposes[i].name, "power_on_behavior") != 0);
    }
    // and there is no tz converter claiming it
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    Value v{}; v.type = ValueType::Uint; v.u = 1;
    auto r = dispatch_to_zigbee(d, "power_on_behavior", v, ctx, frame);
    assert(!r.ok);
}

// ── colour writes (generic kTzColor, wired in the definition) ────────
// z2m gives the YSR-MINI-01 RGBCCT (tuyaLight color:true) and the Kurvia
// ZB-CL01 (m.light colour) the standard light_color converter. color_hex is
// the hub's write path (Home Assistant's is color_xy). "#ff0000"
// goes out as moveToColor (0x0300 cmd 0x07, 9 bytes) at the chromaticity
// test_tz_color.cpp pins for red (z2m's x 45914, y 19615),
// byte for byte what the generic converter sends.
void check_takes_color_hex(const PreparedDefinition& def) {
    const generic::ColorHexSupport s = generic::color_hex_support(def);
    assert(s.read && s.write && std::strcmp(s.mode, "xy") == 0);

    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto r = dispatch_to_zigbee(def, "color_hex", str_val("#ff0000"), ctx, frame);
    assert(r.ok);
    assert(r.cluster_id == 0x0300 && r.command_id == 0x07);
    assert(r.frame_size == 11 && frame[0] == 0x11 && frame[2] == 0x07);
    const int x = frame[3] | (frame[4] << 8);
    const int y = frame[5] | (frame[6] << 8);
    assert(x == 45914 && y == 19615);   // z2m: gammaCorrected().toXY().rounded(4) * 65535 for #ff0000
    assert(frame[7] == 0x00 && frame[8] == 0x00);       // no transition

    std::uint8_t want[32]{};
    std::size_t n = 0;
    RuntimeContext gctx{};
    assert(generic::tz_color("color_hex", str_val("#ff0000"), generic::kTzColor, def, gctx,
                             std::span<std::uint8_t>(want), n));
    assert(n == r.frame_size && std::memcmp(frame, want, n) == 0);

    // black has no colour: refused, nothing sent
    assert(!dispatch_to_zigbee(def, "color_hex", str_val("#000000"), ctx, frame).ok);
}

// ── z2m's rows: writable x / y, the white's own range ───────────────
// Home Assistant offers colour only on writable color_x and color_y (or a
// color_xy row), and z2m declares both lights' colour-temperature range
// (YSR-MINI-01 RGBCCT 160..370, ZB-CL01 250..454 mired): the card's white
// rail spans it, and a white write is clamped to it through the definition's
// own converters.
void check_z2m_rows(const PreparedDefinition& def, std::int32_t lo, std::int32_t hi) {
    bool x = false, y = false, ct = false;
    for (std::uint8_t i = 0; i < def.exposes_count; ++i) {
        const Expose& e = def.exposes[i];
        if (std::strcmp(e.name, "color_x") == 0) x = e.access == Access::StateSet;
        if (std::strcmp(e.name, "color_y") == 0) y = e.access == Access::StateSet;
        if (std::strcmp(e.name, "color_temp") == 0) ct = e.value_min == lo && e.value_max == hi;
    }
    assert(x && y && ct);
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    auto sent = [&](std::uint64_t mireds) {
        Value v{}; v.type = ValueType::Uint; v.u = mireds;
        const auto r = dispatch_to_zigbee(def, "color_temp", v, ctx, frame);
        assert(r.ok && r.cluster_id == 0x0300 && r.command_id == 0x0A);
        return static_cast<std::int32_t>(frame[3] | (frame[4] << 8));
    };
    assert(sent(500) == hi && sent(100) == lo && sent(300) == 300);
}

}  // namespace

int main() {
    test_color_power_on_initial();
    test_color_power_on_previous();
    test_color_power_on_customized_uint_index();
    test_color_power_on_bad_label_rejected();
    test_do_not_disturb_on();
    test_do_not_disturb_off();
    test_effect_blink();
    test_effect_breathe_and_ids();
    test_effect_colorloop();
    test_effect_stop_colorloop();
    test_effect_bad_label_rejected();
    test_power_on_behavior_removed();
    check_takes_color_hex(devices::ysrsai::kDef_YSR_MINI_01_rgbcct);
    check_takes_color_hex(devices::kurvia::kDef_ZB_CL01);   // same z2m colour wiring; no other test reaches it
    check_z2m_rows(devices::ysrsai::kDef_YSR_MINI_01_rgbcct, 160, 370);
    check_z2m_rows(devices::kurvia::kDef_ZB_CL01, 250, 454);
    return 0;
}
