// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-T7b4 — the composites tier (included by test_parity_sls_w6.cpp). Wire bytes from z2m v26.139.0
// (test/inovelli.test.ts, lib/inovelli.ts; the z2m run of VZM36 / VZM35-SN).

// A manufacturer-specific (code 0x122F) attribute report from the device.
std::vector<std::uint8_t> ino_report(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> v) {
    std::vector<std::uint8_t> f = {0x1C, 0x2F, 0x12, 0x01, 0x0A, static_cast<std::uint8_t>(attr),
                                   static_cast<std::uint8_t>(attr >> 8), type};
    f.insert(f.end(), v.begin(), v.end());
    return f;
}
bool r_bool(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    const bool ok = v && v->type == ValueType::Bool && v->b == want;
    if (!ok) std::printf("  %s: got %s\n", key, v ? (v->type == ValueType::Bool ? (v->b ? "true" : "false") : "other") : "nothing");
    return ok;
}

void w6_t7b4_inovelli() {
    RuntimeContext& ctx = test_ctx();
    auto refused = [&](const PreparedDefinition& d, const char* key, const Value& v) { return !encode(d, key, v, ctx).r.ok; };
    for (const char* m : {"VZM30-SN", "VZM31-SN", "VZM32-SN", "VZM35-SN"}) {
        const PreparedDefinition* d = named(m);
        char what[160];
        if (!d) { std::snprintf(what, sizeof what, "w6_t7b4: %s resolves", m); check(false, what); continue; }
        const bool energy = std::strcmp(m, "VZM35-SN") != 0;
        std::snprintf(what, sizeof what, "w6_t7b4 %s: led_effect / individual_led_effect / notificationComplete%s", m,
                      energy ? " / energy_reset" : "");
        const Expose* le = find_expose(*d, "led_effect");
        const Expose* ie = find_expose(*d, "individual_led_effect");
        const Expose* nc = find_expose(*d, "notificationComplete");
        const Expose* er = find_expose(*d, "energy_reset");
        check(le && le->access == Access::StateSet && ie && ie->access == Access::StateSet && nc &&
                  nc->access == Access::State && nc->enum_count == 9 && (energy ? (er && er->access == Access::Set) : !er),
              what);
        // z2m test "should send ledEffect command with correct params" / "should clamp values".
        std::snprintf(what, sizeof what, "w6_t7b4 %s: led_effect chase 100 / 80 / 30", m);
        bytes_are(encode(*d, "led_effect", str("{\"effect\":\"chase\",\"color\":100,\"level\":80,\"duration\":30}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x01, 0x05, 0x64, 0x50, 0x1E}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: led_effect clamps 300 / 200 / 999", m);
        bytes_are(encode(*d, "led_effect", str("{\"effect\":\"solid\",\"color\":300,\"level\":200,\"duration\":999}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x01, 0x01, 0xFF, 0x64, 0xFF}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: led_effect numeric text, fraction truncated, negative 0", m);
        bytes_are(encode(*d, "led_effect", str("{\"duration\":\"12\",\"effect\":\"clear_effect\",\"color\":-5,\"level\":7.9}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x01, 0xFF, 0x00, 0x07, 0x0C}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: led_effect malformed / incomplete objects refused", m);
        check(refused(*d, "led_effect", str("{\"effect\":\"blink\",\"color\":1,\"level\":1,\"duration\":1}")) &&
                  refused(*d, "led_effect", str("{\"effect\":\"solid\",\"level\":1,\"duration\":1}")) &&
                  refused(*d, "led_effect", str("{\"effect\":\"solid\",\"color\":\"red\",\"level\":1,\"duration\":1}")) &&
                  refused(*d, "led_effect", str("{\"effect\":\"solid\",\"color\":null,\"level\":1,\"duration\":1}")) &&
                  refused(*d, "led_effect", str("{\"effect\":\"solid\",\"color\":1,\"level\":1,\"duration\":1")) &&
                  refused(*d, "led_effect", str("[1,2,3]")) && refused(*d, "led_effect", str("solid")) &&
                  refused(*d, "led_effect", num(5)) &&
                  refused(*d, "led_effect", str("{\"effect\":5,\"color\":1,\"level\":1,\"duration\":1}")),
              what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: individual_led_effect led 1 -> 0", m);
        bytes_are(encode(*d, "individual_led_effect",
                         str("{\"led\":\"1\",\"effect\":\"solid\",\"color\":50,\"level\":50,\"duration\":10}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x03, 0x00, 0x01, 0x32, 0x32, 0x0A}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: individual_led_effect led 7 (number) -> 6, pulse", m);
        bytes_are(encode(*d, "individual_led_effect",
                         str("{\"led\":7,\"effect\":\"pulse\",\"color\":200,\"level\":100,\"duration\":255}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x03, 0x06, 0x04, 0xC8, 0x64, 0xFF}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: individual_led_effect clamps led 99 / 500 / 300 / 999", m);
        bytes_are(encode(*d, "individual_led_effect",
                         str("{\"led\":\"99\",\"effect\":\"off\",\"color\":500,\"level\":300,\"duration\":999}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x03, 0x06, 0x00, 0xFF, 0x64, 0xFF}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: individual_led_effect led 0 -> 0, led '3x' -> 2 (parseInt)", m);
        bytes_are(encode(*d, "individual_led_effect",
                         str("{\"led\":\"0\",\"effect\":\"rising\",\"color\":0,\"level\":0,\"duration\":0}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x03, 0x00, 0x07, 0x00, 0x00, 0x00}, what);
        bytes_are(encode(*d, "individual_led_effect",
                         str("{\"led\":\"3x\",\"effect\":\"aurora\",\"color\":0,\"level\":0,\"duration\":0}"), ctx),
                  {0x15, 0x2F, 0x12, 0x00, 0x03, 0x02, 0x08, 0x00, 0x00, 0x00}, what);
        std::snprintf(what, sizeof what, "w6_t7b4 %s: individual_led_effect bad led / chase-only effect refused", m);
        check(refused(*d, "individual_led_effect", str("{\"led\":\"x\",\"effect\":\"off\",\"color\":1,\"level\":1,\"duration\":1}")) &&
                  refused(*d, "individual_led_effect", str("{\"effect\":\"off\",\"color\":1,\"level\":1,\"duration\":1}")) &&
                  refused(*d, "individual_led_effect", str("{\"led\":\"1\",\"effect\":\"fast_siren\",\"color\":1,\"level\":1,\"duration\":1}")),
              what);
        if (energy) {
            std::snprintf(what, sizeof what, "w6_t7b4 %s: energy_reset -> energyReset (0x02)", m);
            bytes_are(encode(*d, "energy_reset", str("reset"), ctx), {0x15, 0x2F, 0x12, 0x00, 0x02}, what);
        }
        // ledEffectComplete: client-to-server, code 0x122F, INT8 notificationType.
        std::snprintf(what, sizeof what, "w6_t7b4 %s: notificationComplete -1 / 0 / 16 / 7", m);
        check(r_str(dispatch_zcl(*d, 0xFC31, 1, {0x05, 0x2F, 0x12, 0x01, 0x24, 0xFF}, ctx), "notificationComplete",
                    "CONFIG_BUTTON_DOUBLE_PRESS") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, {0x05, 0x2F, 0x12, 0x01, 0x24, 0x00}, ctx), "notificationComplete", "LED_1") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, {0x05, 0x2F, 0x12, 0x01, 0x24, 0x10}, ctx), "notificationComplete", "ALL_LEDS") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, {0x05, 0x2F, 0x12, 0x01, 0x24, 0x07}, ctx), "notificationComplete", "Unknown"),
              what);
    }

    // VZM31-SN parameters z2m adds from firmware 3.05 / 3.07.
    if (const PreparedDefinition* d = named("VZM31-SN")) {
        bytes_are(encode(*d, "dimmingAlgorithm", str("New dimming algorithm (v3.04)"), ctx),
                  {0x14, 0x2F, 0x12, 0x00, 0x02, 0x1B, 0x00, 0x20, 0x01}, "w6_t7b4 VZM31-SN: dimmingAlgorithm");
        bytes_are(encode(*d, "auxDetectionLevel", num(3), ctx), {0x14, 0x2F, 0x12, 0x00, 0x02, 0x7C, 0x00, 0x20, 0x03},
                  "w6_t7b4 VZM31-SN: auxDetectionLevel");
        check(r_uint(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x00A5, 0x20, {0x02}), ctx), "dumbDetectionLevel", 2) &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x001B, 0x20, {0x00}), ctx), "dimmingAlgorithm",
                        "Old dimming algorithm (v2.18)") &&
                  find_expose(*d, "dumbDetectionLevel") && find_expose(*d, "auxDetectionLevel") &&
                  find_expose(*d, "dimmingAlgorithm"),
              "w6_t7b4 VZM31-SN: dumbDetectionLevel / dimmingAlgorithm decode + exposes");
    } else check(false, "w6_t7b4: VZM31-SN resolves");

    // Fan: VZM35-SN on endpoint 1 (z2m test "fan_mode toZigbee (VZM35-SN)", "breezeMode toZigbee (VZM35-SN)").
    if (const PreparedDefinition* d = named("VZM35-SN")) {
        check(!find_expose(*d, "state") && !find_expose(*d, "brightness") && find_expose(*d, "fan_state") &&
                  find_expose(*d, "fan_mode") && find_expose(*d, "breezeMode"),
              "w6_t7b4 VZM35-SN: fan_state / fan_mode / breezeMode (no state / brightness)");
        bytes_are(encode(*d, "fan_mode", str("low"), ctx), {0x01, 0x00, 0x04, 0x02, 0xFF, 0xFF, 0x00, 0x00}, "w6_t7b4 VZM35-SN: fan_mode low");
        bytes_are(encode(*d, "fan_mode", str("medium"), ctx), {0x01, 0x00, 0x04, 0x56, 0xFF, 0xFF, 0x00, 0x00}, "w6_t7b4 VZM35-SN: fan_mode medium");
        bytes_are(encode(*d, "fan_mode", str("high"), ctx), {0x01, 0x00, 0x04, 0xAA, 0xFF, 0xFF, 0x00, 0x00}, "w6_t7b4 VZM35-SN: fan_mode high");
        check(refused(*d, "fan_mode", str("turbo")) && refused(*d, "fan_mode", num(2)), "w6_t7b4 VZM35-SN: fan_mode word only");
        bytes_are(encode(*d, "fan_state", str("ON"), ctx), {0x01, 0x00, 0x01}, "w6_t7b4 VZM35-SN: fan_state ON");
        bytes_are(encode(*d, "fan_state", str("off"), ctx), {0x01, 0x00, 0x00}, "w6_t7b4 VZM35-SN: fan_state off");
        bytes_are(encode(*d, "fan_state", yes(), ctx), {0x01, 0x00, 0x01}, "w6_t7b4 VZM35-SN: fan_state true");
        bytes_are(encode(*d, "fan_state", str("0"), ctx), {0x01, 0x00, 0x00}, "w6_t7b4 VZM35-SN: fan_state \"0\"");
        bytes_are(encode(*d, "fan_state", str("Toggle"), ctx), {0x01, 0x00, 0x02}, "w6_t7b4 VZM35-SN: fan_state toggle");
        check(refused(*d, "fan_state", num(2)) && refused(*d, "fan_state", str("open")), "w6_t7b4 VZM35-SN: fan_state refusals");
        Encoded b = encode(*d, "breezeMode",
                           str("{\"speed1\":\"low\",\"time1\":10,\"speed2\":\"medium\",\"time2\":15,\"speed3\":\"high\","
                               "\"time3\":20,\"speed4\":\"low\",\"time4\":5,\"speed5\":\"medium\",\"time5\":10}"), ctx);
        bytes_are(b, {0x14, 0x2F, 0x12, 0x00, 0x02, 0x81, 0x00, 0x23, 0x89, 0x33, 0x15, 0x0A}, "w6_t7b4 VZM35-SN: breezeMode 5 steps");
        bytes_are(encode(*d, "breezeMode",
                         str("{\"speed1\":\"high\",\"time1\":5,\"speed2\":\"off\",\"time2\":0,\"speed3\":\"low\",\"time3\":10}"), ctx),
                  {0x14, 0x2F, 0x12, 0x00, 0x02, 0x81, 0x00, 0x23, 0x07, 0x00, 0x00, 0x00}, "w6_t7b4 VZM35-SN: breezeMode stops at speed2 off");
        check(refused(*d, "breezeMode", str("{\"speed1\":\"low\"}")) &&
                  refused(*d, "breezeMode", str("{\"speed1\":\"low\",\"time1\":5,\"speed2\":\"low\"}")) &&
                  refused(*d, "breezeMode", str("{\"speed1\":\"low\",\"time1\":-10}")) &&
                  refused(*d, "breezeMode", str("{\"speed1\":\"low\",\"time1\":5")),
              "w6_t7b4 VZM35-SN: breezeMode missing time / negative total / malformed refused");
        check(r_str(dispatch_zcl(*d, 0x0008, 1, report(0x0000, 0x20, {0x00}), ctx), "fan_mode", "low") &&
                  r_str(dispatch_zcl(*d, 0x0008, 1, report(0x0000, 0x20, {0x04}), ctx), "fan_mode", "smart") &&
                  r_str(dispatch_zcl(*d, 0x0008, 1, report(0x0000, 0x20, {0x56}), ctx), "fan_mode", "medium") &&
                  r_str(dispatch_zcl(*d, 0x0008, 1, report(0x0000, 0x20, {0xFF}), ctx), "fan_mode", "high") &&
                  r_bool(dispatch_zcl(*d, 0x0006, 1, report(0x0000, 0x10, {0x01}), ctx), "fan_state", true),
              "w6_t7b4 VZM35-SN: fan_mode (level 0 -> low, 4 smart, 86 medium, 255 high), fan_state");
        check(r_str(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x0081, 0x23, {0x07, 0x00, 0x00, 0x00}), ctx), "breeze_mode",
                    "\x1D{\"speed1\":\"high\",\"duration1\":5,\"speed2\":\"off\",\"duration2\":0,\"speed3\":\"off\","
                    "\"duration3\":0,\"speed4\":\"off\",\"duration4\":0,\"speed5\":\"off\",\"duration5\":0}") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x0081, 0x23, {0x89, 0x33, 0x15, 0x0A}), ctx), "breeze_mode",
                        "\x1D{\"speed1\":\"low\",\"duration1\":10,\"speed2\":\"medium\",\"duration2\":15,\"speed3\":\"high\","
                        "\"duration3\":20,\"speed4\":\"low\",\"duration4\":5,\"speed5\":\"medium\",\"duration5\":10}") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x0081, 0x23, {0xFF, 0xFF, 0xFF, 0xFF}), ctx), "breeze_mode",
                        "\x1D{\"speed1\":\"high\",\"duration1\":75,\"speed2\":\"high\",\"duration2\":75,\"speed3\":\"high\","
                        "\"duration3\":75,\"speed4\":\"high\",\"duration4\":75,\"speed5\":\"high\",\"duration5\":75}"),
              "w6_t7b4 VZM35-SN: breeze_mode decode (worst case all ones)");
    } else check(false, "w6_t7b4: VZM35-SN resolves");

    // VZM36: light on 1, fan on 2, parameters per endpoint.
    if (const PreparedDefinition* d = named("VZM36")) {
        check(d->endpoint_map_count == 2 && d->default_endpoint == 1 && find_expose(*d, "smartBulbMode_2") &&
                  find_expose(*d, "quickStartLevel_1") && !find_expose(*d, "quickStartLevel_2") &&
                  !find_expose(*d, "dimmingSpeedUpRemote") && find_expose(*d, "breezeMode") && find_expose(*d, "fan_mode"),
              "w6_t7b4 VZM36: exposes per endpoint");
        DispatchResult r1 = dispatch_zcl(*d, 0x0006, 2, report(0x0000, 0x10, {0x01}), ctx);
        check(r_bool(r1, "fan_state", true) && !r1.merged.find("state") && !r1.merged.find("state_2"),
              "w6_t7b4 VZM36: endpoint 2 onOff -> fan_state only");
        DispatchResult r2 = dispatch_zcl(*d, 0x0006, 1, report(0x0000, 0x10, {0x01}), ctx);
        check(r_bool(r2, "state", true) && !r2.merged.find("fan_state"), "w6_t7b4 VZM36: endpoint 1 onOff -> state only");
        DispatchResult r3 = dispatch_zcl(*d, 0x0008, 2, report(0x0000, 0x20, {0xAA}), ctx);
        check(r_str(r3, "fan_mode", "high") && !r3.merged.find("brightness"), "w6_t7b4 VZM36: endpoint 2 level -> fan_mode");
        check(r_uint(dispatch_zcl(*d, 0x0008, 1, report(0x0000, 0x20, {0x7F}), ctx), "brightness", 127),
              "w6_t7b4 VZM36: endpoint 1 level -> brightness");
        check(r_str(dispatch_zcl(*d, 0xFC31, 2, ino_report(0x0034, 0x10, {0x01}), ctx), "smartBulbMode_2", "Smart Fan Mode") &&
                  r_str(dispatch_zcl(*d, 0xFC31, 1, ino_report(0x0034, 0x10, {0x01}), ctx), "smartBulbMode_1", "Smart Bulb Mode") &&
                  r_uint(dispatch_zcl(*d, 0xFC31, 2, ino_report(0x000C, 0x21, {0xD2, 0x04}), ctx), "autoTimerOff_2", 1234) &&
                  r_str(dispatch_zcl(*d, 0xFC31, 2, ino_report(0x0102, 0x10, {0x01}), ctx), "outputMode_2", "Exhaust Fan (On/Off)"),
              "w6_t7b4 VZM36: parameters decode per endpoint");
        check(!dispatch_zcl(*d, 0xFC31, 1, ino_report(0x0081, 0x23, {0x07, 0x00, 0x00, 0x00}), ctx).merged.find("breeze_mode") &&
                  dispatch_zcl(*d, 0xFC31, 2, ino_report(0x0081, 0x23, {0x07, 0x00, 0x00, 0x00}), ctx).merged.find("breeze_mode"),
              "w6_t7b4 VZM36: breeze_mode from endpoint 2 only");
        ctx.tz_endpoint = 2;
        bytes_are(encode(*d, "smartBulbMode", str("Smart Fan Mode"), ctx), {0x14, 0x2F, 0x12, 0x00, 0x02, 0x34, 0x00, 0x10, 0x01},
                  "w6_t7b4 VZM36: smartBulbMode_2 Smart Fan Mode");
        check(refused(*d, "smartBulbMode", str("Smart Bulb Mode")) && refused(*d, "quickStartLevel", num(128)) &&
                  refused(*d, "dimmingMode", str("Trailing edge")),
              "w6_t7b4 VZM36: endpoint 1 words / endpoint-1-only parameters refused on endpoint 2");
        bytes_are(encode(*d, "dimmingSpeedUpRemote", num(64), ctx), {0x14, 0x2F, 0x12, 0x00, 0x02, 0x01, 0x00, 0x20, 0x40},
                  "w6_t7b4 VZM36: dimmingSpeedUpRemote_2 64");
        ctx.tz_endpoint = 1;
        bytes_are(encode(*d, "quickStartLevel", num(128), ctx), {0x14, 0x2F, 0x12, 0x00, 0x02, 0x18, 0x00, 0x20, 0x80},
                  "w6_t7b4 VZM36: quickStartLevel_1 128");
        bytes_are(encode(*d, "dimmingMode", str("Trailing edge"), ctx), {0x14, 0x2F, 0x12, 0x00, 0x02, 0x1A, 0x00, 0x20, 0x01},
                  "w6_t7b4 VZM36: dimmingMode_1 Trailing edge");
        check(refused(*d, "smartBulbMode", str("Smart Fan Mode")) && refused(*d, "autoTimerOff", num(65536)),
              "w6_t7b4 VZM36: endpoint 2 words refused on endpoint 1, autoTimerOff u16");
        ctx.tz_endpoint = 0;
        Encoded fm = encode(*d, "fan_mode", str("low"), ctx);
        check(fm.r.endpoint == 2, "w6_t7b4 VZM36: fan_mode goes to endpoint 2");
        bytes_are(fm, {0x01, 0x00, 0x04, 0x02, 0xFF, 0xFF, 0x00, 0x00}, "w6_t7b4 VZM36: fan_mode low");
        Encoded fs = encode(*d, "fan_state", str("ON"), ctx);
        check(fs.r.endpoint == 2 && fs.r.cluster_id == 0x0006, "w6_t7b4 VZM36: fan_state on endpoint 2");
        check(encode(*d, "breezeMode", str("{\"speed1\":\"low\",\"time1\":10}"), ctx).r.endpoint == 2,
              "w6_t7b4 VZM36: breezeMode on endpoint 2");
        check(d->config_steps_count == 4 && reads(*d, 0xFC31, 0x0018) && reads(*d, 0xFC31, 0x0102) && d->reports_count == 2 &&
                  binds(*d, 0xFC31),
              "w6_t7b4 VZM36: configure = z2m (reads per endpoint, onOff reporting 1 + 2)");
    } else check(false, "w6_t7b4: VZM36 resolves");
}

