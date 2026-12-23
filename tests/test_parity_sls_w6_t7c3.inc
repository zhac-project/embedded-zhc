// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-T7c3 — the last library items of the round (included by test_parity_sls_w6.cpp, after the T7b5 rows).
// Wire bytes and values from z2m v26.139.0 sources and herdsman 11.3.0.

// ── OS_Thermostat_r01 / rK1 / r0b: m.thermostat names (ruling W6-T7b5) ──
void w6_t7c3_os_thermostat() {
    RuntimeContext& ctx = test_ctx();
    char what[160];
    for (const char* m : {"OS_Thermostat_r01", "OS_Thermostat_rK1", "OS_Thermostat_r0b"}) {
        const PreparedDefinition* d = named(m);
        std::snprintf(what, sizeof what, "w6_t7c3 %s: occupied_heating_setpoint expose, no current_heating_setpoint", m);
        if (!d) { check(false, what); continue; }
        check(exp_is(*d, "occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet) &&
                  !find_expose(*d, "current_heating_setpoint"),
              what);
        // fz.thermostat: occupiedHeatingSetpoint 2150 → 21.5; systemMode 4 → "heat" (constants.thermostatSystemModes).
        const DispatchResult rs = dispatch_zcl(*d, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), ctx);
        const DispatchResult rm = dispatch_zcl(*d, 0x0201, 1, report(0x001C, 0x30, {4}), ctx);
        std::snprintf(what, sizeof what, "w6_t7c3 %s: fz.thermostat occupied_heating_setpoint 21.5, system_mode heat", m);
        check(r_num(rs, "occupied_heating_setpoint", 21.5) && !rs.merged.find("current_heating_setpoint") &&
                  r_str(rm, "system_mode", "heat"),
              what);
        // tz.thermostat_occupied_heating_setpoint: round((21.3 * 2).toFixed(1)) / 2 = 21.5 → 2150.
        std::snprintf(what, sizeof what, "w6_t7c3 %s: occupied_heating_setpoint 21.3 -> 0x0012 = 2150 (half degree)", m);
        bytes_are(encode(*d, "occupied_heating_setpoint", real(21.3f), ctx), {0x10, 0x00, 0x02, 0x12, 0x00, 0x29, 0x66, 0x08},
                  what);
        std::snprintf(what, sizeof what, "w6_t7c3 %s: old key current_heating_setpoint still writes", m);
        check(encode(*d, "current_heating_setpoint", real(21.f), ctx).r.ok, what);
    }
}

