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
