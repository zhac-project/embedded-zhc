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

void w6_h5_rows() {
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
    check(miss == 0, "w6_h5: legacy Tuya cover readers publish what z2m's legacy.fz.tuya_cover publishes");
}
