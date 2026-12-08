// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: unit + integration tests for the generic vendor-neutral
// converters (fz_on_off, fz_battery, fz_ignore).

#include <cassert>
#include <cstdint>
#include <cstring>
#include <limits>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"

using namespace zhc;

namespace {

InboundApsFrame build_frame(std::uint16_t cluster,
                             std::span<const std::uint8_t> bytes) {
    InboundApsFrame f{};
    f.cluster_id   = cluster;
    f.src_endpoint = 1;
    f.dst_endpoint = 1;
    f.linkquality  = 0xC8;
    f.data         = bytes;
    return f;
}

// genOnOff attr 0x0000 bool, value 0x01 (on).
constexpr std::uint8_t kOnFrame[] = {
    0x18, 0x01, 0x0A,           // ZCL header
    0x00, 0x00, 0x10, 0x01,      // attr 0x0000, type 0x10 bool, value on
};

// genOnOff attr 0x0000 bool, value 0x00 (off).
constexpr std::uint8_t kOffFrame[] = {
    0x18, 0x02, 0x0A,
    0x00, 0x00, 0x10, 0x00,
};

// genPowerCfg: two records — attr 0x0020 (voltage, u8=29), attr 0x0021
// (battery %, u8=168).
constexpr std::uint8_t kBatteryFrame[] = {
    0x18, 0x03, 0x0A,
    0x20, 0x00, 0x20, 0x1D,      // attr 0x0020 type 0x20 u8 = 29
    0x21, 0x00, 0x20, 0xA8,      // attr 0x0021 type 0x20 u8 = 168
};

// msOccupancySensing attr 0x0000 bitmap8=0x01.
constexpr std::uint8_t kOccupancyFrame[] = {
    0x18, 0x04, 0x0A,
    0x00, 0x00, 0x18, 0x01,
};

}  // namespace

// ── fz_on_off ───────────────────────────────────────────────────────

static void test_on_off_decodes_on() {
    auto raw = build_frame(0x0006, kOnFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "genOnOff";

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::fz_on_off(msg, generic::kFzOnOff, def, ctx, out));

    const Value* state = out.find("state");
    assert(state && state->type == ValueType::Bool && state->b == true);
}

static void test_on_off_decodes_off() {
    auto raw = build_frame(0x0006, kOffFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "genOnOff";

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::fz_on_off(msg, generic::kFzOnOff, def, ctx, out));

    const Value* state = out.find("state");
    assert(state && state->type == ValueType::Bool && state->b == false);
}

// ── fz_battery ──────────────────────────────────────────────────────

static void test_battery_emits_voltage_mv_and_percent() {
    auto raw = build_frame(0x0001, kBatteryFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "genPowerCfg";

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::fz_battery(msg, generic::kFzBattery, def, ctx, out));

    const Value* v = out.find("voltage");
    assert(v && v->type == ValueType::Uint && v->u == 2900);  // 29 raw * 100 (ZCL 100mV units -> mV)

    const Value* b = out.find("battery");
    assert(b && b->type == ValueType::Uint && b->u == 84);    // 168 raw / 2 (ZCL half-percent -> %)
}

// ── fz_ignore ───────────────────────────────────────────────────────

static void test_ignore_matches_but_emits_nothing() {
    auto raw = build_frame(0x0406, kOccupancyFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "msOccupancySensing";

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::fz_ignore(msg, generic::kFzIgnoreOccupancyReport,
                               def, ctx, out));
    assert(out.count == 0);
}

// ── fz_pm25 / fz_co (air-quality numerics) ──────────────────────────

// z2m `fz.pm25`: raw measuredValue, no scaling. A u16 report is passed
// through as Uint (µg/m³ direct).
static void test_pm25_decodes_raw_uint() {
    // pm25Measurement (0x042A) attr 0x0000 measuredValue = 42 (uint16).
    constexpr std::uint8_t kFrame[] = {
        0x18, 0x01, 0x0A, 0x00, 0x00, 0x21, 0x2A, 0x00,
    };
    auto raw = build_frame(0x042A, kFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::kFzPm25.fn.zcl_fn(msg, generic::kFzPm25, def, ctx, out));

    const Value* v = out.find("pm25");
    assert(v && v->type == ValueType::Uint && v->u == 42);  // raw, unscaled
}

