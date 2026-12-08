// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// SLS-driven z2m parity round (2026-12-07), task C6: a converter learns which channel a write named.
// The hub's send path (zhac-components zhc_adapter route_write) cuts `<key>_<label>` to `<key>`, sends to
// the label's endpoint and tells the converters that endpoint (RuntimeContext::tz_endpoint); `send()`
// below does the same. Expected bytes come from z2m v26.139.0:
//   * niko.ts local.tz.switch_led_state / switch_led_sync_mode (552-721X2, meta.endpoint_name l1 / l2):
//     ledState 0x0105 BITMAP8 (l1 bit 0, l2 bit 1) and ledSyncMode 0x0107 BITMAP32 (l1 bits 0-3, l2 bits
//     4-7) carry both channels; the written channel's value merged with the other channel's from
//     meta.state (the hub's: ctx.state_text), a channel the state lacks taking the written value.
//   * Hue Dymera (philips.ts 046677585235, two colour lights on 11 / 12): each light's colour is its own
//     (z2m keeps color_<endpoint> per endpoint, syncColorState), so a one-axis write or report is
//     completed from that light's last colour, never the other light's.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "test_ctx.hpp"

namespace zhc::devices::niko {
extern const PreparedDefinition kDef_D552_721X1;
extern const PreparedDefinition kDef_D552_721X2;
}
namespace zhc::devices::philips { extern const PreparedDefinition kDef_D046677585235; }

using namespace zhc;
namespace {
int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}

// The device's state as the hub keeps it (device_shadow through ctx.state_text): a published Bool comes back
// "1" / "0", an enum as its text.
struct Kept { const char* key; const char* text; };
std::vector<Kept> g_state;
bool state_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const Kept& k : g_state)
        if (std::strcmp(k.key, key) == 0 && std::strlen(k.text) < cap) { std::strcpy(out, k.text); return true; }
    return false;
}

RuntimeStore<1> g_store{};
RuntimeContext& ctx() {
    RuntimeContext& c = test_ctx();
    c.store = &g_store; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
    c.state_text = &state_text;
    return c;
}

