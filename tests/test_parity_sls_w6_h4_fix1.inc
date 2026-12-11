// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// W6-H4 fix round 1, checked against z2m v26.139.0's own code (zhac-tools/.../w6_h2_oracle/w6h4_fix1.js):
//   - EER53000 configure binds genBasic, genPowerCfg, hvacThermostat of its endpoint 11 to the hub's endpoint 11;
//   - EER53000 answers the valve's own hvacThermostat reads (wiserRtsInstallCustomReadResponse) from endpoint 11;
//   - the pauses inside one write: AE-720K state ON (DP1 twice, 220 ms), SEA801 system_mode (DP101, 3 s, DP108),
//     DEVIreg 140F1170 occupied_heating_setpoint below 15 (15 °C first, 3 s).
// Included by test_parity_sls_w6.cpp.

struct F1Bind { std::uint8_t ep; std::uint16_t cl; std::uint8_t dst; };
std::vector<F1Bind> g_f1_binds;
bool f1_bind(std::uint16_t, std::uint8_t ep, std::uint16_t cl) { g_f1_binds.push_back({ep, cl, 1}); return true; }
bool f1_bind_to(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t dst) {
    g_f1_binds.push_back({ep, cl, dst});
    return true;
}
struct F1Cmd { std::uint8_t ep; std::uint16_t cl; std::uint8_t cmd, flags, tsn; std::uint16_t manu; std::string body; };
std::vector<F1Cmd> g_f1_cmds;
bool f1_cmd(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p, std::uint8_t n,
            std::uint8_t flags, std::uint16_t manu, std::uint8_t tsn) {
    g_f1_cmds.push_back({ep, cl, cmd, flags, tsn, manu, h4_hex(p, n)});
    return true;
}

void w6h4_fix1_vact_bind() {
    const PreparedDefinition* d = named("EER53000");
    if (!d) { check(false, "w6h4 fix1: EER53000 registered"); return; }
    RuntimeContext ctx = test_ctx();
    ctx.configure_bind = &f1_bind;
    ctx.configure_bind_to = &f1_bind_to;
    ctx.configure_report = nullptr; ctx.configure_cmd = nullptr; ctx.configure_read = nullptr;
    ctx.configure_write = nullptr; ctx.configure_sleep = nullptr;
    g_f1_binds.clear();
    (void)run_configure(*d, ctx);
    // z2m: reporting.bind(device ep 11, coordinator ep 11, ["genBasic", "genPowerCfg", "hvacThermostat"]).
    const bool ok = g_f1_binds.size() == 3 && g_f1_binds[0].ep == 11 && g_f1_binds[0].cl == 0x0000 &&
                    g_f1_binds[1].ep == 11 && g_f1_binds[1].cl == 0x0001 && g_f1_binds[2].ep == 11 &&
                    g_f1_binds[2].cl == 0x0201 && g_f1_binds[0].dst == 11 && g_f1_binds[1].dst == 11 &&
                    g_f1_binds[2].dst == 11;
    if (!ok) for (const F1Bind& b : g_f1_binds) std::printf("  bind ep %u cl %04X -> %u\n", b.ep, b.cl, b.dst);
    check(ok, "w6h4 fix1: EER53000 binds genBasic, genPowerCfg, hvacThermostat of ep 11 to the hub's ep 11 (z2m)");
    // Every other definition binds to the hub's default endpoint.
    int other = 0;
    for (const PreparedDefinition* p : registries())
        if (p->bind_dst_endpoint && p != d) ++other;
    check(other == 0, "w6h4 fix1: only EER53000 binds to another hub endpoint");
    // A host without the hook binds to its default endpoint (the old behaviour).
    ctx.configure_bind_to = nullptr;
    g_f1_binds.clear();
    (void)run_configure(*d, ctx);
    check(g_f1_binds.size() == 3 && g_f1_binds[0].dst == 1, "w6h4 fix1: no configure_bind_to: bound to the default endpoint");
}

