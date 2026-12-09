// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// C9 (SLS parity round 2026-12-07): the reply path. A converter sends what z2m sends from its converters through
// ctx.configure_cmd with the manufacturer code, the direction, the default-response bit and, where herdsman
// answers a frame, that frame's TSN; on_event gets the Device Announce. Every expected frame below comes from
// z2m v26.139.0 / herdsman 11.3.0 code (cited per check), not from the implementation.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <map>
#include <span>
#include <string>
#include <vector>

#include "zhc/devices/ecosmart_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/decoder.hpp"
#include "test_ctx.hpp"

using namespace zhc;

namespace zhc::devices::salus_controls { extern const PreparedDefinition kDef_SQ610RFNH, kDef_SQ610NH; }
namespace zhc::devices::daewoo { extern const PreparedDefinition kDef_WKE502Z; }
namespace zhc::devices::sonoff { extern const PreparedDefinition kDef_SNZB_09P, kDef_SWV_ZF2; }
namespace zhc::devices::lumi { extern const PreparedDefinition kDef_FP400; }

namespace {
int g_fail = 0, g_pass = 0;
void check(bool ok, const char* what) {
    if (ok) { ++g_pass; return; }
    ++g_fail;
    std::printf("FAIL: %s\n", what);
}

using Bytes = std::vector<std::uint8_t>;
struct Sent { char kind; std::uint8_t ep; std::uint16_t cluster; std::uint8_t cmd; Bytes body; std::uint8_t flags;
              std::uint16_t manu; std::uint8_t tsn; };
std::vector<Sent> g_sent;
bool on_cmd(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p,
            std::uint8_t n, std::uint8_t flags, std::uint16_t manu, std::uint8_t tsn) {
    g_sent.push_back({'c', ep, cl, cmd, Bytes(p, p + n), flags, manu, tsn});
    return true;
}
bool on_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n,
             std::uint16_t manu) {
    g_sent.push_back({'r', ep, cl, 0, Bytes(ids, ids + 2 * n), 0, manu, 0});
    return true;
}
// The host's clock: 2026-07-01 10:00:00 UTC in Berlin (CEST) — Zigbee UTCTime 836215200.
constexpr std::uint32_t kNow = 836215200u, kLocal = kNow + 7200u;
bool clock(TimeAttrs& t) {
    t.time = kNow; t.time_zone = 3600; t.dst_start = 827542800u; t.dst_end = 846291599u; t.dst_shift = 3600;
    t.local_time = kLocal;
    return true;
}
// The host clock before SNTP: what the hub's bridge fills (2000-01-01, its zone applied), and false.
bool clock_unset(TimeAttrs& t) {
    t = TimeAttrs{};
    t.local_time = 7200;
    return false;
}
std::map<std::string, std::string> g_kept;
bool kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    auto it = g_kept.find(key);
    if (it == g_kept.end() || it->second.size() >= cap) return false;
    std::memcpy(out, it->second.c_str(), it->second.size() + 1);
    return true;
}
RuntimeStore<2> g_store;
RuntimeContext& ctx() {
    RuntimeContext& c = test_ctx();
    c.configure_cmd = on_cmd;
    c.configure_read = on_read;
    c.wall_clock = clock;
    c.state_text = kept;
    c.store = &g_store;
    c.store_get = &RuntimeStore<2>::get;
    c.device_index = 1;
    return c;
}
DispatchResult dispatch(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep, const Bytes& b) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 0xC8;
    raw.data = std::span<const std::uint8_t>(b.data(), b.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, def, raw, ctx());
}
struct Dp { std::uint8_t dp; std::uint8_t type; Bytes value; };
DispatchResult dispatch_dp(const PreparedDefinition& def, std::initializer_list<Dp> dps) {
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.type = MessageType::Command; msg.cluster = "manuSpecificTuya";
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1; msg.dst_endpoint = 1;
    static std::uint8_t tsn = 0;
    msg.transaction_sequence = ++tsn;   // a fresh TSN per frame: z2m drops a repeated one (W6-H2)
    InboundApsFrame raw{}; raw.cluster_id = 0xEF00; raw.src_endpoint = 1; raw.dst_endpoint = 1;
    std::vector<TuyaDpRecord> recs;
    for (const Dp& d : dps)
        recs.push_back(TuyaDpRecord{d.dp, d.type, std::span<const std::uint8_t>(d.value.data(), d.value.size())});
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs.data(), recs.size()), def, raw, ctx());
}
bool sent_is(const Sent& s, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, std::uint8_t flags,
             std::uint16_t manu, const Bytes& body) {
    return s.kind == 'c' && s.ep == ep && s.cluster == cl && s.cmd == cmd && s.flags == flags && s.manu == manu &&
           s.body == body;
}
void le32(Bytes& b, std::uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back(std::uint8_t(v >> (8 * i))); }

