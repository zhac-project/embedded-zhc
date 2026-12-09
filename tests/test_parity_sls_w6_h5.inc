// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H5 — the readers of the legacy Tuya covers (included by test_parity_sls_w6.cpp after W6-H3): every registered
// definition whose z2m reader is legacy.fz.tuya_cover, resolved from z2m's fingerprints, gets z2m's own output
// (fzoracle.js) for DP1 / 2 / 3 / 5 / 7 / 105 / 101 and multi-datapoint messages: exactly z2m's keys and values.

struct H5Row { const char* zm; const char* mfr; const char* dps; const char* want; };
const H5Row kW6H5Rows[] = {
#include "test_parity_sls_w6_h5_rows.inc"
};

const H2Write kW6H5Writes[] = {
#include "test_parity_sls_w6_h5_writes.inc"
};

// Fix 1 (I2): every z2m legacy.fz.tuya_cover maker — fingerprints and the zigbeeModel-only ids of old _TYST11_
// modules — with z2m's own per-maker config: coverPositionInvert, coverStateOverride {open, stop, close}.
struct H5Maker { const char* zm; const char* mfr; const char* z2m_model; bool invert; std::uint8_t open, stop, close; };
const H5Maker kW6H5Makers[] = {
    {"TS0601", "_TZE200_swhwv3k3", "C10-3E-1.2", false, 0, 1, 2},
    {"bordckq", "", "ZSTY-SM-1CTZG-US-W", false, 0, 1, 2},
    {"TS0601", "_TZE200_sbordckq", "SM-1CTW-EU", false, 0, 1, 2},
    {"TS0601", "_TZE200_5zbp6j0u", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_nkoabg8w", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_xuzcvlku", "TS0601_cover_1", true, 0, 1, 2},
    {"TS0601", "_TZE200_4vobcgd3", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE284_4vobcgd3", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_nogaemzt", "TS0601_cover_1", true, 0, 1, 2},
    {"TS0601", "_TZE200_r0jdjrvi", "TS0601_cover_1", true, 0, 1, 2},
    {"TS0601", "_TZE200_fdtjuw7u", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_zpzndjez", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_wmcdj3aq", "TS0601_cover_1", true, 2, 1, 0},
    {"TS0601", "_TZE200_cowvfni3", "TS0601_cover_1", false, 2, 1, 0},
    {"TS0601", "_TZE200_rddyvrci", "TS0601_cover_1", false, 2, 0, 1},
    {"TS0601", "_TZE200_nueqqe6k", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_bqcqqjpb", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_xaabybja", "TS0601_cover_1", true, 0, 1, 2},
    {"TS0601", "_TZE200_rmymn92d", "TS0601_cover_1", true, 0, 1, 2},
    {"TS0601", "_TZE200_feolm6rk", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_3i3exuay", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_tvrvdj6o", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_b2u1drdv", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_ol5jlkkr", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_guvc7pdy", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_zxxfv8wi", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_1fuxihti", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE284_1fuxihti", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_1fuxihti", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE28C1000000_1fuxihti", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_57hjqelq", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_vvvtcehj", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE28C1000000_vvvtcehj", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_hojryzzd", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_m1wl5fvq", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_en3wvcbx", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_fctwhugx", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_hsgrhjpf", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_g5wdnuow", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_5sbebbzs", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_udank5zs", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_dpqsvdbi", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_zuz7f94z", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_nv6nxo0c", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_3ylew7b4", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_llm0epxg", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_n1aauwb4", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_xu4a5rhj", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_axgvo9jh", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_gaj531w3", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE284_gaj531w3", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_yia0p3tr", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_rsj5pu8y", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_yrugsphv", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_yrugsphv", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_nladmfvf", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_2odrmqwq", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_lh3arisb", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE284_udank5zs", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_7shyddj3", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_a2jcoyuk", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_ic7jtutb", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_odlldrxx", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_wzre8hu2", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_odlldrxx", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_m6lwazh9", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_zuq5xxib", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE284_zuq5xxib", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_swlgvdlh", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE200_2jwrgrro", "TS0601_cover_1", false, 0, 1, 2},
    {"zo2pocs", "_TYST11_fzo2pocs", "TS0601_cover_1", false, 0, 1, 2},
    {"dank5zs", "_TYST11_udank5zs", "TS0601_cover_1", false, 0, 1, 2},
    {"owvfni3", "_TYST11_cowvfni3", "TS0601_cover_1", false, 2, 1, 0},
    {"u1rkty3", "", "TS0601_cover_1", false, 0, 1, 2},
    {"aabybja", "", "TS0601_cover_1", false, 0, 1, 2},
    {"mcdj3aq", "", "TS0601_cover_1", false, 0, 1, 2},
    {"TS0601", "_TZE204_xu4a5rhj", "M3TYW-2.0-13", false, 0, 1, 2},
    {"TS0601", "_TZE200_eegnwoyw", "TS0601_cover_2", false, 0, 1, 2},
    {"TS0601", "_TZE200_fu14oapz", "TS0601_cover_2", false, 0, 1, 2},
    {"TS0105", "_TZE600_ogyg1y6b", "TS0601_cover_2", false, 0, 1, 2},
    {"TS0601", "_TZE200_yenbr4om", "BSEED_TS0601_cover", false, 0, 1, 2},
    {"TS0601", "_TZE204_bdblidq3", "BSEED_TS0601_cover", false, 0, 1, 2},
    {"TS0601", "_TZE200_bdblidq3", "BSEED_TS0601_cover", false, 0, 1, 2},
    {"TS0601", "_TZE28C1000000_uqfph8ah", "BSEED_TS0601_cover", false, 0, 1, 2},
    {"TS0601", "_TZE200_1vxgqfba", "ZM25R1", false, 0, 1, 2},
    {"TS0601", "_TZE200_wdfurkoa", "ZM25R1", false, 0, 1, 2},
    {"TS0601", "_TZE200_sq6affpe", "ZM25R1", false, 0, 1, 2},
    {"TS0601", "_TZE284_wdfurkoa", "ZM25R1", false, 0, 1, 2},
    {"TS0601", "_TZE284_6fopvb6v", "ZM25R1", false, 0, 1, 2},
};