void w6h4_fix1_vact_read() {
    const PreparedDefinition* d = named("EER53000");
    if (!d) return;
    const ClusterAttrStore saved = g_cluster_attr_store;
    g_cluster_attr_store = ClusterAttrStore{&h4_get, &h4_save, nullptr};
    struct Case {
        const char* name;
        std::vector<std::uint16_t> attrs;
        std::uint16_t mfr;
        std::vector<std::pair<std::uint16_t, std::uint32_t>> kept;
        const char* body;   // z2m's readRsp after its header; nullptr = no answer
    };
    const Case cases[] = {
        {"setpoint", {0x12}, 0, {}, "12000029d007"},
        {"four named", {0x12, 0x15, 0x16, 0x1c}, 0, {}, "12000029d00715000029bc0216000029b80b1c00003004"},
        {"zone none kept, mfr", {0xe010}, 0x105e, {}, "10e0003001"},
        {"zone none kept", {0xe010}, 0, {}, "10e0003001"},
        {"setpoint+zone 3", {0x12, 0xe010}, 0x105e, {{0x12, 2150}, {0xe010, 3}}, "10e00030031200002966 08"},
        {"zone then max", {0xe010, 0x16}, 0, {{0xe010, 6}}, "10e000300616000029b80b"},
        {"local temperature", {0x0000}, 0, {}, nullptr},
        {"setpoint + local temperature", {0x12, 0x0000}, 0, {}, nullptr},
        {"duplicate", {0x12, 0x15, 0x12}, 0, {}, "12000029d00715000029bc02"},
    };
    for (const Case& c : cases) {
        g_h4_kept.clear();
        RuntimeContext ctx = test_ctx();
        ctx.device_index = 0;
        // z2m's configure keeps the defaults the answers use (fix round 2: before it, nothing is answered).
        if (d->configure) d->configure(0, ctx);
        for (const auto& k : c.kept) h4_save(0, 11, 0x0201, k.first, k.second);
        ctx.configure_cmd = &f1_cmd;
        g_f1_cmds.clear();
        std::vector<std::uint8_t> f;
        if (c.mfr) f = {0x04, 0x5e, 0x10, 0x42, 0x00};
        else f = {0x00, 0x42, 0x00};
        for (std::uint16_t a : c.attrs) { f.push_back(static_cast<std::uint8_t>(a)); f.push_back(static_cast<std::uint8_t>(a >> 8)); }
        const DispatchResult r = dispatch_zcl(*d, 0x0201, 11, f, ctx);
        std::string want = c.body ? c.body : "";
        want.erase(std::remove(want.begin(), want.end(), ' '), want.end());
        bool ok;
        if (!c.body) {
            ok = g_f1_cmds.empty();
        } else {
            ok = g_f1_cmds.size() == 1 && g_f1_cmds[0].ep == 11 && g_f1_cmds[0].cl == 0x0201 && g_f1_cmds[0].cmd == 0x01 &&
                 g_f1_cmds[0].flags == (kStepFlagProfileWide | kStepFlagServerToClient | kStepFlagDisableDefaultResponse |
                                        kStepFlagReplyTsn | kStepFlagSrcEndpoint11) &&
                 g_f1_cmds[0].tsn == 0x42 && g_f1_cmds[0].manu == c.mfr && g_f1_cmds[0].body == want;
        }
        // The valve's read is answered, never published (cctfr6400_ignore_thermostat_read).
        ok = ok && r.merged.count == 0;
        if (!ok) {
            std::printf("  %s: %zu answers", c.name, g_f1_cmds.size());
            for (const F1Cmd& m : g_f1_cmds)
                std::printf(" [ep %u cl %04X cmd %02X flags %02X tsn %02X manu %04X %s]", m.ep, m.cl, m.cmd, m.flags, m.tsn,
                            m.manu, m.body.c_str());
            std::printf(" published %u\n", unsigned(r.merged.count));
        }
        char what[96];
        std::snprintf(what, sizeof what, "w6h4 fix1: EER53000 read %s: as z2m's custom read response", c.name);
        check(ok, what);
    }
    // herdsman keeps what the valve reports: a reported limit is what the next read gets.
    g_h4_kept.clear();
    {
        RuntimeContext ctx = test_ctx();
        ctx.device_index = 0;
        (void)dispatch_zcl(*d, 0x0201, 11, {0x18, 0x01, 0x0A, 0x15, 0x00, 0x29, 0x20, 0x03, 0x16, 0x00, 0x29, 0xc4, 0x09,
                                            0x1c, 0x00, 0x30, 0x01}, ctx);
        ctx.configure_cmd = &f1_cmd;
        g_f1_cmds.clear();
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x15, 0x00, 0x16, 0x00, 0x1c, 0x00}, ctx);
        check(g_f1_cmds.size() == 1 && g_f1_cmds[0].body == "15000029200316000029c4091c00003001",
              "w6h4 fix1: EER53000 read: the reported limits and system mode are the answer");
    }
    g_cluster_attr_store = saved;
}

