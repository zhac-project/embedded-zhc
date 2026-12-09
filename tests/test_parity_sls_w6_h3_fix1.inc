// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// W6-H3 fix 1: words the oracle never probed (z2m's full lookup tables, I-1 / I-2), the string "true" on Legrand
// 064882 device_mode (I-3), and system_mode values the split converters refuse (C-1, checked on the dispatch path).
// {model, nth, to_zigbee index (-1 = the key's first converter), key, type, input, expected payload ("" = refused)}.
    {"064882", 0, -1, "device_mode", 's', "true", ""},   // I-3: a string is not the house rule's Bool
    {"064882", 0, -1, "device_mode", 's', "TRUE", ""},   // I-3: a string is not the house rule's Bool
    {"064882", 0, -1, "device_mode", 's', "True", ""},   // I-3: a string is not the house rule's Bool
    {"064882", 0, -1, "device_mode", 's', "false", ""},   // I-3: a string is not the house rule's Bool
    {"064882", 0, -1, "device_mode", 's', "FALSE", ""},   // I-3: a string is not the house rule's Bool
    {"064882", 0, -1, "device_mode", 'b', "true", "0000090200"},   // house rule: true = pilot_on
    {"064882", 0, -1, "device_mode", 'b', "false", "0000090100"},   // house rule: false = pilot_off
    {"064882", 0, -1, "device_mode", 's', "pilot_on", "0000090200"},   // z2m word
    {"HQM-300Z", 0, -1, "system_mode", 's', "away", "1c00300a"},   // I-2: hqm_system_mode full table
    {"HQM-300Z", 0, -1, "system_mode", 's', "AWAY", "1c00300a"},   // I-2: hqm_system_mode full table
    {"HQM-300Z", 0, -1, "system_mode", 's', "schedule", "1c00300b"},   // I-2: hqm_system_mode full table
    {"HQM-300Z", 0, -1, "system_mode", 's', "Schedule", "1c00300b"},   // I-2: hqm_system_mode full table
    {"HQM-300Z", 0, -1, "system_mode", 's', "cool", "1c003003"},   // I-2: hqm_system_mode full table
    {"HQM-300Z", 0, -1, "system_mode", 's', "abc", ""},   // C-1: refused, no wildcard behind it
    {"HQM-300Z", 0, -1, "system_mode", 's', "AUTO", ""},   // C-1: refused, no wildcard behind it
    {"HQM-300Z", 0, -1, "system_mode", 's', "auto", ""},   // C-1: refused, no wildcard behind it
    {"HQM-300Z", 0, -1, "system_mode", 'u', "1", ""},   // C-1: refused, no wildcard behind it
    {"SBDV-00205", 0, -1, "system_mode", 's', "auto", "1c003001"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "cool", "1c003003"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "emergency_heating", "1c003005"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "precooling", "1c003006"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "fan_only", "1c003007"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "dry", "1c003008"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "sleep", "1c003009"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "Sleep", "1c003009"},   // I-2: tz.thermostat_system_mode full table
    {"SBDV-00205", 0, -1, "system_mode", 's', "emergency heating", "1c003005"},   // I-2: tz.thermostat_system_mode full table
    {"SR-ZG9093TRV", 0, -1, "system_mode", 's', "Sleep", ""},   // C-1: refused, no wildcard behind it
    {"SR-ZG9093TRV", 0, -1, "system_mode", 's', "emergency heating", ""},   // C-1: refused, no wildcard behind it
    {"SR-ZG9093TRV", 0, -1, "system_mode", 's', "abc", ""},   // C-1: refused, no wildcard behind it
    {"SR-ZG9093TRV", 0, -1, "system_mode", 's', "SLEEP", ""},   // C-1: refused, no wildcard behind it
    {"SR-ZG9093TRV", 0, -1, "system_mode", 'u', "2", ""},   // C-1: refused, no wildcard behind it
    {"SR-ZG9093TRV", 0, -1, "system_mode", 's', "sleep", "1c003009"},   // exact constants
    {"mTouch_One", 0, -1, "system_mode", 's', "OFF", ""},   // C-1: refused, no wildcard behind it
    {"mTouch_One", 0, -1, "system_mode", 's', "HEAT", ""},   // C-1: refused, no wildcard behind it
    {"mTouch_One", 0, -1, "system_mode", 's', "auto", ""},   // C-1: refused, no wildcard behind it
    {"mTouch_One", 0, -1, "system_mode", 's', "abc", ""},   // C-1: refused, no wildcard behind it
    {"mTouch_One", 0, -1, "system_mode", 'u', "0", ""},   // C-1: refused, no wildcard behind it
    {"mTouch_One", 0, -1, "system_mode", 's', "off", "06041000"},   // power status 0
    {"mTouch_One", 0, -1, "system_mode", 's', "heat", "22042003"},   // operation mode 3
    {"SMT402", 0, -1, "keypad_lockout", 's', "unlock", "01003000"},   // I-1: constants.keypadLockoutMode, six words
    {"SMT402", 0, -1, "keypad_lockout", 's', "lock1", "01003001"},   // I-1: constants.keypadLockoutMode, six words
    {"SMT402", 0, -1, "keypad_lockout", 's', "lock3", "01003003"},   // I-1: constants.keypadLockoutMode, six words
    {"SMT402", 0, -1, "keypad_lockout", 's', "lock4", "01003004"},   // I-1: constants.keypadLockoutMode, six words
    {"SMT402", 0, -1, "keypad_lockout", 's', "lock5", "01003005"},   // I-1: constants.keypadLockoutMode, six words
    {"STZB402", 0, -1, "keypad_lockout", 's', "unlock", "01003000"},   // I-1: constants.keypadLockoutMode, six words
    {"STZB402", 0, -1, "keypad_lockout", 's', "lock1", "01003001"},   // I-1: constants.keypadLockoutMode, six words
    {"STZB402", 0, -1, "keypad_lockout", 's', "lock3", "01003003"},   // I-1: constants.keypadLockoutMode, six words
    {"STZB402", 0, -1, "keypad_lockout", 's', "lock4", "01003004"},   // I-1: constants.keypadLockoutMode, six words
    {"STZB402", 0, -1, "keypad_lockout", 's', "lock5", "01003005"},   // I-1: constants.keypadLockoutMode, six words
    {"STLO-34", 0, -1, "keypad_lockout", 's', "unlock", "01003000"},   // I-1: constants.keypadLockoutMode, six words
    {"STLO-34", 0, -1, "keypad_lockout", 's', "lock1", "01003001"},   // I-1: constants.keypadLockoutMode, six words
    {"STLO-34", 0, -1, "keypad_lockout", 's', "lock3", "01003003"},   // I-1: constants.keypadLockoutMode, six words
    {"STLO-34", 0, -1, "keypad_lockout", 's', "lock4", "01003004"},   // I-1: constants.keypadLockoutMode, six words
    {"STLO-34", 0, -1, "keypad_lockout", 's', "lock5", "01003005"},   // I-1: constants.keypadLockoutMode, six words
    {"HT402", 0, -1, "keypad_lockout", 's', "unlock", "01003000"},   // I-1: constants.keypadLockoutMode, six words
    {"HT402", 0, -1, "keypad_lockout", 's', "lock1", "01003001"},   // I-1: constants.keypadLockoutMode, six words
    {"HT402", 0, -1, "keypad_lockout", 's', "lock3", "01003003"},   // I-1: constants.keypadLockoutMode, six words
    {"HT402", 0, -1, "keypad_lockout", 's', "lock4", "01003004"},   // I-1: constants.keypadLockoutMode, six words
    {"HT402", 0, -1, "keypad_lockout", 's', "lock5", "01003005"},   // I-1: constants.keypadLockoutMode, six words
    {"ZK03840", 0, -1, "keypad_lockout", 's', "unlock", "01003000"},   // I-1: constants.keypadLockoutMode, six words
    {"ZK03840", 0, -1, "keypad_lockout", 's', "lock1", "01003001"},   // I-1: constants.keypadLockoutMode, six words
    {"ZK03840", 0, -1, "keypad_lockout", 's', "lock3", "01003003"},   // I-1: constants.keypadLockoutMode, six words
    {"ZK03840", 0, -1, "keypad_lockout", 's', "lock4", "01003004"},   // I-1: constants.keypadLockoutMode, six words
    {"ZK03840", 0, -1, "keypad_lockout", 's', "lock5", "01003005"},   // I-1: constants.keypadLockoutMode, six words