// ── SONOFF SWV-ZF2 / SWV-ZFE / SWV-ZNE: z2m's composites (sonoff.ts seasonalWateringAdjustment, valveAlarmSettings,
// irrigationScheduleStatus) instead of the flat keys ──
std::string t7c3_text(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str ? v->str : "";
}
bool t7c3_text_is(const DispatchResult& r, const char* key, const char* want) {
    const std::string t = t7c3_text(r, key);
    const bool ok = t == want;
    if (!ok) std::printf("  %s: got [%s]\n", key, t.c_str());
    return ok;
}
void w6_t7c3_swv() {
    constexpr Access S = Access::State, SW = Access::StateSet;
    const PreparedDefinition* zf2 = named("SWV-ZF2");
    const PreparedDefinition* zfe = named("SWV-ZFE");
    const PreparedDefinition* zne = named("SWV-ZNE");
    if (!zf2 || !zfe || !zne) { check(false, "w6_t7c3 swv: SWV-ZF2 / ZFE / ZNE registered"); return; }
    check(exposes_all(zf2, {{"irrigation_schedule_status_1", S}, {"irrigation_schedule_status_2", S},
                            {"actual_irrigation_amount_1", S}, {"actual_irrigation_amount_2", S},
                            {"seasonal_watering_adjustment", SW}, {"valve_alarm_settings", SW}}, "SWV-ZF2") &&
              !find_expose(*zf2, "january") && !find_expose(*zf2, "schedule_status_1") &&
              !find_expose(*zf2, "enable_alarm_water_leak") && !find_expose(*zf2, "alarm_water_leak_duration"),
          "w6_t7c3 swv: SWV-ZF2 composites, flat keys gone");
    check(exposes_all(zfe, {{"irrigation_schedule_status", S}, {"actual_irrigation_amount", S},
                            {"seasonal_watering_adjustment", SW}, {"valve_alarm_settings", SW}}, "SWV-ZFE") &&
              exposes_all(zne, {{"irrigation_schedule_status", S}, {"seasonal_watering_adjustment", SW}}, "SWV-ZNE") &&
              !find_expose(*zne, "valve_alarm_settings") && !find_expose(*zne, "december") &&
              !find_expose(*zfe, "schedule_mode") && !find_expose(*zfe, "december"),
          "w6_t7c3 swv: SWV-ZFE / SWV-ZNE composites");
    RuntimeContext& ctx = t6b_ctx();
    g_t6b_kept = {};
    // seasonalWateringAdjustment 0x501E: array[i] / 10 per month.
    const std::vector<std::uint8_t> sw_frame = report(0x501E, 0x48, {0x20, 0x0C, 0x00, 10, 20, 5, 10, 10, 10, 10, 10,
                                                                     10, 10, 10, 12});
    const char* sw_want = "\x1D{\"january\":1,\"february\":2,\"march\":0.5,\"april\":1,\"may\":1,\"june\":1,\"july\":1,"
                          "\"august\":1,\"september\":1,\"october\":1,\"november\":1,\"december\":1.2}";
    check(t7c3_text_is(dispatch_zcl(*zf2, 0xFC11, 1, sw_frame, ctx), "seasonal_watering_adjustment", sw_want) &&
              t7c3_text_is(dispatch_zcl(*zne, 0xFC11, 1, sw_frame, ctx), "seasonal_watering_adjustment", sw_want) &&
              !dispatch_zcl(*zf2, 0xFC11, 1, sw_frame, ctx).merged.find("january") &&
              !dispatch_zcl(*zf2, 0xFC11, 1, report(0x501E, 0x48, {0x20, 0x0B, 0x00, 10, 20, 5, 10, 10, 10, 10, 10, 10,
                                                                    10, 10}), ctx).merged.find("seasonal_watering_adjustment"),
          "w6_t7c3 swv: seasonal_watering_adjustment report (one object; < 12 months nothing)");
    // Write: Math.round(clamp(Number(v), 0.1, 2) * 10) per month; a month not written comes from the kept object, else
    // z2m's 1 (Number(undefined) is not finite).
    using B = std::vector<std::uint8_t>;
    const B sw_head = {0x10, 0x00, 0x02, 0x1E, 0x50, 0x48, 0x20, 0x0C, 0x00};
    auto sw_bytes = [&](std::initializer_list<std::uint8_t> m) { B b = sw_head; b.insert(b.end(), m); return b; };
    bytes_are(encode(*zf2, "seasonal_watering_adjustment", str("{\"march\":1.5,\"april\":5,\"may\":\"0.05\",\"june\":1.25}"),
                     ctx), sw_bytes({10, 10, 15, 20, 1, 13, 10, 10, 10, 10, 10, 10}),
              "w6_t7c3 swv: seasonal write, months not given = 1, clamped, numeric text, half up");
    g_t6b_kept = {{"seasonal_watering_adjustment", std::string("\x1D") + "{\"january\":2,\"february\":0.5,\"march\":1,"
                   "\"april\":1,\"may\":1,\"june\":1,\"july\":1,\"august\":1,\"september\":1,\"october\":1,\"november\":1,"
                   "\"december\":1.8}"}};
    bytes_are(encode(*zne, "seasonal_watering_adjustment", str("{\"march\":1.5}"), ctx),
              sw_bytes({20, 5, 15, 10, 10, 10, 10, 10, 10, 10, 10, 18}), "w6_t7c3 swv: seasonal write merged over the kept object");
    check(!encode(*zf2, "seasonal_watering_adjustment", str("{\"may\":null}"), ctx).r.ok &&
              !encode(*zf2, "seasonal_watering_adjustment", str("{\"may\":true}"), ctx).r.ok &&
              !encode(*zf2, "seasonal_watering_adjustment", str("{\"may\":\"abc\"}"), ctx).r.ok &&
              !encode(*zf2, "seasonal_watering_adjustment", str("[1]"), ctx).r.ok &&
              !encode(*zf2, "seasonal_watering_adjustment", str("{\"may\":"), ctx).r.ok &&
              !encode(*zf2, "seasonal_watering_adjustment", num(1), ctx).r.ok &&
              !encode(*zf2, "january", real(1.5f), ctx).r.ok,
          "w6_t7c3 swv: seasonal write refuses null / bool / text / non-objects; the flat month key is gone");
    g_t6b_kept = {};
    // valveAlarmSettings 0x5020: bits 0 / 1 / 3, durations.
    check(t7c3_text_is(dispatch_zcl(*zf2, 0xFC11, 1, report(0x5020, 0x48, {0x20, 0x04, 0x00, 0x0B, 5, 2, 0}), ctx),
                       "valve_alarm_settings",
                       "\x1D{\"enable_alarm_water_shortage\":true,\"enable_alarm_water_leak\":true,"
                       "\"enable_water_shortage_auto_close\":true,\"alarm_water_shortage_duration\":5,"
                       "\"alarm_water_leak_duration\":2}") &&
              t7c3_text_is(dispatch_zcl(*zfe, 0xFC11, 1, report(0x5020, 0x48, {0x20, 0x04, 0x00, 0x02, 1, 3, 0}), ctx),
                           "valve_alarm_settings",
                           "\x1D{\"enable_alarm_water_shortage\":false,\"enable_alarm_water_leak\":true,"
                           "\"enable_water_shortage_auto_close\":false,\"alarm_water_shortage_duration\":1,"
                           "\"alarm_water_leak_duration\":3}") &&
              !dispatch_zcl(*zf2, 0xFC11, 1, report(0x5020, 0x48, {0x20, 0x03, 0x00, 0x0B, 5, 2}), ctx)
                   .merged.find("valve_alarm_settings"),
          "w6_t7c3 swv: valve_alarm_settings report (one object; < 4 bytes nothing)");
    const B al_head = {0x10, 0x00, 0x02, 0x20, 0x50, 0x48, 0x20, 0x04, 0x00};
    auto al_bytes = [&](std::initializer_list<std::uint8_t> m) { B b = al_head; b.insert(b.end(), m); return b; };
    bytes_are(encode(*zf2, "valve_alarm_settings", str("{\"enable_alarm_water_shortage\":true,\"enable_alarm_water_leak\":"
                     "false,\"enable_water_shortage_auto_close\":1,\"alarm_water_shortage_duration\":5,"
                     "\"alarm_water_leak_duration\":\"2.7\"}"), ctx), al_bytes({0x09, 5, 2, 0}),
              "w6_t7c3 swv: valve alarm write (JS truthiness, Uint8 cut)");
    bytes_are(encode(*zfe, "valve_alarm_settings", str("{\"enable_alarm_water_leak\":true}"), ctx), al_bytes({0x02, 0, 0, 0}),
              "w6_t7c3 swv: valve alarm write, nothing kept: z2m's false / 0");
    g_t6b_kept = {{"valve_alarm_settings", "\x1D{\"enable_alarm_water_shortage\":true,\"enable_alarm_water_leak\":false,"
                   "\"enable_water_shortage_auto_close\":false,\"alarm_water_shortage_duration\":5,"
                   "\"alarm_water_leak_duration\":2}"}};
    bytes_are(encode(*zf2, "valve_alarm_settings", str("{\"enable_alarm_water_leak\":true}"), ctx), al_bytes({0x03, 5, 2, 0}),
              "w6_t7c3 swv: valve alarm write merged over the kept object");
    check(!encode(*zf2, "valve_alarm_settings", str("{\"alarm_water_leak_duration\":null}"), ctx).r.ok &&
              !encode(*zf2, "valve_alarm_settings", str("{\"alarm_water_leak_duration\":true}"), ctx).r.ok &&
              !encode(*zf2, "valve_alarm_settings", str("{\"alarm_water_leak_duration\":\"x\"}"), ctx).r.ok &&
              !encode(*zf2, "valve_alarm_settings", str("{\"alarm_water_leak_duration\":-1}"), ctx).r.ok &&
              !encode(*zf2, "valve_alarm_settings", str("{\"alarm_water_leak_duration\":256}"), ctx).r.ok &&
              !encode(*zf2, "valve_alarm_settings", str("[]"), ctx).r.ok &&
              !encode(*zne, "valve_alarm_settings", str("{\"enable_alarm_water_leak\":true}"), ctx).r.ok &&
              !encode(*zf2, "enable_alarm_water_leak", yes(), ctx).r.ok,
          "w6_t7c3 swv: valve alarm write refusals (null / bool / text / range / array; ZNE none; flat key gone)");
    g_t6b_kept = {};
    // irrigationScheduleStatus 0x501F (host UTC+1): running on outlet 2, start on outlet 1.
    const auto run = dispatch_zcl(*zf2, 0xFC11, 2, report(0x501F, 0x48, {0x20, 0x15, 0x00, 0x02, 0x03, 0x00, 0x01, 0x32,
        0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x32, 0xAA, 0x6C, 0x20, 0x01, 0x00, 0x64, 0x00, 0x32}), ctx);
    check(t7c3_text_is(run, "irrigation_schedule_status_2", "\x1D{\"schedule_status\":\"running\",\"schedule_index\":3,"
                       "\"schedule_type\":\"automatic\",\"irrigation_mode\":\"capacity\",\"start_time\":"
                       "\"2026-12-08T06:00:00+01:00\",\"expected_end_time\":\"2026-12-08T07:30:00+01:00\","
                       "\"actual_end_time\":\"2026-12-08T07:20:00+01:00\",\"irrigation_amount_unit\":\"liter\","
                       "\"expected_irrigation_amount\":100,\"actual_irrigation_amount\":50}") &&
              r_num(run, "actual_irrigation_amount_2", 50) && !run.merged.find("schedule_status_2"),
          "w6_t7c3 swv: irrigation_schedule_status_2 running (object) + actual_irrigation_amount_2");
    const auto st = dispatch_zcl(*zf2, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x0F, 0x00, 0x00, 0x01, 0x01, 0x07, 0x32,
        0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x00, 0x00, 0x0A}), ctx);
    check(t7c3_text_is(st, "irrigation_schedule_status_1", "\x1D{\"schedule_status\":\"start\",\"schedule_index\":1,"
                       "\"schedule_type\":\"manual\",\"irrigation_mode\":\"duration\",\"start_time\":"
                       "\"2026-12-08T06:00:00+01:00\",\"expected_end_time\":\"2026-12-08T07:30:00+01:00\","
                       "\"actual_end_time\":null,\"irrigation_amount_unit\":\"us_gallon\","
                       "\"expected_irrigation_amount\":10,\"actual_irrigation_amount\":null}") &&
              !st.merged.find("actual_irrigation_amount_1"),
          "w6_t7c3 swv: irrigation_schedule_status_1 start (nulls as z2m)");
    const auto zn = dispatch_zcl(*zne, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x15, 0x00, 0x02, 0x03, 0x05, 0x01, 0x32,
        0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x32, 0xAA, 0x6C, 0x20, 0x01, 0x00, 0x64, 0x00, 0x32}), ctx);
    check(t7c3_text_is(zn, "irrigation_schedule_status", "\x1D{\"schedule_status\":\"running\",\"schedule_index\":3,"
                       "\"irrigation_mode\":\"duration\",\"start_time\":\"2026-12-08T06:00:00+01:00\","
                       "\"expected_end_time\":\"2026-12-08T07:30:00+01:00\",\"actual_end_time\":"
                       "\"2026-12-08T07:20:00+01:00\"}") &&
              !zn.merged.find("actual_irrigation_amount"),
          "w6_t7c3 swv: SWV-ZNE schedule status (no type 5, no flow fields)");
    check(!dispatch_zcl(*zf2, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x07, 0x32, 0xAA,
              0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x00, 0x00}), ctx).merged.find("irrigation_schedule_status_1") &&
              !dispatch_zcl(*zf2, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x0F, 0x00, 0x04, 0x01, 0x01, 0x07, 0x32, 0xAA,
              0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x00, 0x00, 0x0A}), ctx).merged.find("irrigation_schedule_status_1"),
          "w6_t7c3 swv: short frame / unknown status publish nothing");
    ctx.wall_clock = nullptr;
    const auto nc = dispatch_zcl(*zfe, 0xFC11, 1, report(0x501F, 0x48, {0x20, 0x0F, 0x00, 0x03, 0x01, 0x01, 0x00, 0x32,
        0xAA, 0x59, 0x60, 0x32, 0xAA, 0x6E, 0x78, 0x01, 0x00, 0x0A}), ctx);
    check(t7c3_text_is(nc, "irrigation_schedule_status", "\x1D{\"schedule_status\":\"standby\",\"schedule_index\":1,"
                       "\"schedule_type\":\"manual\",\"irrigation_mode\":\"duration\",\"actual_end_time\":null,"
                       "\"irrigation_amount_unit\":\"liter\",\"expected_irrigation_amount\":10,"
                       "\"actual_irrigation_amount\":null}"),
          "w6_t7c3 swv: no host clock: times left out");
    ctx.state_text = nullptr;
}