// One write's frames, in order, each with its pause.
struct F1Frame { std::uint16_t gap; std::string bytes; };
std::vector<F1Frame> f1_write(const PreparedDefinition& d, const char* key, const Value& v) {
    std::vector<F1Frame> out;
    RuntimeContext& ctx = test_ctx();
    const Encoded f0 = encode(d, key, v, ctx, 0);
    if (!f0.r.ok) return out;
    out.push_back({f0.r.gap_ms, h4_hex(f0.bytes.data(), f0.bytes.size())});
    for (std::uint8_t i = 1; i <= f0.r.frames_after; ++i) {
        const Encoded fi = encode(d, key, v, ctx, i);
        if (!fi.r.ok) break;
        out.push_back({fi.r.gap_ms, h4_hex(fi.bytes.data(), fi.bytes.size())});
    }
    return out;
}
bool f1_frames_are(const std::vector<F1Frame>& got, std::initializer_list<F1Frame> want, const char* what) {
    bool ok = got.size() == want.size();
    std::size_t i = 0;
    for (const F1Frame& w : want) {
        if (!ok) break;
        ok = got[i].gap == w.gap && got[i].bytes == w.bytes;
        ++i;
    }
    if (!ok) {
        std::printf("  %s: got", what);
        for (const F1Frame& g : got) std::printf(" [%u ms %s]", g.gap, g.bytes.c_str());
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}

void w6h4_fix1_pauses() {
    // AE-720K (_TZE284_mul9abs3), tuya acmelec_ae720k_state_double_on: String(value).toLowerCase() === "on" -> DP1
    // true, 220 ms, DP1 true; anything else -> DP1 false.
    const PreparedDefinition* ae = named("TS0601__TZE284_mul9abs3");
    if (!ae) { check(false, "w6h4 fix1: _TZE284_mul9abs3 registered"); return; }
    const char* on1  = "01000000010101000101";
    const char* off1 = "01000000010101000100";
    f1_frames_are(f1_write(*ae, "state", str("ON")), {{0, on1}, {220, on1}}, "w6h4 fix1: AE-720K state ON: DP1 twice, 220 ms apart");
    f1_frames_are(f1_write(*ae, "state", str("on")), {{0, on1}, {220, on1}}, "w6h4 fix1: AE-720K state on: DP1 twice");
    f1_frames_are(f1_write(*ae, "state", str("OFF")), {{0, off1}}, "w6h4 fix1: AE-720K state OFF: DP1 false once");
    f1_frames_are(f1_write(*ae, "state", str("toggle")), {{0, off1}}, "w6h4 fix1: AE-720K state toggle: DP1 false (z2m)");
    // Task 1 of the Tuya round (SYNTHESIS Q2): the web UI sends a Bool, so a Bool true is on (z2m only ever gets the words).
    f1_frames_are(f1_write(*ae, "state", yes()), {{0, on1}, {220, on1}}, "w6h4 fix1: AE-720K state Bool true: DP1 twice, 220 ms apart (Tuya round Task 1)");

    // SEA801, legacy saswell_thermostat_mode: DP101 = value !== "off", 3 s, DP108 = value === "auto".
    const PreparedDefinition* sas = named("SEA801-Zigbee/SEA802-Zigbee");
    if (!sas) { check(false, "w6h4 fix1: SEA801 registered"); return; }
    auto dp = [](std::uint8_t id, bool v) {
        char b[24];
        std::snprintf(b, sizeof b, "0100000001%02x01000101", id);
        std::string s(b);
        s[s.size() - 1] = v ? '1' : '0';
        return s;
    };
    f1_frames_are(f1_write(*sas, "system_mode", str("off")), {{0, dp(101, false)}, {3000, dp(108, false)}},
                  "w6h4 fix1: SEA801 system_mode off: DP101 false, 3 s, DP108 false");
    f1_frames_are(f1_write(*sas, "system_mode", str("heat")), {{0, dp(101, true)}, {3000, dp(108, false)}},
                  "w6h4 fix1: SEA801 system_mode heat: DP101 true, 3 s, DP108 false");
    f1_frames_are(f1_write(*sas, "system_mode", str("auto")), {{0, dp(101, true)}, {3000, dp(108, true)}},
                  "w6h4 fix1: SEA801 system_mode auto: DP101 true, 3 s, DP108 true");
    f1_frames_are(f1_write(*sas, "system_mode", str("cool")), {{0, dp(101, true)}, {3000, dp(108, false)}},
                  "w6h4 fix1: SEA801 system_mode cool: as z2m (not off: on, not auto: no schedule)");

    // DEVIreg 140F1170, danfoss devi_occupied_heating_setpoint: below 15 write 1500 first, 3 s, then round(v * 100).
    const PreparedDefinition* devi = named("140F1170");
    if (!devi) { check(false, "w6h4 fix1: 140F1170 registered"); return; }
    auto wr = [](int v) {
        char b[24];
        std::snprintf(b, sizeof b, "1000021200%02x%02x%02x", 0x29, v & 0xFF, (v >> 8) & 0xFF);
        return std::string(b);
    };
    f1_frames_are(f1_write(*devi, "occupied_heating_setpoint", num(10)), {{0, wr(1500)}, {3000, wr(1000)}},
                  "w6h4 fix1: DEVIreg setpoint 10: 15 °C first, 3 s, 10 °C");
    f1_frames_are(f1_write(*devi, "occupied_heating_setpoint", real(14.5f)), {{0, wr(1500)}, {3000, wr(1450)}},
                  "w6h4 fix1: DEVIreg setpoint 14.5: 15 °C first, 3 s, 14.5 °C");
    f1_frames_are(f1_write(*devi, "occupied_heating_setpoint", num(15)), {{0, wr(1500)}},
                  "w6h4 fix1: DEVIreg setpoint 15: one write");
    f1_frames_are(f1_write(*devi, "occupied_heating_setpoint", real(21.5f)), {{0, wr(2150)}},
                  "w6h4 fix1: DEVIreg setpoint 21.5: one write");
    f1_frames_are(f1_write(*devi, "occupied_heating_setpoint", num(5)), {{0, wr(1500)}, {3000, wr(500)}},
                  "w6h4 fix1: DEVIreg setpoint 5: 15 °C first, 3 s, 5 °C");
}

// W6-H4 fix round 2, against z2m v26.139.0 (w6h4_fix1.js).
struct F2Rep { std::uint8_t ep; std::uint16_t cl, attr; std::uint8_t type; std::uint16_t mn, mx; std::uint32_t ch; };
std::vector<F2Rep> g_f2_reps;
bool f2_rep(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint8_t type, std::uint16_t mn,
            std::uint16_t mx, std::uint32_t ch, std::uint16_t) {
    g_f2_reps.push_back({ep, cl, attr, type, mn, mx, ch});
    return true;
}
struct F2Read { std::uint8_t ep; std::uint16_t cl; std::string attrs; };
std::vector<F2Read> g_f2_reads;
bool f2_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t) {
    g_f2_reads.push_back({ep, cl, h4_hex(ids, n * 2u)});
    return true;
}

