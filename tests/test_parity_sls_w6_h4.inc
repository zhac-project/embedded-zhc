// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H4 (included by test_parity_sls_w6.cpp):
//   * Schneider EER53000 (EH-ZB-VACT): every setting goes into z2m's per-device queue (wiserVactQueue, keyed, a newer
//     entry replacing the older in its place) and is sent when the valve next reports hvacThermostat
//     (fzLocal.wiser_smart_thermostat -> wiserVactSendQueue), built from what z2m keeps on endpoint 11 at that moment;
//     the commands go from the hub's endpoint 11. Rows from z2m's own converters (w6h4_vact.js); the host's queue is
//     emulated here as zhac_adapter keeps it (zhac_wake::Deferred).
//   * the per-frame pause (Immax 07703L: 500 ms between its two datapoints, z2m utils.sleep);
//   * legacy.fz.tuya_cover's 3 s running reset (FzConverter::running_reset_s) on every legacy Tuya cover reader.

struct H4Step { const char* key; char type; const char* in; bool accepted; };
struct H4Case {
    const char* name;
    std::vector<H4Step> steps;
    char report;   // 'T' localTemp, 'S' occupiedHeatingSetpoint = value, 'Z' 0xE010 = value (no code), 0 none
    int value;
    std::vector<std::string> frames;   // "<src endpoint, 0 = default> <cluster> <whole ZCL frame, TSN 0>"
};
const H4Case kW6H4Vact[] = {
#include "test_parity_sls_w6_h4_rows.inc"
};

// z2m's endpoint attribute store (getClusterAttributeValue / saveClusterAttributeKeyValue): the hub's
// zhc::g_cluster_attr_store, here a list.
struct H4Kept { std::uint16_t idx; std::uint8_t ep; std::uint16_t cl; std::uint16_t attr; std::uint32_t v; };
std::vector<H4Kept> g_h4_kept;
bool h4_get(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t* v) {
    for (const H4Kept& k : g_h4_kept)
        if (k.idx == idx && k.ep == ep && k.cl == cl && k.attr == attr) { *v = k.v; return true; }
    return false;
}
void h4_save(std::uint16_t idx, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint32_t v) {
    for (H4Kept& k : g_h4_kept)
        if (k.idx == idx && k.ep == ep && k.cl == cl && k.attr == attr) { k.v = v; return; }
    g_h4_kept.push_back({idx, ep, cl, attr, v});
}

Value h4_value(char type, const char* in) {
    Value v{};
    switch (type) {
        case 'b': v.type = ValueType::Bool;  v.b = std::strcmp(in, "true") == 0; break;
        case 'u': v.type = ValueType::Uint;  v.u = std::strtoull(in, nullptr, 10); break;
        case 'i': v.type = ValueType::Int;   v.i = std::strtoll(in, nullptr, 10); break;
        case 'f': v.type = ValueType::Float; v.f = std::strtof(in, nullptr); break;
        default:  v.type = ValueType::StringRef; v.str = in; break;
    }
    return v;
}

std::string h4_hex(const std::uint8_t* b, std::size_t n) {
    std::string s;
    char h[3];
    for (std::size_t i = 0; i < n; ++i) { std::snprintf(h, sizeof h, "%02x", b[i]); s += h; }
    return s;
}

