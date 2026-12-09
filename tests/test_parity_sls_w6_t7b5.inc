// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-T7b5 — the rest of the composites tier (included by test_parity_sls_w6.cpp). Wire bytes from z2m v26.139.0
// sources (devices/easyiot.ts tzLocal / fzLocal, herdsman 11.3.0 OCTET_STR / UINT writes).

bool exp_is(const PreparedDefinition& d, const char* name, ExposeType t, Access a) {
    const Expose* e = find_expose(d, name);
    const bool ok = e && e->type == t && e->access == a;
    if (!ok) std::printf("  expose %s: %s\n", name, e ? "wrong type / access" : "missing");
    return ok;
}
bool cmd_is(const Encoded& e, std::uint16_t cluster, std::initializer_list<std::uint8_t> want, const char* what) {
    const bool ok = e.r.cluster_id == cluster;
    if (!ok) std::printf("  %s: cluster %04X\n", what, e.r.cluster_id);
    return bytes_are(e, want, what) && ok;
}

void w6_t7b5_easyiot() {
    RuntimeContext& ctx = test_ctx();
    auto refused = [&](const PreparedDefinition& d, const char* key, const Value& v) { return !encode(d, key, v, ctx).r.ok; };
    // ── ZB-ZL01: PIN commands on closuresDoorLock, fc 0x11, no manufacturer code ──
    if (const PreparedDefinition* d = resolve("ZB-ZL01", "easyiot")) {
        check(exp_is(*d, "unlock_door", ExposeType::String, Access::Set) &&
                  exp_is(*d, "unlock_door_with_timeout", ExposeType::String, Access::Set) &&
                  exp_is(*d, "ephemeral_pin_code", ExposeType::String, Access::Set) &&
                  exp_is(*d, "ephemeral_clear_pin_code", ExposeType::String, Access::Set) &&
                  exp_is(*d, "ephemeral_clear_all_pin_code", ExposeType::String, Access::Set) &&
                  exp_is(*d, "lock_status", ExposeType::Numeric, Access::State) &&
                  exp_is(*d, "battery", ExposeType::Numeric, Access::State),
              "w6_t7b5 ZB-ZL01: exposes (PIN composites Set: z2m publishes no state for them)");
        // easyiot_zl01_open_door: data = [len] + PIN, herdsman OCTET_STR adds its own length.
        cmd_is(encode(*d, "unlock_door", str("1234"), ctx), 0x0101, {0x11, 0x00, 0x01, 0x05, 0x04, '1', '2', '3', '4'},
               "w6_t7b5 ZB-ZL01: unlock_door 1234");
        cmd_is(encode(*d, "unlock_door", str(""), ctx), 0x0101, {0x11, 0x00, 0x01, 0x01, 0x00},
               "w6_t7b5 ZB-ZL01: unlock_door empty PIN");
        // JS length counts UTF-16 units: "é1" = 2, 3 UTF-8 bytes.
        cmd_is(encode(*d, "unlock_door", str("\xC3\xA9" "1"), ctx), 0x0101, {0x11, 0x00, 0x01, 0x04, 0x02, 0xC3, 0xA9, '1'},
               "w6_t7b5 ZB-ZL01: unlock_door JS length of a non-ASCII PIN");
        check(refused(*d, "unlock_door", num(1234)) && refused(*d, "unlock_door", yes()),
              "w6_t7b5 ZB-ZL01: unlock_door refuses a non-string (assertString)");
        // A PIN that does not fit the frame is refused, never cut.
        static char long_pin[300];
        std::memset(long_pin, '7', sizeof long_pin - 1);
        long_pin[sizeof long_pin - 1] = '\0';
        check(refused(*d, "unlock_door", str(long_pin)), "w6_t7b5 ZB-ZL01: unlock_door 299-digit PIN refused");
        // easyiot_zl01_open_door_with_timeout: timeout UINT32 (custom cluster), PIN as unlock_door.
        cmd_is(encode(*d, "unlock_door_with_timeout", str("{\"timeout\":10,\"pin_code\":\"1234\"}"), ctx), 0x0101,
               {0x11, 0x00, 0x03, 0x0A, 0x00, 0x00, 0x00, 0x05, 0x04, '1', '2', '3', '4'},
               "w6_t7b5 ZB-ZL01: unlock_door_with_timeout 10 s");
        cmd_is(encode(*d, "unlock_door_with_timeout", str("{\"pin_code\":\"99\",\"timeout\":\"70000\"}"), ctx), 0x0101,
               {0x11, 0x00, 0x03, 0x70, 0x11, 0x01, 0x00, 0x03, 0x02, '9', '9'},
               "w6_t7b5 ZB-ZL01: unlock_door_with_timeout numeric text 70000 (UINT32)");
        cmd_is(encode(*d, "unlock_door_with_timeout", str("{\"timeout\":1.9,\"pin_code\":\"1\"}"), ctx), 0x0101,
               {0x11, 0x00, 0x03, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, '1'},
               "w6_t7b5 ZB-ZL01: unlock_door_with_timeout fraction truncated");
        check(refused(*d, "unlock_door_with_timeout", str("{\"pin_code\":\"1234\"}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":null,\"pin_code\":\"1234\"}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":10}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":10,\"pin_code\":1234}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":10,\"pin_code\":null}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":-1,\"pin_code\":\"1\"}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":4294967296,\"pin_code\":\"1\"}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":\"soon\",\"pin_code\":\"1\"}")) &&
                  refused(*d, "unlock_door_with_timeout", str("{\"timeout\":10,\"pin_code\":\"1\"")) &&
                  refused(*d, "unlock_door_with_timeout", str("[10,\"1234\"]")) &&
                  refused(*d, "unlock_door_with_timeout", str("1234")) && refused(*d, "unlock_door_with_timeout", num(10)),
              "w6_t7b5 ZB-ZL01: unlock_door_with_timeout malformed / incomplete / out of range refused");
        // easyiot_zl01_add_ephemeral_pin: 2026-01-01 / 2026-01-02 UTC → seconds since 2000-01-01.
        cmd_is(encode(*d, "ephemeral_pin_code",
                      str("{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":3,\"valid_times\":5,"
                          "\"pincode\":\"8888\"}"), ctx), 0x0101,
               {0x11, 0x00, 0xB6, 0x80, 0x75, 0xE8, 0x30, 0x00, 0xC7, 0xE9, 0x30, 0x03, 0x00, 0x05, 0x04, '8', '8', '8',
                '8'},
               "w6_t7b5 ZB-ZL01: ephemeral_pin_code");
        const char* const bad_eph[] = {
            "{\"start_time\":\"1767225600\",\"end_time\":1767312000,\"userid\":3,\"valid_times\":5,\"pincode\":\"8888\"}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":3,\"valid_times\":5,\"pincode\":8888}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":3,\"pincode\":\"8888\"}",
            "{\"start_time\":946684799,\"end_time\":1767312000,\"userid\":3,\"valid_times\":5,\"pincode\":\"8888\"}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":65536,\"valid_times\":5,\"pincode\":\"8888\"}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":3,\"valid_times\":256,\"pincode\":\"8888\"}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":true,\"valid_times\":5,\"pincode\":\"8888\"}",
            "{\"start_time\":1767225600,\"end_time\":1767312000,\"userid\":3,\"valid_times\":5,\"pincode\":\"8888\",}",
        };
        bool all_bad = true;
        for (const char* t : bad_eph) all_bad = refused(*d, "ephemeral_pin_code", str(t)) && all_bad;
        check(all_bad, "w6_t7b5 ZB-ZL01: ephemeral_pin_code wrong types / ranges / malformed refused whole");
        cmd_is(encode(*d, "ephemeral_clear_pin_code", str("{\"userid\":7}"), ctx), 0x0101, {0x11, 0x00, 0xB8, 0x07, 0x00},
               "w6_t7b5 ZB-ZL01: ephemeral_clear_pin_code");
        check(refused(*d, "ephemeral_clear_pin_code", str("{\"userid\":\"7\"}")) &&
                  refused(*d, "ephemeral_clear_pin_code", str("{\"userid\":70000}")) &&
                  refused(*d, "ephemeral_clear_pin_code", str("{}")),
              "w6_t7b5 ZB-ZL01: ephemeral_clear_pin_code refusals");
        cmd_is(encode(*d, "ephemeral_clear_all_pin_code", str("{}"), ctx), 0x0101, {0x11, 0x00, 0xB9},
               "w6_t7b5 ZB-ZL01: ephemeral_clear_all_pin_code {}");
        cmd_is(encode(*d, "ephemeral_clear_all_pin_code", yes(), ctx), 0x0101, {0x11, 0x00, 0xB9},
               "w6_t7b5 ZB-ZL01: ephemeral_clear_all_pin_code any value (z2m ignores it)");
        bool rep = false;
        for (std::size_t i = 0; i < d->reports_count; ++i)
            rep = rep || (d->reports[i].cluster_id == 0x0001 && d->reports[i].attr_id == 0x0021 &&
                          d->reports[i].min_interval == 30 && d->reports[i].max_interval == 1800);
        check(rep, "w6_t7b5 ZB-ZL01: battery reporting 30 / 1800 / 1");
    } else check(false, "w6_t7b5: ZB-ZL01 resolves");

    // ── ZB-WC02: Dooya pass-through over seTunneling ──
    if (const PreparedDefinition* d = resolve("ZB-WC02", "easyiot")) {
        check(exp_is(*d, "last_received_command", ExposeType::String, Access::State) &&
                  exp_is(*d, "send_command", ExposeType::String, Access::Set) &&
                  exp_is(*d, "position", ExposeType::Numeric, Access::StateSet),
              "w6_t7b5 ZB-WC02: tunnel exposes, cover kept");
        cmd_is(encode(*d, "send_command", str("55FE"), ctx), 0x0704, {0x11, 0x00, 0x02, 0x00, 0x00, 0x55, 0xFE},
               "w6_t7b5 ZB-WC02: send_command");
        check(refused(*d, "send_command", str("5")) && refused(*d, "send_command", str("zz")) &&
                  refused(*d, "send_command", str("")),
              "w6_t7b5 ZB-WC02: send_command bad hex refused");
        check(r_str(dispatch_zcl(*d, 0x0704, 1, {0x09, 0x0C, 0x01, 0x00, 0x00, 0x55, 0xFE, 0x01}, ctx),
                    "last_received_command", "55fe01") &&
                  r_str(dispatch_zcl(*d, 0x0704, 1, {0x01, 0x0D, 0x02, 0x00, 0x00, 0xAB}, ctx), "last_received_command",
                        "ab"),
              "w6_t7b5 ZB-WC02: last_received_command from transferData (either direction)");
        // Worst case: a frame longer than 64 data bytes publishes the first 64 (128 hex digits), no overflow.
        std::vector<std::uint8_t> big = {0x09, 0x0E, 0x01, 0x00, 0x00};
        big.insert(big.end(), 90, 0xFF);
        const DispatchResult r = dispatch_zcl(*d, 0x0704, 1, big, ctx);
        const Value* v = r.merged.find("last_received_command");
        check(v && v->type == ValueType::StringRef && std::strlen(v->str) == 128,
              "w6_t7b5 ZB-WC02: 90-byte transferData bounded to 64 bytes of hex");
    } else check(false, "w6_t7b5: ZB-WC02 resolves");

    // ── ZB-RS485 / ZB-RS232: serial config as one object, one frame ──
    for (const char* m : {"ZB-RS485", "ZB-RS232"}) {
        const PreparedDefinition* d = resolve(m, "easyiot");
        char what[128];
        if (!d) { std::snprintf(what, sizeof what, "w6_t7b5: %s resolves", m); check(false, what); continue; }
        const bool is485 = std::strcmp(m, "ZB-RS485") == 0;
        const char* key = is485 ? "rs485_config" : "rs232_config";
        std::snprintf(what, sizeof what, "w6_t7b5 %s: exposes (%s composite, flat keys gone)", m, key);
        check(exp_is(*d, key, ExposeType::String, Access::Set) &&
                  exp_is(*d, "send_command", ExposeType::String, Access::Set) &&
                  exp_is(*d, "last_received_command", ExposeType::String, Access::State) &&
                  !find_expose(*d, "baud_rate") && !find_expose(*d, "parity") && !find_expose(*d, "stop_bits"),
              what);
        std::snprintf(what, sizeof what, "w6_t7b5 %s: %s all three in one tunnel-1 frame", m, key);
        cmd_is(encode(*d, key, str("{\"stop_bits\":\"2\",\"baud_rate\":\"115200\",\"parity\":\"even\"}"), ctx), 0x0704,
               {0x11, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02, 0x04, 0x23, 0x00, 0xC2, 0x01, 0x00, 0x05, 0x02, 0x01, 0x30,
                0x01, 0x09, 0x02, 0x01, 0x30, 0x02},
               what);
        std::snprintf(what, sizeof what, "w6_t7b5 %s: %s numbers as String() (9600, 1.5)", m, key);
        cmd_is(encode(*d, key, str("{\"baud_rate\":9600,\"stop_bits\":1.5}"), ctx), 0x0704,
               {0x11, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02, 0x04, 0x23, 0x80, 0x25, 0x00, 0x00, 0x09, 0x02, 0x01, 0x30, 0x01},
               what);
        std::snprintf(what, sizeof what, "w6_t7b5 %s: %s refusals (none given, unknown value, null, malformed)", m, key);
        check(refused(*d, key, str("{}")) && refused(*d, key, str("{\"parity\":\"mark\"}")) &&
                  refused(*d, key, str("{\"baud_rate\":\"9600\",\"parity\":null}")) &&
                  refused(*d, key, str("{\"baud_rate\":true}")) && refused(*d, key, str("{\"baud_rate\":\"9600\"")) &&
                  refused(*d, key, str("9600")) && refused(*d, key, num(9600)) &&
                  refused(*d, "baud_rate", str("9600")),
              what);
        std::snprintf(what, sizeof what, "w6_t7b5 %s: send_command / last_received_command", m);
        check(encode(*d, "send_command", str("0102ff"), ctx).bytes ==
                      std::vector<std::uint8_t>({0x11, 0x00, 0x02, 0x00, 0x00, 0x01, 0x02, 0xFF}) &&
                  r_str(dispatch_zcl(*d, 0x0704, 1, {0x09, 0x0C, 0x01, 0x00, 0x00, 0xDE, 0xAD}, ctx),
                        "last_received_command", "dead"),
              what);
    }

    // ── ZB-24GMS02: auto_calibration as one object ──
    if (const PreparedDefinition* d = resolve("ZB-24GMS02", "easyiot")) {
        check(exp_is(*d, "auto_calibration", ExposeType::String, Access::Set) && !find_expose(*d, "motion_coef") &&
                  !find_expose(*d, "hold_coef") && !find_expose(*d, "micro_coef"),
              "w6_t7b5 ZB-24GMS02: auto_calibration composite, flat coefficients gone");
        cmd_is(encode(*d, "auto_calibration", str("{\"motion_coef\":50,\"hold_coef\":40,\"micro_coef\":300}"), ctx),
               0x0704, {0x11, 0x00, 0x02, 0x01, 0x00, 0x01, 0x06, 0x06, 0x4C, 50, 0, 40, 0, 0x2C, 0x01},
               "w6_t7b5 ZB-24GMS02: auto_calibration three coefficients");
        // typeof !== "number" → 30 (z2m); a fraction truncated by & 0xffff.
        cmd_is(encode(*d, "auto_calibration", str("{\"motion_coef\":\"50\",\"micro_coef\":70.9}"), ctx), 0x0704,
               {0x11, 0x00, 0x02, 0x01, 0x00, 0x01, 0x06, 0x06, 0x4C, 30, 0, 30, 0, 70, 0},
               "w6_t7b5 ZB-24GMS02: auto_calibration defaults 30, fraction truncated");
        check(refused(*d, "auto_calibration", str("{\"motion_coef\":65536}")) &&
                  refused(*d, "auto_calibration", str("{\"hold_coef\":-1}")) &&
                  refused(*d, "auto_calibration", str("{\"hold_coef\":1")) && refused(*d, "auto_calibration", num(50)) &&
                  refused(*d, "motion_coef", num(50)),
              "w6_t7b5 ZB-24GMS02: auto_calibration out of range / malformed refused");
    } else check(false, "w6_t7b5: ZB-24GMS02 resolves");
}