// ── SONOFF eWeLink composites: detach_relay_mode (detachRelayModeControl), inching_control_set (inchingControlSet),
// power_protector (localFastSceneConfiguration) — z2m objects instead of the flat keys ──
void w6_t7c3_sonoff_composites() {
    constexpr Access W = Access::Set, SW = Access::StateSet;
    RuntimeContext& ctx = t6b_ctx();
    g_t6b_kept = {};
    static RuntimeStore<2> store;
    store.reset(0);
    store.reset(1);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    using B = std::vector<std::uint8_t>;
    char what[160];
    for (const char* m : {"ZBM5-2C-120", "ZBM5-3C-120", "MINI-ZB2GS", "MINI-ZB2GS-L", "MINI-ZB1GSP"}) {
        const PreparedDefinition* d = named(m);
        std::snprintf(what, sizeof what, "w6_t7c3 %s: detach_relay_mode composite (no detach_relay_outletN)", m);
        check(d && exposes_all(d, {{"detach_relay_mode", SW}}, m) && !find_expose(*d, "detach_relay_outlet1") &&
                  !encode(*d, "detach_relay_outlet1", yes(), ctx).r.ok,
              what);
    }
    const PreparedDefinition* z3 = named("ZBM5-3C-120");
    const PreparedDefinition* gs2 = named("MINI-ZB2GS");
    const PreparedDefinition* gsp = named("MINI-ZB1GSP");
    const PreparedDefinition* gp = named("MINI-ZB1GP");
    const PreparedDefinition* basic = named("BASIC-ZB1GSP");
    const PreparedDefinition* s61 = named("S61SZBTPB");
    if (!z3 || !gs2 || !gsp || !gp || !basic || !s61) { check(false, "w6_t7c3 sonoff composites: defs registered"); return; }
    // fz: all three outlets, ENABLE / DISABLE (z2m publishes outlet3 whatever the relay count).
    check(t7c3_text_is(dispatch_zcl(*z3, 0xFC11, 1, report(0x0019, 0x18, {0x05}), ctx), "detach_relay_mode",
                       "\x1D{\"detach_relay_outlet1\":\"ENABLE\",\"detach_relay_outlet2\":\"DISABLE\","
                       "\"detach_relay_outlet3\":\"ENABLE\"}") &&
              t7c3_text_is(dispatch_zcl(*gsp, 0xFC11, 1, report(0x0019, 0x18, {0x00}), ctx), "detach_relay_mode",
                           "\x1D{\"detach_relay_outlet1\":\"DISABLE\",\"detach_relay_outlet2\":\"DISABLE\","
                           "\"detach_relay_outlet3\":\"DISABLE\"}"),
          "w6_t7c3: detach_relay_mode report");
    // tz: writeAttributes detachRelayMode2 BITMAP8, default response on. A written outlet: ENABLE / DISABLE (or a
    // Bool); one left out is cleared (z2m: a bit is set only for value[outlet] === "ENABLE", sonoff.ts:5204-5218; SONOFF +
    // MiBoxer parity task 6 — it used to keep the last bitmap known).
    const B d1 = {0x00, 0x00, 0x02, 0x19, 0x00, 0x18, 0x01};
    ctx.device_index = 1;   // nothing known
    bytes_are(encode(*gs2, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"ENABLE\",\"detach_relay_outlet2\":"
                                                    "\"DISABLE\"}"), ctx), d1, "w6_t7c3: detach_relay_mode write, outlet 2 off");
    ctx.device_index = 0;
    dispatch_zcl(*gs2, 0xFC11, 1, report(0x0019, 0x18, {0x02}), ctx);   // outlet 2 detached
    bytes_are(encode(*gs2, "detach_relay_mode", str("{\"detach_relay_outlet1\":true}"), ctx),
              B{0x00, 0x00, 0x02, 0x19, 0x00, 0x18, 0x01}, "w6_t7c3: detach_relay_mode write clears the reported outlet 2 it leaves out");
    bytes_are(encode(*z3, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"DISABLE\",\"detach_relay_outlet2\":"
                                                   "\"DISABLE\",\"detach_relay_outlet3\":\"ENABLE\"}"), ctx),
              B{0x00, 0x00, 0x02, 0x19, 0x00, 0x18, 0x04}, "w6_t7c3: ZBM5-3C detach outlet 3");
    check(!encode(*gs2, "detach_relay_mode", str("{\"detach_relay_outlet1\":\"maybe\"}"), ctx).r.ok &&
              !encode(*gs2, "detach_relay_mode", str("{\"detach_relay_outlet1\":1}"), ctx).r.ok &&
              !encode(*gs2, "detach_relay_mode", str("[\"ENABLE\"]"), ctx).r.ok &&
              !encode(*gs2, "detach_relay_mode", str("ENABLE"), ctx).r.ok,
          "w6_t7c3: detach_relay_mode refuses unknown words, arrays, plain text");
    // inching_control_set (Set): protocolData 0x01, code 0x1286, [01 17 07 80 mode ch time_lo time_hi 00 00 xor].
    for (const PreparedDefinition* d : {basic, s61, gsp}) {
        std::snprintf(what, sizeof what, "w6_t7c3 %s: inching_control_set composite (no flat inching keys)", d->model);
        check(exposes_all(d, {{"inching_control_set", W}}, d->model) && !find_expose(*d, "inching_time") &&
                  !find_expose(*d, "inching_control") && !encode(*d, "inching_time", num(10), ctx).r.ok,
              what);
    }
    auto inch = [](std::uint8_t mode, std::uint8_t lo, std::uint8_t hi, std::uint8_t x) {
        return B{0x05, 0x86, 0x12, 0x00, 0x01, 0x01, 0x17, 0x07, 0x80, mode, 0x00, lo, hi, 0x00, 0x00, x};
    };
    bytes_are(encode(*basic, "inching_control_set", str("{\"inching_control\":\"ENABLE\",\"inching_time\":10,"
                                                         "\"inching_mode\":\"ON\"}"), ctx), inch(0x81, 0x14, 0, 0x04),
              "w6_t7c3: inching_control_set 10 s, enabled, ON");
    bytes_are(encode(*basic, "inching_control_set", str("{}"), ctx), inch(0x81, 0, 0, 0x10),
              "w6_t7c3: inching_control_set {} = z2m's enabled / ON / 0");
    bytes_are(encode(*gsp, "inching_control_set", str("{\"inching_time\":\"10.3\",\"inching_control\":true}"), ctx),
              inch(0x81, 0x15, 0, 0x05), "w6_t7c3: inching time 10.3 s -> 21 half seconds");
    g_t6b_kept = {{"inching_control_set", "{\"inching_control\":\"DISABLE\",\"inching_time\":10,\"inching_mode\":\"ON\"}"}};
    bytes_are(encode(*basic, "inching_control_set", str("{\"inching_mode\":\"OFF\"}"), ctx), inch(0x00, 0x14, 0, 0x85),
              "w6_t7c3: inching_control_set merged over the kept object");
    g_t6b_kept = {};
    check(!encode(*basic, "inching_control_set", str("{\"inching_time\":3600}"), ctx).r.ok &&
              encode(*gsp, "inching_control_set", str("{\"inching_time\":3600}"), ctx).r.ok &&
              !encode(*basic, "inching_control_set", str("{\"inching_time\":0.2}"), ctx).r.ok &&
              !encode(*basic, "inching_control_set", str("{\"inching_time\":\"x\"}"), ctx).r.ok &&
              !encode(*basic, "inching_control_set", str("{\"inching_control\":\"maybe\"}"), ctx).r.ok &&
              !encode(*basic, "inching_control_set", str("{\"inching_mode\":null}"), ctx).r.ok &&
              !encode(*basic, "inching_control_set", str("[]"), ctx).r.ok,
          "w6_t7c3: inching_control_set ranges and refusals");
    // power_protector (STATE_SET): localFastSceneConfiguration 0x7016, scene type 2.
    check(exposes_all(gsp, {{"power_protector", SW}}, "MINI-ZB1GSP") && exposes_all(gp, {{"power_protector", SW}}, "MINI-ZB1GP") &&
              !find_expose(*gsp, "max_current_protect") && !find_expose(*gp, "min_voltage_protect") &&
              !find_expose(*gsp, "auto_recovery") && !encode(*gsp, "max_current_protect", num(12), ctx).r.ok,
          "w6_t7c3: power_protector composite (no flat keys)");
    const std::vector<std::uint8_t> scene = report(0x7016, 0x48, {0x20, 0x19, 0x00, 0x00, 0x01, 0x01, 0x02, 0x14,
        0x01, 0x10, 0x27, 0x00, 0x00, 0x80, 0x84, 0x1E, 0x00, 0x01, 0x90, 0xD0, 0x03, 0x80, 0xA0, 0x86, 0x01, 0x00, 0x00, 0x01});
    check(t7c3_text_is(dispatch_zcl(*gsp, 0xFC11, 1, scene, ctx), "power_protector",
                       "\x1D{\"max_current_protect\":10,\"max_power_protect\":2000,\"max_voltage_protect_enabled\":true,"
                       "\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,\"min_voltage_protect\":100,"
                       "\"external_switch_only_recovery\":true,\"auto_recovery\":false}") &&
              t7c3_text_is(dispatch_zcl(*gp, 0xFC11, 1, scene, ctx), "power_protector",
                           "\x1D{\"max_current_protect\":10,\"max_power_protect\":2000,\"max_voltage_protect_enabled\":true,"
                           "\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,\"min_voltage_protect\":100}"),
          "w6_t7c3: power_protector report (GSP with the switch fields, GP without)");
    const char* full = "{\"max_current_protect\":12,\"max_power_protect\":2000,\"max_voltage_protect_enabled\":true,"
                       "\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,\"min_voltage_protect\":100,"
                       "\"external_switch_only_recovery\":true,\"auto_recovery\":false}";
    const B pp = {0x10, 0x00, 0x02, 0x16, 0x70, 0x48, 0x20, 0x19, 0x00, 0x00, 0x01, 0x01, 0x02, 0x14, 0x01, 0xE0, 0x2E,
                  0x00, 0x00, 0x80, 0x84, 0x1E, 0x00, 0x01, 0x90, 0xD0, 0x03, 0x80, 0xA0, 0x86, 0x01, 0x00, 0x00, 0x01};
    B pp_gp = pp;
    pp_gp[23] = 0x00;
    bytes_are(encode(*gsp, "power_protector", str(full), ctx), pp, "w6_t7c3: power_protector write (GSP)");
    bytes_are(encode(*gp, "power_protector", str(full), ctx), pp_gp,
              "w6_t7c3: power_protector write (GP: switch fields from the kept object, else false)");
    check(!encode(*gsp, "power_protector", str("{\"max_current_protect\":12}"), ctx).r.ok &&
              !encode(*gp, "power_protector", str("{\"max_current_protect\":17,\"max_power_protect\":2000,"
                  "\"max_voltage_protect_enabled\":true,\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,"
                  "\"min_voltage_protect\":100}"), ctx).r.ok &&
              !encode(*gp, "power_protector", str("{\"max_current_protect\":\"12\",\"max_power_protect\":2000,"
                  "\"max_voltage_protect_enabled\":true,\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,"
                  "\"min_voltage_protect\":100}"), ctx).r.ok &&
              !encode(*gp, "power_protector", str("{\"max_current_protect\":12,\"max_power_protect\":2000,"
                  "\"max_voltage_protect_enabled\":1,\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,"
                  "\"min_voltage_protect\":100}"), ctx).r.ok &&
              !encode(*gsp, "power_protector", str("{\"max_current_protect\":12,\"max_power_protect\":2000,"
                  "\"max_voltage_protect_enabled\":true,\"max_voltage_protect\":250,\"min_voltage_protect_enabled\":false,"
                  "\"min_voltage_protect\":100}"), ctx).r.ok,
          "w6_t7c3: power_protector refuses a missing field, out of range, text numbers, non-bools (z2m throws)");
    ctx.state_text = nullptr;
    ctx.wall_clock = nullptr;
    ctx.store = nullptr;
    ctx.store_get = nullptr;
    ctx.device_index = 0;
}