// The ZCL pm25Measurement measuredValue is a `single` float; z2m still
// passes it through unscaled, so the Float type is preserved.
static void test_pm25_decodes_raw_float() {
    std::uint8_t frame[10] = { 0x18, 0x01, 0x0A, 0x00, 0x00, 0x39 };
    const float ug = 12.0f;
    std::memcpy(&frame[6], &ug, sizeof(ug));
    auto raw = build_frame(0x042A, frame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::kFzPm25.fn.zcl_fn(msg, generic::kFzPm25, def, ctx, out));

    const Value* v = out.find("pm25");
    assert(v && v->type == ValueType::Float && v->f == 12.0f);
}

// z2m CO numeric = m.numeric({cluster:"msCarbonMonoxide",
// scale:0.000001}) → measuredValue * 1e6 → ppm (same math as fz.co2).
// Emitted key is `co`.
static void test_co_decodes_ppm_from_float() {
    // msCarbonMonoxide (0x040C) attr 0x0000 = 0.001 (single float mole
    // fraction) → 0.001 * 1e6 = 1000 ppm.
    std::uint8_t frame[10] = { 0x18, 0x01, 0x0A, 0x00, 0x00, 0x39 };
    const float mole_fraction = 0.001f;
    std::memcpy(&frame[6], &mole_fraction, sizeof(mole_fraction));
    auto raw = build_frame(0x040C, frame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::kFzCO.fn.zcl_fn(msg, generic::kFzCO, def, ctx, out));

    const Value* v = out.find("co");
    assert(v && v->type == ValueType::Uint && v->u == 1000);
}

// Defensive path shared with fz_co2: firmware that already reports ppm
// as an integer passes through unscaled.
static void test_co_passthrough_uint_ppm() {
    // measuredValue = 350 (uint16, 0x015E LE) → 350 ppm unscaled.
    constexpr std::uint8_t kFrame[] = {
        0x18, 0x01, 0x0A, 0x00, 0x00, 0x21, 0x5E, 0x01,
    };
    auto raw = build_frame(0x040C, kFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));

    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::kFzCO.fn.zcl_fn(msg, generic::kFzCO, def, ctx, out));

    const Value* v = out.find("co");
    assert(v && v->type == ValueType::Uint && v->u == 350);
}

// ── Adapter integration: a generic on/off device with ONLY
// kFzOnOff in its from_zigbee list routes cleanly through dispatch
// without pulling in any lumi-specific code.
static void test_dispatch_generic_on_off_device() {
    // Compose a minimal PreparedDefinition in place. Lives on the stack
    // for the test — production definitions sit in rodata as usual.
    const FzConverter* const fz_list[] = { &generic::kFzOnOff };
    const char* const models[] = { "GENERIC_LIGHT" };

    PreparedDefinition def{};
    def.zigbee_models       = models;
    def.zigbee_models_count = 1;
    def.model               = "GENERIC_LIGHT";
    def.vendor              = "Generic";
    def.from_zigbee         = fz_list;
    def.from_zigbee_count   = 1;

    auto raw = build_frame(0x0006, kOnFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "genOnOff";

    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(msg, {}, def, raw, ctx);
    assert(result.any_matched);

    const Value* state = result.merged.find("state");
    assert(state && state->type == ValueType::Bool && state->b == true);
}

// ── Outbound encoders ───────────────────────────────────────────────
//
// Byte-exact parity against z2m's `toZigbee.on_off` / `light_brightness`
// / `light_colortemp`. TSN sits at offset [1] and is always 0 — the
// platform adapter patches it before TX so tests pin the full frame.

static void test_tz_on_off_on() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::StringRef; v.str = "ON";
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::tz_on_off("state", v, ::zhc::generic::kTzOnOff, def, ctx, buf, n));

    const std::uint8_t want[] = { 0x11, 0x00, 0x01 };
    assert(n == sizeof(want));
    assert(std::memcmp(buf, want, n) == 0);
}

static void test_tz_on_off_off_bool() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::Bool; v.b = false;
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::tz_on_off("state", v, ::zhc::generic::kTzOnOff, def, ctx, buf, n));

    const std::uint8_t want[] = { 0x11, 0x00, 0x00 };
    assert(n == sizeof(want));
    assert(std::memcmp(buf, want, n) == 0);
}

static void test_tz_on_off_toggle() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::StringRef; v.str = "TOGGLE";
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::tz_on_off("state", v, ::zhc::generic::kTzOnOff, def, ctx, buf, n));

    const std::uint8_t want[] = { 0x11, 0x00, 0x02 };
    assert(n == sizeof(want));
    assert(std::memcmp(buf, want, n) == 0);
}

static void test_tz_on_off_wrong_key_rejected() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::Bool; v.b = true;
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(!generic::tz_on_off("brightness", v, ::zhc::generic::kTzOnOff, def, ctx, buf, n));
    assert(n == 0);
}

