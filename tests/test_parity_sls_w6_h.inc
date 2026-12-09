// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H — the protected-header batch (included by test_parity_sls_w6.cpp, after the T7c3 rows): 16-bit expose
// counts, fractional expose bounds, the APS profile of a write (Shelly RPC), action_group, the Tuya lookup fallback
// word, applicationVersion in the matcher, z2m's retransmit filter (5 TSNs, 10 s), per-endpoint light level memory,
// and the T7c3 fix round 1 rows. Wire bytes and values from z2m v26.139.0 sources and herdsman 11.3.0.

// ── H1: exposes_count is 16-bit ──
void w6_h1_exposes_count() {
    static_assert(sizeof(PreparedDefinition{}.exposes_count) == 2, "exposes_count 16-bit");
    // A definition with 300 exposes: the library reaches the last one (an 8-bit loop never ends or never gets
    // there). lux_factor (single float, z2m 0.1..30): the expose range is checked on the write.
    static std::vector<Expose> many(300, Expose{"filler", ExposeType::Numeric, Access::State, nullptr, nullptr,
                                                nullptr, 0});
    many[299] = Expose{"far", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0,
                       ExposeCategory::Config, 0, 10, 1};
    static constexpr generic::ZclWriteSpec kFarSpec{"far", 0x0310, 0x39, 0, nullptr, 0};
    static constexpr TzConverter kFarTz = generic::zcl_write_tz("genAnalogOutput", 0x000D, &kFarSpec);
    static const TzConverter* const kTz[] = {&kFarTz};
    PreparedDefinition d{};
    d.model = "h1"; d.vendor = "test";
    d.exposes = many.data();
    d.exposes_count = static_cast<std::uint16_t>(many.size());
    d.to_zigbee = kTz; d.to_zigbee_count = 1;
    RuntimeContext& ctx = test_ctx();
    // W6-H2 (H7 = z2m): z2m checks no expose range on a write, so 20 goes out too (the library's own range check on
    // single-float writes is gone). The guard on the count moved to w6_h2_icon2 (hub loops are 16-bit since bb10b71).
    check(d.exposes_count == 300 && encode(d, "far", real(5.f), ctx).r.ok && encode(d, "far", real(20.f), ctx).r.ok,
          "w6_h1: a definition with 300 exposes — the 300th expose is reached");
}

