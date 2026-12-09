// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H3 — every "dangerous" / "visible" W6-H2 exclusion brought to z2m v26.139.0 (included by test_parity_sls_w6.cpp
// after the W6-H2 rows): each probe the W6-H2 library wrote differently from z2m, the house rule audited against
// z2m's own value_on / value_off words, a valid and an invalid row per changed safety key.

const H2Write kW6H3Rows[] = {
#include "test_parity_sls_w6_h3_rows.inc"
};

const H2Write kW6H3Fix1[] = {
#include "test_parity_sls_w6_h3_fix1.inc"
};

void w6_h3_rows() {
    const int m = w6_h2_rows(kW6H3Rows, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]), "w6_h3", 40);
    std::printf("w6_h3: %d of %zu rows differ from z2m\n", m, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]));
    const int f = w6_h2_rows(kW6H3Fix1, sizeof(kW6H3Fix1) / sizeof(kW6H3Fix1[0]), "w6_h3 fix1", 40);
    std::printf("w6_h3 fix1: %d of %zu explicit rows wrong\n", f, sizeof(kW6H3Fix1) / sizeof(kW6H3Fix1[0]));
    check(f == 0, "w6_h3 fix1: full z2m tables, no wildcard behind a refused system_mode, \"true\" is no Bool");
    std::printf("w6 rows: %d shadowed by an earlier converter of the key on the dispatch path (z2m\'s order)\n",
                g_w6_shadowed);
    // W6-H3 fix 3 (N-4): the shadowed rows are known (CTM MBD-S / CTM_MBD_Dim state behind kTzOnOff and the like); a
    // reordered converter list that hides more rows from the dispatch check fails here.
    // W6-H3 fix 4: Shelly SBTR-001AEU uses z2m's key occupied_heating_setpoint (expose, read, write).
    {
        const PreparedDefinition* sh = named("SBTR-001AEU");
        RuntimeContext& c = test_ctx();
        check(sh && find_expose(*sh, "occupied_heating_setpoint") && !find_expose(*sh, "current_heating_setpoint"),
              "w6_h3 fix4: SBTR-001AEU exposes occupied_heating_setpoint, not current_heating_setpoint");
        if (sh) {
            auto r = dispatch_zcl(*sh, 0x0201, 1, report(0x0012, 0x29, {0x66, 0x08}), c);
            check(r_float(r, "occupied_heating_setpoint", 21.5) && r.merged.find("current_heating_setpoint") == nullptr,
                  "w6_h3 fix4: SBTR-001AEU occupiedHeatingSetpoint 2150 reads as occupied_heating_setpoint 21.5");
        }
    }
    // W6-H3 fix 5: the second datapoint frames z2m sends after its sleep(500), and legacy.fz.etop_thermostat.
    {
        const PreparedDefinition* im = named("07703L");
        const PreparedDefinition* bht = named("BHT-002");
        RuntimeContext& c = test_ctx();
        if (!im || !bht) { check(false, "w6_h3 fix5: 07703L / BHT-002 registered"); }
        else {
            bytes_are(encode(*im, "system_mode", str("heat"), c), tuya_frame({1, 0x01, 0x00, 0x01, 0x01}), "w6_h3 fix5: 07703L heat → DP1 true");
            check(c.tz_frames_after == 1, "w6_h3 fix5: 07703L heat has a second frame");
            bytes_are(encode(*im, "system_mode", str("heat"), c, 1), tuya_frame({4, 0x04, 0x00, 0x01, 0x00}), "w6_h3 fix5: 07703L heat → then DP4 manual (0)");
            bytes_are(encode(*im, "system_mode", str("auto"), c, 1), tuya_frame({4, 0x04, 0x00, 0x01, 0x02}), "w6_h3 fix5: 07703L auto → then DP4 auto (2)");
            check(!encode(*im, "system_mode", str("off"), c, 1).r.ok, "w6_h3 fix5: 07703L off is one frame");
            bytes_are(encode(*im, "away_mode", str("ON"), c), tuya_frame({1, 0x01, 0x00, 0x01, 0x01}), "w6_h3 fix5: 07703L away ON → DP1 true");
            bytes_are(encode(*im, "away_mode", str("ON"), c, 1), tuya_frame({4, 0x04, 0x00, 0x01, 0x01}), "w6_h3 fix5: 07703L away ON → then DP4 away (1)");
            check(r_float(tuya_dp(*im, 3, 0x02, {0, 0, 0, 0xD2}), "local_temperature", 21.0), "w6_h3 fix5: 07703L DP3 → local_temperature / 10");
            check(r_float(tuya_dp(*im, 2, 0x02, {0, 0, 0, 0xC9}), "current_heating_setpoint", 20.1), "w6_h3 fix5: 07703L DP2 → setpoint / 10");
            check(r_bool6(tuya_dp(*im, 7, 0x01, {1}), "child_lock", true), "w6_h3 fix5: 07703L DP7 → child_lock");
            const DispatchResult away = tuya_dp(*im, 4, 0x04, {1});
            check(r_bool6(away, "away_mode", true) && r_str(away, "system_mode", "heat"), "w6_h3 fix5: 07703L DP4 1 → heat, away");
            check(r_str(tuya_dp(*im, 4, 0x04, {2}), "system_mode", "auto"), "w6_h3 fix5: 07703L DP4 2 → auto");
            check(r_str(tuya_dp(*im, 1, 0x01, {0}), "system_mode", "off"), "w6_h3 fix5: 07703L DP1 false → off");
            check(r_bool6(tuya_dp(*im, 13, 0x02, {0, 0, 0, 0x10}), "battery_low", true), "w6_h3 fix5: 07703L DP13 bit 4 → battery_low");
            // ZM-CSW032-D: z2m's ZMCSW032D_cover_position sends nothing without time_close / time_open options.
            const PreparedDefinition* zm = named("ZM-CSW032-D");
            check(zm && !encode(*zm, "position", real(50.0f), c).r.ok, "w6_h3 fix5: ZM-CSW032-D position refused (no options)");
            // moes_thermostat_mode: DP2 (hold) then DP3 (schedule), two dataRequests as z2m.
            bytes_are(encode(*bht, "preset", str("hold"), c), tuya_frame({2, 0x04, 0x00, 0x01, 0x00}), "w6_h3 fix5: BHT-002 hold → DP2 0");
            check(c.tz_frames_after == 1, "w6_h3 fix5: BHT-002 preset has a second frame");
            bytes_are(encode(*bht, "preset", str("hold"), c, 1), tuya_frame({3, 0x04, 0x00, 0x01, 0x01}), "w6_h3 fix5: BHT-002 hold → then DP3 1");
            bytes_are(encode(*bht, "preset", str("program"), c, 1), tuya_frame({3, 0x04, 0x00, 0x01, 0x00}), "w6_h3 fix5: BHT-002 program → then DP3 0");
        }
    }
    check(g_w6_shadowed == 33, "w6 rows: exactly the 33 known rows are won by an earlier converter of the key");
    check(m == 0, "w6_h3: dangerous / visible probes write (or refuse) as z2m; house rule = z2m's on / off words");
}