// ── T7b5 fix round 1 (w6_t7b5-review.md I1, minors 1 / 2) ──
// A Tuya dataReport with its TSN (tuya_dp sends TSN 0).
DispatchResult t7c3_tuya_dp(const PreparedDefinition& d, std::uint8_t tsn, std::uint8_t dp, std::vector<std::uint8_t> data,
                            RuntimeContext& c) {
    const TuyaDpRecord rec{dp, 0x02, std::span<const std::uint8_t>(data.data(), data.size())};
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    msg.transaction_sequence = tsn;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), d, raw, c);
}
std::uint32_t g_t7c3_now = 1000;
std::uint32_t t7c3_now() { return g_t7c3_now; }
const char* g_t7c3_energy = nullptr;
bool t7c3_kept_energy(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (!g_t7c3_energy || std::strcmp(key, "energy") || std::strlen(g_t7c3_energy) >= cap) return false;
    std::strcpy(out, g_t7c3_energy);
    return true;
}
void w6_t7c3_t7b5_fix1() {
    RuntimeContext& ctx = test_ctx();
    static RuntimeStore<2> store;
    store.reset(0);
    store.reset(1);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.now_ms = t7c3_now;
    ctx.device_index = 0;
    const PreparedDefinition* gpo = resolve("TS0601", "_TZE200_lq0ffndf");
    const PreparedDefinition* au3 = resolve("TS0601", "_TZE200_4jvmbiph");
    const PreparedDefinition* au1 = resolve("TS0601", "_TZE200_xnwxmj8z");
    if (!is(gpo, "MG-GPO02Z") || !is(au3, "MG-AU03") || !is(au1, "MG-AU01ZLMV01-XX")) {
        check(false, "w6_t7c3 t7b5 fix1: MakeGood defs resolve");
        return;
    }
    // I1: z2m tuya.fz.datapoints drops a frame whose TSN it has just processed (hasAlreadyProcessedMessage).
    g_t7c3_now = 1000;
    const auto a = t7c3_tuya_dp(*gpo, 7, 20, {0x00, 0x00, 0x00, 0xFA}, ctx);   // 250 Wh
    g_t7c3_now = 1300;
    const auto b = t7c3_tuya_dp(*gpo, 7, 20, {0x00, 0x00, 0x00, 0xFA}, ctx);   // resent: same TSN
    g_t7c3_now = 1500;
    const auto c = t7c3_tuya_dp(*gpo, 8, 20, {0x00, 0x00, 0x00, 0x0A}, ctx);   // a new report
    g_t7c3_now = 5000;
    const auto e = t7c3_tuya_dp(*gpo, 8, 20, {0x00, 0x00, 0x00, 0x0A}, ctx);   // same TSN 3.5 s later: a resend (W6-H)
    check(r_float(a, "energy", 0.25) && !b.merged.find("energy") && b.any_matched && r_float(c, "energy", 0.26) &&
              !e.merged.find("energy") && e.any_matched,
          "w6_t7c3 t7b5 fix1: MakeGood energy — a resent frame (same TSN within 10 s) is added once");
    for (const PreparedDefinition* d : {au3, au1}) {
        ctx.device_index = 1;
        store.reset(1);
        g_t7c3_now = 9000;
        const auto x = t7c3_tuya_dp(*d, 3, 20, {0x00, 0x00, 0x00, 0x05}, ctx);
        const auto y = t7c3_tuya_dp(*d, 3, 20, {0x00, 0x00, 0x00, 0x05}, ctx);
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7c3 t7b5 fix1: %s energy resend dropped", d->model);
        check(r_float(x, "energy", 0.005) && !y.merged.find("energy"), what);
    }
    // Restart: the total is seeded once from the kept energy (shadow text), then counts on.
    ctx.device_index = 1;
    store.reset(1);
    ctx.state_text = t7c3_kept_energy;
    g_t7c3_energy = "12.34";
    g_t7c3_now = 20000;
    check(r_float(t7c3_tuya_dp(*gpo, 40, 20, {0x00, 0x00, 0x00, 0x05}, ctx), "energy", 12.345),
          "w6_t7c3 t7b5 fix1: MakeGood energy reseeded from the kept 12.34 kWh, + 5 Wh = 12.345");
    g_t7c3_energy = nullptr;
    ctx.state_text = nullptr;
    // Minor 2 (re-graded): a full 10-transition heat + cool schedule (z2m sends it: 66 bytes) — the library encodes
    // z2m's frame; the hub's 64-byte send buffer is a hub item.
    const PreparedDefinition* r07 = named("THERM_SLACKY_DIY_R07");
    if (!r07) { check(false, "w6_t7c3 t7b5 fix1: R07 registered"); return; }
    std::string js = "{\"dayofweek\":\"monday\",\"transitions\":[";
    std::vector<std::uint8_t> want = {0x01, 0x00, 0x01, 10, 0x02, 0x03};
    for (int i = 0; i < 10; ++i) {
        js += std::string(i ? "," : "") + "{\"transitionTime\":" + std::to_string(i * 60) +
              ",\"heatSetpoint\":20,\"coolSetpoint\":25}";
        const int t = i * 60;
        want.insert(want.end(), {std::uint8_t(t), std::uint8_t(t >> 8), 0xD0, 0x07, 0xC4, 0x09});
    }
    js += "]}";
    std::uint8_t big[128] = {};
    ctx.tz_frame = 0;
    const TzDispatchResult r = dispatch_to_zigbee(*r07, "weekly_schedule", str(js.c_str()), ctx,
                                                  std::span<std::uint8_t>(big, sizeof big));
    check(r.ok && r.frame_size == want.size() && std::equal(want.begin(), want.end(), big),
          "w6_t7c3 t7b5 fix1: R07 weekly_schedule 10 transitions heat + cool = z2m's 66-byte frame");
    // Minor 1: herdsman numoftrans max 10 — 11 transitions publish nothing; 0xFF (UINT8 non-value, NaN) = no
    // transitions: {days, transitions: []} and an empty schedule_<day>.
    std::vector<std::uint8_t> eleven = {0x09, 0x0B, 0x00, 11, 0x02, 0x01};
    for (int i = 0; i < 11; ++i) eleven.insert(eleven.end(), {std::uint8_t(i), 0x00, 0xD0, 0x07});
    const DispatchResult r11 = dispatch_zcl(*r07, 0x0201, 1, eleven, ctx);
    const DispatchResult rff = dispatch_zcl(*r07, 0x0201, 1, {0x09, 0x0C, 0x00, 0xFF, 0x02, 0x01}, ctx);
    check(!r11.merged.find("weekly_schedule") && !r11.merged.find("schedule_monday") &&
              r_str(rff, "weekly_schedule", "\x1D{\"days\":[\"monday\"],\"transitions\":[]}") &&
              r_str(rff, "schedule_monday", ""),
          "w6_t7c3 t7b5 fix1: schedule decode — 11 transitions dropped, numoftrans 0xFF = none (z2m)");
}