// ── Salus SQ610: iT600 syncResponse (salus_controls.ts salusExtend.it600Sync(0x20, 9)) ─────────────────────
// endpoint.commandResponse("manuSpecificSalusIt600", "syncResponse", {payload}): cluster 0xFC00 with Computime's
// code 0x1078, server to client, default response off (herdsman commandResponse), the next TSN; payload 15 bytes:
// [0] device number 0x20, [2..5] local seconds since 2000 LE, [6] 0x02, [7] 13, [9..12] 0xFF, [13] 0x31.
Bytes salus_payload() {
    Bytes p{0x20, 0x00};
    le32(p, kLocal);
    p.insert(p.end(), {0x02, 13, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x31, 0x00});
    return p;
}
constexpr std::uint8_t kS2C = kStepFlagServerToClient | kStepFlagDisableDefaultResponse;
void test_salus() {
    using zhc::devices::salus_controls::kDef_SQ610RFNH;
    using zhc::devices::salus_controls::kDef_SQ610NH;
    for (const PreparedDefinition* d : {&kDef_SQ610RFNH, &kDef_SQ610NH}) {
        // The thermostat's syncRequest (0x10), a command response (server to client) with the code.
        g_sent.clear();
        dispatch(*d, 0xFC00, 9, {0x1D, 0x78, 0x10, 0x31, 0x10, 0x20, 0x00});
        check(g_sent.size() == 1 && sent_is(g_sent[0], 9, 0xFC00, 0x81, kS2C, 0x1078, salus_payload()) &&
              !(g_sent[0].flags & kStepFlagReplyTsn), "SQ610 syncRequest answered with syncResponse");
        // onEvent deviceAnnounce: to endpoint 9.
        g_sent.clear();
        check(d->on_event != nullptr, "SQ610 has on_event");
        if (d->on_event) d->on_event(1, EventId::Announce, ctx());
        check(g_sent.size() == 1 && sent_is(g_sent[0], 9, 0xFC00, 0x81, kS2C, 0x1078, salus_payload()),
              "SQ610 announce sends syncResponse to endpoint 9");
        g_sent.clear();
        if (d->on_event) d->on_event(1, EventId::Checkin, ctx());
        check(g_sent.empty(), "SQ610 sends nothing on a checkin");
        // onEvent deviceInterview successful: the hub configures right after the interview.
        g_sent.clear();
        check(run_configure(*d, ctx()) && g_sent.size() == 1 &&
              sent_is(g_sent[0], 9, 0xFC00, 0x81, kS2C, 0x1078, salus_payload()),
              "SQ610 configure (after the interview) sends syncResponse");
        // Before SNTP (review C9 M1): no 2000-01-01 clock, from the decoder, on announce or after configure;
        // the thermostat asks again and gets the time once the hub has it.
        g_sent.clear();
        {
            InboundApsFrame raw{};
            const Bytes req{0x1D, 0x78, 0x10, 0x33, 0x10, 0x20, 0x00};
            raw.cluster_id = 0xFC00; raw.src_endpoint = 9; raw.dst_endpoint = 1;
            raw.data = std::span<const std::uint8_t>(req.data(), req.size());
            DecodedMessage msg{};
            decode_frame(raw, {}, msg);
            RuntimeContext& c = ctx();
            c.wall_clock = clock_unset;
            dispatch_from_zigbee(msg, {}, *d, raw, c);
            RuntimeContext& c2 = ctx();
            c2.wall_clock = clock_unset;
            if (d->on_event) d->on_event(1, EventId::Announce, c2);
            RuntimeContext& c3 = ctx();
            c3.wall_clock = clock_unset;
            check(run_configure(*d, c3) && g_sent.empty(),
                  "SQ610 sends no time while the hub clock is unset (configure still completes)");
        }
        // A status record still decodes, and sends nothing.
        g_sent.clear();
        Bytes rec{0x1D, 0x78, 0x10, 0x32, 0x31, 0x71};
        rec.resize(rec.size() + 49, 0);
        check(dispatch(*d, 0xFC00, 9, rec).any_matched && g_sent.empty(), "SQ610 record decodes, no reply");
    }
}