// ── Slacky-DIY THERM_SLACKY_DIY_R01..R0D ──
#include "test_parity_sls_w6_t7b5_slacky.inc"

void w6_t7b5_slacky_therm() {
    RuntimeContext& ctx = test_ctx();
    auto refused = [&](const PreparedDefinition& d, const char* key, const Value& v) { return !encode(d, key, v, ctx).r.ok; };
    auto bytes = [&](const PreparedDefinition& d, const char* key, const Value& v) { return encode(d, key, v, ctx).bytes; };
    char what[200];
    // Generated rows (z2m's run): exposes, convertSet samples, fromZigbee results.
    int bad_exp = 0, bad_w = 0, bad_d = 0;
    for (const ThermExp& e : kThermExp) {
        const PreparedDefinition* d = named(e.model);
        if (!d || !exp_is(*d, e.name, e.type, e.access)) { ++bad_exp; std::printf("    (%s)\n", e.model); }
    }
    for (const ThermWrite& w : kThermWrites) {
        const PreparedDefinition* d = named(w.model);
        if (!d) { ++bad_w; continue; }
        const Encoded e = encode(*d, w.key, w.v, ctx);
        const bool ok = e.r.ok && e.bytes == w.frame && e.r.cluster_id == w.cluster &&
                        (e.r.endpoint == w.ep || (w.ep == 1 && e.r.endpoint == 0));
        if (!ok) {
            ++bad_w;
            std::printf("  %s %s: ok=%d cluster %04X ep %u:", w.model, w.key, int(e.r.ok), e.r.cluster_id, e.r.endpoint);
            for (auto b : e.bytes) std::printf(" %02X", b);
            std::printf("\n");
        }
    }
    for (const ThermDecode& t : kThermDecodes) {
        const PreparedDefinition* d = named(t.model);
        if (!d) { ++bad_d; continue; }
        const DispatchResult r = dispatch_zcl(*d, t.cluster, t.ep, t.frame, ctx);
        const Value* v = r.merged.find(t.key);
        bool ok = v != nullptr;
        if (ok && t.kind == DK::Bool) ok = v->type == ValueType::Bool && v->b == t.b;
        if (ok && t.kind == DK::Str) ok = v->type == ValueType::StringRef && v->str && !std::strcmp(v->str, t.s);
        if (ok && t.kind == DK::Num) {
            const double got = v->type == ValueType::Float ? v->f : v->type == ValueType::Uint ? double(v->u)
                             : v->type == ValueType::Int ? double(v->i) : 1e300;
            ok = std::fabs(got - t.n) < 1e-4;
        }
        if (!ok && ++bad_d <= 20) std::printf("  decode %s %04X ep %u %s: %s\n", t.model, t.cluster, t.ep, t.key, v ? "wrong" : "nothing");
    }
    std::snprintf(what, sizeof what, "w6_t7b5 THERM_SLACKY_DIY: %d / %zu exposes, %d / %zu writes, %d / %zu decodes wrong",
                  bad_exp, std::size(kThermExp), bad_w, std::size(kThermWrites), bad_d, std::size(kThermDecodes));
    check(bad_exp == 0 && bad_w == 0 && bad_d == 0, what);

    const PreparedDefinition* d = named("THERM_SLACKY_DIY_R02");
    const PreparedDefinition* r06 = named("THERM_SLACKY_DIY_R06");
    const PreparedDefinition* r09 = named("THERM_SLACKY_DIY_R09");
    if (!d || !r06 || !r09) { check(false, "w6_t7b5: THERM_SLACKY_DIY_R02 / R06 / R09 resolve"); return; }
    check(resolve("Tuya_Thermostat_r02", nullptr) == d && !find_expose(*d, "current_heating_setpoint"),
          "w6_t7b5 R02: resolves by zigbeeModel; current_heating_setpoint renamed to occupied_heating_setpoint");
    // getWeeklyScheduleRsp: 3 heat transitions Mon..Fri.
    const std::vector<std::uint8_t> rsp = {0x09, 0x05, 0x00, 3, 0x3E, 0x01, 0x68, 0x01, 0x34, 0x08,
                                           0xE0, 0x01, 0x72, 0x06, 0x38, 0x04, 0x66, 0x08};
    const DispatchResult rr = dispatch_zcl(*d, 0x0201, 1, rsp, ctx);
    check(r_str(rr, "weekly_schedule",
                "\x1D{\"days\":[\"monday\",\"tuesday\",\"wednesday\",\"thursday\",\"friday\"],\"transitions\":["
                "{\"time\":360,\"heating_setpoint\":21},{\"time\":480,\"heating_setpoint\":16.5},"
                "{\"time\":1080,\"heating_setpoint\":21.5}]}") &&
              r_str(rr, "schedule_monday", "06:00/21°C 08:00/16.5°C 18:00/21.5°C") &&
              r_str(rr, "schedule_friday", "06:00/21°C 08:00/16.5°C 18:00/21.5°C") && !rr.merged.find("schedule_sunday"),
          "w6_t7b5 R02: getWeeklyScheduleRsp → weekly_schedule + schedule_<day>");
    // setWeeklySchedule from the device: schedule text only; Sunday + Saturday; heat + cool.
    const DispatchResult rs = dispatch_zcl(*d, 0x0201, 1, {0x01, 0x06, 0x01, 1, 0x41, 0x03, 0x00, 0x00, 0xD0, 0x07, 0xC4, 0x09}, ctx);
    check(r_str(rs, "schedule_sunday", "00:00/20°C") && r_str(rs, "schedule_saturday", "00:00/20°C") &&
              !rs.merged.find("weekly_schedule"),
          "w6_t7b5 R02: setWeeklySchedule from the device → schedule_sunday / _saturday");
    // No heat bit: z2m prints NaN; cool kept in weekly_schedule; away bit named.
    const DispatchResult rc = dispatch_zcl(*d, 0x0201, 1, {0x09, 0x07, 0x00, 1, 0x82, 0x02, 0x3C, 0x00, 0x06, 0xFF}, ctx);
    check(r_str(rc, "schedule_monday", "01:00/NaN°C") &&
              r_str(rc, "weekly_schedule", "\x1D{\"days\":[\"monday\",\"away_or_vacation\"],\"transitions\":[{\"time\":60,\"cooling_setpoint\":-2.5}]}"),
          "w6_t7b5 R02: cool-only transition, away_or_vacation day");
    // A short frame (3 transitions announced, 1 carried) publishes nothing; 64 worst-case transitions stay bounded.
    const DispatchResult rshort = dispatch_zcl(*d, 0x0201, 1, {0x09, 0x08, 0x00, 3, 0x02, 0x01, 0x00, 0x00, 0xD0, 0x07}, ctx);
    std::vector<std::uint8_t> big = {0x09, 0x09, 0x00, 64, 0xFF, 0x03};
    for (int i = 0; i < 64; ++i) big.insert(big.end(), {0xFF, 0xFF, 0x00, 0x80, 0x00, 0x80});
    const DispatchResult rbig = dispatch_zcl(*d, 0x0201, 1, big, ctx);
    std::vector<std::uint8_t> ten = {0x09, 0x0A, 0x00, 10, 0x7F, 0x03};
    for (int i = 0; i < 10; ++i) ten.insert(ten.end(), {0xFF, 0xFF, 0x00, 0x80, 0x00, 0x80});
    const DispatchResult rten = dispatch_zcl(*d, 0x0201, 1, ten, ctx);
    const Value* wten = rten.merged.find("weekly_schedule");
    check(!rshort.merged.find("weekly_schedule") && !rshort.merged.find("schedule_monday") &&
              !rbig.merged.find("weekly_schedule") && !rbig.merged.find("schedule_monday") && wten &&
              std::strlen(wten->str) < kTextMax && rten.merged.find("schedule_sunday"),
          "w6_t7b5 R02: short frame nothing, 64 transitions refused (text bound), 10 worst-case transitions published");
    // tz.thermostat_weekly_schedule.
    bytes_are(encode(*d, "weekly_schedule",
                     str("{\"dayofweek\":[\"monday\",\"tuesday\"],\"transitions\":[{\"heatSetpoint\":16,\"transitionTime\":"
                         "\"0:00\"},{\"heatSetpoint\":20,\"transitionTime\":\"18:00\"},{\"heatSetpoint\":16,"
                         "\"transitionTime\":\"19:30\"}]}"), ctx),
              {0x01, 0x00, 0x01, 3, 0x06, 0x01, 0x00, 0x00, 0x40, 0x06, 0x38, 0x04, 0xD0, 0x07, 0x92, 0x04, 0x40, 0x06},
              "w6_t7b5 R02: weekly_schedule simple form");
    bytes_are(encode(*d, "weekly_schedule",
                     str("{\"dayofweek\":[{\"day\":\"Monday\"}],\"transitions\":[{\"heat_setpoint\":21.5,"
                         "\"transitionTime\":{\"hour\":6,\"minute\":30}}]}"), ctx),
              {0x01, 0x00, 0x01, 1, 0x02, 0x01, 0x86, 0x01, 0x66, 0x08}, "w6_t7b5 R02: weekly_schedule verbose form");
    bytes_are(encode(*d, "weekly_schedule",
                     str("{\"dayofweek\":\"saturday\",\"transitions\":[{\"time\":1439.9,\"cool_setpoint\":20.15,"
                         "\"heatSetpoint\":18}]}"), ctx),
              {0x01, 0x00, 0x01, 1, 0x40, 0x03, 0x9F, 0x05, 0x08, 0x07, 0xDF, 0x07},
              "w6_t7b5 R02: weekly_schedule heat + cool, day text, minutes cut");
    bytes_are(encode(*d, "weekly_schedule", str("{\"transitions\":[]}"), ctx), {0x01, 0x00, 0x01, 0, 0x00, 0x00},
              "w6_t7b5 R02: weekly_schedule empty, no days");
    const char* const bad_ws[] = {
        "{\"dayofweek\":[\"monday\"]}",
        "{\"transitions\":{\"heatSetpoint\":16,\"transitionTime\":0}}",
        "{\"transitions\":[{\"heatSetpoint\":16,\"transitionTime\":0},{\"heatSetpoint\":16,\"transitionTime\":1},"
        "{\"heatSetpoint\":16,\"transitionTime\":2},{\"heatSetpoint\":16,\"transitionTime\":3},{\"heatSetpoint\":16,"
        "\"transitionTime\":4},{\"heatSetpoint\":16,\"transitionTime\":5},{\"heatSetpoint\":16,\"transitionTime\":6},"
        "{\"heatSetpoint\":16,\"transitionTime\":7},{\"heatSetpoint\":16,\"transitionTime\":8},{\"heatSetpoint\":16,"
        "\"transitionTime\":9},{\"heatSetpoint\":16,\"transitionTime\":10}]}",
        "{\"transitions\":[{\"heatSetpoint\":\"20\",\"transitionTime\":0}]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":0},{\"transitionTime\":60}]}",
        "{\"dayofweek\":[\"funday\"],\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":0}]}",
        "{\"dayofweek\":[3],\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":0}]}",
        "{\"dayofweek\":5,\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":0}]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":\"25\"}]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":\"a:b\"}]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":{\"hour\":6}}]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":70000}]}",
        "{\"transitions\":[{\"heatSetpoint\":400,\"transitionTime\":0}]}",
        "{\"transitions\":[{\"heatSetpoint\":20}]}",
        "{\"transitions\":[5]}",
        "{\"transitions\":[{\"heatSetpoint\":20,\"transitionTime\":0}]",
    };
    bool all_bad = true;
    for (const char* t : bad_ws)
        if (!refused(*d, "weekly_schedule", str(t))) { all_bad = false; std::printf("  accepted: %s\n", t); }
    check(all_bad && refused(*d, "weekly_schedule", num(1)), "w6_t7b5 R02: weekly_schedule malformed objects refused whole");
    // Writer edge cases from tzLocal.
    check(bytes(*r06, "hysteresis_temperature", real(0.55f)) == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x19, 0x00, 0x28, 0x05} &&
              bytes(*d, "deadzone_temperature", real(2.5f)) == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x19, 0x00, 0x28, 0x03} &&
              bytes(*d, "frost_protect", real(4.4f)) == std::vector<std::uint8_t>{0x10, 0x00, 0x02, 0x01, 0xF0, 0x29, 0x90, 0x01} &&
              refused(*r06, "hysteresis_temperature", real(12.8f)) && refused(*d, "heat_protect", num(400)) &&
              refused(*d, "frost_protect", str("5")),
          "w6_t7b5: hysteresis cut, Math.round half up, wire range and assertNumber refusals");
    using B = std::vector<std::uint8_t>;
    check(bytes(*d, "child_lock", yes()) == B{0x10, 0x00, 0x02, 0x01, 0x00, 0x30, 0x01}, "w6_t7b5: child_lock true = LOCK");
    check(bytes(*r06, "relay_type", yes()) == B{0x10, 0x00, 0x02, 0x0A, 0xF0, 0x10, 0x00}, "w6_t7b5: relay_type true = NC = 0");
    check(bytes(*r09, "mode_child_lock", str("all")) == B{0x10, 0x00, 0x02, 0x0D, 0xF0, 0x10, 0x01}, "w6_t7b5: mode_child_lock all = 1");
    check(bytes(*r06, "schedule_mode", str("OFF")) == B{0x10, 0x00, 0x02, 0x07, 0xF0, 0x30, 0x00} &&
              bytes(*r06, "schedule_mode", str("oFf")) == B{0x10, 0x00, 0x02, 0x07, 0xF0, 0x30, 0x00} &&
              bytes(*r06, "schedule_mode", num(7)) == B{0x10, 0x00, 0x02, 0x07, 0xF0, 0x30, 0x03},
          "w6_t7b5: schedule_mode getFromLookup: upper / lower case of the text, a number naming a label");
    check(refused(*r06, "schedule_mode", str("Weekly")) && refused(*r06, "brightness_level", str("LoW")) && refused(*r06, "settings_reset", str("default")) &&
              refused(*d, "eco_mode", str("maybe")) && refused(*d, "fan_mode", num(2)) && refused(*d, "sensor", num(5)),
          "w6_t7b5: lookup / binary refusals");
    // OS_Thermostat_r01 / rK1 / r0b: m.thermostat weeklySchedule (bare key on the two-endpoint defs).
    for (const char* m : {"OS_Thermostat_r01", "OS_Thermostat_rK1", "OS_Thermostat_r0b"}) {
        const PreparedDefinition* os = named(m);
        std::snprintf(what, sizeof what, "w6_t7b5 %s: weekly_schedule expose, write, decode (bare key)", m);
        if (!os) { check(false, what); continue; }
        const DispatchResult ro = dispatch_zcl(*os, 0x0201, 2, {0x09, 0x05, 0x00, 1, 0x01, 0x01, 0x00, 0x00, 0xD0, 0x07}, ctx);
        check(exp_is(*os, "weekly_schedule", ExposeType::String, Access::StateSet) &&
                  bytes(*os, "weekly_schedule", str("{\"dayofweek\":\"sunday\",\"transitions\":[{\"heatSetpoint\":20,"
                                                    "\"transitionTime\":0}]}")) ==
                      std::vector<std::uint8_t>({0x01, 0x00, 0x01, 1, 0x01, 0x01, 0x00, 0x00, 0xD0, 0x07}) &&
                  r_str(ro, "weekly_schedule", "\x1D{\"days\":[\"sunday\"],\"transitions\":[{\"time\":0,\"heating_setpoint\":20}]}"),
              what);
    }
    // Decode classes z2m's run does not sample: relay_type raw 2 (≠ 1 → NC = true), child_lock raw 5 (LOCK).
    check(r_bool(dispatch_zcl(*r06, 0x0201, 1, report(0xF00A, 0x20, {2}), ctx), "relay_type", true) &&
              r_bool(dispatch_zcl(*d, 0x0204, 1, report(0x0001, 0x30, {5}), ctx), "child_lock", true) &&
              r_bool(dispatch_zcl(*r09, 0x0201, 1, report(0xF00D, 0x10, {1}), ctx), "mode_child_lock", false),
          "w6_t7b5: relay_type / mode_child_lock value_on is the not-1 word; child_lock any non-zero LOCK");
}

