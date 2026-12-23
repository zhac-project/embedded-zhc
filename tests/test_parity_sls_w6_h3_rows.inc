// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// W6-H3: every probe the W6-H2 library wrote differently from z2m v26.139.0 + herdsman 11.3.0 in a way an owner
// notices (dangerous: a valid value or a safety key writes another value; visible: refused where z2m writes, or the
// reverse), expected = z2m's payload ("" = refused); the house rule on binary keys (true / 1 / 1.0 / "1" = z2m's
// value_on word, false / 0 = value_off); a valid + an invalid row per changed safety key.
// {model, nth def of that model, to_zigbee index, key, input type, input, expected payload from the attribute id}.
    // Xiaomi DJT11LM sensitivity
    {"DJT11LM", 0, 0, "sensitivity", 'b', "true", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 'b', "false", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "1", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "0", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "5", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "abc", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "ON", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "on", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "OFF", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "off", ""},   // visible
    {"DJT11LM", 0, 0, "sensitivity", 's', "true", ""},   // visible
    // Xiaomi QBKG25LM flip_indicator_light
    {"QBKG25LM", 0, 10, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG25LM", 0, 10, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG29LM flip_indicator_light
    {"QBKG29LM", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG29LM", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG30LM flip_indicator_light
    {"QBKG30LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG30LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG31LM flip_indicator_light
    {"QBKG31LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG31LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG32LM flip_indicator_light
    {"QBKG32LM", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG32LM", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG33LM flip_indicator_light
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG33LM", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG34LM flip_indicator_light
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG34LM", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG40LM flip_indicator_light
    {"QBKG40LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG40LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG41LM flip_indicator_light
    {"QBKG41LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG41LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara ZNMHLDJ01LM manual_open_close
    {"ZNMHLDJ01LM", 0, 3, "manual_open_close", 'b', "true", "01041000"},   // house rule: on = ON
    {"ZNMHLDJ01LM", 0, 3, "manual_open_close", 'b', "false", "01041001"},   // house rule: off = OFF
    // Xiaomi SP-EUC01 button_lock
    {"SP-EUC01", 0, 3, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"SP-EUC01", 0, 3, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Xiaomi WP-P01D button_lock
    {"WP-P01D", 0, 3, "button_lock", 'u', "2", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "100", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "127", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "128", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "255", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "256", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "3600", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "32767", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "32768", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "65535", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "65536", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "16777215", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "16777216", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "2147483647", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "4294967295", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'u', "4294967296", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-1", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-2", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-128", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-129", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-32768", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-32769", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-8388608", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-2147483648", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'i', "-2147483649", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "0.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "1.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "2.25", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "2.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "2.75", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "2.96875", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-2.96875", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "0.96875", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "1.03125", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-0.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-1.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-2.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-0.25", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-2.25", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "10.25", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "255.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "65535.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-128.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "127.5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "100", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 'f', "-3", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 's', "on", "00022001"},   // dangerous
    {"WP-P01D", 0, 3, "button_lock", 's', "5", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 's', "abc", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 's', "true", "00022001"},   // visible
    {"WP-P01D", 0, 3, "button_lock", 's', "On", "00022001"},   // dangerous
    {"WP-P01D", 0, 3, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"WP-P01D", 0, 3, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Xiaomi WS-EUK01 flip_indicator_light
    {"WS-EUK01", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-EUK01", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara WS-EUK02 flip_indicator_light
    {"WS-EUK02", 0, 6, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-EUK02", 0, 6, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-EUK03 flip_indicator_light
    {"WS-EUK03", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-EUK03", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-EUK04 flip_indicator_light
    {"WS-EUK04", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-EUK04", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara SP-P06E flip_indicator_light
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"SP-P06E", 0, 1, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"SP-P06E", 0, 1, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara SP-P06E led_indicator
    {"SP-P06E", 0, 2, "led_indicator", 'b', "true", "03021001"},   // house rule: on = ON
    {"SP-P06E", 0, 2, "led_indicator", 'b', "false", "03021000"},   // house rule: off = OFF
    // Aqara SP-P06E child_lock
    {"SP-P06E", 0, 3, "child_lock", 'b', "true", "85022001"},   // house rule: on = LOCK
    {"SP-P06E", 0, 3, "child_lock", 'b', "false", "85022000"},   // house rule: off = UNLOCK
    // Aqara SP-P06E charging_protection
    {"SP-P06E", 0, 4, "charging_protection", 'b', "true", "02021001"},   // house rule: on = ON
    {"SP-P06E", 0, 4, "charging_protection", 'b', "false", "02021000"},   // house rule: off = OFF
    // Aqara SP-P05D flip_indicator_light
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"SP-P05D", 0, 1, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"SP-P05D", 0, 1, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara SP-P05D child_lock
    {"SP-P05D", 0, 4, "child_lock", 'b', "true", "85022001"},   // house rule: on = LOCK
    {"SP-P05D", 0, 4, "child_lock", 'b', "false", "85022000"},   // house rule: off = UNLOCK
    // Aqara SP-P05D charging_protection
    {"SP-P05D", 0, 5, "charging_protection", 'b', "true", "02021001"},   // house rule: on = ON
    {"SP-P05D", 0, 5, "charging_protection", 'b', "false", "02021000"},   // house rule: off = OFF
    // Aqara SP-P06D flip_indicator_light
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"SP-P06D", 0, 1, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"SP-P06D", 0, 1, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara SP-P06D child_lock
    {"SP-P06D", 0, 4, "child_lock", 'b', "true", "85022001"},   // house rule: on = LOCK
    {"SP-P06D", 0, 4, "child_lock", 'b', "false", "85022000"},   // house rule: off = UNLOCK
    // Aqara SP-P06D charging_protection
    {"SP-P06D", 0, 5, "charging_protection", 'b', "true", "02021001"},   // house rule: on = ON
    {"SP-P06D", 0, 5, "charging_protection", 'b', "false", "02021000"},   // house rule: off = OFF
    // Xiaomi ZNCZ15LM button_lock
    {"ZNCZ15LM", 0, 3, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"ZNCZ15LM", 0, 3, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Aqara WP-P09D flip_indicator_light
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WP-P09D", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WP-P09D", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara ZNQBKG24LM flip_indicator_light
    {"ZNQBKG24LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"ZNQBKG24LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara ZNQBKG25LM flip_indicator_light
    {"ZNQBKG25LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"ZNQBKG25LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-USC01 flip_indicator_light
    {"WS-USC01", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-USC01", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-USC02 flip_indicator_light
    {"WS-USC02", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-USC02", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara WS-USC03 flip_indicator_light
    {"WS-USC03", 0, 3, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-USC03", 0, 3, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara WS-USC04 flip_indicator_light
    {"WS-USC04", 0, 6, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-USC04", 0, 6, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG27LM flip_indicator_light
    {"QBKG27LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG27LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG28LM flip_indicator_light
    {"QBKG28LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG28LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG26LM flip_indicator_light
    {"QBKG26LM", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG26LM", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG17LM flip_indicator_light
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG17LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG18LM flip_indicator_light
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG18LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG19LM flip_indicator_light
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG19LM", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG20LM flip_indicator_light
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG20LM", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi ZNQBCZ11LM button_lock
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "2", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "100", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "127", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "128", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "255", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "256", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "3600", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "32767", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "32768", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "65535", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "65536", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "16777215", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "16777216", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "2147483647", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "4294967295", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'u', "4294967296", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-1", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-2", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-128", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-129", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-32768", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-32769", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-8388608", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-2147483648", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'i', "-2147483649", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "0.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "1.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "2.25", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "2.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "2.75", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "2.96875", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-2.96875", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "0.96875", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "1.03125", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-0.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-1.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-2.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-0.25", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-2.25", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "10.25", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "255.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "65535.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-128.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "127.5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "100", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'f', "-3", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 's', "on", "00022001"},   // dangerous
    {"ZNQBCZ11LM", 0, 5, "button_lock", 's', "5", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 's', "abc", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 's', "true", "00022001"},   // visible
    {"ZNQBCZ11LM", 0, 5, "button_lock", 's', "On", "00022001"},   // dangerous
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"ZNQBCZ11LM", 0, 5, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Xiaomi QBKG38LM flip_indicator_light
    {"QBKG38LM", 0, 5, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG38LM", 0, 5, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBKG39LM flip_indicator_light
    {"QBKG39LM", 0, 8, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"QBKG39LM", 0, 8, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi QBCZ15LM button_lock
    {"QBCZ15LM", 0, 5, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"QBCZ15LM", 0, 5, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Xiaomi QBCZ14LM button_lock
    {"QBCZ14LM", 0, 3, "button_lock", 'b', "true", "00022000"},   // house rule: on = ON
    {"QBCZ14LM", 0, 3, "button_lock", 'b', "false", "00022001"},   // house rule: off = OFF
    // Xiaomi WS-K01D flip_indicator_light
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K01D", 0, 4, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K01D", 0, 4, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-K07E flip_indicator_light
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K07E", 0, 9, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K07E", 0, 9, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi KD-R01D flip_indicator_light
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"KD-R01D", 0, 7, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"KD-R01D", 0, 7, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-K05E flip_indicator_light
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K05E", 0, 6, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K05E", 0, 6, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-K04E flip_indicator_light
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K04E", 0, 14, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K04E", 0, 14, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-K02E flip_indicator_light
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K02E", 0, 8, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K02E", 0, 8, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Xiaomi WS-K03E flip_indicator_light
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "2", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "100", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "127", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "128", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "255", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "256", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "3600", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "32767", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "32768", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "65535", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "65536", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "16777215", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "16777216", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "2147483647", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "4294967295", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'u', "4294967296", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-1", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-2", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-128", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-129", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-32768", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-32769", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-8388608", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-2147483648", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'i', "-2147483649", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "0.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "1.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "2.25", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "2.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "2.75", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "2.96875", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-2.96875", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "0.96875", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "1.03125", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-0.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-1.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-2.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-0.25", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-2.25", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "10.25", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "255.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "65535.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-128.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "127.5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "100", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'f', "-3", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 's', "5", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 's', "abc", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 's', "true", "f0002000"},   // visible
    {"WS-K03E", 0, 10, "flip_indicator_light", 'b', "true", "f0002001"},   // house rule: on = ON
    {"WS-K03E", 0, 10, "flip_indicator_light", 'b', "false", "f0002000"},   // house rule: off = OFF
    // Aqara FP400 human_count_enabled
    {"FP400", 0, 3, "human_count_enabled", 'b', "true", "23001001"},   // house rule: on = ON
    {"FP400", 0, 3, "human_count_enabled", 'b', "false", "23001000"},   // house rule: off = OFF
    // Aqara FP400 ai_high_precision
    {"FP400", 0, 4, "ai_high_precision", 'b', "true", "29001001"},   // house rule: on = ON
    {"FP400", 0, 4, "ai_high_precision", 'b', "false", "29001000"},   // house rule: off = OFF
    // Aqara FP400 ai_adaptive_sensitivity
    {"FP400", 0, 5, "ai_adaptive_sensitivity", 'b', "true", "2a001001"},   // house rule: on = ON
    {"FP400", 0, 5, "ai_adaptive_sensitivity", 'b', "false", "2a001000"},   // house rule: off = OFF
    // Aqara FP400 ai_entry_exit_recognition
    {"FP400", 0, 6, "ai_entry_exit_recognition", 'b', "true", "2b001001"},   // house rule: on = ON
    {"FP400", 0, 6, "ai_entry_exit_recognition", 'b', "false", "2b001000"},   // house rule: off = OFF
    // Aqara FP400 ai_interference_recognition
    {"FP400", 0, 7, "ai_interference_recognition", 'b', "true", "2c001001"},   // house rule: on = ON
    {"FP400", 0, 7, "ai_interference_recognition", 'b', "false", "2c001000"},   // house rule: off = OFF
    // HOBEIAN ZG-305Z child_lock
    {"ZG-305Z", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"ZG-305Z", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS0001 power_on_behavior
    {"TS0001", 0, 1, "power_on_behavior", 's', "on", "02803001"},   // W6-H3 fix 1 ruling (I-4): the generic TS0001 keeps genOnOff 0x8002
    {"TS0001", 0, 1, "power_on_behavior", 's', "off", "02803000"},   // W6-H3 fix 1 ruling (I-4): the generic TS0001 keeps genOnOff 0x8002
    {"TS0001", 0, 1, "power_on_behavior", 's', "previous", "02803002"},   // W6-H3 fix 1 ruling (I-4): the generic TS0001 keeps genOnOff 0x8002
    // Tuya TS0002 backlight_mode
    {"TS0002", 0, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0002", 0, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0004 backlight_mode
    {"TS0004", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0004", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001 power_on_behavior
    {"TS0001", 1, 1, "power_on_behavior", 's', "off", "10d03000"},   // dangerous
    {"TS0001", 1, 1, "power_on_behavior", 's', "previous", "10d03002"},   // dangerous
    {"TS0001", 1, 1, "power_on_behavior", 's', "on", "10d03001"},   // dangerous
    // Tuya TS0001 backlight_mode
    {"TS0001", 1, 3, "backlight_mode", 's', "ON", "00503001"},   // dangerous
    {"TS0001", 1, 3, "backlight_mode", 's', "OFF", "00503000"},   // dangerous
    {"TS0001", 1, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001", 1, 3, "backlight_mode", 'u', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 1, 3, "backlight_mode", 's', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 1, 3, "backlight_mode", 'f', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 1, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    {"TS0001", 1, 3, "backlight_mode", 'u', "0", "00503000"},   // house rule: off = OFF
    // Tuya TS0002_basic backlight_mode
    {"TS0002_basic", 2, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0002_basic", 2, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0002_basic backlight_mode
    {"TS0002_basic", 3, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0002_basic", 3, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Nova Digital SA-4W backlight_mode
    {"SA-4W", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"SA-4W", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0002_limited backlight_mode
    {"TS0002_limited", 0, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0002_limited", 0, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0002_limited backlight_mode
    {"TS0002_limited", 1, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0002_limited", 1, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_switch_3_gang_with_backlight backlight_mode
    {"TS0003_switch_3_gang_with_backlight", 0, 5, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_switch_3_gang_with_backlight", 0, 5, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_switch_3_gang_with_backlight backlight_mode
    {"TS0003_switch_3_gang_with_backlight", 1, 5, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_switch_3_gang_with_backlight", 1, 5, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_switch_3_gang_with_backlight backlight_mode
    {"TS0003_switch_3_gang_with_backlight", 2, 5, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_switch_3_gang_with_backlight", 2, 5, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Nova Digital NFZB-03 backlight_mode
    {"NFZB-03", 0, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"NFZB-03", 0, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Nova Digital NFZB-03 backlight_mode
    {"NFZB-03", 1, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"NFZB-03", 1, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_switch_module_1 backlight_mode
    {"TS0003_switch_module_1", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_switch_module_1", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_switch_3_gang backlight_mode
    {"TS0003_switch_3_gang", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_switch_3_gang", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0003_3_gang_switch backlight_mode
    {"TS0003_3_gang_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0003_3_gang_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_switch_module backlight_mode
    {"TS0001_switch_module", 1, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_switch_module", 1, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_switch_1_gang backlight_mode
    {"TS0001_switch_1_gang", 0, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_switch_1_gang", 0, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_switch_1_gang backlight_mode
    {"TS0001_switch_1_gang", 2, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_switch_1_gang", 2, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_switch_module_1 backlight_mode
    {"TS0001_switch_module_1", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_switch_module_1", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_switch_module_2 backlight_mode
    {"TS0001_switch_module_2", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_switch_module_2", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0001_1_gang_switch backlight_mode
    {"TS0001_1_gang_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001_1_gang_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Nova Digital FZB-1 backlight_mode
    {"FZB-1", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"FZB-1", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS011F_2_gang_wall child_lock
    {"TS011F_2_gang_wall", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_2_gang_wall", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_plug_2 child_lock
    {"TS011F_plug_2", 0, 4, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_plug_2", 0, 4, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_2_gang_2_usb_wall child_lock
    {"TS011F_2_gang_2_usb_wall", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_2_gang_2_usb_wall", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_4 child_lock
    {"TS011F_4", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_4", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_switch_5_gang child_lock
    {"TS011F_switch_5_gang", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_switch_5_gang", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_3_gang child_lock
    {"TS011F_3_gang", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_3_gang", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_wall_outlet child_lock
    {"TS011F_wall_outlet", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_wall_outlet", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Nova Digital SA-T2 child_lock
    {"SA-T2", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"SA-T2", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya _TZ3000_a8mhmsol backlight_mode
    {"_TZ3000_a8mhmsol", 0, 4, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"_TZ3000_a8mhmsol", 0, 4, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS011F_5 child_lock
    {"TS011F_5", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_5", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // EyZEE TS011F-GPO child_lock
    {"TS011F-GPO", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F-GPO", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_plug_3 child_lock
    {"TS011F_plug_3", 0, 1, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_plug_3", 0, 1, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS0001 power_on_behavior
    {"TS0001", 2, 1, "power_on_behavior", 's', "off", "10d03000"},   // dangerous
    {"TS0001", 2, 1, "power_on_behavior", 's', "previous", "10d03002"},   // dangerous
    {"TS0001", 2, 1, "power_on_behavior", 's', "on", "10d03001"},   // dangerous
    // Tuya TS0001 backlight_mode
    {"TS0001", 2, 3, "backlight_mode", 's', "ON", "00503001"},   // dangerous
    {"TS0001", 2, 3, "backlight_mode", 's', "OFF", "00503000"},   // dangerous
    {"TS0001", 2, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001", 2, 3, "backlight_mode", 'u', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 2, 3, "backlight_mode", 's', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 2, 3, "backlight_mode", 'f', "1", "00503001"},   // house rule: on = ON
    {"TS0001", 2, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    {"TS0001", 2, 3, "backlight_mode", 'u', "0", "00503000"},   // house rule: off = OFF
    // Tuya TS0001 backlight_mode
    {"TS0001", 3, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0001", 3, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_multi_1_gang backlight_mode
    {"TS0726_multi_1_gang", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_multi_1_gang", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_multi_3_gang backlight_mode
    {"TS0726_multi_3_gang", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_multi_3_gang", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_multi_4_gang backlight_mode
    {"TS0726_multi_4_gang", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_multi_4_gang", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_4_gang_switch_and_2_scene backlight_mode
    {"TS0726_4_gang_switch_and_2_scene", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_4_gang_switch_and_2_scene", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_switch_4g_2s backlight_mode
    {"TS0726_switch_4g_2s", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_switch_4g_2s", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_1_gang_scene_switch backlight_mode
    {"TS0726_1_gang_scene_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_1_gang_scene_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_2_gang_scene_switch backlight_mode
    {"TS0726_2_gang_scene_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_2_gang_scene_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_3_gang_scene_switch backlight_mode
    {"TS0726_3_gang_scene_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_3_gang_scene_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS0726_4_gang_scene_switch backlight_mode
    {"TS0726_4_gang_scene_switch", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"TS0726_4_gang_scene_switch", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Tuya TS011F_with_threshold child_lock
    {"TS011F_with_threshold", 0, 4, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_with_threshold", 0, 4, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Tuya TS011F_with_threshold child_lock
    {"TS011F_with_threshold", 1, 4, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F_with_threshold", 1, 4, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Coswall SM-PW801EZ child_lock
    {"SM-PW801EZ", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"SM-PW801EZ", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Moes MS-108ZR calibration_time
    {"MS-108ZR", 0, 1, "calibration_time", 's', "1", ""},   // visible
    {"MS-108ZR", 0, 1, "calibration_time", 's', "0", ""},   // visible
    {"MS-108ZR", 0, 1, "calibration_time", 's', "5", ""},   // visible
    // Moes MS-108ZR motor_reversal
    {"MS-108ZR", 0, 2, "motor_reversal", 'b', "true", "02f03001"},   // house rule: on = ON
    {"MS-108ZR", 0, 2, "motor_reversal", 'b', "false", "02f03000"},   // house rule: off = OFF
    // Moes TS011F__TZ3000_2xlvlnez child_lock
    {"TS011F__TZ3000_2xlvlnez", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F__TZ3000_2xlvlnez", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Moes TS011F__TZ3000_cymsnfvf child_lock
    {"TS011F__TZ3000_cymsnfvf", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F__TZ3000_cymsnfvf", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Moes TS011F__TZ3210_2uk4z8ce child_lock
    {"TS011F__TZ3210_2uk4z8ce", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F__TZ3210_2uk4z8ce", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Moes ZP-LZ-FR2U child_lock
    {"TS011F__TZ3000_cymsnfvf", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"TS011F__TZ3000_cymsnfvf", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // SONOFF SWV auto_close_when_water_shortage
    {"SWV", 0, 1, "auto_close_when_water_shortage", 'b', "true", "1150211e00"},   // house rule: on = ENABLE
    {"SWV", 0, 1, "auto_close_when_water_shortage", 'b', "false", "1150210000"},   // house rule: off = DISABLE
    // SONOFF SWV-ZNE child_lock
    {"SWV-ZNE", 0, 1, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"SWV-ZNE", 0, 1, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // SONOFF SWV-ZFE child_lock
    {"SWV-ZFE", 0, 1, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"SWV-ZFE", 0, 1, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // Sonoff SS-Z2N temperature_threshold_enable
    {"SS-Z2N", 0, 9, "temperature_threshold_enable", 'b', "true", "2a202001"},   // house rule: on = ON
    {"SS-Z2N", 0, 9, "temperature_threshold_enable", 'b', "false", "2a202000"},   // house rule: off = OFF
    // Sonoff SS-Z2N humidity_threshold_enable
    {"SS-Z2N", 0, 10, "humidity_threshold_enable", 'b', "true", "2b202001"},   // house rule: on = ON
    {"SS-Z2N", 0, 10, "humidity_threshold_enable", 'b', "false", "2b202000"},   // house rule: off = OFF
    // Sonoff SS-Z2N frost_threshold_enable
    {"SS-Z2N", 0, 11, "frost_threshold_enable", 'b', "true", "2c202001"},   // house rule: on = ON
    {"SS-Z2N", 0, 11, "frost_threshold_enable", 'b', "false", "2c202000"},   // house rule: off = OFF
    // SONOFF TRV-ZBT child_lock
    {"TRV-ZBT", 0, 4, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"TRV-ZBT", 0, 4, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // SONOFF TRV-ZBT open_window
    {"TRV-ZBT", 0, 5, "open_window", 'b', "true", "00601001"},   // house rule: on = ON
    {"TRV-ZBT", 0, 5, "open_window", 'b', "false", "00601000"},   // house rule: off = OFF
    // SONOFF TRV-ZBT smart_temperature_control
    {"TRV-ZBT", 0, 12, "smart_temperature_control", 'b', "true", "13603002"},   // house rule: on = ON
    {"TRV-ZBT", 0, 12, "smart_temperature_control", 'b', "false", "13603001"},   // house rule: off = OFF
    // SONOFF TRV-ZBL child_lock
    {"TRV-ZBL", 0, 4, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"TRV-ZBL", 0, 4, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // SONOFF TRV-ZBL open_window
    {"TRV-ZBL", 0, 5, "open_window", 'b', "true", "00601001"},   // house rule: on = ON
    {"TRV-ZBL", 0, 5, "open_window", 'b', "false", "00601000"},   // house rule: off = OFF
    // SONOFF TRV-ZBL smart_temperature_control
    {"TRV-ZBL", 0, 12, "smart_temperature_control", 'b', "true", "13603002"},   // house rule: on = ON
    {"TRV-ZBL", 0, 12, "smart_temperature_control", 'b', "false", "13603001"},   // house rule: off = OFF
    // SONOFF TRV-ZBL valve_travel_calibration
    {"TRV-ZBL", 0, 14, "valve_travel_calibration", 's', "calibrate", "36601001"},   // dangerous
    {"TRV-ZBL", 0, 14, "valve_travel_calibration", 's', "CALIBRATE", "36601001"},   // dangerous
    {"TRV-ZBL", 0, 14, "valve_travel_calibration", 's', "Calibrate", "36601001"},   // dangerous
    {"TRV-ZBL", 0, 14, "valve_travel_calibration", 'b', "true", ""},   // safety key
    // SONOFF BASIC-ZB1GSP ac_current_max_overload_enable
    {"BASIC-ZB1GSP", 0, 4, "ac_current_max_overload_enable", 'b', "true", "0c702001"},   // house rule: on = ON
    {"BASIC-ZB1GSP", 0, 4, "ac_current_max_overload_enable", 'b', "false", "0c702000"},   // house rule: off = OFF
    // SONOFF BASIC-ZB1GSP ac_voltage_max_overload_enable
    {"BASIC-ZB1GSP", 0, 6, "ac_voltage_max_overload_enable", 'b', "true", "0e702001"},   // house rule: on = ON
    {"BASIC-ZB1GSP", 0, 6, "ac_voltage_max_overload_enable", 'b', "false", "0e702000"},   // house rule: off = OFF
    // SONOFF BASIC-ZB1GSP ac_power_max_overload_enable
    {"BASIC-ZB1GSP", 0, 8, "ac_power_max_overload_enable", 'b', "true", "10702001"},   // house rule: on = ON
    {"BASIC-ZB1GSP", 0, 8, "ac_power_max_overload_enable", 'b', "false", "10702000"},   // house rule: off = OFF
    // SONOFF S61SZBTPB ac_current_max_overload_enable
    {"S61SZBTPB", 0, 4, "ac_current_max_overload_enable", 'b', "true", "0c702001"},   // house rule: on = ON
    {"S61SZBTPB", 0, 4, "ac_current_max_overload_enable", 'b', "false", "0c702000"},   // house rule: off = OFF
    // SONOFF S61SZBTPB ac_voltage_max_overload_enable
    {"S61SZBTPB", 0, 6, "ac_voltage_max_overload_enable", 'b', "true", "0e702001"},   // house rule: on = ON
    {"S61SZBTPB", 0, 6, "ac_voltage_max_overload_enable", 'b', "false", "0e702000"},   // house rule: off = OFF
    // SONOFF S61SZBTPB ac_power_max_overload_enable
    {"S61SZBTPB", 0, 8, "ac_power_max_overload_enable", 'b', "true", "10702001"},   // house rule: on = ON
    {"S61SZBTPB", 0, 8, "ac_power_max_overload_enable", 'b', "false", "10702000"},   // house rule: off = OFF
    // SONOFF SNZB-09P alarm_sound_enable
    {"SNZB-09P", 0, 0, "alarm_sound_enable", 'b', "true", "26201001"},   // house rule: on = ON
    {"SNZB-09P", 0, 0, "alarm_sound_enable", 'b', "false", "26201000"},   // house rule: off = OFF
    // SONOFF SNZB-09P alarm_light_enable
    {"SNZB-09P", 0, 1, "alarm_light_enable", 'b', "true", "22201001"},   // house rule: on = ON
    {"SNZB-09P", 0, 1, "alarm_light_enable", 'b', "false", "22201000"},   // house rule: off = OFF
    // SONOFF SNZB-09P alarm_sound_type
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "chime_doorbell", "2320300a"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "CHIME_DOORBELL", "2320300a"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "chime_classic_clock", "2320300b"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "CHIME_CLASSIC_CLOCK", "2320300b"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "chime_electronic_clock", "2320300c"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "CHIME_ELECTRONIC_CLOCK", "2320300c"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "chime_bright", "2320300d"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "CHIME_BRIGHT", "2320300d"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "chime_soft", "2320300e"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "CHIME_SOFT", "2320300e"},   // visible
    {"SNZB-09P", 0, 2, "alarm_sound_type", 's', "siren_classic", "23203000"},   // safety key
    {"SNZB-09P", 0, 2, "alarm_sound_type", 'b', "true", ""},   // safety key
    // SONOFF TP-WGZBA child_lock
    {"TP-WGZBA", 0, 3, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"TP-WGZBA", 0, 3, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // SONOFF TP-WGZBA bluetooth_pairing
    {"TP-WGZBA", 0, 4, "bluetooth_pairing", 'b', "true", "29002001"},   // house rule: on = start
    {"TP-WGZBA", 0, 4, "bluetooth_pairing", 'b', "false", "29002000"},   // house rule: off = stop
    // SONOFF TP-WGZBA open_window
    {"TP-WGZBA", 0, 5, "open_window", 'b', "true", "00601001"},   // house rule: on = ON
    {"TP-WGZBA", 0, 5, "open_window", 'b', "false", "00601000"},   // house rule: off = OFF
    // SONOFF TP-WGZBA radar_do_not_disturb
    {"TP-WGZBA", 0, 8, "radar_do_not_disturb", 'b', "true", "21601001"},   // house rule: on = enable
    {"TP-WGZBA", 0, 8, "radar_do_not_disturb", 'b', "false", "21601000"},   // house rule: off = disable
    // SONOFF TP-WGZBA night_mode
    {"TP-WGZBA", 0, 12, "night_mode", 'b', "true", "26601001"},   // house rule: on = enable
    {"TP-WGZBA", 0, 12, "night_mode", 'b', "false", "26601000"},   // house rule: off = disable
    // SONOFF TP-WGZBA ntc_overheat_protection
    {"TP-WGZBA", 0, 14, "ntc_overheat_protection", 'b', "true", "34601001"},   // house rule: on = ON
    {"TP-WGZBA", 0, 14, "ntc_overheat_protection", 'b', "false", "34601000"},   // house rule: off = OFF
    // SONOFF TP-WGZBA radar_detection
    {"TP-WGZBA", 0, 15, "radar_detection", 'b', "true", "35601001"},   // house rule: on = enable
    {"TP-WGZBA", 0, 15, "radar_detection", 'b', "false", "35601000"},   // house rule: off = disable
    // SONOFF SWV-ZF2 child_lock
    {"SWV-ZF2", 0, 1, "child_lock", 'b', "true", "00001001"},   // house rule: on = LOCK
    {"SWV-ZF2", 0, 1, "child_lock", 'b', "false", "00001000"},   // house rule: off = UNLOCK
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 night_onoff_backlight
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 3, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 3, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 automatic_calibrations
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 10, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 10, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 forced_recalibration
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 factory_reset_co2
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 12, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 12, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 invert_logic_onoff
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 14, "invert_logic_onoff", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 14, "invert_logic_onoff", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 enable_co2_gas
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 15, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 15, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor_Gen2 enable_voc
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 18, "enable_voc", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor_Gen2", 0, 18, "enable_voc", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Monitor forced_recalibration
    {"EFEKTA_Air_Monitor", 0, 2, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Air_Monitor", 0, 2, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Monitor automatic_scal
    {"EFEKTA_Air_Monitor", 0, 4, "automatic_scal", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Air_Monitor", 0, 4, "automatic_scal", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Monitor factory_reset_co2
    {"EFEKTA_Air_Monitor", 0, 5, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Air_Monitor", 0, 5, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 night_onoff_backlight
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 3, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 3, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 automatic_calibrations
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 10, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 10, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 forced_recalibration
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 factory_reset_co2
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 12, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 12, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 invert_logic_onoff
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 14, "invert_logic_onoff", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 14, "invert_logic_onoff", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor_Gen2 enable_co2_gas
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 15, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor_Gen2", 0, 15, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1 smart_sleep
    {"EFEKTA_PST_DUO_V1", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1 config_report_enable
    {"EFEKTA_PST_DUO_V1", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1 comparison_previous_data
    {"EFEKTA_PST_DUO_V1", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1_LR smart_sleep
    {"EFEKTA_PST_DUO_V1_LR", 0, 6, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1_LR", 0, 6, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1_LR config_report_enable
    {"EFEKTA_PST_DUO_V1_LR", 0, 7, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1_LR", 0, 7, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_DUO_V1_LR comparison_previous_data
    {"EFEKTA_PST_DUO_V1_LR", 0, 8, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_DUO_V1_LR", 0, 8, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V1_LR smart_sleep
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V1_LR config_report_enable
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V1_LR comparison_previous_data
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V1_LR", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V2_LR smart_sleep
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V2_LR config_report_enable
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_DUO_V2_LR comparison_previous_data
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_DUO_V2_LR", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V1_LR smart_sleep
    {"EFEKTA_PST_POW_V1_LR", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V1_LR", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V1_LR config_report_enable
    {"EFEKTA_PST_POW_V1_LR", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V1_LR", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V1_LR comparison_previous_data
    {"EFEKTA_PST_POW_V1_LR", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V1_LR", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V2_LR smart_sleep
    {"EFEKTA_PST_POW_V2_LR", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V2_LR", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V2_LR config_report_enable
    {"EFEKTA_PST_POW_V2_LR", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V2_LR", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_POW_V2_LR comparison_previous_data
    {"EFEKTA_PST_POW_V2_LR", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_POW_V2_LR", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1 smart_sleep
    {"EFEKTA_PST_V1", 0, 4, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1", 0, 4, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1 config_report_enable
    {"EFEKTA_PST_V1", 0, 5, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1", 0, 5, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1 comparison_previous_data
    {"EFEKTA_PST_V1", 0, 6, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1", 0, 6, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1_LR smart_sleep
    {"EFEKTA_PST_V1_LR", 0, 5, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1_LR", 0, 5, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1_LR config_report_enable
    {"EFEKTA_PST_V1_LR", 0, 6, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1_LR", 0, 6, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PST_V1_LR comparison_previous_data
    {"EFEKTA_PST_V1_LR", 0, 7, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PST_V1_LR", 0, 7, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_MAX config_report_enable
    {"EFEKTA_T1_MAX", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T1_MAX", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_MAX comparison_previous_data
    {"EFEKTA_T1_MAX", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T1_MAX", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_MAX enabling_temperature_control
    {"EFEKTA_T1_MAX", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T1_MAX", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2 smart_sleep
    {"EFEKTA_T1_v2", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2 config_report_enable
    {"EFEKTA_T1_v2", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2 comparison_previous_data
    {"EFEKTA_T1_v2", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2 enabling_temperature_control
    {"EFEKTA_T1_v2", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2_LR smart_sleep
    {"EFEKTA_T1_v2_LR", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2_LR", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2_LR config_report_enable
    {"EFEKTA_T1_v2_LR", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2_LR", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2_LR comparison_previous_data
    {"EFEKTA_T1_v2_LR", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2_LR", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_v2_LR enabling_temperature_control
    {"EFEKTA_T1_v2_LR", 0, 6, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T1_v2_LR", 0, 6, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T8_POW smart_sleep
    {"EFEKTA_T8_POW", 0, 3, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T8_POW", 0, 3, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO smart_sleep
    {"EFEKTA_TH_DUO", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO config_report_enable
    {"EFEKTA_TH_DUO", 0, 2, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 2, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO comparison_previous_data
    {"EFEKTA_TH_DUO", 0, 3, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 3, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO enabling_temperature_control
    {"EFEKTA_TH_DUO", 0, 4, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 4, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO switching_temperature_sensor
    {"EFEKTA_TH_DUO", 0, 5, "switching_temperature_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 5, "switching_temperature_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO enabling_humidity_control
    {"EFEKTA_TH_DUO", 0, 9, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 9, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO switching_humidity_sensor
    {"EFEKTA_TH_DUO", 0, 10, "switching_humidity_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO", 0, 10, "switching_humidity_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR smart_sleep
    {"EFEKTA_TH_DUO_LR", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR config_report_enable
    {"EFEKTA_TH_DUO_LR", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR comparison_previous_data
    {"EFEKTA_TH_DUO_LR", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR enabling_temperature_control
    {"EFEKTA_TH_DUO_LR", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR switching_temperature_sensor
    {"EFEKTA_TH_DUO_LR", 0, 6, "switching_temperature_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 6, "switching_temperature_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR enabling_humidity_control
    {"EFEKTA_TH_DUO_LR", 0, 10, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 10, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_LR switching_humidity_sensor
    {"EFEKTA_TH_DUO_LR", 0, 11, "switching_humidity_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_LR", 0, 11, "switching_humidity_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_POW heater
    {"EFEKTA_TH_POW", 0, 1, "heater", 'b', "true", "25051001"},   // house rule: on = ON
    {"EFEKTA_TH_POW", 0, 1, "heater", 'b', "false", "25051000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_POW config_report_enable
    {"EFEKTA_TH_POW", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_POW", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_POW comparison_previous_data
    {"EFEKTA_TH_POW", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_POW", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_POW enabling_temperature_control
    {"EFEKTA_TH_POW", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_POW", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_POW enabling_humidity_control
    {"EFEKTA_TH_POW", 0, 9, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_POW", 0, 9, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1 smart_sleep
    {"EFEKTA_TH_v1", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1 config_report_enable
    {"EFEKTA_TH_v1", 0, 2, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1", 0, 2, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1 comparison_previous_data
    {"EFEKTA_TH_v1", 0, 3, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1", 0, 3, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1 enabling_temperature_control
    {"EFEKTA_TH_v1", 0, 4, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1", 0, 4, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1 enabling_humidity_control
    {"EFEKTA_TH_v1", 0, 8, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1", 0, 8, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1_LR smart_sleep
    {"EFEKTA_TH_v1_LR", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1_LR", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1_LR config_report_enable
    {"EFEKTA_TH_v1_LR", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1_LR", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1_LR comparison_previous_data
    {"EFEKTA_TH_v1_LR", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1_LR", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1_LR enabling_temperature_control
    {"EFEKTA_TH_v1_LR", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1_LR", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v1_LR enabling_humidity_control
    {"EFEKTA_TH_v1_LR", 0, 9, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v1_LR", 0, 9, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2 smart_sleep
    {"EFEKTA_TH_v2", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2 config_report_enable
    {"EFEKTA_TH_v2", 0, 2, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2", 0, 2, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2 comparison_previous_data
    {"EFEKTA_TH_v2", 0, 3, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2", 0, 3, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2 enabling_temperature_control
    {"EFEKTA_TH_v2", 0, 4, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2", 0, 4, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2 enabling_humidity_control
    {"EFEKTA_TH_v2", 0, 8, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2", 0, 8, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2_LR smart_sleep
    {"EFEKTA_TH_v2_LR", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2_LR", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2_LR config_report_enable
    {"EFEKTA_TH_v2_LR", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2_LR", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2_LR comparison_previous_data
    {"EFEKTA_TH_v2_LR", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2_LR", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2_LR enabling_temperature_control
    {"EFEKTA_TH_v2_LR", 0, 5, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2_LR", 0, 5, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_v2_LR enabling_humidity_control
    {"EFEKTA_TH_v2_LR", 0, 9, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_v2_LR", 0, 9, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eFlora temperature_compensation
    {"EFEKTA_eFlora", 0, 5, "temperature_compensation", 'b', "true", "05051001"},   // house rule: on = ON
    {"EFEKTA_eFlora", 0, 5, "temperature_compensation", 'b', "false", "05051000"},   // house rule: off = OFF
    // Efekta EFEKTA_eFlora_Max_Pro temperature_compensation
    {"EFEKTA_eFlora_Max_Pro", 0, 7, "temperature_compensation", 'b', "true", "05051001"},   // house rule: on = ON
    {"EFEKTA_eFlora_Max_Pro", 0, 7, "temperature_compensation", 'b', "false", "05051000"},   // house rule: off = OFF
    // Efekta EFEKTA_eFlora_Pro temperature_compensation
    {"EFEKTA_eFlora_Pro", 0, 6, "temperature_compensation", 'b', "true", "05051001"},   // house rule: on = ON
    {"EFEKTA_eFlora_Pro", 0, 6, "temperature_compensation", 'b', "false", "05051000"},   // house rule: off = OFF
    // Efekta EFEKTA_ePST_POW comparison_previous_data
    {"EFEKTA_ePST_POW", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_ePST_POW", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102z config_report_enable
    {"EFEKTA_eTH102z", 0, 1, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_eTH102z", 0, 1, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102z comparison_previous_data
    {"EFEKTA_eTH102z", 0, 2, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_eTH102z", 0, 2, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102z enabling_temperature_control
    {"EFEKTA_eTH102z", 0, 4, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_eTH102z", 0, 4, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102z enabling_humidity_control
    {"EFEKTA_eTH102z", 0, 8, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_eTH102z", 0, 8, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102zex config_report_enable
    {"EFEKTA_eTH102zex", 0, 1, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_eTH102zex", 0, 1, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102zex comparison_previous_data
    {"EFEKTA_eTH102zex", 0, 2, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_eTH102zex", 0, 2, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102zex enabling_temperature_control
    {"EFEKTA_eTH102zex", 0, 3, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_eTH102zex", 0, 3, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH102zex enabling_humidity_control
    {"EFEKTA_eTH102zex", 0, 8, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_eTH102zex", 0, 8, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH_POW heater
    {"EFEKTA_eTH_POW", 0, 1, "heater", 'b', "true", "25051001"},   // house rule: on = ON
    {"EFEKTA_eTH_POW", 0, 1, "heater", 'b', "false", "25051000"},   // house rule: off = OFF
    // Efekta EFEKTA_eTH_POW comparison_previous_data
    {"EFEKTA_eTH_POW", 0, 3, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_eTH_POW", 0, 3, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta Egony_Flower smart_sleep
    {"Egony_Flower", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"Egony_Flower", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta Egony_Flower temperature_compensation
    {"Egony_Flower", 0, 5, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"Egony_Flower", 0, 5, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box night_onoff_backlight
    {"Netuya_CO2_Smart_Box", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box alarm
    {"Netuya_CO2_Smart_Box", 0, 5, "alarm", 'b', "true", "40021001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 5, "alarm", 'b', "false", "40021000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box calibration_mode
    {"Netuya_CO2_Smart_Box", 0, 8, "calibration_mode", 'b', "true", "02041001"},   // house rule: on = Auto
    {"Netuya_CO2_Smart_Box", 0, 8, "calibration_mode", 'b', "false", "02041000"},   // house rule: off = Manual
    // Efekta Netuya_CO2_Smart_Box forced_recalibration
    {"Netuya_CO2_Smart_Box", 0, 9, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 9, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box factory_reset_co2
    {"Netuya_CO2_Smart_Box", 0, 10, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 10, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box invert_logic_onoff
    {"Netuya_CO2_Smart_Box", 0, 12, "invert_logic_onoff", 'b', "true", "25021001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 12, "invert_logic_onoff", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta Netuya_CO2_Smart_Box enable_co2_gas
    {"Netuya_CO2_Smart_Box", 0, 13, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"Netuya_CO2_Smart_Box", 0, 13, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta SNZB-02_EFEKTA enabling_temperature_control
    {"SNZB-02_EFEKTA", 0, 1, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"SNZB-02_EFEKTA", 0, 1, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta SNZB-02_EFEKTA enabling_humidity_control
    {"SNZB-02_EFEKTA", 0, 5, "enabling_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"SNZB-02_EFEKTA", 0, 5, "enabling_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta zFlora_Pro smart_sleep
    {"zFlora_Pro", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"zFlora_Pro", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta zFlora_Pro temperature_compensation
    {"zFlora_Pro", 0, 6, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"zFlora_Pro", 0, 6, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta zFlora_ProMax smart_sleep
    {"zFlora_ProMax", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"zFlora_ProMax", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta zFlora_ProMax temperature_compensation
    {"zFlora_ProMax", 0, 6, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"zFlora_ProMax", 0, 6, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta zFlora_S smart_sleep
    {"zFlora_S", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"zFlora_S", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta zFlora_S temperature_compensation
    {"zFlora_S", 0, 5, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"zFlora_S", 0, 5, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta zFlora_S_Max smart_sleep
    {"zFlora_S_Max", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"zFlora_S_Max", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta zFlora_S_Max temperature_compensation
    {"zFlora_S_Max", 0, 6, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"zFlora_S_Max", 0, 6, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor light_indicator
    {"EFEKTA_AQ_Smart_Monitor", 0, 1, "light_indicator", 'b', "true", "11021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 1, "light_indicator", 'b', "false", "11021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor automatic_calibrations
    {"EFEKTA_AQ_Smart_Monitor", 0, 6, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 6, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor forced_recalibration
    {"EFEKTA_AQ_Smart_Monitor", 0, 7, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 7, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor factory_reset_co2
    {"EFEKTA_AQ_Smart_Monitor", 0, 8, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 8, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor enable_co2_gas
    {"EFEKTA_AQ_Smart_Monitor", 0, 10, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 10, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_AQ_Smart_Monitor enable_voc
    {"EFEKTA_AQ_Smart_Monitor", 0, 13, "enable_voc", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_AQ_Smart_Monitor", 0, 13, "enable_voc", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station auto_brightness
    {"EFEKTA_Air_Quality_Station", 0, 1, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 1, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station night_onoff_backlight
    {"EFEKTA_Air_Quality_Station", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station manual_clean
    {"EFEKTA_Air_Quality_Station", 0, 8, "manual_clean", 'b', "true", "31031001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 8, "manual_clean", 'b', "false", "31031000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station forced_recalibration
    {"EFEKTA_Air_Quality_Station", 0, 10, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 10, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station automatic_self_calibration
    {"EFEKTA_Air_Quality_Station", 0, 12, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 12, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station factory_reset_co2
    {"EFEKTA_Air_Quality_Station", 0, 13, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station", 0, 13, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor light_indicator
    {"EFEKTA_CO2_Smart_Monitor", 0, 1, "light_indicator", 'b', "true", "11021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 1, "light_indicator", 'b', "false", "11021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor automatic_calibrations
    {"EFEKTA_CO2_Smart_Monitor", 0, 6, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 6, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor forced_recalibration
    {"EFEKTA_CO2_Smart_Monitor", 0, 7, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 7, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor factory_reset_co2
    {"EFEKTA_CO2_Smart_Monitor", 0, 8, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 8, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor enable_gas
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 10, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_CO2_Smart_Monitor invert_logic_gas
    {"EFEKTA_CO2_Smart_Monitor", 0, 11, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_CO2_Smart_Monitor", 0, 11, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PS_POW_PRO smart_sleep
    {"EFEKTA_PS_POW_PRO", 0, 3, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_PS_POW_PRO", 0, 3, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PS_POW_PRO config_report_enable
    {"EFEKTA_PS_POW_PRO", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_PS_POW_PRO", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_PS_POW_PRO comparison_previous_data
    {"EFEKTA_PS_POW_PRO", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_PS_POW_PRO", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air backlight
    {"EFEKTA_Pixel_Open_Air", 0, 0, "backlight", 'b', "true", "11021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 0, "backlight", 'b', "false", "11021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air night_onoff_backlight
    {"EFEKTA_Pixel_Open_Air", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air automatic_calibrations
    {"EFEKTA_Pixel_Open_Air", 0, 7, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 7, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air forced_recalibration_on_air
    {"EFEKTA_Pixel_Open_Air", 0, 8, "forced_recalibration_on_air", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 8, "forced_recalibration_on_air", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air enable_gas
    {"EFEKTA_Pixel_Open_Air", 0, 9, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 9, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air invert_logic_gas
    {"EFEKTA_Pixel_Open_Air", 0, 10, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air", 0, 10, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air_II backlight
    {"EFEKTA_Pixel_Open_Air_II", 0, 0, "backlight", 'b', "true", "11021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air_II", 0, 0, "backlight", 'b', "false", "11021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air_II night_onoff_backlight
    {"EFEKTA_Pixel_Open_Air_II", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air_II", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air_II automatic_calibrations
    {"EFEKTA_Pixel_Open_Air_II", 0, 7, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air_II", 0, 7, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air_II enable_gas
    {"EFEKTA_Pixel_Open_Air_II", 0, 8, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air_II", 0, 8, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Pixel_Open_Air_II invert_logic_gas
    {"EFEKTA_Pixel_Open_Air_II", 0, 9, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_Pixel_Open_Air_II", 0, 9, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 alarm
    {"EFEKTA_Smart_AQ_Box_R3", 0, 1, "alarm", 'b', "true", "40021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 1, "alarm", 'b', "false", "40021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 light_indicator
    {"EFEKTA_Smart_AQ_Box_R3", 0, 2, "light_indicator", 'b', "true", "11021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 2, "light_indicator", 'b', "false", "11021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 manual_clean
    {"EFEKTA_Smart_AQ_Box_R3", 0, 7, "manual_clean", 'b', "true", "31031001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 7, "manual_clean", 'b', "false", "31031000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 forced_recalibration
    {"EFEKTA_Smart_AQ_Box_R3", 0, 8, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 8, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 automatic_self_calibration
    {"EFEKTA_Smart_AQ_Box_R3", 0, 10, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 10, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 factory_reset_co2
    {"EFEKTA_Smart_AQ_Box_R3", 0, 11, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 11, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 enable_pm25
    {"EFEKTA_Smart_AQ_Box_R3", 0, 12, "enable_pm25", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 12, "enable_pm25", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 enable_co2_gas
    {"EFEKTA_Smart_AQ_Box_R3", 0, 15, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 15, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Smart_AQ_Box_R3 enable_voc
    {"EFEKTA_Smart_AQ_Box_R3", 0, 18, "enable_voc", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_Smart_AQ_Box_R3", 0, 18, "enable_voc", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_NTC10K smart_sleep
    {"EFEKTA_T1_NTC10K", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T1_NTC10K", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_NTC10K config_report_enable
    {"EFEKTA_T1_NTC10K", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T1_NTC10K", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_NTC10K comparison_previous_data
    {"EFEKTA_T1_NTC10K", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T1_NTC10K", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_NTC10K enabling_temperature_control
    {"EFEKTA_T1_NTC10K", 0, 6, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T1_NTC10K", 0, 6, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_POW_NTC10K smart_sleep
    {"EFEKTA_T1_POW_NTC10K", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T1_POW_NTC10K", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_POW_NTC10K config_report_enable
    {"EFEKTA_T1_POW_NTC10K", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T1_POW_NTC10K", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_POW_NTC10K comparison_previous_data
    {"EFEKTA_T1_POW_NTC10K", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T1_POW_NTC10K", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T1_POW_NTC10K enabling_temperature_control
    {"EFEKTA_T1_POW_NTC10K", 0, 6, "enabling_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T1_POW_NTC10K", 0, 6, "enabling_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eAir_Monitor forced_recalibration
    {"EFEKTA_eAir_Monitor", 0, 2, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_eAir_Monitor", 0, 2, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_eAir_Monitor automatic_self_calibration
    {"EFEKTA_eAir_Monitor", 0, 4, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_eAir_Monitor", 0, 4, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_eAir_Monitor factory_reset_co2
    {"EFEKTA_eAir_Monitor", 0, 5, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_eAir_Monitor", 0, 5, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_ePST_POW_V2 comparison_previous_data
    {"EFEKTA_ePST_POW_V2", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_ePST_POW_V2", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ auto_brightness
    {"EFEKTA_iAQ", 0, 1, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 1, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ night_onoff_backlight
    {"EFEKTA_iAQ", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ long_chart_period
    {"EFEKTA_iAQ", 0, 6, "long_chart_period", 'b', "true", "04021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 6, "long_chart_period", 'b', "false", "04021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ automatic_calibrations
    {"EFEKTA_iAQ", 0, 10, "automatic_calibrations", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 10, "automatic_calibrations", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ forced_recalibration
    {"EFEKTA_iAQ", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ factory_reset_co2
    {"EFEKTA_iAQ", 0, 12, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 12, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ enable_gas
    {"EFEKTA_iAQ", 0, 14, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 14, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ invert_logic_gas
    {"EFEKTA_iAQ", 0, 15, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ", 0, 15, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 auto_brightness
    {"EFEKTA_iAQ3", 0, 0, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 0, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 night_onoff_backlight
    {"EFEKTA_iAQ3", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 automatic_scal
    {"EFEKTA_iAQ3", 0, 11, "automatic_scal", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 11, "automatic_scal", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 forced_recalibration
    {"EFEKTA_iAQ3", 0, 12, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 12, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 factory_reset_co2
    {"EFEKTA_iAQ3", 0, 13, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 13, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 enable_gas
    {"EFEKTA_iAQ3", 0, 15, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 15, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ3 invert_logic_gas
    {"EFEKTA_iAQ3", 0, 16, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ3", 0, 16, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II auto_brightness
    {"EFEKTA_iAQ_S_II", 0, 0, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 0, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II night_onoff_backlight
    {"EFEKTA_iAQ_S_II", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II forced_recalibration
    {"EFEKTA_iAQ_S_II", 0, 8, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 8, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II factory_reset_co2
    {"EFEKTA_iAQ_S_II", 0, 9, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 9, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II enable_gas
    {"EFEKTA_iAQ_S_II", 0, 11, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 11, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_II invert_logic_gas
    {"EFEKTA_iAQ_S_II", 0, 12, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_II", 0, 12, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III auto_brightness
    {"EFEKTA_iAQ_S_III", 0, 0, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 0, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III night_onoff_backlight
    {"EFEKTA_iAQ_S_III", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III automatic_scal
    {"EFEKTA_iAQ_S_III", 0, 10, "automatic_scal", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 10, "automatic_scal", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III forced_recalibration
    {"EFEKTA_iAQ_S_III", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III factory_reset_co2
    {"EFEKTA_iAQ_S_III", 0, 12, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 12, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III enable_co2
    {"EFEKTA_iAQ_S_III", 0, 14, "enable_co2", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 14, "enable_co2", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III invert_logic_co2
    {"EFEKTA_iAQ_S_III", 0, 15, "invert_logic_co2", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 15, "invert_logic_co2", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III enable_voc
    {"EFEKTA_iAQ_S_III", 0, 18, "enable_voc", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 18, "enable_voc", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_III invert_logic_voc
    {"EFEKTA_iAQ_S_III", 0, 19, "invert_logic_voc", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_III", 0, 19, "invert_logic_voc", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta MODKAM_Flower smart_sleep
    {"MODKAM_Flower", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"MODKAM_Flower", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta MODKAM_Flower temperature_compensation
    {"MODKAM_Flower", 0, 6, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"MODKAM_Flower", 0, 6, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta zFlora_X_Max smart_sleep
    {"zFlora_X_Max", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"zFlora_X_Max", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta zFlora_X_Max temperature_compensation
    {"zFlora_X_Max", 0, 6, "temperature_compensation", 'b', "true", "04051001"},   // house rule: on = ON
    {"zFlora_X_Max", 0, 6, "temperature_compensation", 'b', "false", "04051000"},   // house rule: off = OFF
    // Efekta DIYRuZ_AirSense_Reloaded co2_accurate_measurement
    {"DIYRuZ_AirSense_Reloaded", 0, 0, "co2_accurate_measurement", 'b', "true", "11f11001"},   // house rule: on = ON
    {"DIYRuZ_AirSense_Reloaded", 0, 0, "co2_accurate_measurement", 'b', "false", "11f11000"},   // house rule: off = OFF
    // Efekta DIYRuZ_AirSense_Reloaded co2_automatic_calibration
    {"DIYRuZ_AirSense_Reloaded", 0, 1, "co2_automatic_calibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"DIYRuZ_AirSense_Reloaded", 0, 1, "co2_automatic_calibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta DIYRuZ_AirSense_Reloaded led_indication
    {"DIYRuZ_AirSense_Reloaded", 0, 2, "led_indication", 'b', "true", "03021001"},   // house rule: on = ON
    {"DIYRuZ_AirSense_Reloaded", 0, 2, "led_indication", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I auto_brightness
    {"EFEKTA_iAQ_S_I", 0, 0, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 0, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I night_onoff_backlight
    {"EFEKTA_iAQ_S_I", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I automatic_scal
    {"EFEKTA_iAQ_S_I", 0, 9, "automatic_scal", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 9, "automatic_scal", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I forced_recalibration
    {"EFEKTA_iAQ_S_I", 0, 10, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 10, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I factory_reset_co2
    {"EFEKTA_iAQ_S_I", 0, 11, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 11, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I enable_gas
    {"EFEKTA_iAQ_S_I", 0, 13, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 13, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ_S_I invert_logic_gas
    {"EFEKTA_iAQ_S_I", 0, 14, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ_S_I", 0, 14, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 auto_brightness
    {"EFEKTA_iAQ2_R2", 0, 0, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 0, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 night_onoff_backlight
    {"EFEKTA_iAQ2_R2", 0, 1, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 1, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 forced_recalibration
    {"EFEKTA_iAQ2_R2", 0, 8, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 8, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 factory_reset_co2
    {"EFEKTA_iAQ2_R2", 0, 9, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 9, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 enable_gas
    {"EFEKTA_iAQ2_R2", 0, 11, "enable_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 11, "enable_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_iAQ2_R2 invert_logic_gas
    {"EFEKTA_iAQ2_R2", 0, 12, "invert_logic_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_iAQ2_R2", 0, 12, "invert_logic_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 auto_brightness
    {"EFEKTA_Air_Quality_Station_2", 0, 1, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 1, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 night_onoff_backlight
    {"EFEKTA_Air_Quality_Station_2", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 manual_clean
    {"EFEKTA_Air_Quality_Station_2", 0, 8, "manual_clean", 'b', "true", "31031001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 8, "manual_clean", 'b', "false", "31031000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 forced_recalibration
    {"EFEKTA_Air_Quality_Station_2", 0, 10, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 10, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 automatic_self_calibration
    {"EFEKTA_Air_Quality_Station_2", 0, 12, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 12, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2 factory_reset_co2
    {"EFEKTA_Air_Quality_Station_2", 0, 13, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2", 0, 13, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c auto_brightness
    {"EFEKTA_Air_Quality_Station_2c", 0, 1, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 1, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c night_onoff_backlight
    {"EFEKTA_Air_Quality_Station_2c", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c manual_clean
    {"EFEKTA_Air_Quality_Station_2c", 0, 9, "manual_clean", 'b', "true", "31031001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 9, "manual_clean", 'b', "false", "31031000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c forced_recalibration
    {"EFEKTA_Air_Quality_Station_2c", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c automatic_self_calibration
    {"EFEKTA_Air_Quality_Station_2c", 0, 13, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 13, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2c factory_reset_co2
    {"EFEKTA_Air_Quality_Station_2c", 0, 14, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2c", 0, 14, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o auto_brightness
    {"EFEKTA_Air_Quality_Station_2o", 0, 1, "auto_brightness", 'b', "true", "03021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 1, "auto_brightness", 'b', "false", "03021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o night_onoff_backlight
    {"EFEKTA_Air_Quality_Station_2o", 0, 2, "night_onoff_backlight", 'b', "true", "01041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 2, "night_onoff_backlight", 'b', "false", "01041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o manual_clean
    {"EFEKTA_Air_Quality_Station_2o", 0, 9, "manual_clean", 'b', "true", "31031001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 9, "manual_clean", 'b', "false", "31031000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o forced_recalibration
    {"EFEKTA_Air_Quality_Station_2o", 0, 11, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 11, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o automatic_self_calibration
    {"EFEKTA_Air_Quality_Station_2o", 0, 13, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 13, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_Air_Quality_Station_2o factory_reset_co2
    {"EFEKTA_Air_Quality_Station_2o", 0, 14, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_Air_Quality_Station_2o", 0, 14, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max smart_sleep
    {"EFEKTA_TH_Max", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max config_report_enable
    {"EFEKTA_TH_Max", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max comparison_previous_data
    {"EFEKTA_TH_Max", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max enable_temperature
    {"EFEKTA_TH_Max", 0, 5, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 5, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max invert_logic_temperature
    {"EFEKTA_TH_Max", 0, 6, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 6, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max enable_humidity
    {"EFEKTA_TH_Max", 0, 9, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 9, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max invert_logic_humidity
    {"EFEKTA_TH_Max", 0, 10, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max", 0, 10, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR smart_sleep
    {"EFEKTA_TH_Max_LR", 0, 1, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 1, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR config_report_enable
    {"EFEKTA_TH_Max_LR", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR comparison_previous_data
    {"EFEKTA_TH_Max_LR", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR enable_temperature
    {"EFEKTA_TH_Max_LR", 0, 5, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 5, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR invert_logic_temperature
    {"EFEKTA_TH_Max_LR", 0, 6, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 6, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR enable_humidity
    {"EFEKTA_TH_Max_LR", 0, 9, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 9, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Max_LR invert_logic_humidity
    {"EFEKTA_TH_Max_LR", 0, 10, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Max_LR", 0, 10, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3 smart_sleep
    {"EFEKTA_T2_v3", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3 config_report_enable
    {"EFEKTA_T2_v3", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3 comparison_previous_data
    {"EFEKTA_T2_v3", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3 enable_temperature
    {"EFEKTA_T2_v3", 0, 6, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3", 0, 6, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3 invert_logic_temperature
    {"EFEKTA_T2_v3", 0, 7, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3", 0, 7, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3_LR smart_sleep
    {"EFEKTA_T2_v3_LR", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3_LR", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3_LR config_report_enable
    {"EFEKTA_T2_v3_LR", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3_LR", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3_LR comparison_previous_data
    {"EFEKTA_T2_v3_LR", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3_LR", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3_LR enable_temperature
    {"EFEKTA_T2_v3_LR", 0, 6, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3_LR", 0, 6, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_T2_v3_LR invert_logic_temperature
    {"EFEKTA_T2_v3_LR", 0, 7, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_T2_v3_LR", 0, 7, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo smart_sleep
    {"EFEKTA_TH_Combo", 0, 2, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 2, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo config_report_enable
    {"EFEKTA_TH_Combo", 0, 3, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 3, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo comparison_previous_data
    {"EFEKTA_TH_Combo", 0, 4, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 4, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo enable_temperature
    {"EFEKTA_TH_Combo", 0, 5, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 5, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo invert_logic_temperature
    {"EFEKTA_TH_Combo", 0, 6, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 6, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo enable_humidity
    {"EFEKTA_TH_Combo", 0, 9, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 9, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo invert_logic_humidity
    {"EFEKTA_TH_Combo", 0, 10, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo", 0, 10, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr smart_sleep
    {"EFEKTA_TH_Combo_lr", 0, 3, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 3, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr config_report_enable
    {"EFEKTA_TH_Combo_lr", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr comparison_previous_data
    {"EFEKTA_TH_Combo_lr", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr enable_temperature
    {"EFEKTA_TH_Combo_lr", 0, 6, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 6, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr invert_logic_temperature
    {"EFEKTA_TH_Combo_lr", 0, 7, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 7, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr enable_humidity
    {"EFEKTA_TH_Combo_lr", 0, 10, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 10, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_Combo_lr invert_logic_humidity
    {"EFEKTA_TH_Combo_lr", 0, 11, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_Combo_lr", 0, 11, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max smart_sleep
    {"EFEKTA_TH_DUO_Max", 0, 3, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 3, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max config_report_enable
    {"EFEKTA_TH_DUO_Max", 0, 4, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 4, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max comparison_previous_data
    {"EFEKTA_TH_DUO_Max", 0, 5, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 5, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max enable_temperature
    {"EFEKTA_TH_DUO_Max", 0, 6, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 6, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max switching_temperature_sensor
    {"EFEKTA_TH_DUO_Max", 0, 7, "switching_temperature_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 7, "switching_temperature_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max invert_logic_temperature
    {"EFEKTA_TH_DUO_Max", 0, 8, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 8, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max enable_humidity
    {"EFEKTA_TH_DUO_Max", 0, 11, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 11, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max switching_humidity_sensor
    {"EFEKTA_TH_DUO_Max", 0, 12, "switching_humidity_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 12, "switching_humidity_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max invert_logic_humidity
    {"EFEKTA_TH_DUO_Max", 0, 13, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max", 0, 13, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR smart_sleep
    {"EFEKTA_TH_DUO_Max_LR", 0, 4, "smart_sleep", 'b', "true", "16021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 4, "smart_sleep", 'b', "false", "16021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR config_report_enable
    {"EFEKTA_TH_DUO_Max_LR", 0, 5, "config_report_enable", 'b', "true", "75021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 5, "config_report_enable", 'b', "false", "75021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR comparison_previous_data
    {"EFEKTA_TH_DUO_Max_LR", 0, 6, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 6, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR enable_temperature
    {"EFEKTA_TH_DUO_Max_LR", 0, 7, "enable_temperature", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 7, "enable_temperature", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR switching_temperature_sensor
    {"EFEKTA_TH_DUO_Max_LR", 0, 8, "switching_temperature_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 8, "switching_temperature_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR invert_logic_temperature
    {"EFEKTA_TH_DUO_Max_LR", 0, 9, "invert_logic_temperature", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 9, "invert_logic_temperature", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR enable_humidity
    {"EFEKTA_TH_DUO_Max_LR", 0, 12, "enable_humidity", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 12, "enable_humidity", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR switching_humidity_sensor
    {"EFEKTA_TH_DUO_Max_LR", 0, 13, "switching_humidity_sensor", 'b', "true", "29021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 13, "switching_humidity_sensor", 'b', "false", "29021000"},   // house rule: off = OFF
    // Efekta EFEKTA_TH_DUO_Max_LR invert_logic_humidity
    {"EFEKTA_TH_DUO_Max_LR", 0, 14, "invert_logic_humidity", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_TH_DUO_Max_LR", 0, 14, "invert_logic_humidity", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A comparison_previous_data
    {"EFEKTA_MS_V1_A", 0, 1, "comparison_previous_data", 'b', "true", "05021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 1, "comparison_previous_data", 'b', "false", "05021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A forced_recalibration
    {"EFEKTA_MS_V1_A", 0, 5, "forced_recalibration", 'b', "true", "02021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 5, "forced_recalibration", 'b', "false", "02021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A automatic_self_calibration
    {"EFEKTA_MS_V1_A", 0, 7, "automatic_self_calibration", 'b', "true", "02041001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 7, "automatic_self_calibration", 'b', "false", "02041000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A factory_reset_co2
    {"EFEKTA_MS_V1_A", 0, 8, "factory_reset_co2", 'b', "true", "06021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 8, "factory_reset_co2", 'b', "false", "06021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A invert_gas
    {"EFEKTA_MS_V1_A", 0, 9, "invert_gas", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 9, "invert_gas", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A enable_co2_gas
    {"EFEKTA_MS_V1_A", 0, 10, "enable_co2_gas", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 10, "enable_co2_gas", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A invert_illuminance_control
    {"EFEKTA_MS_V1_A", 0, 13, "invert_illuminance_control", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 13, "invert_illuminance_control", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A enable_illuminance_control
    {"EFEKTA_MS_V1_A", 0, 14, "enable_illuminance_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 14, "enable_illuminance_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A invert_temperature_control
    {"EFEKTA_MS_V1_A", 0, 17, "invert_temperature_control", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 17, "invert_temperature_control", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A enable_temperature_control
    {"EFEKTA_MS_V1_A", 0, 18, "enable_temperature_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 18, "enable_temperature_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A invert_humidity_control
    {"EFEKTA_MS_V1_A", 0, 21, "invert_humidity_control", 'b', "true", "25021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 21, "invert_humidity_control", 'b', "false", "25021000"},   // house rule: off = OFF
    // Efekta EFEKTA_MS_V1_A enable_humidity_control
    {"EFEKTA_MS_V1_A", 0, 22, "enable_humidity_control", 'b', "true", "20021001"},   // house rule: on = ON
    {"EFEKTA_MS_V1_A", 0, 22, "enable_humidity_control", 'b', "false", "20021000"},   // house rule: off = OFF
    // Schneider MEG5779 temperature_display_mode
    {"MEG5779", 0, 9, "temperature_display_mode", 'b', "true", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'b', "false", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'u', "0", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'u', "1", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'f', "0.5", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'f', "0.96875", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 'f', "1", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "1", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "0", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "abc", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "ON", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "on", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "OFF", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "off", ""},   // visible
    {"MEG5779", 0, 9, "temperature_display_mode", 's', "true", ""},   // visible
    // Schneider 41ECSFWMZ-VW fan_state
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "true", ""},   // dangerous
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "TRUE", ""},   // visible
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "True", ""},   // visible
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "false", ""},   // dangerous
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "FALSE", ""},   // visible
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 's', "False", ""},   // visible
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 'b', "true", "00003001"},   // house rule: on = ON
    {"41ECSFWMZ-VW", 0, 1, "fan_state", 'b', "false", "00003000"},   // house rule: off = OFF
    // Schneider EKO07259 child_lock
    {"EKO07259", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"EKO07259", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Schneider EKO07259 temperature_display_mode
    {"EKO07259", 0, 5, "temperature_display_mode", 'b', "true", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'b', "false", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'u', "0", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'u', "1", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'f', "0.5", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'f', "0.96875", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 'f', "1", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "1", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "0", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "abc", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "ON", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "on", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "OFF", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "off", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "true", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "fahrenheit", ""},   // dangerous
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "FAHRENHEIT", ""},   // visible
    {"EKO07259", 0, 5, "temperature_display_mode", 's', "Fahrenheit", ""},   // visible
    // Schneider WDE002497 child_lock
    {"WDE002497", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"WDE002497", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Schneider WDE002497 temperature_display_mode
    {"WDE002497", 0, 5, "temperature_display_mode", 'b', "true", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'b', "false", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'u', "0", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'u', "1", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'f', "0.5", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'f', "0.96875", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 'f', "1", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "1", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "0", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "abc", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "ON", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "on", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "OFF", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "off", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "true", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "fahrenheit", ""},   // dangerous
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "FAHRENHEIT", ""},   // visible
    {"WDE002497", 0, 5, "temperature_display_mode", 's', "Fahrenheit", ""},   // visible
    // Sunricher SR-ZG9092A child_lock
    {"SR-ZG9092A", 0, 0, "child_lock", 'b', "true", "01003000"},   // house rule: on = UNLOCK
    {"SR-ZG9092A", 0, 0, "child_lock", 'b', "false", "01003001"},   // house rule: off = LOCK
    // Sunricher SR-ZG9093TRV child_lock
    {"SR-ZG9093TRV", 0, 1, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"SR-ZG9093TRV", 0, 1, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Sunricher SR-ZG9093TRV system_mode
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'b', "true", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'b', "false", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "0", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "1", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "2", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "100", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "127", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "128", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "255", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "0.5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "1.5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "2.25", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "2.5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "2.75", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "2.96875", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "0.96875", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "1.03125", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "10.25", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "127.5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "1", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'f', "100", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "1", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "0", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "OFF", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "AUTO", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "HEAT", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "SLEEP", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "5", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "abc", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "ON", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "on", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "true", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Off", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Auto", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "COOL", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Cool", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "3", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Heat", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "4", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "EMERGENCY_HEATING", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Emergency_heating", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "PRECOOLING", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Precooling", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "6", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "FAN_ONLY", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Fan_only", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "7", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "DRY", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Dry", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "8", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Sleep", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 'u', "9", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "emergency heating", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "EMERGENCY HEATING", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "Emergency heating", ""},   // dangerous
    {"SR-ZG9093TRV", 0, 2, "system_mode", 's', "off", "1c003000"},   // safety key
    // Sunricher SR-ZG9095B child_lock
    {"SR-ZG9095B", 0, 0, "child_lock", 'b', "true", "01003000"},   // house rule: on = UNLOCK
    {"SR-ZG9095B", 0, 0, "child_lock", 'b', "false", "01003001"},   // house rule: off = LOCK
    // Namron 4512737/4512738 child_lock
    {"4512737/4512738", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"4512737/4512738", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Namron 4512758 child_lock
    {"4512758", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"4512758", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Namron 4512776/4512777 child_lock
    {"4512776/4512777", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"4512776/4512777", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Namron 4512783/4512784 window_open_check
    {"4512783/4512784", 0, 4, "window_open_check", 'b', "true", "00801001"},   // house rule: on = ON
    {"4512783/4512784", 0, 4, "window_open_check", 'b', "false", "00801000"},   // house rule: off = OFF
    // Namron 4512783/4512784 frost
    {"4512783/4512784", 0, 5, "frost", 'b', "true", "01801001"},   // house rule: on = ON
    {"4512783/4512784", 0, 5, "frost", 'b', "false", "01801000"},   // house rule: off = OFF
    // Namron 4512783/4512784 panel_brightness
    {"4512783/4512784", 0, 7, "panel_brightness", 'b', "true", "05802001"},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'u', "0", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'u', "127", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'u', "128", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'u', "255", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'f', "-0.5", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'f', "-0.25", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'f', "127.5", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 's', "1", "05802001"},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 's', "5", "05802005"},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'u', "101", ""},   // visible
    {"4512783/4512784", 0, 7, "panel_brightness", 'f', "100.5", ""},   // visible
    // Namron 4512783/4512784 holiday_temp_set
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "0", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "1", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "2", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "100", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "127", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "128", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "255", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "256", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'i', "-1", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'i', "-2", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'i', "-128", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'i', "-129", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "1.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "2.25", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "2.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "2.75", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "2.96875", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-2.96875", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.96875", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "1.03125", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-0.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-1.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-2.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-0.25", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-2.25", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "255.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-128.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "127.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "1", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "100", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-3", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 's', "5", "138029f401"},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "4", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "4.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'u', "41", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "40.5", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.25", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.75", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-0.75", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "1.25", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.125", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "-0.125", ""},   // visible
    {"4512783/4512784", 0, 8, "holiday_temp_set", 'f', "0.375", ""},   // visible
    // Namron 4512783/4512784 vacation_mode
    {"4512783/4512784", 0, 10, "vacation_mode", 'b', "true", "1f801001"},   // house rule: on = ON
    {"4512783/4512784", 0, 10, "vacation_mode", 'b', "false", "1f801000"},   // house rule: off = OFF
    // Namron 4512783/4512784 auto_time
    {"4512783/4512784", 0, 11, "auto_time", 'b', "true", "22801001"},   // house rule: on = ON
    {"4512783/4512784", 0, 11, "auto_time", 'b', "false", "22801000"},   // house rule: off = OFF
    // Namron 4512783/4512784 max_heat_temp
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "0", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "1", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "2", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "100", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "127", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "128", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "255", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "256", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'i', "-1", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'i', "-2", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'i', "-128", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'i', "-129", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "1.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "2.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "2.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "2.75", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "2.96875", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-2.96875", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.96875", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "1.03125", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-0.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-1.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-2.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-0.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-2.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "10.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "255.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-128.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "127.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "1", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "100", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-3", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "14", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "14.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'u', "36", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "35.5", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.75", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-0.75", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "1.25", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.125", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "-0.125", ""},   // visible
    {"4512783/4512784", 0, 12, "max_heat_temp", 'f', "0.375", ""},   // visible
    // Namron 540139X child_lock
    {"540139X", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"540139X", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Namron 540139X temperature_display_mode
    {"540139X", 0, 5, "temperature_display_mode", 'b', "true", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'b', "false", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'u', "0", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'u', "1", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'f', "0.5", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'f', "0.96875", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 'f', "1", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "1", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "0", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "abc", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "ON", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "on", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "OFF", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "off", ""},   // visible
    {"540139X", 0, 5, "temperature_display_mode", 's', "true", ""},   // visible
    // Namron 4512795 child_lock
    {"4512795", 0, 4, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"4512795", 0, 4, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Namron 4512795 system_lock
    {"4512795", 0, 6, "system_lock", 'b', "true", "3e803001"},   // house rule: on = ON
    {"4512795", 0, 6, "system_lock", 'b', "false", "3e803000"},   // house rule: off = OFF
    // Namron 4512795 window_open_check
    {"4512795", 0, 7, "window_open_check", 'b', "true", "00801001"},   // house rule: on = ON
    {"4512795", 0, 7, "window_open_check", 'b', "false", "00801000"},   // house rule: off = OFF
    // Namron 4512795 frost_protection
    {"4512795", 0, 8, "frost_protection", 'b', "true", "01801001"},   // house rule: on = ON
    {"4512795", 0, 8, "frost_protection", 'b', "false", "01801000"},   // house rule: off = OFF
    // Namron 4512795 auto_time
    {"4512795", 0, 9, "auto_time", 'b', "true", "22801001"},   // house rule: on = ON
    {"4512795", 0, 9, "auto_time", 'b', "false", "22801000"},   // house rule: off = OFF
    // Namron 4512795 adaptive_function
    {"4512795", 0, 10, "adaptive_function", 'b', "true", "35801001"},   // house rule: on = ON
    {"4512795", 0, 10, "adaptive_function", 'b', "false", "35801000"},   // house rule: off = OFF
    // Namron 4512795 idle_screen
    {"4512795", 0, 11, "idle_screen", 'b', "true", "3d801001"},   // house rule: on = ON
    {"4512795", 0, 11, "idle_screen", 'b', "false", "3d801000"},   // house rule: off = OFF
    // Namron 4512795 schedule
    {"4512795", 0, 12, "schedule", 'b', "true", "3f801001"},   // house rule: on = ON
    {"4512795", 0, 12, "schedule", 'b', "false", "3f801000"},   // house rule: off = OFF
    // Legrand 064882 device_mode
    {"064882", 0, 1, "device_mode", 's', "pilot_on", "0000090200"},   // dangerous
    {"064882", 0, 1, "device_mode", 's', "pilot_off", "0000090100"},   // dangerous
    {"064882", 0, 1, "device_mode", 's', "dimmer_off", "0000090001"},   // dangerous
    {"064882", 0, 1, "device_mode", 's', "dimmer_on", "0000090101"},   // dangerous
    {"064882", 0, 1, "device_mode", 's', "switch", "0000090300"},   // dangerous
    {"064882", 0, 1, "device_mode", 's', "auto", "0000090400"},   // dangerous
    {"064882", 0, 1, "device_mode", 'b', "true", "0000090200"},   // house rule: on = pilot_on
    {"064882", 0, 1, "device_mode", 'u', "1", "0000090200"},   // house rule: on = pilot_on
    {"064882", 0, 1, "device_mode", 's', "1", "0000090200"},   // house rule: on = pilot_on
    {"064882", 0, 1, "device_mode", 'f', "1", "0000090200"},   // house rule: on = pilot_on
    {"064882", 0, 1, "device_mode", 'b', "false", "0000090100"},   // house rule: off = pilot_off
    {"064882", 0, 1, "device_mode", 'u', "0", "0000090100"},   // house rule: off = pilot_off
    // Legrand 067766 led_in_dark
    {"067766", 0, 2, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067766", 0, 2, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067766 led_if_on
    {"067766", 0, 3, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067766", 0, 3, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 067771 led_in_dark
    {"067771", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067771", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067771 led_if_on
    {"067771", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067771", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 067772 led_in_dark
    {"067772", 0, 2, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067772", 0, 2, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067772 led_if_on
    {"067772", 0, 3, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067772", 0, 3, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 067775/741811 led_in_dark
    {"067775/741811", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067775/741811", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067775/741811 led_if_on
    {"067775/741811", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067775/741811", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 067776A led_in_dark
    {"067776A", 0, 2, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067776A", 0, 2, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067776A led_if_on
    {"067776A", 0, 3, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067776A", 0, 3, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 067797 led_in_dark
    {"067797", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"067797", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 067797 led_if_on
    {"067797", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"067797", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 199182 led_in_dark
    {"199182", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"199182", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 199182 led_if_on
    {"199182", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"199182", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand 281506 led_in_dark
    {"281506", 0, 2, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"281506", 0, 2, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand 281506 led_if_on
    {"281506", 0, 3, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"281506", 0, 3, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand WNAL10/WNRL10 led_in_dark
    {"WNAL10/WNRL10", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"WNAL10/WNRL10", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand WNAL10/WNRL10 led_if_on
    {"WNAL10/WNRL10", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"WNAL10/WNRL10", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand WNAL50/WNRL50 led_in_dark
    {"WNAL50/WNRL50", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"WNAL50/WNRL50", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand WNAL50/WNRL50 led_if_on
    {"WNAL50/WNRL50", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"WNAL50/WNRL50", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand WNRR15/WNRR20 led_in_dark
    {"WNRR15/WNRR20", 0, 2, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"WNRR15/WNRR20", 0, 2, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand WNRR15/WNRR20 led_if_on
    {"WNRR15/WNRR20", 0, 3, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"WNRR15/WNRR20", 0, 3, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Legrand WNP10 led_in_dark
    {"WNP10", 0, 1, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"WNP10", 0, 1, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Legrand WNP10 led_if_on
    {"WNP10", 0, 2, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"WNP10", 0, 2, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Shinasystem HQM-300Z system_mode
    {"HQM-300Z", 0, 0, "system_mode", 'b', "true", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'b', "false", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "0", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "1", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "2", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "100", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "127", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "128", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "255", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "0.5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "1.5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "2.25", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "2.5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "2.75", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "2.96875", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "0.96875", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "1.03125", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "10.25", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "127.5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "1", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'f', "100", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "1", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "0", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "COOL", "1c003003"},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "HEAT", "1c003004"},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "5", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "abc", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "ON", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "on", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "true", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "auto", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "AUTO", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Auto", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Cool", "1c003003"},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "3", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Heat", "1c003004"},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "4", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "emergency_heating", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "EMERGENCY_HEATING", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Emergency_heating", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "precooling", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "PRECOOLING", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Precooling", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "6", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "fan_only", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "FAN_ONLY", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Fan_only", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "7", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "dry", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "DRY", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Dry", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "8", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "sleep", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "SLEEP", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Sleep", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 'u', "9", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "emergency heating", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "EMERGENCY HEATING", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "Emergency heating", ""},   // dangerous
    {"HQM-300Z", 0, 0, "system_mode", 's', "off", "1c003000"},   // safety key
    // Shinasystem WCM-300Z button_lock_mode
    {"WCM-300Z", 0, 1, "button_lock_mode", 'b', "true", "0e902000"},   // dangerous
    // Shinasystem GCM-300Z close_timeout
    {"GCM-300Z", 0, 1, "close_timeout", 'u', "3600", ""},   // visible
    {"GCM-300Z", 0, 1, "close_timeout", 'u', "32767", ""},   // visible
    {"GCM-300Z", 0, 1, "close_timeout", 'u', "32768", ""},   // visible
    {"GCM-300Z", 0, 1, "close_timeout", 'u', "65535", ""},   // visible
    // Shinasystem GCM-300Z close_remain_timeout
    {"GCM-300Z", 0, 2, "close_remain_timeout", 'u', "3600", ""},   // visible
    {"GCM-300Z", 0, 2, "close_remain_timeout", 'u', "32767", ""},   // visible
    {"GCM-300Z", 0, 2, "close_remain_timeout", 'u', "32768", ""},   // visible
    {"GCM-300Z", 0, 2, "close_remain_timeout", 'u', "65535", ""},   // visible
    // Third Reality 3RDP01072Z metering_only_mode
    {"3RDP01072Z", 0, 3, "metering_only_mode", 'b', "true", "50002001"},   // house rule: on = ON
    {"3RDP01072Z", 0, 3, "metering_only_mode", 'b', "false", "50002000"},   // house rule: off = OFF
    // Third Reality 3RMS26Z led_indicator
    {"3RMS26Z", 0, 2, "led_indicator", 'b', "true", "02002001"},   // house rule: on = ON
    {"3RMS26Z", 0, 2, "led_indicator", 'b', "false", "02002000"},   // house rule: off = OFF
    // Orvibo R11W2Z power_on_behavior
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"R11W2Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo R30W3Z power_on_behavior
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"R30W3Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T18W3Z power_on_behavior
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T18W3Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T21W1Z power_on_behavior
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T21W1Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T21W2Z power_on_behavior
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T21W2Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T30W3Z power_on_behavior
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T30W3Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T40W1Z power_on_behavior
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T40W1Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T40W2Z power_on_behavior
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T40W2Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T40W3Z_v1 power_on_behavior
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T40W3Z_v1", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T40W3Z_v2 power_on_behavior
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T40W3Z_v2", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T41W1Z power_on_behavior
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T41W1Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // Orvibo T41W2Z power_on_behavior
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "256", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "3600", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "32767", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "32768", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "65535", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "65536", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "16777215", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "16777216", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "2147483647", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "4294967295", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'u', "4294967296", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-1", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-2", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-128", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-129", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-32768", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-32769", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-8388608", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-2147483648", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'i', "-2147483649", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-2.96875", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-0.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-1.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-2.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-0.25", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-2.25", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "255.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "65535.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-128.5", "01002000"},   // visible
    {"T41W2Z", 0, 1, "power_on_behavior", 'f', "-3", "01002000"},   // visible
    // SlackyDiy TS0001_power-SlD protect_control
    {"TS0001_power-SlD", 0, 6, "protect_control", 'b', "true", "05f01001"},   // house rule: on = ON
    {"TS0001_power-SlD", 0, 6, "protect_control", 'b', "false", "05f01000"},   // house rule: off = OFF
    // SlackyDiy TS0001_power-SlD automatic_restart
    {"TS0001_power-SlD", 0, 7, "automatic_restart", 'b', "true", "06f01001"},   // house rule: on = ON
    {"TS0001_power-SlD", 0, 7, "automatic_restart", 'b', "false", "06f01000"},   // house rule: off = OFF
    // SlackyDiy TS0201-z-SlD enabling_repeat_command
    {"TS0201-z-SlD", 0, 3, "enabling_repeat_command", 'b', "true", "09f01001"},   // house rule: on = ON
    {"TS0201-z-SlD", 0, 3, "enabling_repeat_command", 'b', "false", "09f01000"},   // house rule: off = OFF
    // SlackyDiy TS0201-z-SlD enabling_temperature_control
    {"TS0201-z-SlD", 0, 4, "enabling_temperature_control", 'b', "true", "02f01001"},   // house rule: on = ON
    {"TS0201-z-SlD", 0, 4, "enabling_temperature_control", 'b', "false", "02f01000"},   // house rule: off = OFF
    // SlackyDiy TS0201-z-SlD enabling_humidity_control
    {"TS0201-z-SlD", 0, 8, "enabling_humidity_control", 'b', "true", "06f01001"},   // house rule: on = ON
    {"TS0201-z-SlD", 0, 8, "enabling_humidity_control", 'b', "false", "06f01000"},   // house rule: off = OFF
    // Slacky-DIY TS0201-LCD-SlD enabling_temperature_control
    {"TS0201-LCD-SlD", 0, 2, "enabling_temperature_control", 'b', "true", "02f01001"},   // house rule: on = ON
    {"TS0201-LCD-SlD", 0, 2, "enabling_temperature_control", 'b', "false", "02f01000"},   // house rule: off = OFF
    // Slacky-DIY TS0201-LCD-SlD enabling_repeat_command
    {"TS0201-LCD-SlD", 0, 5, "enabling_repeat_command", 'b', "true", "09f01001"},   // house rule: on = ON
    {"TS0201-LCD-SlD", 0, 5, "enabling_repeat_command", 'b', "false", "09f01000"},   // house rule: off = OFF
    // Slacky-DIY TS0201-LCD-SlD enabling_humidity_control
    {"TS0201-LCD-SlD", 0, 7, "enabling_humidity_control", 'b', "true", "06f01001"},   // house rule: on = ON
    {"TS0201-LCD-SlD", 0, 7, "enabling_humidity_control", 'b', "false", "06f01000"},   // house rule: off = OFF
    // Yale LIA sound_volume
    {"LIA", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"LIA", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"LIA", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"LIA", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale SOLIS01 sound_volume
    {"SOLIS01", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"SOLIS01", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"SOLIS01", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"SOLIS01", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YAYRD256HA2619 sound_volume
    {"YAYRD256HA2619", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YAYRD256HA2619", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YAYRD256HA2619", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YAYRD256HA2619", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YDD-D4F0-TSDB sound_volume
    {"YDD-D4F0-TSDB", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YDD-D4F0-TSDB", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YDD-D4F0-TSDB", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YDD-D4F0-TSDB", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YDF40 sound_volume
    {"YDF40", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YDF40", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YDF40", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YDF40", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YDM60 sound_volume
    {"YDM60", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YDM60", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YDM60", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YDM60", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YMC420-W sound_volume
    {"YMC420-W", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YMC420-W", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YMC420-W", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YMC420-W", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YMF30 sound_volume
    {"YMF30", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YMF30", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YMF30", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YMF30", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YMF40A RL sound_volume
    {"YMF40A RL", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YMF40A RL", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YMF40A RL", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YMF40A RL", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YMF40/YDM4109+/YDF40 sound_volume
    {"YMF40/YDM4109+/YDF40", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YMF40/YDM4109+/YDF40", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YMF40/YDM4109+/YDF40", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YMF40/YDM4109+/YDF40", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD210-HA-605 sound_volume
    {"YRD210-HA-605", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD210-HA-605", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD210-HA-605", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD210-HA-605", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD216-HA2-619 sound_volume
    {"YRD216-HA2-619", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD216-HA2-619", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD216-HA2-619", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD216-HA2-619", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD220/YRD221 sound_volume
    {"YRD220/YRD221", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD220/YRD221", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD220/YRD221", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD220/YRD221", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD226HA2619 sound_volume
    {"YRD226HA2619", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD226HA2619", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD226HA2619", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD226HA2619", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD226/246 TSDB sound_volume
    {"YRD226/246 TSDB", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD226/246 TSDB", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD226/246 TSDB", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD226/246 TSDB", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD246HA20BP sound_volume
    {"YRD246HA20BP", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD246HA20BP", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD246HA20BP", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD246HA20BP", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD256HA20BP sound_volume
    {"YRD256HA20BP", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD256HA20BP", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD256HA20BP", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD256HA20BP", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD410-BLE sound_volume
    {"YRD410-BLE", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD410-BLE", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD410-BLE", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD410-BLE", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD420-BLE sound_volume
    {"YRD420-BLE", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD420-BLE", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD420-BLE", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD420-BLE", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD426NRSC sound_volume
    {"YRD426NRSC", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD426NRSC", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD426NRSC", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD426NRSC", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD430-BLE sound_volume
    {"YRD430-BLE", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD430-BLE", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD430-BLE", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD430-BLE", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD450-BLE sound_volume
    {"YRD450-BLE", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD450-BLE", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD450-BLE", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD450-BLE", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRD652HA20BP sound_volume
    {"YRD652HA20BP", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRD652HA20BP", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRD652HA20BP", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRD652HA20BP", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRL226L TS sound_volume
    {"YRL226L TS", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRL226L TS", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRL226L TS", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRL226L TS", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRL226 TS sound_volume
    {"YRL226 TS", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRL226 TS", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRL226 TS", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRL226 TS", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRL-220L sound_volume
    {"YRL-220L", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRL-220L", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRL-220L", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRL-220L", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YMI70A sound_volume
    {"YMI70A", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YMI70A", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YMI70A", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YMI70A", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRL256 TS sound_volume
    {"YRL256 TS", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRL256 TS", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRL256 TS", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRL256 TS", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Yale YRM476 sound_volume
    {"YRM476", 0, 3, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"YRM476", 0, 3, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"YRM476", 0, 3, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"YRM476", 0, 3, "sound_volume", 'b', "true", ""},   // safety key
    // Zemismart KES-606US-L4 backlight_mode
    {"KES-606US-L4", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"KES-606US-L4", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Zemismart ZMO-606-20A child_lock
    {"ZMO-606-20A", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"ZMO-606-20A", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Zemismart ZMO-606-P2 child_lock
    {"ZMO-606-P2", 0, 4, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"ZMO-606-P2", 0, 4, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Ewelink NAS-AB03B3 melody
    {"NAS-AB03B3", 0, 3, "melody", 'u', "0", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'u', "100", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'u', "127", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'u', "128", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'u', "255", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "0.5", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "1.5", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "2.25", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "2.5", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "2.75", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "2.96875", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "0.96875", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "1.03125", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "10.25", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "127.5", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 'f', "100", ""},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "1", "21202000"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "2", "21202001"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "3", "21202002"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "4", "21202003"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "5", "21202004"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "6", "21202005"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "7", "21202006"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "8", "21202007"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "9", "21202008"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "10", "21202009"},   // visible
    {"NAS-AB03B3", 0, 3, "melody", 's', "11", "2120200a"},   // visible
    // Candeo C-ZB-SSFS child_lock
    {"C-ZB-SSFS", 0, 2, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"C-ZB-SSFS", 0, 2, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Qa QAT42Z1 backlight_mode
    {"QAT42Z1", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z1", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Qa QAT42Z1H backlight_mode
    {"QAT42Z1H", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z1H", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Qa QAT42Z2 backlight_mode
    {"QAT42Z2", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z2", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Qa QAT42Z2H backlight_mode
    {"QAT42Z2H", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z2H", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Qa QAT42Z3 backlight_mode
    {"QAT42Z3", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z3", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Qa QAT42Z3H backlight_mode
    {"QAT42Z3H", 0, 2, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"QAT42Z3H", 0, 2, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Immax 07752L child_lock
    {"07752L", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"07752L", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Amina Distribution AS amina S single_phase
    {"amina S", 0, 3, "single_phase", 'b', "true", "05002001"},   // house rule: on = enable
    {"amina S", 0, 3, "single_phase", 'b', "false", "05002000"},   // house rule: off = disable
    // Amina Distribution AS amina S offline_single_phase
    {"amina S", 0, 5, "offline_single_phase", 'b', "true", "07002001"},   // house rule: on = enable
    {"amina S", 0, 5, "offline_single_phase", 'b', "false", "07002000"},   // house rule: off = disable
    // Amina Distribution AS amina S enable_offline
    {"amina S", 0, 7, "enable_offline", 'b', "true", "09002001"},   // house rule: on = enable
    {"amina S", 0, 7, "enable_offline", 'b', "false", "09002000"},   // house rule: off = disable
    // Atlantic GW003-AS-IN-TE-FC swing_mode
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'b', "true", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'b', "false", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "0", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "1", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "2", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "5", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "100", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "127", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "128", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'u', "255", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "0.5", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "1.5", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "2.25", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "2.5", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "2.75", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "2.96875", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "0.96875", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "1.03125", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "10.25", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "127.5", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "1", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 'f', "100", ""},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 's', "on", "74421001"},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 's', "ON", "74421001"},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 's', "off", "74421000"},   // visible
    {"GW003-AS-IN-TE-FC", 0, 5, "swing_mode", 's', "OFF", "74421000"},   // visible
    // Atlantic 100040070400 window_detection
    {"100040070400", 0, 3, "window_detection", 'b', "true", "8a421001"},   // house rule: on = ON
    {"100040070400", 0, 3, "window_detection", 'b', "false", "8a421000"},   // house rule: off = OFF
    // Atlantic 100050072300 window_detection
    {"100050072300", 0, 3, "window_detection", 'b', "true", "8a421001"},   // house rule: on = ON
    {"100050072300", 0, 3, "window_detection", 'b', "false", "8a421000"},   // house rule: off = OFF
    // Automaton AUT000069 child_lock
    {"AUT000069", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"AUT000069", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Bacchus Bacchus Water level meter invert_threshold
    {"Bacchus Water level meter", 0, 3, "invert_threshold", 'b', "true", "08f01001"},   // house rule: on = True
    {"Bacchus Water level meter", 0, 3, "invert_threshold", 'b', "false", "08f01000"},   // house rule: off = False
    // Bacchus Flower_Sensor_v4 smart_sleep
    {"Flower_Sensor_v4", 0, 3, "smart_sleep", 'b', "true", "05021001"},   // house rule: on = ON
    {"Flower_Sensor_v4", 0, 3, "smart_sleep", 'b', "false", "05021000"},   // house rule: off = OFF
    // Bacchus Flower_Sensor_v4 thermal_compensation
    {"Flower_Sensor_v4", 0, 4, "thermal_compensation", 'b', "true", "06021001"},   // house rule: on = ON
    {"Flower_Sensor_v4", 0, 4, "thermal_compensation", 'b', "false", "06021000"},   // house rule: off = OFF
    // Bacchus Water_Station beeper_on_leak
    {"Water_Station", 0, 7, "beeper_on_leak", 'b', "true", "05f01001"},   // house rule: on = ON
    {"Water_Station", 0, 7, "beeper_on_leak", 'b', "false", "05f01000"},   // house rule: off = OFF
    // Bticino 4411C/L4411C/N4411C/NT4411C led_in_dark
    {"4411C/L4411C/N4411C/NT4411C", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"4411C/L4411C/N4411C/NT4411C", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Bticino 4411C/L4411C/N4411C/NT4411C led_if_on
    {"4411C/L4411C/N4411C/NT4411C", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"4411C/L4411C/N4411C/NT4411C", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Bticino K4003C/L4003C/N4003C/NT4003C led_in_dark
    {"K4003C/L4003C/N4003C/NT4003C", 0, 0, "led_in_dark", 'b', "true", "01001001"},   // house rule: on = ON
    {"K4003C/L4003C/N4003C/NT4003C", 0, 0, "led_in_dark", 'b', "false", "01001000"},   // house rule: off = OFF
    // Bticino K4003C/L4003C/N4003C/NT4003C led_if_on
    {"K4003C/L4003C/N4003C/NT4003C", 0, 1, "led_if_on", 'b', "true", "02001001"},   // house rule: on = ON
    {"K4003C/L4003C/N4003C/NT4003C", 0, 1, "led_if_on", 'b', "false", "02001000"},   // house rule: off = OFF
    // Ctm CTM_MBD_Dim state
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "2", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "5", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "100", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "127", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "128", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'u', "255", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "0.5", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "1.5", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "2.25", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "2.5", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "2.75", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "2.96875", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "0.96875", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "1.03125", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "10.25", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "127.5", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'f', "100", ""},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 's', "ON", "01501001"},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 's', "on", "01501001"},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 's', "OFF", "01501000"},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 's', "off", "01501000"},   // visible
    {"CTM_MBD_Dim", 0, 3, "state", 'b', "true", "01501001"},   // house rule: on = ON
    {"CTM_MBD_Dim", 0, 3, "state", 'b', "false", "01501000"},   // house rule: off = OFF
    // Ctm MBD-S state
    {"MBD-S", 0, 2, "state", 'u', "2", ""},   // visible
    {"MBD-S", 0, 2, "state", 'u', "5", ""},   // visible
    {"MBD-S", 0, 2, "state", 'u', "100", ""},   // visible
    {"MBD-S", 0, 2, "state", 'u', "127", ""},   // visible
    {"MBD-S", 0, 2, "state", 'u', "128", ""},   // visible
    {"MBD-S", 0, 2, "state", 'u', "255", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "0.5", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "1.5", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "2.25", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "2.5", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "2.75", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "2.96875", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "0.96875", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "1.03125", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "10.25", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "127.5", ""},   // visible
    {"MBD-S", 0, 2, "state", 'f', "100", ""},   // visible
    {"MBD-S", 0, 2, "state", 's', "ON", "01501001"},   // visible
    {"MBD-S", 0, 2, "state", 's', "on", "01501001"},   // visible
    {"MBD-S", 0, 2, "state", 's', "OFF", "01501000"},   // visible
    {"MBD-S", 0, 2, "state", 's', "off", "01501000"},   // visible
    {"MBD-S", 0, 2, "state", 'b', "true", "01501001"},   // house rule: on = ON
    {"MBD-S", 0, 2, "state", 'b', "false", "01501000"},   // house rule: off = OFF
    // Ctm mTouch_Astro device_enabled
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "2", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "5", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "100", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "127", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "128", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "255", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "0.5", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "1.5", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "2.25", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "2.5", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "2.75", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "2.96875", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "0.96875", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "1.03125", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "10.25", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "127.5", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "100", ""},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 's', "ON", "01221001"},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 's', "on", "01221001"},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 's', "OFF", "01221000"},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 's', "off", "01221000"},   // visible
    {"mTouch_Astro", 0, 1, "device_enabled", 'b', "true", "01221001"},   // house rule: on = ON
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "1", "01221001"},   // house rule: on = ON
    {"mTouch_Astro", 0, 1, "device_enabled", 's', "1", "01221001"},   // house rule: on = ON
    {"mTouch_Astro", 0, 1, "device_enabled", 'f', "1", "01221001"},   // house rule: on = ON
    {"mTouch_Astro", 0, 1, "device_enabled", 'b', "false", "01221000"},   // house rule: off = OFF
    {"mTouch_Astro", 0, 1, "device_enabled", 'u', "0", "01221000"},   // house rule: off = OFF
    // Ctm mTouch_One system_mode
    {"mTouch_One", 0, 0, "system_mode", 'b', "true", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'b', "false", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "0", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "1", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "2", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "100", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "127", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "128", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "255", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "0.5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "1.5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "2.25", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "2.5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "2.75", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "2.96875", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "0.96875", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "1.03125", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "10.25", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "127.5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "1", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'f', "100", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "1", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "0", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "off", "06041000"},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "OFF", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "heat", "22042003"},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "HEAT", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "5", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "abc", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "ON", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "on", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "true", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Off", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "auto", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "AUTO", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Auto", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "cool", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "COOL", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Cool", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "3", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Heat", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "4", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "emergency_heating", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "EMERGENCY_HEATING", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Emergency_heating", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "precooling", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "PRECOOLING", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Precooling", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "6", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "fan_only", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "FAN_ONLY", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Fan_only", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "7", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "dry", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "DRY", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Dry", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "8", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "sleep", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "SLEEP", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Sleep", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 'u', "9", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "emergency heating", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "EMERGENCY HEATING", ""},   // dangerous
    {"mTouch_One", 0, 0, "system_mode", 's', "Emergency heating", ""},   // dangerous
    // Ctm mTouch_One display_text
    {"mTouch_One", 0, 4, "display_text", 's', "1", "0204420131"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "0", "0204420130"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "5", "0204420135"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "abc", "02044203616263"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "ON", "020442024f4e"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "on", "020442026f6e"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "OFF", "020442034f4646"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "off", "020442036f6666"},   // visible
    {"mTouch_One", 0, 4, "display_text", 's', "true", "0204420474727565"},   // visible
    // Ctm mTouch_One frost_guard
    {"mTouch_One", 0, 5, "frost_guard", 'u', "2", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'u', "5", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'u', "100", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'u', "127", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'u', "128", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'u', "255", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "0.5", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "1.5", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "2.25", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "2.5", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "2.75", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "2.96875", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "0.96875", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "1.03125", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "10.25", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "127.5", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 'f', "100", ""},   // dangerous
    {"mTouch_One", 0, 5, "frost_guard", 's', "ON", "12041001"},   // visible
    {"mTouch_One", 0, 5, "frost_guard", 's', "on", "12041001"},   // visible
    {"mTouch_One", 0, 5, "frost_guard", 's', "OFF", "12041000"},   // visible
    {"mTouch_One", 0, 5, "frost_guard", 's', "off", "12041000"},   // visible
    {"mTouch_One", 0, 5, "frost_guard", 'b', "true", "12041001"},   // house rule: on = ON
    {"mTouch_One", 0, 5, "frost_guard", 'b', "false", "12041000"},   // house rule: off = OFF
    // Ctm mTouch_One child_lock
    {"mTouch_One", 0, 6, "child_lock", 'u', "2", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'u', "5", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'u', "100", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'u', "127", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'u', "128", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'u', "255", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "0.5", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "1.5", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "2.25", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "2.5", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "2.75", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "2.96875", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "0.96875", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "1.03125", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "10.25", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "127.5", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 'f', "100", ""},   // dangerous
    {"mTouch_One", 0, 6, "child_lock", 's', "LOCK", "13041001"},   // visible
    {"mTouch_One", 0, 6, "child_lock", 's', "lock", "13041001"},   // visible
    {"mTouch_One", 0, 6, "child_lock", 's', "UNLOCK", "13041000"},   // visible
    {"mTouch_One", 0, 6, "child_lock", 's', "unlock", "13041000"},   // visible
    {"mTouch_One", 0, 6, "child_lock", 'b', "true", "13041001"},   // house rule: on = LOCK
    {"mTouch_One", 0, 6, "child_lock", 'b', "false", "13041000"},   // house rule: off = UNLOCK
    // CustomDevicesDiy LYWSD03MMC show_smiley
    {"LYWSD03MMC", 0, 1, "show_smiley", 'b', "true", "10001001"},   // house rule: on = SHOW
    {"LYWSD03MMC", 0, 1, "show_smiley", 'b', "false", "10001000"},   // house rule: off = HIDE
    // CustomDevicesDiy LYWSD03MMC enable_display
    {"LYWSD03MMC", 0, 2, "enable_display", 'b', "true", "11001001"},   // house rule: on = ON
    {"LYWSD03MMC", 0, 2, "enable_display", 'b', "false", "11001000"},   // house rule: off = OFF
    // MakeDIY MD-GATE-ZB1 pulse_duration
    {"MD-GATE-ZB1", 0, 2, "pulse_duration", 'b', "true", ""},   // visible
    {"MD-GATE-ZB1", 0, 2, "pulse_duration", 'b', "false", ""},   // visible
    {"MD-GATE-ZB1", 0, 2, "pulse_duration", 's', "1", ""},   // visible
    {"MD-GATE-ZB1", 0, 2, "pulse_duration", 's', "0", ""},   // visible
    {"MD-GATE-ZB1", 0, 2, "pulse_duration", 's', "5", ""},   // visible
    // Custom devices (DiY) AirWick_nRF52840 auto_interval_min
    {"AirWick_nRF52840", 0, 2, "auto_interval_min", 'u', "0", "0100210000"},   // visible
    {"AirWick_nRF52840", 0, 2, "auto_interval_min", 'f', "0.5", "0100210000"},   // visible
    {"AirWick_nRF52840", 0, 2, "auto_interval_min", 'f', "0.96875", "0100210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 reset_counter
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'b', "true", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'b', "false", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "0", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "1", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "2", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "100", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "127", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "128", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "255", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "256", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "3600", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "32767", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "32768", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "65535", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "65536", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "16777215", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "16777216", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "2147483647", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "4294967295", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'u', "4294967296", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-1", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-2", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-128", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-129", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-32768", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-32769", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-8388608", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-2147483648", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'i', "-2147483649", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "0.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "1.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "2.25", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "2.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "2.75", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "2.96875", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-2.96875", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "0.96875", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "1.03125", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-0.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-1.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-2.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-0.25", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-2.25", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "10.25", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "255.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "65535.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-128.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "127.5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "1", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "100", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 'f', "-3", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "1", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "0", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "5", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "abc", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "ON", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "on", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "OFF", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "off", "0e001001"},   // visible
    {"AirWick_nRF52840", 0, 4, "reset_counter", 's', "true", "0e001001"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_mon_enabled
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "2", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "100", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "127", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "128", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "255", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "256", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "3600", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "32767", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "32768", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "65535", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "65536", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "16777215", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "16777216", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "2147483647", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "4294967295", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'u', "4294967296", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-1", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-2", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-128", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-129", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-32768", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-32769", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-8388608", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-2147483648", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'i', "-2147483649", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "0.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "1.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "2.25", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "2.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "2.75", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "2.96875", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-2.96875", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "0.96875", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "1.03125", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-0.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-1.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-2.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-0.25", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-2.25", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "10.25", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "255.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "65535.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-128.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "127.5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "100", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'f', "-3", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 's', "5", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 's', "abc", "20001000"},   // visible
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 's', "true", "20001000"},   // dangerous
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'b', "true", "20001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 5, "program_mon_enabled", 'b', "false", "20001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_mon_interval_min
    {"AirWick_nRF52840", 0, 6, "program_mon_interval_min", 'u', "0", "2400210000"},   // visible
    {"AirWick_nRF52840", 0, 6, "program_mon_interval_min", 'f', "0.5", "2400210000"},   // visible
    {"AirWick_nRF52840", 0, 6, "program_mon_interval_min", 'f', "0.96875", "2400210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_tue_enabled
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "2", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "100", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "127", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "128", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "255", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "256", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "3600", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "32767", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "32768", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "65535", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "65536", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "16777215", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "16777216", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "2147483647", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "4294967295", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'u', "4294967296", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-1", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-2", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-128", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-129", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-32768", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-32769", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-8388608", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-2147483648", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'i', "-2147483649", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "0.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "1.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "2.25", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "2.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "2.75", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "2.96875", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-2.96875", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "0.96875", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "1.03125", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-0.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-1.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-2.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-0.25", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-2.25", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "10.25", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "255.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "65535.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-128.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "127.5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "100", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'f', "-3", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 's', "5", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 's', "abc", "28001000"},   // visible
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 's', "true", "28001000"},   // dangerous
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'b', "true", "28001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 7, "program_tue_enabled", 'b', "false", "28001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_tue_interval_min
    {"AirWick_nRF52840", 0, 8, "program_tue_interval_min", 'u', "0", "2c00210000"},   // visible
    {"AirWick_nRF52840", 0, 8, "program_tue_interval_min", 'f', "0.5", "2c00210000"},   // visible
    {"AirWick_nRF52840", 0, 8, "program_tue_interval_min", 'f', "0.96875", "2c00210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_wed_enabled
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "2", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "100", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "127", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "128", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "255", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "256", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "3600", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "32767", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "32768", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "65535", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "65536", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "16777215", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "16777216", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "2147483647", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "4294967295", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'u', "4294967296", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-1", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-2", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-128", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-129", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-32768", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-32769", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-8388608", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-2147483648", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'i', "-2147483649", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "0.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "1.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "2.25", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "2.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "2.75", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "2.96875", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-2.96875", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "0.96875", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "1.03125", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-0.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-1.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-2.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-0.25", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-2.25", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "10.25", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "255.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "65535.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-128.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "127.5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "100", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'f', "-3", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 's', "5", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 's', "abc", "30001000"},   // visible
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 's', "true", "30001000"},   // dangerous
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'b', "true", "30001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 9, "program_wed_enabled", 'b', "false", "30001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_wed_interval_min
    {"AirWick_nRF52840", 0, 10, "program_wed_interval_min", 'u', "0", "3400210000"},   // visible
    {"AirWick_nRF52840", 0, 10, "program_wed_interval_min", 'f', "0.5", "3400210000"},   // visible
    {"AirWick_nRF52840", 0, 10, "program_wed_interval_min", 'f', "0.96875", "3400210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_thu_enabled
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "2", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "100", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "127", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "128", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "255", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "256", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "3600", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "32767", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "32768", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "65535", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "65536", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "16777215", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "16777216", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "2147483647", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "4294967295", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'u', "4294967296", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-1", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-2", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-128", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-129", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-32768", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-32769", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-8388608", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-2147483648", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'i', "-2147483649", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "0.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "1.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "2.25", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "2.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "2.75", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "2.96875", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-2.96875", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "0.96875", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "1.03125", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-0.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-1.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-2.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-0.25", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-2.25", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "10.25", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "255.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "65535.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-128.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "127.5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "100", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'f', "-3", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 's', "5", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 's', "abc", "38001000"},   // visible
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 's', "true", "38001000"},   // dangerous
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'b', "true", "38001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 11, "program_thu_enabled", 'b', "false", "38001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_thu_interval_min
    {"AirWick_nRF52840", 0, 12, "program_thu_interval_min", 'u', "0", "3c00210000"},   // visible
    {"AirWick_nRF52840", 0, 12, "program_thu_interval_min", 'f', "0.5", "3c00210000"},   // visible
    {"AirWick_nRF52840", 0, 12, "program_thu_interval_min", 'f', "0.96875", "3c00210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_fri_enabled
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "2", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "100", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "127", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "128", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "255", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "256", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "3600", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "32767", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "32768", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "65535", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "65536", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "16777215", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "16777216", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "2147483647", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "4294967295", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'u', "4294967296", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-1", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-2", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-128", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-129", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-32768", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-32769", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-8388608", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-2147483648", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'i', "-2147483649", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "0.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "1.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "2.25", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "2.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "2.75", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "2.96875", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-2.96875", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "0.96875", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "1.03125", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-0.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-1.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-2.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-0.25", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-2.25", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "10.25", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "255.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "65535.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-128.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "127.5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "100", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'f', "-3", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 's', "5", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 's', "abc", "40001000"},   // visible
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 's', "true", "40001000"},   // dangerous
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'b', "true", "40001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 13, "program_fri_enabled", 'b', "false", "40001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_fri_interval_min
    {"AirWick_nRF52840", 0, 14, "program_fri_interval_min", 'u', "0", "4400210000"},   // visible
    {"AirWick_nRF52840", 0, 14, "program_fri_interval_min", 'f', "0.5", "4400210000"},   // visible
    {"AirWick_nRF52840", 0, 14, "program_fri_interval_min", 'f', "0.96875", "4400210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_sat_enabled
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "2", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "100", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "127", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "128", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "255", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "256", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "3600", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "32767", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "32768", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "65535", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "65536", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "16777215", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "16777216", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "2147483647", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "4294967295", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'u', "4294967296", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-1", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-2", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-128", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-129", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-32768", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-32769", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-8388608", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-2147483648", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'i', "-2147483649", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "0.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "1.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "2.25", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "2.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "2.75", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "2.96875", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-2.96875", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "0.96875", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "1.03125", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-0.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-1.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-2.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-0.25", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-2.25", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "10.25", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "255.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "65535.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-128.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "127.5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "100", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'f', "-3", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 's', "5", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 's', "abc", "48001000"},   // visible
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 's', "true", "48001000"},   // dangerous
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'b', "true", "48001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 15, "program_sat_enabled", 'b', "false", "48001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_sat_interval_min
    {"AirWick_nRF52840", 0, 16, "program_sat_interval_min", 'u', "0", "4c00210000"},   // visible
    {"AirWick_nRF52840", 0, 16, "program_sat_interval_min", 'f', "0.5", "4c00210000"},   // visible
    {"AirWick_nRF52840", 0, 16, "program_sat_interval_min", 'f', "0.96875", "4c00210000"},   // visible
    // Custom devices (DiY) AirWick_nRF52840 program_sun_enabled
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "2", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "100", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "127", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "128", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "255", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "256", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "3600", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "32767", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "32768", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "65535", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "65536", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "16777215", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "16777216", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "2147483647", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "4294967295", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'u', "4294967296", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-1", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-2", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-128", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-129", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-32768", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-32769", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-8388608", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-2147483648", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'i', "-2147483649", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "0.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "1.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "2.25", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "2.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "2.75", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "2.96875", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-2.96875", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "0.96875", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "1.03125", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-0.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-1.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-2.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-0.25", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-2.25", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "10.25", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "255.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "65535.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-128.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "127.5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "100", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'f', "-3", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 's', "5", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 's', "abc", "50001000"},   // visible
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 's', "true", "50001000"},   // dangerous
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'b', "true", "50001001"},   // house rule: on = ON
    {"AirWick_nRF52840", 0, 17, "program_sun_enabled", 'b', "false", "50001000"},   // house rule: off = OFF
    // Custom devices (DiY) AirWick_nRF52840 program_sun_interval_min
    {"AirWick_nRF52840", 0, 18, "program_sun_interval_min", 'u', "0", "5400210000"},   // visible
    {"AirWick_nRF52840", 0, 18, "program_sun_interval_min", 'f', "0.5", "5400210000"},   // visible
    {"AirWick_nRF52840", 0, 18, "program_sun_interval_min", 'f', "0.96875", "5400210000"},   // visible
    // Danfoss 014G2461 thermostat_orientation
    {"014G2461", 0, 9, "thermostat_orientation", 'b', "true", "14401001"},   // house rule: on = vertical
    {"014G2461", 0, 9, "thermostat_orientation", 'b', "false", "14401000"},   // house rule: off = horizontal
    // Danfoss 014G2461 viewing_direction
    {"014G2461", 0, 10, "viewing_direction", 'b', "true", "00403001"},   // house rule: on = upside-down
    {"014G2461", 0, 10, "viewing_direction", 'b', "false", "00403000"},   // house rule: off = normal
    // Diyruz DIYRuZ_FreePad switch_actions
    {"DIYRuZ_FreePad", 0, 1, "switch_actions", 'b', "true", ""},   // visible
    {"DIYRuZ_FreePad", 0, 1, "switch_actions", 'b', "false", ""},   // visible
    // Diyruz FreePad_LeTV_8 switch_actions
    {"FreePad_LeTV_8", 0, 1, "switch_actions", 'b', "true", ""},   // visible
    {"FreePad_LeTV_8", 0, 1, "switch_actions", 'b', "false", ""},   // visible
    // Diyruz DIYRuZ_Zintercom mode
    {"DIYRuZ_Zintercom", 0, 0, "mode", 'b', "true", ""},   // visible
    {"DIYRuZ_Zintercom", 0, 0, "mode", 'b', "false", ""},   // visible
    // Diyruz DIYRuZ_Zintercom sound
    {"DIYRuZ_Zintercom", 0, 1, "sound", 'b', "true", "52001001"},   // house rule: on = ON
    {"DIYRuZ_Zintercom", 0, 1, "sound", 'b', "false", "52001000"},   // house rule: off = OFF
    // Diyruz DIYRuZ_AirSense led_feedback
    {"DIYRuZ_AirSense", 0, 0, "led_feedback", 'b', "true", "03021001"},   // house rule: on = ON
    {"DIYRuZ_AirSense", 0, 0, "led_feedback", 'b', "false", "03021000"},   // house rule: off = OFF
    // Diyruz DIYRuZ_AirSense enable_abc
    {"DIYRuZ_AirSense", 0, 1, "enable_abc", 'b', "true", "02021001"},   // house rule: on = ON
    {"DIYRuZ_AirSense", 0, 1, "enable_abc", 'b', "false", "02021000"},   // house rule: off = OFF
    // Easyaccess EasyCode903G2.1 sound_volume
    {"EasyCode903G2.1", 0, 1, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"EasyCode903G2.1", 0, 1, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"EasyCode903G2.1", 0, 1, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"EasyCode903G2.1", 0, 1, "sound_volume", 'b', "true", ""},   // safety key
    // Easyiot ZB-MPL01 child_safety_lock
    {"ZB-MPL01", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-MPL01", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Easyiot ZB-SW01_easyiot child_safety_lock
    {"ZB-SW01_easyiot", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW01_easyiot", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Easyiot ZB-SW01_easyiot switch_mode
    {"ZB-SW01_easyiot", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW01_easyiot", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Easyiot ZB-SW02_easyiot child_safety_lock
    {"ZB-SW02_easyiot", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW02_easyiot", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Easyiot ZB-SW02_easyiot switch_mode
    {"ZB-SW02_easyiot", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW02_easyiot", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Easyiot ZB-SW03_easyiot child_safety_lock
    {"ZB-SW03_easyiot", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW03_easyiot", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Easyiot ZB-SW03_easyiot switch_mode
    {"ZB-SW03_easyiot", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW03_easyiot", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Easyiot ZB-SW04_easyiot child_safety_lock
    {"ZB-SW04_easyiot", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW04_easyiot", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Easyiot ZB-SW04_easyiot switch_mode
    {"ZB-SW04_easyiot", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW04_easyiot", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Lerlink ZB-SW01_Lerlink child_safety_lock
    {"ZB-SW01_Lerlink", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW01_Lerlink", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Lerlink ZB-SW01_Lerlink switch_mode
    {"ZB-SW01_Lerlink", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW01_Lerlink", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Lerlink ZB-SW02_Lerlink child_safety_lock
    {"ZB-SW02_Lerlink", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW02_Lerlink", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Lerlink ZB-SW02_Lerlink switch_mode
    {"ZB-SW02_Lerlink", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW02_Lerlink", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Lerlink ZB-SW03_Lerlink child_safety_lock
    {"ZB-SW03_Lerlink", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW03_Lerlink", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Lerlink ZB-SW03_Lerlink switch_mode
    {"ZB-SW03_Lerlink", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW03_Lerlink", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Lerlink ZB-SW04_Lerlink child_safety_lock
    {"ZB-SW04_Lerlink", 0, 2, "child_safety_lock", 'b', "true", "10801001"},   // house rule: on = ON
    {"ZB-SW04_Lerlink", 0, 2, "child_safety_lock", 'b', "false", "10801000"},   // house rule: off = OFF
    // Lerlink ZB-SW04_Lerlink switch_mode
    {"ZB-SW04_Lerlink", 0, 3, "switch_mode", 'b', "true", "11801001"},   // house rule: on = ON
    {"ZB-SW04_Lerlink", 0, 3, "switch_mode", 'b', "false", "11801000"},   // house rule: off = OFF
    // Elko 4523430 system_mode
    {"4523430", 0, 1, "system_mode", 'b', "true", "06041000"},   // dangerous
    // Elko 4523430 local_temperature_calibration
    {"4523430", 0, 2, "local_temperature_calibration", 'b', "true", "1704280a"},   // visible
    {"4523430", 0, 2, "local_temperature_calibration", 'b', "false", "17042800"},   // visible
    {"4523430", 0, 2, "local_temperature_calibration", 's', "1", "1704280a"},   // visible
    {"4523430", 0, 2, "local_temperature_calibration", 's', "0", "17042800"},   // visible
    {"4523430", 0, 2, "local_temperature_calibration", 's', "5", "17042832"},   // visible
    {"4523430", 0, 2, "local_temperature_calibration", 's', "abc", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 's', "ON", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 's', "on", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 's', "OFF", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 's', "off", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 's', "true", ""},   // owner-ruling-elko (2026-12-09): a word is refused; z2m writes NaN as 0x80 (-12.8 °C)
    {"4523430", 0, 2, "local_temperature_calibration", 'u', "100", ""},   // safety key
    // Elko 4523430 frost_guard
    {"4523430", 0, 8, "frost_guard", 'b', "true", "12041000"},   // dangerous
    // Elko 4523430 child_lock
    {"4523430", 0, 9, "child_lock", 'b', "true", "13041001"},   // house rule: on = lock
    {"4523430", 0, 9, "child_lock", 'b', "false", "13041000"},   // house rule: off = unlock
    // Fantem ZB003-X sensitivity
    {"ZB003-X", 0, 1, "sensitivity", 'u', "256", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "3600", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "32767", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "32768", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "65535", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "65536", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "16777215", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "16777216", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "2147483647", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "4294967295", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'u', "4294967296", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-1", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-2", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-128", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-129", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-32768", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-32769", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-8388608", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-2147483648", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'i', "-2147483649", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-2.96875", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-0.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-1.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-2.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-0.25", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-2.25", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "255.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "65535.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-128.5", "13002000"},   // visible
    {"ZB003-X", 0, 1, "sensitivity", 'f', "-3", "13002000"},   // visible
    // Fantem ZB003-X keep_time
    {"ZB003-X", 0, 2, "keep_time", 'b', "true", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'b', "false", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "1", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "2", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "100", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "127", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "128", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "255", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "256", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "3600", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "32767", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "32768", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "65535", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "65536", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "16777215", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "16777216", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "2147483647", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "4294967295", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "4294967296", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-1", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-2", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-128", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-129", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-32768", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-32769", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-8388608", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-2147483648", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'i', "-2147483649", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "0.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "1.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "2.25", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "2.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "2.75", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "2.96875", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-2.96875", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "0.96875", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "1.03125", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-0.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-1.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-2.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-0.25", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-2.25", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "10.25", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "255.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "65535.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-128.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "127.5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "1", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "100", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'f', "-3", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "1", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "5", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "abc", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "ON", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "on", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "OFF", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "off", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 's', "true", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "3", "01f02000"},   // visible
    {"ZB003-X", 0, 2, "keep_time", 'u', "4", "01f02000"},   // visible
    // Futurehome Charge auto_charge
    {"Charge", 0, 4, "auto_charge", 'b', "true", "0cef2001"},   // house rule: on = ON
    {"Charge", 0, 4, "auto_charge", 'b', "false", "0cef2000"},   // house rule: off = OFF
    // Futurehome Charge plug_locked_permanently
    {"Charge", 0, 7, "plug_locked_permanently", 'b', "true", "25003002"},   // house rule: on = LOCK
    {"Charge", 0, 7, "plug_locked_permanently", 'b', "false", "25003000"},   // house rule: off = UNLOCK
    // HeimgardTechnologies HC-SLM-1 sound_volume
    {"HC-SLM-1", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"HC-SLM-1", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"HC-SLM-1", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"HC-SLM-1", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // HeimgardTechnologies HT-SLM-2 sound_volume
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "off", "24002000"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "OFF", "24002000"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "low", "24002001"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "LOW", "24002001"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "medium", "24002002"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "MEDIUM", "24002002"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "high", "24002003"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "HIGH", "24002003"},   // visible
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "silent_mode", ""},   // dangerous
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "low_volume", ""},   // dangerous
    {"HT-SLM-2", 0, 2, "sound_volume", 's', "high_volume", ""},   // dangerous
    {"HT-SLM-2", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // HeimgardTechnologies HT-SLM-3 sound_volume
    {"HT-SLM-3", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"HT-SLM-3", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"HT-SLM-3", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"HT-SLM-3", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // HzcElectric T000R_ZG frost
    {"T000R_ZG", 0, 4, "frost", 'b', "true", "01801001"},   // house rule: on = ON
    {"T000R_ZG", 0, 4, "frost", 'b', "false", "01801000"},   // house rule: off = OFF
    // HzcElectric T000R_ZG keypad_lockout
    {"T000R_ZG", 0, 6, "keypad_lockout", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"T000R_ZG", 0, 6, "keypad_lockout", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // HzcElectric T000R_ZG auto_time
    {"T000R_ZG", 0, 9, "auto_time", 'b', "true", "04801001"},   // house rule: on = ON
    {"T000R_ZG", 0, 9, "auto_time", 'b', "false", "04801000"},   // house rule: off = OFF
    // HzcElectric T000R_ZG value_switch
    {"T000R_ZG", 0, 10, "value_switch", 'b', "true", "01001001"},   // house rule: on = ON
    {"T000R_ZG", 0, 10, "value_switch", 'b', "false", "01001000"},   // house rule: off = OFF
    // HzcElectric T000R_ZG scale_switch
    {"T000R_ZG", 0, 13, "scale_switch", 'b', "true", "04001001"},   // house rule: on = ON
    {"T000R_ZG", 0, 13, "scale_switch", 'b', "false", "04001000"},   // house rule: off = OFF
    // HzcElectric T000R_ZG boost_switch
    {"T000R_ZG", 0, 14, "boost_switch", 'b', "true", "05001001"},   // house rule: on = ON
    {"T000R_ZG", 0, 14, "boost_switch", 'b', "false", "05001000"},   // house rule: off = OFF
    // HzcElectric T000R_ZG window_check
    {"T000R_ZG", 0, 17, "window_check", 'b', "true", "00001001"},   // house rule: on = ON
    {"T000R_ZG", 0, 17, "window_check", 'b', "false", "00001000"},   // house rule: off = OFF
    // Inovelli VZM30-SN loadLevelIndicatorTimeout
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "256", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "3600", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32767", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32768", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65535", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65536", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777215", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777216", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "2147483647", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967295", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967296", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-1", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-128", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-129", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32768", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32769", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-8388608", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483648", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483649", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.96875", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-1.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.25", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.25", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "255.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "65535.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-128.5", "11002000"},   // visible
    {"VZM30-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-3", "11002000"},   // visible
    // Inovelli VZM30-SN buttonDelay
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "256", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "3600", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "32767", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "32768", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "65535", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "65536", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "16777215", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "16777216", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "2147483647", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "4294967295", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'u', "4294967296", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-1", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-2", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-128", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-129", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-32768", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-32769", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-8388608", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-2147483648", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'i', "-2147483649", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-2.96875", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-0.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-1.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-2.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-0.25", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-2.25", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "255.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "65535.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-128.5", "32002000"},   // visible
    {"VZM30-SN", 0, 15, "buttonDelay", 'f', "-3", "32002000"},   // visible
    // Inovelli VZM30-SN singleTapBehavior
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "256", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "3600", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "32767", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "32768", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "65535", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "65536", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "16777215", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "16777216", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "2147483647", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "4294967295", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'u', "4294967296", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-1", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-2", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-128", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-129", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-32768", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-32769", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-8388608", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-2147483648", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'i', "-2147483649", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-2.96875", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-0.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-1.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-2.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-0.25", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-2.25", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "255.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "65535.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-128.5", "78002000"},   // visible
    {"VZM30-SN", 0, 25, "singleTapBehavior", 'f', "-3", "78002000"},   // visible
    // Inovelli VZM30-SN fanControlMode
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "256", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "3600", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "32767", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "32768", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "65535", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "65536", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "16777215", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "16777216", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "2147483647", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "4294967295", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'u', "4294967296", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-1", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-2", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-128", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-129", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-32768", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-32769", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-8388608", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-2147483648", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'i', "-2147483649", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-2.96875", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-0.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-1.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-2.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-0.25", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-2.25", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "255.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "65535.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-128.5", "82002000"},   // visible
    {"VZM30-SN", 0, 26, "fanControlMode", 'f', "-3", "82002000"},   // visible
    // Inovelli VZM31-SN loadLevelIndicatorTimeout
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "256", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "3600", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32767", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32768", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65535", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65536", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777215", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777216", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "2147483647", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967295", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967296", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-1", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-128", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-129", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32768", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32769", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-8388608", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483648", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483649", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.96875", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-1.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.25", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.25", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "255.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "65535.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-128.5", "11002000"},   // visible
    {"VZM31-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-3", "11002000"},   // visible
    // Inovelli VZM31-SN switchType
    {"VZM31-SN", 0, 14, "switchType", 'u', "256", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "3600", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "32767", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "32768", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "65535", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "65536", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "16777215", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "16777216", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "2147483647", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "4294967295", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'u', "4294967296", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-1", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-2", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-128", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-129", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-32768", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-32769", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-8388608", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-2147483648", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'i', "-2147483649", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-2.96875", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-0.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-1.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-2.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-0.25", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-2.25", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "255.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "65535.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-128.5", "16002000"},   // visible
    {"VZM31-SN", 0, 14, "switchType", 'f', "-3", "16002000"},   // visible
    // Inovelli VZM31-SN buttonDelay
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "256", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "3600", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "32767", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "32768", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "65535", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "65536", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "16777215", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "16777216", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "2147483647", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "4294967295", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'u', "4294967296", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-1", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-2", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-128", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-129", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-32768", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-32769", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-8388608", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-2147483648", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'i', "-2147483649", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-2.96875", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-0.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-1.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-2.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-0.25", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-2.25", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "255.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "65535.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-128.5", "32002000"},   // visible
    {"VZM31-SN", 0, 15, "buttonDelay", 'f', "-3", "32002000"},   // visible
    // Inovelli VZM31-SN singleTapBehavior
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "256", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "3600", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "32767", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "32768", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "65535", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "65536", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "16777215", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "16777216", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "2147483647", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "4294967295", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'u', "4294967296", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-1", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-2", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-128", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-129", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-32768", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-32769", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-8388608", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-2147483648", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'i', "-2147483649", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-2.96875", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-0.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-1.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-2.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-0.25", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-2.25", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "255.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "65535.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-128.5", "78002000"},   // visible
    {"VZM31-SN", 0, 25, "singleTapBehavior", 'f', "-3", "78002000"},   // visible
    // Inovelli VZM31-SN fanControlMode
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "256", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "3600", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "32767", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "32768", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "65535", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "65536", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "16777215", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "16777216", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "2147483647", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "4294967295", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'u', "4294967296", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-1", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-2", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-128", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-129", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-32768", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-32769", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-8388608", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-2147483648", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'i', "-2147483649", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-2.96875", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-0.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-1.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-2.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-0.25", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-2.25", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "255.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "65535.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-128.5", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 'f', "-3", "82002000"},   // visible
    {"VZM31-SN", 0, 26, "fanControlMode", 's', "Toggle", "82002003"},   // dangerous
    // Inovelli VZM32-SN loadLevelIndicatorTimeout
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "256", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "3600", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32767", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32768", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65535", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65536", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777215", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777216", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "2147483647", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967295", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967296", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-1", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-128", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-129", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32768", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32769", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-8388608", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483648", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483649", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.96875", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-1.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.25", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.25", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "255.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "65535.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-128.5", "11002000"},   // visible
    {"VZM32-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-3", "11002000"},   // visible
    // Inovelli VZM32-SN buttonDelay
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "256", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "3600", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "32767", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "32768", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "65535", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "65536", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "16777215", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "16777216", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "2147483647", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "4294967295", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'u', "4294967296", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-1", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-2", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-128", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-129", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-32768", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-32769", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-8388608", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-2147483648", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'i', "-2147483649", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-2.96875", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-0.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-1.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-2.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-0.25", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-2.25", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "255.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "65535.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-128.5", "32002000"},   // visible
    {"VZM32-SN", 0, 15, "buttonDelay", 'f', "-3", "32002000"},   // visible
    // Inovelli VZM32-SN singleTapBehavior
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "256", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "3600", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "32767", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "32768", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "65535", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "65536", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "16777215", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "16777216", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "2147483647", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "4294967295", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'u', "4294967296", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-1", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-2", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-128", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-129", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-32768", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-32769", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-8388608", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-2147483648", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'i', "-2147483649", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-2.96875", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-0.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-1.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-2.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-0.25", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-2.25", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "255.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "65535.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-128.5", "78002000"},   // visible
    {"VZM32-SN", 0, 25, "singleTapBehavior", 'f', "-3", "78002000"},   // visible
    // Inovelli VZM32-SN fanControlMode
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "256", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "3600", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "32767", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "32768", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "65535", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "65536", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "16777215", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "16777216", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "2147483647", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "4294967295", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'u', "4294967296", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-1", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-2", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-128", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-129", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-32768", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-32769", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-8388608", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-2147483648", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'i', "-2147483649", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-2.96875", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-0.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-1.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-2.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-0.25", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-2.25", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "255.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "65535.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-128.5", "82002000"},   // visible
    {"VZM32-SN", 0, 26, "fanControlMode", 'f', "-3", "82002000"},   // visible
    // Inovelli VZM32-SN otaImageType
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "256", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "3600", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "32767", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "32768", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "65535", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "65536", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "16777215", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "16777216", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "2147483647", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "4294967295", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'u', "4294967296", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-1", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-2", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-128", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-129", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-32768", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-32769", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-8388608", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-2147483648", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'i', "-2147483649", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-2.96875", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-0.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-1.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-2.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-0.25", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-2.25", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "255.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "65535.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-128.5", "22002000"},   // visible
    {"VZM32-SN", 0, 77, "otaImageType", 'f', "-3", "22002000"},   // visible
    // Inovelli VZM32-SN mmwaveControlWiredDevice
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "256", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "3600", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "32767", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "32768", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "65535", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "65536", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "16777215", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "16777216", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "2147483647", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "4294967295", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'u', "4294967296", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-1", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-2", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-128", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-129", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-32768", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-32769", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-8388608", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-2147483648", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'i', "-2147483649", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-2.96875", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-0.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-1.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-2.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-0.25", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-2.25", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "255.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "65535.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-128.5", "6e002000"},   // visible
    {"VZM32-SN", 0, 78, "mmwaveControlWiredDevice", 'f', "-3", "6e002000"},   // visible
    // Inovelli VZM32-SN mmWaveRoomSizePreset
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "256", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "3600", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "32767", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "32768", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "65535", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "65536", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "16777215", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "16777216", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "2147483647", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "4294967295", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'u', "4294967296", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-1", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-2", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-128", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-129", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-32768", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-32769", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-8388608", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-2147483648", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'i', "-2147483649", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-2.96875", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-0.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-1.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-2.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-0.25", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-2.25", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "255.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "65535.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-128.5", "75002000"},   // visible
    {"VZM32-SN", 0, 79, "mmWaveRoomSizePreset", 'f', "-3", "75002000"},   // visible
    // Inovelli VZM32-SN mmWaveDetectSensitivity
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "256", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "3600", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "32767", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "32768", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "65535", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "65536", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "16777215", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "16777216", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "2147483647", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "4294967295", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'u', "4294967296", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-1", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-2", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-128", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-129", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-32768", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-32769", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-8388608", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-2147483648", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'i', "-2147483649", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-2.96875", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-0.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-1.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-2.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-0.25", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-2.25", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "255.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "65535.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-128.5", "70002000"},   // visible
    {"VZM32-SN", 0, 81, "mmWaveDetectSensitivity", 'f', "-3", "70002000"},   // visible
    // Inovelli VZM32-SN mmWaveDetectTrigger
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "256", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "3600", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "32767", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "32768", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "65535", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "65536", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "16777215", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "16777216", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "2147483647", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "4294967295", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'u', "4294967296", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-1", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-2", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-128", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-129", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-32768", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-32769", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-8388608", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-2147483648", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'i', "-2147483649", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-2.96875", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-0.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-1.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-2.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-0.25", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-2.25", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "255.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "65535.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-128.5", "71002000"},   // visible
    {"VZM32-SN", 0, 82, "mmWaveDetectTrigger", 'f', "-3", "71002000"},   // visible
    // Inovelli VZM35-SN loadLevelIndicatorTimeout
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "256", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "3600", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32767", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "32768", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65535", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "65536", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777215", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "16777216", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "2147483647", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967295", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'u', "4294967296", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-1", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-128", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-129", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32768", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-32769", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-8388608", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483648", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'i', "-2147483649", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.96875", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-1.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-0.25", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-2.25", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "255.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "65535.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-128.5", "11002000"},   // visible
    {"VZM35-SN", 0, 13, "loadLevelIndicatorTimeout", 'f', "-3", "11002000"},   // visible
    // Inovelli VZM35-SN buttonDelay
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "256", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "3600", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "32767", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "32768", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "65535", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "65536", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "16777215", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "16777216", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "2147483647", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "4294967295", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'u', "4294967296", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-1", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-2", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-128", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-129", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-32768", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-32769", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-8388608", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-2147483648", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'i', "-2147483649", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-2.96875", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-0.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-1.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-2.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-0.25", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-2.25", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "255.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "65535.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-128.5", "32002000"},   // visible
    {"VZM35-SN", 0, 15, "buttonDelay", 'f', "-3", "32002000"},   // visible
    // Inovelli VZM35-SN singleTapBehavior
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "256", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "3600", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "32767", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "32768", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "65535", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "65536", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "16777215", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "16777216", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "2147483647", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "4294967295", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'u', "4294967296", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-1", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-2", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-128", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-129", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-32768", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-32769", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-8388608", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-2147483648", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'i', "-2147483649", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-2.96875", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-0.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-1.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-2.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-0.25", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-2.25", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "255.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "65535.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-128.5", "78002000"},   // visible
    {"VZM35-SN", 0, 25, "singleTapBehavior", 'f', "-3", "78002000"},   // visible
    // Inovelli VZM35-SN fanControlMode
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "256", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "3600", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "32767", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "32768", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "65535", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "65536", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "16777215", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "16777216", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "2147483647", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "4294967295", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'u', "4294967296", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-1", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-2", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-128", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-129", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-32768", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-32769", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-8388608", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-2147483648", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'i', "-2147483649", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-2.96875", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-0.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-1.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-2.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-0.25", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-2.25", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "255.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "65535.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-128.5", "82002000"},   // visible
    {"VZM35-SN", 0, 26, "fanControlMode", 'f', "-3", "82002000"},   // visible
    // KMPCIL KMPCIL_RES005 state
    {"KMPCIL_RES005", 0, 0, "state", 'u', "2", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'u', "5", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'u', "100", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'u', "127", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'u', "128", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'u', "255", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "0.5", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "1.5", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "2.25", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "2.5", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "2.75", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "2.96875", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "0.96875", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "1.03125", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "10.25", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "127.5", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'f', "100", ""},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 's', "ON", "55001001"},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 's', "on", "55001001"},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 's', "OFF", "55001000"},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 's', "off", "55001000"},   // visible
    {"KMPCIL_RES005", 0, 0, "state", 'b', "true", "55001001"},   // house rule: on = ON
    {"KMPCIL_RES005", 0, 0, "state", 'b', "false", "55001000"},   // house rule: off = OFF
    // Leviton DG3HL-1BW ballast_minimum_level
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 'b', "true", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "1", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "5", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "abc", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "ON", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "on", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "OFF", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "off", ""},   // visible
    {"DG3HL-1BW", 0, 3, "ballast_minimum_level", 's', "true", ""},   // visible
    // Leviton DG3HL-1BW ballast_maximum_level
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 'b', "true", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "1", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "5", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "abc", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "ON", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "on", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "OFF", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "off", ""},   // visible
    {"DG3HL-1BW", 0, 4, "ballast_maximum_level", 's', "true", ""},   // visible
    // Leviton DG3HL-1BW ballast_power_on_level
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 'b', "true", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 'b', "false", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 'u', "255", "120020ff"},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "1", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "0", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "5", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "abc", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "ON", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "on", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "OFF", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "off", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 's', "true", ""},   // visible
    {"DG3HL-1BW", 0, 5, "ballast_power_on_level", 'f', "254.5", "120020fe"},   // visible
    // Lonsonho TS130F_dual calibration
    {"TS130F_dual", 0, 1, "calibration", 'b', "true", "01f03000"},   // house rule: on = ON
    {"TS130F_dual", 0, 1, "calibration", 'b', "false", "01f03001"},   // house rule: off = OFF
    // Lonsonho TS130F_dual calibration_time
    {"TS130F_dual", 0, 2, "calibration_time", 's', "1", ""},   // visible
    {"TS130F_dual", 0, 2, "calibration_time", 's', "0", ""},   // visible
    {"TS130F_dual", 0, 2, "calibration_time", 's', "5", ""},   // visible
    // Lonsonho TS130F_dual motor_reversal
    {"TS130F_dual", 0, 3, "motor_reversal", 'b', "true", "02f03001"},   // house rule: on = ON
    {"TS130F_dual", 0, 3, "motor_reversal", 'b', "false", "02f03000"},   // house rule: off = OFF
    // Lupus LS12136 child_lock
    {"LS12136", 0, 3, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"LS12136", 0, 3, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Lytko L101Z-DBI min_setpoint_deadband
    {"L101Z-DBI", 0, 4, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Z-DBN min_setpoint_deadband
    {"L101Z-DBN", 0, 4, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Z-DLN min_setpoint_deadband
    {"L101Z-DLN", 0, 3, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Z-SBI min_setpoint_deadband
    {"L101Z-SBI", 0, 4, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Z-SBN min_setpoint_deadband
    {"L101Z-SBN", 0, 4, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Z-SLN min_setpoint_deadband
    {"L101Z-SLN", 0, 3, "min_setpoint_deadband", 's', "1", "1900280a"},   // visible
    // Lytko L101Ze-DBN child_lock
    {"L101Ze-DBN", 0, 7, "child_lock", 'b', "true", "01003001"},   // house rule: on = lock
    {"L101Ze-DBN", 0, 7, "child_lock", 'b', "false", "01003000"},   // house rule: off = unlock
    // Lytko L101Ze-SBN child_lock
    {"L101Ze-SBN", 0, 6, "child_lock", 'b', "true", "01003001"},   // house rule: on = lock
    {"L101Ze-SBN", 0, 6, "child_lock", 'b', "false", "01003000"},   // house rule: off = unlock
    // Lytko L101Ze-SMN child_lock
    {"L101Ze-SMN", 0, 6, "child_lock", 'b', "true", "01003001"},   // house rule: on = lock
    {"L101Ze-SMN", 0, 6, "child_lock", 'b', "false", "01003000"},   // house rule: off = unlock
    // Makegood MG-GPO01 child_lock
    {"MG-GPO01", 0, 4, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"MG-GPO01", 0, 4, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Netica FRZ1 use_remote_temperature
    {"FRZ1", 0, 7, "use_remote_temperature", 'b', "true", "01401001"},   // house rule: on = ON
    {"FRZ1", 0, 7, "use_remote_temperature", 'b', "false", "01401000"},   // house rule: off = OFF
    // Niko 170-33505/170-34605 child_lock
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "5", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "abc", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "ON", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "on", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "OFF", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "off", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "true", "01012001"},   // visible
    {"170-33505/170-34605", 0, 1, "child_lock", 'b', "true", "01012000"},   // house rule: on = LOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 'u', "1", "01012000"},   // house rule: on = LOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "1", "01012000"},   // house rule: on = LOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 'f', "1", "01012000"},   // house rule: on = LOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 'b', "false", "01012001"},   // house rule: off = UNLOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 'u', "0", "01012001"},   // house rule: off = UNLOCK
    {"170-33505/170-34605", 0, 1, "child_lock", 's', "LOCK", "01012000"},   // safety key
    {"170-33505/170-34605", 0, 1, "child_lock", 'u', "2", ""},   // safety key
    // Niko 552-721X1 led_state
    {"552-721X1", 0, 5, "led_state", 'b', "true", "05011801"},   // house rule: on = ON
    {"552-721X1", 0, 5, "led_state", 'b', "false", "05011800"},   // house rule: off = OFF
    // Nodon SIN-4-RS-20 calibration_auto_adjust
    {"SIN-4-RS-20", 0, 8, "calibration_auto_adjust", 'b', "true", "02101001"},   // house rule: on = ON
    {"SIN-4-RS-20", 0, 8, "calibration_auto_adjust", 'b', "false", "02101000"},   // house rule: off = OFF
    // Nous A11Z child_lock
    {"A11Z", 0, 5, "child_lock", 'b', "true", "00801001"},   // house rule: on = LOCK
    {"A11Z", 0, 5, "child_lock", 'b', "false", "00801000"},   // house rule: off = UNLOCK
    // Onesti Nimly sound_volume
    {"Nimly", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"Nimly", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"Nimly", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"Nimly", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // Onesti easyCodeTouch_v1 sound_volume
    {"easyCodeTouch_v1", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"easyCodeTouch_v1", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"easyCodeTouch_v1", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"easyCodeTouch_v1", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // Onokom AUX-1-ZB-S quiet_mode
    {"AUX-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S turbo_mode
    {"AUX-1-ZB-S", 0, 15, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 15, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S sleep_mode
    {"AUX-1-ZB-S", 0, 16, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 16, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S ionization
    {"AUX-1-ZB-S", 0, 17, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 17, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S self_cleaning
    {"AUX-1-ZB-S", 0, 18, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 18, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S mold_protection
    {"AUX-1-ZB-S", 0, 19, "mold_protection", 'b', "true", "22471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 19, "mold_protection", 'b', "false", "22471000"},   // house rule: off = OFF
    // Onokom AUX-1-ZB-S screen_light
    {"AUX-1-ZB-S", 0, 20, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"AUX-1-ZB-S", 0, 20, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A quiet_mode
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A turbo_mode
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 12, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 12, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A sleep_mode
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 13, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 13, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A ionization
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 14, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 14, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A self_cleaning
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 15, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 15, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A mold_protection
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 16, "mold_protection", 'b', "true", "22471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 16, "mold_protection", 'b', "false", "22471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-AUX-1-ZB-S-A screen_light
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 17, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-AUX-1-ZB-S-A", 0, 17, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S quiet_mode
    {"DK-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S eco_mode
    {"DK-1-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S turbo_mode
    {"DK-1-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S ionization
    {"DK-1-ZB-S", 0, 17, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 17, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S screen_light
    {"DK-1-ZB-S", 0, 18, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 18, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom DK-1-ZB-S screen_low_bright
    {"DK-1-ZB-S", 0, 19, "screen_low_bright", 'b', "true", "33471001"},   // house rule: on = ON
    {"DK-1-ZB-S", 0, 19, "screen_low_bright", 'b', "false", "33471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A quiet_mode
    {"OK-AC-H-DK-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A eco_mode
    {"OK-AC-H-DK-1-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A turbo_mode
    {"OK-AC-H-DK-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A ionization
    {"OK-AC-H-DK-1-ZB-S-A", 0, 14, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 14, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A screen_light
    {"OK-AC-H-DK-1-ZB-S-A", 0, 15, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 15, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-DK-1-ZB-S-A screen_low_bright
    {"OK-AC-H-DK-1-ZB-S-A", 0, 16, "screen_low_bright", 'b', "true", "33471001"},   // house rule: on = ON
    {"OK-AC-H-DK-1-ZB-S-A", 0, 16, "screen_low_bright", 'b', "false", "33471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A quiet_mode
    {"OK-AC-H-GR-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A eco_mode
    {"OK-AC-H-GR-1-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A turbo_mode
    {"OK-AC-H-GR-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A sleep_mode
    {"OK-AC-H-GR-1-ZB-S-A", 0, 14, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 14, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A ionization
    {"OK-AC-H-GR-1-ZB-S-A", 0, 15, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 15, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A screen_light
    {"OK-AC-H-GR-1-ZB-S-A", 0, 16, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 16, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-GR-1-ZB-S-A disable_screen_when_power_off
    {"OK-AC-H-GR-1-ZB-S-A", 0, 17, "disable_screen_when_power_off", 'b', "true", "32471001"},   // house rule: on = ON
    {"OK-AC-H-GR-1-ZB-S-A", 0, 17, "disable_screen_when_power_off", 'b', "false", "32471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S quiet_mode
    {"GR-3-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S eco_mode
    {"GR-3-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S turbo_mode
    {"GR-3-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S sleep_mode
    {"GR-3-ZB-S", 0, 17, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 17, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S ionization
    {"GR-3-ZB-S", 0, 18, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 18, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom GR-3-ZB-S self_cleaning
    {"GR-3-ZB-S", 0, 19, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"GR-3-ZB-S", 0, 19, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S quiet_mode
    {"HR-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S turbo_mode
    {"HR-1-ZB-S", 0, 15, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 15, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S sleep_mode
    {"HR-1-ZB-S", 0, 16, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 16, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S ionization
    {"HR-1-ZB-S", 0, 17, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 17, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S self_cleaning
    {"HR-1-ZB-S", 0, 18, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 18, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S screen_light
    {"HR-1-ZB-S", 0, 19, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 19, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom HR-1-ZB-S beeper
    {"HR-1-ZB-S", 0, 20, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"HR-1-ZB-S", 0, 20, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A quiet_mode
    {"OK-AC-H-HR-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A turbo_mode
    {"OK-AC-H-HR-1-ZB-S-A", 0, 12, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 12, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A sleep_mode
    {"OK-AC-H-HR-1-ZB-S-A", 0, 13, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 13, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A ionization
    {"OK-AC-H-HR-1-ZB-S-A", 0, 14, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 14, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A self_cleaning
    {"OK-AC-H-HR-1-ZB-S-A", 0, 15, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 15, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A screen_light
    {"OK-AC-H-HR-1-ZB-S-A", 0, 16, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 16, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HR-1-ZB-S-A beeper
    {"OK-AC-H-HR-1-ZB-S-A", 0, 17, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"OK-AC-H-HR-1-ZB-S-A", 0, 17, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S quiet_mode
    {"HS-3-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S eco_mode
    {"HS-3-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S turbo_mode
    {"HS-3-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S sleep_mode
    {"HS-3-ZB-S", 0, 17, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 17, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S ionization
    {"HS-3-ZB-S", 0, 19, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 19, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S screen_light
    {"HS-3-ZB-S", 0, 21, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 21, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom HS-3-ZB-S beeper
    {"HS-3-ZB-S", 0, 22, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"HS-3-ZB-S", 0, 22, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A quiet_mode
    {"OK-AC-H-HS-3-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A eco_mode
    {"OK-AC-H-HS-3-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A turbo_mode
    {"OK-AC-H-HS-3-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A sleep_mode
    {"OK-AC-H-HS-3-ZB-S-A", 0, 14, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 14, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A ionization
    {"OK-AC-H-HS-3-ZB-S-A", 0, 16, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 16, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A screen_light
    {"OK-AC-H-HS-3-ZB-S-A", 0, 18, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 18, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-HS-3-ZB-S-A beeper
    {"OK-AC-H-HS-3-ZB-S-A", 0, 19, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"OK-AC-H-HS-3-ZB-S-A", 0, 19, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S quiet_mode
    {"MD-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S eco_mode
    {"MD-1-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S turbo_mode
    {"MD-1-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S self_cleaning
    {"MD-1-ZB-S", 0, 17, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 17, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S heating_8_deg
    {"MD-1-ZB-S", 0, 18, "heating_8_deg", 'b', "true", "24471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 18, "heating_8_deg", 'b', "false", "24471000"},   // house rule: off = OFF
    // Onokom MD-1-ZB-S gentle_wind
    {"MD-1-ZB-S", 0, 19, "gentle_wind", 'b', "true", "25471001"},   // house rule: on = ON
    {"MD-1-ZB-S", 0, 19, "gentle_wind", 'b', "false", "25471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A quiet_mode
    {"OK-AC-H-MD-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A eco_mode
    {"OK-AC-H-MD-1-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A turbo_mode
    {"OK-AC-H-MD-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A self_cleaning
    {"OK-AC-H-MD-1-ZB-S-A", 0, 14, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 14, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A heating_8_deg
    {"OK-AC-H-MD-1-ZB-S-A", 0, 15, "heating_8_deg", 'b', "true", "24471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 15, "heating_8_deg", 'b', "false", "24471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-1-ZB-S-A gentle_wind
    {"OK-AC-H-MD-1-ZB-S-A", 0, 16, "gentle_wind", 'b', "true", "25471001"},   // house rule: on = ON
    {"OK-AC-H-MD-1-ZB-S-A", 0, 16, "gentle_wind", 'b', "false", "25471000"},   // house rule: off = OFF
    // Onokom MD-3-ZB-S eco_mode
    {"MD-3-ZB-S", 0, 13, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"MD-3-ZB-S", 0, 13, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-MD-3-ZB-S-A eco_mode
    {"OK-AC-H-MD-3-ZB-S-A", 0, 10, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-MD-3-ZB-S-A", 0, 10, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom ME-1-ZB-S quiet_mode
    {"ME-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"ME-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-ME-1-ZB-S-A quiet_mode
    {"OK-AC-H-ME-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-ME-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S quiet_mode
    {"TCL-1-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S eco_mode
    {"TCL-1-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S turbo_mode
    {"TCL-1-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S sleep_mode
    {"TCL-1-ZB-S", 0, 17, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 17, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S ionization
    {"TCL-1-ZB-S", 0, 18, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 18, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S self_cleaning
    {"TCL-1-ZB-S", 0, 19, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 19, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S mold_protection
    {"TCL-1-ZB-S", 0, 20, "mold_protection", 'b', "true", "22471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 20, "mold_protection", 'b', "false", "22471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S heating_8_deg
    {"TCL-1-ZB-S", 0, 21, "heating_8_deg", 'b', "true", "24471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 21, "heating_8_deg", 'b', "false", "24471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S gentle_wind
    {"TCL-1-ZB-S", 0, 22, "gentle_wind", 'b', "true", "25471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 22, "gentle_wind", 'b', "false", "25471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S screen_light
    {"TCL-1-ZB-S", 0, 23, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 23, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom TCL-1-ZB-S beeper
    {"TCL-1-ZB-S", 0, 24, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"TCL-1-ZB-S", 0, 24, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A quiet_mode
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A eco_mode
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A turbo_mode
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A sleep_mode
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 14, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 14, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A ionization
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 15, "ionization", 'b', "true", "20471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 15, "ionization", 'b', "false", "20471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A self_cleaning
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 16, "self_cleaning", 'b', "true", "21471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 16, "self_cleaning", 'b', "false", "21471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A mold_protection
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 17, "mold_protection", 'b', "true", "22471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 17, "mold_protection", 'b', "false", "22471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A heating_8_deg
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 18, "heating_8_deg", 'b', "true", "24471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 18, "heating_8_deg", 'b', "false", "24471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A gentle_wind
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 19, "gentle_wind", 'b', "true", "25471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 19, "gentle_wind", 'b', "false", "25471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A screen_light
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 20, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 20, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-1-ZB-S-A beeper
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 21, "beeper", 'b', "true", "30471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-1-ZB-S-A", 0, 21, "beeper", 'b', "false", "30471000"},   // house rule: off = OFF
    // Onokom TCL-3-ZB-S quiet_mode
    {"TCL-3-ZB-S", 0, 14, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"TCL-3-ZB-S", 0, 14, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom TCL-3-ZB-S eco_mode
    {"TCL-3-ZB-S", 0, 15, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"TCL-3-ZB-S", 0, 15, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom TCL-3-ZB-S turbo_mode
    {"TCL-3-ZB-S", 0, 16, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"TCL-3-ZB-S", 0, 16, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom TCL-3-ZB-S sleep_mode
    {"TCL-3-ZB-S", 0, 17, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"TCL-3-ZB-S", 0, 17, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom TCL-3-ZB-S screen_light
    {"TCL-3-ZB-S", 0, 18, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"TCL-3-ZB-S", 0, 18, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-3-ZB-S-A quiet_mode
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 11, "quiet_mode", 'b', "true", "10471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 11, "quiet_mode", 'b', "false", "10471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-3-ZB-S-A eco_mode
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 12, "eco_mode", 'b', "true", "27471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 12, "eco_mode", 'b', "false", "27471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-3-ZB-S-A turbo_mode
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 13, "turbo_mode", 'b', "true", "11471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 13, "turbo_mode", 'b', "false", "11471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-3-ZB-S-A sleep_mode
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 14, "sleep_mode", 'b', "true", "28471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 14, "sleep_mode", 'b', "false", "28471000"},   // house rule: off = OFF
    // Onokom OK-AC-H-TCL-3-ZB-S-A screen_light
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 15, "screen_light", 'b', "true", "31471001"},   // house rule: on = ON
    {"OK-AC-H-TCL-3-ZB-S-A", 0, 15, "screen_light", 'b', "false", "31471000"},   // house rule: off = OFF
    // Perenio PEHPL0X default_on_off_state
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "1", "00002000"},   // visible
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "0", "00002000"},   // visible
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "on", "00002001"},   // dangerous
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "off", "00002000"},   // dangerous
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "previous", "00002002"},   // dangerous
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "5", "00002000"},   // visible
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "abc", "00002000"},   // visible
    {"PEHPL0X", 0, 1, "default_on_off_state", 's', "true", "00002000"},   // visible
    // Plugwise 170-01 keypad_lockout
    {"170-01", 0, 5, "keypad_lockout", 'b', "true", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'b', "false", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "0", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "2", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "0.5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "1.5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "2.25", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "2.5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "2.75", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "2.96875", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "0.96875", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "1.03125", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'f', "1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "0", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "level_1", "01003001"},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LEVEL_1", "01003001"},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "level_2", "01003002"},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LEVEL_2", "01003002"},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "abc", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "ON", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "on", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "OFF", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "off", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "true", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "unlock", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "UNLOCK", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Unlock", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "lock1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LOCK1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Lock1", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "lock2", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LOCK2", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Lock2", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "lock3", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LOCK3", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Lock3", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "3", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "lock4", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LOCK4", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Lock4", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 'u', "4", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "lock5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "LOCK5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "Lock5", ""},   // dangerous
    {"170-01", 0, 5, "keypad_lockout", 's', "no_lockout", "01003000"},   // safety key
    // PushOk Hardware POK001 inverted
    {"POK001", 0, 1, "inverted", 'b', "true", "55001001"},   // house rule: on = ON
    {"POK001", 0, 1, "inverted", 'b', "false", "55001000"},   // house rule: off = OFF
    // RepenicLtd RD-250ZG scene_mode
    {"RD-250ZG", 0, 2, "scene_mode", 'b', "true", "03003001"},   // house rule: on = ON
    {"RD-250ZG", 0, 2, "scene_mode", 'b', "false", "03003000"},   // house rule: off = OFF
    // Sber SBDV-00196 allow_double_click
    {"SBDV-00196", 0, 1, "allow_double_click", 'b', "true", "02101001"},   // house rule: on = ON
    {"SBDV-00196", 0, 1, "allow_double_click", 'b', "false", "02101000"},   // house rule: off = OFF
    // Sber SBDV-00196 led_indicator_on_enable
    {"SBDV-00196", 0, 2, "led_indicator_on_enable", 's', "5", "01201000"},   // visible
    {"SBDV-00196", 0, 2, "led_indicator_on_enable", 's', "abc", "01201000"},   // visible
    {"SBDV-00196", 0, 2, "led_indicator_on_enable", 's', "true", "01201000"},   // visible
    {"SBDV-00196", 0, 2, "led_indicator_on_enable", 'b', "true", "01201001"},   // house rule: on = ON
    {"SBDV-00196", 0, 2, "led_indicator_on_enable", 'b', "false", "01201000"},   // house rule: off = OFF
    // Sber SBDV-00196 led_indicator_off_enable
    {"SBDV-00196", 0, 6, "led_indicator_off_enable", 's', "5", "05201000"},   // visible
    {"SBDV-00196", 0, 6, "led_indicator_off_enable", 's', "abc", "05201000"},   // visible
    {"SBDV-00196", 0, 6, "led_indicator_off_enable", 's', "true", "05201000"},   // visible
    {"SBDV-00196", 0, 6, "led_indicator_off_enable", 'b', "true", "05201001"},   // house rule: on = ON
    {"SBDV-00196", 0, 6, "led_indicator_off_enable", 'b', "false", "05201000"},   // house rule: off = OFF
    // Sber SBDV-00196 child_lock
    {"SBDV-00196", 0, 12, "child_lock", 'b', "true", "03101001"},   // house rule: on = ON
    {"SBDV-00196", 0, 12, "child_lock", 'b', "false", "03101000"},   // house rule: off = OFF
    // Sber SBDV-00197 allow_double_click
    {"SBDV-00197", 0, 1, "allow_double_click", 'b', "true", "02101001"},   // house rule: on = ON
    {"SBDV-00197", 0, 1, "allow_double_click", 'b', "false", "02101000"},   // house rule: off = OFF
    // Sber SBDV-00197 led_indicator_on_enable
    {"SBDV-00197", 0, 2, "led_indicator_on_enable", 's', "5", "01201000"},   // visible
    {"SBDV-00197", 0, 2, "led_indicator_on_enable", 's', "abc", "01201000"},   // visible
    {"SBDV-00197", 0, 2, "led_indicator_on_enable", 's', "true", "01201000"},   // visible
    {"SBDV-00197", 0, 2, "led_indicator_on_enable", 'b', "true", "01201001"},   // house rule: on = ON
    {"SBDV-00197", 0, 2, "led_indicator_on_enable", 'b', "false", "01201000"},   // house rule: off = OFF
    // Sber SBDV-00197 led_indicator_off_enable
    {"SBDV-00197", 0, 6, "led_indicator_off_enable", 's', "5", "05201000"},   // visible
    {"SBDV-00197", 0, 6, "led_indicator_off_enable", 's', "abc", "05201000"},   // visible
    {"SBDV-00197", 0, 6, "led_indicator_off_enable", 's', "true", "05201000"},   // visible
    {"SBDV-00197", 0, 6, "led_indicator_off_enable", 'b', "true", "05201001"},   // house rule: on = ON
    {"SBDV-00197", 0, 6, "led_indicator_off_enable", 'b', "false", "05201000"},   // house rule: off = OFF
    // Sber SBDV-00197 child_lock
    {"SBDV-00197", 0, 12, "child_lock", 'b', "true", "03101001"},   // house rule: on = ON
    {"SBDV-00197", 0, 12, "child_lock", 'b', "false", "03101000"},   // house rule: off = OFF
    // Sber SBDV-00199 allow_double_click
    {"SBDV-00199", 0, 5, "allow_double_click", 's', "5", "02101000"},   // visible
    {"SBDV-00199", 0, 5, "allow_double_click", 's', "abc", "02101000"},   // visible
    {"SBDV-00199", 0, 5, "allow_double_click", 's', "true", "02101000"},   // visible
    {"SBDV-00199", 0, 5, "allow_double_click", 'b', "true", "02101001"},   // house rule: on = ON
    {"SBDV-00199", 0, 5, "allow_double_click", 'b', "false", "02101000"},   // house rule: off = OFF
    // Sber SBDV-00199 led_indicator_on_enable
    {"SBDV-00199", 0, 6, "led_indicator_on_enable", 's', "5", "01201000"},   // visible
    {"SBDV-00199", 0, 6, "led_indicator_on_enable", 's', "abc", "01201000"},   // visible
    {"SBDV-00199", 0, 6, "led_indicator_on_enable", 's', "true", "01201000"},   // visible
    {"SBDV-00199", 0, 6, "led_indicator_on_enable", 'b', "true", "01201001"},   // house rule: on = ON
    {"SBDV-00199", 0, 6, "led_indicator_on_enable", 'b', "false", "01201000"},   // house rule: off = OFF
    // Sber SBDV-00199 led_indicator_off_enable
    {"SBDV-00199", 0, 10, "led_indicator_off_enable", 's', "5", "05201000"},   // visible
    {"SBDV-00199", 0, 10, "led_indicator_off_enable", 's', "abc", "05201000"},   // visible
    {"SBDV-00199", 0, 10, "led_indicator_off_enable", 's', "true", "05201000"},   // visible
    {"SBDV-00199", 0, 10, "led_indicator_off_enable", 'b', "true", "05201001"},   // house rule: on = ON
    {"SBDV-00199", 0, 10, "led_indicator_off_enable", 'b', "false", "05201000"},   // house rule: off = OFF
    // Sber SBDV-00199 child_lock
    {"SBDV-00199", 0, 14, "child_lock", 'b', "true", "03101001"},   // house rule: on = ON
    {"SBDV-00199", 0, 14, "child_lock", 'b', "false", "03101000"},   // house rule: off = OFF
    // Sber SBDV-00200 allow_double_click
    {"SBDV-00200", 0, 5, "allow_double_click", 's', "5", "02101000"},   // visible
    {"SBDV-00200", 0, 5, "allow_double_click", 's', "abc", "02101000"},   // visible
    {"SBDV-00200", 0, 5, "allow_double_click", 's', "true", "02101000"},   // visible
    {"SBDV-00200", 0, 5, "allow_double_click", 'b', "true", "02101001"},   // house rule: on = ON
    {"SBDV-00200", 0, 5, "allow_double_click", 'b', "false", "02101000"},   // house rule: off = OFF
    // Sber SBDV-00200 led_indicator_on_enable
    {"SBDV-00200", 0, 6, "led_indicator_on_enable", 's', "5", "01201000"},   // visible
    {"SBDV-00200", 0, 6, "led_indicator_on_enable", 's', "abc", "01201000"},   // visible
    {"SBDV-00200", 0, 6, "led_indicator_on_enable", 's', "true", "01201000"},   // visible
    {"SBDV-00200", 0, 6, "led_indicator_on_enable", 'b', "true", "01201001"},   // house rule: on = ON
    {"SBDV-00200", 0, 6, "led_indicator_on_enable", 'b', "false", "01201000"},   // house rule: off = OFF
    // Sber SBDV-00200 led_indicator_off_enable
    {"SBDV-00200", 0, 10, "led_indicator_off_enable", 's', "5", "05201000"},   // visible
    {"SBDV-00200", 0, 10, "led_indicator_off_enable", 's', "abc", "05201000"},   // visible
    {"SBDV-00200", 0, 10, "led_indicator_off_enable", 's', "true", "05201000"},   // visible
    {"SBDV-00200", 0, 10, "led_indicator_off_enable", 'b', "true", "05201001"},   // house rule: on = ON
    {"SBDV-00200", 0, 10, "led_indicator_off_enable", 'b', "false", "05201000"},   // house rule: off = OFF
    // Sber SBDV-00200 child_lock
    {"SBDV-00200", 0, 14, "child_lock", 'b', "true", "03101001"},   // house rule: on = ON
    {"SBDV-00200", 0, 14, "child_lock", 'b', "false", "03101000"},   // house rule: off = OFF
    // Sber SBDV-00202 child_lock
    {"SBDV-00202", 0, 2, "child_lock", 'b', "true", "03101001"},   // house rule: on = ON
    {"SBDV-00202", 0, 2, "child_lock", 'b', "false", "03101000"},   // house rule: off = OFF
    // Sber SBDV-00202 led_indicator_on_enable
    {"SBDV-00202", 0, 3, "led_indicator_on_enable", 's', "5", "01201000"},   // visible
    {"SBDV-00202", 0, 3, "led_indicator_on_enable", 's', "abc", "01201000"},   // visible
    {"SBDV-00202", 0, 3, "led_indicator_on_enable", 's', "true", "01201000"},   // visible
    {"SBDV-00202", 0, 3, "led_indicator_on_enable", 'b', "true", "01201001"},   // house rule: on = ON
    {"SBDV-00202", 0, 3, "led_indicator_on_enable", 'b', "false", "01201000"},   // house rule: off = OFF
    // Sber SBDV-00202 led_indicator_off_enable
    {"SBDV-00202", 0, 7, "led_indicator_off_enable", 's', "5", "05201000"},   // visible
    {"SBDV-00202", 0, 7, "led_indicator_off_enable", 's', "abc", "05201000"},   // visible
    {"SBDV-00202", 0, 7, "led_indicator_off_enable", 's', "true", "05201000"},   // visible
    {"SBDV-00202", 0, 7, "led_indicator_off_enable", 'b', "true", "05201001"},   // house rule: on = ON
    {"SBDV-00202", 0, 7, "led_indicator_off_enable", 'b', "false", "05201000"},   // house rule: off = OFF
    // Sber SBDV-00205 system_mode
    {"SBDV-00205", 0, 2, "system_mode", 's', "Sleep", "1c003009"},   // dangerous
    {"SBDV-00205", 0, 2, "system_mode", 'b', "true", "1c003001"},   // safety key
    {"SBDV-00205", 0, 2, "system_mode", 'u', "256", ""},   // safety key
    // Sprut Drivent calibrate
    {"Drivent", 0, 3, "calibrate", 'b', "true", "05661001"},   // house rule: on = ON
    {"Drivent", 0, 3, "calibrate", 'b', "false", "05661000"},   // house rule: off = OFF
    // Sprut Drivent wifi
    {"Drivent", 0, 4, "wifi", 'b', "true", "00661001"},   // house rule: on = ON
    {"Drivent", 0, 4, "wifi", 'b', "false", "00661000"},   // house rule: off = OFF
    // Sprut.device Neptun.Smart wireless_sensor_pairing
    {"Neptun.Smart", 0, 3, "wireless_sensor_pairing", 's', "On", "00661000"},   // dangerous
    // Sprut.device Neptun.Smart close_valves_if_sensor_lost
    {"Neptun.Smart", 0, 5, "close_valves_if_sensor_lost", 's', "On", "02661000"},   // dangerous
    {"Neptun.Smart", 0, 5, "close_valves_if_sensor_lost", 'u', "2", "02661000"},   // safety key
    // Sprut.device Neptun.Smart child_lock
    {"Neptun.Smart", 0, 6, "child_lock", 's', "On", "03661000"},   // dangerous
    {"Neptun.Smart", 0, 6, "child_lock", 'u', "2", "03661000"},   // safety key
    // Sprut.device Neptun.Smart wired_sensor_feedback
    {"Neptun.Smart", 0, 9, "wired_sensor_feedback", 's', "On", "07661000"},   // dangerous
    // Sprut.device Neptun.Smart count_wired_sensors
    {"Neptun.Smart", 0, 10, "count_wired_sensors", 's', "On", "08661000"},   // dangerous
    // Sprut.device Neptun.Smart floor_washing_mode
    {"Neptun.Smart", 0, 14, "floor_washing_mode", 's', "On", "00001000"},   // dangerous
    // Stello STLO-34 keypad_lockout
    {"STLO-34", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"STLO-34", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"STLO-34", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"STLO-34", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stello STLO-34 peak_demand_icon
    {"STLO-34", 0, 3, "peak_demand_icon", 'b', "true", "054121100e"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'b', "false", "0541210000"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'u', "100", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'u', "127", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'u', "128", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'u', "255", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'f', "127.5", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 'f', "100", ""},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "1", "054121100e"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "0", "0541210000"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "5", "0541215046"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "abc", "054121ffff"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "ON", "054121ffff"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "on", "054121ffff"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "OFF", "054121ffff"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "off", "054121ffff"},   // visible
    {"STLO-34", 0, 3, "peak_demand_icon", 's', "true", "054121ffff"},   // visible
    // Stelpro HT402 keypad_lockout
    {"HT402", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"HT402", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"HT402", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"HT402", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stelpro HT402 peak_demand_icon
    {"HT402", 0, 3, "peak_demand_icon", 'b', "true", "054121100e"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'b', "false", "0541210000"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'u', "100", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'u', "127", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'u', "128", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'u', "255", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'f', "127.5", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 'f', "100", ""},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "1", "054121100e"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "0", "0541210000"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "5", "0541215046"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "abc", "054121ffff"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "ON", "054121ffff"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "on", "054121ffff"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "OFF", "054121ffff"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "off", "054121ffff"},   // visible
    {"HT402", 0, 3, "peak_demand_icon", 's', "true", "054121ffff"},   // visible
    // Stelpro SMT402 keypad_lockout
    {"SMT402", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"SMT402", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"SMT402", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"SMT402", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stelpro SMT402AD keypad_lockout
    {"SMT402AD", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"SMT402AD", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"SMT402AD", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"SMT402AD", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stelpro SORB keypad_lockout
    {"SORB", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"SORB", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"SORB", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"SORB", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stelpro ST218 keypad_lockout
    {"ST218", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"ST218", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"ST218", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"ST218", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Stelpro STZB402 keypad_lockout
    {"STZB402", 0, 1, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"STZB402", 0, 1, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"STZB402", 0, 1, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"STZB402", 0, 1, "keypad_lockout", 'u', "100", ""},   // safety key
    // Viessmann ZK03840 keypad_lockout
    {"ZK03840", 0, 2, "keypad_lockout", 's', "lock1", "01003001"},   // dangerous
    {"ZK03840", 0, 2, "keypad_lockout", 's', "lock2", "01003002"},   // dangerous
    {"ZK03840", 0, 2, "keypad_lockout", 'b', "true", "01003001"},   // safety key
    {"ZK03840", 0, 2, "keypad_lockout", 'u', "100", ""},   // safety key
    // Weiser 9GED18000-009 sound_volume
    {"9GED18000-009", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"9GED18000-009", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"9GED18000-009", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"9GED18000-009", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // Weiser 9GED21500-005 sound_volume
    {"9GED21500-005", 0, 2, "sound_volume", 's', "silent_mode", "24002000"},   // dangerous
    {"9GED21500-005", 0, 2, "sound_volume", 's', "low_volume", "24002001"},   // dangerous
    {"9GED21500-005", 0, 2, "sound_volume", 's', "high_volume", "24002002"},   // dangerous
    {"9GED21500-005", 0, 2, "sound_volume", 'b', "true", ""},   // safety key
    // Yandex YNDX-00518 child_lock
    {"YNDX-00518", 0, 0, "child_lock", 'b', "true", "01003001"},   // house rule: on = LOCK
    {"YNDX-00518", 0, 0, "child_lock", 'b', "false", "01003000"},   // house rule: off = UNLOCK
    // Yandex YNDX-00518 auto_calibration
    {"YNDX-00518", 0, 1, "auto_calibration", 'b', "true", "0f001001"},   // house rule: on = ON
    {"YNDX-00518", 0, 1, "auto_calibration", 'b', "false", "0f001000"},   // house rule: off = OFF
    // Yandex YNDX_00531 led_indicator
    {"YNDX_00531", 0, 4, "led_indicator", 'b', "true", "05001001"},   // house rule: on = ON
    {"YNDX_00531", 0, 4, "led_indicator", 'b', "false", "05001000"},   // house rule: off = OFF
    // Yandex YNDX_00532 led_indicator
    {"YNDX_00532", 0, 4, "led_indicator", 'b', "true", "05001001"},   // house rule: on = ON
    {"YNDX_00532", 0, 4, "led_indicator", 'b', "false", "05001000"},   // house rule: off = OFF
    // HOBEIAN ZG-204ZV-z motion_detection_sensitivity
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "1", "12002001"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "2", "12002002"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "5", "12002005"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "100", "12002064"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "127", "1200207f"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "128", "12002080"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "1.5", "12002001"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "2.25", "12002002"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "2.5", "12002002"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "2.75", "12002002"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "2.96875", "12002002"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "1.03125", "12002001"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "10.25", "1200200a"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "127.5", "1200207f"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "1", "12002001"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "100", "12002064"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "254", "120020fe"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'u', "253", "120020fd"},   // dangerous
    {"ZG-204ZV-z", 0, 3, "motion_detection_sensitivity", 'f', "253.5", "120020fd"},   // dangerous
    // HOBEIAN ZG-204ZV1-z motion_detection_sensitivity
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "1", "12002001"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "2", "12002002"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "5", "12002005"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "100", "12002064"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "127", "1200207f"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "128", "12002080"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "1.5", "12002001"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "2.25", "12002002"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "2.5", "12002002"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "2.75", "12002002"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "2.96875", "12002002"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "1.03125", "12002001"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "10.25", "1200200a"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "127.5", "1200207f"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "1", "12002001"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "100", "12002064"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "254", "120020fe"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'u', "253", "120020fd"},   // dangerous
    {"ZG-204ZV1-z", 0, 3, "motion_detection_sensitivity", 'f', "253.5", "120020fd"},   // dangerous
    // HOBEIAN ZG-204ZV2-TH-z motion_detection_sensitivity
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "1", "12002001"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "2", "12002002"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "5", "12002005"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "100", "12002064"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "127", "1200207f"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "128", "12002080"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "1.5", "12002001"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "2.25", "12002002"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "2.5", "12002002"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "2.75", "12002002"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "2.96875", "12002002"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "1.03125", "12002001"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "10.25", "1200200a"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "127.5", "1200207f"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "1", "12002001"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "100", "12002064"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "254", "120020fe"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'u', "253", "120020fd"},   // dangerous
    {"ZG-204ZV2-TH-z", 0, 3, "motion_detection_sensitivity", 'f', "253.5", "120020fd"},   // dangerous
    // HOBEIAN ZG-204ZV2-z motion_detection_sensitivity
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "1", "12002001"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "2", "12002002"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "5", "12002005"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "100", "12002064"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "127", "1200207f"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "128", "12002080"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "1.5", "12002001"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "2.25", "12002002"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "2.5", "12002002"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "2.75", "12002002"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "2.96875", "12002002"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "1.03125", "12002001"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "10.25", "1200200a"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "127.5", "1200207f"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "1", "12002001"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "100", "12002064"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "254", "120020fe"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'u', "253", "120020fd"},   // dangerous
    {"ZG-204ZV2-z", 0, 3, "motion_detection_sensitivity", 'f', "253.5", "120020fd"},   // dangerous
    // Nova Digital NFZB-2 backlight_mode
    {"NFZB-2", 0, 3, "backlight_mode", 'b', "true", "00503001"},   // house rule: on = ON
    {"NFZB-2", 0, 3, "backlight_mode", 'b', "false", "00503000"},   // house rule: off = OFF
    // Heiwa HPZERAD-V1 setpoint_only_ui
    {"HPZERAD-V1", 0, 12, "setpoint_only_ui", 'b', "true", "71043001"},   // house rule: on = ON
    {"HPZERAD-V1", 0, 12, "setpoint_only_ui", 'b', "false", "71043000"},   // house rule: off = OFF
    // AsteroID Sensor Unit TP1 Z display
    {"Sensor Unit TP1 Z", 0, 2, "display", 'b', "true", "55001001"},   // house rule: on = ON
    {"Sensor Unit TP1 Z", 0, 2, "display", 'b', "false", "55001000"},   // house rule: off = OFF