// ── DAEWOO WKE502Z (daewoo.ts) ───────────────────────────────────────────────────────────────────────────
// tuya.sendDataPointBool(endpoint 1, dp, v, "dataRequest", 1): manuSpecificTuya dataRequest (0x00), default
// response off, seq 1 as herdsman's UINT16 (LE: 01 00), dp, bool type 1, length 00 01, value.
Bytes dp_bool(std::uint8_t dp, bool v) { return {0x01, 0x00, dp, 0x01, 0x00, 0x01, std::uint8_t(v)}; }
void test_wke502z() {
    using zhc::devices::daewoo::kDef_WKE502Z;
    constexpr std::uint8_t kDdr = kStepFlagDisableDefaultResponse;
    // fzAck: arm_away (27) / arm_home (28) -> dp 23 = true, once per frame.
    g_sent.clear();
    check(dispatch_dp(kDef_WKE502Z, {{27, 0x04, {0}}}).any_matched && g_sent.size() == 1 &&
          sent_is(g_sent[0], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(23, true)), "WKE502Z arm_away ACK");
    g_sent.clear();
    dispatch_dp(kDef_WKE502Z, {{28, 0x04, {0}}, {27, 0x04, {0}}});
    check(g_sent.size() == 1 && sent_is(g_sent[0], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(23, true)),
          "WKE502Z one ACK per frame");
    g_sent.clear();
    dispatch_dp(kDef_WKE502Z, {{26, 0x04, {0}}, {29, 0x04, {0}}, {3, 0x02, {0, 0, 0, 80}}});
    check(g_sent.empty(), "WKE502Z no ACK for disarm / sos / battery");
    // onEvent deviceAnnounce: hub mode (101) again, then the volatile settings z2m has a state for
    // (104 / 105 / 106 / 107 / 110), each "ON" or true -> true. The hub keeps a Bool as "1" / "0".
    g_kept = {{"beep_sound_enabled", "1"}, {"quick_home_enabled", "0"}, {"quick_sos_enabled", "1"}};
    g_sent.clear();
    check(kDef_WKE502Z.on_event != nullptr, "WKE502Z has on_event");
    if (kDef_WKE502Z.on_event) kDef_WKE502Z.on_event(1, EventId::Announce, ctx());
    check(g_sent.size() == 4 && sent_is(g_sent[0], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(101, true)) &&
          sent_is(g_sent[1], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(104, true)) &&
          sent_is(g_sent[2], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(105, false)) &&
          sent_is(g_sent[3], 1, 0xEF00, 0x00, kDdr, 0, dp_bool(110, true)),
          "WKE502Z announce: hub mode + kept volatile settings");
    g_kept.clear();
    g_sent.clear();
    if (kDef_WKE502Z.on_event) kDef_WKE502Z.on_event(1, EventId::Checkin, ctx());
    check(g_sent.empty(), "WKE502Z sends nothing on a checkin");
    // configure: magic packet, then dp 101 with seq 1 (z2m passes 1).
    g_sent.clear();
    run_configure(kDef_WKE502Z, ctx());
    bool hub = false;
    for (const Sent& s : g_sent) hub |= sent_is(s, 1, 0xEF00, 0x00, 0, 0, dp_bool(101, true));
    check(hub, "WKE502Z configure hub mode with seq 1");
}