// ── Zero-expose definitions: Tuya D3-DPWK-TY (legacy tuya_thermostat), IKEA E2007 STARKVIND (ikeaAirPurifier) ──
std::vector<std::uint8_t> t7c3_tail(const Encoded& e, std::size_t from) {
    return e.r.ok && e.bytes.size() > from ? std::vector<std::uint8_t>(e.bytes.begin() + long(from), e.bytes.end())
                                          : std::vector<std::uint8_t>{};
}
void w6_t7c3_zero_expose() {
    constexpr Access S = Access::State, SW = Access::StateSet;
    RuntimeContext& ctx = test_ctx();
    using B = std::vector<std::uint8_t>;
    const PreparedDefinition* d3 = resolve("6dfgetq", nullptr);
    if (!is(d3, "D3-DPWK-TY")) { check(false, "w6_t7c3: D3-DPWK-TY resolves"); return; }
    check(exposes_all(d3, {{"current_heating_setpoint", SW}, {"local_temperature", S}, {"system_mode", SW},
                           {"running_state", S}}, "D3-DPWK-TY"),
          "w6_t7c3 D3-DPWK-TY: z2m's climate exposes");
    // legacy tuya_thermostat: DP 2 setpoint / 10, DP 3 local temperature / 10, DP 109 valve position (running_state heat
    // when non-zero), DP 106 force mode → system_mode (thermostatSystemModes3), DP 5 fan_mode; tuya_dimmer DP 1 state.
    check(r_num(tuya_dp(*d3, 2, 0x02, {0x00, 0x00, 0x00, 0xD7}, &ctx), "current_heating_setpoint", 21.5) &&
              r_num(tuya_dp(*d3, 3, 0x02, {0x00, 0x00, 0x00, 0xDF}, &ctx), "local_temperature", 22.3) &&
              r_str(tuya_dp(*d3, 109, 0x02, {0x00, 0x00, 0x00, 0x1E}, &ctx), "running_state", "heat") &&
              r_num(tuya_dp(*d3, 109, 0x02, {0x00, 0x00, 0x00, 0x1E}, &ctx), "position", 30) &&
              r_str(tuya_dp(*d3, 109, 0x02, {0x00, 0x00, 0x00, 0x00}, &ctx), "running_state", "idle") &&
              r_str(tuya_dp(*d3, 106, 0x04, {0x02}, &ctx), "system_mode", "off") &&
              r_str(tuya_dp(*d3, 106, 0x04, {0x01}, &ctx), "system_mode", "heat") &&
              r_str(tuya_dp(*d3, 5, 0x04, {0x03}, &ctx), "fan_mode", "auto") &&
              !tuya_dp(*d3, 4, 0x04, {0x02}, &ctx).merged.find("system_mode"),
          "w6_t7c3 D3-DPWK-TY: datapoint decodes (DP 4 is no system_mode report)");
    // Writes: setpoint Math.round(v × 10) value DP 2; system_mode → DP 4 enum by thermostatSystemModes2 (off unknown
    // there: z2m throws); fan_mode DP 5 enum.
    check(t7c3_tail(encode(*d3, "current_heating_setpoint", real(21.5f), ctx), 5) == B{2, 0x02, 0x00, 0x04, 0, 0, 0, 0xD7} &&
              t7c3_tail(encode(*d3, "system_mode", str("heat"), ctx), 5) == B{4, 0x04, 0x00, 0x01, 0x02} &&
              t7c3_tail(encode(*d3, "system_mode", str("auto"), ctx), 5) == B{4, 0x04, 0x00, 0x01, 0x00} &&
              !encode(*d3, "system_mode", str("off"), ctx).r.ok &&
              t7c3_tail(encode(*d3, "fan_mode", str("high"), ctx), 5) == B{5, 0x04, 0x00, 0x01, 0x02},
          "w6_t7c3 D3-DPWK-TY: setpoint / system_mode / fan_mode writes");

    const PreparedDefinition* sk = resolve("STARKVIND Air purifier", nullptr);
    if (!is(sk, "E2007") || resolve("STARKVIND Air purifier table", nullptr) != sk) {
        check(false, "w6_t7c3: E2007 resolves (both ids)");
        return;
    }
    check(exposes_all(sk, {{"fan_state", SW}, {"fan_mode", SW}, {"fan_speed", S}, {"pm25", S}, {"air_quality", S},
                           {"led_enable", SW}, {"child_lock", SW}, {"replace_filter", S}, {"filter_age", S},
                           {"device_age", S}}, "E2007"),
          "w6_t7c3 E2007: ikeaAirPurifier exposes");
    // manuSpecificIkeaAirPurifier 0xFC7D, IKEA code 0x117C (and the frame without the code: by cluster id).
    auto rep = [&](std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> v) {
        B f = {0x1C, 0x7C, 0x11, 0x01, 0x0A, std::uint8_t(attr), std::uint8_t(attr >> 8), type};
        f.insert(f.end(), v);
        return dispatch_zcl(*sk, 0xFC7D, 1, f, ctx);
    };
    const DispatchResult pm = rep(0x0004, 0x21, {15, 0});
    const DispatchResult pmu = rep(0x0004, 0x21, {0xFF, 0xFF});
    check(r_num(pm, "pm25", 15) && r_str(pm, "air_quality", "good") && r_num(pmu, "pm25", -1) &&
              r_str(pmu, "air_quality", "unknown") && r_str(rep(0x0004, 0x21, {0x2C, 0x01}), "air_quality", "hazardous") &&
              r_str(rep(0x0004, 0x21, {0x21, 0x03}), "air_quality", "out_of_range") &&
              r_str(dispatch_zcl(*sk, 0xFC7D, 1, report(0x0004, 0x21, {10, 0}), ctx), "air_quality", "excellent"),
          "w6_t7c3 E2007: pm25 / air_quality (EU AQI bands, 65535 = -1 unknown)");
    const DispatchResult fm = rep(0x0006, 0x20, {30});
    check(r_str(fm, "fan_mode", "5") && r_bool(fm, "fan_state", true) && r_str(rep(0x0006, 0x20, {11}), "fan_mode", "1.2") &&
              r_str(rep(0x0006, 0x20, {1}), "fan_mode", "auto") && r_str(rep(0x0006, 0x20, {0}), "fan_mode", "off") &&
              r_bool(rep(0x0006, 0x20, {0}), "fan_state", false) && r_num(rep(0x0007, 0x20, {50}), "fan_speed", 9) &&
              r_num(rep(0x0007, 0x20, {5}), "fan_speed", 0),
          "w6_t7c3 E2007: fan_mode / fan_state / fan_speed");
    const DispatchResult fr = rep(0x0000, 0x23, {0x80, 0xF4, 0x03, 0x00});   // 259200
    check(r_bool(fr, "replace_filter", true) && r_num(fr, "filter_age", 259200) &&
              r_bool(rep(0x0000, 0x23, {0x7F, 0xF4, 0x03, 0x00}), "replace_filter", false) &&
              r_num(rep(0x0008, 0x23, {0x10, 0x00, 0x00, 0x00}), "device_age", 16) &&
              r_bool(rep(0x0003, 0x10, {0}), "led_enable", true) && r_bool(rep(0x0005, 0x10, {1}), "child_lock", true) &&
              r_bool(rep(0x0005, 0x10, {0}), "child_lock", false),
          "w6_t7c3 E2007: filter / device age, led_enable (0 = on), child_lock");
    auto wr = [](std::uint16_t attr, std::uint8_t type, std::uint8_t v) {
        return B{0x14, 0x7C, 0x11, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), type, v};
    };
    bytes_are(encode(*sk, "fan_mode", str("5"), ctx), wr(0x0006, 0x20, 30), "w6_t7c3 E2007: fan_mode 5 -> 30");
    bytes_are(encode(*sk, "fan_mode", num(3), ctx), wr(0x0006, 0x20, 20), "w6_t7c3 E2007: fan_mode 3 (number) -> 20");
    bytes_are(encode(*sk, "fan_mode", str("Auto"), ctx), wr(0x0006, 0x20, 1), "w6_t7c3 E2007: fan_mode auto -> 1");
    bytes_are(encode(*sk, "fan_state", str("ON"), ctx), wr(0x0006, 0x20, 1), "w6_t7c3 E2007: fan_state ON -> auto");
    bytes_are(encode(*sk, "fan_state", no(), ctx), wr(0x0006, 0x20, 0), "w6_t7c3 E2007: fan_state false -> off");
    bytes_are(encode(*sk, "child_lock", str("LOCK"), ctx), wr(0x0005, 0x10, 1), "w6_t7c3 E2007: child_lock LOCK");
    bytes_are(encode(*sk, "child_lock", no(), ctx), wr(0x0005, 0x10, 0), "w6_t7c3 E2007: child_lock false = UNLOCK");
    bytes_are(encode(*sk, "child_lock", num(1), ctx), wr(0x0005, 0x10, 1), "w6_t7c3 E2007: child_lock 1 = LOCK");
    bytes_are(encode(*sk, "led_enable", yes(), ctx), wr(0x0003, 0x10, 0), "w6_t7c3 E2007: led_enable true -> 0");
    bytes_are(encode(*sk, "led_enable", str("false"), ctx), wr(0x0003, 0x10, 1), "w6_t7c3 E2007: led_enable false -> 1");
    check(!encode(*sk, "fan_mode", str("turbo"), ctx).r.ok && !encode(*sk, "fan_mode", str("1.3"), ctx).r.ok &&
              !encode(*sk, "fan_mode", num(60), ctx).r.ok,
          "w6_t7c3 E2007: refusals (unknown word, a fan mode that is no whole raw value, past a byte)");
    check(binds(*sk, 0xFC7D) && reports_attr(*sk, 0xFC7D, 0x0004, 60, 3600) && reports_attr(*sk, 0xFC7D, 0x0000, 3600, 3600) &&
              reports_attr(*sk, 0xFC7D, 0x0006, 0, 3600) && reports_attr(*sk, 0xFC7D, 0x0007, 0, 3600) &&
              reads(*sk, 0xFC7D, 0x0003) && reads(*sk, 0xFC7D, 0x0005) && reads(*sk, 0xFC7D, 0x0000),
          "w6_t7c3 E2007: configure (bind, reporting, reads)");
}