// W6-T7c2 fix round 2 (review m-C): TS0049 decodes z2m's datapoints; no genOnOff bind (z2m binds nothing).
void w6_t7c2_fix2() {
    const PreparedDefinition* d = resolve("TS0049", "_TZ3000_any");
    if (!d || !is(d, "TS0049")) { check(false, "w6_t7c2 fix2: TS0049 resolves"); return; }
    check(r_num(tuya_dp(*d, 26, 0x02, {0x00, 0x00, 0x00, 0x05}), "error_status", 5) &&
              r_bool(tuya_dp(*d, 101, 0x01, {0x01}), "state", true) &&
              r_bool(tuya_dp(*d, 101, 0x01, {0x00}), "state", false) &&
              r_num(tuya_dp(*d, 111, 0x02, {0x00, 0x00, 0x00, 0x3C}), "countdown", 60) &&
              r_str(tuya_dp(*d, 115, 0x04, {0x00}), "battery_state", "low") &&
              r_str(tuya_dp(*d, 115, 0x04, {0x02}), "battery_state", "high"),
          "w6_t7c2 fix2 m-C: TS0049 error_status / state / countdown / battery_state decode");
    check(!binds(*d, 0x0006), "w6_t7c2 fix2 m-C: TS0049 no genOnOff bind (z2m dump: none)");
}