// ── MakeGood MG-GPO02Z / MG-AU03 / MG-AU01ZLMV01-XX: backlight_color (DP 107) and accumulated energy (DP 20) ──
const char* g_kept_backlight = nullptr;
bool kept_backlight(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (!g_kept_backlight || std::strcmp(key, "backlight_color") != 0 || std::strlen(g_kept_backlight) >= cap) return false;
    std::strcpy(out, g_kept_backlight);
    return true;
}
// A clock that moves 11 s per frame: frames that share TSN 0 are not retransmits (z2m keeps a TSN 10 s; W6-T7c3
// dedup, T7b5 review I1, W6-H).
std::uint32_t g_t7b5_tick = 0;
std::uint32_t t7b5_tick() { return g_t7b5_tick += 11000; }
void w6_t7b5_makegood() {
    RuntimeContext& ctx = test_ctx();
    ctx.now_ms = t7b5_tick;
    static RuntimeStore<2> store;
    store.reset(0);
    ctx.store = &store;
    ctx.store_get = &RuntimeStore<2>::get;
    ctx.device_index = 0;
    using B = std::vector<std::uint8_t>;
    const PreparedDefinition* gpo = resolve("TS0601", "_TZE200_lq0ffndf");
    const PreparedDefinition* au3 = resolve("TS0601", "_TZE200_4jvmbiph");
    const PreparedDefinition* au1 = resolve("TS0601", "_TZE200_xnwxmj8z");
    if (!is(gpo, "MG-GPO02Z") || !is(au3, "MG-AU03") || !is(au1, "MG-AU01ZLMV01-XX")) {
        check(false, "w6_t7b5: MakeGood MG-GPO02Z / MG-AU03 / MG-AU01ZLMV01-XX resolve");
        return;
    }
    for (const PreparedDefinition* d : {gpo, au3, au1}) {
        const Expose* en = find_expose(*d, "energy");
        char what[96];
        std::snprintf(what, sizeof what, "w6_t7b5 %s: energy (kWh, state) and backlight_color (object) exposed", d->model);
        check(en && en->access == Access::State && en->unit && !std::strcmp(en->unit, "kWh") &&
                  exp_is(*d, "backlight_color", ExposeType::String, Access::StateSet),
              what);
    }
    // backlightColorConverter(2).from: mode byte, then per socket on_brightness u8, on_hue / on_saturation u16 BE,
    // off_brightness u8, off_hue / off_saturation u16 BE.
    const B two = {0x01, 100, 0x00, 0x00, 0x03, 0xE8, 10, 0x00, 0xF0, 0x03, 0xE8,
                   50, 0x00, 0x78, 0x01, 0xF4, 5, 0x01, 0x2C, 0x00, 0x64};
    check(r_str(tuya_dp(*gpo, 107, 0x00, two, &ctx), "backlight_color",
                "\x1D{\"mode\":\"multi\",\"socket1\":{\"on_brightness\":100,\"on_hue\":0,\"on_saturation\":1000,"
                "\"off_brightness\":10,\"off_hue\":240,\"off_saturation\":1000},\"socket2\":{\"on_brightness\":50,"
                "\"on_hue\":120,\"on_saturation\":500,\"off_brightness\":5,\"off_hue\":300,\"off_saturation\":100}}"),
          "w6_t7b5 MG-GPO02Z: DP 107 → backlight_color object");
    const B one = {0x00, 255, 0xFF, 0xFF, 0xFF, 0xFF, 255, 0xFF, 0xFF, 0xFF, 0xFF};
    check(r_str(tuya_dp(*au1, 107, 0x00, one, &ctx), "backlight_color",
                "\x1D{\"mode\":\"single\",\"socket1\":{\"on_brightness\":255,\"on_hue\":65535,\"on_saturation\":65535,"
                "\"off_brightness\":255,\"off_hue\":65535,\"off_saturation\":65535}}") &&
              !tuya_dp(*gpo, 107, 0x00, one, &ctx).merged.find("backlight_color") &&
              !tuya_dp(*au3, 107, 0x00, two, &ctx).merged.find("backlight_color"),
          "w6_t7b5 MakeGood: DP 107 worst-case bytes; a blob of the wrong length publishes nothing");
    // energyConverter: DP 20 is an increment in Wh; the total accumulates, zero / no growth keeps it.
    store.reset(0);
    const auto e1 = tuya_dp(*gpo, 20, 0x02, {0x00, 0x00, 0x04, 0xD2}, &ctx);
    const auto e2 = tuya_dp(*gpo, 20, 0x02, {0x00, 0x00, 0x00, 0x05}, &ctx);
    const auto e3 = tuya_dp(*gpo, 20, 0x02, {0x00, 0x00, 0x00, 0x00}, &ctx);
    for (int i = 0; i < 1000; ++i) tuya_dp(*gpo, 20, 0x02, {0x00, 0x00, 0x00, 0x01}, &ctx);
    const auto e4 = tuya_dp(*gpo, 20, 0x02, {0x00, 0x00, 0x00, 0x00}, &ctx);
    check(r_float(e1, "energy", 1.234) && r_float(e2, "energy", 1.239) && r_float(e3, "energy", 1.239) &&
              r_float(e4, "energy", 2.239),
          "w6_t7b5 MG-GPO02Z: energy accumulates DP 20 increments (1000 × 1 Wh = 1 kWh, no rounding loss)");
    // backlightColorConverter.to: merged over defaults (no kept state), clamped, Math.round, [...buffer] raw DP 107.
    bytes_are(encode(*gpo, "backlight_color",
                     str("{\"mode\":\"multi\",\"socket1\":{\"on_brightness\":80,\"on_hue\":120,\"on_saturation\":900,"
                         "\"off_brightness\":20,\"off_hue\":200,\"off_saturation\":500},\"socket2\":{\"on_brightness\":"
                         "100.4,\"on_hue\":400,\"on_saturation\":-5}}"), ctx),
              {0x01, 0x00, 0x00, 0x00, 0x01, 107, 0x00, 0x00, 21, 0x01, 80, 0x00, 0x78, 0x03, 0x84, 20, 0x00, 0xC8,
               0x01, 0xF4, 100, 0x01, 0x67, 0x00, 0x00, 10, 0x00, 0xF0, 0x03, 0xE8},
              "w6_t7b5 MG-GPO02Z: backlight_color write, defaults for socket2's missing features, clamps");
    bytes_are(encode(*au1, "backlight_color", str("{}"), ctx),
              {0x01, 0x00, 0x00, 0x00, 0x01, 107, 0x00, 0x00, 11, 0x00, 100, 0x00, 0x00, 0x03, 0xE8, 10, 0x00, 0xF0, 0x03, 0xE8},
              "w6_t7b5 MG-AU01ZLMV01-XX: backlight_color {} = single + defaults");
    // Merged over the kept state: socket1 kept, socket2 written; kept mode multi.
    g_kept_backlight = "{\"mode\":\"multi\",\"socket1\":{\"on_brightness\":7,\"on_hue\":8,\"on_saturation\":9,"
                       "\"off_brightness\":1,\"off_hue\":2,\"off_saturation\":3}}";
    ctx.state_text = &kept_backlight;
    bytes_are(encode(*gpo, "backlight_color", str("{\"socket2\":{\"on_hue\":\"120\"},\"socket1\":{\"off_hue\":359.5}}"), ctx),
              {0x01, 0x00, 0x00, 0x00, 0x01, 107, 0x00, 0x00, 21, 0x01, 7, 0x00, 0x08, 0x00, 0x09, 1, 0x01, 0x67,
               0x00, 0x03, 100, 0x00, 0x78, 0x03, 0xE8, 10, 0x00, 0xF0, 0x03, 0xE8},
              "w6_t7b5 MG-GPO02Z: backlight_color merged over the kept object (numeric text, 359.5 → 359)");
    ctx.state_text = nullptr;
    g_kept_backlight = nullptr;
    const char* const bad[] = {
        "{\"mode\":\"rainbow\"}", "{\"socket1\":\"red\"}", "{\"socket1\":{\"on_hue\":\"abc\"}}",
        "{\"socket1\":{\"on_hue\":null}}", "{\"socket1\":{\"on_hue\":true}}", "{\"socket1\":{\"on_hue\":[1]}}",
        "{\"mode\":\"single\"", "[1,2]",
    };
    bool all_bad = true;
    for (const char* t : bad)
        if (!encode(*gpo, "backlight_color", str(t), ctx).r.ok == false) { all_bad = false; std::printf("  accepted: %s\n", t); }
    check(all_bad && !encode(*gpo, "backlight_color", num(1), ctx).r.ok,
          "w6_t7b5 MG-GPO02Z: backlight_color malformed objects refused whole");
}