// ── Wall-clock ports (ctx.wall_clock, C9): Namron 4512795 clock answer, Futurehome Charge session datetimes,
// SNZB-06P24 spatial-learning sequence ──
struct T7c3Write { std::uint8_t ep; std::uint16_t cluster, attr; std::uint8_t type; std::vector<std::uint8_t> v; std::uint16_t mfr; };
std::vector<T7c3Write> g_t7c3_writes;
bool t7c3_write(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint16_t attr, std::uint8_t type,
                const std::uint8_t* v, std::size_t len, std::uint16_t mfr) {
    g_t7c3_writes.push_back({ep, cl, attr, type, std::vector<std::uint8_t>(v, v + len), mfr});
    return true;
}
void w6_t7c3_wall_clock() {
    RuntimeContext& ctx = t6b_ctx();   // UTC+1, 2026-12-08 07:30 local
    g_t6b_kept = {};
    ctx.configure_write = t7c3_write;
    // Namron 4512795: 0x800a = 1 asks for the time — write 0x800b = local Unix seconds (UINT32), then 0x800a = 0.
    const PreparedDefinition* nam = named("4512795");
    if (!nam) { check(false, "w6_t7c3: Namron 4512795 registered"); return; }
    g_t7c3_writes.clear();
    dispatch_zcl(*nam, 0x0201, 1, report(0x800A, 0x10, {1}), ctx);
    check(g_t7c3_writes.size() == 2 && g_t7c3_writes[0].cluster == 0x0201 && g_t7c3_writes[0].attr == 0x800B &&
              g_t7c3_writes[0].type == 0x23 && g_t7c3_writes[0].v == std::vector<std::uint8_t>{0xF8, 0xB1, 0x17, 0x6B} &&
              g_t7c3_writes[1].attr == 0x800A && g_t7c3_writes[1].type == 0x10 &&
              g_t7c3_writes[1].v == std::vector<std::uint8_t>{0} && g_t7c3_writes[0].mfr == 0,
          "w6_t7c3 Namron 4512795: time request answered (0x800b = 1796715000 local, 0x800a cleared)");
    g_t7c3_writes.clear();
    dispatch_zcl(*nam, 0x0201, 1, report(0x800A, 0x10, {0}), ctx);
    ctx.wall_clock = nullptr;
    dispatch_zcl(*nam, 0x0201, 1, report(0x800A, 0x10, {1}), ctx);
    check(g_t7c3_writes.empty(), "w6_t7c3 Namron 4512795: no request, or no host clock: nothing written");
    ctx.wall_clock = t6b_clock_utc1;
    // Futurehome Charge (chargerSessionTimings): status changes stamped with toLocalISOString(now).
    const PreparedDefinition* fh = named("Charge");
    if (!fh) { check(false, "w6_t7c3: Futurehome Charge registered"); return; }
    auto st = [&](std::uint8_t s) {
        return dispatch_zcl(*fh, 0x001B, 1, {0x1C, 0x3D, 0x13, 0x01, 0x0A, 0x09, 0xEF, 0x30, s}, ctx);
    };
    const char* now = "2026-12-08T07:30:00+01:00";
    const DispatchResult a = st(2);   // nothing kept: charging + plugged in start now
    check(r_str(a, "charging_start_datetime", now) && r_str(a, "connected_start_datetime", now) &&
              r_str(a, "charging_end_datetime", "") && r_str(a, "connected_end_datetime", ""),
          "w6_t7c3 Charge: charging and connection start stamped, the previous end cleared (z2m null; W6-H M5)");
    g_t6b_kept = {{"is_charging", "true"}, {"is_plug_connected", "true"}};
    const DispatchResult b = st(4);   // charging ended, still plugged in
    const DispatchResult c = st(2);   // still charging: nothing new
    g_t6b_kept = {{"is_charging", "false"}, {"is_plug_connected", "true"}};
    const DispatchResult d = st(0);   // plugged out
    check(r_str(b, "charging_end_datetime", now) && !b.merged.find("connected_start_datetime") &&
              !c.merged.find("charging_start_datetime") && !c.merged.find("charging_end_datetime") &&
              r_str(d, "connected_end_datetime", now) && !d.merged.find("charging_end_datetime"),
          "w6_t7c3 Charge: charging end / plug-out stamped, unchanged status stamps nothing");
    check(exposes_all(fh, {{"charging_start_datetime", Access::State}, {"charging_end_datetime", Access::State},
                           {"connected_start_datetime", Access::State}, {"connected_end_datetime", Access::State}}, "Charge"),
          "w6_t7c3 Charge: datetime exposes");
    ctx.wall_clock = nullptr;
    g_t6b_kept = {};
    check(!st(2).merged.find("charging_start_datetime") && r_bool(st(2), "is_charging", true),
          "w6_t7c3 Charge: no host clock: no datetimes, status still decoded");
    // SNZB-06P24 spatialLearning: sequence = Date.now() (UTC ms) as u64 LE.
    ctx.wall_clock = t6b_clock_utc1;
    const PreparedDefinition* p24 = named("SNZB-06P24");
    if (!p24) { check(false, "w6_t7c3: SNZB-06P24 registered"); return; }
    bytes_are(encode(*p24, "spatial_learning", str("start_learning"), ctx),
              {0x01, 0x00, 0x04, 0x00, 0x40, 0x42, 0x58, 0x54, 0xA2, 0x01, 0x00, 0x00},
              "w6_t7c3 SNZB-06P24: spatial learning sequence = UTC milliseconds");
    ctx.state_text = nullptr;
    ctx.wall_clock = nullptr;
    ctx.configure_write = nullptr;
}

