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
    {"BHT-002", 0, -1, "preset", 'b', "true", ""},   // fix 2: the keyed preset refuses; no Tuya DP catch-all behind it
    {"BHT-002", 0, -1, "preset", 'b', "false", ""},   // fix 2: the keyed preset refuses; no Tuya DP catch-all behind it
    {"BHT-002", 0, -1, "preset", 'u', "1", ""},   // fix 2: the keyed preset refuses; no Tuya DP catch-all behind it
    {"BHT-002", 0, -1, "preset", 'u', "5", ""},   // fix 2: the keyed preset refuses; no Tuya DP catch-all behind it
    {"BHT-002", 0, -1, "preset", 'i', "-1", ""},   // fix 2: the keyed preset refuses; no Tuya DP catch-all behind it
    {"ST001", 0, -1, "system_mode", 'b', "true", ""},   // fix 2: the keyed system_mode refuses; no Tuya DP catch-all behind it
    {"ST001", 0, -1, "system_mode", 'u', "1", ""},   // fix 2: the keyed system_mode refuses; no Tuya DP catch-all behind it
    {"ST001", 0, -1, "system_mode", 'u', "100", ""},   // fix 2: the keyed system_mode refuses; no Tuya DP catch-all behind it
    {"ST001", 0, -1, "system_mode", 's', "ON", ""},   // fix 2: the keyed system_mode refuses; no Tuya DP catch-all behind it
    {"ST001", 0, -1, "system_mode", 's', "on", ""},   // fix 2: the keyed system_mode refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "state", 'u', "5", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "state", 'u', "255", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "state", 'i', "-1", ""},   // fix 2: zc301State refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'u', "255", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'u', "65535", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ZC301", 0, -1, "position", 'i', "-1", ""},   // fix 2: zc301Position refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'u', "255", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'u', "256", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'i', "-1", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
    {"ADCBZI01", 0, -1, "position", 'f', "0.5", ""},   // fix 2: cover_position_tilt refuses; no Tuya DP catch-all behind it