// ── SONOFF SWV-ZF2 genTime (sonoff.ts swvznGenTimeCompatResponse) ─────────────────────────────────────────
// endpoint.readResponse("genTime", the read's TSN, {time, timeZone, localTime, dstStart, dstEnd, dstShift}):
// profile-wide 0x01, server to client, default response off; records in that order, each attr / status 0 /
// type / value (UTC 0xE2, int32 0x2B, uint32 0x23), whatever attributes the device asked for.
void test_swv_gentime() {
    using zhc::devices::sonoff::kDef_SWV_ZF2;
    g_sent.clear();
    dispatch(kDef_SWV_ZF2, 0x000A, 1, {0x00, 0x42, 0x00, 0x00, 0x00, 0x07, 0x00});
    Bytes b{0x00, 0x00, 0x00, 0xE2};
    le32(b, kNow);
    b.insert(b.end(), {0x02, 0x00, 0x00, 0x2B}); le32(b, 3600);
    b.insert(b.end(), {0x07, 0x00, 0x00, 0x23}); le32(b, kLocal);
    b.insert(b.end(), {0x03, 0x00, 0x00, 0x23}); le32(b, 827542800u);
    b.insert(b.end(), {0x04, 0x00, 0x00, 0x23}); le32(b, 846291599u);
    b.insert(b.end(), {0x05, 0x00, 0x00, 0x2B}); le32(b, 3600);
    constexpr std::uint8_t kFlags =
        kStepFlagProfileWide | kStepFlagServerToClient | kStepFlagDisableDefaultResponse | kStepFlagReplyTsn;
    check(g_sent.size() == 1 && sent_is(g_sent[0], 1, 0x000A, 0x01, kFlags, 0, b) && g_sent[0].tsn == 0x42,
          "SWV-ZF2 genTime read answered as z2m (six attributes, the read's TSN)");
    g_sent.clear();
    {
        const Bytes rd{0x00, 0x43, 0x00, 0x00, 0x00};
        InboundApsFrame raw{};
        raw.cluster_id = 0x000A; raw.src_endpoint = 1; raw.dst_endpoint = 1;
        raw.data = std::span<const std::uint8_t>(rd.data(), rd.size());
        DecodedMessage msg{};
        decode_frame(raw, {}, msg);
        RuntimeContext& c = ctx();
        c.wall_clock = clock_unset;
        dispatch_from_zigbee(msg, {}, kDef_SWV_ZF2, raw, c);
    }
    check(g_sent.empty(), "SWV-ZF2 sends no time while the hub clock is unset (review C9 I1)");
    check(answers_read(kDef_SWV_ZF2, 0x000A) && !answers_read(kDef_SWV_ZF2, 0x0006) &&
          !answers_read(zhc::devices::sonoff::kDef_SNZB_09P, 0x000A), "answers_read names SWV-ZF2's genTime only");
}

// ── SONOFF SNZB-09P (sonoff.ts powerSupplyModeWithChangeBatteryState) ─────────────────────────────────────
// power_supply_mode "external" -> msg.endpoint.read("genPowerCfg", ["batteryPercentageRemaining"]).
void test_snzb09p() {
    using zhc::devices::sonoff::kDef_SNZB_09P;
    g_sent.clear();
    dispatch(kDef_SNZB_09P, 0xFC11, 1, {0x18, 0x01, 0x0A, 0x24, 0x00, 0x30, 0x01});
    check(g_sent.size() == 1 && g_sent[0].kind == 'r' && g_sent[0].ep == 1 && g_sent[0].cluster == 0x0001 &&
          g_sent[0].body == Bytes({0x21, 0x00}) && g_sent[0].manu == 0, "SNZB-09P external power reads the battery");
    g_sent.clear();
    dispatch(kDef_SNZB_09P, 0xFC11, 1, {0x18, 0x01, 0x0A, 0x24, 0x00, 0x30, 0x00});
    check(g_sent.empty(), "SNZB-09P battery power reads nothing");
}