void w6_h5_makers() {
    int miss = 0;
    RuntimeContext& c = test_ctx();
    for (const H5Maker& m : kW6H5Makers) {
        const PreparedDefinition* d = resolve(m.zm, m.mfr);
        bool ok = d != nullptr;
        if (d) {
            const struct { const char* w; std::uint8_t e; } st[] = {{"open", m.open}, {"stop", m.stop}, {"close", m.close}};
            for (const auto& x : st) {
                const Encoded e = encode(*d, "state", str(x.w), c);
                ok &= e.r.ok && e.bytes.size() == 10 && e.bytes[5] == 1 && e.bytes[6] == 0x04 && e.bytes[9] == x.e;
            }
            const Encoded p = encode(*d, "position", real(30.0f), c);
            ok &= p.r.ok && p.bytes.size() == 13 && p.bytes[5] == 2 && p.bytes[12] == (m.invert ? 70 : 30);
            // the reader flips the same makers: DP3 30 → position 30 (70 inverted)
            const std::uint8_t b[] = {0, 0, 0, 30};
            const TuyaDpRecord rec{3, 0x02, std::span<const std::uint8_t>(b, 4)};
            DecodedMessage msg{}; msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya";
            msg.type = MessageType::Command; msg.direction = Direction::ServerToClient; msg.command_id = 0x02;
            msg.src_endpoint = 1;
            static std::uint8_t tsn = 100; msg.transaction_sequence = ++tsn;
            InboundApsFrame raw{}; raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
            const DispatchResult r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), *d, raw, test_ctx());
            const Value* pos = r.merged.find("position");
            ok &= pos && pos->type == ValueType::Int && pos->i == (m.invert ? 70 : 30);
            // I1: the state expose holds the words the reader publishes (z2m Cover: OPEN / CLOSE / STOP), so HA
            // discovery makes a full cover with open / close / stop.
            const Expose* se = find_expose(*d, "state");
            bool words = se && se->type == ExposeType::Enum;
            for (const char* w : {"OPEN", "CLOSE", "STOP"}) {
                bool has = false;
                for (std::size_t i = 0; words && i < se->enum_count; ++i) has |= std::strcmp(se->enum_values[i], w) == 0;
                words &= has;
            }
            ok &= words;
        }
        if (!ok && miss++ < 20) std::printf("  w6_h5 makers: %s|%s (%s) not z2m's config\n", m.zm, m.mfr, m.z2m_model);
    }
    std::printf("w6_h5: %d of %zu legacy-cover makers differ from z2m's per-maker config\n", miss,
                sizeof(kW6H5Makers) / sizeof(kW6H5Makers[0]));
    check(miss == 0, "w6_h5 fix1: every maker writes / reads with z2m's inversion and state enums; expose OPEN/CLOSE/STOP");
    // M2: an activeStatusReport (0x06) is not tuya_cover's: nothing read, and no dp_N key either.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE200_2odrmqwq")) {
        const std::uint8_t b[] = {0, 0, 0, 30};
        const TuyaDpRecord rec{3, 0x02, std::span<const std::uint8_t>(b, 4)};
        DecodedMessage msg{}; msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya";
        msg.type = MessageType::Command; msg.direction = Direction::ServerToClient; msg.command_id = 0x06; msg.src_endpoint = 1;
        msg.transaction_sequence = 7;
        InboundApsFrame raw{}; raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
        const DispatchResult r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), *d, raw, test_ctx());
        check(r.merged.count == 0, "w6_h5 fix1: a 0x06 frame is not read by legacy tuya_cover (M2)");
    }
    // M3: ZM25R1 reads tuya.fz.datapoints too (duplicate-TSN filter) but tuya_cover has none: the same TSN again
    // within 10 s still gives the DP3 arrival, while a datapoint key (DP5) is dropped.
    if (const PreparedDefinition* zm = resolve("TS0601", "_TZE200_wdfurkoa")) {
        static RuntimeStore<2> store;
        store.reset(0);
        RuntimeContext cx{};
        cx.store = &store; cx.store_get = &RuntimeStore<2>::get; cx.device_index = 0; cx.now_ms = h2_now;
        g_h2_now = 300000;
        const auto a = t7c3_tuya_dp(*zm, 40, 3, {0, 0, 0, 0x1E}, cx);
        g_h2_now = 301000;
        const auto b = t7c3_tuya_dp(*zm, 40, 3, {0, 0, 0, 0x28}, cx);
        g_h2_now = 302000;
        const auto e1 = t7c3_tuya_dp(*zm, 41, 5, {0, 0, 0, 1}, cx);
        g_h2_now = 303000;
        const auto e2 = t7c3_tuya_dp(*zm, 41, 5, {0, 0, 0, 0}, cx);
        const Value* pa = a.merged.find("position");
        const Value* pb = b.merged.find("position");
        check(pa && pb && pb->i == 40 && e1.merged.find("motor_direction") && !e2.merged.find("motor_direction"),
              "w6_h5 fix1: ZM25R1 tuya_cover reads a repeated TSN; its datapoints still drop it (M3)");
    } else check(false, "w6_h5 fix1: ZM25R1 resolves");
}