// ── H2: fractional expose bounds ──
bool frac_is(const PreparedDefinition* d, const char* name, double lo, double hi, double step) {
    const Expose* e = d ? find_expose(*d, name) : nullptr;
    const bool ok = e && std::fabs(expose_min(*e) - lo) < 1e-9 && std::fabs(expose_max(*e) - hi) < 1e-9 &&
                    std::fabs(expose_step(*e) - step) < 1e-9;
    if (!ok) {
        std::printf("  %s %s: got %s", d && d->model ? d->model : "?", name, e ? "" : "no expose");
        if (e) std::printf("%g..%g step %g", expose_min(*e), expose_max(*e), expose_step(*e));
        std::printf("\n");
    }
    return ok;
}
void w6_h2_fractional_bounds() {
    const Expose e{"x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config,
                   -25, 25, 1, 1};
    check(expose_min(e) == -2.5 && expose_max(e) == 2.5 && std::fabs(expose_step(e) - 0.1) < 1e-12,
          "w6_h2: value_decimals 1 → -2.5..2.5 step 0.1");
    check(frac_is(named("SR-ZG9095B"), "floor_sensor_calibration", -2.5, 2.5, 0.1),
          "w6_h2: SR-ZG9095B floor_sensor_calibration -2.5..2.5 step 0.1 (z2m)");
    for (const char* m : {"zFlora_S_Max", "zFlora_Pro", "zFlora_ProMax", "EFEKTA_eFlora", "MODKAM_Flower",
                          "EFEKTA_MS_V1_A"}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_h2: %s lux_factor 0.1..30 step 0.1", m);
        check(frac_is(named(m), "lux_factor", 0.1, 30, 0.1), what);
    }
    check(frac_is(named("zFlora_X_Max"), "lux_factor", 0.1, 10, 0.1), "w6_h2: zFlora_X_Max lux_factor 0.1..10 step 0.1");
    for (const char* m : {"EFEKTA_AQ_Smart_Monitor_Gen2", "EFEKTA_CO2_Smart_Monitor_Gen2"}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_h2: %s lux_factor 0..50 step 0.1", m);
        check(frac_is(named(m), "lux_factor", 0, 50, 0.1), what);
    }
    check(frac_is(named("Sensor Unit TP1 Z"), "pressure_offset_2", -0.5, 0.5, 0.01),
          "w6_h2: AsteroID TP1 Z pressure_offset_2 -0.5..0.5 step 0.01");
    check(frac_is(named("MINI-ZB1GSP"), "delayed_power_on_time", 0.5, 3599.5, 0.5) &&
              frac_is(named("MINI-ZB2GS"), "delayed_power_on_time_l1", 0.5, 3599.5, 0.5) &&
              frac_is(named("MINI-ZB2GS-L"), "delayed_power_on_time_l2", 0.5, 3599.5, 0.5),
          "w6_h2: SONOFF delayed_power_on_time 0.5..3599.5 step 0.5");
    check(frac_is(named("THERM_SLACKY_DIY_R06"), "local_temperature_calibration", -9.9, 9.9, 0.1),
          "w6_h2: Slacky R06 local_temperature_calibration -9.9..9.9 step 0.1");
    // W6-H2 (H7 = z2m): no range check of ZHAC's own on a write — z2m's m.numeric and herdsman's float write send
    // lux_factor 0.05 / 30.5 on zFlora_Pro as given.
    const PreparedDefinition* zp = named("zFlora_Pro");
    RuntimeContext& ctx = test_ctx();
    check(zp && encode(*zp, "lux_factor", real(0.1f), ctx).r.ok && encode(*zp, "lux_factor", real(30.f), ctx).r.ok &&
              encode(*zp, "lux_factor", real(0.05f), ctx).r.ok && encode(*zp, "lux_factor", real(30.5f), ctx).r.ok,
          "w6_h2: zFlora_Pro lux_factor 0.05 / 30.5 written as z2m");
}

