// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H2 — the second protected-header task (included by test_parity_sls_w6.cpp, after the W6-H rows):
//   H7 = z2m: every ZclWriteSpec writes what z2m v26.139.0 + herdsman 11.3.0 write for the same input (integer range,
//   fractions, numbers / words on enum keys, word case), per converter type; the safety devices one by one;
//   Danfoss Icon2's 30 held-back exposes; the W6-H review minors (STYRBAR action_group, action_group only where z2m's
//   converter adds it, Tuya switch_scene / datapoint retransmit filter, U86KCJ-ZP global frames); the Slacky R06
//   setpoint writer bounded as z2m's tz.thermostat_occupied_heating_setpoint.

struct H2Write {
    const char* model;
    int         nth;    // nth registered definition with that model
    int         conv;   // to_zigbee index
    const char* key;
    char        type;   // b u i f s
    const char* in;
    const char* want;   // hex from the attribute id on, "" = refused
};
const H2Write kW6H2Writes[] = {
#include "test_parity_sls_w6_h2_writes.inc"
};
const H2Write kW6H2Safety[] = {
#include "test_parity_sls_w6_h2_safety.inc"
};
const H2Write kW6H2Fix1[] = {
#include "test_parity_sls_w6_h2_fix1.inc"
};

// Task 32: a row names its definition by (model, nth registered definition with that model). Those model names became z2m's, which several
// definitions share, so these (model, nth) pairs no longer find the definition they were written for. Each is named here by a fingerprint
// it lists (find_definition returns that definition for it; checked against the registry before the rename). A generated name
// `<model id>_<manufacturer>` that no definition carries any more (TS0601__TZE200_2odrmqwq ...) is handled by named().
struct T32Selector { const char* model; int nth; const char* model_id; const char* mfr; };
const T32Selector kT32Selectors[] = {
    {"TS0601_cover", 1, "TS0601", "_TZE200_nogaemzt"},      // TS0601_cover_inv.cpp, now TS0601_cover_1
    {"TS0601_cover", 2, "TS0601", "_TZE200_cowvfni3"},      // TZE200_cover.cpp, now TS0601_cover_1
    {"TS0601_cover", 3, "TS0601", "_TZE200_eegnwoyw"},      // kDefTS0601_cover_2, now TS0601_cover_2
    {"TS0601_cover_1", 0, "TS0601", "_TZE204_wzre8hu2"},    // kDef_TS0601_cover_1_tilt: the first of 51 definitions with this name now
    {"TS0601_bqcqqjpb", 0, "TS0601", "_TZE200_bqcqqjpb"},
    {"TS0601_door2", 0, "TS0601", "_TZE200_3i3exuay"},
    {"TS0601_multi_outlet", 0, "TS0601", "_TZE200_fdtjuw7u"},
    {"TS0601_nueqqe6k", 0, "TS0601", "_TZE200_nueqqe6k"},
    {"TS0601_relay_power", 0, "TS0601", "_TZE200_fctwhugx"},
    {"TS0601_roller_shade", 0, "TS0601", "_TZE200_rddyvrci"},
    {"TS0601_zpzndjez", 0, "TS0601", "_TZE200_zpzndjez"},
};

const PreparedDefinition* nth_named(const char* model, int nth) {
    for (const T32Selector& t : kT32Selectors)
        if (t.nth == nth && std::strcmp(t.model, model) == 0) return resolve(t.model_id, t.mfr);
    int n = 0;
    for (const PreparedDefinition* d : registries())
        if (is(d, model) && n++ == nth) return d;
    return nth == 0 ? named(model) : nullptr;   // a generated name no definition carries any more
}

int g_w6_shadowed = 0;   // rows whose key an earlier keyed converter claims on the dispatch path