void w6_h5_rows() {
    w6_h5_makers();
    const int wm = w6_h2_rows(kW6H5Writes, sizeof(kW6H5Writes) / sizeof(kW6H5Writes[0]), "w6_h5 write", 25);
    std::printf("w6_h5: %d of %zu legacy-cover write rows differ from z2m\n", wm, sizeof(kW6H5Writes) / sizeof(kW6H5Writes[0]));
    check(wm == 0, "w6_h5: the legacy Tuya covers write what z2m's tuya_cover_control writes");
    int miss = 0;
    for (const H5Row& w : kW6H5Rows) {
        const PreparedDefinition* d = resolve(w.zm, w.mfr[0] ? w.mfr : nullptr);
        if (!d) { if (miss++ < 25) std::printf("  w6_h5: %s|%s does not resolve\n", w.zm, w.mfr); continue; }
        // "dp:type:hex,…" → one message with those datapoints.
        std::vector<std::vector<std::uint8_t>> data;
        std::vector<TuyaDpRecord> recs;
        std::string s = w.dps;
        for (std::size_t p = 0; p < s.size();) {
            std::size_t e = s.find(',', p); if (e == std::string::npos) e = s.size();
            const std::string one = s.substr(p, e - p); p = e + 1;
            const std::size_t c1 = one.find(':'), c2 = one.find(':', c1 + 1);
            const std::string hex = one.substr(c2 + 1);
            std::vector<std::uint8_t> b;
            for (std::size_t h = 0; h + 1 < hex.size(); h += 2) b.push_back(static_cast<std::uint8_t>(std::strtoul(hex.substr(h, 2).c_str(), nullptr, 16)));
            data.push_back(b);
            recs.push_back(TuyaDpRecord{static_cast<std::uint8_t>(std::stoi(one.substr(0, c1))),
                                        static_cast<std::uint8_t>(std::stoi(one.substr(c1 + 1, c2 - c1 - 1))), {}});
        }
        for (std::size_t k = 0; k < recs.size(); ++k) recs[k].value = std::span<const std::uint8_t>(data[k].data(), data[k].size());
        DecodedMessage msg{};
        msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
        msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
        static std::uint8_t tsn = 0;
        msg.transaction_sequence = ++tsn;
        InboundApsFrame raw{};
        raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
        const DispatchResult r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs.data(), recs.size()), *d, raw, test_ctx());
        int want_n = 0;
        bool ok = true;
        const std::string want = w.want;
        for (std::size_t p = 0; p < want.size();) {
            std::size_t e = want.find(';', p); if (e == std::string::npos) e = want.size();
            const std::string kv = want.substr(p, e - p); p = e + 1;
            const std::size_t eq = kv.find('=');
            const std::string k = kv.substr(0, eq), v = kv.substr(eq + 1);
            ++want_n;
            const Value* got = r.merged.find(k.c_str());
            if (!got) { ok = false; continue; }
            if (got->type == ValueType::Bool) ok &= v == (got->b ? "true" : "false");
            else if (got->type == ValueType::StringRef) ok &= got->str && v == got->str;
            else {
                const double g = got->type == ValueType::Float ? got->f : got->type == ValueType::Int ? double(got->i) : double(got->u);
                ok &= std::fabs(g - std::strtod(v.c_str(), nullptr)) < 1e-4;
            }
        }
        ok &= r.merged.count == want_n;
        if (!ok && miss++ < 25) {
            std::printf("  w6_h5: %s|%s %s ->", w.zm, w.mfr, w.dps);
            for (std::uint8_t i = 0; i < r.merged.count; ++i) std::printf(" %s", r.merged.items[i].key);
            std::printf(", z2m \"%s\"\n", w.want);
        }
    }
    std::printf("w6_h5: %d of %zu legacy-cover read rows differ from z2m\n", miss, sizeof(kW6H5Rows) / sizeof(kW6H5Rows[0]));
    // Fix 1: tuya_cover_options' second frame, and the definitions whose z2m toZigbee has no options converter.
    {
        RuntimeContext& c = test_ctx();
        const PreparedDefinition* g = resolve("TS0601", "_TZE200_2odrmqwq");
        const char* both = "{\"reverse_direction\":true,\"motor_speed\":30}";
        if (g) {
            bytes_are(encode(*g, "options", str(both), c), tuya_frame({5, 0x04, 0x00, 0x01, 0x01}), "w6_h5 fix1: options → DP5 reverse");
            check(c.tz_frames_after == 1, "w6_h5 fix1: options with both fields has a second frame");
            bytes_are(encode(*g, "options", str(both), c, 1), tuya_frame({105, 0x02, 0x00, 0x04, 0, 0, 0, 30}), "w6_h5 fix1: options → then DP105 30");
        } else check(false, "w6_h5 fix1: _TZE200_2odrmqwq resolves");
        for (const char* m : {"_TZE200_yenbr4om", "_TZE200_eegnwoyw"}) {   // BSEED, TS0601_cover_2: no tuya_cover_options
            const PreparedDefinition* d = resolve("TS0601", m);
            char what[96]; std::snprintf(what, sizeof what, "w6_h5 fix1: %s refuses options (z2m has no converter)", m);
            check(d && !encode(*d, "options", str("{\"motor_speed\":30}"), c).r.ok, what);
        }
    }
    check(miss == 0, "w6_h5: legacy Tuya cover readers publish what z2m's legacy.fz.tuya_cover publishes");
}