static void test_tz_brightness_mid_level() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::Uint; v.u = 128;
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::tz_brightness("brightness", v, ::zhc::generic::kTzBrightness, def, ctx, buf, n));

    // moveToLevelWithOnOff (0x04) : level=128, transition=0, optionsMask / optionsOverride 0 (z2m)
    const std::uint8_t want[] = { 0x11, 0x00, 0x04, 0x80, 0x00, 0x00, 0x00, 0x00 };
    assert(n == sizeof(want));
    assert(std::memcmp(buf, want, n) == 0);
}

static void test_tz_brightness_out_of_range_rejected() {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::Uint; v.u = 300;
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(!generic::tz_brightness("brightness", v, ::zhc::generic::kTzBrightness, def, ctx, buf, n));
    assert(n == 0);
}

// The level tz_brightness sends for `v` (moveToLevelWithOnOff), or false.
static bool brightness_level(const Value& v, std::uint8_t& level) {
    std::uint8_t buf[8]{};
    std::size_t  n{};
    PreparedDefinition def{};
    RuntimeContext ctx{};
    if (!generic::tz_brightness("brightness", v, ::zhc::generic::kTzBrightness, def, ctx, buf, n)) {
        assert(n == 0);
        return false;
    }
    assert(n == 8 && buf[2] == 0x04 && buf[4] == 0x00 && buf[5] == 0x00 && buf[6] == 0x00 && buf[7] == 0x00);
    level = buf[3];
    return true;
}

// z2m tz.light_onoff_brightness: 0-254, and 255 ("backwards compatibility")
// goes out as 254; NaN, negative and anything above 255 are refused. A
// decimal — the hub sends any JSON decimal as a Float — rounds to the
// nearest level first, as the other raw level writers do.
static void test_tz_brightness_z2m_rule() {
    std::uint8_t level = 0;
    Value u{}; u.type = ValueType::Uint;
    u.u = 254; assert(brightness_level(u, level) && level == 254);
    u.u = 255; assert(brightness_level(u, level) && level == 254);
    u.u = 256; assert(!brightness_level(u, level));

    Value f{}; f.type = ValueType::Float;
    f.f = 127.6f; assert(brightness_level(f, level) && level == 128);
    f.f = 200.0f; assert(brightness_level(f, level) && level == 200);
    f.f = 254.7f; assert(brightness_level(f, level) && level == 254);   // 255 → 254
    f.f = 255.5f; assert(!brightness_level(f, level));                  // 256
    f.f = -0.4f;  assert(!brightness_level(f, level));
    f.f = std::numeric_limits<float>::quiet_NaN();
    assert(!brightness_level(f, level));
}

static void test_tz_color_temp_250_mireds() {
    std::uint8_t buf[16]{};
    std::size_t  n{};
    Value v{}; v.type = ValueType::Uint; v.u = 250;
    PreparedDefinition def{};
    RuntimeContext ctx{};
    assert(generic::tz_color_temp("color_temp", v, ::zhc::generic::kTzColorTemp, def, ctx, buf, n));

    // moveToColorTemp (0x0A) : colortemp=250 LE, transition=0 LE, optionsMask / optionsOverride 0
    const std::uint8_t want[] = { 0x11, 0x00, 0x0A, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00 };
    assert(n == sizeof(want));
    assert(std::memcmp(buf, want, n) == 0);
}

static void test_tz_color_temp_clamps_to_the_light() {
    static constexpr Expose kEx[] = {{"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
                                      ExposeCategory::State, 153, 370, 1}};
    PreparedDefinition def{}; def.exposes = kEx; def.exposes_count = 1;
    PreparedDefinition bare{};
    RuntimeContext ctx{};
    std::uint8_t buf[16]{}; std::size_t n{};
    auto mireds = [&]() { return static_cast<unsigned>(buf[3] | (buf[4] << 8)); };
    Value u{}; u.type = ValueType::Uint;
    u.u = 500; assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, def, ctx, buf, n) && mireds() == 370);
    u.u = 100; assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, def, ctx, buf, n) && mireds() == 153);
    u.u = 500; assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, bare, ctx, buf, n) && mireds() == 500);
    Value f{}; f.type = ValueType::Float; f.f = 250.4f;
    assert(generic::tz_color_temp("color_temp", f, generic::kTzColorTemp, bare, ctx, buf, n) && mireds() == 250);
    f.f = 250.6f; assert(generic::tz_color_temp("color_temp", f, generic::kTzColorTemp, bare, ctx, buf, n) && mireds() == 251);
    f.f = -1.0f; assert(!generic::tz_color_temp("color_temp", f, generic::kTzColorTemp, bare, ctx, buf, n));
    // a color_temp row with no bounds of its own (most definitions) does not clamp
    static constexpr Expose kNoBounds[] = {{"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0}};
    PreparedDefinition unbounded{}; unbounded.exposes = kNoBounds; unbounded.exposes_count = 1;
    u.u = 500; assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, unbounded, ctx, buf, n) && mireds() == 500);
}