// ── T7b4 review m-3: plan report start_time prints the whole hour count (z2m), not hours % 100 ──
void w6_t7c3_t7b4_minors() {
    RuntimeContext& ctx = t6b_ctx();
    g_t6b_kept = {};
    const PreparedDefinition* zne = named("SWV-ZNE");
    if (!zne) { check(false, "w6_t7c3 m-3: SWV-ZNE registered"); return; }
    const auto pr = dispatch_zcl(*zne, 0xFC11, 1, {0x19, 0x01, 0x09, 0x02, 0x01, 0x03, 0x41, 0x32, 0xAA, 0x05, 0x00, 0x01,
        0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x1E, 0x00, 0x05, 0x00, 0x0A, 0x01, 0x00, 0x64, 0x00, 0x0F, 0x6B, 0x17, 0xD5, 0x20}, ctx);
    const std::string t = t7c3_text(pr, "irrigation_plan_report");
    check(t.find("\"start_time\":\"1193046:28\"") != std::string::npos,
          "w6_t7c3 m-3: start 0xFFFFFFFF -> 1193046:28 (z2m), not 46:28");
    ctx.state_text = nullptr;
    ctx.wall_clock = nullptr;
}

// ── HaloSmartLabs HALO+ weather radio (z2m haloWeather: cluster 0xFD03, code 0x1201, endpoint 5) ──
void w6_t7c3_halo_weather() {
    constexpr Access S = Access::State, W = Access::Set, SW = Access::StateSet;
    RuntimeContext& ctx = test_ctx();
    static RuntimeStore<1> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<1>::get;
    ctx.device_index = 0;
    using B = std::vector<std::uint8_t>;
    const PreparedDefinition* h = named("HALO+");
    if (!h) { check(false, "w6_t7c3: HALO+ registered"); return; }
    check(exposes_all(h, {{"current_weather_alert", S}, {"weather_alerts_interest", SW}, {"weather_location", SW},
                          {"weather_station", SW}, {"weather_frequency", S}, {"weather_playing_state", S},
                          {"weather_playback", W}, {"weather_alert", S}}, "HALO+") &&
              binds_on(*h, 5, 0xFD03) && reads(*h, 0xFD03, 0x0006) && reads(*h, 0xFD03, 0x0005),
          "w6_t7c3 HALO+: weather exposes, bind + reads on endpoint 5");
    auto rep = [&](std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> v) {
        B f = {0x1C, 0x01, 0x12, 0x01, 0x0A, std::uint8_t(attr), std::uint8_t(attr >> 8), type};
        f.insert(f.end(), v);
        return dispatch_zcl(*h, 0xFD03, 5, f, ctx);
    };
    const DispatchResult a = rep(0x0000, 0x30, {24});
    check(r_str(a, "current_weather_alert", "SVR") && r_bool(a, "weather_alert", true) &&
              r_str(rep(0x0000, 0x30, {0}), "current_weather_alert", "NONE") &&
              r_bool(rep(0x0000, 0x30, {0}), "weather_alert", false) &&
              r_str(rep(0x0000, 0x30, {200}), "current_weather_alert", "UNKNOWN") &&
              r_str(rep(0x0001, 0x10, {1}), "weather_playing_state", "playing") &&
              r_str(rep(0x0001, 0x10, {0}), "weather_playing_state", "quiet") &&
              r_str(rep(0x0002, 0x23, {0xD2, 0x04, 0x00, 0x00}), "weather_location", "001234"),
          "w6_t7c3 HALO+: alert status, playing state, location");
    const DispatchResult st = rep(0x0006, 0x20, {3});
    check(r_num(st, "weather_station", 3) && r_str(st, "weather_frequency", "162.450 MHz") &&
              !rep(0x0006, 0x20, {8}).merged.find("weather_station"),
          "w6_t7c3 HALO+: station 3 = 162.450 MHz, 8 ignored");
    check(t7c3_text_is(rep(0x0003, 0x1B, {0x00, 0x00, 0x80, 0x04}), "weather_alerts_interest", "\x1D[\"SVR\",\"TOR\"]") &&
              t7c3_text_is(rep(0x0005, 0x1B, {0x00, 0x00, 0x02, 0x00}), "weather_alerts_interest",
                           "\x1D[\"SVR\",\"TOR\",\"SSW\"]"),
          "w6_t7c3 HALO+: alert-interest bitmaps (kept across frames) -> sorted code list");
    auto at5 = [](const Encoded& e) { return e.r.ok && e.r.endpoint == 5; };
    const Encoded pl = encode(*h, "weather_playback", str("PLAY"), ctx);
    check(at5(pl) && pl.bytes == B{0x15, 0x01, 0x12, 0x00, 0x03, 0x01} &&
              encode(*h, "weather_playback", no(), ctx).bytes == B{0x15, 0x01, 0x12, 0x00, 0x03, 0x00} &&
              !encode(*h, "weather_playback", str("pause"), ctx).r.ok,
          "w6_t7c3 HALO+: weather_playback = weatherRadioPlay on endpoint 5");
    const Encoded ws = encode(*h, "weather_station", num(3), ctx);
    check(at5(ws) && ws.bytes == B{0x14, 0x01, 0x12, 0x00, 0x02, 0x06, 0x00, 0x20, 0x03} &&
              encode(*h, "weather_station", str("7"), ctx).bytes == B{0x14, 0x01, 0x12, 0x00, 0x02, 0x06, 0x00, 0x20, 0x07} &&
              !encode(*h, "weather_station", num(8), ctx).r.ok && !encode(*h, "weather_station", real(2.5f), ctx).r.ok,
          "w6_t7c3 HALO+: weather_station write 1-7");
    check(encode(*h, "weather_location", str("1234"), ctx).bytes ==
                  B{0x14, 0x01, 0x12, 0x00, 0x02, 0x02, 0x00, 0x23, 0xD2, 0x04, 0x00, 0x00} &&
              encode(*h, "weather_location", num(12), ctx).bytes ==
                  B{0x14, 0x01, 0x12, 0x00, 0x02, 0x02, 0x00, 0x23, 0x0C, 0x00, 0x00, 0x00} &&
              !encode(*h, "weather_location", str("1234567"), ctx).r.ok && !encode(*h, "weather_location", str("12a"), ctx).r.ok,
          "w6_t7c3 HALO+: weather_location (up to 6 digits)");
    const B ev = {0x14, 0x01, 0x12, 0x00, 0x02, 0x03, 0x00, 0x1B, 0x00, 0x00, 0x80, 0x04, 0x04, 0x00, 0x1B, 0, 0, 0, 0,
                  0x05, 0x00, 0x1B, 0x00, 0x00, 0x02, 0x00};
    check(encode(*h, "weather_alerts_interest", str("[\"svr\",\"TOR\",\"SSW\",\"svr\"]"), ctx).bytes == ev &&
              encode(*h, "weather_alerts_interest", str("SVR, TOR ssw"), ctx).bytes == ev &&
              !encode(*h, "weather_alerts_interest", str("[\"XYZ\"]"), ctx).r.ok &&
              !encode(*h, "weather_alerts_interest", str("[5]"), ctx).r.ok,
          "w6_t7c3 HALO+: weather_alerts_interest list / text -> three bitmaps; unknown codes refused");
}