void w6h4_vact() {
    const PreparedDefinition* d = named("EER53000");
    if (!d) { check(false, "w6h4: EER53000 registered"); return; }
    const ClusterAttrStore saved = g_cluster_attr_store;
    g_cluster_attr_store = ClusterAttrStore{&h4_get, &h4_save, nullptr};
    int wrong = 0;
    for (const H4Case& c : kW6H4Vact) {
        g_h4_kept.clear();
        // The host's queue: queue key -> (key, value), in the order each queue key first came (a JS object's keys).
        struct Held { std::string qkey, key; Value v; };
        std::vector<Held> queue;
        std::string why;
        for (const H4Step& s : c.steps) {
            RuntimeContext& ctx = test_ctx();
            ctx.device_index = 0;
            const Value v = h4_value(s.type, s.in);
            std::uint8_t buf[64] = {};
            const TzDispatchResult r = dispatch_to_zigbee(*d, s.key, v, ctx, std::span<std::uint8_t>(buf, sizeof buf));
            // z2m: a refused set throws and queues nothing; an accepted one sends nothing now and keeps its state.
            const bool took = r.ok && r.frame_size == 0 && r.queue_key;
            if (took != s.accepted) why += std::string(" set ") + s.key + "=" + s.in + (took ? " taken" : " refused");
            if (!took) continue;
            bool replaced = false;
            for (Held& h : queue)
                if (h.qkey == r.queue_key) { h.key = s.key; h.v = v; replaced = true; }
            if (!replaced) queue.push_back({r.queue_key, s.key, v});
        }
        std::vector<std::string> got;
        if (c.report) {
            std::vector<std::uint8_t> f;
            if (c.report == 'T') f = report(0x0000, 0x29, {0x66, 0x08});
            if (c.report == 'S') f = report(0x0012, 0x29, {std::uint8_t(c.value), std::uint8_t(c.value >> 8)});
            if (c.report == 'Z') f = report(0xE010, 0x30, {std::uint8_t(c.value)});
            if (std::strstr(c.name, "read response")) {   // the same as a Read Attributes Response (0x01, status 0)
                f = {0x18, 0x01, 0x01, 0x12, 0x00, 0x00, 0x29, std::uint8_t(c.value), std::uint8_t(c.value >> 8)};
            }
            RuntimeContext& rctx = test_ctx();
            rctx.device_index = 0;
            const DispatchResult rep = dispatch_group(*d, 0x0201, 11, 0, f, rctx);
            if (!rep.flush_queue) why += " report did not flush";
            if (rep.flush_queue) {
                for (const Held& h : queue) {
                    RuntimeContext& ctx = test_ctx();
                    ctx.device_index = 0;
                    ctx.tz_flush = true;
                    std::uint8_t buf[64] = {};
                    const TzDispatchResult r = dispatch_to_zigbee(*d, h.key.c_str(), h.v, ctx, std::span<std::uint8_t>(buf, sizeof buf));
                    if (!r.ok || !r.frame_size) continue;   // z2m's queued send failed or sent nothing
                    if (r.queue_key) why += " flush queued again";
                    char head[16];
                    std::snprintf(head, sizeof head, "%u %04x ", r.src_endpoint, r.cluster_id);
                    got.push_back(head + h4_hex(buf, r.frame_size));
                }
            }
        }
        if (got != c.frames || !why.empty()) {
            if (wrong++ < 30) {
                std::printf("  w6h4 vact: %s:%s\n    got:", c.name, why.c_str());
                for (const auto& g : got) std::printf(" [%s]", g.c_str());
                std::printf("\n    z2m:");
                for (const auto& g : c.frames) std::printf(" [%s]", g.c_str());
                std::printf("\n");
            }
        }
    }
    std::printf("w6h4: %d of %zu EER53000 queue scenarios differ from z2m\n", wrong, std::size(kW6H4Vact));
    check(wrong == 0, "w6h4: EER53000 settings queue and go out from endpoint 11 as z2m's wiserVactQueue sends them");

    // Only the valve's own hvacThermostat report / read response sends the queue (z2m: wiser_smart_thermostat).
    RuntimeContext& c1 = test_ctx();
    const DispatchResult bat = dispatch_group(*d, 0x0001, 11, 0, report(0x0020, 0x20, {30}), c1);
    check(!bat.flush_queue, "w6h4: a genPowerCfg report does not send the EER53000 queue");
    const PreparedDefinition* rts = named("EER51000");
    RuntimeContext& c2 = test_ctx();
    check(rts && !dispatch_group(*rts, 0x0201, 11, 0, report(0x0000, 0x29, {0x66, 0x08}), c2).flush_queue,
          "w6h4: EER51000 (not EH-ZB-VACT) has no queue");
    // The report's setpoint is kept as z2m keeps it (herdsman saves every reported attribute), and published.
    g_h4_kept.clear();
    RuntimeContext& c3 = test_ctx();
    c3.device_index = 0;
    const DispatchResult sp = dispatch_group(*d, 0x0201, 11, 0, report(0x0012, 0x29, {0x34, 0x08}), c3);
    std::uint32_t kept = 0;
    check(h4_get(0, 11, 0x0201, 0x0012, &kept) && kept == 2100, "w6h4: a reported setpoint is kept for the queue (2100)");
    check(r_float(sp, "occupied_heating_setpoint", 21.0), "w6h4: EER53000 publishes occupied_heating_setpoint (z2m fz.thermostat)");
    // z2m publishes zone_mode, valve_calibration_status (+ calibrate_valve idle) from the valve's reports.
    RuntimeContext& c4 = test_ctx();
    const DispatchResult zm = dispatch_group(*d, 0x0201, 11, 0, report(0xE010, 0x30, {6}), c4);
    const Value* z = zm.merged.find("zone_mode");
    check(z && z->type == ValueType::StringRef && std::strcmp(z->str, "holiday") == 0, "w6h4: 0xE010 6 -> zone_mode holiday");
    RuntimeContext& c5 = test_ctx();
    const DispatchResult cs = dispatch_group(*d, 0x0201, 11, 0, report(0xE031, 0x30, {3}), c5);
    const Value* st = cs.merged.find("valve_calibration_status");
    const Value* cv = cs.merged.find("calibrate_valve");
    check(st && st->type == ValueType::StringRef && std::strcmp(st->str, "failed_e1") == 0 && cv &&
              cv->type == ValueType::StringRef && std::strcmp(cv->str, "idle") == 0,
          "w6h4: 0xE031 3 -> valve_calibration_status failed_e1, calibrate_valve idle");
    // z2m's exposes for the settings (climate flat, project rule).
    for (const char* k : {"occupied_heating_setpoint", "local_temperature_calibration", "keypad_lockout", "calibrate_valve",
                          "zone_mode", "open_window_detection"}) {
        const Expose* e = find_expose(*d, k);
        char what[96];
        std::snprintf(what, sizeof what, "w6h4: EER53000 exposes %s (state, set)", k);
        check(e && e->access == Access::StateSet, what);
    }
    for (const char* k : {"state", "current_heating_setpoint", "system_mode"}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6h4: EER53000 has no %s (z2m has none)", k);
        check(!find_expose(*d, k), what);
    }
    g_cluster_attr_store = saved;
}