// Runs every row (the probed converter, then the hub's dispatch path); prints the first `show` misses; returns the
// number of misses.
int w6_h2_rows(const H2Write* rows, std::size_t n, const char* tag, int show) {
    int miss = 0;
    for (std::size_t k = 0; k < n; ++k) {
        const H2Write& w = rows[k];
        const PreparedDefinition* d = nth_named(w.model, w.nth);
        // The probed converter: to_zigbee[conv], or the next one where W6-H3 split a converter in two before it.
        auto is_key = [&](int q) {
            return d && q >= 0 && q < d->to_zigbee_count && d->to_zigbee[q] && d->to_zigbee[q]->key &&
                   std::strcmp(d->to_zigbee[q]->key, w.key) == 0;
        };
        // conv -1, or a list that gained converters ahead of it (W6-H3 fix 1 / fix 3): the key's first converter.
        // The dispatch check below covers the hub's real order either way.
        int c0 = is_key(w.conv) ? w.conv : -1;
        for (int q = 0; d && c0 < 0 && q < d->to_zigbee_count; ++q)
            if (is_key(q)) c0 = q;
        // No keyed converter: the first keyless one, which claims any key (W6-H3 fix 5: kTzCoverPosition covers).
        for (int q = 0; d && c0 < 0 && q < d->to_zigbee_count; ++q)
            if (d->to_zigbee[q] && !d->to_zigbee[q]->key) c0 = q;
        const TzConverter* t = c0 >= 0 ? d->to_zigbee[c0] : nullptr;
        if (!t) {
            if (miss++ < show) std::printf("  %s: %s #%d to_zigbee[%d] is not %s\n", tag, w.model, w.nth, w.conv, w.key);
            continue;
        }
        Value v{};
        switch (w.type) {
            case 'b': v.type = ValueType::Bool;  v.b = std::strcmp(w.in, "true") == 0; break;
            case 'u': v.type = ValueType::Uint;  v.u = std::strtoull(w.in, nullptr, 10); break;
            case 'i': v.type = ValueType::Int;   v.i = std::strtoll(w.in, nullptr, 10); break;
            case 'f': v.type = ValueType::Float; v.f = std::strtof(w.in, nullptr); break;
            default:  v.type = ValueType::StringRef; v.str = w.in; break;
        }
        std::uint8_t out[64] = {};
        std::size_t len = 0;
        RuntimeContext& ctx = test_ctx();
        bool ok = false;
        for (int q = c0; !ok && (q == c0 || is_key(q)); ++q) {   // dispatch falls through to the next converter of the key
            const TzConverter* tq = d->to_zigbee[q];
            len = 0;
            ok = tq->fn && tq->fn(w.key, v, *tq, *d, ctx, std::span<std::uint8_t>(out, sizeof out), len) && len;
        }
        std::string got;
        if (ok && len) {
            char h[3];
            for (std::size_t b = (out[0] & 0x04) ? 5 : 3; b < len; ++b) { std::snprintf(h, sizeof h, "%02x", out[b]); got += h; }
        }
        if (got != w.want) {
            if (miss++ < show)
                std::printf("  %s: %s %s %c:%s -> got \"%s\", z2m \"%s\"\n", tag, w.model, w.key, w.type, w.in, got.c_str(),
                            w.want);
        }
        // The hub's path (W6-H3 fix 1, I-5): dispatch_to_zigbee runs every converter that claims the key, wildcards
        // (key == nullptr) included, and the first that encodes wins. It must give the row's frame, or no frame where
        // z2m refuses. An earlier keyed converter of the same key that wins is z2m's order too (its first converter
        // with the key is used): counted as shadowed, not as a miss.
        std::uint8_t dout[64] = {};
        ctx.tz_frame = 0;
        ctx.tz_converter = nullptr;
        const TzDispatchResult r = dispatch_to_zigbee(*d, w.key, v, ctx, std::span<std::uint8_t>(dout, sizeof dout));
        int won = -1;
        for (int q = 0; r.ok && q < d->to_zigbee_count; ++q)
            if (d->to_zigbee[q] == ctx.tz_converter) won = q;
        if (r.ok && won >= 0 && won < c0 && d->to_zigbee[won]->key) { ++g_w6_shadowed; continue; }
        std::string dgot;
        if (r.ok && r.frame_size) {
            char h[3];
            for (std::size_t b = (dout[0] & 0x04) ? 5 : 3; b < r.frame_size; ++b) { std::snprintf(h, sizeof h, "%02x", dout[b]); dgot += h; }
        }
        if (dgot != w.want) {
            if (miss++ < show)
                std::printf("  %s via dispatch: %s %s %c:%s -> got \"%s\" (to_zigbee[%d]%s), z2m \"%s\"\n", tag, w.model,
                            w.key, w.type, w.in, dgot.c_str(), won, won >= 0 && !d->to_zigbee[won]->key ? " wildcard" : "",
                            w.want);
        }
    }
    return miss;
}