// W6-H3 fix 2: a Tuya datapoint catch-all never writes a key the definition's own converter refused (dispatch path).
    {"BHT-002", 0, -1, "preset", 'b', "true", "000102040001010304000101"},   // fix 3 (F2-2): z2m moes_thermostat_mode sends DP2 1 + DP3 1 for anything but hold / program
    {"BHT-002", 0, -1, "preset", 'b', "false", "000102040001010304000101"},   // fix 3 (F2-2): z2m moes_thermostat_mode sends DP2 1 + DP3 1 for anything but hold / program
    {"BHT-002", 0, -1, "preset", 'u', "1", "000102040001010304000101"},   // fix 3 (F2-2): z2m moes_thermostat_mode sends DP2 1 + DP3 1 for anything but hold / program
    {"BHT-002", 0, -1, "preset", 'u', "5", "000102040001010304000101"},   // fix 3 (F2-2): z2m moes_thermostat_mode sends DP2 1 + DP3 1 for anything but hold / program
    {"BHT-002", 0, -1, "preset", 'i', "-1", "000102040001010304000101"},   // fix 3 (F2-2): z2m moes_thermostat_mode sends DP2 1 + DP3 1 for anything but hold / program
    {"ST001", 0, -1, "system_mode", 'b', "true", "00010101000101"},   // fix 3 (F2-1): z2m gluon.ts sends DP1 true for anything but "off"
    {"ST001", 0, -1, "system_mode", 'u', "1", "00010101000101"},   // fix 3 (F2-1): z2m gluon.ts sends DP1 true for anything but "off"
    {"ST001", 0, -1, "system_mode", 'u', "100", "00010101000101"},   // fix 3 (F2-1): z2m gluon.ts sends DP1 true for anything but "off"
    {"ST001", 0, -1, "system_mode", 's', "ON", "00010101000101"},   // fix 3 (F2-1): z2m gluon.ts sends DP1 true for anything but "off"
    {"ST001", 0, -1, "system_mode", 's', "on", "00010101000101"},   // fix 3 (F2-1): z2m gluon.ts sends DP1 true for anything but "off"
    {"ZC301", 0, -1, "state", 'u', "5", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "state", 'u', "255", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "state", 'i', "-1", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'u', "255", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'u', "65535", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'i', "-1", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'u', "255", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'u', "256", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'i', "-1", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'f', "0.5", "63"},   // fix 3 (F2-4 trace): cover_position_tilt 100 - 0.5, herdsman cuts to 99