// W6-T7b3 fix round 1 (w6_t7b3-review.md I-1 / I-2 / m-1 / m-2 / m-4 / m-5).
void w6_t7b3_fix1() {
    RuntimeContext& ctx = test_ctx();
    // m-5: z2m m.binary publishes valueOff for anything but valueOn (raw 2 -> OFF).
    struct Bin { const char* model; std::uint16_t cluster; std::vector<std::uint8_t> head; const char* key; };
    for (const Bin& b : {Bin{"3RWS18BZ", 0xFF01, {0x1C, 0x33, 0x12, 0x01, 0x0A, 0x10, 0x00, 0x20}, "water_leak_buzzer"},
                         Bin{"3RPL01084Z", 0x042E, {0x1C, 0x07, 0x14, 0x01, 0x0A, 0x07, 0xF0, 0x20}, "tvoc_alert_enable"},
                         Bin{"3RSP02064Z", 0xFF03, {0x1C, 0x07, 0x14, 0x01, 0x0A, 0x50, 0x00, 0x20}, "metering_only_mode"}}) {
        const PreparedDefinition* d = named(b.model);
        char what[120];
        std::snprintf(what, sizeof what, "w6_t7b3 fix1 m-5: %s %s raw 1 ON, raw 2 OFF", b.model, b.key);
        if (!d) { check(false, what); continue; }
        std::vector<std::uint8_t> f1 = b.head, f2 = b.head;
        f1.push_back(0x01);
        f2.push_back(0x02);
        check(r_bool(dispatch_zcl(*d, b.cluster, 1, f1, ctx), b.key, true) &&
                  r_bool(dispatch_zcl(*d, b.cluster, 1, f2, ctx), b.key, false),
              what);
    }
    // m-4: 3RSP02064Z settings reports with any code or none (herdsman resolves the custom cluster by id).
    if (const PreparedDefinition* d = named("3RSP02064Z")) {
        check(r_bool(dispatch_zcl(*d, 0xFF03, 1, {0x18, 0x01, 0x0A, 0x50, 0x00, 0x20, 0x01}, ctx), "metering_only_mode", true) &&
                  r_bool(dispatch_zcl(*d, 0xFF03, 1, {0x1C, 0x34, 0x12, 0x01, 0x0A, 0x50, 0x00, 0x20, 0x01}, ctx),
                         "metering_only_mode", true) &&
                  r_uint(dispatch_zcl(*d, 0xFF03, 1, {0x18, 0x01, 0x0A, 0x01, 0x00, 0x21, 0x3C, 0x00}, ctx),
                         "countdown_to_turn_off", 60) &&
                  r_uint(dispatch_zcl(*d, 0xFF03, 1, {0x1C, 0x07, 0x14, 0x01, 0x0A, 0x40, 0x00, 0x21, 0x0A, 0x00}, ctx),
                         "power_rise_threshold", 10),
              "w6_t7b3 fix1 m-4: 3RSP02064Z settings decode without the code / with another code / with 0x1407");
    } else check(false, "w6_t7b3 fix1: 3RSP02064Z resolves");
    // m-1: 3RTHS0324Z calibration -0.125 -> Math.round(-12.5) = -12 (0xFFF4), 0.125 -> 13.
    if (const PreparedDefinition* d = named("3RTHS0324Z")) {
        bytes_are(encode(*d, "celsius_degree_calibration", real(-0.125f), ctx),
                  {0x14, 0x07, 0x14, 0x00, 0x02, 0x31, 0x00, 0x29, 0xF4, 0xFF}, "w6_t7b3 fix1 m-1: 3RTHS0324Z -0.125 -> -12");
        bytes_are(encode(*d, "humidity_calibration", real(0.125f), ctx),
                  {0x14, 0x07, 0x14, 0x00, 0x02, 0x32, 0x00, 0x29, 0x0D, 0x00}, "w6_t7b3 fix1 m-1: 3RTHS0324Z 0.125 -> 13");
        bytes_are(encode(*d, "fahrenheit_degree_calibration", num(1), ctx),
                  {0x14, 0x07, 0x14, 0x00, 0x02, 0x33, 0x00, 0x29, 0x64, 0x00}, "w6_t7b3 fix1 m-1: 3RTHS0324Z 1 -> 100");
        check(!encode(*d, "celsius_degree_calibration", real(400.0f), ctx).r.ok, "w6_t7b3 fix1 m-1: 3RTHS0324Z 400 refused (int16)");
    } else check(false, "w6_t7b3 fix1: 3RTHS0324Z resolves");
    // m-2: 3RKS030Z set_weight_button 255.5 refused (Node writeUInt8 throws above 255).
    if (const PreparedDefinition* d = named("3RKS030Z"))
        check(!encode(*d, "set_weight_button", real(255.5f), ctx).r.ok && !encode(*d, "set_weight_button", str("255.2"), ctx).r.ok &&
                  encode(*d, "set_weight_button", num(255), ctx).r.ok,
              "w6_t7b3 fix1 m-2: 3RKS030Z set_weight_button 255.x refused, 255 taken");
    else check(false, "w6_t7b3 fix1: 3RKS030Z resolves");
    // I-2: GWA1531 lift reporting (and the bind) optional, as z2m's try / catch.
    if (const PreparedDefinition* d = resolve("GWA1531_Shutter", nullptr)) {
        bool opt = false;
        for (std::size_t i = 0; i < d->reports_count; ++i)
            if (d->reports[i].cluster_id == 0x0102 && d->reports[i].attr_id == 0x0008) opt = (d->reports[i].flags & kReportFlagOptional) != 0;
        check(opt && d->bindings_optional_count == 1, "w6_t7b3 fix1 I-2: GWA1531 lift reporting + bind optional");
    } else check(false, "w6_t7b3 fix1: GWA1531 resolves");
}