// ── H3: the write's APS profile — Shelly RPC (txCtl, then 40-byte data chunks on 0xFC01, mfr 0x1490, EP 239) ──
std::vector<std::uint8_t> rpc_txctl(std::uint32_t n) {
    return {0x14, 0x90, 0x14, 0x00, 0x02, 0x01, 0x00, 0x23, std::uint8_t(n), std::uint8_t(n >> 8), std::uint8_t(n >> 16),
            std::uint8_t(n >> 24)};
}
std::vector<std::uint8_t> rpc_data(const std::string& chunk) {
    std::vector<std::uint8_t> f = {0x14, 0x90, 0x14, 0x00, 0x02, 0x00, 0x00, 0x42, std::uint8_t(chunk.size())};
    f.insert(f.end(), chunk.begin(), chunk.end());
    return f;
}
void rpc_is(const PreparedDefinition* d, const char* key, const Value& v, std::uint8_t ep, const std::string& json,
            const char* what) {
    if (!d) { check(false, what); return; }
    RuntimeContext& ctx = test_ctx();
    ctx.tz_endpoint = ep;
    const Encoded e0 = encode(*d, key, v, ctx, 0);
    const std::size_t chunks = (json.size() + 39) / 40;
    bool ok = e0.r.ok && e0.r.endpoint == 239 && e0.r.profile_id == 0xC001 && e0.r.cluster_id == 0xFC01 &&
              e0.r.frames_before == 0 && e0.r.frames_after == chunks && e0.bytes == rpc_txctl(json.size());
    for (std::size_t k = 0; ok && k < chunks; ++k) {
        const Encoded ek = encode(*d, key, v, ctx, static_cast<std::uint8_t>(k + 1));
        ok = ek.r.ok && ek.r.profile_id == 0xC001 && ek.bytes == rpc_data(json.substr(k * 40, 40));
    }
    if (!ok) {
        std::printf("  %s: ok=%d ep=%u profile=%04X frames_after=%u:", what, int(e0.r.ok), e0.r.endpoint,
                    e0.r.profile_id, e0.r.frames_after);
        for (auto b : e0.bytes) std::printf(" %02X", b);
        std::printf("\n");
    }
    check(ok, what);
    ctx.tz_endpoint = 0;
}
void w6_h3_shelly_rpc() {
    // TzConverter / TzDispatchResult carry the profile; 0 = the host's default.
    static_assert(sizeof(TzConverter{}.profile_id) == 2 && sizeof(TzDispatchResult{}.profile_id) == 2, "profile ids");
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* mini = named("S4SW-001X8EU");
    const PreparedDefinition* pm = named("S4SW-001P8EU");
    const PreparedDefinition* one_l = named("S4SW-0A1X1EUL");
    const PreparedDefinition* i4 = named("S4SN-0A24X");
    const PreparedDefinition* strip = named("S4PL-00416EU");
    for (const PreparedDefinition* d : {mini, pm}) {
        char what[96];
        std::snprintf(what, sizeof what, "w6_h3: %s switch_type_sw1 settable (z2m ea.ALL)", d ? d->model : "?");
        check(d && exp_is(*d, "switch_type_sw1", ExposeType::Enum, Access::StateSet), what);
    }
    // tzLocal.switch_input_type: Input.SetConfig {id: swN - 1, config: {type: toggle → switch, momentary → button}}.
    const std::string sw0b = "{\"id\":1,\"method\":\"Input.SetConfig\",\"params\":{\"id\":0,\"config\":{\"type\":\"button\"}}}";
    const std::string sw0s = "{\"id\":1,\"method\":\"Input.SetConfig\",\"params\":{\"id\":0,\"config\":{\"type\":\"switch\"}}}";
    const std::string sw2b = "{\"id\":1,\"method\":\"Input.SetConfig\",\"params\":{\"id\":2,\"config\":{\"type\":\"button\"}}}";
    const std::string sw1s = "{\"id\":1,\"method\":\"Input.SetConfig\",\"params\":{\"id\":1,\"config\":{\"type\":\"switch\"}}}";
    rpc_is(mini, "switch_type", str("momentary"), 2, sw0b, "w6_h3: 1 Mini switch_type_sw1 momentary -> RPC type button");
    rpc_is(pm, "switch_type", str("TOGGLE"), 2, sw0s, "w6_h3: 1PM Mini switch_type TOGGLE (upper case, getFromLookup)");
    rpc_is(mini, "switch_type", str("toggle"), 0, sw0s, "w6_h3: no endpoint name -> input id 0 (z2m ?? \"1\")");
    rpc_is(i4, "switch_type", str("momentary"), 3, sw2b, "w6_h3: I4 sw3 -> input id 2");
    rpc_is(one_l, "switch_type", str("toggle"), 3, sw1s, "w6_h3: 1L sw2 -> input id 1");
    check(mini && !encode(*mini, "switch_type", str("flip"), ctx).r.ok && !encode(*mini, "switch_type", num(1), ctx).r.ok,
          "w6_h3: switch_type refuses an unknown word and a number");
    // PowerstripPowerOnBehavior: per socket, Switch.SetConfig {id: N - 1, config: {initial_state}}, previous →
    // restore_last.
    bool all = strip != nullptr;
    for (const char* k : {"power_on_behavior_1", "power_on_behavior_2", "power_on_behavior_3", "power_on_behavior_4"}) {
        const Expose* e = strip ? find_expose(*strip, k) : nullptr;
        all = all && e && e->type == ExposeType::Enum && e->access == Access::StateSet && e->enum_count == 4 &&
              !std::strcmp(e->enum_values[3], "match_input");
    }
    check(all, "w6_h3: S4PL-00416EU power_on_behavior_1..4 (off, on, previous, match_input)");
    rpc_is(strip, "power_on_behavior", str("previous"), 3,
           "{\"id\":1,\"method\":\"Switch.SetConfig\",\"params\":{\"id\":2,\"config\":{\"initial_state\":\"restore_last\"}}}",
           "w6_h3: S4PL power_on_behavior_3 previous -> restore_last");
    rpc_is(strip, "power_on_behavior", str("match_input"), 1,
           "{\"id\":1,\"method\":\"Switch.SetConfig\",\"params\":{\"id\":0,\"config\":{\"initial_state\":\"match_input\"}}}",
           "w6_h3: S4PL power_on_behavior_1 match_input (four frames)");
    ctx.tz_endpoint = 0;
    check(strip && !encode(*strip, "power_on_behavior", str("on"), ctx).r.ok, "w6_h3: S4PL power_on_behavior needs a socket");
    ctx.tz_endpoint = 2;
    check(strip && !encode(*strip, "power_on_behavior", str("sometimes"), ctx).r.ok &&
              !encode(*strip, "power_on_behavior", str("on\",\"x\":\"1"), ctx).r.ok,
          "w6_h3: S4PL power_on_behavior refuses other words (no text goes into the JSON)");
    ctx.tz_endpoint = 0;
    // A converter that names no profile leaves 0 (the host default).
    check(mini && encode(*mini, "state", str("ON"), ctx).r.profile_id == 0, "w6_h3: ordinary writes keep profile 0");
}