// W6-H3 fix 3: setpoint writers as z2m (O-1, N-2, N-3) and HQM-300Z preset / cooling setpoint (O-2).
    // EER50000 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"EER50000", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // EER51000 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER51000", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},   // z2m stores this for the device's read; ZHAC writes it
    // EER53000 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},   // z2m stores this for the device's read; ZHAC writes it
    {"EER53000", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},   // z2m stores this for the device's read; ZHAC writes it
    // S520619 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"S520619", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // WDE011680 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"WDE011680", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 4512758 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"4512758", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 4512783/4512784 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"4512783/4512784", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SBTR-001AEU occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200295208"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200295208"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200298408"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029da07"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'f', "35.5", ""},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'i', "-5", ""},
    {"SBTR-001AEU", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // ALCANTARA2 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"ALCANTARA2", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // TAFFETAS2/PERCALE2 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"TAFFETAS2/PERCALE2", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // IHC-Enki occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"IHC-Enki", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 3156105 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"3156105", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 4523430 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"4523430", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // BRI4P occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"BRI4P", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // intuisradiator occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"intuisradiator", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SPC-IZ occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"SPC-IZ", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SWT-IZ occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"SWT-IZ", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 158-01 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"158-01", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // 170-01 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"170-01", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // POK020 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200295208"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200294d08"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200297f08"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029da07"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 's', "21.3", "1200295208"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'b', "true", "1200296400"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"POK020", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // STLO-34 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"STLO-34", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // HT402 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"HT402", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SMT402 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"SMT402", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SMT402AD occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"SMT402AD", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SORB occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"SORB", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // ST218 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"ST218", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // STZB402 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"STZB402", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // ZK03840 occupied_heating_setpoint — O-1: z2m's occupied_heating_setpoint converter ahead of the thermostat catch-all
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"ZK03840", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // TRV-ZBT occupied_heating_setpoint — N-2: tz.thermostat_occupied_heating_setpoint, 0.5 °C
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"TRV-ZBT", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // TRV-ZBL occupied_heating_setpoint — N-2: tz.thermostat_occupied_heating_setpoint, 0.5 °C
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"TRV-ZBL", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // TP-WGZBA occupied_heating_setpoint — N-2: tz.thermostat_occupied_heating_setpoint, 0.5 °C
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "21.3", "1200296608"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "21.25", "1200296608"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "21.75", "1200299808"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "20.1", "120029d007"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'u', "21", "1200293408"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "5.5", "1200292602"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'f', "35.5", "120029de0d"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 's', "21.3", ""},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'b', "true", ""},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'i', "-5", "1200290cfe"},
    {"TP-WGZBA", 0, -1, "occupied_heating_setpoint", 'u', "400", ""},
    // SR-ZG9093TRV current_heating_setpoint — N-3: sunricher current_heating_setpoint, INT16 bound only
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'b', "true", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'b', "false", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "0", "1200290000"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "1", "1200296400"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "2", "120029c800"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "5", "120029f401"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "100", "1200291027"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "127", "1200299c31"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "128", "1200290032"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "255", "1200299c63"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "256", "1200290064"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "3600", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "32767", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "32768", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "65535", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "65536", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "16777215", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "16777216", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "2147483647", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "4294967295", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'u', "4294967296", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-1", "1200299cff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-2", "12002938ff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-128", "12002900ce"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-129", "1200299ccd"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-32768", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-32769", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-8388608", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-2147483648", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'i', "-2147483649", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "0.5", "1200293200"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "1.5", "1200299600"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "2.25", "120029fa00"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "2.5", "120029fa00"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "2.75", "1200292c01"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "2.96875", "1200292c01"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-2.96875", "120029d4fe"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "0.96875", "1200296400"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "1.03125", "1200296400"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-0.5", "120029ceff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-1.5", "1200296aff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-2.5", "12002906ff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-0.25", "1200290000"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-2.25", "12002938ff"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "10.25", "1200291a04"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "255.5", "120029ce63"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "65535.5", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-128.5", "120029cecd"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "127.5", "120029ce31"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "1", "1200296400"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "100", "1200291027"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 'f', "-3", "120029d4fe"},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "1", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "0", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "5", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "abc", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "ON", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "on", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "OFF", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "off", ""},
    {"SR-ZG9093TRV", 0, -1, "current_heating_setpoint", 's', "true", ""},
    // HQM-300Z occupied_cooling_setpoint — O-2: tz.thermostat_occupied_cooling_setpoint
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "21.3", "1100296608"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "21.25", "1100296608"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "21.75", "1100299808"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "20.1", "110029d007"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'u', "21", "1100293408"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "5.5", "1100292602"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'f', "35.5", "110029de0d"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 's', "21.3", ""},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'b', "true", ""},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'i', "-5", "1100290cfe"},
    {"HQM-300Z", 0, -1, "occupied_cooling_setpoint", 'u', "400", ""},
    // HQM-300Z preset — O-2: hqm_system_mode key preset
    {"HQM-300Z", 0, -1, "preset", 'b', "true", ""},
    {"HQM-300Z", 0, -1, "preset", 'b', "false", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "0", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "1", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "2", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "5", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "100", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "127", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "128", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "255", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "256", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "3600", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "32767", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "32768", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "65535", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "65536", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "16777215", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "16777216", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "2147483647", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "4294967295", ""},
    {"HQM-300Z", 0, -1, "preset", 'u', "4294967296", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-1", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-2", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-128", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-129", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-32768", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-32769", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-8388608", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-2147483648", ""},
    {"HQM-300Z", 0, -1, "preset", 'i', "-2147483649", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "0.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "1.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "2.25", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "2.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "2.75", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "2.96875", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-2.96875", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "0.96875", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "1.03125", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-0.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-1.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-2.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-0.25", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-2.25", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "10.25", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "255.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "65535.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-128.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "127.5", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "1", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "100", ""},
    {"HQM-300Z", 0, -1, "preset", 'f', "-3", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "1", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "0", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "off", "1c003000"},
    {"HQM-300Z", 0, -1, "preset", 's', "OFF", "1c003000"},
    {"HQM-300Z", 0, -1, "preset", 's', "cool", "1c003003"},
    {"HQM-300Z", 0, -1, "preset", 's', "COOL", "1c003003"},
    {"HQM-300Z", 0, -1, "preset", 's', "heat", "1c003004"},
    {"HQM-300Z", 0, -1, "preset", 's', "HEAT", "1c003004"},
    {"HQM-300Z", 0, -1, "preset", 's', "away", "1c00300a"},
    {"HQM-300Z", 0, -1, "preset", 's', "AWAY", "1c00300a"},
    {"HQM-300Z", 0, -1, "preset", 's', "schedule", "1c00300b"},
    {"HQM-300Z", 0, -1, "preset", 's', "SCHEDULE", "1c00300b"},
    {"HQM-300Z", 0, -1, "preset", 's', "5", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "abc", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "ON", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "on", ""},
    {"HQM-300Z", 0, -1, "preset", 's', "true", ""},
    {"ST001", 0, -1, "system_mode", 's', "OFF", "00010101000101"},   // fix 3 (F2-1): gluon.ts
    {"ST001", 0, -1, "system_mode", 'b', "false", "00010101000101"},   // fix 3 (F2-1): gluon.ts
    {"ST001", 0, -1, "system_mode", 's', "off", "00010101000100"},   // fix 3 (F2-1): gluon.ts
    {"ST001", 0, -1, "system_mode", 's', "heat", "000101010001010204000101"},   // fix 3 (F2-1): gluon.ts
    {"ST001", 0, -1, "system_mode", 's', "HEAT", "00010101000101"},   // fix 3 (F2-1): gluon.ts
    {"BHT-002", 0, -1, "preset", 's', "hold", "000102040001000304000101"},   // fix 3 (F2-2): moes_thermostat_mode
    {"BHT-002", 0, -1, "preset", 's', "program", "000102040001010304000100"},   // fix 3 (F2-2): moes_thermostat_mode
    {"BHT-002", 0, -1, "preset", 's', "HOLD", "000102040001010304000101"},   // fix 3 (F2-2): moes_thermostat_mode
    {"BHT-002", 0, -1, "preset", 's', "Program", "000102040001010304000101"},   // fix 3 (F2-2): moes_thermostat_mode