// Sonoff SWV plans (W6-T7b4): irrigation_plan_report_<ep> is one object (z2m), irrigation_plan_settings is state + set.
void w6_t7b4_sonoff_plans() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = named("SWV-ZF2");
    if (!d) { check(false, "w6_t7b4: SWV-ZF2 resolves"); return; }
    const Expose* st = find_expose(*d, "irrigation_plan_settings_1");
    const Expose* rp = find_expose(*d, "irrigation_plan_report_2");
    check(st && st->access == Access::StateSet && rp && rp->access == Access::State && rp->type == ExposeType::String &&
              !find_expose(*d, "irrigation_plan_index_1"),
          "w6_t7b4 SWV-ZF2: irrigation_plan_report_<ep> object, irrigation_plan_settings_<ep> state + set");
    // Worst case: every byte 0xFF (unknown loop mode left out, all numbers at their widest) stays one valid object.
    std::vector<std::uint8_t> f = {0x19, 0x01, 0x09};
    f.insert(f.end(), 28, 0xFF);
    const DispatchResult r = dispatch_zcl(*d, 0xFC11, 2, f, ctx);
    const Value* v = r.merged.find("irrigation_plan_report_2");
    JsonSpan o{};
    check(v && v->type == ValueType::StringRef && v->str && v->str[0] == kJsonTextMark &&
              json_parse(v->str + 1, kTextMax + 1, o) && o.kind() == '{' && !std::strstr(v->str, "loop_type_mode"),
          "w6_t7b4 SWV-ZF2: worst-case plan report is one bounded JSON object");
    f.resize(f.size() - 1);   // 27 bytes of plan: refused as z2m (payload.length < 28)
    check(!dispatch_zcl(*d, 0xFC11, 2, f, ctx).merged.find("irrigation_plan_report_2"),
          "w6_t7b4 SWV-ZF2: short plan report ignored");
}
