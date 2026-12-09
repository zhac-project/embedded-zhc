// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// W6-H2 fix round 1: explicit write rows {model, nth, to_zigbee index, key, type, input, expected payload or ""}.
    // C-1 house rule: 1 / 0 / "1" / "0" / true / false = on / off on a binary key (HA payload_on "1", rule set on, toggle)
    {"TRV-ZBT", 0, 4, "child_lock", 'u', "1", "00001001"},
    {"TRV-ZBT", 0, 4, "child_lock", 'i', "1", "00001001"},
    {"TRV-ZBT", 0, 4, "child_lock", 's', "1", "00001001"},
    {"TRV-ZBT", 0, 4, "child_lock", 'b', "true", "00001001"},
    {"TRV-ZBT", 0, 4, "child_lock", 'u', "0", "00001000"},
    {"TRV-ZBT", 0, 4, "child_lock", 's', "0", "00001000"},
    {"TRV-ZBT", 0, 4, "child_lock", 'b', "false", "00001000"},
    {"TRV-ZBT", 0, 4, "child_lock", 's', "LOCK", "00001001"},
    {"TRV-ZBT", 0, 4, "child_lock", 's', "lock", "00001000"},
    // C-1: EFEKTA enable_gas 1 = enabled
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'u', "1", "20021001"},
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'i', "1", "20021001"},
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 's', "1", "20021001"},
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'b', "true", "20021001"},
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'u', "0", "20021000"},
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'u', "2", "20021000"},
    // I-1: Namron child_lock — z2m Number(value === "LOCK"), expose LOCK / UNLOCK
    {"4512758", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"4512758", 0, 0, "child_lock", 's', "lock", "01003000"},
    {"4512758", 0, 0, "child_lock", 's', "UNLOCK", "01003000"},
    {"4512758", 0, 0, "child_lock", 's', "ON", "01003000"},
    {"4512758", 0, 0, "child_lock", 'u', "1", "01003001"},
    {"4512758", 0, 0, "child_lock", 'b', "true", "01003001"},
    {"4512758", 0, 0, "child_lock", 'b', "false", "01003000"},
    // I-1
    {"4512737/4512738", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"4512737/4512738", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1
    {"4512776/4512777", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"4512776/4512777", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1
    {"540139X", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"540139X", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1
    {"SR-ZG9093TRV", 0, 1, "child_lock", 's', "LOCK", "01003001"},
    {"SR-ZG9093TRV", 0, 1, "child_lock", 's', "ON", "01003000"},
    {"SR-ZG9093TRV", 0, 1, "child_lock", 'u', "1", "01003001"},
    // I-1
    {"EKO07259", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"EKO07259", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1
    {"WDE002497", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"WDE002497", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1: YNDX-00518 m.binary valueOn ["LOCK", 1]
    {"YNDX-00518", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"YNDX-00518", 0, 0, "child_lock", 's', "ON", "01003000"},
    {"YNDX-00518", 0, 0, "child_lock", 'u', "1", "01003001"},
    // I-1: T000R_ZG keypad_lockout
    {"T000R_ZG", 0, 6, "keypad_lockout", 's', "LOCK", "01003001"},
    {"T000R_ZG", 0, 6, "keypad_lockout", 'u', "1", "01003001"},
    {"T000R_ZG", 0, 6, "keypad_lockout", 'b', "false", "01003000"},
    // I-1: Elko valueOn ["lock", 1]
    {"4523430", 0, 9, "child_lock", 's', "lock", "13041001"},
    {"4523430", 0, 9, "child_lock", 's', "LOCK", "13041000"},
    {"4523430", 0, 9, "child_lock", 'u', "1", "13041001"},
    // I-1: amina S valueOn ["enable", 1]
    {"amina S", 0, 3, "single_phase", 's', "enable", "05002001"},
    {"amina S", 0, 3, "single_phase", 's', "ON", "05002000"},
    {"amina S", 0, 3, "single_phase", 'u', "1", "05002001"},
    // I-1
    {"amina S", 0, 7, "enable_offline", 's', "enable", "09002001"},
    {"amina S", 0, 7, "enable_offline", 'u', "1", "09002001"},
    // I-1
    {"amina S", 0, 5, "offline_single_phase", 's', "enable", "07002001"},
    {"amina S", 0, 5, "offline_single_phase", 'u', "1", "07002001"},
    // I-1: SR-ZG9092A expose UNLOCK / LOCK (true = UNLOCK = 0), converter "LOCK" -> 1
    {"SR-ZG9092A", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"SR-ZG9092A", 0, 0, "child_lock", 's', "UNLOCK", "01003000"},
    {"SR-ZG9092A", 0, 0, "child_lock", 'b', "true", "01003000"},
    {"SR-ZG9092A", 0, 0, "child_lock", 'b', "false", "01003001"},
    {"SR-ZG9092A", 0, 0, "child_lock", 'u', "1", "01003000"},
    {"SR-ZG9092A", 0, 0, "child_lock", 'u', "0", "01003001"},
    // I-1
    {"SR-ZG9095B", 0, 0, "child_lock", 's', "LOCK", "01003001"},
    {"SR-ZG9095B", 0, 0, "child_lock", 'b', "true", "01003000"},
    {"SR-ZG9095B", 0, 0, "child_lock", 'u', "0", "01003001"},
    // M-1: ac_current_max_overload is numeric — the binary ..._enable key next to it does not make a Bool on/off
    {"BASIC-ZB1GSP", 0, 5, "ac_current_max_overload", 'b', "true", ""},
    // M-3: z2m legacy system modes
    {"U86KWF-ZPSJ", 0, 0, "system_mode", 's', "emergency heating", "1c003005"},
    {"U86KWF-ZPSJ", 0, 0, "system_mode", 's', "Sleep", "1c003009"},
    {"U86KWF-ZPSJ", 0, 0, "system_mode", 's', "fan only", "1c003000"},