void w6_h2_writes() {
    const int m = w6_h2_rows(kW6H2Writes, sizeof(kW6H2Writes) / sizeof(kW6H2Writes[0]), "w6_h2 write", 25);
    std::printf("w6_h2: %d of %zu write rows differ from z2m\n", m, sizeof(kW6H2Writes) / sizeof(kW6H2Writes[0]));
    check(m == 0, "w6_h2: every ZclWriteSpec writes (or refuses) what z2m + herdsman do");
}

// Locks (auto_relock_time, sound volume, lock mode), sirens, alarms, gas thresholds, child / keypad locks: one block per
// registered device — a valid value goes out as z2m's frame, an invalid one is refused where z2m refuses it (or
// written as z2m writes it, e.g. m.binary's "anything but valueOn is OFF").
void w6_h2_safety() {
    const int m = w6_h2_rows(kW6H2Safety, sizeof(kW6H2Safety) / sizeof(kW6H2Safety[0]), "w6_h2 safety", 40);
    std::printf("w6_h2: %d of %zu safety rows differ from z2m\n", m, sizeof(kW6H2Safety) / sizeof(kW6H2Safety[0]));
    check(m == 0, "w6_h2: safety devices write / refuse exactly as z2m");
}

// Danfoss Icon2: running_state_N and icon2_pre_heat_status_N (z2m: 276 exposes). The guard moved to the hub's
// limit: its exposes JSON is at most 64 KiB (ZHAC_EXPOSES_JSON_MAX); a row costs about its texts + 160 bytes.
void w6_h2_icon2() {
    const PreparedDefinition* icon2 = named("Icon2");
    if (!icon2) { check(false, "w6_h2: Icon2 registered"); return; }
    check(icon2->exposes_count == 276, "w6_h2: Icon2 exposes 276 keys (z2m)");
    const Expose* rs = find_expose(*icon2, "running_state_1");
    const Expose* ph = find_expose(*icon2, "icon2_pre_heat_status_15");
    check(rs && rs->type == ExposeType::Enum && rs->access == Access::State && rs->enum_count == 2 &&
              std::strcmp(rs->enum_values[0], "idle") == 0 && std::strcmp(rs->enum_values[1], "heat") == 0,
          "w6_h2: Icon2 running_state_1 enum idle / heat (state)");
    check(ph && ph->type == ExposeType::Enum && ph->enum_count == 2 && std::strcmp(ph->enum_values[0], "disable") == 0 &&
              std::strcmp(ph->enum_values[1], "enable") == 0,
          "w6_h2: Icon2 icon2_pre_heat_status_15 enum disable / enable");
    std::size_t worst = 0;
    const char* worst_model = "";
    for (const PreparedDefinition* d : registries()) {
        std::size_t bytes = 2;
        for (std::size_t i = 0; d->exposes && i < d->exposes_count; ++i) {
            const Expose& e = d->exposes[i];
            bytes += 160 + (e.name ? std::strlen(e.name) : 0) + (e.description ? std::strlen(e.description) : 0);
            for (std::size_t j = 0; e.enum_values && j < e.enum_count; ++j)
                bytes += 3 + (e.enum_values[j] ? std::strlen(e.enum_values[j]) : 0);
        }
        if (bytes > worst) { worst = bytes; worst_model = d->model ? d->model : "?"; }
    }
    std::printf("w6_h2: largest exposes JSON estimate %zu B (%s)\n", worst, worst_model);
    check(worst <= 64u * 1024u, "w6_h2: no registered definition's exposes outgrow the hub's 64 KiB exposes JSON");
}

// W6-H review minors.
DispatchResult h2_tuya_onoff(const PreparedDefinition& d, std::uint16_t cluster, std::uint8_t tsn,
                             std::initializer_list<std::uint8_t> tail, RuntimeContext& ctx, std::uint16_t group = 0) {
    std::vector<std::uint8_t> f = {0x11, tsn};
    f.insert(f.end(), tail.begin(), tail.end());
    return dispatch_group(d, cluster, 1, group, f, ctx);
}
std::uint32_t g_h2_now = 0;
std::uint32_t h2_now() { return g_h2_now; }

