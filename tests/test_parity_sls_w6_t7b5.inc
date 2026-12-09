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