// z2m's utils.sleep between two commands of one convertSet, where ZHAC ports both: the second frame's gap.
void w6h4_gap() {
    const PreparedDefinition* d = named("07703L");
    if (!d) { check(false, "w6h4: 07703L registered"); return; }
    RuntimeContext& ctx = test_ctx();
    for (const char* mode : {"heat", "auto"}) {
        const Encoded f0 = encode(*d, "system_mode", str(mode), ctx, 0);
        const Encoded f1 = encode(*d, "system_mode", str(mode), ctx, 1);
        char what[96];
        std::snprintf(what, sizeof what, "w6h4: 07703L system_mode %s: DP1 now, DP4 500 ms later (etop_thermostat_system_mode)", mode);
        check(f0.r.ok && f0.r.gap_ms == 0 && f0.r.frames_after == 1 && f1.r.ok && f1.r.gap_ms == 500, what);
    }
    const Encoded a0 = encode(*d, "away_mode", str("ON"), ctx, 0);
    const Encoded a1 = encode(*d, "away_mode", str("ON"), ctx, 1);
    check(a0.r.ok && a0.r.gap_ms == 0 && a1.r.ok && a1.r.gap_ms == 500,
          "w6h4: 07703L away_mode ON: DP1 now, DP4 500 ms later (etop_thermostat_away_mode)");
    const Encoded off = encode(*d, "system_mode", str("off"), ctx, 0);
    check(off.r.ok && off.r.gap_ms == 0 && off.r.frames_after == 0, "w6h4: 07703L system_mode off: one frame, no gap");
    // Only EER53000's converters send from endpoint 11, and only the Terncy WS01 led_feedback_mode converter from 110 (z2m srcEndpoint: 110; access round 2026-12-14).
    int src = 0, terncy = 0, other = 0;
    for (const PreparedDefinition* p : registries())
        for (std::size_t i = 0; i < p->to_zigbee_count; ++i) {
            const TzConverter* c = p->to_zigbee[i];
            if (!c || !c->src_endpoint) continue;
            if (c->src_endpoint == 11) ++src;
            else if (c->src_endpoint == 110 && c->key && std::strcmp(c->key, "led_feedback_mode") == 0) ++terncy;
            else ++other;
        }
    check(src == 5 && other == 0 && terncy > 0, "w6h4: five converters send from endpoint 11 (EER53000's), the Terncy led_feedback_mode ones from 110, no other");
}

// legacy.fz.tuya_cover: running false 3 s after the last running true; the hub's timer (device_shadow) does it.
void w6h4_running_reset() {
    int covers = 0, others = 0;
    for (const PreparedDefinition* p : registries()) {
        for (std::size_t i = 0; i < p->from_zigbee_count; ++i) {
            const FzConverter* f = p->from_zigbee[i];
            if (!f) continue;
            const bool legacy = f->family == FrameFamily::TuyaDp && f->fn.tuya_fn == &tuya::fz_legacy_tuya_cover;
            if (legacy && f->running_reset_s == 3) ++covers;
            else if (legacy || f->running_reset_s) ++others;
        }
    }
    std::printf("w6h4: %d legacy Tuya cover readers reset running after 3 s\n", covers);
    check(covers > 0 && others == 0, "w6h4: every legacy Tuya cover reader (and nothing else) resets running after 3 s");
    static_assert(sizeof(TzConverter) == (sizeof(void*) == 8 ? 48 : 24), "TzConverter grew");
    static_assert(sizeof(FzConverter) == (sizeof(void*) == 8 ? 48 : 28), "FzConverter grew");
}