void w6h4_fix2() {
    const PreparedDefinition* d = named("EER53000");
    if (!d) { check(false, "w6h4 fix2: EER53000 registered"); return; }
    const ClusterAttrStore saved = g_cluster_attr_store;
    g_cluster_attr_store = ClusterAttrStore{&h4_get, &h4_save, nullptr};
    // 1. configure reporting as z2m: batteryVoltage {3600, 65000, 0} + read, localTemp / occupiedHeatingSetpoint
    //    {0, 3600, 10}, hvacUserInterfaceCfg keypadLockout {60, 3600, 1}, all on endpoint 11.
    {
        g_h4_kept.clear();
        RuntimeContext ctx = test_ctx();
        ctx.device_index = 0;
        ctx.configure_bind = &f1_bind; ctx.configure_bind_to = &f1_bind_to; ctx.configure_report = &f2_rep;
        ctx.configure_read = &f2_read; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
        ctx.configure_sleep = nullptr;
        g_f2_reps.clear(); g_f2_reads.clear();
        (void)run_configure(*d, ctx);
        const F2Rep want[] = {{11, 0x0001, 0x0020, 0x20, 3600, 65000, 0}, {11, 0x0201, 0x0000, 0x29, 0, 3600, 10},
                              {11, 0x0201, 0x0012, 0x29, 0, 3600, 10}, {11, 0x0204, 0x0001, 0x30, 60, 3600, 1}};
        bool ok = g_f2_reps.size() == std::size(want);
        for (std::size_t i = 0; ok && i < std::size(want); ++i) {
            const F2Rep& g = g_f2_reps[i]; const F2Rep& w = want[i];
            ok = g.ep == w.ep && g.cl == w.cl && g.attr == w.attr && g.type == w.type && g.mn == w.mn && g.mx == w.mx &&
                 g.ch == w.ch;
        }
        if (!ok) for (const F2Rep& g : g_f2_reps)
            std::printf("  report ep %u cl %04X attr %04X type %02X %u..%u ch %u\n", g.ep, g.cl, g.attr, g.type, g.mn,
                        g.mx, unsigned(g.ch));
        check(ok, "w6h4 fix2: EER53000 configures reporting as z2m (battery, temperature, setpoint, keypad lockout)");
        check(g_f2_reads.size() == 1 && g_f2_reads[0].ep == 11 && g_f2_reads[0].cl == 0x0001 &&
                  g_f2_reads[0].attrs == "2000",
              "w6h4 fix2: EER53000 configure reads batteryVoltage (reporting.batteryVoltage)");
        // ... and keeps z2m's defaults: a read now gets 7 / 30 / 20 °C and heat.
        ctx.configure_cmd = &f1_cmd;
        g_f1_cmds.clear();
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x15, 0x00, 0x16, 0x00, 0x12, 0x00, 0x1c, 0x00}, ctx);
        check(g_f1_cmds.size() == 1 && g_f1_cmds[0].body == "15000029bc0216000029b80b12000029d0071c00003004",
              "w6h4 fix2: after configure the reads get z2m's configure defaults");
    }
    // 2. Before configure z2m has nothing kept: a named attribute is not answered; 0xE010 alone is (value ?? 1).
    {
        g_h4_kept.clear();
        RuntimeContext ctx = test_ctx();
        ctx.device_index = 0;
        ctx.configure_cmd = &f1_cmd;
        g_f1_cmds.clear();
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x12, 0x00}, ctx);
        check(g_f1_cmds.empty(), "w6h4 fix2: before configure a setpoint read is not answered (z2m)");
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x12, 0x00, 0x10, 0xe0}, ctx);
        check(g_f1_cmds.empty(), "w6h4 fix2: before configure setpoint + zone is not answered (z2m)");
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x10, 0xe0}, ctx);
        check(g_f1_cmds.size() == 1 && g_f1_cmds[0].body == "10e0003001",
              "w6h4 fix2: before configure the zone mode alone is answered with 1 (z2m value ?? 1)");
    }
    g_cluster_attr_store = saved;

    // 3. SEA801 system_mode: z2m's climate enum (off / heat / auto); DP101 -> heat / off, DP108 on -> auto.
    const PreparedDefinition* sas = named("SEA801-Zigbee/SEA802-Zigbee");
    if (sas) {
        const Expose* e = find_expose(*sas, "system_mode");
        bool ok = e && e->type == ExposeType::Enum && e->enum_count == 3 && !std::strcmp(e->enum_values[0], "off") &&
                  !std::strcmp(e->enum_values[1], "heat") && !std::strcmp(e->enum_values[2], "auto");
        check(ok, "w6h4 fix2: SEA801 system_mode is z2m's enum off / heat / auto");
        auto mode_of = [&](std::uint8_t dp, std::uint8_t v) -> std::string {
            const DispatchResult r = tuya_dp(*sas, dp, 0x01, {v});
            const Value* m = r.merged.find("system_mode");
            return m && m->type == ValueType::StringRef ? m->str : (m ? "?" : "-");
        };
        check(mode_of(101, 1) == "heat" && mode_of(101, 0) == "off" && mode_of(108, 1) == "auto" && mode_of(108, 0) == "-",
              "w6h4 fix2: SEA801 DP101 -> heat / off, DP108 on -> auto, off -> nothing (legacy saswell_thermostat)");
        // A boolean compares unequal to "off": z2m turns the valve on, schedule off.
        auto dp = [](std::uint8_t id, bool v) {
            char b[24];
            std::snprintf(b, sizeof b, "0100000001%02x0100010%d", id, v ? 1 : 0);
            return std::string(b);
        };
        f1_frames_are(f1_write(*sas, "system_mode", no()), {{0, dp(101, true)}, {3000, dp(108, false)}},
                      "w6h4 fix2: SEA801 system_mode false: as z2m (not \"off\": DP101 on)");
    } else {
        check(false, "w6h4 fix2: SEA801 registered");
    }

    // 6. The reply-from-endpoint-11 bit is its own (F4).
    check(kStepFlagSrcEndpoint11 == 0x80 && kStepFlagSrcEndpoint11 != kStepFlagPoll,
          "w6h4 fix2: kStepFlagSrcEndpoint11 is 0x80, not kStepFlagPoll's 0x40");

    // 7. DEVIreg refuses a non-number setpoint (utils.assertNumber), as z2m (F5).
    if (const PreparedDefinition* devi = named("140F1170")) {
        RuntimeContext& ctx = test_ctx();
        check(!encode(*devi, "occupied_heating_setpoint", str("21"), ctx, 0).r.ok,
              "w6h4 fix2: DEVIreg occupied_heating_setpoint \"21\": refused (z2m assertNumber)");
    }
}