// One write as the hub sends it: a whole endpoint_map label suffix goes to its endpoint as the bare key, any
// other key to the default endpoint; the converters see that endpoint.
struct Sent { bool ok = false; std::uint8_t tz_endpoint = 0; std::uint16_t cluster = 0; std::vector<std::uint8_t> frame; };
Sent send(const PreparedDefinition& def, const char* key, const Value& v) {
    std::string_view k(key);
    RuntimeContext& c = ctx();
    c.tz_endpoint = def.default_endpoint;
    for (std::size_t i = 0; i < def.endpoint_map_count; ++i) {
        const std::string_view l(def.endpoint_map[i].label);
        if (k.size() > l.size() + 1 && k.ends_with(l) && k[k.size() - l.size() - 1] == '_') {
            k.remove_suffix(l.size() + 1);
            c.tz_endpoint = def.endpoint_map[i].endpoint;
            break;
        }
    }
    std::uint8_t buf[64] = {};
    Sent s{};
    const TzDispatchResult r = dispatch_to_zigbee(def, k, v, c, std::span<std::uint8_t>(buf, sizeof(buf)));
    s.ok = r.ok; s.tz_endpoint = c.tz_endpoint; s.cluster = r.cluster_id;
    if (r.ok) s.frame.assign(buf, buf + r.frame_size);
    return s;
}
Value flag(bool b)       { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
Value str(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value axis(float f)      { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// A manufacturer-specific writeAttributes frame [fc 0x5F 0x12 tsn 0x02 attr lo hi type value…] of `len` value
// bytes on 0xFC00 (z2m's manuSpecificNikoConfig, manufacturerCode NIKO_NV 0x125F).
bool niko_write(const Sent& s, std::uint16_t attr, std::uint8_t type, std::uint32_t v, std::size_t len) {
    if (!s.ok || s.cluster != 0xFC00 || s.frame.size() != 8 + len) return false;
    if ((s.frame[0] & 0x04) == 0 || s.frame[1] != 0x5F || s.frame[2] != 0x12 || s.frame[4] != 0x02) return false;
    std::uint32_t got = 0;
    for (std::size_t i = 0; i < len; ++i) got |= std::uint32_t(s.frame[8 + i]) << (8 * i);
    return s.frame[5] == (attr & 0xFF) && s.frame[6] == (attr >> 8) && s.frame[7] == type && got == v;
}
// lightingColorCtrl moveToColor [fc tsn 0x07 x lo hi y lo hi transition lo hi].
bool move_to_color(const Sent& s, std::uint16_t x, std::uint16_t y) {
    return s.ok && s.cluster == 0x0300 && s.frame.size() == 11 && s.frame[2] == 0x07 &&
           (s.frame[3] | s.frame[4] << 8) == x && (s.frame[5] | s.frame[6] << 8) == y;
}

const Expose* find_expose(const PreparedDefinition& d, const char* name) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (std::strcmp(d.exposes[i].name, name) == 0) return &d.exposes[i];
    return nullptr;
}

// One inbound ZCL frame (`bytes` from the frame control on) on `cluster` from `ep`.
DispatchResult inbound(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep,
                       const std::vector<std::uint8_t>& bytes) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(bytes.data(), bytes.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) return {};
    return dispatch_from_zigbee(msg, {}, def, raw, ctx());
}
// A lightingColorCtrl attribute report from `ep`: `attrs` = attribute records (currentX 0x0003 / currentY 0x0004,
// u16 0x21, little-endian).
DispatchResult report(const PreparedDefinition& def, std::uint8_t ep, std::initializer_list<std::uint8_t> attrs) {
    std::vector<std::uint8_t> bytes{0x18, 0x01, 0x0A};
    bytes.insert(bytes.end(), attrs);
    return inbound(def, 0x0300, ep, bytes);
}
bool r_str(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}

void niko_led_state() {
    std::printf("552-721X2 led_state_lN\n");
    const PreparedDefinition& niko = devices::niko::kDef_D552_721X2;
    for (const char* k : {"led_state_l1", "led_state_l2", "led_sync_mode_l1", "led_sync_mode_l2"}) {
        const Expose* e = find_expose(niko, k);
        if (!e || e->access != Access::StateSet) { std::printf("  %s\n", k); check(false, "552-721X2 LED key writable"); }
    }
    // l1 ON, l2 OFF known: writing l2 ON sends 0b11, l1 OFF sends 0b00 (the other channel kept).
    g_state = {{"led_state_l1", "1"}, {"led_state_l2", "0"}};
    const Sent a = send(niko, "led_state_l2", flag(true));
    check(a.tz_endpoint == 2 && niko_write(a, 0x0105, 0x18, 0x03, 1), "led_state_l2 ON keeps l1 ON → 0x03");
    check(niko_write(send(niko, "led_state_l1", flag(false)), 0x0105, 0x18, 0x00, 1), "led_state_l1 OFF keeps l2 OFF → 0x00");
    // z2m's own values "ON" / "OFF", and a state kept as text.
    g_state = {{"led_state_l1", "ON"}, {"led_state_l2", "ON"}};
    check(niko_write(send(niko, "led_state_l2", str("OFF")), 0x0105, 0x18, 0x01, 1), "led_state_l2 \"OFF\" keeps l1 → 0x01");
    // Nothing known of the other channel: it takes the written value (z2m's lookup fallback).
    g_state = {};
    check(niko_write(send(niko, "led_state_l2", flag(true)), 0x0105, 0x18, 0x03, 1), "led_state_l2 ON, l1 unknown → 0x03");
    check(niko_write(send(niko, "led_state_l1", flag(false)), 0x0105, 0x18, 0x00, 1), "led_state_l1 OFF, l2 unknown → 0x00");
    // A value z2m's map lacks is refused (z2m throws).
    check(!send(niko, "led_state_l1", str("BLINK")).ok, "led_state_l1 BLINK refused");
}

void niko_led_sync_mode() {
    std::printf("552-721X2 led_sync_mode_lN\n");
    const PreparedDefinition& niko = devices::niko::kDef_D552_721X2;
    g_state = {{"led_sync_mode_l1", "On"}, {"led_sync_mode_l2", "Inverted"}};
    const Sent a = send(niko, "led_sync_mode_l1", str("Off"));
    check(a.tz_endpoint == 1 && niko_write(a, 0x0107, 0x1B, 0x20, 4), "led_sync_mode_l1 Off keeps l2 Inverted → 0x20");
    g_state = {{"led_sync_mode_l1", "On"}, {"led_sync_mode_l2", "Off"}};
    check(niko_write(send(niko, "led_sync_mode_l2", str("On")), 0x0107, 0x1B, 0x11, 4), "led_sync_mode_l2 On keeps l1 On → 0x11");
    g_state = {};
    check(niko_write(send(niko, "led_sync_mode_l2", str("Inverted")), 0x0107, 0x1B, 0x22, 4),
          "led_sync_mode_l2 Inverted, l1 unknown → 0x22");
    check(!send(niko, "led_sync_mode_l2", str("Blink")).ok, "led_sync_mode Blink refused");
}

void niko_no_channel() {
    std::printf("552-721X2 write without a channel\n");
    // z2m without meta.endpoint_name writes the value itself.
    const PreparedDefinition& niko = devices::niko::kDef_D552_721X2;
    g_state = {{"led_state_l2", "1"}, {"led_sync_mode_l2", "On"}};
    RuntimeContext& c = ctx();
    std::uint8_t buf[64] = {};
    TzDispatchResult r = dispatch_to_zigbee(niko, "led_state", flag(true), c, std::span<std::uint8_t>(buf, sizeof(buf)));
    Sent s{r.ok, 0, r.cluster_id, std::vector<std::uint8_t>(buf, buf + r.frame_size)};
    check(niko_write(s, 0x0105, 0x18, 0x01, 1), "led_state ON, no channel → 0x01");
    r = dispatch_to_zigbee(niko, "led_sync_mode", str("Inverted"), c, std::span<std::uint8_t>(buf, sizeof(buf)));
    s = Sent{r.ok, 0, r.cluster_id, std::vector<std::uint8_t>(buf, buf + r.frame_size)};
    check(niko_write(s, 0x0107, 0x1B, 0x02, 4), "led_sync_mode Inverted, no channel → 0x02");
}

// z2m configure (niko.ts 552-721X1 :541-555, 552-721X2 :585-609), after the genOnOff binds / reports: every read and
// write on the endpoint and in the order z2m sends them, manufacturer code NIKO_NV.
struct Step { ConfigStepOp op; std::uint8_t ep; std::uint16_t cluster; std::initializer_list<std::uint16_t> attrs; };
bool steps_are(const PreparedDefinition& d, std::initializer_list<Step> want) {
    if (d.config_steps_count != want.size()) return false;
    std::size_t i = 0;
    for (const Step& w : want) {
        const ConfigStep& s = d.config_steps[i++];
        if (s.op != w.op || s.endpoint != w.ep || s.cluster_id != w.cluster || s.manu_code != 0x125F) return false;
        if (w.op == ConfigStepOp::Write) {
            if (s.attr_id != *w.attrs.begin()) return false;
            continue;
        }
        if (s.payload_len != 2 * w.attrs.size()) return false;
        std::size_t k = 0;
        for (std::uint16_t a : w.attrs) {
            if ((s.payload[k] | s.payload[k + 1] << 8) != a) return false;
            k += 2;
        }
    }
    return true;
}
// switchActionReporting written as BITMAP8 `v`.
bool action_reporting_write(const PreparedDefinition& d, std::uint8_t v) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op == ConfigStepOp::Write)
            return s.attr_type == 0x18 && s.payload_len == 1 && s.payload[0] == v;
    }
    return false;
}

