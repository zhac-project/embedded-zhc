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