// W6-H4 fix round 3 (I1): z2m keeps the configure defaults before its first await, so a configure that fails at a
// bind or a reporting row still leaves them, and the valve's reads are answered.
bool f3_bind_fail(std::uint16_t, std::uint8_t, std::uint16_t, std::uint8_t) { return false; }
bool f3_rep_fail(std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t,
                 std::uint32_t, std::uint16_t) { return false; }

void w6h4_fix3() {
    const PreparedDefinition* d = named("EER53000");
    if (!d) { check(false, "w6h4 fix3: EER53000 registered"); return; }
    const ClusterAttrStore saved = g_cluster_attr_store;
    g_cluster_attr_store = ClusterAttrStore{&h4_get, &h4_save, nullptr};
    for (int fail_bind = 1; fail_bind >= 0; --fail_bind) {
        g_h4_kept.clear();
        RuntimeContext ctx = test_ctx();
        ctx.device_index = 0;
        ctx.configure_bind = &f1_bind;
        ctx.configure_bind_to = fail_bind ? &f3_bind_fail : &f1_bind_to;
        ctx.configure_report = fail_bind ? &f2_rep : &f3_rep_fail;
        ctx.configure_read = &f2_read; ctx.configure_cmd = nullptr; ctx.configure_write = nullptr;
        ctx.configure_sleep = nullptr;
        const bool ok = run_configure(*d, ctx);
        ctx.configure_cmd = &f1_cmd;
        g_f1_cmds.clear();
        (void)dispatch_zcl(*d, 0x0201, 11, {0x00, 0x42, 0x00, 0x15, 0x00, 0x16, 0x00, 0x12, 0x00, 0x1c, 0x00}, ctx);
        check(!ok && g_f1_cmds.size() == 1 && g_f1_cmds[0].body == "15000029bc0216000029b80b12000029d0071c00003004",
              fail_bind ? "w6h4 fix3: EER53000 configure fails at a bind: the reads still get z2m's defaults"
                        : "w6h4 fix3: EER53000 configure fails at a reporting row: the reads still get z2m's defaults");
    }
    g_cluster_attr_store = saved;
}

void w6h4_fix1() {
    w6h4_fix1_vact_bind();
    w6h4_fix1_vact_read();
    w6h4_fix1_pauses();
    w6h4_fix2();
    w6h4_fix3();
}