void niko_configure_reads() {
    std::printf("552-721X1 / 552-721X2 configure reads\n");
    using Op = ConfigStepOp;
    const PreparedDefinition& x2 = devices::niko::kDef_D552_721X2;
    check(steps_are(x2, {{Op::Read, 1, 0xFC00, {0x0000, 0x0104, 0x0105, 0x0100}}, {Op::Write, 1, 0xFC01, {0x0001}},
                         {Op::Read, 1, 0xFC01, {0x0001}}, {Op::Read, 1, 0xFC00, {0x0107}}, {Op::Read, 2, 0xFC00, {0x0107}},
                         {Op::Read, 1, 0xFC00, {0x0105}}, {Op::Read, 2, 0xFC00, {0x0105}}}) &&
              action_reporting_write(x2, 17),
          "552-721X2 configure = z2m's reads around the switchActionReporting 17 write");
    const PreparedDefinition& x1 = devices::niko::kDef_D552_721X1;
    check(steps_are(x1, {{Op::Read, 1, 0xFC00, {0x0000, 0x0104, 0x0105, 0x0100}}, {Op::Write, 1, 0xFC01, {0x0001}},
                         {Op::Read, 1, 0xFC01, {0x0001}}, {Op::Read, 1, 0xFC00, {0x0107}}, {Op::Read, 1, 0xFC00, {0x0105}}}) &&
              action_reporting_write(x1, 1),
          "552-721X1 configure = z2m's reads around the switchActionReporting 1 write");

    // The answers fill both channels from either endpoint: readAttributes response, ledState 0x01 (l1 ON, l2 OFF),
    // ledSyncMode 0x21 (l1 On, l2 Inverted); ep2's own read asks ledState alone.
    const std::vector<std::uint8_t> both{0x1C, 0x5F, 0x12, 0x01, 0x01, 0x05, 0x01, 0x00, 0x18, 0x01,
                                         0x07, 0x01, 0x00, 0x1B, 0x21, 0x00, 0x00, 0x00};
    const DispatchResult r1 = inbound(x2, 0xFC00, 1, both);
    const Value* s1 = r1.merged.find("led_state_l1");
    const Value* s2 = r1.merged.find("led_state_l2");
    const Value* m1 = r1.merged.find("led_sync_mode_l1");
    const Value* m2 = r1.merged.find("led_sync_mode_l2");
    check(s1 && s1->b && s2 && !s2->b && m1 && std::strcmp(m1->str, "On") == 0 && m2 &&
              std::strcmp(m2->str, "Inverted") == 0,
          "ep1 read response → both channels' LED state and sync mode");
    const DispatchResult r2 = inbound(x2, 0xFC00, 2, {0x1C, 0x5F, 0x12, 0x02, 0x01, 0x05, 0x01, 0x00, 0x18, 0x01});
    check(r2.merged.find("led_state_l1") && r2.merged.find("led_state_l2") && !r2.merged.find("led_state_l1_l2"),
          "ep2 read response → both channels, unsuffixed");
    // The hub keeps what was published (a Bool as "1" / "0"); the next write keeps the other channel's value.
    if (s1 && s2 && m1 && m2) {
        g_state = {{"led_state_l1", s1->b ? "1" : "0"}, {"led_state_l2", s2->b ? "1" : "0"},
                   {"led_sync_mode_l1", m1->str}, {"led_sync_mode_l2", m2->str}};
        check(niko_write(send(x2, "led_state_l2", flag(false)), 0x0105, 0x18, 0x01, 1),
              "after the read: led_state_l2 OFF keeps l1 ON → 0x01");
        check(niko_write(send(x2, "led_sync_mode_l1", str("Off")), 0x0107, 0x1B, 0x20, 4),
              "after the read: led_sync_mode_l1 Off keeps l2 Inverted → 0x20");
    }
}