// ── Aqara FP400 native_zone (lumi.ts fp400NativeZones) ────────────────────────────────────────────────────
// updateZone (0x06) first; a reply with status != 0 -> appendZone (0x04) with the same zone, the manufacturer
// code 0x115F, default response off (a command with a response).
void test_fp400() {
    using zhc::devices::lumi::kDef_FP400;
    const std::string hex = "ff" + std::string(78, '0');
    const std::string zone = std::string("{\"zone_id\":2,\"mask_hex\":\"") + hex + "\",\"enabled\":false}";
    Value v{}; v.type = ValueType::StringRef; v.str = zone.c_str();
    std::uint8_t buf[96] = {};
    TzDispatchResult r = dispatch_to_zigbee(kDef_FP400, "native_zone", v, ctx(), std::span<std::uint8_t>(buf, sizeof buf));
    Bytes body{0x04, 0x00, 0x20, 0x02, 0x30, 0x00, 0x41, 40, 0xFF};
    body.resize(body.size() + 39, 0);
    body.insert(body.end(), {0x10, 0x00});
    check(r.ok && r.frame_size == 5 + body.size() && buf[0] == 0x15 && buf[4] == 0x06 &&
          Bytes(buf + 5, buf + r.frame_size) == body, "FP400 native_zone tries updateZone first");
    g_sent.clear();
    dispatch(kDef_FP400, 0xFC0A, 1, {0x1D, 0x5F, 0x11, 0x01, 0x07, 0x8B});   // updateZoneResponse NOT_FOUND
    check(g_sent.size() == 1 && sent_is(g_sent[0], 1, 0xFC0A, 0x04, kStepFlagDisableDefaultResponse, 0x115F, body),
          "FP400 refused update -> appendZone with the code");
    g_sent.clear();
    dispatch(kDef_FP400, 0xFC0A, 1, {0x1D, 0x5F, 0x11, 0x02, 0x05, 0x00});   // appendZoneResponse SUCCESS
    check(g_sent.size() == 1 && g_sent[0].kind == 'r' && g_sent[0].cluster == 0xFC0A && g_sent[0].manu == 0x115F,
          "FP400 zone list read after the append");
    g_sent.clear();
    dispatch(kDef_FP400, 0xFC0A, 1, {0x1D, 0x5F, 0x11, 0x03, 0x05, 0x8A});   // a second refusal: no loop
    check(g_sent.empty(), "FP400 refused append sends nothing more");
}

// ── Cmd configure step: the manufacturer code reaches the hook ────────────────────────────────────────────
void test_cmd_step_manu() {
    static constexpr std::uint8_t kBody[] = {0x01};
    static constexpr ConfigStep kSteps[] = {
        {ConfigStepOp::Cmd, 2, 0xFC00, 0x42, kStepFlagServerToClient, kBody, 1, 0, 0x1078}};
    PreparedDefinition d{};
    d.config_steps = kSteps;
    d.config_steps_count = 1;
    g_sent.clear();
    check(run_configure(d, ctx()) && g_sent.size() == 1 &&
          sent_is(g_sent[0], 2, 0xFC00, 0x42, kStepFlagServerToClient, 0x1078, {0x01}),
          "Cmd step passes the manufacturer code and the direction");
}

// ── EcoSmart NUL-led model ids (ecosmart.ts) ──────────────────────────────────────────────────────────────
// z2m's fifteen ids in the hub's form (control -> '?', U+FFFD -> '~'), each resolving to its model.
void test_ecosmart() {
    const std::string t(24, '?');
    const std::pair<std::string, const char*> ids[] = {
        {"??????^I" + t, "D1531"}, {"????^~~&" + t, "D1531"}, {"????? ~P" + t, "D1532"},
        {"????T??Z" + t, "D1533"}, {"??????]~" + t, "D1533"}, {"????\"~T?" + t, "D1533"}, {"??????^~" + t, "D1533"},
        {"?????~\"~" + t, "D1533"}, {"????~ ~P" + t, "D1533"}, {"??????^?" + t, "D1533"},
        {"????~V??" + t, "D1523"}, {"????~~\"~" + t, "D1523"}, {"????~?\"~" + t, "D1523"}, {"????r ~P" + t, "D1523"},
        {"????b ~P" + t, "D1523"}};
    std::span<const PreparedDefinition* const> reg(zhc::devices::ecosmart::kEcosmartRegistry,
                                                   zhc::devices::ecosmart::kEcosmartRegistryCount);
    for (const auto& [id, model] : ids) {
        const PreparedDefinition* d = find_definition(id.c_str(), nullptr, reg);
        char what[64];
        std::snprintf(what, sizeof what, "EcoSmart id resolves to %s", model);
        check(d && std::strcmp(d->model, model) == 0 && std::strcmp(d->vendor, "EcoSmart") == 0, what);
    }
    int count = 0;
    for (const PreparedDefinition* d : reg)
        count += std::strcmp(d->model, "D1531") == 0 || std::strcmp(d->model, "D1532") == 0 ||
                 std::strcmp(d->model, "D1533") == 0 || std::strcmp(d->model, "D1523") == 0;
    check(count == 4, "one EcoSmart definition per model (generated stubs gone)");
}
}  // namespace

int main() {
    test_salus();
    test_wke502z();
    test_swv_gentime();
    test_snzb09p();
    test_fp400();
    test_cmd_step_manu();
    test_ecosmart();
    std::printf("reply path: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