// ── H4: action_group (z2m addActionGroup on command actions sent to a group) ──
DispatchResult dispatch_group(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep, std::uint16_t group,
                              const std::vector<std::uint8_t>& zcl, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 200; raw.group_id = group;
    raw.data = std::span<const std::uint8_t>(zcl.data(), zcl.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "group frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, def, raw, ctx);
}
void w6_h4_action_group() {
    RuntimeContext& ctx = test_ctx();
    for (const char* m : {"HA-ZSM-MW2", "ICZB-RM11S", "511.324", "756200643", "MLI-404011/MLI-404049", "404022/404049C",
                          "100.462.31", "E0040006", "SBRC-005B-B", "ZYCT-202", "99099"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_h4: %s exposes action_group (numeric, state)", m);
        check(d && exp_is(*d, "action_group", ExposeType::Numeric, Access::State), what);
    }
    const PreparedDefinition* trust = named("ZYCT-202");
    if (!trust) { check(false, "w6_h4: ZYCT-202 registered"); return; }
    // genOnOff on (cluster-specific 0x01) sent to group 0x1234 → action on + action_group 4660.
    const DispatchResult g = dispatch_group(*trust, 0x0006, 1, 0x1234, {0x01, 0x21, 0x01}, ctx);
    const Value* ag = g.merged.find("action_group");
    check(g.merged.find("action") && ag && ag->type == ValueType::Uint && ag->u == 0x1234,
          "w6_h4: ZYCT-202 on to group 0x1234 -> action_group 4660");
    const DispatchResult u = dispatch_group(*trust, 0x0006, 1, 0, {0x01, 0x22, 0x01}, ctx);
    check(u.merged.find("action") && !u.merged.find("action_group"), "w6_h4: a unicast command has no action_group");
    // meta.disableActionGroup: IKEA E1743, E1841, E1812, Fantem ZB006-X, Calex 421782, 3RKS030Z (not STYRBAR: W6-H2).
    for (const char* m : {"E1743", "E1841", "E1812", "ZB006-X", "421782", "3RKS030Z"}) {
        const PreparedDefinition* d = named(m);
        char what[96];
        std::snprintf(what, sizeof what, "w6_h4: %s disables action_group (z2m meta)", m);
        check(d && d->disable_action_group, what);
    }
    const PreparedDefinition* ikea = named("E1743");
    if (ikea) {
        const DispatchResult i = dispatch_group(*ikea, 0x0006, 1, 0x1234, {0x01, 0x23, 0x01}, ctx);
        check(i.merged.find("action") && !i.merged.find("action_group"), "w6_h4: E1743 on to a group: no action_group");
    }
    // An attribute report sent to a group is no command action.
    const DispatchResult rep = dispatch_group(*trust, 0x0001, 1, 0x1234, report(0x0021, 0x20, {200}), ctx);
    check(!rep.merged.find("action_group"), "w6_h4: a report to a group carries no action_group");
}

// ── H5: Tuya lookup fallback word (Engo running_state: lookup({heat: 2, cool: 3}, "idle")) ──
void w6_h5_engo_idle() {
    RuntimeContext& ctx = test_ctx();
    for (const char* manu : {"_TZE204_cg8hdnjv", "_TZE204_djurk6p5"}) {
        const PreparedDefinition* d = resolve("TS0601", manu);
        char what[96];
        std::snprintf(what, sizeof what, "w6_h5: Engo %s running_state raw 9 / 200 -> idle", manu);
        check(d && r_str(tuya_dp(*d, 3, 0x04, {9}, &ctx), "running_state", "idle") &&
                  r_str(tuya_dp(*d, 3, 0x04, {200}, &ctx), "running_state", "idle"),
              what);
    }
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_cg8hdnjv");
    check(d && r_str(tuya_dp(*d, 3, 0x04, {2}, &ctx), "running_state", "heat") &&
              r_str(tuya_dp(*d, 3, 0x04, {3}, &ctx), "running_state", "cool"),
          "w6_h5: Engo running_state heat / cool unchanged");
}

// ── H6: applicationVersion in the matcher (HOBEIAN ZG-101Z/D), U86KCJ-ZP raw frames ──
void w6_h6_app_version() {
    const PreparedDefinition* v145 = find_definition("TS004F", "_TZ3000_abrsvsou", all(), {}, 145);
    const PreparedDefinition* v66 = find_definition("TS004F", "_TZ3000_abrsvsou", all(), {}, 66);
    const PreparedDefinition* unk = find_definition("TS004F", "_TZ3000_abrsvsou", all(), {}, -1);
    const PreparedDefinition* old = resolve("TS004F", "_TZ3000_abrsvsou");
    check(is(v145, "ZG-101Z/D") && is(v66, "ZG-101ZD") && is(unk, "ZG-101ZD") && is(old, "ZG-101ZD"),
          "w6_h6: TS004F _TZ3000_abrsvsou app version 145 -> ZG-101Z/D, else ZG-101ZD (z2m)");
    check(is(find_definition("TS004F", "_TZ3000_402vrq2i", all(), {}, 145), "ZG-101ZD"),
          "w6_h6: another ZG-101ZD id with version 145 stays ZG-101ZD");
    if (v145 && is(v145, "ZG-101Z/D")) {
        const Expose* a = find_expose(*v145, "action");
        check(a && a->enum_count == 2 && !std::strcmp(a->enum_values[0], "rotate_left") &&
                  exp_is(*v145, "operation_mode", ExposeType::Enum, Access::StateSet) && find_expose(*v145, "battery"),
              "w6_h6: ZG-101Z/D exposes action (rotate_left / rotate_right), operation_mode, battery");
    }
    // U86KCJ-ZP: fzLocal.scenes_recall_scene_65029 — scene_<last byte> (HY0017), scene_<first byte> (005f0c3b).
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* hy = find_definition("HY0017", nullptr, all());
    const PreparedDefinition* f5 = find_definition("005f0c3b", nullptr, all());
    check(is(hy, "U86KCJ-ZP") && is(f5, "U86KCJ-ZP"), "w6_h6: U86KCJ-ZP resolves for HY0017 and 005f0c3b");
    if (hy && f5) {
        // Only cluster-specific frames reach z2m as `raw` (W6-H2, review M7): a global frame on 65029 parses to an
        // attributeReport there, whose data is no buffer — no scene.
        check(r_str(dispatch_zcl(*hy, 0xFE05, 1, {0x01, 0x10, 0x00, 0x05}, ctx), "action", "scene_5") &&
                  r_str(dispatch_zcl(*hy, 0xFE05, 1, {0x11, 0x11, 0x00, 0x03}, ctx), "action", "scene_3") &&
                  r_str(dispatch_zcl(*f5, 0xFE05, 1, {0x01, 0x00, 0x00, 0x00}, ctx), "action", "scene_1"),
              "w6_h6: U86KCJ-ZP cluster 65029 cluster-specific frames -> scene_N");
        check(!dispatch_zcl(*hy, 0xFE05, 1, {0x18, 0x11, 0x0A, 0x00, 0x00, 0x20, 0x03}, ctx).merged.find("action") &&
                  !dispatch_zcl(*f5, 0xFE05, 1, {0x04, 0x00, 0x00, 0x00, 0x00}, ctx).merged.find("action"),
              "w6_h2 (M7): U86KCJ-ZP global frames on 65029 publish no scene");
        check(!dispatch_zcl(*hy, 0x0006, 1, {0x01, 0x12, 0x01}, ctx).merged.find("action"),
              "w6_h6: U86KCJ-ZP: frames of other clusters publish no scene");
        const PreparedDefinition* gen = find_definition("TS0026", nullptr, all());
        (void)gen;
    }
}

// ── H8 + T7c3 I1 / M6: z2m's retransmit filter — the last 5 TSNs per device, each for 10 s, not re-armed ──
void w6_h8_dedup() {
    DeviceRuntimeState st{};
    check(!already_processed(st, 1, 7, 1000) && already_processed(st, 1, 7, 6000) && already_processed(st, 1, 7, 10900) &&
              !already_processed(st, 1, 7, 11000),
          "w6_h8: same TSN within 10 s dropped (not re-armed), counted again at 10 s");
    st = DeviceRuntimeState{};
    check(!already_processed(st, 1, 7, 0) && !already_processed(st, 2, 7, 10),
          "w6_h8: the same TSN from another endpoint is new (z2m keys device + endpoint)");
    st = DeviceRuntimeState{};
    for (std::uint8_t t = 1; t <= 5; ++t) already_processed(st, 1, t, t * 100u);
    check(already_processed(st, 1, 1, 700) && !already_processed(st, 1, 6, 800) && !already_processed(st, 1, 1, 900),
          "w6_h8: five TSNs kept; a sixth pushes the oldest out");
    // MakeGood energy (T7c3 I1 / M6): A, B, A' interleaved; A' 5 s later dropped; a new TSN after 10 s counted.
    RuntimeContext& ctx = test_ctx();
    static RuntimeStore<2> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    ctx.now_ms = t7c3_now;
    const PreparedDefinition* gpo = resolve("TS0601", "_TZE200_lq0ffndf");
    if (!is(gpo, "MG-GPO02Z")) { check(false, "w6_h8: MG-GPO02Z resolves"); return; }
    g_t7c3_now = 100000;
    const auto a = t7c3_tuya_dp(*gpo, 7, 20, {0x00, 0x00, 0x00, 0xFA}, ctx);   // 250 Wh
    g_t7c3_now = 100500;
    const auto b = t7c3_tuya_dp(*gpo, 9, 20, {0x00, 0x00, 0x00, 0x0A}, ctx);   // another report
    g_t7c3_now = 105000;
    const auto a2 = t7c3_tuya_dp(*gpo, 7, 20, {0x00, 0x00, 0x00, 0xFA}, ctx);  // resend of A, 5 s later
    g_t7c3_now = 111000;
    const auto a3 = t7c3_tuya_dp(*gpo, 7, 20, {0x00, 0x00, 0x00, 0x05}, ctx);  // TSN 7 again after 10 s: new
    check(r_float(a, "energy", 0.25) && r_float(b, "energy", 0.26) && !a2.merged.find("energy") && a2.any_matched &&
              r_float(a3, "energy", 0.265),
          "w6_h8: MakeGood — A, B, A' (5 s) counted once; the TSN again after 10 s is a new report");
    ctx.store = nullptr;
    ctx.store_get = nullptr;
}

// ── H9: per-endpoint light level memory (a multi-endpoint dimmer fades each endpoint on its own) ──
std::vector<std::pair<std::string, std::string>> g_h9_kept;
bool h9_kept(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const auto& [k, v] : g_h9_kept)
        if (k == key && v.size() + 1 <= cap) { std::memcpy(out, v.c_str(), v.size() + 1); return true; }
    return false;
}
void w6_h9_level_memory() {
    const PreparedDefinition* d = named("SM309-S-2CH");
    if (!d || d->endpoint_map_count < 2) { check(false, "w6_h9: SM309-S-2CH two-channel dimmer registered"); return; }
    RuntimeContext& ctx = test_ctx();
    static RuntimeStore<2> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    ctx.state_text = h9_kept;
    const EndpointLabel l1 = d->endpoint_map[0], l2 = d->endpoint_map[1];
    g_h9_kept = {{std::string("state_") + l1.label, "ON"}, {std::string("brightness_") + l1.label, "200"},
                 {std::string("state_") + l2.label, "ON"}, {std::string("brightness_") + l2.label, "120"}};
    // OFF with a transition on channel 2: moveToLevelWithOnOff 0, 1 s, remembering 120 for that channel.
    ctx.tz_endpoint = l2.endpoint;
    ctx.transition_ds = 10;
    const Encoded off2 = encode(*d, "state", str("OFF"), ctx);
    ctx.transition_ds = kTransitionUnset;
    bytes_are(off2, {0x11, 0x00, 0x04, 0x00, 0x0A, 0x00, 0x00, 0x00}, "w6_h9: channel 2 OFF + transition -> fade to 0");
    check(off2.r.cluster_id == 0x0008, "w6_h9: the fade goes through genLevelCtrl");
    g_h9_kept[2].second = "OFF";
    // Channel 1 ON: plain On (nothing remembered there).
    ctx.tz_endpoint = l1.endpoint;
    bytes_are(encode(*d, "state", str("ON"), ctx), {0x11, 0x00, 0x01}, "w6_h9: channel 1 ON stays a plain On");
    // Channel 2 ON: back to its own 120 through the level (z2m turnedOffWithTransition).
    ctx.tz_endpoint = l2.endpoint;
    bytes_are(encode(*d, "state", str("ON"), ctx), {0x11, 0x00, 0x04, 0x78, 0x00, 0x00, 0x00, 0x00},
              "w6_h9: channel 2 ON restores its own level 120");
    ctx.tz_endpoint = 0;
    ctx.state_text = nullptr;
    ctx.store = nullptr;
    ctx.store_get = nullptr;
    g_h9_kept.clear();
}

// ── T7c3 fix round 1: M1 inching rounding (Math.round(Number((t * 2).toFixed(1)))) ──
void w6_h_t7c3_fix1() {
    RuntimeContext& ctx = t6b_ctx();
    g_t6b_kept = {};
    const PreparedDefinition* basic = named("BASIC-ZB1GSP");
    if (!basic) { check(false, "w6_h t7c3 fix1: BASIC-ZB1GSP registered"); return; }
    using B = std::vector<std::uint8_t>;
    // 0.73 s: z2m (1.46).toFixed(1) = 1.5 → 2 half seconds (1.0 s); a plain round of 1.46 gives 1.
    bytes_are(encode(*basic, "inching_control_set", str("{\"inching_time\":0.73}"), ctx),
              B{0x05, 0x86, 0x12, 0x00, 0x01, 0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x02, 0x00, 0x00, 0x00, 0x12},
              "w6_h t7c3 fix1 M1: inching_time 0.73 -> 2 half seconds (z2m rounds twice)");
    bytes_are(encode(*basic, "inching_control_set", str("{\"inching_time\":10.3}"), ctx),
              B{0x05, 0x86, 0x12, 0x00, 0x01, 0x01, 0x17, 0x07, 0x80, 0x81, 0x00, 0x15, 0x00, 0x00, 0x00, 0x05},
              "w6_h t7c3 fix1 M1: inching_time 10.3 -> 21 half seconds (unchanged)");
}

// ── H7 measurement: the generic ZCL writers whose behaviour each proposed write rule would change ──
void w6_h7_blast_radius() {
    using generic::ZclWriteSpec;
    std::size_t range = 0, lookup = 0;
    std::FILE* f = std::getenv("ZHC_H7_BLAST") ? std::fopen(std::getenv("ZHC_H7_BLAST"), "w") : nullptr;
    for (const PreparedDefinition* d : registries()) {
        for (std::size_t i = 0; d->to_zigbee && i < d->to_zigbee_count; ++i) {
            const TzConverter* t = d->to_zigbee[i];
            if (!t || t->fn != &generic::tz_zcl_write_attr || !t->user_config) continue;
            const auto* s = static_cast<const ZclWriteSpec*>(t->user_config);
            const bool integer = s->attr_type != 0x39 && s->attr_type != 0x10;
            if (s->lookup) ++lookup;
            else if (integer) ++range;
            if (f) std::fprintf(f, "%s\t%s\t%s\t0x%02X\t%s\n", s->lookup ? "lookup" : integer ? "int" : "other",
                                d->model ? d->model : "?", s->key ? s->key : "?", s->attr_type,
                                s->multiplier != 1 ? "scaled" : "unscaled");
        }
    }
    if (f) std::fclose(f);
    std::printf("w6_h7 blast radius (tz_zcl_write_attr keys in registered defs): int no-lookup %zu, lookup %zu\n", range,
                lookup);
}