// ── Lixee ZLinky_TIC: relais_breakout / status_register_breakout (lixee_private_fz), published as z2m does ──
std::vector<std::uint8_t> octet_report(std::uint16_t attr, const char* s) {
    std::vector<std::uint8_t> f = {0x18, 0x01, 0x0A, static_cast<std::uint8_t>(attr), static_cast<std::uint8_t>(attr >> 8),
                                   0x41, static_cast<std::uint8_t>(std::strlen(s))};
    f.insert(f.end(), s, s + std::strlen(s));
    return f;
}
void w6_t7b5_lixee() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = named("ZLinky_TIC");
    if (!d) { check(false, "w6_t7b5: ZLinky_TIC resolves"); return; }
    const DispatchResult rr = dispatch_zcl(*d, 0xFF66, 1, report(0x0224, 0x21, {0x85, 0x00}), ctx);
    check(r_str(rr, "relais_breakout", "\x1D{\"relais1\":1,\"relais2\":0,\"relais3\":1,\"relais4\":0,\"relais5\":0,"
                                       "\"relais6\":0,\"relais7\":0,\"relais8\":1}") && rr.merged.find("relais"),
          "w6_t7b5 ZLinky_TIC: relais 0x85 → relais_breakout, relais kept");
    // Expected objects computed by z2m's own breakout code (statusRegister → Number(`0x${val}`)).
    check(r_str(dispatch_zcl(*d, 0xFF66, 1, octet_report(0x0217, "003A4301"), ctx), "status_register_breakout",
                "\x1D{\"contact_sec\":\"ouvert\",\"organe_coupure\":\"ferme\",\"cache_borne_dist\":\"ferme\","
                "\"surtension_phase\":0,\"depassement_ref_pow\":0,\"producteur\":1,\"sens_energie_active\":\"negative\","
                "\"tarif_four\":\"index_1\",\"tarif_dist\":\"index_2\",\"horloge\":\"correcte\",\"type_tic\":\"standard\","
                "\"comm_euridis\":\"activee avec securite\",\"etat_cpl\":\"nouveau_verrouille\",\"sync_cpl\":"
                "\"non_synchronise\",\"tempo_jour\":\"UNDEF\",\"tempo_demain\":\"UNDEF\",\"preavis_pointe_mobile\":"
                "\"AUCUN\",\"pointe_mobile\":\"AUCUN\"}"),
          "w6_t7b5 ZLinky_TIC: statusRegister 003A4301 → status_register_breakout");
    static const char* const kNaN =
        "\x1D{\"contact_sec\":\"ferme\",\"organe_coupure\":\"ferme\",\"cache_borne_dist\":\"ferme\","
        "\"surtension_phase\":0,\"depassement_ref_pow\":0,\"producteur\":0,\"sens_energie_active\":"
        "\"positive\",\"tarif_four\":\"index_1\",\"tarif_dist\":\"index_1\",\"horloge\":\"correcte\","
        "\"type_tic\":\"historique\",\"comm_euridis\":\"desactivee\",\"etat_cpl\":\"nouveau_deverrouille\","
        "\"sync_cpl\":\"non_synchronise\",\"tempo_jour\":\"UNDEF\",\"tempo_demain\":\"UNDEF\","
        "\"preavis_pointe_mobile\":\"AUCUN\",\"pointe_mobile\":\"AUCUN\"}";
    check(r_str(dispatch_zcl(*d, 0xFF66, 1, octet_report(0x0217, " FFFFFFFF "), ctx), "status_register_breakout",
                "\x1D{\"contact_sec\":\"ouvert\",\"cache_borne_dist\":\"ouvert\",\"surtension_phase\":1,"
                "\"depassement_ref_pow\":1,\"producteur\":1,\"sens_energie_active\":\"negative\",\"tarif_four\":"
                "\"index_16\",\"tarif_dist\":\"index_4\",\"horloge\":\"degradee\",\"type_tic\":\"standard\","
                "\"comm_euridis\":\"activee avec securite\",\"sync_cpl\":\"synchronise\",\"tempo_jour\":\"ROUGE\","
                "\"tempo_demain\":\"ROUGE\",\"preavis_pointe_mobile\":\"PM3\",\"pointe_mobile\":\"PM3\"}") &&
              r_str(dispatch_zcl(*d, 0xFF66, 1, octet_report(0x0217, "FFFFFFFF\x01"), ctx), "status_register_breakout", kNaN) &&
              r_str(dispatch_zcl(*d, 0xFF66, 1, octet_report(0x0217, "zz"), ctx), "status_register_breakout", kNaN),
          "w6_t7b5 ZLinky_TIC: blanks trimmed; a control byte or no hex makes NaN = 0 as z2m");
    std::string longhex(200, 'F');
    const DispatchResult rl = dispatch_zcl(*d, 0xFF66, 1, octet_report(0x0217, longhex.c_str()), ctx);
    check(rl.merged.find("status_register_breakout") != nullptr, "w6_t7b5 ZLinky_TIC: 200-digit register bounded");
}