void w6_h2_minors() {
    RuntimeContext& ctx = test_ctx();
    // M1 / M2: STYRBAR — z2m adds action_group from m.commandsOnOff (off) and m.commandsLevelCtrl (move / stop), not
    // from styrbarCommandOn or ikeaArrowClick / Hold / Release.
    const PreparedDefinition* sty = named("E2001/E2002/E2313");
    if (!sty) { check(false, "w6_h2: STYRBAR registered"); return; }
    check(!sty->disable_action_group, "w6_h2: STYRBAR has no disableActionGroup (z2m)");
    const DispatchResult off = h2_tuya_onoff(*sty, 0x0006, 1, {0x00}, ctx, 0x0102);
    const DispatchResult on = h2_tuya_onoff(*sty, 0x0006, 2, {0x01}, ctx, 0x0102);
    const DispatchResult mv = h2_tuya_onoff(*sty, 0x0008, 3, {0x01, 0x00, 0x53}, ctx, 0x0102);
    const DispatchResult arrow = h2_tuya_onoff(*sty, 0x0005, 4, {0x07, 0x00, 0x01, 0x0D, 0x00}, ctx, 0x0102);
    const Value* g1 = off.merged.find("action_group");
    const Value* g2 = mv.merged.find("action_group");
    check(off.merged.find("action") && g1 && g1->u == 0x0102 && mv.merged.find("action") && g2 && g2->u == 0x0102,
          "w6_h2: STYRBAR off / brightness_move to a group carry action_group");
    check(on.merged.find("action") && !on.merged.find("action_group"), "w6_h2: STYRBAR on (styrbarCommandOn): no action_group");
    check(arrow.merged.find("action") && !arrow.merged.find("action_group"),
          "w6_h2: STYRBAR arrow click (ikeaArrowClick): no action_group");
    // Tuya on_off_action / switch_scene sent to a group: no action_group (z2m's Tuya converters never add it).
    static const FzConverter* const kOnOffCvt[] = {&tuya::kFzTuyaOnOffAction};
    static const FzConverter* const kSceneCvt[] = {&tuya::kFzTuyaSwitchScene};
    PreparedDefinition tdef{};
    tdef.model = "h2-tuya"; tdef.vendor = "test";
    tdef.from_zigbee = kOnOffCvt; tdef.from_zigbee_count = 1;
    const DispatchResult ta = h2_tuya_onoff(tdef, 0x0006, 5, {0xFD, 0x00}, ctx, 0x0102);
    check(ta.merged.find("action") && !ta.merged.find("action_group"), "w6_h2: Tuya on_off_action to a group: no action_group");
    // M3: switch_scene drops a resent frame (same TSN within 10 s), as z2m's hasAlreadyProcessedMessage.
    static RuntimeStore<2> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    ctx.now_ms = h2_now;
    PreparedDefinition sdef{};
    sdef.model = "h2-scene"; sdef.vendor = "test";
    sdef.from_zigbee = kSceneCvt; sdef.from_zigbee_count = 1;
    g_h2_now = 50000;
    const DispatchResult s1 = h2_tuya_onoff(sdef, 0x0006, 9, {0xFD, 0x02}, ctx);
    g_h2_now = 51000;
    const DispatchResult s2 = h2_tuya_onoff(sdef, 0x0006, 9, {0xFD, 0x02}, ctx);
    g_h2_now = 61000;
    const DispatchResult s3 = h2_tuya_onoff(sdef, 0x0006, 9, {0xFD, 0x02}, ctx);
    check(s1.merged.find("action") && !s2.merged.find("action") && s3.merged.find("action"),
          "w6_h2: Tuya switch_scene — the same TSN 1 s later dropped, after 10 s new");
    // M4: every Tuya datapoint frame goes through z2m's filter once per frame (tuya.fz.datapoints): the same TSN
    // again within 10 s is dropped whatever its datapoints, unless meta.publishDuplicateTransaction.
    const PreparedDefinition* gpo = resolve("TS0601", "_TZE200_lq0ffndf");
    if (is(gpo, "MG-GPO02Z")) {
        store.reset(0);
        g_h2_now = 200000;
        const auto a = t7c3_tuya_dp(*gpo, 31, 20, {0x00, 0x00, 0x00, 0xFA}, ctx);
        g_h2_now = 201000;
        const auto b = t7c3_tuya_dp(*gpo, 31, 20, {0x00, 0x00, 0x01, 0xF4}, ctx);
        check(a.merged.find("energy") && !b.merged.find("energy"),
              "w6_h2: a Tuya datapoint frame with the TSN of one 1 s earlier is dropped (z2m datapoints filter)");
    } else {
        check(false, "w6_h2: MG-GPO02Z resolves");
    }
    for (const char* manu : {"_TZE200_dzuqwsyg", "_TZE204_mpbki2zm", "_TZE200_ha0vwoew"}) {
        const PreparedDefinition* d = resolve("TS0601", manu);
        char what[96];
        std::snprintf(what, sizeof what, "w6_h2: %s keeps duplicate transactions (z2m meta)", manu);
        check(d && d->publish_duplicate_transaction, what);
    }
    ctx.store = nullptr;
    ctx.store_get = nullptr;
    ctx.now_ms = nullptr;
}