void dymera_colour() {
    std::printf("046677585235 per-light colour\n");
    const PreparedDefinition& dym = devices::philips::kDef_D046677585235;
    g_store = RuntimeStore<1>{};
    g_state = {};
    // top (11) reports x 20000 y 30000, bottom (12) x 40000 y 10000.
    report(dym, 11, {0x03, 0x00, 0x21, 0x20, 0x4E, 0x04, 0x00, 0x21, 0x30, 0x75});
    report(dym, 12, {0x03, 0x00, 0x21, 0x40, 0x9C, 0x04, 0x00, 0x21, 0x10, 0x27});
    // A one-axis write is completed from that light's own colour.
    const Sent b = send(dym, "color_x_bottom", axis(0.5f));
    check(b.tz_endpoint == 12 && move_to_color(b, 32768, 10000), "color_x_bottom 0.5 → x 32768, bottom's y 10000");
    check(move_to_color(send(dym, "color_y_top", axis(0.25f)), 20000, 16384), "color_y_top 0.25 → top's x 20000, y 16384");
    // What was written is that light's colour from then on.
    check(move_to_color(send(dym, "color_y_bottom", axis(0.75f)), 32768, 49151), "color_y_bottom after color_x_bottom");
    check(move_to_color(send(dym, "color_x_top", axis(0.1f)), 6554, 16384), "color_x_top after color_y_top");
    // A bare key goes to the default endpoint, the top light.
    check(move_to_color(send(dym, "color_x", axis(0.5f)), 32768, 16384), "bare color_x → the top light's y");
    // A light nothing is known of is not completed from the other one.
    g_store = RuntimeStore<1>{};
    report(dym, 11, {0x03, 0x00, 0x21, 0x20, 0x4E, 0x04, 0x00, 0x21, 0x30, 0x75});
    check(move_to_color(send(dym, "color_x_bottom", axis(0.5f)), 32768, 0x8000), "bottom unknown: y centre, not the top's");
    // A one-axis report too (z2m syncColorState per endpoint): bottom's pair from its own last y.
    report(dym, 12, {0x04, 0x00, 0x21, 0x10, 0x27});
    const DispatchResult r = report(dym, 12, {0x03, 0x00, 0x21, 0x40, 0x9C});
    check(r_str(r, "color_xy_bottom", "0.6104,0.1526"), "bottom currentX alone → its own pair");
    const DispatchResult t = report(dym, 11, {0x03, 0x00, 0x21, 0x40, 0x9C});
    check(r_str(t, "color_xy_top", "0.6104,0.4578"), "top currentX alone → its own pair");
}
}  // namespace

int main() {
    niko_led_state();
    niko_led_sync_mode();
    niko_no_channel();
    niko_configure_reads();
    dymera_colour();
    if (g_failures) { std::printf("%d failed\n", g_failures); return 1; }
    std::printf("all channel-write checks passed\n");
    return 0;
}