// owner-ruling-elko (2026-12-09): Elko 4523430 local_temperature_calibration refuses a word / blank string; numbers
// and numeric strings stay z2m's Math.round(Number(v) * 10).
    {"4523430", 0, -1, "local_temperature_calibration", 's', "abc", ""},
    {"4523430", 0, -1, "local_temperature_calibration", 's', "", ""},
    {"4523430", 0, -1, "local_temperature_calibration", 's', "  ", ""},
    {"4523430", 0, -1, "local_temperature_calibration", 's', "1.5", "1704280f"},
    {"4523430", 0, -1, "local_temperature_calibration", 's', "-2", "170428ec"},
    {"4523430", 0, -1, "local_temperature_calibration", 'f', "1.5", "1704280f"},
    {"4523430", 0, -1, "local_temperature_calibration", 'b', "true", "1704280a"},
// fix 3 (F2-4): cover position as z2m tz.cover_position_tilt traced in herdsman (100 - value, 0..100, cut toward zero).
    {"ADCBZI01", 0, -1, "position", 'f', "2.25", "61"},
    {"ADCBZI01", 0, -1, "position", 'f', "1.03125", "62"},
    {"ADCBZI01", 0, -1, "position", 'f', "-0.25", ""},
    {"ADCBZI01", 0, -1, "position", 'u', "100", "00"},
    {"ADCBZI01", 0, -1, "position", 'u', "0", "64"},
    {"ZC301", 0, -1, "position", 'f', "2.25", "61"},
    {"ZC301", 0, -1, "position", 'f', "10.25", "59"},
    {"ZC301", 0, -1, "position", 'f', "-0.25", ""},
    {"ZC301", 0, -1, "position", 'f', "1.03125", "62"},
    {"ZC301", 0, -1, "position", 'u', "30", "46"},