// Fix round 1: C-1 the house rule on binary keys (1 / 0 / "1" / "0" / true / false = on / off, as HA, rules, the cloud
// and toggle send them), I-1 z2m's own lock / enable words, M-1 a numeric key beside a binary one, M-3 z2m's legacy
// system modes; I-2 a legacy-converter Tuya definition keeps a second report with the same TSN (z2m filters only in
// tuya.fz.datapoints).
void w6_h2_fix1() {
    const int m = w6_h2_rows(kW6H2Fix1, sizeof(kW6H2Fix1) / sizeof(kW6H2Fix1[0]), "w6_h2 fix1", 40);
    std::printf("w6_h2 fix1: %d of %zu explicit rows wrong\n", m, sizeof(kW6H2Fix1) / sizeof(kW6H2Fix1[0]));
    check(m == 0, "w6_h2 fix1: house rule on binary keys, z2m lock / enable words, M-1, M-3");
    RuntimeContext& ctx = test_ctx();
    static RuntimeStore<2> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    ctx.now_ms = h2_now;
    const PreparedDefinition* sas = nth_named("SEA801-Zigbee/SEA802-Zigbee", 0);
    if (is(sas, "SEA801-Zigbee/SEA802-Zigbee")) {
        g_h2_now = 300000;
        const auto a = t7c3_tuya_dp(*sas, 40, 102, {0x00, 0x00, 0x00, 0xD7}, ctx);
        g_h2_now = 301000;
        const auto b = t7c3_tuya_dp(*sas, 40, 103, {0x00, 0x00, 0x00, 0xC8}, ctx);
        check(a.merged.find("local_temperature") && b.merged.find("current_heating_setpoint"),
              "w6_h2 fix1: Saswell (legacy fz) publishes a second report with the same TSN 1 s later, as z2m");
    } else {
        check(false, "w6_h2 fix1: Saswell SEA801 resolves");
    }
    ctx.store = nullptr;
    ctx.store_get = nullptr;
    ctx.now_ms = nullptr;
}

// Slacky R06 occupied_heating_setpoint = z2m tz.thermostat_occupied_heating_setpoint: half-degree rounding
// (toFixed(1)), then herdsman's INT16 occupiedHeatingSetpoint (no min / max in herdsman) — so 50 °C goes out, 330 °C
// does not; the 5..45 is the expose's (the hub hands it to HA / the UIs).
void w6_h2_r06_setpoint() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* r06 = named("THERM_SLACKY_DIY_R06");
    if (!r06) { check(false, "w6_h2: R06 registered"); return; }
    const Encoded a = encode(*r06, "occupied_heating_setpoint", real(21.3f), ctx);
    const Encoded b = encode(*r06, "occupied_heating_setpoint", real(50.f), ctx);
    const Encoded c = encode(*r06, "occupied_heating_setpoint", real(330.f), ctx);
    const Encoded e = encode(*r06, "occupied_heating_setpoint", real(-300.f), ctx);
    auto tail = [](const Encoded& x) { return x.bytes.size() >= 2 ? (x.bytes[x.bytes.size() - 2] | (x.bytes.back() << 8)) : -1; };
    check(a.r.ok && tail(a) == 2150, "w6_h2: R06 setpoint 21.3 -> 21.5 °C (2150)");
    check(b.r.ok && tail(b) == 5000, "w6_h2: R06 setpoint 50 goes out as z2m (5000; only int16 bounds)");
    check(!c.r.ok, "w6_h2: R06 setpoint 330 refused (33000 > int16)");
    check(e.r.ok && static_cast<std::int16_t>(tail(e)) == -30000, "w6_h2: R06 setpoint -300 goes out as z2m (-30000)");
}