// The mireds a write sends, which the hub also mirrors: rounded, clamped to the
// light's range, -1 when refused. A range outside 0..65535 is no range: its
// bounds are compared as signed and never wrapped into the u16 wire value.
static void test_color_temp_to_send() {
    using generic::color_temp_to_send;
    static constexpr Expose kEx[] = {{"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
                                      ExposeCategory::State, 153, 370, 1}};
    static constexpr Expose kNeg[] = {{"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
                                       ExposeCategory::State, -1, 500, 0}};
    static constexpr Expose kHuge[] = {{"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
                                        ExposeCategory::State, 70000, 80000, 0}};
    PreparedDefinition def{}; def.exposes = kEx; def.exposes_count = 1;
    PreparedDefinition neg{}; neg.exposes = kNeg; neg.exposes_count = 1;
    PreparedDefinition huge{}; huge.exposes = kHuge; huge.exposes_count = 1;
    PreparedDefinition bare{};
    // [-1, 500] used to send 500 for every write and [70000, 80000] sent 4464
    RuntimeContext ctx{};
    std::uint8_t buf[16]{}; std::size_t n{};
    auto mireds = [&]() { return static_cast<unsigned>(buf[3] | (buf[4] << 8)); };
    Value u{}; u.type = ValueType::Uint;
    u.u = 300;
    assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, neg, ctx, buf, n) && mireds() == 300);
    assert(generic::tz_color_temp("color_temp", u, generic::kTzColorTemp, huge, ctx, buf, n) && mireds() == 300);
    assert(color_temp_to_send(neg, u) == 300 && color_temp_to_send(huge, u) == 300);
    u.u = 500; assert(color_temp_to_send(def, u) == 370);
    u.u = 100; assert(color_temp_to_send(def, u) == 153);
    u.u = 250; assert(color_temp_to_send(def, u) == 250);
    u.u = 500; assert(color_temp_to_send(bare, u) == 500);
    u.u = 65535; assert(color_temp_to_send(bare, u) == 65535);
    u.u = 65536; assert(color_temp_to_send(bare, u) == -1);
    Value f{}; f.type = ValueType::Float;
    f.f = 250.5f; assert(color_temp_to_send(bare, f) == 251);
    f.f = 369.6f; assert(color_temp_to_send(def, f) == 370);
    f.f = -1.0f; assert(color_temp_to_send(bare, f) == -1);
    f.f = std::numeric_limits<float>::quiet_NaN(); assert(color_temp_to_send(bare, f) == -1);
    Value i{}; i.type = ValueType::Int; i.i = 300; assert(color_temp_to_send(bare, i) == -1);
}

static void test_tz_descriptor_cluster_ids() {
    assert(generic::kTzOnOff.cluster_id      == 0x0006);
    assert(generic::kTzBrightness.cluster_id == 0x0008);
    assert(generic::kTzColorTemp.cluster_id  == 0x0300);
    assert(std::strcmp(generic::kTzOnOff.key,      "state")      == 0);
    assert(std::strcmp(generic::kTzBrightness.key, "brightness") == 0);
    assert(std::strcmp(generic::kTzColorTemp.key,  "color_temp") == 0);
}

int main() {
    test_on_off_decodes_on();
    test_on_off_decodes_off();
    test_battery_emits_voltage_mv_and_percent();
    test_ignore_matches_but_emits_nothing();
    test_pm25_decodes_raw_uint();
    test_pm25_decodes_raw_float();
    test_co_decodes_ppm_from_float();
    test_co_passthrough_uint_ppm();
    test_dispatch_generic_on_off_device();

    test_tz_on_off_on();
    test_tz_on_off_off_bool();
    test_tz_on_off_toggle();
    test_tz_on_off_wrong_key_rejected();
    test_tz_brightness_mid_level();
    test_tz_brightness_out_of_range_rejected();
    test_tz_brightness_z2m_rule();
    test_tz_color_temp_250_mireds();
    test_tz_color_temp_clamps_to_the_light();
    test_color_temp_to_send();
    test_tz_descriptor_cluster_ids();
    return 0;
}
