// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Tuya z2m parity round (2026-12-11). One section per task (void tN_<name>()), appended in task order; main() at the
// end runs them all. Wire bytes and expected values come from zigbee-herdsman-converters v26.139.0 (devices/tuya.ts,
// lib/tuya.ts) and the findings in zhac-tools/parity/tuya_2026_12_11/, never from the code under test. Devices are
// resolved by fingerprint (model id, manufacturer name), never by a generated model string: Task 32 renames those.
//
// Task 1: ACMELEC AE-720K (TS0601 / _TZE284_mul9abs3, tuya.ts:25956, tz acmelec_ae720k_state_double_on :1067): the
// `state` writer takes a Bool, the number 1 and the words ON / on as ON (two frames, 220 ms apart) and Bool false,
// 0, OFF / off as OFF (one frame); a value it does not know stays OFF, as in z2m (anything but "on" is DP1 false).
//
// Task 2: smoke alarms on the wrong definition. PA-44Z (tuya.ts:13877-13900; TS0601 / _TZE200_m9skfctm, _TZE200_rccxox8p,
// _TZE284_rccxox8p, _TZE2841000000_rccxox8p, _TZE284_qvzsq3s2): DP1 smoke is trueFalse0 (wire 0 = alarm), DP15 battery.
// SA12IZL (tuya.ts:14095-14111, lib/legacy.ts:1252-1279 fz, :4033-4047 tz; TS0601 / _TZE200_5d3vhjro): DP1 smoke
// (`value === 0`, so an enum or a value datapoint), DP15 battery, DP16 silence_siren, DP20 alarm {0: true, 1: false};
// writes DP16 bool, DP20 enum (`value ? 0 : 1`).
//
// Task 3: smoke alarm datapoints (tuya.ts:13810-14090). TS0601_smoke_co DP1 (enum {alarm, none, detecting, unknown} ->
// smoke_state + smoke), genBasic bind; the boolean DPs behind Binary exposes (tamper, silence, self_test, alarm_switch,
// device_fault, test) are Bool rows that read and write a Bool; HS2SA-1 / ZSS-HM-SSD01 DP9 self_test; smoke_3 exposes.
//
// Task 4: gas and CO detector datapoints (tuya.ts:5046-5280, :30410-30460). TS0601_gas_sensor_1/2/4, GA01 and JKD-816COM-Z:
// `valueConverter.raw` behind binary exposes is a Bool row (read and write a Bool); gas_sensor_2 ignores DP13
// (`[13, null, null]`) and `_TZE28C1000000_chbyv06x` is on its definition; JKD-816COM-Z and ZB-DG03 DP11 `fault` is a plain-number
// lookup (a value datapoint, none 0 .. power_fault 5); DCR-CO `co` and the other read-only sensor keys are State when the
// expose list is derived from the datapoint map.
//
// Task 5: IAS safety sensors (tuya.ts:3449 TS0204, :3513 TS0205, :3576 TS0203, :13703 SM0212, :14705 SNTZ007; fromZigbee.ts
// :1114 ias_gas_alarm_1, :1156 ias_contact_alarm_1, :1172 ias_contact_alarm_1_report; lib/modernExtend.ts:1819 iasZoneAlarm). TS0204
// publishes `gas` and `tamper` (command only); TS0205 `smoke` + `tamper` (no battery_low) from the command, an attribute report and a
// read response; SM0212 `gas_alarm_1` (bit 0) and `gas_alarm_2` (bit 1) + tamper + battery_low; TS0203 `contact` (!bit 0) + tamper +
// battery_low also from zoneStatus reports; SNTZ007 `contact` instead of `alarm`.
//
// Task 6: water leak and contact sensors. WLS-100z (tuya.ts:9588, lib/legacy.ts:3600 wls100z_water_leak; TS0601 /
// _TZE200_jthf7vb6): DP1 `water_leak = value < 1`, DP4 `battery`, binds genBasic. ZG-102MV (tuya.ts:30154; Excellux / CAT0001,
// tuyaBase({dp: true})): DP7 contact (trueFalseInvert), DP3 vibration, DP4 battery, DP6 vibration_sensitivity 0..50, no IAS.
// TS0207_water_leak_detector (tuya.ts:6145): exposes water_leak, battery_low, battery, tamper; configure binds genPowerCfg,
// batteryPercentageRemaining {HOUR, MAX, 0} + read.
//
// Task 7: garage door openers (tuya.ts:16424-16531). TS0601_garage_door_opener (TS0601 / _TZE200_nklqjk62 ...): DP3
// `garage_door_contact` is dpBinary valueOn [true, false] (wire bool 0 -> true = closed, 1 -> false), DP12 `status` enum {Open
// Time Alarm 0, Run Time Alarm 1, Normal 2}, exposes trigger, countdown, garage_door_contact, run_time, open_alarm_time, status.
// TS0603 (TS0603 / _TZE608_c75zqghm ...): DP1 `state` raw (a bool), DP3 trueFalseInvert, DP12 claimed and dropped, binds genBasic.
// GDC311ZBQ1 (TS0601 / _TZE200_wfxuhoea, lib/legacy.ts:2603-2622 matsee_garage_door_opener): DP1 report -> action "trigger",
// DP3 Boolean(!value), DP12 ignored, binds genBasic; `trigger` stays unwritable (owner decision 2026-12-11).
//
// Task 8: dataQuery on device announce (lib/tuya.ts:4742-4752 tuyaBase queryOnDeviceAnnounce: on "deviceAnnounce" the first
// endpoint gets manuSpecificTuya dataQuery {}). z2m sets it on TS0601_smoke_co (tuya.ts:14088), ZAS-01P (:31332) and JKD-839Z
// (:5215) and NOT on DCR-CO (:5046, legacy converters, no tuyaBase), GA01 (:5231, tuyaBase({dp: true})) or SA12IZL (:14109,
// tuyaBase()): those three stay without an on_event. The hub calls on_event(Announce) with ctx.configure_cmd set
// (zhac_adapter.cpp:3206-3218).
//
// Task 9: TS0216 sound and flash siren (tuya.ts:15505-15522; lib/tuya.ts:4336-4354 fz ts0216_siren, :3831-3871 tz ts0216_alarm /
// ts0216_volume / ts0216_duration; heiman.ts:2708 HS2WD-E keeps only _TYZB01_8scntis1 / _TYZB01_4obovpbi). ssIasWd 0x0502: attr 0x0000
// maxDuration -> `duration`, attr 0x0002 -> `volume` = mapNumberRange(raw, 100, 10, 0, 100) (_TYZB01_sbpc1zrb: raw 0 -> 0, else
// mapNumberRange(raw, 100, 33, 1, 100)), attr 0xF000 -> `alarm` = (raw != 0). Writes: `alarm` = startWarning {info value ? 36 : 0,
// duration 0, strobe duty 0, strobe level 3}; `volume` = attr 0x0002 u8 mapNumberRange(v, 0, 100, 100, 10) (sbpc1zrb: v == 0 ? 0 :
// mapNumberRange(v, 1, 100, 100, 33)); `duration` = maxDuration. Exposes alarm (binary), volume (0..100); no `action`; binds genPowerCfg only
// (the hub supplement adds it, with battery).
//
// Task 17: dataQuery on announce (the rest) and the periodic dataQuery poll (lib/tuya.ts:4742-4752 queryOnDeviceAnnounce, :4782-4791
// queryIntervalSeconds = modernExtend.poll; devices/tuya.ts). Announce: EAYCBM-Z-1P :3318, TS020C :3464, TS0601_temperature_humidity_sensor_2
// :4612, ZTH05Z :4691 (not _TZE2841000000_qf5mzewi), air_quality_sensor_3 :4943, co2_temperature_humidity_sensor :5034, Pro Line X10 :15725,
// RSH-HS06 :17763, BLE-YL01 :22149, smart_temperature_switch :29667, MS032Z :32218; not PM2.5_airbox (:4960 tuyaBase({dp: true})). Poll:
// BLE-YL01 600 s (:22151), TOWSMR1 10 s (:22470), TO-Q-SYS-JZT 10 s (:22743), TOQCB2-80 180 s (:23724), TO-Q-SA1 60 s (:27325). SPM01V2.5
// (:19351-19372, setupSpm01v25Polling :800-813): dataQuery on announce and every 10 s, but _TZE200_iwn0gpzz ignores dataQuery and gets DP35
// enum 1 (sendDataPointEnum) instead.
//
// Task 18: IAS zoneStatus decoding on the remaining Tuya sensors (fromZigbee.ts:1084-1260 ias_*_alarm_1 / _report; lib/modernExtend.ts:1819
// iasZoneAlarm: commandStatusChangeNotification + attributeReport + readResponse, only the keys zoneAttributes names). Command AND attribute
// report / read response: TS0203_1 (contact = !bit 0, tamper, battery_low), C3007 (pressure + battery_low), TS0202_3 (occupancy, tamper,
// battery_low), IH012-RT01 (occupancy + battery_low), IH012-RT02 / ZM-35H-Q (command + ZM35HQ_attr's zoneStatus), RB-SRAIN01 (rain only),
// AY-204Z, MTD085-ZB, HS206Z / HS207Z (occupancy + tamper + battery_low), HS208Z (occupancy only), HS209Z (occupancy + battery_low), ZG-101Z
// (battery_low only). Command only, as z2m: TS020C and RH3040 (fz.ias_occupancy_alarm_1; RH3040 keeps the attribute path its old generic
// decoder had, now under `occupancy`), TS0210 (ias_vibration_alarm_1_with_timeout: vibration + tamper + battery_low, false after 90 s; the
// `sensitivity` writer is tzLocal.TS0210_sensitivity, tuya.ts:1708: toNumber -> ssIasZone 0x0013 as given).
//
// Task 32: model and vendor names as z2m. The generated `TSxxxx__<manufacturer>` names (and the other hand-made ones) of ~630 registered
// Tuya definitions are z2m's `model` / `vendor` of the definition that lists their fingerprint (tuya.ts, scripts/rename_models.py); rules and
// the UI see these strings. Sample pins by fingerprint, and a registry walk: no generated name is left on a Tuya definition except the listed
// ones (stubs of the wrong-definition entries that Tasks 37-44 replace, a def that serves two z2m models, fingerprints tuya.ts does not list).
//
// Task 19: scene remotes. z2m utils.hasAlreadyProcessedMessage (lib/utils.ts:107-160) is the first line of every fz.command_* (fromZigbee.ts:
// 1311-1760) and of the m.commandsOnOff / commandsWindowCovering / commandsScenes extends (lib/modernExtend.ts:769, :1756, :2767): a frame whose
// ZCL transaction number the same endpoint of the same device sent in the last 10 s is dropped (store key `<ieee>-<endpoint id>`, five numbers, a
// duplicate does not re-arm its 10 s, meta.publishDuplicateTransaction turns it off). tuya.fz.on_off_action (lib/tuya.ts:4053-4064) prefixes the
// button number on a device with more than one endpoint. TS0041 / TS0041A (tuya.ts:8958-9004), TS0042 (:9006), TS0043 (:9030), TS0045 (:16766),
// TS0046 (:16796): on_off_action + fz.battery, exposes battery + the action list, configureMagicPacket, NO battery reporting (z2m #8072).
// TS004F (:9097-9179): the 21-value list, command_on / off / step / move / stop / step_color_temperature, event-mode write at configure,
// m.battery({voltage: true}) (bind + report). YSR-MINI-Z (:16830) and ERS-10TZBVK-AA (:16987, fzLocal.command_stop_move_raw :2460): the same
// converters; commandStopMove with no payload is `hue_stop`.
//
// Task 20: fixed scene labels and the device-sent dataRequest. z2m valueConverter.static(label) (lib/tuya.ts:1784-1790) publishes `label` for ANY
// report of its datapoint, whatever the value or wire type, and has no write. M8Pro DP1-4 (tuya.ts:17269-17272) scene_1..4; M9-zigbee-SL (:20727-20736)
// DP101-104 scene_1..4, DP108-111 scene_5..8; M9-zigbee-SL-2 (:20779-20787) DP1-8 scene_1..8, DP17 scene_0; smart_scene_knob (:26895-26898) DP1-4;
// F3-Pro (:28274-28281) DP1-8; M9Pro (:28819-28823) DP1-4 scene_1..4, DP17 scene_0. Y1_IN drops DP183 (`[183, null, null]`, :17307). TO-6 W/B exposes
// `action` scene_1..scene_6 (:7900). fzLocal.TS0601_smart_thermostat_command (:2362-2389, M9Pro `fromZigbee` :28953) reads manuSpecificTuya
// commandDataRequest (0xEF00 cmd 0x00; herdsman parses it from a frame whose direction is client to server, zclFrame.ts:132-137), the FIRST datapoint
// only: DP1 `thermostat` = data[0] ? ON : OFF, DP2 `current_heating_setpoint` = data[3], DP5 `fan_mode` = data[0]; anything else publishes nothing.
//
// Task 21: Raw datapoint writers and the breaker protection thresholds. z2m threshold_2 / threshold_3 (lib/tuya.ts:1923-2086) rebuild ONE
// raw record per write: threshold_2 (DP17) overload id 3 at offset 0 (4 bytes, the value in the low byte), leakage id 4 at 4 (8 bytes), high_temperature
// id 5 at 8 (12 bytes); threshold_3 (DP18) over_current id 1 at 0 (4 bytes, low byte), over_voltage id 3 at 4, under_voltage id 4 at 8,
// insufficient_balance id 8 at 12 (16 bytes); a record is [id, ON 1 / OFF 0, value hi, value lo], the bytes before it zero, the other half of the
// pair from meta.state (getFromLookup throws on an undefined state, so a write whose partner is unknown sends nothing). thresholdBlocks.to
// (lib/tuya.ts:1586-1614; EAYCBM-Z-1P tuya.ts:3314) always sends every alarm in table order, {...meta.state, ...meta.message}. valueConverter.threshold
// (lib/tuya.ts:1910-1922; TS0601_din_2 :14517, _din_3 :14583, EA4161C-BI :22957) reads DP17 as two 4-byte [state, protection, value hi, value lo]
// records into threshold_N / threshold_N_protection / threshold_N_value and has no write.
//
// Task 22: DP18 settings of the energy meters and the TS0601_rcbo protection thresholds (details at the t22_ section: spm01v25Thresholds /
// spm02Thresholds tuya.ts:826-992, the data_report_duration templates of SPM01V2 / SPM02V2.5 / SDM01 :19144 / :19455 / :19622,
// tzLocal.TS0601_rcbo_threshold :1441-1495, legacy hoch_din lib/legacy.ts:2793-2830 and :6606-6640).
//
// Task 25: packed per-phase datapoints (lib/tuya.ts:1791-1856). phaseVariant1 (TS0601_din_1 DP6: voltage b13-14 / 10, current b11-12 / 1000, 15+
// bytes), phaseVariant2 (voltage be16 / 10, current be16 at 3-4 / 1000, power be16 at 6-7), phaseVariant2WithPhase(phase) (current and power 24 bit,
// negative power in two encodings: 0x800000..0x99999a is power - 0x99999a, above it 24-bit two's complement), phaseVariant3 (24 bit, ALL unsigned:
// SPM01V1-GT, TS0601_bidirectional_energy meter). ZXB3-125 (tuya.ts:14375-14509, fingerprint with applicationVersion 74) maps DP6 / 7 / 8 to phase
// c / b / a, STB3L-125-ZJ (same manufacturer names) to a / b / c; SDM02V1-GT DP54 is energy_l2, DP57 energy_produced_l1 (tuya.ts:20041-20042).
// Expected values: zhac-tools/parity/tuya_2026_12_11/scripts/t25_z2m_vectors.js (z2m's own converters; output in task-25-z2m-vectors.txt).
//
// Task 26: signed power, breaker fault list, SDM01 unit generations. valueConverter.power (lib/tuya.ts:1901-1907: `v > 0x0fffffff ? (0x1999999c - v) * -1 :
// v`) is on TS0601_3_phase_clamp_meter DP9 (tuya.ts:18154), TS0601_3_phase_clamp_meter_relay DP9 (:18193) and ATMS10013Z3 DP29 / DP30 (:26084-26085) and
// nowhere else (TS0049, TS0901, ZG-WK-DA-Wh-Zigbee, though the review names them, have no such row). circuitBreakerFaults (lib/tuya.ts:3030-3042, list
// :315-333, bit 14 `magnetism`) is on DP9 of TS0601_din_1 (:14160), RMDZB-1PNL63 (:14229), STB3L-125-ZJ (:14344), ZXB3-125 (:14488), TS0601_din_4
// (:24249), SMKG-2KNL-SD (:28376); circuitBreakerFaults1 (bit 14 `negative_power`) stays on SPM01 / SPM02 / SPM01V2.5 / Nous D4Z / D4Z-M. SDM01
// (:19676-19703, sdm01V2Only / sdm01Variant :1750-1762). Expected values: scripts/t26_z2m_vectors.js (z2m's own converters; task-26-z2m-vectors.txt).
//
// Task 27: tuyaOnOff settings of the TS011F-type plugs (lib/tuya.ts:5103-5338 tuyaOnOff, :3150-3270 tuyaTz, :3908-4010 tuyaFz, :3356 / :4062
// on_off_countdown). TS011F_plug_1 (tuya.ts:13519-13667; zigbeeModel TS011F, so every TS011F plug no other definition claims) = countdown, power_outage_memory
// {on, off, restore} (genOnOff 0x8002; NOT power_on_behavior), switch_type_button {release, press} (manuSpecificTuya3 0xD030), indicator_mode {off, off/on,
// on/off, on} (0x8001), child_lock (0x8000), electrical + metering; TS0121_plug (:13452-13512) = power_outage_memory + indicator_mode {off, off/on, on/off}
// only; TS011F_plug_3 (:13709-13761) = plug_1 without switch_type_button; TS011F_with_threshold (:18546-18600) already had the settings. The meter rule of
// tuya.fz.TS011F_electrical_measurement (lib/tuya.ts:4091-4137) is on plug_1 and with_threshold only (TS0121 and plug_3 use fz.electrical_measurement): while
// meta.state.state is OFF every haElectricalMeasurement frame also publishes `power` 0 (only power: current and voltage stay as reported). Expected values:
// scripts/t27_z2m_vectors.js (z2m's own converters; output in task-27-z2m-vectors.txt).
//
// Task 28: tuyaLight bundle on the TS050x lights (lib/tuya.ts:5034-5100 tuyaLight, devices/tuya.ts:1256-1282 TS0504B_color, :5564-5890). tuyaLight (CK-BL702
// 7008, WZ5_dim_2, TS0504B, TS0501A, TS0501B_dimmer / _2, ECD-ZB-REPEATER, TS0503A, TS0502A, TS0504A) adds tuyaFz.brightness (genLevelCtrl 0xF000, 0..1000 ->
// mapNumberRange(.., 0, 1000, 0, 255)), tz effect, do_not_disturb and the light.ts configure reads (colorCapabilities 0x400A, colorTempPhysicalMin / Max
// 0x400B / 0x400C); TS0505 and CK-TLSR8258 are plain m.light (no 0xF000, no do_not_disturb). TS0501B_dimmer is configureReporting: true (bind + report +
// read of onOff, currentLevel, colorTemperature), TS0501B_dimmer_2 min_brightness = lightingColorCtrl cmd 0xE0 {minimum u16}, TS0504B_color white pick, WZ5_dim_2
// led_control (tuyaRgbMode 0xF0 before a command in a new mode). Expected values: scripts/t28_z2m_vectors.js (z2m's own converters; task-28-z2m-vectors.txt).
//
// Task 29: dimmer modules and the remaining Tuya ZCL lights (tuya.ts:14664-14686 TS1101 1ch / 2ch, :17960 TS110E_1gang_1, :18052 TS110E_2gang_1, :8691-8706
// TS0503A / TYZS1L, :7259-7281 CSP051 / CSP052, :26090 TS0901; lib/tuya.ts:3563-3573 TS110E_light_onoff_brightness, :3785-3822 led_controller, :3275 /
// :4009 min_brightness_attribute). TS1101: tuyaLight({minBrightness: "attribute"}) = state, brightness, min_brightness (genLevelCtrl 0xFC00 = min << 8 | 0xFF),
// effect, do_not_disturb, 0xF000 brightness; the 2ch adds endpoints l1 / l2, bind + report onOff {0, MAX, 1} / currentLevel {5, MAX, 1} per endpoint and the
// magic packet. TS110E_1gang_1 / 2gang_1 take genOnOff `on` BEFORE the level write when the message has state "ON" or a brightness above 1. TYZS1L (zigbeeModel
// TS0503A, any manufacturer but _TZ3000_obacbukl): led_controller `state` (ON = moveToLevelWithOnOff 255, else offWithEffect {1, 1}) and `color` {h, s} =
// moveToHue + moveToSaturation. CSP051 / CSP052 take brightness_step (m.light). TS0901 = m.battery() + m.light(): effect and power_on_behavior, no `action`.
// Fix round 1: TYZS1L {state OFF, brightness N} in one message ends OFF (light_onoff_brightness sees state "off": genOnOff `off`, or moveToLevelWithOnOff 0 for
// brightness 0), TYZS1L effect takes colorloop / stop_colorloop (tz.effect), TS0901 declares m.battery() itself (battery only, bind genPowerCfg, report
// batteryPercentageRemaining {3600, 65000, 10}, read) so the hub supplement leaves genPowerCfg alone, the state writers read their value through value_as_bool.
// Expected values: scripts/t29_z2m_vectors.js (z2m's own converters; task-29-z2m-vectors.txt).
//
// Task 30: battery percentage, the TS0201 filter and the battery reads (fromZigbee.ts:431-452 battery, lib/utils.ts:312-316
// batteryVoltageToPercentage "3V_1500_2800", tuya.ts:1912-1927 fzLocal.TS0201_battery, lib/reporting.ts:60-69 batteryPercentageRemaining /
// batteryVoltage = configureReporting {HOUR, MAX = 65000, 0} + read back). meta.battery.voltageToPercentage 3V_1500_2800 (TS0203, WSD500A, HOBEIAN
// ZG-102ZA) makes fz.battery ignore batteryPercentageRemaining and publish round(clamp(235 - 370000 / (mV + 1), 0, 100)) from batteryVoltage x 100;
// TS0201_battery drops a message with batteryPercentageRemaining == 200 AND batteryVoltage < 30 (not for `_TZ3000_lqmvrwa2`), nothing else (210 is
// published as 105 %). IH-K009 also has m.battery() (percentage / 2 unfiltered, bind + report {HOUR, MAX, 10} + read). Configure: TS0203 / ZP01 /
// IH012-RT01 / IH012-RT02 / TS0202_2 / ZG-102ZA report and read back percentage then voltage, TS0202_1 / SM0202 the percentage only, KCTW1Z the
// percentage (and reads voltage). Expected values: scripts/t30_z2m_vectors.js (z2m's own converters; task-30-z2m-vectors.txt).
//
// Task 31: thermostat `system_mode` (tuya.ts: BAC-001 :9508, BAC-002-ALZB :9309, L2-T-F-MF :30624; lib/tuya.ts:2863 TV02SystemMode, :2960
// thermostatSystemModeAndPresetMap). BAC-001 / BAC-002-ALZB / L2-T-F-MF: DP1 power + DP2 mode {cool, heat, fan_only} are ONE `system_mode` ("off" while the
// power is off, else the kept mode, else cool / cool / fan_only; BAC-001's DP2 report follows the power, the other two do not); a write is DP1 false for
// "off", else DP1 true and then DP2 enum (the DP2 frame goes only when the DP1 frame did). About 30 more ids read `system_mode` from a Bool datapoint
// (lookup({heat: true, off: false}); thermosphere {off, auto}). Pro Line X10 DP111 reads `Number(v) === 1 ? "heat" : "cool"` (a bool echo too). TV02-Zigbee
// system_mode "off" / heating_stop ON write DP107 true, anything else DP2 enum 1. GTZ10 DP2 is preset + system_mode. Expected values:
// scripts/t31_z2m_vectors.js (z2m's own converters; task-31-z2m-vectors.txt).
// Task 33: white labels. z2m `whiteLabel` of a tuya.ts definition ({vendor, model} entries and tuya.whitelabel(vendor, model, description,
// [manufacturers]) alike; the manufacturer fingerprint of the second kind only renames the device in z2m's findByDevice (index.ts:507-521) and
// ZHAC's WhiteLabel is a plain pair, so it is dropped) is the white_labels list of every registered definition those fingerprints reach: z2m's
// order, no duplicates, minus a pair equal to the definition's own (vendor, model); a z2m entry without a vendor takes the definition's vendor
// (index.ts:513). A definition that two z2m definitions reach gets the union; a definition split off a white-label manufacturer (SEDEA eTH730
// `_TZ3000_lqmvrwa2`, Elivco LSPA9 `_TZ3000_okaz9tjs`, ...) gets the list of the z2m definition that names the manufacturer. The table of
// tests/test_parity_tuya_t33_white_labels.inc (scripts/white_labels.py, from z2m's own whiteLabel lists) pins one fingerprint per definition.
//
// Task 34: power source "when unknown" (lib/utils.ts:761-768 configureSetPowerSourceWhenUnknown; modernExtend.ts:340 forcePowerSource,
// :517 battery() with reporting, :656 onOff() with configureReporting, :1454 light(); lib/tuya.ts:5099 tuyaLight, :5338 tuyaOnOff). A z2m
// configure that gives the device a power source only while it has none is `power_source_when_unknown` (the hub applies it after a successful
// configure, never over a reported value); a configure that assigns it always (m.forcePowerSource, `device.powerSource = "Mains (single
// phase)"` in the definition's own configure) is `power_source_override`. The table of tests/test_parity_tuya_t34_power_source.inc
// (scripts/power_source.py, from a run of every z2m definition's configure) pins one fingerprint per definition.
//
// Task 36: ignored datapoints and explicit expose lists (details at the t36_ section: z2m `[dp, null, null]` rows, the lists of the definitions that had
// `.exposes = nullptr`, the TS0601_rcbo read side and its power_on_behavior sendData write).
// Task 37: temperature / humidity and air-quality sensors (tuya.ts:4446-4476 TS0601_temperature_humidity_sensor_1, :4880-4903 TS0601_air_quality_sensor, :4997
// TS0601_smart_air_house_keeper, :5013 TS0601_temperature_humidity_co2_sensor, :5022 TS0601_co2_sensor; lib/legacy.ts:2052-2097 tuya_air_quality, :3110-3135
// tuya_temperature_humidity_sensor). `_TZE200_bq5c8xfe` / `_TZE200_bjawzodf` were a switch / a plug and `_TZE200_8ygsuhe1` / `_TZE200_ryfmq5rl` presence radars;
// the air-quality key is `formaldehyd` (not `formaldehyde`), DP20 is formaldehyd on every manufacturer, and the temperature of both converters reads
// `(value > 0x2000 ? value - 0xffff : value) / 10` (0xFFF6 -> -0.9). Expected values: scripts/t37_z2m_vectors.js (z2m's own converters; task-37-z2m-vectors.txt).
// Task 38: sensor stubs graduated (SYNTHESIS S4 #7, #32, #37, #39, #44-#46, #48). S-LUX-ZB (tuya.ts:7282, legacy.fromZigbee.SLUXZB lib/legacy.ts:4009-4028; was a
// "body presence + fall detector"), TS0601_pir (:17792), ZPIR-10 (:24522; was an HCHO + CO2 combo), SZT06 V2.0 (:22992), ZS-SF00 (:29430), DHT0001 (:29870),
// ZG-105NTH (:29955), ZG-103V (:30226): each was a stub that decoded no datapoint: S-LUX-ZB and ZPIR-10 listed only `state` (and bound genOnOff), the PIR sensors and
// SZT06 listed `state` / `battery` / `voltage` (and bound 0xEF00, SZT06 genPowerCfg too), the four Excellux / Arteco stubs listed the same and bound nothing. The datapoint rows, exposes, binds, white labels and writes are z2m's; the expected values come from z2m's own converters run through
// the oracle bundle (scripts/t38_z2m_vectors.js, output task-38-z2m-vectors.txt) and the exposes from z2m_oracle/z2m_exposes.json (scripts/t38_exposes_inc.py).
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <cstdlib>
#include <map>
#include <set>
#include <span>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>
#include "zhc/devices/adeo_registry.hpp"
#include "zhc/devices/adurosmart_registry.hpp"
#include "zhc/devices/aurora_lighting_registry.hpp"
#include "zhc/devices/bitron_registry.hpp"
#include "zhc/devices/bosch_registry.hpp"
#include "zhc/devices/candeo_registry.hpp"
#include "zhc/devices/develco_registry.hpp"
#include "zhc/devices/efekta_registry.hpp"
#include "zhc/devices/ewelink_registry.hpp"
#include "zhc/devices/feibit_registry.hpp"
#include "zhc/devices/gledopto_registry.hpp"
#include "zhc/devices/heiman_registry.hpp"
#include "zhc/devices/hive_registry.hpp"
#include "zhc/devices/ikea_registry.hpp"
#include "zhc/devices/iluminize_registry.hpp"
#include "zhc/devices/immax_registry.hpp"
#include "zhc/devices/innr_registry.hpp"
#include "zhc/devices/ledvance_registry.hpp"
#include "zhc/devices/legrand_registry.hpp"
#include "zhc/devices/lincukoo_registry.hpp"
#include "zhc/devices/lumi_registry.hpp"
#include "zhc/devices/moes_registry.hpp"
#include "zhc/devices/muller_licht_registry.hpp"
#include "zhc/devices/namron_registry.hpp"
#include "zhc/devices/nue_3a_registry.hpp"
#include "zhc/devices/orvibo_registry.hpp"
#include "zhc/devices/osram_registry.hpp"
#include "zhc/devices/owon_registry.hpp"
#include "zhc/devices/paulmann_registry.hpp"
#include "zhc/devices/philips_registry.hpp"
#include "zhc/devices/qa_registry.hpp"
#include "zhc/devices/robb_registry.hpp"
#include "zhc/devices/saswell_registry.hpp"
#include "zhc/devices/schneider_registry.hpp"
#include "zhc/devices/sengled_registry.hpp"
#include "zhc/devices/shelly_registry.hpp"
#include "zhc/devices/shinasystem_registry.hpp"
#include "zhc/devices/sinope_registry.hpp"
#include "zhc/devices/slacky_diy_registry.hpp"
#include "zhc/devices/smartthings_registry.hpp"
#include "zhc/devices/sonoff_registry.hpp"
#include "zhc/devices/sunricher_registry.hpp"
#include "zhc/devices/sylvania_registry.hpp"
#include "zhc/devices/third_reality_registry.hpp"
#include "zhc/devices/tier_e_registries.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/devices/yale_registry.hpp"
#include "zhc/devices/yokis_registry.hpp"
#include "zhc/devices/zemismart_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/definition_runtime.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"
#include "zhc/zcl/header.hpp"
#include "zhc/zcl/tuya_dp.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/battery.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "test_ctx.hpp"

// Task 10: sirens and emergency buttons. TS0224 (tuya.ts:18517-18532, tzLocal.TS0224 :1283-1299): `light` = genOnOff on / off with no
// payload, `volume` = ssIasWd attribute 2 type 0x0a {mute 0, low 10, medium 30, high 50}, no `action`. YXZBSL (tuya.ts:20916-21024; TS0601 /
// _TZE204_k7mfgaen, _TZE204_fncxk3ob, _TZE284_fncxk3ob): DP1 `type` lookup {sound 0, light 1, sound+light 2, normal 3}, DP6 `power_type`
// lookup({cable: false, battery: true}). ZA03 (:24278-24380; _TZE204_hcxvyxa5): DP21 `ringtone` "ringtone 1".."ringtone 32" = enum 0..31.
// TS0601_sos (:6725-6738, lib/tuya.ts:1784 valueConverter.static; _TZE284_2baujqot): DP23 -> action "emergency" whatever it carries.
// TS0218 (:3549-3556; fromZigbee.ts:1734-1743 command_emergency, :426-476 battery): ssIasAce command 0x02 -> action "emergency", genPowerCfg
// 0x0021 raw / 2 -> battery, action an enum, no genOnOff bind. `dp::static_label` is shared with 07P4 and Moes SFL02-Z-2 (their labels stay).
// Task 11: the Tuya magic packet (lib/tuya.ts:1345-1348 configureMagicPacket: endpoints[0].read("genBasic", ["manufacturerName",
// "zclVersion", "appVersion", "modelId", "powerSource", 0xFFFE]); pushed by tuyaBase :4724, tuyaMagicPacket :5399). tuya_base_configure() and
// magic_packet() send it on endpoint 1; a definition whose z2m definition has no tuyaBase / tuyaMagicPacket / configureMagicPacket sends none;
// one that also carried kConfigStepsTuyaMagicPacket sends it once. The (model id, manufacturer) tables below come from running every z2m
// definition's own configure() (zhac-tools/parity/tuya_2026_12_11/scripts/magic_audit.py), not from the code under test.
// Task 12: boolean datapoints typed Numeric / Enum (tuya.ts: valueConverter.raw / onOff / trueFalse0 / `v !== 0` behind binary exposes, so the
// datapoint is a boolean read and written as DP type 0x01). TO-6 W/B (:7871) and TO-WK-1W/B / 2W/B (:8061, :8164) state_lN / backlight_mode,
// Senoro.Win v2 (:5293), _TZE200_rgeapp2c / _TZE204_8eazvzo6 state_sN (:10653, :10732), TS0601_cover_10 DP5 motor_direction {normal: false,
// reversed: true} (:11371), TV02-Zigbee DP107 system_mode / heating_stop (:11935, lib/tuya.ts:2863 TV02SystemMode: false = heat / OFF, true =
// off / ON), _TZE28C1000000_jaunkx9g / usmqzgdm state_lN (:11148, :11246), TRV603-WZ DP14 (:13299), S8 DP112 battery_low trueFalse0 (:17615),
// M9-zigbee-SL(-2) presence (:20681, :20762), XZ-AKT101 air_switch (:26354), RM28-LE DP12 motor_fault `v !== 0` (:28659), PIMS3028 DP6 / 12 /
// 103 (:29039), GSKS-ZB tamper (:29511), HD-T1000 DP8 / 10 / 40 (:30761), _TZE284_0kihjsys state_l1..l5 (:30896).
// Task 13: DP dimmer brightness. z2m valueConverter.scale0_254to0_1000 = valueConverterBasic.scale(0, 254, 0, 1000) (lib/tuya.ts:1645; scale
// :1535-1540; mapNumberRange + precisionRound lib/utils.ts:28, :98): the device counts 0..1000, z2m publishes Math.round(v * 254 / 1000) and writes
// Math.round(v * 1000 / 254). Used by TS0601_dimmer_1_gang_1 (tuya.ts:6770, DP2 / 3 / 5), _1_gang_3 (:6878, DP142), _dimmer_2 (:6901, dpLight scale
// [0, 254, 0, 1000], DP2 / 3 / 5 and 8 / 9 / 11), _3 (:6972), _4 (:7035), _5 (:7100), _knob (:7152, DP2 / 3), EKAC-T3096Z (:18036, DP2 / 8), TS0601_light
// (:20894, DP3). MS032Z (:32214) is scale(0, 254, 0, 100) on DP127. TS0601_fan_5_levels_and_light_5_levels DP105 (:18489-18509) is a five-step table, not
// a scale. Left as they were (the device or z2m keeps the raw value or ZHAC already scaled): Moes ZS-D1 / D2 / D3 (moes.ts:595-760, valueConverter.raw),
// Mercator SISWD11-ZB, Lonsonho VM-Zigbee-S02-0-10V, MG-DIM02Z DP142, Moes SFD02-Z, QA QADZ1LR, Zemismart ZMD-208-2.
// Task 14: derived cover `state`. z2m valueConverter.coverPosition (lib/tuya.ts:1724-1733) publishes the position as reported and, through
// publish({state}), `state` CLOSE at position 0 else OPEN; coverPositionInverted (:1734-1743) publishes 100 - v and the state of THAT position
// (CLOSE when 100 - v is 0). Writes: coverPosition.to is the plain number, coverPositionInverted.to is 100 - v (the `invert_cover` option is not
// offered by the hub: its default, off). A datapoint z2m maps through `valueConverter.raw` stays a plain position with no state. The rows below
// are tuya.ts's tuyaDatapoints for every cover whose position goes through one of the two converters (the fingerprints of each model from
// zhac-tools/parity/tuya_2026_12_11/inventory.json). The legacy `tuya_cover` fz (TS0601_cover_1 / _2 / M3TYW, lib/legacy.ts:3501) and
// ZB-Sm (legacy zb_sm_cover) are not coverPosition rows and are not touched.
// Task 15: thermostat temperature calibration and the DP35 error report. z2m valueConverter.raw on `local_temperature_calibration` is the
// device value (no divisor; tuya.ts:12254 thermostat_3 DP47, :12441 thermostat_4, :12639 thermostat_5, :25898 thermostat_6, :27661 3regm3h6 DP19,
// :27741 TWC-R01 DP19); divideBy10 on TR-M3Z DP47 (:25818) and ZWT198 / ZWT100 DP19 (:16074; avatto.ts ZWT100); valueConverter.localTemperatureCalibration
// (lib/tuya.ts:1677-1680, a 12-bit wrap: from v > 4000 ? v - 4096 : v, to v < 0 ? 4096 + v : v) on fancoil DP44 (:9279), BAC-002-ALZB DP27 (:9447)
// and TYBAC-006 DP27 (:21994). valueConverter.errorOrBatteryLow (lib/tuya.ts:2899-2907) publishes `error` = the value and returns (value === 1) for
// the row's key: thermostat_3 / _5 / THAH202001 key null (`error` only), thermostat_4 / thermostat_6 / TR-M3Z `fault_alarm`, thermostat_14 `battery_low`.
// Task 16: enum writes by label and plain-number lookups (Q4). z2m valueConverterBasic.lookup (lib/tuya.ts:1521-1534) writes
// utils.getFromLookup(v, map) (lib/utils.ts:715-728): a string tries itself, lower- and upper-cased as a key, a NUMBER is the key with its
// decimal text, so lookup({"1": enum(0), ... "5": enum(4)}) takes 3 -> enum(2) and a number no label names sends nothing. ZHAC sent a
// number as the raw index (fan_switch fan_speed 3 -> raw 3, "speed 4"). A table with a numeric label now reads a number as that label;
// a table without one keeps the raw index (a rule or script that wrote the index keeps working; z2m would ignore it). The plain-number
// lookups (lookup({off: 0, on: 1, previous: 2}) without tuya.enum()) decode from a value OR an enum datapoint (getHandlersForDP
// lib/tuya.ts:4385-4400, tuyaDatapoints `from`) and write the converter's type; ruling Q4: ZHAC keeps its write type and gets a
// decode-only row of the other wire type (dp::lookup_twin, kTuyaDpFlagDecodeOnly).
namespace zhc::devices::saswell {
extern const PreparedDefinition kDef_SEA801;   // Task 21: the one Raw writer that predates the hook
}

using namespace zhc;

namespace {

int g_failures = 0;
void check(bool cond, const char* what) {
    if (!cond) { std::printf("  FAIL: %s\n", what); ++g_failures; }
}
[[maybe_unused]] bool approx(double a, double b, double eps = 0.0006) { return std::fabs(a - b) <= eps; }

using Bytes = std::vector<std::uint8_t>;

// The registries in zhc_adapter.cpp's order: vendor registries, tier E last (as test_parity_sls_w4.cpp).
const std::vector<const PreparedDefinition*>& registries() {
    static std::vector<const PreparedDefinition*> reg;
    if (!reg.empty()) return reg;
    auto add = [&](const PreparedDefinition* const* r, std::size_t n) { reg.insert(reg.end(), r, r + n); };
    add(devices::lumi::kLumiRegistry, devices::lumi::kLumiRegistryCount);
    add(devices::tuya::kTuyaRegistry, devices::tuya::kTuyaRegistryCount);
    add(devices::moes::kMoesRegistry, devices::moes::kMoesRegistryCount);
    add(devices::philips::kPhilipsRegistry, devices::philips::kPhilipsRegistryCount);
    add(devices::sonoff::kSonoffRegistry, devices::sonoff::kSonoffRegistryCount);
    add(devices::heiman::kHeimanRegistry, devices::heiman::kHeimanRegistryCount);
    add(devices::saswell::kSaswellRegistry, devices::saswell::kSaswellRegistryCount);
    add(devices::efekta::kEfektaRegistry, devices::efekta::kEfektaRegistryCount);
    add(devices::schneider::kSchneiderRegistry, devices::schneider::kSchneiderRegistryCount);
    add(devices::ikea::kIkeaRegistry, devices::ikea::kIkeaRegistryCount);
    add(devices::innr::kInnrRegistry, devices::innr::kInnrRegistryCount);
    add(devices::gledopto::kGledoptoRegistry, devices::gledopto::kGledoptoRegistryCount);
    add(devices::sunricher::kSunricherRegistry, devices::sunricher::kSunricherRegistryCount);
    add(devices::namron::kNamronRegistry, devices::namron::kNamronRegistryCount);
    add(devices::ledvance::kLedvanceRegistry, devices::ledvance::kLedvanceRegistryCount);
    add(devices::osram::kOsramRegistry, devices::osram::kOsramRegistryCount);
    add(devices::adeo::kAdeoRegistry, devices::adeo::kAdeoRegistryCount);
    add(devices::legrand::kLegrandRegistry, devices::legrand::kLegrandRegistryCount);
    add(devices::shinasystem::kShinasystemRegistry, devices::shinasystem::kShinasystemRegistryCount);
    add(devices::third_reality::kThirdRealityRegistry, devices::third_reality::kThirdRealityRegistryCount);
    add(devices::robb::kRobbRegistry, devices::robb::kRobbRegistryCount);
    add(devices::paulmann::kPaulmannRegistry, devices::paulmann::kPaulmannRegistryCount);
    add(devices::orvibo::kOrviboRegistry, devices::orvibo::kOrviboRegistryCount);
    add(devices::slacky_diy::kSlackyDiyRegistry, devices::slacky_diy::kSlackyDiyRegistryCount);
    add(devices::nue_3a::kNue3aRegistry, devices::nue_3a::kNue3aRegistryCount);
    add(devices::muller_licht::kMullerLichtRegistry, devices::muller_licht::kMullerLichtRegistryCount);
    add(devices::develco::kDevelcoRegistry, devices::develco::kDevelcoRegistryCount);
    add(devices::iluminize::kIluminizeRegistry, devices::iluminize::kIluminizeRegistryCount);
    add(devices::hive::kHiveRegistry, devices::hive::kHiveRegistryCount);
    add(devices::feibit::kFeibitRegistry, devices::feibit::kFeibitRegistryCount);
    add(devices::yale::kYaleRegistry, devices::yale::kYaleRegistryCount);
    add(devices::sengled::kSengledRegistry, devices::sengled::kSengledRegistryCount);
    add(devices::smartthings::kSmartthingsRegistry, devices::smartthings::kSmartthingsRegistryCount);
    add(devices::yokis::kYokisRegistry, devices::yokis::kYokisRegistryCount);
    add(devices::zemismart::kZemismartRegistry, devices::zemismart::kZemismartRegistryCount);
    add(devices::ewelink::kEwelinkRegistry, devices::ewelink::kEwelinkRegistryCount);
    add(devices::candeo::kCandeoRegistry, devices::candeo::kCandeoRegistryCount);
    add(devices::sylvania::kSylvaniaRegistry, devices::sylvania::kSylvaniaRegistryCount);
    add(devices::sinope::kSinopeRegistry, devices::sinope::kSinopeRegistryCount);
    add(devices::qa::kQaRegistry, devices::qa::kQaRegistryCount);
    add(devices::lincukoo::kLincukooRegistry, devices::lincukoo::kLincukooRegistryCount);
    add(devices::bitron::kBitronRegistry, devices::bitron::kBitronRegistryCount);
    add(devices::aurora_lighting::kAuroraLightingRegistry, devices::aurora_lighting::kAuroraLightingRegistryCount);
    add(devices::immax::kImmaxRegistry, devices::immax::kImmaxRegistryCount);
    add(devices::bosch::kBoschRegistry, devices::bosch::kBoschRegistryCount);
    add(devices::shelly::kShellyRegistry, devices::shelly::kShellyRegistryCount);
    add(devices::owon::kOwonRegistry, devices::owon::kOwonRegistryCount);
    add(devices::adurosmart::kAdurosmartRegistry, devices::adurosmart::kAdurosmartRegistryCount);
    for (std::size_t i = 0; i < devices::tier_e::kTierERegistriesCount; ++i)
        add(devices::tier_e::kTierERegistries[i].reg, devices::tier_e::kTierERegistries[i].count);
    return reg;
}
std::span<const PreparedDefinition* const> all() { return {registries().data(), registries().size()}; }

[[maybe_unused]] const PreparedDefinition* resolve(const char* zm, const char* manu, std::span<const DeviceEndpoint> eps = {}) {
    return find_definition(zm, manu, all(), eps);
}
[[maybe_unused]] bool is(const PreparedDefinition* d, const char* model) { return d && d->model && std::strcmp(d->model, model) == 0; }
[[maybe_unused]] const PreparedDefinition* named(const char* model) {
    for (const PreparedDefinition* d : registries())
        if (is(d, model)) return d;
    return nullptr;
}
[[maybe_unused]] const Expose* find_expose(const PreparedDefinition& d, const char* key) {
    for (std::size_t i = 0; i < d.exposes_count; ++i)
        if (d.exposes[i].name && std::strcmp(d.exposes[i].name, key) == 0) return &d.exposes[i];
    return nullptr;
}

// ── Value builders ──────────────────────────────────────────────────
[[maybe_unused]] constexpr Value str(const char* s)    { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
[[maybe_unused]] constexpr Value bval(bool b)          { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }
[[maybe_unused]] constexpr Value uval(std::uint64_t n) { Value v{}; v.type = ValueType::Uint; v.u = n; return v; }
[[maybe_unused]] constexpr Value ival(std::int64_t n)  { Value v{}; v.type = ValueType::Int; v.i = n; return v; }
[[maybe_unused]] constexpr Value real(float f)         { Value v{}; v.type = ValueType::Float; v.f = f; return v; }

// ── Writes ──────────────────────────────────────────────────────────
// One write: the converter's cluster and frame (the hub patches the TSN, byte 1 of a ZCL frame, afterwards).
struct Enc { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; };
[[maybe_unused]] Enc encode(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx) {
    Enc e{};
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
// Several frames per write (RuntimeContext::tz_frame): frame 0 is the main one, 1..before go first, then after.
// `gap` = the wait before this frame (ms).
struct Enc3 { bool ok = false; std::uint16_t cluster = 0; Bytes frame; TzReadBack rb{}; std::uint8_t before = 0, after = 0; std::uint16_t gap = 0; };
[[maybe_unused]] Enc3 encode_n(const PreparedDefinition& d, const char* key, const Value& v, RuntimeContext& ctx, std::uint8_t frame_no) {
    Enc3 e{};
    std::uint8_t buf[96] = {};
    ctx.tz_frame = frame_no;
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, ctx, std::span<std::uint8_t>(buf, sizeof(buf)));
    ctx.tz_frame = 0;
    if (!r.ok) return e;
    e.ok = true; e.cluster = r.cluster_id; e.rb = r.read_back; e.before = r.frames_before; e.after = r.frames_after; e.gap = r.gap_ms;
    e.frame.assign(buf, buf + r.frame_size);
    return e;
}
void print_frame(const Bytes& f) { for (std::uint8_t b : f) std::printf(" %02X", b); std::printf("\n"); }
[[maybe_unused]] bool bytes_are(const Enc& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) { std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)"); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
[[maybe_unused]] bool bytes_are(const Enc3& e, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.frame == want;
    if (!ok) { std::printf("  %s: got %s:", what, e.ok ? "" : "(refused)"); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
// A Tuya setData frame (0xEF00 command 0x00): the header the hub writes `01 00 00 00 01`, then the datapoint record
// {dp, type, len_hi, len_lo, data...}.
[[maybe_unused]] Bytes tuya_frame(std::initializer_list<std::uint8_t> dps) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01};
    f.insert(f.end(), dps.begin(), dps.end());
    return f;
}

// ── Decodes ─────────────────────────────────────────────────────────
// A Tuya dataReport (0xEF00 command 0x02, sequence 0x0001) carrying one datapoint.
[[maybe_unused]] DispatchResult tuya_report(const PreparedDefinition& d, std::uint8_t dp, std::uint8_t type,
                                            std::vector<std::uint8_t> data, RuntimeContext& ctx) {
    const TuyaDpRecord rec{dp, type, std::span<const std::uint8_t>(data.data(), data.size())};
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    msg.transaction_sequence = 0x0001;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), d, raw, ctx);
}
// A ZCL frame (header and payload as sent) through decode + dispatch.
[[maybe_unused]] DispatchResult zcl(const PreparedDefinition& d, std::uint16_t cluster, const Bytes& frame, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 200;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
[[maybe_unused]] bool has(const DispatchResult& r, const char* key) { return r.merged.find(key) != nullptr; }
[[maybe_unused]] bool b_is(const DispatchResult& r, const char* key, bool want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::Bool && v->b == want;
}
[[maybe_unused]] double f_of(const DispatchResult& r, const char* key) {
    const Value* v = r.merged.find(key);
    if (!v) return -1e18;
    if (v->type == ValueType::Float) return v->f;
    if (v->type == ValueType::Int)   return static_cast<double>(v->i);
    if (v->type == ValueType::Uint)  return static_cast<double>(v->u);
    return -1e18;
}
[[maybe_unused]] bool i_of(const DispatchResult& r, const char* key, std::int64_t want) {
    const Value* v = r.merged.find(key);
    return v && ((v->type == ValueType::Int && v->i == want) ||
                 (v->type == ValueType::Uint && static_cast<std::int64_t>(v->u) == want));
}
[[maybe_unused]] bool s_is(const DispatchResult& r, const char* key, const char* want) {
    const Value* v = r.merged.find(key);
    return v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, want) == 0;
}

// ── Configure: what the hub sends while it configures a device ──────
struct Sent { std::uint8_t ep; std::uint16_t cluster; std::uint8_t cmd; Bytes payload; std::uint16_t manu; };
struct Rec { std::vector<Sent> reads, cmds, binds; };
Rec* g_rec = nullptr;
bool rec_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t manu) {
    if (g_rec) g_rec->reads.push_back({ep, cl, 0, Bytes(ids, ids + 2 * n), manu});
    return true;
}
bool rec_cmd(std::uint16_t, std::uint8_t ep, std::uint16_t cl, std::uint8_t cmd, const std::uint8_t* p, std::uint8_t n,
             std::uint8_t, std::uint16_t manu, std::uint8_t) {
    if (g_rec) g_rec->cmds.push_back({ep, cl, cmd, Bytes(p, p + n), manu});
    return true;
}
bool rec_bind(std::uint16_t, std::uint8_t ep, std::uint16_t cl) {
    if (g_rec) g_rec->binds.push_back({ep, cl, 0, {}, 0});
    return true;
}
[[maybe_unused]] RuntimeContext& rec_ctx(Rec& r) {
    RuntimeContext& ctx = test_ctx();
    g_rec = &r;
    ctx.configure_read = rec_read;
    ctx.configure_cmd  = rec_cmd;
    ctx.configure_bind = rec_bind;
    return ctx;
}

// ── Task 1: ACMELEC AE-720K state writer ────────────────────────────
// z2m tuya.ts:1067-1084 (acmelec_ae720k_state_double_on): "on" (case-folded) -> DP1 true, sleep 220 ms, DP1 true again;
// anything else -> DP1 false, once. z2m only ever receives the words; the hub's web UI sends a Bool.
void t1_ae720k_state() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_mul9abs3");
    if (!d) { check(false, "t1_ae720k_state: TS0601/_TZE284_mul9abs3 resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    const Bytes on  = tuya_frame({1, 0x01, 0x00, 0x01, 0x01});
    const Bytes off = tuya_frame({1, 0x01, 0x00, 0x01, 0x00});

    struct On { const char* what; Value v; };
    const On ons[] = {{"Bool true", bval(true)}, {"Int 1", ival(1)}, {"Uint 1", uval(1)}, {"Str ON", str("ON")}, {"Str on", str("on")}};
    for (const On& c : ons) {
        char what[120];
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> DP1 true", c.what);
        const Enc3 e0 = encode_n(*d, "state", c.v, ctx, 0);
        bytes_are(e0, on, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> one more frame after the first", c.what);
        check(e0.ok && e0.before == 0 && e0.after == 1, what);
        const Enc3 e1 = encode_n(*d, "state", c.v, ctx, 1);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> the second frame repeats DP1 true", c.what);
        bytes_are(e1, on, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> 220 ms before the second frame", c.what);
        check(e1.ok && e1.gap == 220, what);
    }
    // z2m: `String(value).toLowerCase() === "on"`, anything else -> DP1 false (tuya.ts:1070-1075): a word or number the
    // writer does not read as on stays off.
    const On offs[] = {{"Bool false", bval(false)}, {"Int 0", ival(0)}, {"Uint 0", uval(0)}, {"Str OFF", str("OFF")},
                       {"Str off", str("off")}, {"Str maybe", str("maybe")}, {"Uint 2", uval(2)}};
    for (const On& c : offs) {
        char what[120];
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> DP1 false, once", c.what);
        const Enc3 e0 = encode_n(*d, "state", c.v, ctx, 0);
        bytes_are(e0, off, what);
        std::snprintf(what, sizeof what, "t1_ae720k_state: %s -> no second frame", c.what);
        check(e0.ok && e0.after == 0, what);
    }

    // value_as_bool, the reader the writer uses: Bool, 0 / 1, the words in any case; anything else is not read.
    struct Word { Value v; bool read; bool want; };
    const Word words[] = {
        {bval(true), true, true}, {bval(false), true, false}, {uval(1), true, true}, {uval(0), true, false},
        {ival(1), true, true}, {ival(0), true, false}, {uval(2), false, false}, {ival(-1), false, false},
        {str("ON"), true, true}, {str("on"), true, true}, {str("On"), true, true}, {str("OFF"), true, false},
        {str("off"), true, false}, {str("true"), true, true}, {str("false"), true, false}, {str("1"), true, true},
        {str("0"), true, false}, {str("maybe"), false, false}, {str(""), false, false}, {real(1.0f), false, false}};
    for (std::size_t i = 0; i < sizeof words / sizeof words[0]; ++i) {
        const Word& w = words[i];
        bool out = !w.want;   // a refused value must leave this alone
        const bool got = tuya::value_as_bool(w.v, out);
        char what[96];
        std::snprintf(what, sizeof what, "t1_ae720k_state: value_as_bool row %zu (Bool, 0 / 1, the on / off words)", i);
        check(got == w.read && (w.read ? out == w.want : out == !w.want), what);
    }
}

// ── Task 2: PA-44Z and SA12IZL smoke alarms ─────────────────────────
// PA-44Z: z2m lists five TS0601 manufacturer names on one definition (tuya.ts:13871-13877). Two of them
// (_TZE200_m9skfctm, _TZE284_qvzsq3s2) were on a wrong plug-style definition ("TS0601_smoke") with a DP1 smoke that
// was not inverted and a battery on DP14.
void t2_pa44z_match() {
    const PreparedDefinition* rcc = resolve("TS0601", "_TZE200_rccxox8p");
    const PreparedDefinition* m9s = resolve("TS0601", "_TZE200_m9skfctm");
    const PreparedDefinition* qvz = resolve("TS0601", "_TZE284_qvzsq3s2");
    if (!rcc || !m9s || !qvz) { check(false, "t2_pa44z_match: _TZE200_rccxox8p, _TZE200_m9skfctm, _TZE284_qvzsq3s2 resolve"); return; }
    check(m9s == rcc, "t2_pa44z_match: _TZE200_m9skfctm is the _TZE200_rccxox8p definition");
    check(qvz == rcc, "t2_pa44z_match: _TZE284_qvzsq3s2 is the _TZE200_rccxox8p definition");
    check(resolve("TS0601", "_TZE284_rccxox8p") != nullptr, "t2_pa44z_match: _TZE284_rccxox8p still resolves");
    check(resolve("TS0601", "_TZE2841000000_rccxox8p") != nullptr, "t2_pa44z_match: _TZE2841000000_rccxox8p still resolves");
    check(named("TS0601_smoke") == nullptr, "t2_pa44z_match: no TS0601_smoke definition is registered any more");

    RuntimeContext& ctx = test_ctx();
    struct Fp { const char* name; const PreparedDefinition* d; };
    const Fp fps[] = {{"_TZE200_m9skfctm", m9s}, {"_TZE284_qvzsq3s2", qvz}};
    for (const Fp& f : fps) {
        char what[120];
        // z2m trueFalse0 (`v === 0`): wire 0 = smoke detected, 1 = all clear. The device sends DP1 as an enum (Tuya
        // smoke_sensor_status, type 0x04): that is the wire type z2m reads and the safety-relevant one.
        DispatchResult r = tuya_report(*f.d, 1, 0x04, {0x00}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP1 enum 0 -> smoke true", f.name);
        check(b_is(r, "smoke", true), what);
        r = tuya_report(*f.d, 1, 0x04, {0x01}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP1 enum 1 -> smoke false", f.name);
        check(b_is(r, "smoke", false), what);
        // A bool-typed DP1 (not what the device sends): z2m's getDataValue gives a JS boolean, so `v === 0` is false for
        // both and z2m publishes smoke false. ZHAC reads it as 0 / 1 (the shared table's Bool row takes any wire type),
        // which keeps an alarm reported that way visible; pinned here as the ZHAC behaviour, not as z2m parity.
        r = tuya_report(*f.d, 1, 0x01, {0x00}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP1 bool 0 -> smoke true", f.name);
        check(b_is(r, "smoke", true), what);
        r = tuya_report(*f.d, 1, 0x01, {0x01}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP1 bool 1 -> smoke false", f.name);
        check(b_is(r, "smoke", false), what);
        // z2m: [15, "battery", raw]; there is no battery datapoint 14.
        r = tuya_report(*f.d, 15, 0x02, {0x00, 0x00, 0x00, 85}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP15 value 85 -> battery 85", f.name);
        check(i_of(r, "battery", 85), what);
        r = tuya_report(*f.d, 14, 0x02, {0x00, 0x00, 0x00, 55}, ctx);
        std::snprintf(what, sizeof what, "t2_pa44z_match: %s DP14 publishes no battery", f.name);
        check(!has(r, "battery"), what);
    }
}

// SA12IZL (z2m "Smart smoke alarm"): `_TZE200_5d3vhjro` was a metering plug (state, energy, current, power).
void t2_sa12izl() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_5d3vhjro");
    if (!d) { check(false, "t2_sa12izl: TS0601/_TZE200_5d3vhjro resolves"); return; }
    check(is(d, "SA12IZL"), "t2_sa12izl: model SA12IZL");
    check(d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t2_sa12izl: vendor Tuya");
    check(d->tuya_legacy_datapoints, "t2_sa12izl: legacy Tuya datapoints (z2m legacy fz: no retransmit filter)");

    // z2m exposes (tuya.ts:14103-14108): battery, smoke, battery_level, alarm, silence_siren.
    check(d->exposes_count == 5, "t2_sa12izl: exactly the five z2m exposes");
    const Expose* bat = find_expose(*d, "battery");
    const Expose* smk = find_expose(*d, "smoke");
    const Expose* lvl = find_expose(*d, "battery_level");
    const Expose* alm = find_expose(*d, "alarm");
    const Expose* sil = find_expose(*d, "silence_siren");
    check(bat && bat->type == ExposeType::Numeric && bat->access == Access::State, "t2_sa12izl: battery Numeric, State");
    check(smk && smk->type == ExposeType::Binary && smk->access == Access::State, "t2_sa12izl: smoke Binary, State");
    check(lvl && lvl->type == ExposeType::Enum && lvl->access == Access::State && lvl->enum_count == 3 &&
          std::strcmp(lvl->enum_values[0], "low") == 0 && std::strcmp(lvl->enum_values[1], "middle") == 0 &&
          std::strcmp(lvl->enum_values[2], "high") == 0, "t2_sa12izl: battery_level Enum low / middle / high, State");
    check(alm && alm->type == ExposeType::Binary && alm->access == Access::StateSet, "t2_sa12izl: alarm Binary, StateSet");
    check(sil && sil->type == ExposeType::Binary && sil->access == Access::StateSet, "t2_sa12izl: silence_siren Binary, StateSet");
    check(find_expose(*d, "state") == nullptr, "t2_sa12izl: no plug `state` expose");

    RuntimeContext& ctx = test_ctx();
    // legacy.ts:1261: `smoke = (value === 0)` on a number: an enum (type 4) or a value (type 2) datapoint.
    DispatchResult r = tuya_report(*d, 1, 0x04, {0x00}, ctx);
    check(b_is(r, "smoke", true), "t2_sa12izl: DP1 enum 0 -> smoke true");
    r = tuya_report(*d, 1, 0x04, {0x01}, ctx);
    check(b_is(r, "smoke", false), "t2_sa12izl: DP1 enum 1 -> smoke false");
    r = tuya_report(*d, 1, 0x02, {0x00, 0x00, 0x00, 0x00}, ctx);
    check(b_is(r, "smoke", true), "t2_sa12izl: DP1 value 0 -> smoke true");
    r = tuya_report(*d, 1, 0x02, {0x00, 0x00, 0x00, 0x01}, ctx);
    check(b_is(r, "smoke", false), "t2_sa12izl: DP1 value 1 -> smoke false");
    r = tuya_report(*d, 15, 0x02, {0x00, 0x00, 0x00, 70}, ctx);
    check(i_of(r, "battery", 70), "t2_sa12izl: DP15 value 70 -> battery 70");
    r = tuya_report(*d, 16, 0x01, {0x01}, ctx);
    check(b_is(r, "silence_siren", true), "t2_sa12izl: DP16 bool 1 -> silence_siren true");
    r = tuya_report(*d, 16, 0x01, {0x00}, ctx);
    check(b_is(r, "silence_siren", false), "t2_sa12izl: DP16 bool 0 -> silence_siren false");
    r = tuya_report(*d, 20, 0x04, {0x00}, ctx);
    check(b_is(r, "alarm", true), "t2_sa12izl: DP20 enum 0 -> alarm true");
    r = tuya_report(*d, 20, 0x04, {0x01}, ctx);
    check(b_is(r, "alarm", false), "t2_sa12izl: DP20 enum 1 -> alarm false");
    // The plug datapoints are gone: z2m's SA12IZL fz reads only DP1 / 15 / 16 / 20.
    r = tuya_report(*d, 19, 0x02, {0x00, 0x00, 0x03, 0xE8}, ctx);
    check(!has(r, "power") && !has(r, "state"), "t2_sa12izl: DP19 no longer publishes power");
    r = tuya_report(*d, 1, 0x01, {0x01}, ctx);
    check(!has(r, "state"), "t2_sa12izl: DP1 no longer publishes the plug `state`");

    // legacy.ts:4033-4047: silence_siren -> sendDataPointBool(16, value); alarm -> sendDataPointEnum(20, value ? 0 : 1).
    bytes_are(encode(*d, "silence_siren", bval(true), ctx), tuya_frame({16, 0x01, 0, 1, 1}), "t2_sa12izl: silence_siren true -> DP16 bool 1");
    bytes_are(encode(*d, "silence_siren", bval(false), ctx), tuya_frame({16, 0x01, 0, 1, 0}), "t2_sa12izl: silence_siren false -> DP16 bool 0");
    bytes_are(encode(*d, "alarm", bval(true), ctx), tuya_frame({20, 0x04, 0, 1, 0}), "t2_sa12izl: alarm true -> DP20 enum 0");
    bytes_are(encode(*d, "alarm", bval(false), ctx), tuya_frame({20, 0x04, 0, 1, 1}), "t2_sa12izl: alarm false -> DP20 enum 1");
}

// ── Task 3: smoke alarm datapoints ──────────────────────────────────
// z2m tuya.ts:13810-14090. The boolean datapoints behind Binary exposes (`valueConverter.raw` / `onOff`, type-agnostic
// getDataValue) were Numeric rows in ZHAC: a Bool report was dropped and the write was refused. Each is now one Bool row.

// The rows of a definition's Tuya datapoint map on one datapoint: how many, how many carry `key`, how many of those have
// `type`. A Numeric row left behind a Bool retype would be a second row on the datapoint (Review Focus 2).
struct DpCount { int on_dp = 0; int with_key = 0; int typed = 0; };
DpCount dp_count(const PreparedDefinition& d, std::uint8_t dp, const char* key, TuyaDpType type) {
    DpCount c{};
    for (std::uint8_t i = 0; i < d.from_zigbee_count; ++i) {
        const FzConverter* f = d.from_zigbee[i];
        if (!f || f->family != FrameFamily::TuyaDp || f->fn.tuya_fn != &tuya::fz_tuya_datapoints || !f->user_config) continue;
        const auto* map = static_cast<const tuya::TuyaDatapointMap*>(f->user_config);
        for (std::uint8_t j = 0; j < map->count; ++j) {
            const auto& e = map->entries[j];
            if (e.dp_id != dp) continue;
            ++c.on_dp;
            if (e.out_key && std::strcmp(e.out_key, key) == 0) { ++c.with_key; if (e.type == type) ++c.typed; }
        }
    }
    return c;
}
// DP `dp` carries exactly one row, `key`, of `type`.
bool only_row(const PreparedDefinition& d, std::uint8_t dp, const char* key, TuyaDpType type) {
    const DpCount c = dp_count(d, dp, key, type);
    return c.on_dp == 1 && c.with_key == 1 && c.typed == 1;
}
// DP `dp` carries exactly the row `key` of `type` and its decode-only twin of `twin` (Task 16, dp::lookup_twin): two rows, one of each type.
// The pair is checked in detail (order, flag, table) in t16_twin.
bool row_and_twin(const PreparedDefinition& d, std::uint8_t dp, const char* key, TuyaDpType type, TuyaDpType twin) {
    const DpCount a = dp_count(d, dp, key, type), b = dp_count(d, dp, key, twin);
    return a.on_dp == 2 && a.with_key == 2 && a.typed == 1 && b.typed == 1;
}

// A boolean datapoint behind `key`: a Bool report (type 0x01) decodes both ways, the row is the only one on the datapoint,
// and (when `writable`) a Bool writes back as the Bool frame z2m sends.
void t3_bool_dp(const PreparedDefinition& d, const char* who, std::uint8_t dp, const char* key, bool writable) {
    RuntimeContext& ctx = test_ctx();
    char what[160];
    DispatchResult r = tuya_report(d, dp, 0x01, {0x01}, ctx);
    std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP%u bool 1 -> %s true", who, unsigned(dp), key);
    check(b_is(r, key, true), what);
    r = tuya_report(d, dp, 0x01, {0x00}, ctx);
    std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP%u bool 0 -> %s false", who, unsigned(dp), key);
    check(b_is(r, key, false), what);
    std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP%u is one Bool row `%s` (no Numeric row left)", who, unsigned(dp), key);
    check(only_row(d, dp, key, TuyaDpType::Bool), what);
    if (!writable) return;
    std::snprintf(what, sizeof what, "t3_smoke_rows: %s %s true -> DP%u bool 1", who, key, unsigned(dp));
    bytes_are(encode(d, key, bval(true), ctx), tuya_frame({dp, 0x01, 0, 1, 1}), what);
    std::snprintf(what, sizeof what, "t3_smoke_rows: %s %s false -> DP%u bool 0", who, key, unsigned(dp));
    bytes_are(encode(d, key, bval(false), ctx), tuya_frame({dp, 0x01, 0, 1, 0}), what);
}

// TS0601_smoke_co (tuya.ts:14036-14090; TS0601 / _TZE284_6ycgarab, _TZE284_aoah6bv8).
void t3_smoke_co() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_6ycgarab");
    if (!d) { check(false, "t3_smoke_rows: smoke_co _TZE284_6ycgarab resolves"); return; }
    check(resolve("TS0601", "_TZE284_aoah6bv8") == d, "t3_smoke_rows: smoke_co _TZE284_aoah6bv8 is the same definition");
    RuntimeContext& ctx = test_ctx();
    // DP1 (null key, enum {alarm 0, none 1, detecting 2, unknown 3}): ONE report fills `smoke_state` (the word) and `smoke`
    // (= the word is "alarm").
    struct St { std::uint8_t raw; const char* word; bool smoke; };
    const St sts[] = {{0, "alarm", true}, {1, "none", false}, {2, "detecting", false}, {3, "unknown", false}};
    for (const St& s : sts) {
        const DispatchResult r = tuya_report(*d, 1, 0x04, {s.raw}, ctx);
        char what[120];
        std::snprintf(what, sizeof what, "t3_smoke_rows: smoke_co DP1 enum %u -> smoke_state \"%s\"", unsigned(s.raw), s.word);
        check(s_is(r, "smoke_state", s.word), what);
        std::snprintf(what, sizeof what, "t3_smoke_rows: smoke_co DP1 enum %u -> smoke %s", unsigned(s.raw), s.smoke ? "true" : "false");
        check(b_is(r, "smoke", s.smoke), what);
    }
    // The two keys are two rows on DP1 (smoke_state, smoke), nothing else.
    check(dp_count(*d, 1, "smoke_state", TuyaDpType::Enum).on_dp == 2 && dp_count(*d, 1, "smoke_state", TuyaDpType::Enum).typed == 1 &&
          dp_count(*d, 1, "smoke", TuyaDpType::Enum).typed == 1, "t3_smoke_rows: smoke_co DP1 is exactly the smoke_state and smoke Enum rows");
    // DP18 (trueFalseEnum0) is unchanged.
    check(b_is(tuya_report(*d, 18, 0x04, {0x00}, ctx), "carbon_monoxide", true), "t3_smoke_rows: smoke_co DP18 enum 0 -> carbon_monoxide true");
    check(b_is(tuya_report(*d, 18, 0x04, {0x01}, ctx), "carbon_monoxide", false), "t3_smoke_rows: smoke_co DP18 enum 1 -> carbon_monoxide false");
    t3_bool_dp(*d, "smoke_co", 16, "silence", true);
    t3_bool_dp(*d, "smoke_co", 17, "alarm_switch", true);
    // bindBasicOnConfigure (lib/tuya.ts:1356, configureBindBasic): genBasic on endpoint 1.
    bool bound = false;
    for (std::uint8_t i = 0; i < d->bindings_count; ++i)
        if (d->bindings[i].endpoint == 1 && d->bindings[i].cluster_id == 0x0000) bound = true;
    check(bound, "t3_smoke_rows: smoke_co binds genBasic {1, 0x0000}");
}

// smoke_1 (tuya.ts:13817; _TZE200_0zaf1cr8, _TZE204_ntcy3xu1, _TZE284_0zaf1cr8), smoke_6 (:13833; _TZE200_ntcy3xu1),
// smoke_5 (:13942; _TZE200_ytibqbra): DP4 tamper raw behind e.tamper().
void t3_smoke_tamper() {
    struct Fp { const char* mfr; const char* who; };
    const Fp fps[] = {{"_TZE200_0zaf1cr8", "smoke_1"}, {"_TZE204_ntcy3xu1", "smoke_1"}, {"_TZE284_0zaf1cr8", "smoke_1"},
                      {"_TZE200_ntcy3xu1", "smoke_6"}, {"_TZE200_ytibqbra", "smoke_5"}};
    RuntimeContext& ctx = test_ctx();
    for (const Fp& f : fps) {
        const PreparedDefinition* d = resolve("TS0601", f.mfr);
        if (!d) { check(false, "t3_smoke_rows: smoke_1/5/6 fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "%s %s", f.who, f.mfr);
        t3_bool_dp(*d, who, 4, "tamper", false);
        // Unchanged: DP1 smoke is trueFalse0 (0 = alarm).
        char what[120];
        std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP1 enum 0 -> smoke true", who);
        check(b_is(tuya_report(*d, 1, 0x04, {0x00}, ctx), "smoke", true), what);
    }
    // smoke_1 DP14 battery_low is trueFalse0 too; smoke_6 DP14 is the battery_state enum.
    check(b_is(tuya_report(*resolve("TS0601", "_TZE200_0zaf1cr8"), 14, 0x01, {0x00}, ctx), "battery_low", true),
          "t3_smoke_rows: smoke_1 DP14 bool 0 -> battery_low true");
    check(s_is(tuya_report(*resolve("TS0601", "_TZE200_ntcy3xu1"), 14, 0x04, {0x02}, ctx), "battery_state", "high"),
          "t3_smoke_rows: smoke_6 DP14 enum 2 -> battery_state high");
    // smoke_5: DP16 silence (raw behind tuya.exposes.silence(), STATE_SET) reads and writes as a Bool.
    const PreparedDefinition* s5 = resolve("TS0601", "_TZE200_ytibqbra");
    if (s5) t3_bool_dp(*s5, "smoke_5", 16, "silence", true);
}

// ZSS-QY-SSD-A-EN (tuya.ts:14009; _TZE200_e2bedvo9, _TZE200_dnz6yvl2, _TZE284_e2bedvo9): DP16 silence and DP17 self_test,
// tuya.exposes.silence() / selfTest() = Binary(true, false) STATE_SET.
void t3_zss_qy() {
    for (const char* mfr : {"_TZE200_e2bedvo9", "_TZE200_dnz6yvl2", "_TZE284_e2bedvo9"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t3_smoke_rows: ZSS-QY fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "ZSS-QY %s", mfr);
        t3_bool_dp(*d, who, 16, "silence", true);
        t3_bool_dp(*d, who, 17, "self_test", true);
        const Expose* st = find_expose(*d, "self_test");
        check(st && st->type == ExposeType::Binary && st->access == Access::StateSet, "t3_smoke_rows: ZSS-QY self_test Binary, StateSet");
    }
}

// HS2SA-1 (tuya.ts:13848; _TZE204_ai4rqhky, _TZE284_ai4rqhky) and Moes ZSS-HM-SSD01 (moes.ts:1955; _TZE200_vawy74yh,
// _TZE204_vawy74yh, _TZE284_vawy74yh, the same table): DP9 self_test lookup {checking 0, check_success 1, check_failure 2}.
void t3_self_test_lookup() {
    RuntimeContext& ctx = test_ctx();
    for (const char* mfr : {"_TZE204_ai4rqhky", "_TZE284_ai4rqhky", "_TZE200_vawy74yh", "_TZE204_vawy74yh", "_TZE284_vawy74yh"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t3_smoke_rows: HS2SA-1 / ZSS-HM-SSD01 fingerprint resolves"); continue; }
        const char* words[] = {"checking", "check_success", "check_failure"};
        for (std::uint8_t i = 0; i < 3; ++i) {
            char what[120];
            std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP9 enum %u -> self_test \"%s\"", mfr, unsigned(i), words[i]);
            check(s_is(tuya_report(*d, 9, 0x04, {i}, ctx), "self_test", words[i]), what);
        }
        char what[120];
        std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP9 enum 3 publishes no self_test (z2m lookup throws)", mfr);
        check(!has(tuya_report(*d, 9, 0x04, {0x03}, ctx), "self_test"), what);
        std::snprintf(what, sizeof what, "t3_smoke_rows: %s DP9 is the Enum row `self_test` and its decode-only value twin", mfr);
        check(row_and_twin(*d, 9, "self_test", TuyaDpType::Enum, TuyaDpType::Numeric), what);
        // The Moes ZSS-HM-SSD01 definitions carry placeholder exposes (moes.ts, not this round's file): decode only there.
        if (std::strstr(mfr, "ai4rqhky")) {
            const Expose* st = find_expose(*d, "self_test");
            check(st && st->type == ExposeType::Enum && st->access == Access::State && st->enum_count == 3, "t3_smoke_rows: HS2SA-1 self_test Enum, State, 3 words");
        }
        // The rest of the table is unchanged: DP14 battery_state, DP15 battery, DP16 silence (Bool, ON/OFF).
        check(s_is(tuya_report(*d, 14, 0x04, {0x02}, ctx), "battery_state", "high"), "t3_smoke_rows: HS2SA-1 DP14 enum 2 -> battery_state high");
        check(i_of(tuya_report(*d, 15, 0x02, {0, 0, 0, 80}, ctx), "battery", 80), "t3_smoke_rows: HS2SA-1 DP15 value 80 -> battery 80");
        t3_bool_dp(*d, mfr, 16, "silence", true);
    }
}

// TS0601_smoke_3 (tuya.ts:13903; _TZE200_ux5v4dbd): exposes smoke and battery_state.
void t3_smoke_3() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_ux5v4dbd");
    if (!d) { check(false, "t3_smoke_rows: smoke_3 _TZE200_ux5v4dbd resolves"); return; }
    check(d->exposes_count == 2, "t3_smoke_rows: smoke_3 has exactly the two z2m exposes");
    const Expose* smk = find_expose(*d, "smoke");
    const Expose* bat = find_expose(*d, "battery_state");
    check(smk && smk->type == ExposeType::Binary && smk->access == Access::State, "t3_smoke_rows: smoke_3 smoke Binary, State");
    check(bat && bat->type == ExposeType::Enum && bat->access == Access::State && bat->enum_count == 3 &&
          std::strcmp(bat->enum_values[0], "low") == 0 && std::strcmp(bat->enum_values[1], "medium") == 0 &&
          std::strcmp(bat->enum_values[2], "high") == 0 && bat->category == ExposeCategory::Diagnostic,
          "t3_smoke_rows: smoke_3 battery_state Enum low / medium / high, State, Diagnostic");
    RuntimeContext& ctx = test_ctx();
    check(b_is(tuya_report(*d, 1, 0x04, {0x00}, ctx), "smoke", true), "t3_smoke_rows: smoke_3 DP1 enum 0 -> smoke true");
    check(b_is(tuya_report(*d, 1, 0x04, {0x01}, ctx), "smoke", false), "t3_smoke_rows: smoke_3 DP1 enum 1 -> smoke false");
    check(s_is(tuya_report(*d, 14, 0x04, {0x01}, ctx), "battery_state", "medium"), "t3_smoke_rows: smoke_3 DP14 enum 1 -> battery_state medium");
}

// PA-44Z (tuya.ts:13877; _TZE200_rccxox8p, _TZE284_rccxox8p, _TZE200_m9skfctm, _TZE284_qvzsq3s2): DP11 device_fault (raw,
// Binary), DP16 silence (raw, STATE_SET), DP101 test (raw, Binary). DP1 smoke is Task 2's and stays as it is.
void t3_pa44z() {
    for (const char* mfr : {"_TZE200_rccxox8p", "_TZE284_rccxox8p", "_TZE200_m9skfctm", "_TZE284_qvzsq3s2"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t3_smoke_rows: PA-44Z fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "PA-44Z %s", mfr);
        t3_bool_dp(*d, who, 11, "device_fault", false);
        t3_bool_dp(*d, who, 16, "silence", true);
        t3_bool_dp(*d, who, 101, "test", false);
        check(b_is(tuya_report(*d, 1, 0x04, {0x00}, test_ctx()), "smoke", true), "t3_smoke_rows: PA-44Z DP1 enum 0 still -> smoke true");
    }
}

void t3_smoke_rows() {
    t3_smoke_co();
    t3_smoke_tamper();
    t3_zss_qy();
    t3_self_test_lookup();
    t3_smoke_3();
    t3_pa44z();
}

// ── Task 4: gas / CO detectors ──────────────────────────────────────
// A boolean datapoint behind `key`, as t3_bool_dp (decode both ways, one Bool row, write as a Bool when `writable`).
void t4_bool_dp(const PreparedDefinition& d, const char* who, std::uint8_t dp, const char* key, bool writable) {
    RuntimeContext& ctx = test_ctx();
    char what[160];
    DispatchResult r = tuya_report(d, dp, 0x01, {0x01}, ctx);
    std::snprintf(what, sizeof what, "t4_gas_rows: %s DP%u bool 1 -> %s true", who, unsigned(dp), key);
    check(b_is(r, key, true), what);
    r = tuya_report(d, dp, 0x01, {0x00}, ctx);
    std::snprintf(what, sizeof what, "t4_gas_rows: %s DP%u bool 0 -> %s false", who, unsigned(dp), key);
    check(b_is(r, key, false), what);
    std::snprintf(what, sizeof what, "t4_gas_rows: %s DP%u is one Bool row `%s` (no Numeric row left)", who, unsigned(dp), key);
    check(only_row(d, dp, key, TuyaDpType::Bool), what);
    if (!writable) return;
    std::snprintf(what, sizeof what, "t4_gas_rows: %s %s true -> DP%u bool 1", who, key, unsigned(dp));
    bytes_are(encode(d, key, bval(true), ctx), tuya_frame({dp, 0x01, 0, 1, 1}), what);
    std::snprintf(what, sizeof what, "t4_gas_rows: %s %s false -> DP%u bool 0", who, key, unsigned(dp));
    bytes_are(encode(d, key, bval(false), ctx), tuya_frame({dp, 0x01, 0, 1, 0}), what);
}

// z2m `lookup({none: 0, fault: 1, serious_fault: 2, sensor_fault: 3, probe_fault: 4, power_fault: 5})`, plain numbers: the
// device reports a value datapoint (type 2). Task 16 added the decode-only enum twin (t16_twins), so an enum-typed report reads too.
void t4_fault_dp(const PreparedDefinition& d, const char* who) {
    RuntimeContext& ctx = test_ctx();
    static const char* const words[] = {"none", "fault", "serious_fault", "sensor_fault", "probe_fault", "power_fault"};
    for (std::uint8_t i = 0; i < 6; ++i) {
        char what[160];
        std::snprintf(what, sizeof what, "t4_gas_rows: %s DP11 value %u -> fault \"%s\"", who, unsigned(i), words[i]);
        check(s_is(tuya_report(d, 11, 0x02, {0, 0, 0, i}, ctx), "fault", words[i]), what);
    }
    char what[160];
    std::snprintf(what, sizeof what, "t4_gas_rows: %s DP11 value 6 publishes no fault (z2m lookup throws)", who);
    check(!has(tuya_report(d, 11, 0x02, {0, 0, 0, 6}, ctx), "fault"), what);
    std::snprintf(what, sizeof what, "t4_gas_rows: %s DP11 is the Numeric row `fault` and its decode-only enum twin", who);
    check(row_and_twin(d, 11, "fault", TuyaDpType::Numeric, TuyaDpType::Enum), what);
}

// The datapoint map a definition decodes with (its fz_tuya_datapoints converter).
const tuya::TuyaDatapointMap* dp_map_of(const PreparedDefinition& d) {
    for (std::uint8_t i = 0; i < d.from_zigbee_count; ++i) {
        const FzConverter* f = d.from_zigbee[i];
        if (f && f->family == FrameFamily::TuyaDp && f->fn.tuya_fn == &tuya::fz_tuya_datapoints && f->user_config)
            return static_cast<const tuya::TuyaDatapointMap*>(f->user_config);
    }
    return nullptr;
}

// TS0601_gas_sensor_1 (tuya.ts:5055; _TZE200_ggev5fsl, _TZE200_u319yc66, _TZE200_kvpwq8z7, _TZE204_kvpwq8z7): DP8 self_test and
// DP16 silence are `raw` behind tuya.exposes.selfTest() / silence() (Binary, STATE_SET).
void t4_gas_sensor_1() {
    RuntimeContext& ctx = test_ctx();
    for (const char* mfr : {"_TZE200_ggev5fsl", "_TZE200_u319yc66", "_TZE200_kvpwq8z7", "_TZE204_kvpwq8z7"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t4_gas_rows: gas_sensor_1 fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "gas_sensor_1 %s", mfr);
        t4_bool_dp(*d, who, 8, "self_test", true);
        t4_bool_dp(*d, who, 16, "silence", true);
        // Unchanged: DP1 gas trueFalse0 (wire 0 = gas), DP11 fault_alarm trueFalse1.
        check(b_is(tuya_report(*d, 1, 0x01, {0x00}, ctx), "gas", true), "t4_gas_rows: gas_sensor_1 DP1 bool 0 -> gas true");
        check(b_is(tuya_report(*d, 11, 0x01, {0x01}, ctx), "fault_alarm", true), "t4_gas_rows: gas_sensor_1 DP11 bool 1 -> fault_alarm true");
    }
}

// TS0601_gas_sensor_2 (tuya.ts:5079; _TZE200_yojqa8xn, _TZE204_zougpkpy, _TZE204_chbyv06x, _TZE204_yojqa8xn, _TZE284_chbyv06x,
// _TZE28C1000000_chbyv06x): DP8 self_test, DP16 silence raw (STATE_SET), DP10 preheat raw (STATE); `[13, null, null]` drops DP13.
void t4_gas_sensor_2() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* c28 = resolve("TS0601", "_TZE28C1000000_chbyv06x");
    check(c28 && c28 == resolve("TS0601", "_TZE284_chbyv06x"), "t4_gas_rows: _TZE28C1000000_chbyv06x is the _TZE284_chbyv06x definition");
    for (const char* mfr : {"_TZE200_yojqa8xn", "_TZE204_zougpkpy", "_TZE204_chbyv06x", "_TZE204_yojqa8xn", "_TZE284_chbyv06x",
                            "_TZE28C1000000_chbyv06x"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t4_gas_rows: gas_sensor_2 fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "gas_sensor_2 %s", mfr);
        t4_bool_dp(*d, who, 8, "self_test", true);
        t4_bool_dp(*d, who, 16, "silence", true);
        t4_bool_dp(*d, who, 10, "preheat", false);
        // DP13 (alarm_switch) is ignored: a frame with only DP13 publishes nothing, whatever its wire type.
        char what[160];
        for (std::uint8_t type : {std::uint8_t(0x01), std::uint8_t(0x02), std::uint8_t(0x04)}) {
            const DispatchResult r = tuya_report(*d, 13, type, type == 0x02 ? std::vector<std::uint8_t>{0, 0, 0, 1} : std::vector<std::uint8_t>{1}, ctx);
            std::snprintf(what, sizeof what, "t4_gas_rows: %s DP13 (type %u) publishes nothing (no dp_13, no alarm_switch)", who, unsigned(type));
            check(!has(r, "dp_13") && !has(r, "alarm_switch"), what);
        }
        std::snprintf(what, sizeof what, "t4_gas_rows: %s DP13 is one row, with no key", who);
        check(dp_count(*d, 13, "alarm_switch", TuyaDpType::Raw).on_dp == 1 && dp_count(*d, 13, "alarm_switch", TuyaDpType::Raw).with_key == 0, what);
        // Unchanged: DP1 gas trueFalseEnum0, DP2 gas_value / 10, DP9 self_test_result.
        check(b_is(tuya_report(*d, 1, 0x04, {0x00}, ctx), "gas", true), "t4_gas_rows: gas_sensor_2 DP1 enum 0 -> gas true");
        check(f_of(tuya_report(*d, 2, 0x02, {0, 0, 0, 25}, ctx), "gas_value") > 2.49 &&
              f_of(tuya_report(*d, 2, 0x02, {0, 0, 0, 25}, ctx), "gas_value") < 2.51, "t4_gas_rows: gas_sensor_2 DP2 value 25 -> gas_value 2.5");
    }
}

// TS0601_gas_sensor_4 (tuya.ts:5144; _TZE200_mby4kbtq, _TZE204_mby4kbtq, _TZE204_uo8qcagc, _TZE284_uo8qcagc): DP10 preheat (STATE),
// DP13 alarm_switch and DP16 silence (STATE_SET) are `raw`. GA01 (tuya.ts:5228; _TZE200_ioxkjvuz): DP16 preheat (STATE).
void t4_gas_sensor_4_ga01() {
    for (const char* mfr : {"_TZE200_mby4kbtq", "_TZE204_mby4kbtq", "_TZE204_uo8qcagc", "_TZE284_uo8qcagc"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t4_gas_rows: gas_sensor_4 fingerprint resolves"); continue; }
        char who[64];
        std::snprintf(who, sizeof who, "gas_sensor_4 %s", mfr);
        t4_bool_dp(*d, who, 10, "preheat", false);
        t4_bool_dp(*d, who, 13, "alarm_switch", true);
        t4_bool_dp(*d, who, 16, "silence", true);
        check(b_is(tuya_report(*d, 1, 0x01, {0x00}, test_ctx()), "gas", true), "t4_gas_rows: gas_sensor_4 DP1 bool 0 -> gas true");
    }
    const PreparedDefinition* ga = resolve("TS0601", "_TZE200_ioxkjvuz");
    if (!ga) { check(false, "t4_gas_rows: GA01 _TZE200_ioxkjvuz resolves"); return; }
    t4_bool_dp(*ga, "GA01", 16, "preheat", false);
    check(b_is(tuya_report(*ga, 1, 0x01, {0x00}, test_ctx()), "gas", true), "t4_gas_rows: GA01 DP1 bool 0 -> gas true");
}

// JKD-816COM-Z (tuya.ts:30410; _TZE204_qaxkdgyt): DP1 gas, DP18 carbon_monoxide, DP16 silence are `raw` behind binary exposes
// (no inversion); DP11 fault is a plain-number lookup. ZB-DG03 (tuya.ts:5247; _TZE204_v6iczj35): DP11 fault, same lookup.
void t4_jkd_zbdg03() {
    const PreparedDefinition* jkd = resolve("TS0601", "_TZE204_qaxkdgyt");
    if (!jkd) { check(false, "t4_gas_rows: JKD-816COM-Z _TZE204_qaxkdgyt resolves"); }
    else {
        t4_bool_dp(*jkd, "JKD-816COM-Z", 1, "gas", false);
        t4_bool_dp(*jkd, "JKD-816COM-Z", 18, "carbon_monoxide", false);
        t4_bool_dp(*jkd, "JKD-816COM-Z", 16, "silence", true);
        t4_fault_dp(*jkd, "JKD-816COM-Z");
        // Unchanged: DP2 gas_value, DP19 co (raw), DP9 self_test lookup.
        check(i_of(tuya_report(*jkd, 19, 0x02, {0, 0, 0, 12}, test_ctx()), "co", 12), "t4_gas_rows: JKD-816COM-Z DP19 value 12 -> co 12");
        check(s_is(tuya_report(*jkd, 9, 0x04, {0x01}, test_ctx()), "self_test", "check_success"), "t4_gas_rows: JKD-816COM-Z DP9 enum 1 -> self_test check_success");
    }
    const PreparedDefinition* zb = resolve("TS0601", "_TZE204_v6iczj35");
    if (!zb) { check(false, "t4_gas_rows: ZB-DG03 _TZE204_v6iczj35 resolves"); return; }
    t4_fault_dp(*zb, "ZB-DG03");
    // Unchanged: DP1 gas trueFalseEnum0, DP10 preheat trueFalse1, DP12 lifecycle trueFalse0.
    check(b_is(tuya_report(*zb, 1, 0x04, {0x00}, test_ctx()), "gas", true), "t4_gas_rows: ZB-DG03 DP1 enum 0 -> gas true");
    check(b_is(tuya_report(*zb, 10, 0x04, {0x01}, test_ctx()), "preheat", true), "t4_gas_rows: ZB-DG03 DP10 enum 1 -> preheat true");
    check(b_is(tuya_report(*zb, 12, 0x04, {0x00}, test_ctx()), "lifecycle", true), "t4_gas_rows: ZB-DG03 DP12 enum 0 -> lifecycle true");
}

// DCR-CO (tuya.ts:5046; _TZE200_7bztmfm1, _TZE204_7bztmfm1): e.carbon_monoxide() and e.co() are State, `co` in ppm (exposes.ts:1019).
// The definition carries no expose list: the hub derives it from the datapoint map, and read_only_key() is what marks `co` State.
// The same list gains `battery_level` (exposes.ts: enum, STATE) and `formaldehyd` (exposes.ts:1097, mg/m³, STATE).
void t4_dcr_co_exposes() {
    Expose ex[8];
    const char* labels[8];
    for (const char* mfr : {"_TZE200_7bztmfm1", "_TZE204_7bztmfm1"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        const tuya::TuyaDatapointMap* map = d ? dp_map_of(*d) : nullptr;
        if (!map) { check(false, "t4_gas_rows: DCR-CO resolves and carries a datapoint map"); continue; }
        const std::size_t n = d->exposes_count ? d->exposes_count : tuya::exposes_from_dp_map(*map, ex, 8, labels, 8);
        const Expose* const exs = d->exposes_count ? d->exposes : ex;
        auto find = [&](const char* k) -> const Expose* {
            for (std::size_t i = 0; i < n; ++i) if (exs[i].name && std::strcmp(exs[i].name, k) == 0) return &exs[i];
            return nullptr;
        };
        const Expose* co = find("co");
        const Expose* cm = find("carbon_monoxide");
        check(co && co->type == ExposeType::Numeric && co->access == Access::State && co->unit && std::strcmp(co->unit, "ppm") == 0,
              "t4_gas_rows: DCR-CO `co` is Numeric, State, ppm");
        check(cm && cm->type == ExposeType::Binary && cm->access == Access::State, "t4_gas_rows: DCR-CO `carbon_monoxide` is Binary, State");
    }
    // Every derived expose list: these three keys are read-only (State), with z2m's unit.
    static const tuya::TuyaEnumEntry kLevel[] = {{0, "low"}, {1, "middle"}, {2, "high"}};
    const tuya::TuyaDpMapEntry rows[] = {
        tuya::dp::numeric(1, "co", 1),
        tuya::dp::enum_lookup(2, "battery_level", kLevel, 3),
        tuya::dp::numeric(3, "formaldehyd", 1),
    };
    const tuya::TuyaDatapointMap synth{rows, 3};
    const std::size_t n = tuya::exposes_from_dp_map(synth, ex, 8, labels, 8);
    check(n == 3, "t4_gas_rows: co, battery_level, formaldehyd derive three exposes");
    check(n == 3 && ex[0].access == Access::State && ex[0].unit && std::strcmp(ex[0].unit, "ppm") == 0, "t4_gas_rows: derived `co` State, ppm");
    check(n == 3 && ex[1].type == ExposeType::Enum && ex[1].access == Access::State, "t4_gas_rows: derived `battery_level` Enum, State");
    check(n == 3 && ex[2].access == Access::State && ex[2].unit && std::strcmp(ex[2].unit, "mg/m³") == 0, "t4_gas_rows: derived `formaldehyd` State, mg/m3");
}

void t4_gas_rows() {
    t4_gas_sensor_1();
    t4_gas_sensor_2();
    t4_gas_sensor_4_ga01();
    t4_jkd_zbdg03();
    t4_dcr_co_exposes();
}

// ── Task 5: IAS safety sensors ──────────────────────────────────────
// ssIasZone frames as the devices send them. A fresh TSN per frame keeps the hub's duplicate filter out of the way.
std::uint8_t g_ias_tsn = 0x40;
// zoneStatusChangeNotification (command 0x00, server to client): zoneStatus u16, extended status, zone id, delay u16.
Bytes ias_change(std::uint16_t zs) {
    return {0x19, ++g_ias_tsn, 0x00, std::uint8_t(zs & 0xFF), std::uint8_t(zs >> 8), 0x00, 0x00, 0x00, 0x00};
}
// Report Attributes: zoneStatus (0x0002, map16 0x19).
Bytes ias_report(std::uint16_t zs) {
    return {0x18, ++g_ias_tsn, 0x0A, 0x02, 0x00, 0x19, std::uint8_t(zs & 0xFF), std::uint8_t(zs >> 8)};
}
// Read Attributes Response, status 0.
Bytes ias_read(std::uint16_t zs) {
    return {0x18, ++g_ias_tsn, 0x01, 0x02, 0x00, 0x00, 0x19, std::uint8_t(zs & 0xFF), std::uint8_t(zs >> 8)};
}
bool bound_to(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].cluster_id == cluster) return true;
    return false;
}
bool binary_state(const PreparedDefinition& d, const char* key) {
    const Expose* e = find_expose(d, key);
    return e && e->type == ExposeType::Binary && e->access == Access::State;
}

// TS0204 (tuya.ts:3449): fromZigbee [fz.ias_gas_alarm_1] (command only: gas = bit 0, tamper = bit 2, battery_low = bit 3),
// exposes [e.gas(), e.tamper()]; no battery converter, no configure.
void t5_ts0204() {
    const PreparedDefinition* d = resolve("TS0204", "_TZ3000_t5ts0204");
    if (!d || !is(d, "TS0204")) { check(false, "t5_ias_safety: TS0204 resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    DispatchResult r = zcl(*d, 0x0500, ias_change(0x0001), ctx);
    check(b_is(r, "gas", true) && b_is(r, "tamper", false), "t5_ias_safety: TS0204 status change 0x0001 -> gas true");
    r = zcl(*d, 0x0500, ias_change(0x0004), ctx);
    check(b_is(r, "gas", false) && b_is(r, "tamper", true), "t5_ias_safety: TS0204 status change 0x0004 -> tamper true, gas false");
    r = zcl(*d, 0x0500, ias_change(0x0000), ctx);
    check(b_is(r, "gas", false) && b_is(r, "tamper", false), "t5_ias_safety: TS0204 status change 0x0000 -> gas false");
    check(d->exposes_count == 2 && binary_state(*d, "gas") && binary_state(*d, "tamper"),
          "t5_ias_safety: TS0204 exposes exactly gas and tamper (Binary, State)");
    check(!find_expose(*d, "voltage") && !find_expose(*d, "battery"), "t5_ias_safety: TS0204 has no battery / voltage expose (z2m has none)");
    check(!bound_to(*d, 0x0001), "t5_ias_safety: TS0204 binds no genPowerCfg (z2m has no battery and no configure)");
}

// TS0205 (tuya.ts:3513): m.iasZoneAlarm({zoneType: "smoke", zoneAttributes: ["alarm_1", "tamper"]}) decodes the command, an
// attribute report and a read response and publishes smoke + tamper only. Only `_TZ3210_up3pngle` binds and reports
// genPowerCfg (tuya.ts:3531-3538; the generic one fails, z2m issue 22421).
void t5_ts0205() {
    const PreparedDefinition* bare = resolve("TS0205", "_TYZB01_wqcac7lo");
    const PreparedDefinition* up   = resolve("TS0205", "_TZ3210_up3pngle");
    if (!bare || !up || bare == up || !is(bare, "TS0205") || !is(up, "TS0205")) { check(false, "t5_ias_safety: both TS0205 definitions resolve"); return; }
    RuntimeContext& ctx = test_ctx();
    for (const PreparedDefinition* d : {bare, up}) {
        const char* who = d == up ? "TS0205 _TZ3210_up3pngle" : "TS0205";
        char what[160];
        DispatchResult r = zcl(*d, 0x0500, ias_report(0x0001), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s attribute report 0x0001 -> smoke true, tamper false, no battery_low", who);
        check(b_is(r, "smoke", true) && b_is(r, "tamper", false) && !has(r, "battery_low"), what);
        r = zcl(*d, 0x0500, ias_change(0x0005), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s status change 0x0005 -> smoke and tamper, no battery_low", who);
        check(b_is(r, "smoke", true) && b_is(r, "tamper", true) && !has(r, "battery_low"), what);
        r = zcl(*d, 0x0500, ias_read(0x0004), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s read response 0x0004 -> smoke false, tamper true", who);
        check(b_is(r, "smoke", false) && b_is(r, "tamper", true) && !has(r, "battery_low"), what);
        r = zcl(*d, 0x0500, ias_report(0x0008), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s battery_low bit (0x0008) is not published", who);
        check(b_is(r, "smoke", false) && !has(r, "battery_low"), what);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s exposes smoke, tamper and battery", who);
        check(binary_state(*d, "smoke") && binary_state(*d, "tamper") && find_expose(*d, "battery") && !find_expose(*d, "battery_low"), what);
    }
    check(bare->bindings_count == 0 && bare->reports_count == 0 && bare->config_steps_count == 0,
          "t5_ias_safety: generic TS0205 binds, reports and reads nothing (z2m configures only _TZ3210_up3pngle)");
    check(bound_to(*up, 0x0001) && up->reports_count == 1 && up->config_steps_count == 1,
          "t5_ias_safety: _TZ3210_up3pngle keeps its genPowerCfg bind, battery report and read");
}

// SM0212 (tuya.ts:13703): m.iasZoneAlarm({zoneType: "gas", zoneAttributes: ["alarm_1", "alarm_2", "tamper", "battery_low"]}):
// gas_alarm_1 = bit 0, gas_alarm_2 = bit 1, tamper = bit 2, battery_low = bit 3, from the command, an attribute report and a read
// response (modernExtend.ts:1857-1962, no inversion for zoneType gas).
void t5_sm0212() {
    const PreparedDefinition* d = resolve("SM0212", "_TZ3000_t5sm0212");
    if (!d || !is(d, "SM0212")) { check(false, "t5_ias_safety: SM0212 resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    DispatchResult r = zcl(*d, 0x0500, ias_change(0x0002), ctx);
    check(b_is(r, "gas_alarm_2", true) && b_is(r, "gas_alarm_1", false), "t5_ias_safety: SM0212 status change 0x0002 -> gas_alarm_2 true, gas_alarm_1 false");
    r = zcl(*d, 0x0500, ias_report(0x0001), ctx);
    check(b_is(r, "gas_alarm_1", true) && b_is(r, "gas_alarm_2", false), "t5_ias_safety: SM0212 attribute report 0x0001 -> gas_alarm_1 true, gas_alarm_2 false");
    r = zcl(*d, 0x0500, ias_read(0x000C), ctx);
    check(b_is(r, "tamper", true) && b_is(r, "battery_low", true) && b_is(r, "gas_alarm_1", false) && b_is(r, "gas_alarm_2", false),
          "t5_ias_safety: SM0212 read response 0x000C -> tamper and battery_low true");
    r = zcl(*d, 0x0500, ias_change(0x0003), ctx);
    check(b_is(r, "gas_alarm_1", true) && b_is(r, "gas_alarm_2", true), "t5_ias_safety: SM0212 status change 0x0003 -> both alarms");
    check(!has(r, "alarm") && !has(r, "gas"), "t5_ias_safety: SM0212 publishes neither `alarm` nor `gas`");
    for (const char* k : {"gas_alarm_1", "gas_alarm_2", "tamper", "battery_low"}) {
        char what[100];
        std::snprintf(what, sizeof what, "t5_ias_safety: SM0212 exposes %s (Binary, State)", k);
        check(binary_state(*d, k), what);
    }
    check(!find_expose(*d, "alarm"), "t5_ias_safety: SM0212 no longer exposes `alarm`");
    check(bound_to(*d, 0x0500), "t5_ias_safety: SM0212 keeps its ssIasZone bind");
}

// TS0203 (tuya.ts:3576): fromZigbee [fz.ias_contact_alarm_1, fz.battery, fz.ias_contact_alarm_1_report]: contact = !bit 0, tamper
// = bit 2, battery_low = bit 3 from the command and from a zoneStatus attribute report / read response (fromZigbee.ts:1172).
void t5_ts0203() {
    for (const char* model : {"TS0203", "AY-101Z"}) {
        const PreparedDefinition* d = resolve(model, "_TZ3000_decxrtwa");
        char what[160];
        if (!d || !is(d, "TS0203")) { std::snprintf(what, sizeof what, "t5_ias_safety: %s resolves to TS0203", model); check(false, what); continue; }
        RuntimeContext& ctx = test_ctx();
        DispatchResult r = zcl(*d, 0x0500, ias_report(0x0000), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s attribute report 0x0000 -> contact true", model);
        check(b_is(r, "contact", true) && b_is(r, "tamper", false) && b_is(r, "battery_low", false), what);
        r = zcl(*d, 0x0500, ias_report(0x0001), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s attribute report 0x0001 -> contact false", model);
        check(b_is(r, "contact", false), what);
        r = zcl(*d, 0x0500, ias_report(0x000C), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s attribute report 0x000C -> tamper and battery_low true, contact true", model);
        check(b_is(r, "tamper", true) && b_is(r, "battery_low", true) && b_is(r, "contact", true), what);
        r = zcl(*d, 0x0500, ias_read(0x0001), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s read response 0x0001 -> contact false", model);
        check(b_is(r, "contact", false), what);
        // Unchanged: the status change notification (fz.ias_contact_alarm_1).
        r = zcl(*d, 0x0500, ias_change(0x0001), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s status change 0x0001 still -> contact false", model);
        check(b_is(r, "contact", false) && b_is(r, "tamper", false), what);
        r = zcl(*d, 0x0500, ias_change(0x000C), ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s status change 0x000C still -> tamper and battery_low", model);
        check(b_is(r, "tamper", true) && b_is(r, "battery_low", true) && b_is(r, "contact", true), what);
        // Not a zoneStatus report: a Default Response on the cluster gives nothing.
        r = zcl(*d, 0x0500, {0x18, ++g_ias_tsn, 0x0B, 0x02, 0x00}, ctx);
        std::snprintf(what, sizeof what, "t5_ias_safety: %s Default Response gives no state", model);
        check(!has(r, "contact") && !has(r, "tamper") && !has(r, "battery_low"), what);
    }
}

// SNTZ007 (tuya.ts:14705, zigbeeModel RH3001): fromZigbee [fz.ias_contact_alarm_1, fz.battery], exposes [e.contact(), e.battery_low(),
// e.tamper(), e.battery()]. The status change publishes `contact` = !bit 0, not a bare `alarm`.
void t5_sntz007() {
    const PreparedDefinition* d = resolve("RH3001", "_TZ3000_t5sntz007");
    if (!d || !is(d, "SNTZ007")) { check(false, "t5_ias_safety: RH3001 resolves to SNTZ007"); return; }
    RuntimeContext& ctx = test_ctx();
    DispatchResult r = zcl(*d, 0x0500, ias_change(0x0001), ctx);
    check(b_is(r, "contact", false) && b_is(r, "tamper", false) && b_is(r, "battery_low", false) && !has(r, "alarm"),
          "t5_ias_safety: SNTZ007 status change 0x0001 -> contact false, no alarm");
    r = zcl(*d, 0x0500, ias_change(0x000C), ctx);
    check(b_is(r, "contact", true) && b_is(r, "tamper", true) && b_is(r, "battery_low", true),
          "t5_ias_safety: SNTZ007 status change 0x000C -> contact true, tamper, battery_low");
    check(binary_state(*d, "contact") && binary_state(*d, "tamper") && binary_state(*d, "battery_low") && find_expose(*d, "battery"),
          "t5_ias_safety: SNTZ007 exposes contact, tamper, battery_low (Binary, State) and battery");
    check(!find_expose(*d, "alarm"), "t5_ias_safety: SNTZ007 no longer exposes `alarm`");
    check(bound_to(*d, 0x0500) && bound_to(*d, 0x0001), "t5_ias_safety: SNTZ007 keeps its ssIasZone and genPowerCfg binds");
}

void t5_ias_safety() {
    t5_ts0204();
    t5_ts0205();
    t5_sm0212();
    t5_ts0203();
    t5_sntz007();
}

// ── Task 6: water leak and contact sensors ──────────────────────────
bool binds(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.bindings_count; ++i)
        if (d.bindings[i].endpoint == ep && d.bindings[i].cluster_id == cluster) return true;
    return false;
}

// WLS-100z: fromZigbee [fz.ignore_tuya_raw, legacy.fromZigbee.wls100z_water_leak] (legacy.ts:3600-3620): DP1 `water_leak = value
// < 1` (getDataValue: a bool, an enum or a value datapoint alike), DP4 `battery = value`, any other datapoint is ignored.
// exposes [e.battery(), e.water_leak()]; tuyaBase({bindBasicOnConfigure: true}) binds genBasic only.
void t6_wls100z() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_jthf7vb6");
    if (!d) { check(false, "t6_water_contact: TS0601/_TZE200_jthf7vb6 resolves"); return; }
    if (!is(d, "WLS-100z")) check(false, "t6_water_contact: TS0601/_TZE200_jthf7vb6 resolves to WLS-100z");
    RuntimeContext& ctx = test_ctx();
    check(d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t6_water_contact: WLS-100z vendor Tuya");
    struct Wire { const char* what; std::uint8_t type; std::vector<std::uint8_t> zero, one; };
    const Wire wires[] = {
        {"bool", 0x01, {0x00}, {0x01}},
        {"value", 0x02, {0, 0, 0, 0}, {0, 0, 0, 1}},
        {"enum", 0x04, {0x00}, {0x01}},
    };
    for (const Wire& w : wires) {
        char what[120];
        std::snprintf(what, sizeof what, "t6_water_contact: WLS-100z DP1 %s 0 -> water_leak true", w.what);
        check(b_is(tuya_report(*d, 1, w.type, w.zero, ctx), "water_leak", true), what);
        std::snprintf(what, sizeof what, "t6_water_contact: WLS-100z DP1 %s 1 -> water_leak false", w.what);
        check(b_is(tuya_report(*d, 1, w.type, w.one, ctx), "water_leak", false), what);
    }
    check(i_of(tuya_report(*d, 4, 0x02, {0, 0, 0, 60}, ctx), "battery", 60), "t6_water_contact: WLS-100z DP4 value 60 -> battery 60");
    // The gas sensor rows are gone: DP1 no longer publishes `gas`, DP2 nothing.
    DispatchResult r = tuya_report(*d, 1, 0x01, {0x00}, ctx);
    check(!has(r, "gas") && !has(r, "state"), "t6_water_contact: WLS-100z DP1 publishes no `gas` / `state`");
    r = tuya_report(*d, 2, 0x02, {0, 0, 0, 5}, ctx);
    check(!has(r, "gas_value") && !has(r, "water_leak"), "t6_water_contact: WLS-100z DP2 is ignored");
    check(only_row(*d, 1, "water_leak", TuyaDpType::Bool) && only_row(*d, 4, "battery", TuyaDpType::Numeric),
          "t6_water_contact: WLS-100z DP1 and DP4 are one row each");
    check(d->exposes_count == 2 && find_expose(*d, "battery") && find_expose(*d, "water_leak"),
          "t6_water_contact: WLS-100z exposes exactly battery and water_leak");
    check(binary_state(*d, "water_leak"), "t6_water_contact: WLS-100z water_leak is Binary, State");
    const Expose* bat = find_expose(*d, "battery");
    check(bat && bat->type == ExposeType::Numeric && bat->access == Access::State && bat->unit && std::strcmp(bat->unit, "%") == 0,
          "t6_water_contact: WLS-100z battery is Numeric, State, %");
    check(binds(*d, 1, 0x0000), "t6_water_contact: WLS-100z binds genBasic on endpoint 1");
    check(!binds(*d, 1, 0x0006) && !bound_to(*d, 0xEF00), "t6_water_contact: WLS-100z no longer binds genOnOff (z2m binds genBasic only)");
    check(d->tuya_legacy_datapoints, "t6_water_contact: WLS-100z keeps the legacy datapoint path (no retransmit filter)");
    // TS0601_gas carried this one name only: it is gone with it.
    check(!named("TS0601_gas"), "t6_water_contact: no TS0601_gas definition is left");
}

// ZG-102MV: tuya.ts:30154-30178, tuyaBase({dp: true}); DPs [4 battery raw], [7 contact trueFalseInvert], [3 vibration raw],
// [6 vibration_sensitivity raw]. A Tuya datapoint device: no IAS zone.
void t6_zg102mv() {
    const PreparedDefinition* d = resolve("Excellux", "CAT0001");
    if (!d || !is(d, "ZG-102MV")) { check(false, "t6_water_contact: Excellux/CAT0001 resolves to ZG-102MV"); return; }
    RuntimeContext& ctx = test_ctx();
    check(d->vendor && std::strcmp(d->vendor, "Excellux") == 0, "t6_water_contact: ZG-102MV vendor Excellux");
    check(b_is(tuya_report(*d, 7, 0x01, {0x01}, ctx), "contact", false), "t6_water_contact: ZG-102MV DP7 bool 1 -> contact false");
    check(b_is(tuya_report(*d, 7, 0x01, {0x00}, ctx), "contact", true), "t6_water_contact: ZG-102MV DP7 bool 0 -> contact true");
    check(b_is(tuya_report(*d, 3, 0x01, {0x01}, ctx), "vibration", true), "t6_water_contact: ZG-102MV DP3 bool 1 -> vibration true");
    check(b_is(tuya_report(*d, 3, 0x01, {0x00}, ctx), "vibration", false), "t6_water_contact: ZG-102MV DP3 bool 0 -> vibration false");
    check(i_of(tuya_report(*d, 4, 0x02, {0, 0, 0, 80}, ctx), "battery", 80), "t6_water_contact: ZG-102MV DP4 value 80 -> battery 80");
    check(i_of(tuya_report(*d, 6, 0x02, {0, 0, 0, 25}, ctx), "vibration_sensitivity", 25),
          "t6_water_contact: ZG-102MV DP6 value 25 -> vibration_sensitivity 25");
    // z2m sends a number as a value datapoint (type 0x02, 4 bytes).
    bytes_are(encode(*d, "vibration_sensitivity", uval(25), ctx), tuya_frame({6, 0x02, 0, 4, 0, 0, 0, 25}),
              "t6_water_contact: ZG-102MV vibration_sensitivity 25 -> DP6 value 25");
    check(d->exposes_count == 4 && binary_state(*d, "contact") && binary_state(*d, "vibration") && find_expose(*d, "battery") &&
          find_expose(*d, "vibration_sensitivity"), "t6_water_contact: ZG-102MV exposes contact, vibration, battery, vibration_sensitivity");
    const Expose* vs = find_expose(*d, "vibration_sensitivity");
    check(vs && vs->type == ExposeType::Numeric && vs->access == Access::StateSet && vs->value_min == 0 && vs->value_max == 50 &&
          vs->value_step == 1, "t6_water_contact: ZG-102MV vibration_sensitivity is Numeric, StateSet, 0..50 step 1");
    const Expose* bat = find_expose(*d, "battery");
    check(bat && bat->type == ExposeType::Numeric && bat->access == Access::State && bat->unit && std::strcmp(bat->unit, "%") == 0,
          "t6_water_contact: ZG-102MV battery is Numeric, State, %");
    for (const char* k : {"alarm", "tamper", "battery_low"}) {
        char what[100];
        std::snprintf(what, sizeof what, "t6_water_contact: ZG-102MV no `%s` expose (z2m has none)", k);
        check(!find_expose(*d, k), what);
    }
    check(!bound_to(*d, 0x0500) && d->bindings_count == 0, "t6_water_contact: ZG-102MV binds no ssIasZone (z2m: datapoints only)");
    // An IAS zone status change is not this device's: it publishes nothing.
    const DispatchResult r = zcl(*d, 0x0500, ias_change(0x0001), ctx);
    check(r.merged.count == 0, "t6_water_contact: ZG-102MV decodes no IAS zone frame");
}

// What run_configure sends while the hub refuses one bind: every bind tried, the reports and the reads that still go out.
struct T6Cfg { std::vector<std::uint16_t> binds; int reports = 0; int reads = 0; std::uint8_t read_ep = 0; std::uint16_t refuse = 0; };
T6Cfg* g_t6 = nullptr;
bool t6_bind(std::uint16_t, std::uint8_t, std::uint16_t cl) { g_t6->binds.push_back(cl); return cl != g_t6->refuse; }
bool t6_report(std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t, std::uint8_t, std::uint16_t, std::uint16_t, std::uint32_t,
               std::uint16_t) { ++g_t6->reports; return true; }
bool t6_read(std::uint16_t, std::uint8_t ep, std::uint16_t, const std::uint8_t*, std::uint8_t, std::uint16_t) {
    ++g_t6->reads; g_t6->read_ep = ep; return true;
}
// Runs configure on `d` with the hooks above; `refuse` = the cluster whose bind fails. Returns run_configure's result.
bool t6_configure(const PreparedDefinition& d, std::uint16_t refuse, T6Cfg& out) {
    RuntimeContext& ctx = test_ctx();
    const auto b = ctx.configure_bind; const auto r = ctx.configure_report; const auto rd = ctx.configure_read;
    out = T6Cfg{}; out.refuse = refuse; g_t6 = &out;
    ctx.configure_bind = t6_bind; ctx.configure_report = t6_report; ctx.configure_read = t6_read;
    const bool ok = run_configure(d, ctx);
    ctx.configure_bind = b; ctx.configure_report = r; ctx.configure_read = rd;
    g_t6 = nullptr;
    return ok;
}

// TS0207_water_leak_detector: tuya.ts:6145-6203. exposes water_leak, battery_low, battery, tamper (no voltage); zigbeeModel
// TS0207, FNB54-WTS08ML1.0, AY222Z, HS222Z; configure binds genPowerCfg, reporting.batteryPercentageRemaining (constants.ts
// repInterval HOUR 3600, MAX 65000, change 0) and the read of 0x0021 that function does.
void t6_ts0207() {
    const PreparedDefinition* d = resolve("TS0207", "_TZ3000_t6ts0207");
    if (!d || !is(d, "TS0207_water_leak_detector")) { check(false, "t6_water_contact: TS0207 resolves to TS0207_water_leak_detector"); return; }
    check(!find_expose(*d, "voltage"), "t6_water_contact: TS0207 has no `voltage` expose");
    check(d->exposes_count == 4 && binary_state(*d, "water_leak") && binary_state(*d, "battery_low") && binary_state(*d, "tamper") &&
          find_expose(*d, "battery"), "t6_water_contact: TS0207 exposes water_leak, battery_low, battery, tamper");
    bool rb = false;
    for (std::size_t i = 0; i < d->zigbee_models_count; ++i)
        if (std::strcmp(d->zigbee_models[i], "RB-SM0D1") == 0) rb = true;
    check(!rb, "t6_water_contact: TS0207 zigbeeModel list has no RB-SM0D1 (in no z2m definition)");
    for (const char* zm : {"TS0207", "FNB54-WTS08ML1.0", "AY222Z", "HS222Z"}) {
        char what[100];
        std::snprintf(what, sizeof what, "t6_water_contact: TS0207 still resolves %s", zm);
        check(is(resolve(zm, "_TZ3000_t6ts0207"), "TS0207_water_leak_detector"), what);
    }
    check(bound_to(*d, 0x0001), "t6_water_contact: TS0207 binds genPowerCfg");
    bool report = false;
    for (std::size_t i = 0; i < d->reports_count; ++i) {
        const ReportingSpec& s = d->reports[i];
        if (s.endpoint == 1 && s.cluster_id == 0x0001 && s.attr_id == 0x0021 && s.min_interval == 3600 && s.max_interval == 65000 &&
            s.reportable_change == 0 && !(s.flags & kReportFlagOptional)) report = true;
    }
    check(d->reports_count == 1 && report, "t6_water_contact: TS0207 reports batteryPercentageRemaining {3600, 65000, 0} (mandatory)");
    bool read = false;
    for (std::size_t i = 0; i < d->config_steps_count; ++i) {
        const ConfigStep& s = d->config_steps[i];
        if (s.op == ConfigStepOp::Read && s.endpoint == 1 && s.cluster_id == 0x0001 && s.payload_len == 2 && s.payload[0] == 0x21 && s.payload[1] == 0x00) read = true;
    }
    check(d->config_steps_count == 1 && read, "t6_water_contact: TS0207 reads batteryPercentageRemaining (0x0021) after the report");
    // z2m binds genPowerCfg only; the ssIasZone bind ZHAC keeps (earlier ruling) is the optional tail, as on TS0202: a refusal must
    // not stop the battery report and read that z2m does make.
    check(d->bindings_count == 2 && d->bindings_optional_count == 1 && d->bindings[1].cluster_id == 0x0500 && d->bindings[0].cluster_id == 0x0001,
          "t6_water_contact: TS0207 binds genPowerCfg (mandatory) then ssIasZone as the one optional tail row");
    T6Cfg c;
    check(t6_configure(*d, 0x0500, c) && c.binds.size() == 2 && c.reports == 1 && c.reads == 1 && c.read_ep == 1,
          "t6_water_contact: TS0207 configure goes on to the battery report and read when the IAS bind is refused");
    check(!t6_configure(*d, 0x0001, c) && c.binds.size() == 1 && c.reports == 0 && c.reads == 0,
          "t6_water_contact: TS0207 configure still stops when the genPowerCfg bind is refused");
    // Unchanged: the water-leak decode.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = zcl(*d, 0x0500, ias_change(0x0001), ctx);
    check(b_is(r, "water_leak", true), "t6_water_contact: TS0207 status change 0x0001 still -> water_leak true");
}

void t6_water_contact() {
    t6_wls100z();
    t6_zg102mv();
    t6_ts0207();
}

// ── Task 7: garage door openers ─────────────────────────────────────
// A Numeric expose the way z2m's dpNumeric builds it: StateSet, unit, bounds, no step.
bool numeric_set(const PreparedDefinition& d, const char* key, const char* unit, std::int32_t lo, std::int32_t hi) {
    const Expose* e = find_expose(d, key);
    return e && e->type == ExposeType::Numeric && e->access == Access::StateSet && e->unit && std::strcmp(e->unit, unit) == 0 &&
           e->value_min == lo && e->value_max == hi && e->value_step == 0;
}
bool binary_set(const PreparedDefinition& d, const char* key) {
    const Expose* e = find_expose(d, key);
    return e && e->type == ExposeType::Binary && e->access == Access::StateSet;
}

// TS0601_garage_door_opener: tuya.ts:16424-16488. dpBinary garage_door_contact DP3 valueOn [true, false] valueOff [false, true]
// (lib/tuya.ts:4826-4850: from = value === valueOn[1] ? valueOn[0] : valueOff[0]): the DP false -> published true (closed), the
// DP true -> false (open). It compares with `===`, so the device must send a bool; z2m declares the datapoint `type: bool`.
void t7_opener() {
    const char* const names[] = {"_TZE200_nklqjk62", "_TZE204_nklqjk62", "_TZE284_nklqjk62", "_TZE204_jktmrpoj"};
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* first = resolve("TS0601", names[0]);
    if (!first) { check(false, "t7_garage: TS0601/_TZE200_nklqjk62 resolves"); return; }
    for (const char* n : names) {
        char what[120];
        const PreparedDefinition* d = resolve("TS0601", n);
        std::snprintf(what, sizeof what, "t7_garage: opener %s resolves to the one definition", n);
        check(d == first, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "t7_garage: opener %s DP3 bool 0 -> garage_door_contact true (closed)", n);
        check(b_is(tuya_report(*d, 3, 0x01, {0x00}, ctx), "garage_door_contact", true), what);
        std::snprintf(what, sizeof what, "t7_garage: opener %s DP3 bool 1 -> garage_door_contact false (open)", n);
        check(b_is(tuya_report(*d, 3, 0x01, {0x01}, ctx), "garage_door_contact", false), what);
    }
    const PreparedDefinition& d = *first;
    check(only_row(d, 3, "garage_door_contact", TuyaDpType::Bool), "t7_garage: opener DP3 is one Bool row garage_door_contact");
    // DP12 status, a lookup over an enum datapoint.
    check(s_is(tuya_report(d, 12, 0x04, {0x02}, ctx), "status", "Normal"), "t7_garage: opener DP12 enum 2 -> status Normal");
    check(s_is(tuya_report(d, 12, 0x04, {0x00}, ctx), "status", "Open Time Alarm"), "t7_garage: opener DP12 enum 0 -> status Open Time Alarm");
    check(s_is(tuya_report(d, 12, 0x04, {0x01}, ctx), "status", "Run Time Alarm"), "t7_garage: opener DP12 enum 1 -> status Run Time Alarm");
    check(!has(tuya_report(d, 12, 0x04, {0x03}, ctx), "status"), "t7_garage: opener DP12 enum 3 (not in the lookup) publishes no status");
    check(row_and_twin(d, 12, "status", TuyaDpType::Enum, TuyaDpType::Numeric), "t7_garage: opener DP12 is the Enum row status and its decode-only value twin");
    // The other rows decode as before.
    check(i_of(tuya_report(d, 2, 0x02, {0, 0, 0, 30}, ctx), "countdown", 30), "t7_garage: opener DP2 value 30 -> countdown 30");
    check(i_of(tuya_report(d, 4, 0x02, {0, 0, 0, 20}, ctx), "run_time", 20), "t7_garage: opener DP4 value 20 -> run_time 20");
    check(i_of(tuya_report(d, 5, 0x02, {0, 0, 1, 0}, ctx), "open_alarm_time", 256), "t7_garage: opener DP5 value 256 -> open_alarm_time 256");
    // Exposes: trigger, countdown, garage_door_contact, run_time, open_alarm_time, status (tuya.ts:16434-16487).
    check(d.exposes_count == 6, "t7_garage: opener exposes exactly six keys");
    check(binary_set(d, "trigger"), "t7_garage: opener trigger is Binary, StateSet");
    check(numeric_set(d, "countdown", "s", 0, 43200), "t7_garage: opener countdown is Numeric, StateSet, s, 0..43200");
    check(binary_state(d, "garage_door_contact"), "t7_garage: opener garage_door_contact is Binary, State (readOnly)");
    check(numeric_set(d, "run_time", "s", 0, 120), "t7_garage: opener run_time is Numeric, StateSet, s, 0..120");
    check(numeric_set(d, "open_alarm_time", "s", 0, 86400), "t7_garage: opener open_alarm_time is Numeric, StateSet, s, 0..86400");
    const Expose* st = find_expose(d, "status");
    check(st && st->type == ExposeType::Enum && st->access == Access::State && st->enum_count == 3 && st->enum_values &&
          std::strcmp(st->enum_values[0], "Open Time Alarm") == 0 && std::strcmp(st->enum_values[1], "Run Time Alarm") == 0 &&
          std::strcmp(st->enum_values[2], "Normal") == 0, "t7_garage: opener status is Enum, State, [Open Time Alarm, Run Time Alarm, Normal]");
    // Writes keep their frames: trigger is the existing bool writer (z2m valueOn [true, true]), the settings are value datapoints.
    bytes_are(encode(d, "trigger", bval(true), ctx), tuya_frame({1, 0x01, 0, 1, 1}), "t7_garage: opener trigger true -> DP1 bool 1 (unchanged)");
    bytes_are(encode(d, "trigger", bval(false), ctx), tuya_frame({1, 0x01, 0, 1, 0}), "t7_garage: opener trigger false -> DP1 bool 0 (unchanged)");
    bytes_are(encode(d, "countdown", uval(60), ctx), tuya_frame({2, 0x02, 0, 4, 0, 0, 0, 60}), "t7_garage: opener countdown 60 -> DP2 value 60");
    bytes_are(encode(d, "run_time", uval(10), ctx), tuya_frame({4, 0x02, 0, 4, 0, 0, 0, 10}), "t7_garage: opener run_time 10 -> DP4 value 10");
    bytes_are(encode(d, "open_alarm_time", uval(300), ctx), tuya_frame({5, 0x02, 0, 4, 0, 0, 1, 0x2C}),
              "t7_garage: opener open_alarm_time 300 -> DP5 value 300");
}

// TS0603: tuya.ts:16509-16531. meta.tuyaDatapoints [1 state raw] [3 garage_door_contact trueFalseInvert] [12 null null]; binds
// genBasic on endpoint 1; exposes `state` binary STATE_SET (true/false) and `garage_door_contact` binary STATE. Four fingerprints.
// ZHAC decodes `state` (a bool DP1) but holds the write: the owner decided (2026-12-11) the hub does not move garage doors.
void t7_ts0603() {
    const char* const names[] = {"_TZE608_c75zqghm", "_TZE608_fmemczv1", "_TZE608_xkr8gep3", "_TZE608_lapuuoke"};
    RuntimeContext& ctx = test_ctx();
    for (const char* n : names) {
        const PreparedDefinition* d = resolve("TS0603", n);
        char what[140];
        if (!d) { std::snprintf(what, sizeof what, "t7_garage: TS0603/%s resolves", n); check(false, what); continue; }
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s DP1 bool 1 -> state true", n);
        check(b_is(tuya_report(*d, 1, 0x01, {0x01}, ctx), "state", true), what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s DP1 bool 0 -> state false", n);
        check(b_is(tuya_report(*d, 1, 0x01, {0x00}, ctx), "state", false), what);
        // `state` moves a physical door. z2m writes it (STATE_SET, a bool DP1), but ZHAC refused every `state` write before this
        // task (the Numeric row refused the Bool a Binary expose sends); decoding it must not switch remote door control on, so the
        // write disabled, as GDC311ZBQ1 `trigger` (owner decision 2026-12-11).
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s `state` true is refused (owner decision: read-only)", n);
        check(!encode(*d, "state", bval(true), ctx).ok, what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s `state` false is refused (owner decision: read-only)", n);
        check(!encode(*d, "state", bval(false), ctx).ok, what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s `state` as a number is refused too", n);
        check(!encode(*d, "state", ival(1), ctx).ok && !encode(*d, "state", uval(1), ctx).ok, what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s `garage_door_contact` is not writable (z2m readOnly)", n);
        check(!encode(*d, "garage_door_contact", bval(true), ctx).ok, what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s DP1 is one Bool row `state` (no Numeric row left)", n);
        check(only_row(*d, 1, "state", TuyaDpType::Bool), what);
        // DP3 trueFalseInvert (unchanged): the DP false -> closed.
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s DP3 bool 0 -> garage_door_contact true", n);
        check(b_is(tuya_report(*d, 3, 0x01, {0x00}, ctx), "garage_door_contact", true), what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s DP3 bool 1 -> garage_door_contact false", n);
        check(b_is(tuya_report(*d, 3, 0x01, {0x01}, ctx), "garage_door_contact", false), what);
        // [12, null, null]: a DP12-only frame publishes nothing (no raw dp_12).
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s a DP12-only frame publishes nothing", n);
        check(tuya_report(*d, 12, 0x04, {0x02}, ctx).merged.count == 0, what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s binds genBasic on endpoint 1", n);
        check(binds(*d, 1, 0x0000), what);
        std::snprintf(what, sizeof what, "t7_garage: TS0603 %s exposes state and garage_door_contact, both Binary State (state write held)", n);
        check(d->exposes_count == 2 && binary_state(*d, "state") && binary_state(*d, "garage_door_contact"), what);
    }
}

// GDC311ZBQ1: tuya.ts:16489-16507, lib/legacy.ts:2603-2622 (matsee_garage_door_opener): DP1 report -> action "trigger" whatever
// the value; DP3 contact = Boolean(!value); DP12 "naive and misleading", ignored. configure binds genBasic. exposes trigger
// (STATE_SET) and garage_door_contact (STATE); no trigger writer (owner decision 2026-12-11), so nothing writes DP1 here.
void t7_gdc311() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* first = resolve("TS0601", "_TZE200_wfxuhoea");
    if (!first) { check(false, "t7_garage: TS0601/_TZE200_wfxuhoea resolves"); return; }
    check(resolve("TS0601", "_TZE204_wfxuhoea") == first, "t7_garage: GDC311ZBQ1 _TZE204_wfxuhoea resolves to the same definition");
    const PreparedDefinition& d = *first;
    struct Wire { const char* what; std::uint8_t type; std::vector<std::uint8_t> zero, one; };
    const Wire wires[] = {
        {"bool", 0x01, {0x00}, {0x01}},
        {"enum", 0x04, {0x00}, {0x01}},
        {"value", 0x02, {0, 0, 0, 0}, {0, 0, 0, 1}},
    };
    for (const Wire& w : wires) {
        char what[120];
        std::snprintf(what, sizeof what, "t7_garage: GDC311ZBQ1 DP1 %s 1 -> action trigger", w.what);
        check(s_is(tuya_report(d, 1, w.type, w.one, ctx), "action", "trigger"), what);
        std::snprintf(what, sizeof what, "t7_garage: GDC311ZBQ1 DP1 %s 0 -> action trigger (any value)", w.what);
        check(s_is(tuya_report(d, 1, w.type, w.zero, ctx), "action", "trigger"), what);
    }
    check(!has(tuya_report(d, 1, 0x01, {0x01}, ctx), "trigger"), "t7_garage: GDC311ZBQ1 DP1 publishes no `trigger` state key (z2m: action only)");
    check(dp_count(d, 1, "action", TuyaDpType::Bool).on_dp == 1 && dp_count(d, 1, "action", TuyaDpType::Bool).typed == 1,
          "t7_garage: GDC311ZBQ1 DP1 is one Bool row `action`");
    // DP3 (unchanged): Boolean(!value).
    check(b_is(tuya_report(d, 3, 0x01, {0x00}, ctx), "garage_door_contact", true), "t7_garage: GDC311ZBQ1 DP3 bool 0 -> garage_door_contact true");
    check(b_is(tuya_report(d, 3, 0x01, {0x01}, ctx), "garage_door_contact", false), "t7_garage: GDC311ZBQ1 DP3 bool 1 -> garage_door_contact false");
    check(tuya_report(d, 12, 0x04, {0x01}, ctx).merged.count == 0, "t7_garage: GDC311ZBQ1 a DP12-only frame publishes nothing (z2m ignores it)");
    check(binds(d, 1, 0x0000), "t7_garage: GDC311ZBQ1 binds genBasic on endpoint 1");
    // Exposes: garage_door_contact State (z2m STATE, not writable); `trigger` is not exposed and not writable (owner decision 2026-12-11).
    check(binary_state(d, "garage_door_contact"), "t7_garage: GDC311ZBQ1 garage_door_contact is Binary, State");
    const Expose* act = find_expose(d, "action");
    check(act && act->type == ExposeType::Enum && act->access == Access::State && act->enum_count == 1 && act->enum_values &&
          std::strcmp(act->enum_values[0], "trigger") == 0, "t7_garage: GDC311ZBQ1 action is Enum, State, [trigger]");
    check(d.exposes_count == 2, "t7_garage: GDC311ZBQ1 exposes garage_door_contact and action only");
    check(!find_expose(d, "trigger"), "t7_garage: GDC311ZBQ1 has no `trigger` expose (owner decision)");
    check(!encode(d, "trigger", bval(true), ctx).ok && !encode(d, "trigger", bval(false), ctx).ok,
          "t7_garage: GDC311ZBQ1 `trigger` is not writable (owner decision)");
    check(!encode(d, "action", str("trigger"), ctx).ok && !encode(d, "garage_door_contact", bval(true), ctx).ok,
          "t7_garage: GDC311ZBQ1 `action` and `garage_door_contact` are not writable");
}

void t7_garage() {
    t7_opener();
    t7_ts0603();
    t7_gdc311();
}

// ── Task 8: dataQuery on device announce ────────────────────────────
// What the definition sends for `ev`: every command the on_event hook put on the wire.
Rec t8_announce(const PreparedDefinition& d, EventId ev) {
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    d.on_event(1, ev, ctx);
    g_rec = nullptr;
    return r;
}

void t8_expect_query(const PreparedDefinition* d, const char* who) {
    char what[160];
    std::snprintf(what, sizeof what, "t8_announce_query: %s resolves", who);
    check(d != nullptr, what);
    if (!d) return;
    std::snprintf(what, sizeof what, "t8_announce_query: %s has an on_event", who);
    check(d->on_event != nullptr, what);
    if (!d->on_event) return;
    const Rec a = t8_announce(*d, EventId::Announce);
    std::snprintf(what, sizeof what, "t8_announce_query: %s Announce sends exactly one dataQuery {ep 1, 0xEF00, cmd 0x03, empty}", who);
    check(a.cmds.size() == 1 && a.cmds[0].ep == 1 && a.cmds[0].cluster == 0xEF00 && a.cmds[0].cmd == 0x03 &&
              a.cmds[0].payload.empty() && a.cmds[0].manu == 0, what);
    std::snprintf(what, sizeof what, "t8_announce_query: %s Announce sends no read and no bind", who);
    check(a.reads.empty() && a.binds.empty(), what);
    std::snprintf(what, sizeof what, "t8_announce_query: %s FirstSeen and Checkin send nothing", who);
    check(t8_announce(*d, EventId::FirstSeen).cmds.empty() && t8_announce(*d, EventId::Checkin).cmds.empty(), what);
    // No send hook (the host did not set one): nothing happens, nothing crashes.
    RuntimeContext& bare = test_ctx();
    d->on_event(1, EventId::Announce, bare);
}

void t8_announce_query() {
    // TS0601_smoke_co: _TZE284_6ycgarab, _TZE284_aoah6bv8 (JKD-513COM-Z), _TZE2841000000_6ycgarab (tuya.ts:14035).
    const PreparedDefinition* smoke = resolve("TS0601", "_TZE284_6ycgarab");
    t8_expect_query(smoke, "TS0601_smoke_co _TZE284_6ycgarab");
    t8_expect_query(resolve("TS0601", "_TZE284_aoah6bv8"), "TS0601_smoke_co _TZE284_aoah6bv8");
    t8_expect_query(resolve("TS0601", "_TZE2841000000_6ycgarab"), "TS0601_smoke_co _TZE2841000000_6ycgarab");
    t8_expect_query(resolve("TS0601", "_TZE20C_ycab9txf"), "ZAS-01P");
    t8_expect_query(resolve("TS0601", "_TZE204_mqij5jas"), "JKD-839Z");
    // z2m queries none of these on announce: they keep no on_event.
    struct No { const char* mfr; const char* who; };
    const No none[] = {
        {"_TZE200_7bztmfm1", "DCR-CO _TZE200_7bztmfm1"}, {"_TZE204_7bztmfm1", "DCR-CO _TZE204_7bztmfm1"},
        {"_TZE200_ioxkjvuz", "GA01"}, {"_TZE200_5d3vhjro", "SA12IZL"},
    };
    for (const No& n : none) {
        const PreparedDefinition* d = resolve("TS0601", n.mfr);
        char what[120];
        std::snprintf(what, sizeof what, "t8_announce_query: %s has no on_event (z2m has no queryOnDeviceAnnounce)", n.who);
        check(d && !d->on_event, what);
    }
}

// The helpers a def (and Task 17) calls: dataQuery to the endpoint given (default 1), false while the host has no send hook,
// and the announce-only on_event.
void t8_helper() {
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    check(zhc::tuya::send_data_query(ctx) && r.cmds.size() == 1 && r.cmds[0].ep == 1 && r.cmds[0].cluster == 0xEF00 &&
              r.cmds[0].cmd == 0x03 && r.cmds[0].payload.empty() && r.cmds[0].manu == 0,
          "t8_helper: send_data_query() sends cmd 0x03 on 0xEF00, endpoint 1, empty payload");
    check(zhc::tuya::send_data_query(ctx, 2) && r.cmds.size() == 2 && r.cmds[1].ep == 2 && r.cmds[1].cmd == 0x03,
          "t8_helper: send_data_query(ctx, 2) sends to endpoint 2");
    ctx.configure_cmd = nullptr;
    check(!zhc::tuya::send_data_query(ctx) && r.cmds.size() == 2, "t8_helper: send_data_query is false and sends nothing without configure_cmd");
    g_rec = nullptr;
    Rec r2;
    RuntimeContext& ctx2 = rec_ctx(r2);
    zhc::tuya::on_event_query_on_announce(7, EventId::FirstSeen, ctx2);
    zhc::tuya::on_event_query_on_announce(7, EventId::Checkin, ctx2);
    check(r2.cmds.empty(), "t8_helper: on_event_query_on_announce ignores FirstSeen and Checkin");
    zhc::tuya::on_event_query_on_announce(7, EventId::Announce, ctx2);
    check(r2.cmds.size() == 1 && r2.cmds[0].cluster == 0xEF00 && r2.cmds[0].cmd == 0x03, "t8_helper: on_event_query_on_announce sends on Announce");
    g_rec = nullptr;
}


// ── Task 9: TS0216 siren ────────────────────────────────────────────
// ssIasWd frames as the siren sends them (Report Attributes 0x0A / Read Attributes Response 0x01, server to client), one attribute each.
Bytes t9_report(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> value) {
    Bytes f = {0x18, ++g_ias_tsn, 0x0A, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type};
    f.insert(f.end(), value.begin(), value.end());
    return f;
}
Bytes t9_read(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> value) {
    Bytes f = {0x18, ++g_ias_tsn, 0x01, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), 0x00, type};
    f.insert(f.end(), value.begin(), value.end());
    return f;
}
const char* const kT9Sbpc = "_TYZB01_sbpc1zrb";

void t9_resolve(const PreparedDefinition*& generic, const PreparedDefinition*& sbpc) {
    // heiman.ts:2708: HS2WD-E answers to TS0216 only with these two manufacturers.
    for (const char* m : {"_TYZB01_8scntis1", "_TYZB01_4obovpbi"}) {
        const PreparedDefinition* h = resolve("TS0216", m);
        char what[96];
        std::snprintf(what, sizeof what, "t9_ts0216: TS0216 / %s is Heiman HS2WD-E", m);
        check(h && is(h, "HS2WD-E") && h->vendor && std::strcmp(h->vendor, "Heiman") == 0, what);
    }
    // tuya.ts:15505: zigbeeModel TS0216 (any manufacturer) is the Tuya TS0216.
    generic = resolve("TS0216", "_TZ3000_t9generic");
    check(generic && is(generic, "TS0216") && generic->vendor && std::strcmp(generic->vendor, "Tuya") == 0,
          "t9_ts0216: an unlisted TS0216 manufacturer lands on Tuya TS0216");
    for (const char* m : {"_TYZB01_t9other", "_TZ3000_abc12345", "_TYZB01_8scntis"})
        check(resolve("TS0216", m) == generic, "t9_ts0216: every other TS0216 manufacturer lands on the same Tuya TS0216");
    check(resolve("TS0216", nullptr) == generic, "t9_ts0216: TS0216 without a manufacturer lands on Tuya TS0216");
    // The Hejhome GKZ-SA141 (_TYZB01_sbpc1zrb) is Tuya TS0216 too, with its own volume scale.
    sbpc = resolve("TS0216", kT9Sbpc);
    check(sbpc && is(sbpc, "TS0216") && sbpc->vendor && std::strcmp(sbpc->vendor, "Tuya") == 0 && sbpc != generic,
          "t9_ts0216: _TYZB01_sbpc1zrb is a Tuya TS0216 of its own (volume scale)");
}

void t9_exposes(const PreparedDefinition& d, const char* who) {
    char what[160];
    const Expose* alarm = find_expose(d, "alarm");
    std::snprintf(what, sizeof what, "t9_ts0216: %s exposes alarm as a Binary the hub can set", who);
    check(alarm && alarm->type == ExposeType::Binary && alarm->access == Access::StateSet, what);
    const Expose* vol = find_expose(d, "volume");
    std::snprintf(what, sizeof what, "t9_ts0216: %s exposes volume as a Numeric 0..100 the hub can set", who);
    check(vol && vol->type == ExposeType::Numeric && vol->access == Access::StateSet && vol->value_min == 0 && vol->value_max == 100 &&
              vol->value_step == 0 && vol->value_decimals == 0, what);
    std::snprintf(what, sizeof what, "t9_ts0216: %s has no `action` expose (not a remote)", who);
    check(!find_expose(d, "action"), what);
    std::snprintf(what, sizeof what, "t9_ts0216: %s binds neither 0xEF00 nor genOnOff (z2m binds genPowerCfg only)", who);
    check(!bound_to(d, 0xEF00) && !bound_to(d, 0x0006), what);
    // A genOnOff toggle is no `action` either: the remote decoder is gone.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = zcl(d, 0x0006, {0x01, ++g_ias_tsn, 0x02}, ctx);
    std::snprintf(what, sizeof what, "t9_ts0216: %s publishes no `action` for an on/off command", who);
    check(!has(r, "action"), what);
}

void t9_volume_decode(const PreparedDefinition& d, const char* who, std::uint8_t raw, std::int64_t want) {
    RuntimeContext& ctx = test_ctx();
    char what[160];
    const DispatchResult rep = zcl(d, 0x0502, t9_report(0x0002, 0x20, {raw}), ctx);
    std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0x0002 report raw %u -> volume %lld", who, raw, static_cast<long long>(want));
    check(i_of(rep, "volume", want), what);
    const DispatchResult rd = zcl(d, 0x0502, t9_read(0x0002, 0x20, {raw}), ctx);
    std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0x0002 read response raw %u -> volume %lld", who, raw, static_cast<long long>(want));
    check(i_of(rd, "volume", want), what);
}

void t9_decode(const PreparedDefinition& generic, const PreparedDefinition& sbpc) {
    RuntimeContext& ctx = test_ctx();
    // lib/tuya.ts:4342: mapNumberRange(raw, 100, 10, 0, 100) = (raw - 100) * 100 / -90, rounded.
    t9_volume_decode(generic, "TS0216", 10, 100);
    t9_volume_decode(generic, "TS0216", 55, 50);
    t9_volume_decode(generic, "TS0216", 100, 0);
    t9_volume_decode(generic, "TS0216", 20, 89);    // 88.89
    // :4345-4348 _TYZB01_sbpc1zrb: raw 0 -> 0, else mapNumberRange(raw, 100, 33, 1, 100) = 1 + (raw - 100) * 99 / -67.
    t9_volume_decode(sbpc, "sbpc1zrb", 33, 100);
    t9_volume_decode(sbpc, "sbpc1zrb", 0, 0);
    t9_volume_decode(sbpc, "sbpc1zrb", 100, 1);
    t9_volume_decode(sbpc, "sbpc1zrb", 66, 51);     // 51.24
    for (const PreparedDefinition* d : {&generic, &sbpc}) {
        const char* who = d == &generic ? "TS0216" : "sbpc1zrb";
        char what[160];
        // :4350-4352 attr 0xF000 -> alarm = (value !== 0); :4339 maxDuration -> duration.
        const DispatchResult on = zcl(*d, 0x0502, t9_report(0xF000, 0x20, {0x01}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0xF000 = 1 -> alarm true", who);
        check(b_is(on, "alarm", true), what);
        const DispatchResult off = zcl(*d, 0x0502, t9_report(0xF000, 0x20, {0x00}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0xF000 = 0 -> alarm false", who);
        check(b_is(off, "alarm", false), what);
        const DispatchResult dur = zcl(*d, 0x0502, t9_report(0x0000, 0x21, {30, 0}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0x0000 = 30 -> duration 30", who);
        check(i_of(dur, "duration", 30), what);
        // A malformed frame: a negative or a 32-bit maxDuration is no u16 duration; nothing is published (and nothing is cast to unsigned).
        const DispatchResult neg = zcl(*d, 0x0502, t9_report(0x0000, 0x29, {0xFF, 0xFF}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s a negative attr 0x0000 (int16 -1) publishes no duration", who);
        check(!has(neg, "duration"), what);
        const DispatchResult big = zcl(*d, 0x0502, t9_report(0x0000, 0x23, {0x70, 0x11, 0x01, 0x00}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0x0000 = 70000 (u32, over the u16 range) publishes no duration", who);
        check(!has(big, "duration"), what);
        const DispatchResult edge = zcl(*d, 0x0502, t9_report(0x0000, 0x21, {0xFF, 0xFF}), ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s attr 0x0000 = 65535 still publishes duration 65535", who);
        check(i_of(edge, "duration", 65535), what);
        const DispatchResult both = zcl(*d, 0x0502, {0x18, ++g_ias_tsn, 0x0A, 0x00, 0x00, 0x21, 0x3C, 0x00, 0x00, 0xF0, 0x20, 0x01}, ctx);
        std::snprintf(what, sizeof what, "t9_ts0216: %s one report with duration and alarm publishes both", who);
        check(i_of(both, "duration", 60) && b_is(both, "alarm", true), what);
    }
}

void t9_write(const PreparedDefinition& d, const char* who, const char* key, const Value& v, const Bytes& want, const char* what) {
    RuntimeContext& ctx = test_ctx();
    char msg[200];
    std::snprintf(msg, sizeof msg, "t9_ts0216: %s %s", who, what);
    const Enc e = encode(d, key, v, ctx);
    bytes_are(e, want, msg);
    if (e.ok) check(e.cluster == 0x0502, "t9_ts0216: the write goes to ssIasWd (0x0502)");
}

void t9_encode(const PreparedDefinition& generic, const PreparedDefinition& sbpc) {
    RuntimeContext& ctx = test_ctx();
    for (const PreparedDefinition* d : {&generic, &sbpc}) {
        const char* who = d == &generic ? "TS0216" : "sbpc1zrb";
        // :3857-3868 startWarning {startwarninginfo: value ? (2 << 4) + (1 << 2) : 0, warningduration 0, strobedutycycle 0, strobelevel 3}.
        t9_write(*d, who, "alarm", bval(true), {0x01, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x03}, "alarm true -> startWarning info 0x24");
        t9_write(*d, who, "alarm", bval(false), {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03}, "alarm false -> startWarning info 0");
        // :3831-3835 write ssIasWd maxDuration (0x0000, u16).
        t9_write(*d, who, "duration", uval(30), {0x10, 0x00, 0x02, 0x00, 0x00, 0x21, 0x1E, 0x00}, "duration 30 -> write attr 0x0000 u16 30");
        // :3840-3854 assertNumber: a word or a Bool is no volume.
        check(!encode(*d, "volume", str("loud"), ctx).ok, "t9_ts0216: volume \"loud\" is refused");
        check(!encode(*d, "volume", bval(true), ctx).ok, "t9_ts0216: volume true is refused");
    }
    // mapNumberRange(v, 0, 100, 100, 10) = 100 - v * 0.9, written as attr 0x0002 type 0x20.
    t9_write(generic, "TS0216", "volume", uval(50), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x37}, "volume 50 -> write attr 0x0002 u8 55");
    t9_write(generic, "TS0216", "volume", uval(100), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x0A}, "volume 100 -> write attr 0x0002 u8 10");
    t9_write(generic, "TS0216", "volume", uval(0), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x64}, "volume 0 -> write attr 0x0002 u8 100");
    // :3845-3848 _TYZB01_sbpc1zrb: value 0 -> 0, else mapNumberRange(v, 1, 100, 100, 33) = 100 - (v - 1) * 67 / 99.
    t9_write(sbpc, "sbpc1zrb", "volume", uval(0), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x00}, "volume 0 -> write attr 0x0002 u8 0");
    t9_write(sbpc, "sbpc1zrb", "volume", uval(1), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x64}, "volume 1 -> write attr 0x0002 u8 100");
    t9_write(sbpc, "sbpc1zrb", "volume", uval(50), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x43}, "volume 50 -> write attr 0x0002 u8 67");
    t9_write(sbpc, "sbpc1zrb", "volume", uval(100), {0x10, 0x00, 0x02, 0x02, 0x00, 0x20, 0x21}, "volume 100 -> write attr 0x0002 u8 33");
}

void t9_ts0216() {
    const PreparedDefinition* generic = nullptr;
    const PreparedDefinition* sbpc = nullptr;
    t9_resolve(generic, sbpc);
    if (!generic) return;
    if (!sbpc) sbpc = generic;   // reported above; the checks below still run, against the one definition there is
    // tuya.ts:15515: the Hejhome GKZ-SA141 white label belongs to _TYZB01_sbpc1zrb only.
    if (sbpc != generic) {
        check(generic->white_labels_count == 0, "t9_ts0216: the plain TS0216 carries no white label");
        check(sbpc->white_labels_count == 1 && sbpc->white_labels && sbpc->white_labels[0].vendor &&
                  std::strcmp(sbpc->white_labels[0].vendor, "Hejhome") == 0 && sbpc->white_labels[0].model &&
                  std::strcmp(sbpc->white_labels[0].model, "GKZ-SA141") == 0,
              "t9_ts0216: _TYZB01_sbpc1zrb carries the Hejhome GKZ-SA141 white label");
    }
    t9_exposes(*generic, "TS0216");
    t9_exposes(*sbpc, "sbpc1zrb");
    t9_decode(*generic, *sbpc);
    t9_encode(*generic, *sbpc);
}

// ── Task 10: sirens and emergency buttons ───────────────────────────
const char* const kT10Ringtones = "ringtone ";

bool t10_options_are(const Expose* e, std::initializer_list<const char*> want) {
    if (!e || e->type != ExposeType::Enum || e->enum_count != want.size()) return false;
    std::size_t i = 0;
    for (const char* w : want) {
        if (!e->enum_values[i] || std::strcmp(e->enum_values[i], w) != 0) return false;
        ++i;
    }
    return true;
}

// TS0224: tuya.ts:18517-18532. `light` and `volume` exposed STATE_SET, writes as tzLocal.TS0224, no `action`, no Tuya binds.
void t10_ts0224() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0224", "_TZ3000_t10any");
    if (!d || !is(d, "TS0224")) { check(false, "t10_ts0224: TS0224 resolves"); return; }
    const Expose* light = find_expose(*d, "light");
    check(light && light->type == ExposeType::Binary && light->access == Access::StateSet, "t10_ts0224: `light` is a Binary the hub can set");
    const Expose* vol = find_expose(*d, "volume");
    check(vol && vol->access == Access::StateSet && t10_options_are(vol, {"mute", "low", "medium", "high"}),
          "t10_ts0224: `volume` is an Enum mute / low / medium / high the hub can set");
    check(!find_expose(*d, "action"), "t10_ts0224: no `action` expose (z2m has none)");
    check(find_expose(*d, "warning") && find_expose(*d, "max_duration"), "t10_ts0224: m.iasWarning still exposes warning + max_duration");
    check(!bound_to(*d, 0xEF00) && !bound_to(*d, 0x0006), "t10_ts0224: binds neither 0xEF00 nor genOnOff (z2m has no configure)");
    // An on/off toggle is no remote action: the Tuya action decoder is gone.
    const DispatchResult tg = zcl(*d, 0x0006, {0x01, ++g_ias_tsn, 0x02}, ctx);
    check(!has(tg, "action"), "t10_ts0224: a genOnOff command publishes no `action`");
    // light: entity.command("genOnOff", value.toLowerCase() === "on" ? "on" : "off", {}) — command 0x01 / 0x00, empty payload.
    for (const char* on : {"ON", "on", "On"}) {
        char what[96]; std::snprintf(what, sizeof what, "t10_ts0224: light \"%s\" -> genOnOff on (0x01), no payload", on);
        const Enc e = encode(*d, "light", str(on), ctx);
        bytes_are(e, {0x01, 0x00, 0x01}, what);
        if (e.ok) check(e.cluster == 0x0006, "t10_ts0224: light goes to genOnOff");
    }
    for (const char* off : {"OFF", "off", "banana"}) {   // any word but "on" is off in z2m
        char what[96]; std::snprintf(what, sizeof what, "t10_ts0224: light \"%s\" -> genOnOff off (0x00), no payload", off);
        bytes_are(encode(*d, "light", str(off), ctx), {0x01, 0x00, 0x00}, what);
    }
    bytes_are(encode(*d, "light", bval(true), ctx), {0x01, 0x00, 0x01}, "t10_ts0224: light true (the web UI's ON) -> genOnOff on");
    bytes_are(encode(*d, "light", bval(false), ctx), {0x01, 0x00, 0x00}, "t10_ts0224: light false -> genOnOff off");
    // volume: write ssIasWd attribute 0x0002, type 0x0a (data24), the value 3 bytes little-endian.
    struct Vol { const char* word; std::uint8_t raw; };
    for (const Vol& v : {Vol{"mute", 0}, Vol{"low", 10}, Vol{"medium", 30}, Vol{"high", 50}}) {
        char what[96]; std::snprintf(what, sizeof what, "t10_ts0224: volume \"%s\" -> write 0x0002 type 0x0a value %u", v.word, v.raw);
        const Enc e = encode(*d, "volume", str(v.word), ctx);
        bytes_are(e, {0x10, 0x00, 0x02, 0x02, 0x00, 0x0A, v.raw, 0x00, 0x00}, what);
        if (e.ok) check(e.cluster == 0x0502, "t10_ts0224: volume goes to ssIasWd (0x0502)");
    }
    check(!encode(*d, "volume", str("loud"), ctx).ok, "t10_ts0224: volume \"loud\" is refused (z2m validateValue)");
    check(!encode(*d, "volume", uval(30), ctx).ok, "t10_ts0224: volume 30 (a number) is refused (z2m assertString)");
}

// YXZBSL (tuya.ts:20916-21024): the three fingerprints share one datapoint table.
void t10_yxzbsl() {
    RuntimeContext& ctx = test_ctx();
    struct Fp { const char* manu; };
    for (const Fp& fp : {Fp{"_TZE204_k7mfgaen"}, Fp{"_TZE204_fncxk3ob"}, Fp{"_TZE284_fncxk3ob"}}) {
        const PreparedDefinition* d = resolve("TS0601", fp.manu);
        char what[160];
        if (!d) { std::snprintf(what, sizeof what, "t10_yxzbsl: TS0601 / %s resolves", fp.manu); check(false, what); continue; }
        // DP1 `type`: enum {sound 0, light 1, sound+light 2, normal 3}.
        const char* const kTypes[] = {"sound", "light", "sound+light", "normal"};
        for (std::uint8_t v = 0; v < 4; ++v) {
            std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP1 enum %u -> type \"%s\"", fp.manu, v, kTypes[v]);
            check(s_is(tuya_report(*d, 1, 0x04, {v}, ctx), "type", kTypes[v]), what);
            std::snprintf(what, sizeof what, "t10_yxzbsl: %s type \"%s\" -> DP1 enum %u", fp.manu, kTypes[v], v);
            bytes_are(encode(*d, "type", str(kTypes[v]), ctx), tuya_frame({1, 0x04, 0, 1, v}), what);
        }
        // DP6 `power_type`: lookup({cable: false, battery: true}) on a boolean datapoint.
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP6 bool 1 -> power_type \"battery\"", fp.manu);
        check(s_is(tuya_report(*d, 6, 0x01, {1}, ctx), "power_type", "battery"), what);
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP6 bool 0 -> power_type \"cable\"", fp.manu);
        check(s_is(tuya_report(*d, 6, 0x01, {0}, ctx), "power_type", "cable"), what);
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP6 is one Enum-labelled Bool row", fp.manu);
        check(dp_count(*d, 6, "power_type", TuyaDpType::Bool).on_dp == 1 && only_row(*d, 6, "power_type", TuyaDpType::Bool), what);
        const Expose* pt = find_expose(*d, "power_type");
        check(pt && pt->access == Access::State && t10_options_are(pt, {"battery", "cable"}), "t10_yxzbsl: power_type is a State Enum battery / cable");
        check(t10_options_are(find_expose(*d, "type"), {"sound", "light", "sound+light", "normal"}), "t10_yxzbsl: `type` lists sound+light");
        // The rows that already worked stay (the table grew, nothing moved).
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP5 enum 1 -> volume \"middle\"", fp.manu);
        check(s_is(tuya_report(*d, 5, 0x04, {1}, ctx), "volume", "middle"), what);
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP14 enum 2 -> battery_level \"high\"", fp.manu);
        check(s_is(tuya_report(*d, 14, 0x04, {2}, ctx), "battery_level", "high"), what);
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP21 enum 8 -> ringtone \"door\"", fp.manu);
        check(s_is(tuya_report(*d, 21, 0x04, {8}, ctx), "ringtone", "door"), what);
        std::snprintf(what, sizeof what, "t10_yxzbsl: %s DP15 value 55 -> battery 55", fp.manu);
        check(i_of(tuya_report(*d, 15, 0x02, {0, 0, 0, 55}, ctx), "battery", 55), what);
    }
}

// ZA03 (tuya.ts:24278-24380): DP21 `ringtone` "ringtone 1".."ringtone 32" = enum 0..31.
void t10_za03() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_hcxvyxa5");
    if (!d) { check(false, "t10_za03: TS0601 / _TZE204_hcxvyxa5 resolves"); return; }
    check(only_row(*d, 21, "ringtone", TuyaDpType::Enum), "t10_za03: DP21 carries exactly one Enum row, `ringtone`");
    check(s_is(tuya_report(*d, 21, 0x04, {0}, ctx), "ringtone", "ringtone 1"), "t10_za03: DP21 enum 0 -> ringtone \"ringtone 1\"");
    check(s_is(tuya_report(*d, 21, 0x04, {31}, ctx), "ringtone", "ringtone 32"), "t10_za03: DP21 enum 31 -> ringtone \"ringtone 32\"");
    for (std::uint8_t v = 0; v < 32; ++v) {
        char want[24], what[80];
        std::snprintf(want, sizeof want, "%s%u", kT10Ringtones, v + 1u);
        std::snprintf(what, sizeof what, "t10_za03: DP21 enum %u -> \"%s\"", v, want);
        check(s_is(tuya_report(*d, 21, 0x04, {v}, ctx), "ringtone", want), what);
    }
    bytes_are(encode(*d, "ringtone", str("ringtone 5"), ctx), tuya_frame({21, 0x04, 0, 1, 4}), "t10_za03: ringtone \"ringtone 5\" -> DP21 enum 4");
    bytes_are(encode(*d, "ringtone", str("ringtone 32"), ctx), tuya_frame({21, 0x04, 0, 1, 31}), "t10_za03: ringtone \"ringtone 32\" -> DP21 enum 31");
    check(!encode(*d, "ringtone", str("ringtone 33"), ctx).ok, "t10_za03: ringtone \"ringtone 33\" is refused");
    const Expose* rt = find_expose(*d, "ringtone");
    check(rt && rt->type == ExposeType::Enum && rt->access == Access::StateSet && rt->enum_count == 32, "t10_za03: ringtone is a 32-word Enum the hub can set");
    // The rows that already worked: DP5 volume {low 0, medium 1, high 2, mute 3}, DP7 duration, DP13 alarm.
    check(s_is(tuya_report(*d, 5, 0x04, {1}, ctx), "volume", "medium"), "t10_za03: DP5 enum 1 -> volume \"medium\"");
    check(i_of(tuya_report(*d, 7, 0x02, {0, 0, 0, 30}, ctx), "duration", 30), "t10_za03: DP7 value 30 -> duration 30");
    check(b_is(tuya_report(*d, 13, 0x01, {1}, ctx), "alarm", true), "t10_za03: DP13 bool 1 -> alarm true");
}

// TS0601_sos (tuya.ts:6725-6738): DP23 = valueConverter.static("emergency"), DP3 battery raw.
void t10_sos() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_2baujqot");
    if (!d) { check(false, "t10_sos: TS0601 / _TZE284_2baujqot resolves"); return; }
    check(s_is(tuya_report(*d, 23, 0x02, {0, 0, 0, 1}, ctx), "action", "emergency"), "t10_sos: DP23 value 1 -> action \"emergency\"");
    check(s_is(tuya_report(*d, 23, 0x02, {0, 0, 0, 0}, ctx), "action", "emergency"), "t10_sos: DP23 value 0 -> action \"emergency\" (any value)");
    check(s_is(tuya_report(*d, 23, 0x01, {1}, ctx), "action", "emergency"), "t10_sos: DP23 bool 1 -> action \"emergency\"");
    check(s_is(tuya_report(*d, 23, 0x04, {2}, ctx), "action", "emergency"), "t10_sos: DP23 enum 2 -> action \"emergency\"");
    check(i_of(tuya_report(*d, 3, 0x02, {0, 0, 0, 80}, ctx), "battery", 80), "t10_sos: DP3 value 80 -> battery 80");
    const Expose* a = find_expose(*d, "action");
    check(a && a->access == Access::State && t10_options_are(a, {"emergency"}), "t10_sos: action is a State Enum [emergency]");
}

// TS0218 (tuya.ts:3549-3556): command_emergency + battery, action an Enum, no genOnOff bind.
void t10_ts0218() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0218", "_TZ3000_t10any");
    if (!d || !is(d, "TS0218")) { check(false, "t10_ts0218: TS0218 resolves"); return; }
    // fz.command_emergency: ssIasAce (0x0501) commandEmergency 0x02, client to server.
    check(s_is(zcl(*d, 0x0501, {0x01, ++g_ias_tsn, 0x02}, ctx), "action", "emergency"), "t10_ts0218: ssIasAce command 0x02 -> action \"emergency\"");
    // The old stub decoded genOnOff: a button does not use it.
    check(!has(zcl(*d, 0x0006, {0x01, ++g_ias_tsn, 0x02}, ctx), "action"), "t10_ts0218: a genOnOff toggle publishes no `action`");
    check(!has(zcl(*d, 0x0006, {0x01, ++g_ias_tsn, 0x01}, ctx), "action"), "t10_ts0218: a genOnOff on publishes no `action`");
    // fz.battery: batteryPercentageRemaining is half-percent units (raw / 2; 255 is invalid).
    check(i_of(zcl(*d, 0x0001, {0x18, ++g_ias_tsn, 0x0A, 0x21, 0x00, 0x20, 200}, ctx), "battery", 100), "t10_ts0218: genPowerCfg 0x0021 report 200 -> battery 100");
    check(i_of(zcl(*d, 0x0001, {0x18, ++g_ias_tsn, 0x0A, 0x21, 0x00, 0x20, 100}, ctx), "battery", 50), "t10_ts0218: genPowerCfg 0x0021 report 100 -> battery 50");
    check(approx(f_of(zcl(*d, 0x0001, {0x18, ++g_ias_tsn, 0x0A, 0x21, 0x00, 0x20, 101}, ctx), "battery"), 50.5), "t10_ts0218: genPowerCfg 0x0021 report 101 -> battery 50.5");
    check(!has(zcl(*d, 0x0001, {0x18, ++g_ias_tsn, 0x0A, 0x21, 0x00, 0x20, 255}, ctx), "battery"), "t10_ts0218: genPowerCfg 0x0021 report 255 (invalid) -> no battery");
    // Exposes: battery Numeric 0..100 %, action an Enum (z2m lists `click` and publishes `emergency`; both are offered).
    const Expose* bat = find_expose(*d, "battery");
    check(bat && bat->type == ExposeType::Numeric && bat->access == Access::State && bat->unit && std::strcmp(bat->unit, "%") == 0 &&
              bat->value_min == 0 && bat->value_max == 100, "t10_ts0218: battery is a State Numeric 0..100 %");
    const Expose* act = find_expose(*d, "action");
    check(act && act->access == Access::State && t10_options_are(act, {"click", "emergency"}), "t10_ts0218: action is a State Enum [click, emergency]");
    check(!bound_to(*d, 0x0006), "t10_ts0218: no genOnOff {1, 0x0006} bind (z2m has no configure)");
    check(d->to_zigbee_count == 0, "t10_ts0218: nothing to write (z2m toZigbee [])");
}

// dp::static_label (lib/tuya.ts:1784 valueConverter.static): publishes its label whatever the datapoint carries. The two other
// users keep their decoded labels.
void t10_static_label() {
    RuntimeContext& ctx = test_ctx();
    constexpr tuya::TuyaDpMapEntry e = tuya::dp::static_label(9, "action", "hello");
    check(e.dp_id == 9 && e.out_key && std::strcmp(e.out_key, "action") == 0 && e.expand_cfg &&
              std::strcmp(static_cast<const char*>(e.expand_cfg), "hello") == 0, "t10_static_label: the entry carries dp, key and label");
    for (const Value& v : {uval(0), uval(7), bval(true), ival(-3)}) {
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        const bool ok = e.expand(e, v, ctx, out);
        const Value* r = out.find("action");
        check(ok && r && r->type == ValueType::StringRef && r->str && std::strcmp(r->str, "hello") == 0, "t10_static_label: any value publishes the label");
    }
    // 07P4 (tuya.ts #07P4, _TZE284_0or4eirj): DP1..8 -> action scene_N, whatever the value or type.
    const PreparedDefinition* p = resolve("TS0601", "_TZE284_0or4eirj");
    if (!p) { check(false, "t10_static_label: 07P4 resolves"); }
    else {
        check(s_is(tuya_report(*p, 3, 0x04, {0}, ctx), "action", "scene_3"), "t10_static_label: 07P4 DP3 enum -> action scene_3");
        check(s_is(tuya_report(*p, 8, 0x01, {1}, ctx), "action", "scene_8"), "t10_static_label: 07P4 DP8 bool -> action scene_8");
        check(s_is(tuya_report(*p, 1, 0x02, {0, 0, 0, 9}, ctx), "action", "scene_1"), "t10_static_label: 07P4 DP1 value -> action scene_1");
    }
    // Moes SFL02-Z-2 (moes.ts #SFL02-Z-2, _TZE284_uenof8jd): DP1 / DP2 -> action scene_1 / scene_2.
    const PreparedDefinition* m = resolve("TS0601", "_TZE284_uenof8jd");
    if (!m) { check(false, "t10_static_label: SFL02-Z-2 resolves"); }
    else {
        check(s_is(tuya_report(*m, 1, 0x04, {0}, ctx), "action", "scene_1"), "t10_static_label: SFL02-Z-2 DP1 -> action scene_1");
        check(s_is(tuya_report(*m, 2, 0x04, {1}, ctx), "action", "scene_2"), "t10_static_label: SFL02-Z-2 DP2 -> action scene_2");
    }
}

// Fix round 1, review I-1: z2m valueConverter.static (lib/tuya.ts:1784) has only `from`, so a write of a fixed-label key is refused.
// Before, the row was an Enum with no table and encode_enum sent any number as an enum datapoint (07P4 `action` 3 went to DP1).
void t10_static_label_read_only() {
    RuntimeContext& ctx = test_ctx();
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE284_2baujqot")) {
        check(!encode(*d, "action", uval(1), ctx).ok, "t10_static_label_read_only: SOS action 1 is refused");
        check(!encode(*d, "action", str("emergency"), ctx).ok, "t10_static_label_read_only: SOS action \"emergency\" is refused");
    } else check(false, "t10_static_label_read_only: SOS button resolves");
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE284_0or4eirj")) {   // 07P4
        check(!encode(*d, "action", uval(3), ctx).ok, "t10_static_label_read_only: 07P4 action 3 is refused");
        check(!encode(*d, "action", str("scene_3"), ctx).ok, "t10_static_label_read_only: 07P4 action \"scene_3\" is refused");
        bytes_are(encode(*d, "state_l1", bval(true), ctx), tuya_frame({24, 0x01, 0, 1, 1}), "t10_static_label_read_only: 07P4 state_l1 still writes DP24");
    } else check(false, "t10_static_label_read_only: 07P4 resolves");
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE284_uenof8jd")) {   // Moes SFL02-Z-2
        check(!encode(*d, "action", uval(1), ctx).ok, "t10_static_label_read_only: SFL02-Z-2 action 1 is refused");
        check(!encode(*d, "action", str("scene_2"), ctx).ok, "t10_static_label_read_only: SFL02-Z-2 action \"scene_2\" is refused");
        bytes_are(encode(*d, "state_l1", bval(true), ctx), tuya_frame({24, 0x01, 0, 1, 1}), "t10_static_label_read_only: SFL02-Z-2 state_l1 still writes DP24");
    } else check(false, "t10_static_label_read_only: SFL02-Z-2 resolves");
}

// Fix round 1: kTuyaDpFlagText and kTuyaDpFlagLookupFallback were both 0x400. No shipped row carries one on the wrong type, but a text flag on an
// Enum row made its decode publish the last word for an unmapped value (the lookup fallback), and a fallback flag on a String row let the
// text writer send. Each flag must mean one thing.
void t10_flag_collision() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* any = resolve("TS0601", "_TZE284_2baujqot");
    if (!any) { check(false, "t10_flag_collision: a definition resolves"); return; }
    static constexpr tuya::TuyaEnumEntry kWords[] = { {0, "a"}, {1, "b"} };
    // A text flag on an Enum row: an unmapped value publishes nothing (no fallback flag).
    static constexpr tuya::TuyaDpMapEntry kEnumText[] = { {3, "mode", TuyaDpType::Enum, 1, kWords, 2, tuya::kTuyaDpFlagText} };
    static constexpr tuya::TuyaDatapointMap kEnumTextMap{kEnumText, 1};
    // The real fallback flag on an Enum row: an unmapped value publishes the last word (control).
    static constexpr tuya::TuyaDpMapEntry kEnumFall[] = { {3, "mode", TuyaDpType::Enum, 1, kWords, 2, tuya::kTuyaDpFlagLookupFallback} };
    static constexpr tuya::TuyaDatapointMap kEnumFallMap{kEnumFall, 1};
    const std::uint8_t seven[] = {7};
    const TuyaDpRecord rec{3, 0x04, std::span<const std::uint8_t>(seven, 1)};
    for (const tuya::TuyaDatapointMap* m : {&kEnumTextMap, &kEnumFallMap}) {
        FzConverter self = tuya::kFzTuyaDatapoints;
        self.user_config = m;
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        DecodedMessage msg{};
        tuya::fz_tuya_datapoints(std::span<const TuyaDpRecord>(&rec, 1), msg, self, *any, ctx, out);
        const Value* v = out.find("mode");
        if (m == &kEnumTextMap) check(!v, "t10_flag_collision: a text flag on an Enum row is no lookup fallback (unmapped value 7 publishes nothing)");
        else check(v && v->type == ValueType::StringRef && v->str && std::strcmp(v->str, "b") == 0,
                   "t10_flag_collision: the fallback flag publishes the last word for an unmapped value");
    }
    // A fallback flag on a String row is no text row: the writer refuses it; the real text flag writes (control).
    static constexpr tuya::TuyaDpMapEntry kStrFall[] = { {4, "msg", TuyaDpType::String, 1, nullptr, 0, tuya::kTuyaDpFlagLookupFallback} };
    static constexpr tuya::TuyaDatapointMap kStrFallMap{kStrFall, 1};
    static constexpr tuya::TuyaDpMapEntry kStrText[] = { tuya::dp::text(4, "msg") };
    static constexpr tuya::TuyaDatapointMap kStrTextMap{kStrText, 1};
    for (const tuya::TuyaDatapointMap* m : {&kStrFallMap, &kStrTextMap}) {
        const TzConverter tz{"msg", "manuSpecificTuya", 0xEF00, 0x00, &tuya::tz_tuya_datapoints, m};
        std::uint8_t buf[96] = {};
        std::size_t n = 0;
        const bool ok = tuya::tz_tuya_datapoints("msg", str("hi"), tz, *any, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n);
        if (m == &kStrFallMap) check(!ok, "t10_flag_collision: a fallback flag on a String row is no text row (the write is refused)");
        else check(ok && n == 11 && buf[5] == 4 && buf[6] == 0x03 && buf[8] == 2 && buf[9] == 'h' && buf[10] == 'i',
                   "t10_flag_collision: the text flag writes the string as a string datapoint");
    }
}

void t10_sirens_emergency() {
    t10_static_label();
    t10_ts0224();
    t10_yxzbsl();
    t10_za03();
    t10_sos();
    t10_ts0218();
    t10_static_label_read_only();
    t10_flag_collision();
}


// ── Task 11: the magic packet is sent ───────────────────────────────
// The genBasic Read attribute ids as the step payload / hook argument: manufacturerName 0x0004, zclVersion 0x0000, appVersion 0x0001,
// modelId 0x0005, powerSource 0x0007, 0xFFFE (lib/tuya.ts:1348), two bytes each, little endian.
const Bytes kT11Magic = {0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x05, 0x00, 0x07, 0x00, 0xFE, 0xFF};
struct T11Pair { const char* model; const char* manu; };

int t11_magic_reads(const Rec& r) {
    int n = 0;
    for (const Sent& s : r.reads)
        if (s.cluster == 0x0000 && s.payload == kT11Magic) ++n;
    return n;
}
bool t11_has_stub(const PreparedDefinition& d) {
    return d.configure && (d.configure == zhc::tuya::extend::tuya_base_configure() || d.configure == zhc::tuya::extend::magic_packet());
}
bool t11_has_step(const PreparedDefinition& d) {
    for (std::size_t i = 0; i < d.config_steps_count; ++i) {
        const ConfigStep& s = d.config_steps[i];
        if (s.op == ConfigStepOp::Read && s.cluster_id == 0x0000 && (s.endpoint == 0 || s.endpoint == 1) &&
            s.payload_len == sizeof(zhc::tuya::kTuyaMagicPacketAttrs) &&
            std::memcmp(s.payload, zhc::tuya::kTuyaMagicPacketAttrs, s.payload_len) == 0) return true;
    }
    return false;
}
// What the hub sends while it configures the device with this fingerprint: the reads, with every bind accepted.
bool t11_configure(const char* model, const char* manu, Rec& r, bool& resolved) {
    const PreparedDefinition* d = resolve(model, manu);
    resolved = d != nullptr;
    if (!d) return false;
    RuntimeContext& ctx = rec_ctx(r);
    const bool ok = run_configure(*d, ctx);
    g_rec = nullptr;
    return ok;
}
// `want` = how many magic reads a device with each fingerprint gets (z2m: 1 for a tuyaBase / tuyaMagicPacket / configureMagicPacket
// definition, 0 for the others), and the one read is genBasic on endpoint 1 with no manufacturer code.
void t11_pairs(const T11Pair* t, std::size_t n, int want, const char* what) {
    for (std::size_t i = 0; i < n; ++i) {
        Rec r;
        bool resolved = false;
        t11_configure(t[i].model, t[i].manu, r, resolved);
        char msg[200];
        std::snprintf(msg, sizeof msg, "t11_magic_packet: %s %s / %s resolves", what, t[i].model, t[i].manu);
        check(resolved, msg);
        const int got = t11_magic_reads(r);
        std::snprintf(msg, sizeof msg, "t11_magic_packet: %s %s / %s gets %d magic read(s), z2m %d (all reads %zu)", what, t[i].model, t[i].manu, got, want,
                      r.reads.size());
        check(got == want, msg);
        if (want == 1 && got == 1) {
            bool shape = false;
            for (const Sent& s : r.reads) if (s.payload == kT11Magic) shape = s.ep == 1 && s.cluster == 0x0000 && s.manu == 0;
            std::snprintf(msg, sizeof msg, "t11_magic_packet: %s %s / %s reads genBasic on endpoint 1, no manufacturer code", what, t[i].model, t[i].manu);
            check(shape, msg);
        }
    }
}

// z2m tuyaBase (tuya.ts ZB-DG03, "tuyaBase({dp: true})"): the one packet, and nothing else is read.
void t11_one_packet() {
    Rec r;
    bool resolved = false;
    const bool ok = t11_configure("TS0601", "_TZE204_v6iczj35", r, resolved);
    check(resolved && ok, "t11_magic_packet: _TZE204_v6iczj35 resolves and configure succeeds");
    check(r.reads.size() == 1 && t11_magic_reads(r) == 1, "t11_magic_packet: _TZE204_v6iczj35 configure reads exactly once, the magic attributes");
    check(r.reads.size() == 1 && r.reads[0].ep == 1 && r.reads[0].cluster == 0x0000 && r.reads[0].manu == 0 && r.reads[0].payload == kT11Magic,
          "t11_magic_packet: _TZE204_v6iczj35 read = endpoint 1, genBasic, 0x0004 0x0000 0x0001 0x0005 0x0007 0xFFFE, manufacturer code 0");
    check(r.cmds.empty(), "t11_magic_packet: _TZE204_v6iczj35 configure sends no command");
}

// One packet from a definition that carried both the stub and kConfigStepsTuyaMagicPacket (or a longer step list with the read in it).
const T11Pair kT11Dup[] = {
    {"TS0601", "_TZE28C1000000_1co7rppm"},  // kDef_SWDZ_1_B -> z2m tuya:SWDZ-1-B exact
    {"TS0601", "_TZE204_jrtvxwvy"},  // kDef_TS0601_floor_thermostat_jrtvxwvy -> z2m tuya:TS0601_floor_thermostat_jrtvxwvy exact
    {"TS0601", "_TZE200_myd45weu"},  // kDefTS0601_soil -> z2m tuya:TS0601_soil exact
    {"TS0225", "_TZE200_2aaelwxk"},  // kDef_ZG_205Z_A_TS0225 -> z2m hobeian:ZG-205Z/A exact
    {"CK-BL702-MWS-01(7016)", "HOBEIAN"},  // kDef_ZG_205Z_A_CK -> z2m hobeian:ZG-205Z/A exact
    {"TS0601", "_TZ3210_emqmwtym"},  // kDefEPJ_ZB -> z2m tuya:EPJ-ZB exact
    {"TS0601", "_TZE204_vw5ufrvc"},  // kDef_TS0601_air_quality_sensor_3 -> z2m tuya:TS0601_air_quality_sensor_3 exact
    {"ZG-107Z", ""},  // kDef_ZG_107Z -> z2m hobeian:ZG-107Z exact
    {"ZG-307Z", ""},  // kDef_ZG_307Z -> z2m hobeian:ZG-307Z exact
    {"TS0601", "_TZ3210_5rta89nj"},  // kDef_ZC_LP01 -> z2m moes:ZC-LP01 exact
    {"TS004F", "_TZ3000_wc3gjyp3"},  // kDef_ERS_10TZBVB_AA -> z2m moes:ERS-10TZBVB-AA NONEXACT
    {"TS0601", "_TZE200_aoclfnxz"},  // kDef_BHT_002 -> z2m moes:BHT-002 exact
    {"TS0601", "_TZE200_5toc8efa"},  // kDef_BHT_002_5toc8efa -> z2m moes:BHT-002 exact
    {"TS0601", "_TZE200_ztvwu4nk"},  // kDef_BHT_002_rawtemp -> z2m moes:BHT-002 exact
    {"TS0601", "_TZE284_cf4b5ktf"},  // kDef_ZM7LT3 -> z2m moes:ZM7LT3 exact
    {"TS0601", "_TZE200_chyvmhay"},  // kDef_D368308_2010 -> z2m lidl:368308_2010 exact
    {"TS0601", "_TZE200_jowqowye"},  // kDef_SISWD11_ZB -> z2m mercator:SISWD11-ZB exact
    {"TS0601", "_TZE20C1000000_9segdjw4"},  // kDef_MS_TRI_ZB -> z2m nova_digital:MS-TRI-ZB exact
    {"TS0601", "_TZE200_urvgsb2x"},  // kDef_EPT_A30Z_GY_PL -> z2m homycloud:EPT-A30Z/GY-PL exact
    {"TS0601", "_TZE200_kafooqvr"},  // kDef_WTFHA025 -> z2m knockautx:WTFHA025 exact
    {"TS0601", "_TZE204_lnsk1ead"},  // kDef_MS_JT_63 -> z2m movesmart:MS-JT-63 exact
    {"TS0601", "_TZE284_hva0ao7p"},  // kDef_SY_6872860 -> z2m sygonix:SY-6872860 exact
    {"TS0601", "_TZE200_d2nady2a"},  // kDef_ST001 -> z2m gluon:ST001 exact
    {"TS0601", "_TZE284_7qc2wlqr"},  // kDef_BL82_TYZ1 -> z2m manhot:BL82-TYZ1 exact
    {"TS0601", "_TZE284_ncc7uahd"},  // kDef_MH03_1Z_OLED -> z2m manhot:MH03-1Z-OLED exact
    {"TS0601", "_TZE284_dnhhp8ew"},  // kDef_MH03_2Z_OLED -> z2m manhot:MH03-2Z-OLED exact
    {"TS0601", "_TZE284_59dz7ioi"},  // kDef_MH03_3Z_OLED -> z2m manhot:MH03-3Z-OLED exact
    {"TS0601", "_TZE284_esnu2jxv"},  // kDef_MH03_4Z_OLED -> z2m manhot:MH03-4Z-OLED exact
    {"TS0601", "_TZE284_zykra2yj"},  // kDef_MH03_6Z_OLED -> z2m manhot:MH03-6Z-OLED exact
    {"TS0601", "_TZE284_hwv3by9k"},  // kDef_MH03_8Z_OLED -> z2m manhot:MH03-8Z-OLED exact
    {"TS0603", "_TZE600_wxq8dpha"},  // kDef_VM_Zigbee_S02_0_10V (ZHAC lists TS0603; z2m lonsonho VM-Zigbee-S02-0-10V is found by model name)
};
// Steps only (no stub): unchanged, still one packet.
const T11Pair kT11StepOnly[] = {
    {"TS0052", "_TZ3000_zjtxnoft"},  // kDefGen_TS0052_2 -> z2m tuya:TS0052_2 exact
    {"TS004F", "_TZ3000_abrsvsou"},  // kDefGen_ZG_101ZD -> z2m hobeian:ZG-101Z/D NONEXACT
    {"TS004F", "_TZ3000_4fjiwweb"},  // kDef_TS004F_knob -> z2m tuya:ERS-10TZBVK-AA NONEXACT
    {"TS0001", "_TZ3000_hktqahrq"},  // kDef_WHD02 -> z2m tuya:WHD02 exact
    {"TS011F", "_TZ3000_rk2yzt0u"},  // kDefZN231392_TS011F -> z2m tuya:ZN231392 NONEXACT
    {"TS0001", "_TZ3000_o4cjetlm"},  // kDefZN231392_TS0001 -> z2m tuya:ZN231392 NONEXACT
    {"TS0011", "_TYZB01_rifa0wlb"},  // kDefZN231392_TS0011 -> z2m tuya:ZN231392 NONEXACT
    {"TS0222", "_TZ3000_kky16aay"},  // kDefTS0222_temperature_humidity -> z2m tuya:TS0222_temperature_humidity exact
    {"TS0222", "_TZ3000_8uxxzz4b"},  // kDefTS0222_light -> z2m tuya:TS0222_light exact
    {"TS0222", "_TZ3000_t9qqxn70"},  // kDefTHE01860A -> z2m tuya:THE01860A exact
    {"TS0222", "_TZ3000_j6adk9id"},  // kDefTS0222_solar_light -> z2m tuya:TS0222_solar_light exact
    {"TS110E", "_TZ3210_zxbtub8r"},  // kDefTS110E_1gang_1 -> z2m tuya:TS110E_1gang_1 exact
    {"TS0002", "_TZ3000_01gpyda5"},  // kDef_TS0002_basic -> z2m tuya:TS0002_basic exact
    {"TS0002", "_TZ3000_hznzbl0x"},  // kDef_TS0002_basic_countdown -> z2m tuya:TS0002_basic exact
};
// z2m definitions with a tuyaBase / tuyaMagicPacket / configureMagicPacket whose ZHAC definition carries the stub, one per vendor registry.
const T11Pair kT11Send[] = {
    {"TS0601", "_TZE200_n8dljorx"},  // kDefGen_ZG_102Z -> z2m hobeian:ZG-102Z
    {"TS011F", "_TZ3000_2xlvlnez"},  // kDefMoes__TZ3000_2xlvlnez -> z2m moes:ZP-LZ-FR2U
    {"TS0601", "_TZE200_yw7cahqs"},  // kDef_SEA801 -> z2m saswell:SEA801-Zigbee/SEA802-Zigbee
    {"TS0601", "_TZE204_8fffc3kb"},  // kDefGle__TZE204_8fffc3kb -> z2m gledopto:GL-SPI-206P
    {"TS0601", "_TZE204_p3lqqy2r"},  // kDefNam__TZE204_p3lqqy2r -> z2m namron:4512752/4512753
    {"TS0601", "_TZE200_1vxgqfba"},  // kDefZem__TZE200_1vxgqfba -> z2m zemismart:ZM25R1
    {"TS011F", "_TZ3218_kwht8j5m"},  // kDefQa__TZ3218_kwht8j5m -> z2m qa:QASZP
    {"TS0601", "_TZE204_b8vxct9l"},  // kDefLin__TZE204_b8vxct9l -> z2m lincukoo:SZLR08T
    {"TS0601", "_TZE200_moycceze"},  // kDefImm__TZE200_moycceze -> z2m immax:07505L
    {"TS0601", "_TZE284_1oft6qso"},  // kDef_CH8Z -> z2m automaton:CH8Z
    {"TS0601", "_TZE204_s139roas"},  // kDefAva__TZE204_s139roas -> z2m avatto:ZWSH16
    {"TS0601", "_TZE204_6ewjlefg"},  // kDef_BVRF_L001 -> z2m beca:BVRF-L001
    {"TS0601", "_TZE200_lhpnrfmy"},  // kDefBox__TZE200_lhpnrfmy -> z2m box:ERC2201-Z
    {"TS0225", "_TZ3210_eep3fewj"},  // kDef_TS0225_EKAZA -> z2m ekaza:TS0225_EKAZA
    {"TS0601", "_TZE200_awnadkan"},  // kDefEng__TZE200_awnadkan -> z2m engo:EONE-230W
    {"TS0601", "_TZE200_i48qyn9s"},  // kDefEss__TZE200_i48qyn9s -> z2m essentials:_TZE200_i48qyn9s
    {"TS0601", "_TZE200_dmfguuli"},  // kDef_EZ200 -> z2m evanell:EZ200
    {"TS110F", "_TZ3210_lfbz816s"},  // kDef_ZB006_X -> z2m fantem:ZB006-X
    {"TS0601", "_TZE200_wt9agwf3"},  // kDef_FK_V02 -> z2m frankever:FK_V02
    {"TS0601", "_TZE200_4hbx5cvx"},  // kDef_TS0601_futurehome_thermostat -> z2m futurehome:TS0601_futurehome_thermostat
    {"TS0601", "_TZE200_sh1btabb"},  // kDef_QT06_1 -> z2m giex:QT06_1
    {"TS0601", "_TZE28C1000000_ntqql63p"},  // kDef_TS0601_GIRIER -> z2m girier:TS0601_GIRIER
    {"TS0601", "_TZE200_vrjkcam9"},  // kDef_PF_PM02D_TYZ -> z2m iotperfect:PF-PM02D-TYZ
    {"TS0601", "_TZE200_htnnfasr"},  // kDefLid__TZE200_htnnfasr -> z2m lidl:PSBZS A1
    {"TS0225", "_TZ3218_awarhusb"},  // kDef_ES1ZZ_TY_ -> z2m linptech:ES1ZZ(TY)
    {"TS0601", "_TZE200_lq0ffndf"},  // kDef_MG_GPO02Z -> z2m makegood:MG-GPO02Z
    {"TS0601", "_TZE204_k6rdmisz"},  // kDefMaz__TZE204_k6rdmisz -> z2m mazda:TR-M2Z
    {"TS0601", "_TZE200_ne4pikwm"},  // kDefNed__TZE200_ne4pikwm -> z2m nedis:ZBHTR20WT
    {"TS0601", "_TZE200_nlrfgpny"},  // kDefNeo__TZE200_nlrfgpny -> z2m neo:NAS-AB06B2
    {"TS0601", "_TZE204_qvxrkeif"},  // kDefNou__TZE204_qvxrkeif -> z2m nous:E9
    {"TS0601", "_TZE204_kgaxpvxr"},  // kDefOne__TZE204_kgaxpvxr -> z2m onenuo:288WZ
    {"TS0601", "_TZE200_7a5ob7xq"},  // kDefOrz__TZE200_7a5ob7xq -> z2m orztech:_TZE200_7a5ob7xq
    {"TS0601", "_TZE200_akjefhj5"},  // kDef_ZVG1 -> z2m rtx:ZVG1
    {"TS0601", "_TZE200_ytx9fudw"},  // kDefSen__TZE200_ytx9fudw -> z2m senoro:Senoro.Win
    {"TS0601", "_TZE204_uc0iv1hb"},  // kDef_ZB_DG02 -> z2m spacetronik:ZB-DG02
    {"TS0601", "_TZE204_p1qrtljn"},  // kDefTec__TZE204_p1qrtljn -> z2m tech:VNTH-T2_v2
    {"TS0601", "_TZE204_6fk3gewc"},  // kDef_PCI_E -> z2m weten:PCI E
    {"TS0601", "_TZE284_hbjwgkdh"},  // kDefXen__TZE284_hbjwgkdh -> z2m xenon:X7726
    {"TS0601", "_TZE204_dqy15zxy"},  // kDef_ZCMR_1 -> z2m nova_digital:ZCMR-1
    {"TS0601", "_TZE200_ops9sidw"},  // kDef_MW833P -> z2m mowe:MW833P
};
// z2m definitions WITHOUT any of the three (legacy converters, own configure) whose ZHAC definition carried the stub: no packet.
const T11Pair kT11Silent[] = {
    {"TS0601", "_TZE200_nojsjtj2"},  // kDefGen_ZG_101Z -> z2m tuya:ZG-101Z
    {"TS0207", "_TZ3210_p68kms0l"},  // kDefGen__TZ3210_p68kms0l -> z2m tuya:RB-SRAIN01
    {"TS0207", "_TZ3210_tgvtvdoc"},  // kDefGen__TZ3210_tgvtvdoc -> z2m tuya:RB-SRAIN01
    {"TS0601", "_TZE200_mja3fuja"},  // kDefTZE200_mja3fuja -> z2m tuya:TS0601_air_quality_sensor
    {"TS0601", "_TZE204_wzre8hu2"},  // kDef_TS0601_cover_1_tilt -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_bjawzodf"},  // kDefTS0601_th_sensor_zl -> z2m tuya:TS0601_temperature_humidity_sensor_1
    {"TS0601", "_TZE200_pisltm67"},  // kDef_S_LUX_ZB -> z2m tuya:S-LUX-ZB
    {"TS0601", "_TZE200_bq5c8xfe"},  // kDefTS0601_th_sensor_1 -> z2m tuya:TS0601_temperature_humidity_sensor_1
    {"TS0601", "_TZE200_bqcqqjpb"},  // kDefTZE200_bqcqqjpb -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_dwcarsat"},  // kDefTS0601_air_house_keeper -> z2m tuya:TS0601_smart_air_house_keeper
    {"TS0601", "_TZE200_3ejwxpmu"},  // kDefTS0601_air_quality -> z2m tuya:TS0601_temperature_humidity_co2_sensor
    {"TS0601", "_TZE200_44af8vyi"},  // kDefTS0601_th_sensor_1 -> z2m tuya:TS0601_temperature_humidity_sensor_1
    {"TS0601", "_TZE200_zl1kmjqx"},  // kDefTS0601_th_sensor_zl -> z2m tuya:TS0601_temperature_humidity_sensor_1
    {"TS0601", "_TZE200_khx7nnka"},  // kDefTS0601_illuminance_xfy -> z2m tuya:XFY-CGQ-ZIGB
    {"TS0601", "_TZE200_7bztmfm1"},  // kDefDCR_CO -> z2m tuya:DCR-CO
    {"TS0601", "_TZE200_qq9mpfhw"},  // kDefTS0601_water_sensor -> z2m tuya:TS0601_water_sensor
    {"TS0601", "_TZE200_vzqtvljm"},  // kDefTS0601_ith_sensor -> z2m tuya:TS0601_illuminance_temperature_humidity_sensor_1
    {"TS0601", "_TZE200_fwoorn8y"},  // kDefTM081 -> z2m tuya:TM001-ZA/TM081
    {"TS0601", "_TZE200_kzm5w4iz"},  // kDefTS0601_vibration -> z2m tuya:TS0601_vibration_sensor
    {"TS0601", "_TZE200_byzdayie"},  // kDefTS0601_din -> z2m tuya:TS0601_din
    {"TS0601", "_TZE200_holel4dk"},  // kDefTS0601_tshps_radar -> z2m tuya:TS0601_smart_human_presence_sensor_1
    {"TS0601", "_TZE200_4vobcgd3"},  // kDefTS0601_cover -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_nogaemzt"},  // kDefTS0601_cover_inv -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_hkdl5fmv"},  // kDefHochDin -> z2m tuya:TS0601_rcbo
    {"TS0601", "_TZE200_cowvfni3"},  // kDefTZE200_cover -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_3i3exuay"},  // kDefTZE200_door2 -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_auin8mzr"},  // kDefTZE200_motion -> z2m tuya:TS0601_motion_sensor
    {"TS0601", "_TZE200_fdtjuw7u"},  // kDefTZE200_multi_outlet -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_nueqqe6k"},  // kDefTZE200_nueqqe6k -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_8ygsuhe1"},  // kDefTS0601_air_quality -> z2m tuya:TS0601_air_quality_sensor
    {"TS0601", "_TZE200_ryfmq5rl"},  // kDefTS0601_air_quality_ryfmq5rl -> z2m tuya:TS0601_air_quality_sensor
    {"TS0601", "_TZE200_fctwhugx"},  // kDefTZE200_relay_power -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_rddyvrci"},  // kDefTZE200_roller_shade -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_fsb6zw01"},  // kDefTS0601_din -> z2m tuya:TS0601_din
    {"TS0601", "_TZE200_zpzndjez"},  // kDefTZE200_zpzndjez -> z2m tuya:TS0601_cover_1
    {"TS0601", "_TZE200_eegnwoyw"},  // kDefTS0601_cover_2 -> z2m tuya:TS0601_cover_2
    {"TS0601", "_TZE204_kyzjsjo3"},  // kDef_QAT44Z4H -> z2m qa:QAT44Z4H
    {"TS0601", "_TZE204_4cl0dzt4"},  // kDef_QAT44Z6H -> z2m qa:QAT44Z6H
    {"TS0601", "_TZE200_8daqwrsj"},  // kDef_SMART_HEAT10 -> z2m alecto:SMART-HEAT10
    {"TS0601", "_TZE200_qtbrwrfv"},  // kDef_SMART_SMOKE10 -> z2m alecto:SMART-SMOKE10
    {"5j6ifxj", ""},  // kDef_BW_IS3 -> z2m blitzwolf:BW-IS3
    {"TS0601", "_TZE200_yenbr4om"},  // kDef_BSEED_TS0601_cover -> z2m bseed:BSEED_TS0601_cover
    {"TS0202", "_TZ3210_0aqbrnts"},  // kDef_ZB003_X -> z2m fantem:ZB003-X
    {"TS0601", "_TZE200_swhwv3k3"},  // kDef_C10_3E_1_2 -> z2m novo:C10-3E-1.2
    {"TS0601", "_TZE200_arge1ptm"},  // kDef_QT_05M -> z2m qoto:QT-05M
    {"TS0601", "_TZE200_zivfvd7h"},  // kDef_GS361A_H04 -> z2m siterwell:GS361A-H04
    {"TS0601", "_TZE200_sbordckq"},  // kDef_SM_1CTW_EU -> z2m somgoms:SM-1CTW-EU
    {"tdtqgwv", ""},  // kDef_ZSTY_SM_11ZG_US_W -> z2m somgoms:ZSTY-SM-11ZG-US-W
    {"bordckq", ""},  // kDef_ZSTY_SM_1CTZG_US_W -> z2m somgoms:ZSTY-SM-1CTZG-US-W
    {"hpb9yts", ""},  // kDef_ZSTY_SM_1DMZG_US_W -> z2m somgoms:ZSTY-SM-1DMZG-US-W
};

// Definitions an earlier task of this round gave `.configure = tuya_base_configure()` (z2m tuyaBase): one packet each.
const T11Pair kT11Earlier[] = {
    {"TS0601", "_TZE200_jthf7vb6"},   // WLS-100z (Task 6, tuya.ts:9588)
    {"Excellux", "CAT0001"},          // ZG-102MV (Task 6, tuya.ts:30154)
    {"TS0601", "_TZE204_mqij5jas"},   // JKD-839Z (Task 8, tuya.ts:5215)
    {"TS0601", "_TZE20C_ycab9txf"},   // ZAS-01P (Task 8, tuya.ts:31332)
};

// z2m definitions with a tuyaBase / tuyaMagicPacket / configureMagicPacket whose ZHAC definition had neither the ConfigureFn nor the step (the
// packet was never sent) and no configure of its own: fingerprints that name the manufacturer, one per definition (audit "add_stub").
const T11Pair kT11Gap[] = {
    {"C-ZB-SEMO", "Candeo"},  // kDef_C_ZB_SEMO -> z2m candeo:C-ZB-SEMO
    {"TS0001", "_TZ3000_majwnphg"},  // kDef_JR_ZDS01 -> z2m girier:JR-ZDS01
    {"TS0601", "_TZE200_wlosfena"},  // kDef_D07703L -> z2m immax:07703L
    {"TS004F", "_TZ3000_krwtzhfd"},  // kDef_D07767L -> z2m immax:07767L
    {"TS011F", "_TZ3000_0yxeawjt"},  // kDef_WK34_EU -> z2m lellki:WK34-EU
    {"TS011F", "_TZ3000_z6fgd73r"},  // kDef_XF_EU_S100_1_M -> z2m lellki:XF-EU-S100-1-M
    {"TS011F", "_TZ3000_kdi2o9m6"},  // kDef_HG06337 -> z2m lidl:HG06337
    {"TS0101", "_TZ3000_pnzfdr9y"},  // kDef_HG06619 -> z2m lidl:HG06619
    {"TS0101", "_TZ3000_br3laukf"},  // kDef_HG06620 -> z2m lidl:HG06620
    {"TS011F", "_TZ3000_j1v25l17"},  // kDef_HG08673 -> z2m lidl:HG08673
    {"TS0001", "_TZ3000_t3s9qmmg"},  // kDef_X701A -> z2m lonsonho:X701A
    {"TS0201", "_TZ3000_82ptnsd4"},  // kDef_SMA03P -> z2m mercator:SMA03P
    {"TS011F", "_TZ3210_raqjcxo5"},  // kDef_SPP02G -> z2m mercator:SPP02G
    {"TS011F", "_TZ3210_7jnk7l3k"},  // kDef_SPP02GIP -> z2m mercator:SPP02GIP
    {"TS011F", "_TZ3210_pfbzs1an"},  // kDef_SPPUSB02 -> z2m mercator:SPPUSB02
    {"TS0222", "_TZ3000_ubuikmgo"},  // kDef_ZSS_QT_LTH_C -> z2m moes:ZSS-QT-LTH-C
    {"TS0601", "_TZE284_wtikaxzs"},  // kDef_E6 -> z2m nous:E6
    {"TS0601", "_TZE200_lve3dvpy"},  // kDef_SZ_T04 -> z2m nous:SZ-T04
    {"TS110E", "_TZ3210_hzdhb62z"},  // kDef_QADZ1 -> z2m qa:QADZ1
    {"TS0041A", "_TYZB01_ub7urdza"},  // kDef_SBDV_00032 -> z2m sber:SBDV-00032
    {"TS1101", "_TZ3000_7ysdnebc"},  // kDefGen__TZ3000_7ysdnebc -> z2m tuya:TS1101_dimmer_module_2ch
    {"TS1002", "_TZ3000_etufnltx"},  // kDefGen__TZ3000_etufnltx -> z2m tuya:F00XN00-04-1
    {"TS0601", "_TZ3000_uim07oem"},  // kDefTS0601_switch_4g -> z2m tuya:TS0601_switch
    {"TS0601", "_TZE200_2dpplnsn"},  // kDefGen__TZE200_2dpplnsn -> z2m tuya:HT-10
    {"TS0601", "_TZE200_f1pvdgoh"},  // kDefTS0601_pir -> z2m tuya:TS0601_pir
    {"TS0601", "_TZE200_ghynnvos"},  // kDefTS0601_pir_ghynnvos -> z2m tuya:TS0601_pir
    {"TS0601", "_TZE200_me6wtiqs"},  // kDefTS0601_pir -> z2m tuya:TS0601_pir
    {"TS0601", "_TZE200_wv90ladg"},  // kDefGen__TZE200_wv90ladg -> z2m tuya:HT-08
    {"TS0601", "_TZE200_xby0s3ta"},  // kDefGen__TZE200_xby0s3ta -> z2m tuya:TS0601_thermostat
    {"TS0601", "_TZE200_znzs7yaw"},  // kDefGen__TZE200_znzs7yaw -> z2m tuya:HY08WE
    {"TS0601", "_TZE200_zyrdrmno"},  // kDefGen__TZE200_zyrdrmno -> z2m tuya:ZB-Sm
    {"TS0601", "_TZE284_5ys44kzo"},  // kDefGen__TZE284_5ys44kzo -> z2m tuya:TYSCENECUBE
    {"TS0222", "_TYZB01_4mdqxxnn"},  // kDefTS0222 -> z2m tuya:TS0222
    {"Excellux", "DHT0001"},  // kDef_DHT0001 -> z2m tuya:DHT0001
    {"TS0201", "_TZ3000_dowj6gyi"},  // kDef_IH_K009 -> z2m tuya:IH-K009
    {"TS0201", "_TZ3000_itnrsufe"},  // kDef_KCTW1Z -> z2m tuya:KCTW1Z
    {"TS0201", "_TZ3000_qaaysllp"},  // kDef_LCZ030 -> z2m tuya:LCZ030
    {"TS0111", "_TYZB01_ymcdbl3u"},  // kDef_TS0111_valve -> z2m tuya:TS0111_valve
    {"TS011F", "_TZ3000_2uollq9d"},  // kDef_TS011F_plug_3 -> z2m tuya:TS011F_plug_3
    {"TS0202", "_TYZB01_vwqnz1sn"},  // kDef_TS0202_3 -> z2m tuya:TS0202_3
    {"TS0001", "_TZE21C_dohbhb5k"},  // kDef_1_ZB_WSD -> z2m tuya:1-ZB-WSD
    {"TS0201", "_TZ3000_bguser20"},  // kDef_WSD500A -> z2m tuya:WSD500A
    {"Excellux", "DSS0010"},  // kDef_ZG_101K -> z2m tuya:ZG-101K
    {"Excellux", "VABRATE"},  // kDef_ZG_103V -> z2m tuya:ZG-103V
    {"Excellux", "NTCHT01"},  // kDef_ZG_105NTH -> z2m tuya:ZG-105NTH
    {"Excellux", "C6B7KM9"},  // kDef_ZG_301A -> z2m tuya:ZG-301A
    {"Arteco", "A89G12C"},  // kDef_ZS_SF00 -> z2m tuya:ZS-SF00
    {"TS0101", "_TZ3210_eymunffl"},  // kDef_R7060 -> z2m woox:R7060
    {"TS0601", "_TZE200_wnvhlcgl"},  // kDef_R7067 -> z2m woox:R7067
    {"TS011F", "_TZ3000_b1q8kwmh"},  // kDef_ZMO_606_20A -> z2m zemismart:ZMO-606-20A
    {"TS0601", "_TZE200_zqtiam4u"},  // kDef_ZM_RM02 -> z2m zemismart:ZM-RM02
};

void t11_tables() {
    t11_pairs(kT11Gap, std::size(kT11Gap), 1, "z2m sends, was silent:");
    t11_pairs(kT11Earlier, std::size(kT11Earlier), 1, "earlier task:");
    t11_pairs(kT11Dup, std::size(kT11Dup), 1, "stub + step:");
    t11_pairs(kT11StepOnly, std::size(kT11StepOnly), 1, "step only:");
    t11_pairs(kT11Send, std::size(kT11Send), 1, "z2m sends:");
    t11_pairs(kT11Silent, std::size(kT11Silent), 0, "z2m silent:");
}

// No registered definition (any vendor registry) has both the stub and the step: the packet would go twice.
void t11_registry_guard() {
    std::size_t stubs = 0, steps = 0;
    for (const PreparedDefinition* d : registries()) {
        if (!d) continue;
        const bool stub = t11_has_stub(*d), step = t11_has_step(*d);
        stubs += stub; steps += step;
        if (stub && step) {
            char msg[200];
            std::snprintf(msg, sizeof msg, "t11_magic_packet: %s / %s carries the stub AND a magic step (packet sent twice)", d->vendor ? d->vendor : "?",
                          d->model ? d->model : "?");
            check(false, msg);
        }
    }
    // The walk sees the definitions it guards (a registry change that hides them all would pass the loop above).
    check(stubs >= 500 && steps >= 100, "t11_magic_packet: the registry walk sees the stub and step carriers");
}

// The host may have no read hook (ZCL reads not wired): configure neither crashes nor changes its result.
void t11_no_read_hook() {
    const PreparedDefinition* stub = resolve("TS0601", "_TZE204_v6iczj35");
    const PreparedDefinition* step_only = resolve("TS0002", "_TZ3000_01gpyda5");
    if (!stub || !step_only) { check(false, "t11_magic_packet: no-hook definitions resolve"); return; }
    RuntimeContext& ctx = test_ctx();
    const auto rd = ctx.configure_read;
    ctx.configure_read = nullptr;
    check(run_configure(*stub, ctx), "t11_magic_packet: a stub definition configures to success without a read hook (the packet is skipped)");
    // As before: a magic Read STEP is fail-closed without the hook (dispatch.cpp Read case), the stub is not.
    check(!run_configure(*step_only, ctx), "t11_magic_packet: a step-only definition still fails configure without a read hook (unchanged)");
    ctx.configure_read = rd;
}

void t11_magic_packet() {
    t11_one_packet();
    t11_tables();
    t11_registry_guard();
    t11_no_read_hook();
}

// ── Task 12: boolean datapoints typed Numeric / Enum ────────────────
// z2m reads these with a type-agnostic converter and writes the JS boolean as a Bool datapoint (type 0x01). A Numeric row dropped a Bool
// report and wrote a VALUE frame, an Enum row dropped it and wrote an ENUM frame. Review Focus 2: each retyped DP+key is one Bool row.
struct T12Row { std::uint8_t dp; const char* key; bool writable; bool inv; };

// The report as a device may send it: a Bool (type 0x01), an Enum (0x04) or a VALUE (0x02, 4 bytes) carrying `v`.
DispatchResult t12_report(const PreparedDefinition& d, std::uint8_t dp, std::uint8_t type, std::uint8_t v, RuntimeContext& ctx) {
    if (type == 0x02) return tuya_report(d, dp, type, {0, 0, 0, v}, ctx);
    return tuya_report(d, dp, type, {v}, ctx);
}

// One boolean row: every wire type decodes as z2m reads it (`inv` = trueFalse0), the DP+key is a single Bool row, the expose is a Binary with
// z2m's access, and a writable key sends DP type 0x01 for true / false and for the words ON / OFF the rules use.
void t12_row(const PreparedDefinition& d, const char* who, const T12Row& r) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    struct Wire { std::uint8_t type; const char* name; };
    for (const Wire& w : {Wire{0x01, "bool"}, Wire{0x04, "enum"}, Wire{0x02, "value"}}) {
        for (std::uint8_t v = 0; v < 2; ++v) {
            const bool want = r.inv ? v == 0 : v == 1;
            std::snprintf(what, sizeof what, "t12_bool_typing: %s DP%u %s %u -> %s %s", who, unsigned(r.dp), w.name, unsigned(v), r.key, want ? "true" : "false");
            check(b_is(t12_report(d, r.dp, w.type, v, ctx), r.key, want), what);
        }
    }
    std::snprintf(what, sizeof what, "t12_bool_typing: %s DP%u carries exactly one row, a Bool `%s` (no Numeric / Enum row left)", who, unsigned(r.dp), r.key);
    check(only_row(d, r.dp, r.key, TuyaDpType::Bool), what);
    const Expose* x = find_expose(d, r.key);
    std::snprintf(what, sizeof what, "t12_bool_typing: %s `%s` is a Binary expose, %s", who, r.key, r.writable ? "settable" : "read-only");
    check(x && x->type == ExposeType::Binary && (x->access == Access::StateSet) == r.writable, what);
    if (!r.writable) return;
    std::snprintf(what, sizeof what, "t12_bool_typing: %s %s true -> DP%u bool 1", who, r.key, unsigned(r.dp));
    bytes_are(encode(d, r.key, bval(true), ctx), tuya_frame({r.dp, 0x01, 0, 1, 1}), what);
    std::snprintf(what, sizeof what, "t12_bool_typing: %s %s false -> DP%u bool 0", who, r.key, unsigned(r.dp));
    bytes_are(encode(d, r.key, bval(false), ctx), tuya_frame({r.dp, 0x01, 0, 1, 0}), what);
    std::snprintf(what, sizeof what, "t12_bool_typing: %s %s \"ON\" -> DP%u bool 1", who, r.key, unsigned(r.dp));
    bytes_are(encode(d, r.key, str("ON"), ctx), tuya_frame({r.dp, 0x01, 0, 1, 1}), what);
    std::snprintf(what, sizeof what, "t12_bool_typing: %s %s \"OFF\" -> DP%u bool 0", who, r.key, unsigned(r.dp));
    bytes_are(encode(d, r.key, str("OFF"), ctx), tuya_frame({r.dp, 0x01, 0, 1, 0}), what);
}

void t12_rows(const char* model_id, const char* manufacturer, const char* who, std::initializer_list<T12Row> rows) {
    const PreparedDefinition* d = resolve(model_id, manufacturer);
    if (!d) { char what[120]; std::snprintf(what, sizeof what, "t12_bool_typing: %s / %s (%s) resolves", model_id, manufacturer, who); check(false, what); return; }
    for (const T12Row& r : rows) t12_row(*d, who, r);
}

// TO-6 W/B (tuya.ts:7871; the only fingerprint is _TZE200_rqhnxkqu): state_l1..l6 on DP24..29 and backlight_mode on DP36 are
// valueConverter.onOff; TO-WK-1W/B and 2W/B (:8061, :8164) state_lN on DP1..3 are the same.
void t12_nova_digital() {
    t12_rows("TS0601", "_TZE200_rqhnxkqu", "TO-6 W/B",
             {{24, "state_l1", true, false}, {25, "state_l2", true, false}, {26, "state_l3", true, false}, {27, "state_l4", true, false},
              {28, "state_l5", true, false}, {29, "state_l6", true, false}, {36, "backlight_mode", true, false}});
    t12_rows("TS0601", "_TZE284_3xnyj4ga", "TO-WK-1W/B", {{1, "state_l1", true, false}, {2, "state_l2", true, false}});
    t12_rows("TS0601", "_TZE284_exfilann", "TO-WK-2W/B", {{1, "state_l1", true, false}, {2, "state_l2", true, false}, {3, "state_l3", true, false}});
    // The rest of TO-6 is not touched: DP103 induction is a Bool row already, DP38 power_on_behavior stays an Enum.
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_rqhnxkqu");
    if (d) check(only_row(*d, 38, "power_on_behavior", TuyaDpType::Enum) && only_row(*d, 103, "induction", TuyaDpType::Bool),
                 "t12_bool_typing: TO-6 W/B DP38 stays an Enum row and DP103 a Bool row");
}

// Senoro.Win v2 (tuya.ts:5293-5343): alarm_state 16, setup_mode 107, alarm_siren 103, vibration_siren 108, close_signal 104 are
// `e.binary(.., STATE_SET, true, false)` over raw; magnetic_status 111 is State. The numbers (vibration 102, ...) stay Numeric.
void t12_senoro() {
    t12_rows("TS0601", "_TZE284_6teua268", "Senoro.Win v2",
             {{16, "alarm_state", true, false}, {107, "setup_mode", true, false}, {103, "alarm_siren", true, false},
              {108, "vibration_siren", true, false}, {104, "close_signal", true, false}, {111, "magnetic_status", false, false}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_6teua268");
    if (d) check(only_row(*d, 109, "alarm_siren_duration", TuyaDpType::Numeric) && only_row(*d, 106, "vibration_limit", TuyaDpType::Numeric),
                 "t12_bool_typing: Senoro.Win v2 duration and limit DPs stay Numeric rows");
}

// Semicom touch panels (tuya.ts:10653, :10732): state_s1 / state_s2 on DP101 / 102 and state_s1..s6 on DP1..6 are valueConverter.onOff.
void t12_semicom() {
    t12_rows("TS0601", "_TZE200_rgeapp2c", "_TZE200_rgeapp2c", {{101, "state_s1", true, false}, {102, "state_s2", true, false}});
    t12_rows("TS0601", "_TZE204_8eazvzo6", "_TZE204_8eazvzo6",
             {{1, "state_s1", true, false}, {2, "state_s2", true, false}, {3, "state_s3", true, false}, {4, "state_s4", true, false},
              {5, "state_s5", true, false}, {6, "state_s6", true, false}});
    // The two shutters on the same panel keep their enum state rows (coverAction).
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_rgeapp2c");
    if (d) check(only_row(*d, 1, "state_c1", TuyaDpType::Enum) && only_row(*d, 4, "state_c2", TuyaDpType::Enum),
                 "t12_bool_typing: _TZE200_rgeapp2c cover state DPs 1 / 4 stay Enum rows");
}

// Presence switches (tuya.ts:11148, :11246, :30896): state_lN are valueConverter.onOff.
void t12_presence_switches() {
    t12_rows("TS0601", "_TZE28C1000000_jaunkx9g", "_TZE28C1000000_jaunkx9g", {{1, "state_l1", true, false}, {2, "state_l2", true, false}});
    t12_rows("TS0601", "_TZE28C1000000_usmqzgdm", "_TZE28C1000000_usmqzgdm",
             {{1, "state_l1", true, false}, {2, "state_l2", true, false}, {3, "state_l3", true, false}});
    t12_rows("TS0601", "_TZE284_0kihjsys", "_TZE284_0kihjsys",
             {{1, "state_l1", true, false}, {2, "state_l2", true, false}, {3, "state_l3", true, false}, {4, "state_l4", true, false},
              {5, "state_l5", true, false}});
    // The 1-gang sibling already had a Bool `state`; the 28C1 enum DPs (relay_status 14, ...) stay enums.
    const PreparedDefinition* d = resolve("TS0601", "_TZE28C1000000_jaunkx9g");
    if (d) check(only_row(*d, 14, "relay_status", TuyaDpType::Enum) && only_row(*d, 101, "presence_state", TuyaDpType::Enum),
                 "t12_bool_typing: _TZE28C1000000_jaunkx9g DP14 / DP101 stay Enum rows");
}

// TS0601_cover_10 (tuya.ts:11371-11395): DP5 motor_direction = lookup({normal: false, reversed: true}), a boolean datapoint. The table is
// shared with the Moes ZC-LS02 definition (_TZE284_koxaopnk, moes.ts:914-938), whose z2m DP5 row is the same lookup.
void t12_cover_10() {
    RuntimeContext& ctx = test_ctx();
    const struct { const char* manu; const char* who; } fps[] = {
        {"_TZE200_clm4gdw4", "cover_10 _TZE200_clm4gdw4"}, {"_TZE200_2vfxweng", "cover_10 _TZE200_2vfxweng"},
        {"_TZE200_gnw1rril", "cover_10 _TZE200_gnw1rril"}, {"_TZE204_ycke4deo", "cover_10 _TZE204_ycke4deo"},
        {"_TZE284_clm4gdw4", "cover_10 _TZE284_clm4gdw4"}, {"_TZE284_koxaopnk", "ZC-LS02 _TZE284_koxaopnk"}};
    for (const auto& f : fps) {
        const PreparedDefinition* d = resolve("TS0601", f.manu);
        char what[160];
        if (!d) { std::snprintf(what, sizeof what, "t12_bool_typing: %s resolves", f.who); check(false, what); continue; }
        for (std::uint8_t wire : {std::uint8_t(0x01), std::uint8_t(0x04)}) {
            std::snprintf(what, sizeof what, "t12_bool_typing: %s DP5 wire %u 0 -> motor_direction \"normal\"", f.who, unsigned(wire));
            check(s_is(t12_report(*d, 5, wire, 0, ctx), "motor_direction", "normal"), what);
            std::snprintf(what, sizeof what, "t12_bool_typing: %s DP5 wire %u 1 -> motor_direction \"reversed\"", f.who, unsigned(wire));
            check(s_is(t12_report(*d, 5, wire, 1, ctx), "motor_direction", "reversed"), what);
        }
        std::snprintf(what, sizeof what, "t12_bool_typing: %s DP5 is one Bool row `motor_direction`", f.who);
        check(only_row(*d, 5, "motor_direction", TuyaDpType::Bool), what);
        std::snprintf(what, sizeof what, "t12_bool_typing: %s motor_direction \"reversed\" -> DP5 bool 1", f.who);
        bytes_are(encode(*d, "motor_direction", str("reversed"), ctx), tuya_frame({5, 0x01, 0, 1, 1}), what);
        std::snprintf(what, sizeof what, "t12_bool_typing: %s motor_direction \"normal\" -> DP5 bool 0", f.who);
        bytes_are(encode(*d, "motor_direction", str("normal"), ctx), tuya_frame({5, 0x01, 0, 1, 0}), what);
        const Expose* x = find_expose(*d, "motor_direction");
        std::snprintf(what, sizeof what, "t12_bool_typing: %s `motor_direction` stays a settable Enum (normal / reversed)", f.who);
        check(x && x->type == ExposeType::Enum && x->access == Access::StateSet && x->enum_count == 2, what);
        // The three rows the table had are still there (state enum, both positions), the DP5 row makes four.
        std::snprintf(what, sizeof what, "t12_bool_typing: %s keeps DP1 state (Enum) and DP2 / DP3 position (Numeric)", f.who);
        check(only_row(*d, 1, "state", TuyaDpType::Enum) && only_row(*d, 2, "position", TuyaDpType::Numeric) &&
              only_row(*d, 3, "position", TuyaDpType::Numeric), what);
    }
}

// TV02-Zigbee (tuya.ts:11935-12060, lib/tuya.ts:2863-2886 TV02SystemMode): DP107 is a boolean; from: v === false ? {system_mode: "heat",
// heating_stop: "OFF"} : {system_mode: "off", heating_stop: "ON"}. Writes: system_mode "off" / heating_stop "ON" -> DP107 bool true.
void t12_tv02() {
    RuntimeContext& ctx = test_ctx();
    static const char* const fps[] = {"_TZE200_sur6q7ko", "_TZE200_hue3yfsn", "_TZE200_e9ba97vf", "_TZE200_lnbfnyxd", "_TZE200_fsow0qsk",
                                      "_TZE200_lllliz3p", "_TZE200_7yoranx2", "_TZE200_kds0pmmv", "_TZE200_py4cm3he", "_TZE200_wsbfwodu",
                                      "_TZE200_x9axofse", "_TZE200_lhzapfg9", "_TZE200_k1tumq4t"};
    for (const char* manu : fps) {
        const PreparedDefinition* d = resolve("TS0601", manu);
        char what[160];
        if (!d) { std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s resolves", manu); check(false, what); continue; }
        for (std::uint8_t wire : {std::uint8_t(0x01), std::uint8_t(0x04)}) {
            DispatchResult r = t12_report(*d, 107, wire, 0, ctx);
            std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s DP107 wire %u 0 -> system_mode \"heat\", heating_stop false", manu, unsigned(wire));
            check(s_is(r, "system_mode", "heat") && b_is(r, "heating_stop", false), what);
            r = t12_report(*d, 107, wire, 1, ctx);
            std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s DP107 wire %u 1 -> system_mode \"off\", heating_stop true", manu, unsigned(wire));
            check(s_is(r, "system_mode", "off") && b_is(r, "heating_stop", true), what);
        }
        // Two rows on the datapoint (z2m has two keys on DP107), each key once, both Bool; no Enum row left.
        const DpCount sm = dp_count(*d, 107, "system_mode", TuyaDpType::Bool), hs = dp_count(*d, 107, "heating_stop", TuyaDpType::Bool);
        std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s DP107 is exactly one Bool `system_mode` row and one Bool `heating_stop` row", manu);
        check(sm.on_dp == 2 && sm.with_key == 1 && sm.typed == 1 && hs.with_key == 1 && hs.typed == 1, what);
        std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s system_mode \"off\" -> DP107 bool 1", manu);
        bytes_are(encode(*d, "system_mode", str("off"), ctx), tuya_frame({107, 0x01, 0, 1, 1}), what);
        std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s heating_stop true -> DP107 bool 1", manu);
        bytes_are(encode(*d, "heating_stop", bval(true), ctx), tuya_frame({107, 0x01, 0, 1, 1}), what);
        std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s heating_stop \"ON\" -> DP107 bool 1", manu);
        bytes_are(encode(*d, "heating_stop", str("ON"), ctx), tuya_frame({107, 0x01, 0, 1, 1}), what);
        const Expose* hs_x = find_expose(*d, "heating_stop");
        std::snprintf(what, sizeof what, "t12_bool_typing: TV02 %s `heating_stop` is a settable Binary", manu);
        check(hs_x && hs_x->type == ExposeType::Binary && hs_x->access == Access::StateSet, what);
    }
}

// TRV603-WZ (tuya.ts:13299-13360): DP14 window_detection = raw behind e.window_detection_bool(); DP15 window_open stays as it was.
void t12_trv603() {
    t12_rows("TS0601", "_TZE284_ymldrmzx", "TRV603-WZ", {{14, "window_detection", true, false}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_ymldrmzx");
    if (d) check(only_row(*d, 15, "window_open", TuyaDpType::Bool), "t12_bool_typing: TRV603-WZ DP15 window_open is untouched (a Bool row)");
}

// S8 (tuya.ts:17615-17750): DP112 battery_low = trueFalse0 (wire 0 -> true). Before: an Enum row with an enum-to-bool table; a Bool or VALUE
// report was dropped. DP107 / 109 / 111 / 114 are enum lookups in z2m and stay enum rows.
void t12_s8() {
    t12_rows("TS0601", "_TZE200_j7sgd8po", "S8", {{112, "battery_low", false, true}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_j7sgd8po");
    if (d) check(only_row(*d, 107, "vacation", TuyaDpType::Enum) && only_row(*d, 109, "alarm_switch", TuyaDpType::Enum) &&
                 only_row(*d, 111, "keysound", TuyaDpType::Enum) && only_row(*d, 114, "handlesound", TuyaDpType::Enum),
                 "t12_bool_typing: S8 DP107 / 109 / 111 / 114 stay Enum rows (z2m lookup of tuya.enum)");
}

// M9-zigbee-SL (tuya.ts:20681, DP105) and M9-zigbee-SL-2 (:20762, DP101): presence = raw behind e.presence() (Binary, State).
void t12_m9() {
    t12_rows("TS0601", "_TZE200_nvodulvi", "M9-zigbee-SL _TZE200_nvodulvi", {{105, "presence", false, false}});
    t12_rows("TS0601", "_TZE284_nvodulvi", "M9-zigbee-SL _TZE284_nvodulvi", {{105, "presence", false, false}});
    t12_rows("TS0601", "_TZE284_yrwmnya3", "M9-zigbee-SL-2", {{101, "presence", false, false}});
}

// XZ-AKT101 (tuya.ts:26354): DP1 air_switch = raw behind e.binary("air_switch", STATE_SET, true, false).
void t12_xz_akt101() {
    t12_rows("TS0601", "_TZE200_1drr8tab", "XZ-AKT101", {{1, "air_switch", true, false}});
}

// RM28-LE (tuya.ts:28659-28720): DP12 motor_fault = `v !== 0` behind a Binary State expose, so a fault code of 3 is a fault.
void t12_rm28() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_fodv6bkr");
    if (!d) { check(false, "t12_bool_typing: RM28-LE (_TZE200_fodv6bkr) resolves"); return; }
    t12_row(*d, "RM28-LE", {12, "motor_fault", false, false});
    check(b_is(tuya_report(*d, 12, 0x02, {0, 0, 0, 3}, ctx), "motor_fault", true), "t12_bool_typing: RM28-LE DP12 value 3 -> motor_fault true (v !== 0)");
    check(b_is(tuya_report(*d, 12, 0x04, {3}, ctx), "motor_fault", true), "t12_bool_typing: RM28-LE DP12 enum 3 -> motor_fault true");
    check(b_is(tuya_report(*d, 12, 0x02, {0, 0, 0, 0}, ctx), "motor_fault", false), "t12_bool_typing: RM28-LE DP12 value 0 -> motor_fault false");
    check(only_row(*d, 6, "auto_power", TuyaDpType::Bool), "t12_bool_typing: RM28-LE DP6 auto_power stays one Bool row");
}

// PIMS3028 (tuya.ts:29039-29098): auto_power 6, switch 103 are STATE_SET binaries, fault 12 a State binary, all raw.
void t12_pims3028() {
    t12_rows("TS0601", "_TZE200_eqpaxqdv", "PIMS3028", {{6, "auto_power", true, false}, {12, "fault", false, false}, {103, "switch", true, false}});
}

// GSKS-ZB (tuya.ts:29511): DP4 tamper = raw behind e.tamper() (Binary, State); DP1 smoke (trueFalse0) was already a Bool row.
void t12_gsks_zb() {
    t12_rows("TS0601", "_TZE200_qcasmfan", "GSKS-ZB", {{4, "tamper", false, false}, {1, "smoke", false, true}});
}

// HD-T1000 (tuya.ts:30761-30803): window_detection 8, frost_protection 10, child_lock 40 are STATE_SET binaries over raw. DP1 system_mode
// (a lookup word pair) is not part of this task.
void t12_hd_t1000() {
    t12_rows("TS0601", "_TZE200_spyvfeti", "HD-T1000", {{8, "window_detection", true, false}, {10, "frost_protection", true, false}, {40, "child_lock", true, false}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_spyvfeti");
    if (d) check(only_row(*d, 24, "local_temperature", TuyaDpType::Numeric) && only_row(*d, 16, "current_heating_setpoint", TuyaDpType::Numeric),
                 "t12_bool_typing: HD-T1000 temperature DPs stay Numeric rows");
}

void t12_bool_typing() {
    t12_nova_digital();
    t12_senoro();
    t12_semicom();
    t12_presence_switches();
    t12_cover_10();
    t12_tv02();
    t12_trv603();
    t12_s8();
    t12_m9();
    t12_xz_akt101();
    t12_rm28();
    t12_pims3028();
    t12_gsks_zb();
    t12_hd_t1000();
}

// ── Task 13: DP dimmer brightness scaled 0..1000 -> 0..254 ───────────
std::int64_t t13_round(double x) { return static_cast<std::int64_t>(std::floor(x + 0.5)); }   // Math.round
// z2m scale(0, 254, 0, dev_max): from = (raw * 254) / dev_max, to = (v * dev_max) / 254, each rounded (mapNumberRange).
std::int64_t t13_from(std::int64_t raw, int dev_max) { return t13_round(static_cast<double>(raw) * 254.0 / dev_max); }
std::int64_t t13_to(std::int64_t v, int dev_max) { return t13_round(static_cast<double>(v) * dev_max / 254.0); }
Bytes t13_be4(std::int64_t n) {
    return {static_cast<std::uint8_t>(n >> 24), static_cast<std::uint8_t>(n >> 16), static_cast<std::uint8_t>(n >> 8), static_cast<std::uint8_t>(n)};
}
DispatchResult t13_value(const PreparedDefinition& d, std::uint8_t dp, std::int64_t n, RuntimeContext& ctx) {
    return tuya_report(d, dp, 0x02, t13_be4(n), ctx);
}
// The setData frame of one value datapoint (type 0x02, 4 bytes, big endian).
Bytes t13_value_frame(std::uint8_t dp, std::int64_t n) {
    Bytes f = tuya_frame({dp, 0x02, 0x00, 0x04});
    const Bytes v = t13_be4(n);
    f.insert(f.end(), v.begin(), v.end());
    return f;
}

// One scaled row: the device's 0 / quarter / half / three-quarter / full value (the quarters are Math.round halves: 63.5 -> 64, 190.5 -> 191) decodes to
// 0 / 64 / 127 / 191 / 254, and 254 / 127 / 0 / 1 / 100 / 255 write back what z2m sends.
void t13_scaled(const PreparedDefinition& d, const char* who, std::uint8_t dp, const char* key, int dev_max) {
    RuntimeContext& ctx = test_ctx();
    char what[220];
    struct P { std::int64_t raw, want; };
    const P ps[] = {{0, 0}, {dev_max / 4, 64}, {dev_max / 2, 127}, {dev_max * 3 / 4, 191}, {dev_max, 254}};
    for (const P& p : ps) {
        std::snprintf(what, sizeof what, "t13_brightness_scale: %s DP%u %lld -> %s %lld (z2m scale 0..254 / 0..%d)", who, unsigned(dp),
                      static_cast<long long>(p.raw), key, static_cast<long long>(p.want), dev_max);
        check(i_of(t13_value(d, dp, p.raw, ctx), key, p.want), what);
    }
    const P ws[] = {{254, dev_max}, {127, dev_max / 2}, {0, 0}, {1, t13_to(1, dev_max)}, {100, t13_to(100, dev_max)}, {255, t13_to(255, dev_max)}};
    for (const P& w : ws) {
        std::snprintf(what, sizeof what, "t13_brightness_scale: %s %s %lld -> DP%u value %lld", who, key, static_cast<long long>(w.raw), unsigned(dp),
                      static_cast<long long>(w.want));
        bytes_are(encode(d, key, ival(w.raw), ctx), t13_value_frame(dp, w.want), what);
    }
}

// Every device value 0..dev_max and every brightness 0..254 against z2m's formula.
void t13_sweep(const PreparedDefinition& d, const char* who, std::uint8_t dp, const char* key, int dev_max) {
    RuntimeContext& ctx = test_ctx();
    int bad_dec = 0, bad_enc = 0;
    std::int64_t first_dec = -1, first_enc = -1;
    for (std::int64_t raw = 0; raw <= dev_max; ++raw)
        if (!i_of(t13_value(d, dp, raw, ctx), key, t13_from(raw, dev_max))) { if (!bad_dec++) first_dec = raw; }
    for (std::int64_t v = 0; v <= 254; ++v) {
        const Enc e = encode(d, key, ival(v), ctx);
        if (!e.ok || e.frame != t13_value_frame(dp, t13_to(v, dev_max))) { if (!bad_enc++) first_enc = v; }
    }
    char what[200];
    std::snprintf(what, sizeof what, "t13_brightness_scale: %s DP%u decode sweep 0..%d (%d wrong, first at %lld)", who, unsigned(dp), dev_max, bad_dec,
                  static_cast<long long>(first_dec));
    check(bad_dec == 0, what);
    std::snprintf(what, sizeof what, "t13_brightness_scale: %s %s encode sweep 0..254 (%d wrong, first at %lld)", who, key, bad_enc,
                  static_cast<long long>(first_enc));
    check(bad_enc == 0, what);
}

struct T13Row { std::uint8_t dp; const char* key; };
void t13_rows(const char* model_id, const char* manufacturer, const char* who, std::initializer_list<T13Row> rows, int dev_max = 1000) {
    const PreparedDefinition* d = resolve(model_id, manufacturer);
    if (!d) {
        char what[160];
        std::snprintf(what, sizeof what, "t13_brightness_scale: %s / %s (%s) resolves", model_id, manufacturer, who);
        check(false, what);
        return;
    }
    for (const T13Row& r : rows) t13_scaled(*d, manufacturer, r.dp, r.key, dev_max);
}

// The single-channel dimmers: DP2 brightness, DP3 min_brightness, DP5 max_brightness.
void t13_dimmer_1_gang_1() {
    // The 29 fingerprints of tuya.ts:6750-6769 that have a ZHAC definition (`_TZE28C1000000_68utemio` rides on the _TZE284_68utemio twin rule).
    const char* const names[] = {"_TZE200_0hb4rdnp", "_TZE200_0nauxa0p", "_TZE200_1agwnems", "_TZE200_3p5ydos3", "_TZE200_4mh6tyyo", "_TZE200_579lguh2",
                                 "_TZE200_9cxuhakf", "_TZE200_9i9dt8is", "_TZE200_a0syesf5", "_TZE200_ctq0k47x", "_TZE200_dfxkcots", "_TZE200_ebwgzdqq",
                                 "_TZE200_gne0e6mk", "_TZE200_ip2akl4w", "_TZE200_itp8dt7f", "_TZE200_la2c2uo9", "_TZE200_ojzhk75b", "_TZE200_swaamsoy",
                                 "_TZE200_vucankjx", "_TZE200_w4cryh2i", "_TZE200_ykgar0ow", "_TZE204_68utemio", "_TZE204_9qhuzgo0", "_TZE204_hlx9tnzb",
                                 "_TZE204_n9ctkb6j", "_TZE204_vevc4c6g", "_TZE284_68utemio", "_TZE284_m1cvyneb", "_TZE284_xc7dve2g", "_TZE28C1000000_68utemio"};
    for (const char* n : names)
        t13_rows("TS0601", n, "TS0601_dimmer_1_gang_1", {{2, "brightness"}, {3, "min_brightness"}, {5, "max_brightness"}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_ip2akl4w");
    if (d) {
        t13_sweep(*d, "TS0601_dimmer_1_gang_1", 2, "brightness", 1000);
        // The task's own examples: DP2 1000 -> 254, 500 -> 127; brightness 254 -> 1000, 127 -> 500.
        RuntimeContext& ctx = test_ctx();
        check(i_of(t13_value(*d, 2, 1000, ctx), "brightness", 254) && i_of(t13_value(*d, 2, 500, ctx), "brightness", 127),
              "t13_brightness_scale: dimmer_1_gang_1 DP2 1000 -> 254, 500 -> 127");
        bytes_are(encode(*d, "brightness", ival(254), ctx), t13_value_frame(2, 1000), "t13_brightness_scale: dimmer_1_gang_1 brightness 254 -> DP2 1000");
        bytes_are(encode(*d, "brightness", ival(127), ctx), t13_value_frame(2, 500), "t13_brightness_scale: dimmer_1_gang_1 brightness 127 -> DP2 500");
    }
}

// TS0601_dimmer_1_gang_3 (_TZE200_qzaing2g): DP142 brightness; the min / max DPs are commented out in z2m (tuya.ts:6894-6895) and stay unmapped.
void t13_dimmer_1_gang_3() {
    t13_rows("TS0601", "_TZE200_qzaing2g", "TS0601_dimmer_1_gang_3", {{142, "brightness"}});
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_qzaing2g");
    if (d) check(dp_count(*d, 143, "min_brightness", TuyaDpType::Numeric).on_dp == 0 && dp_count(*d, 144, "max_brightness", TuyaDpType::Numeric).on_dp == 0,
                 "t13_brightness_scale: dimmer_1_gang_3 has no DP143 / DP144 row (z2m has them commented out)");
}

// TS0601_dimmer_2 (tuya.ts:6901-6969; _TZE200_fjjbhx9d, _TZE200_gwkapsoq, _TZE204_zenj4lxv): dpLight on DP1/2/3/5 and DP7/8/9/11 with scale [0, 254, 0, 1000],
// countdown_l1 / _l2 on DP6 / DP12, power_on_behavior DP14 and backlight_mode DP21 as enums. The table had two rows, both `countdown`.
void t13_dimmer_2() {
    for (const char* n : {"_TZE200_fjjbhx9d", "_TZE200_gwkapsoq", "_TZE204_zenj4lxv"}) {
        t13_rows("TS0601", n, "TS0601_dimmer_2",
                 {{2, "brightness_l1"}, {3, "min_brightness_l1"}, {5, "max_brightness_l1"}, {8, "brightness_l2"}, {9, "min_brightness_l2"}, {11, "max_brightness_l2"}});
        const PreparedDefinition* d = resolve("TS0601", n);
        if (!d) continue;
        RuntimeContext& ctx = test_ctx();
        char what[160];
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s DP1 / DP7 bool -> state_l1 / state_l2", n);
        check(b_is(tuya_report(*d, 1, 0x01, {1}, ctx), "state_l1", true) && b_is(tuya_report(*d, 7, 0x01, {0}, ctx), "state_l2", false), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s state_l2 true -> DP7 bool 1", n);
        bytes_are(encode(*d, "state_l2", bval(true), ctx), tuya_frame({7, 0x01, 0, 1, 1}), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s DP6 / DP12 -> countdown_l1 / countdown_l2 (one key each)", n);
        check(i_of(t13_value(*d, 6, 300, ctx), "countdown_l1", 300) && !has(t13_value(*d, 6, 300, ctx), "countdown") &&
              i_of(t13_value(*d, 12, 45, ctx), "countdown_l2", 45) && !has(t13_value(*d, 12, 45, ctx), "countdown"), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s countdown_l2 120 -> DP12 value 120", n);
        bytes_are(encode(*d, "countdown_l2", ival(120), ctx), t13_value_frame(12, 120), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s DP14 enum 2 -> power_on_behavior previous, DP21 enum 1 -> backlight_mode normal", n);
        check(s_is(tuya_report(*d, 14, 0x04, {2}, ctx), "power_on_behavior", "previous") &&
              s_is(tuya_report(*d, 21, 0x04, {1}, ctx), "backlight_mode", "normal"), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s power_on_behavior previous -> DP14 enum 2", n);
        bytes_are(encode(*d, "power_on_behavior", str("previous"), ctx), tuya_frame({14, 0x04, 0, 1, 2}), what);
        std::snprintf(what, sizeof what, "t13_brightness_scale: dimmer_2 %s backlight_mode inverted -> DP21 enum 2", n);
        bytes_are(encode(*d, "backlight_mode", str("inverted"), ctx), tuya_frame({21, 0x04, 0, 1, 2}), what);
    }
}

// TS0601_dimmer_3 (tuya.ts:7001-7019): three channels, DP2/3/5, DP8/9/11, DP16/17/19.
void t13_dimmer_3() {
    for (const char* n : {"_TZE200_vm1gyrso", "_TZE204_1v1dxkck", "_TZE204_znvwzxkq", "_TZE284_znvwzxkq", "_TZE200_vizxbhco"})
        t13_rows("TS0601", n, "TS0601_dimmer_3",
                 {{2, "brightness_l1"}, {3, "min_brightness_l1"}, {5, "max_brightness_l1"}, {8, "brightness_l2"}, {9, "min_brightness_l2"},
                  {11, "max_brightness_l2"}, {16, "brightness_l3"}, {17, "min_brightness_l3"}, {19, "max_brightness_l3"}});
}

// TS0601_dimmer_4 (tuya.ts:7052-7077): two channels; TS0601_dimmer_5 (:7114-7126): one channel; TS0601_dimmer_knob (:7164-7165): DP2 / DP3 only.
void t13_dimmer_4_5_knob() {
    for (const char* n : {"_TZE200_bxoo2swd", "_TZE204_bxoo2swd", "_TZE200_tsxpl0d0"})
        t13_rows("TS0601", n, "TS0601_dimmer_4",
                 {{2, "brightness_l1"}, {3, "min_brightness_l1"}, {5, "max_brightness_l1"}, {8, "brightness_l2"}, {9, "min_brightness_l2"}, {11, "max_brightness_l2"}});
    for (const char* n : {"_TZE204_dcnsggvz", "_TZE200_dcnsggv", "_TZE200_dcnsggvz"})
        t13_rows("TS0601", n, "TS0601_dimmer_5", {{2, "brightness"}, {3, "min_brightness"}, {5, "max_brightness"}});
    t13_rows("TS0601", "_TZE200_p0gzbqct", "TS0601_dimmer_knob", {{2, "brightness"}, {3, "min_brightness"}});
}

// EKAC-T3096Z (tuya.ts:18036-18050; TS110E / _TZE200_ubgdwsnr): DP2 / DP8. TS0601_light (:20894-20904): DP3, five fingerprints.
void t13_ekac_light() {
    t13_rows("TS110E", "_TZE200_ubgdwsnr", "EKAC-T3096Z", {{2, "brightness_l1"}, {8, "brightness_l2"}});
    for (const char* n : {"_TZE200_86nbew0j", "_TZE200_io0zdqh1", "_TZE200_drs6j6m5", "_TZE200_ywe90lt0", "_TZE200_qyss8gjy"})
        t13_rows("TS0601", n, "TS0601_light", {{3, "brightness"}});
}

// MS032Z (tuya.ts:32260): DP127 brightness = scale(0, 254, 0, 100), the device works in percent.
void t13_ms032z() {
    t13_rows("TS0601", "_TZE284_rovbuqdo", "MS032Z", {{127, "brightness"}}, 100);
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_rovbuqdo");
    if (!d) return;
    t13_sweep(*d, "MS032Z", 127, "brightness", 100);
    RuntimeContext& ctx = test_ctx();
    check(i_of(t13_value(*d, 127, 50, ctx), "brightness", 127) && i_of(t13_value(*d, 127, 100, ctx), "brightness", 254),
          "t13_brightness_scale: MS032Z DP127 50 -> 127, 100 -> 254");
    bytes_are(encode(*d, "brightness", ival(254), ctx), t13_value_frame(127, 100), "t13_brightness_scale: MS032Z brightness 254 -> DP127 100");
    // The other MS032Z value datapoints are not scaled.
    check(i_of(t13_value(*d, 126, 77, ctx), "speed", 77) && i_of(t13_value(*d, 134, 12, ctx), "light_off_delay", 12),
          "t13_brightness_scale: MS032Z speed / light_off_delay stay raw");
}

// TS0601_fan_5_levels_and_light_5_levels (tuya.ts:18489-18509): DP105 `brightness` is a five-step table on a value datapoint.
void t13_fan_light() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_ikul00sx");
    if (!d) { check(false, "t13_brightness_scale: TS0601 / _TZE284_ikul00sx resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    char what[160];
    struct P { std::int64_t in, want; };
    // from: <= 300 -> 51, <= 410 -> 102, <= 520 -> 153, <= 650 -> 203, else 254.
    for (const P& p : {P{0, 51}, P{300, 51}, P{301, 102}, P{410, 102}, P{411, 153}, P{520, 153}, P{521, 203}, P{650, 203}, P{651, 254}, P{1000, 254}, P{1200, 254}}) {
        std::snprintf(what, sizeof what, "t13_brightness_scale: fan_5_levels_and_light_5_levels DP105 %lld -> brightness %lld", static_cast<long long>(p.in),
                      static_cast<long long>(p.want));
        check(i_of(t13_value(*d, 105, p.in, ctx), "brightness", p.want), what);
    }
    // to: <= 25 -> 300, <= 76 -> 410, <= 127 -> 520, <= 178 -> 650, else 1000.
    for (const P& p : {P{-5, 300}, P{0, 300}, P{25, 300}, P{26, 410}, P{76, 410}, P{77, 520}, P{127, 520}, P{128, 650}, P{178, 650}, P{179, 1000}, P{254, 1000}}) {
        std::snprintf(what, sizeof what, "t13_brightness_scale: fan_5_levels_and_light_5_levels brightness %lld -> DP105 value %lld", static_cast<long long>(p.in),
                      static_cast<long long>(p.want));
        bytes_are(encode(*d, "brightness", ival(p.in), ctx), t13_value_frame(105, p.want), what);
    }
    bytes_are(encode(*d, "brightness", real(25.5f), ctx), t13_value_frame(105, 410), "t13_brightness_scale: fan_5_levels_and_light_5_levels brightness 25.5 -> DP105 410");
    check(only_row(*d, 105, "brightness", TuyaDpType::Numeric), "t13_brightness_scale: fan_5_levels_and_light_5_levels DP105 is one Numeric row");
}

// Review Focus 3: what was scaled already is not scaled twice, and what z2m keeps raw stays raw.
void t13_untouched() {
    RuntimeContext& ctx = test_ctx();
    // Already on dp::scale_0_254: Mercator SISWD11-ZB DP2 (mercator.ts:209), Lonsonho VM-Zigbee-S02-0-10V (TS0603 / _TZE600_wxq8dpha, lonsonho.ts:352-361).
    t13_rows("TS0601", "_TZE200_jowqowye", "SISWD11-ZB", {{2, "brightness"}});
    t13_rows("TS0603", "_TZE600_wxq8dpha", "VM-Zigbee-S02-0-10V",
             {{2, "brightness_l1"}, {3, "min_brightness_l1"}, {5, "max_brightness_l1"}, {8, "brightness_l2"}, {9, "min_brightness_l2"}, {11, "max_brightness_l2"}});
    // On a float divisor of their own (1000 / 254): MG-DIM02Z DP142, Moes SFD02-Z (two names), QA QADZ1LR, Zemismart ZMD-208-2: 1000 -> 254, not 64.5.
    struct F { const char* model_id; const char* manu; std::uint8_t dp; const char* key; };
    for (const F& f : {F{"TS0601", "_TZE284_da26abzz", 142, "brightness"}, F{"TS0601", "_TZE284_t88bjhfu", 2, "brightness"},
                       F{"TS0601", "_TZE284_z98viqa6", 2, "brightness"}, F{"TS0601", "_TZE28C1000000_brx4eku5", 2, "brightness"},
                       F{"TS0601", "_TZE28C1000000_gheewd2t", 2, "brightness_l1"}}) {
        const PreparedDefinition* d = resolve(f.model_id, f.manu);
        char what[160];
        std::snprintf(what, sizeof what, "t13_brightness_scale: %s DP%u 1000 -> %s 254 (already scaled, not twice)", f.manu, unsigned(f.dp), f.key);
        check(d && approx(f_of(t13_value(*d, f.dp, 1000, ctx), f.key), 254.0, 0.6), what);
    }
    // z2m valueConverter.raw: Moes ZS-D1 / ZS-D2 / ZS-D3 keep the device's 10..1000 (moes.ts:595-760).
    struct R { const char* manu; const char* key; };
    for (const R& r : {R{"_TZE284_a1ovdobn", "brightness_1"}, R{"_TZE200_rlqamjhp", "brightness_2"}, R{"_TZE284_vizxbhco", "brightness_1"}}) {
        const PreparedDefinition* d = resolve("TS0601", r.manu);
        char what[160];
        std::snprintf(what, sizeof what, "t13_brightness_scale: Moes %s DP2/8 1000 -> %s 1000 (z2m keeps the raw value)", r.manu, r.key);
        check(d && i_of(t13_value(*d, std::strcmp(r.key, "brightness_2") == 0 ? 8 : 2, 1000, ctx), r.key, 1000), what);
    }
}

void t13_brightness_scale() {
    t13_dimmer_1_gang_1();
    t13_dimmer_1_gang_3();
    t13_dimmer_2();
    t13_dimmer_3();
    t13_dimmer_4_5_knob();
    t13_ekac_light();
    t13_ms032z();
    t13_fan_light();
    t13_untouched();
}

}  // namespace

// ── Task 14: derived cover state ────────────────────────────────────
// One datapoint row: `derived` = z2m maps it through coverPosition / coverPositionInverted (position + state), else it is
// valueConverter.raw (position only). `inv` = coverPositionInverted.
struct T14Row { std::uint8_t dp; const char* key; bool inv; bool derived; bool skip_write = false; };

Bytes t14_value(std::int64_t v) {
    return {static_cast<std::uint8_t>((v >> 24) & 0xFF), static_cast<std::uint8_t>((v >> 16) & 0xFF),
            static_cast<std::uint8_t>((v >> 8) & 0xFF), static_cast<std::uint8_t>(v & 0xFF)};
}

void t14_one(const char* id, const char* mfr, const char* who, std::initializer_list<T14Row> rows) {
    char what[200];
    const PreparedDefinition* d = resolve(id, mfr);
    if (!d) { std::snprintf(what, sizeof what, "t14_cover_state: %s %s / %s resolves", who, id, mfr); check(false, what); return; }
    RuntimeContext& ctx = test_ctx();
    struct P { std::int64_t raw, pos; const char* state; };
    const P plain[] = {{0, 0, "CLOSE"}, {40, 40, "OPEN"}, {100, 100, "OPEN"}};
    const P inverted[] = {{100, 0, "CLOSE"}, {30, 70, "OPEN"}, {0, 100, "OPEN"}};
    std::size_t idx = 0;
    for (const T14Row& r : rows) {
        for (const P& p : r.inv ? inverted : plain) {
            const DispatchResult res = tuya_report(*d, r.dp, 0x02, t14_value(p.raw), ctx);
            if (r.derived) {
                std::snprintf(what, sizeof what, "t14_cover_state: %s %s DP%u %lld -> %s %lld + state %s", who, mfr, r.dp,
                              static_cast<long long>(p.raw), r.key, static_cast<long long>(p.pos), p.state);
                check(i_of(res, r.key, p.pos) && s_is(res, "state", p.state), what);
            } else {
                std::snprintf(what, sizeof what, "t14_cover_state: %s %s DP%u %lld -> %s %lld, no state (z2m raw)", who, mfr, r.dp,
                              static_cast<long long>(p.raw), r.key, static_cast<long long>(p.raw));
                check(i_of(res, r.key, p.raw) && !has(res, "state"), what);
                break;   // the plain probe table is enough for a raw row
            }
        }
        // The write goes to the first row of a key (z2m picks the first matching datapoint): plain, or 100 - v.
        bool first = true;
        std::size_t j = 0;
        for (const T14Row& q : rows) { if (j++ < idx && std::strcmp(q.key, r.key) == 0) first = false; }
        if (first && r.derived && !r.skip_write) {
            std::snprintf(what, sizeof what, "t14_cover_state: %s %s %s 70 -> DP%u %d", who, mfr, r.key, r.dp, r.inv ? 30 : 70);
            bytes_are(encode(*d, r.key, ival(70), ctx),
                      tuya_frame({r.dp, 0x02, 0, 4, 0, 0, 0, static_cast<std::uint8_t>(r.inv ? 30 : 70)}), what);
        }
        ++idx;
    }
}

void t14_cover(const char* who, const char* id, std::initializer_list<const char*> mfrs, std::initializer_list<T14Row> rows) {
    for (const char* m : mfrs) t14_one(id, m, who, rows);
}

// Models that decode `state` from a plain position (coverPosition).
void t14_plain_covers() {
    t14_cover("ZSM-01", "TS0601", {"_TZE284_zofmmt9s"}, {{9, "position", false, true}, {8, "position", false, true}});
    t14_cover("TS130F_xbexmf8h", "TS130F", {"_TZE20C_xbexmf8h"}, {{2, "position", false, true}});
    t14_cover("TS0301_cover_1", "TS0301", {"_TZE210_m6lwazh9"}, {{2, "position", false, true}, {3, "position", false, true}});
    // z2m lists DP9 (set) before DP8 (report); the def lists DP8 first, so the write is not pinned here (Task 59 reorders it).
    t14_cover("TS0301_cover_2", "TS0301", {"_TZE210_xgzzuerd"}, {{9, "position", false, true, true}, {8, "position", false, true, true}});
    t14_cover("WSER40", "TS0601", {"_TZE200_pk0sfzvr"}, {{102, "position", false, true}, {103, "position", false, true}});
    t14_cover("TS0601_cover_7", "TS0601", {"_TZE200_zvo63cmo"}, {{2, "position", false, true}, {3, "position", false, false}});
    t14_cover("_TZE200_rgeapp2c", "TS0601", {"_TZE200_rgeapp2c"}, {{2, "position_c1", false, true}, {5, "position_c2", false, true}});
    t14_cover("_TZE204_7lb6j8wg", "TS0601", {"_TZE204_7lb6j8wg"},
              {{2, "position_c1", false, true}, {5, "position_c2", false, true}, {102, "position_c3", false, true}});
    t14_cover("YY-LT500", "TS0601", {"_TZE200_a8z0g46u", "_TZE204_a8z0g46u"}, {{7, "position", false, true}, {8, "position", false, true}});
    t14_cover("TS0601_cover_9", "TS0601", {"_TZE200_p2qzzazi"}, {{2, "position", false, true}, {3, "position", false, false}});
    t14_cover("TS0601_cover_10", "TS0601", {"_TZE200_clm4gdw4", "_TZE200_2vfxweng", "_TZE200_gnw1rril", "_TZE204_ycke4deo", "_TZE284_clm4gdw4"},
              {{2, "position", false, true}, {3, "position", false, false}});
    t14_cover("BX82-TYZ1", "TS0601", {"_TZE204_2rvvqjoa"}, {{2, "position", false, true}, {3, "position", false, false}});
    // _TZE200_68nvbio9 / _TZE200_cf1sl3tj are on-off stubs (Task 41 repoints them to this definition): not touched here.
    t14_cover("TS0601_cover_3", "TS0601",
              {"_TZE200_pw7mji0l", "_TZE200_nw1r9hp6", "_TZE200_9p5xmj5r", "_TZE200_eevqq1uv",
               "_TZE204_ejh6owwz", "_TZE200_ba69l9ol", "_TZE200_68nvbi09", "_TZE200_vexa5o82", "_TZE200_sfqyhvpv", "_TZE284_n73badib"},
              {{2, "position", false, true}});
    t14_cover("TS0601_cover_5", "TS0601",
              {"_TZE200_p6vz3wzt", "_TZE204_p6vz3wzt", "_TZE284_b7kbnl6q", "_TZE284_uqfph8ah", "_TZE284_waa352qv", "_TZE284_pxwixtky"},
              {{2, "position", false, true}});
    t14_cover("TS0601_cover_with_1_switch", "TS0601", {"_TZE200_jhkttplm"}, {{2, "position", false, true}});
    t14_cover("TS0601_cover_with_2_switch", "TS0601", {"_TZE200_5nldle7w"}, {{2, "position", false, true}});
    t14_cover("_TZE204_q9xty0ad", "TS0601", {"_TZE204_q9xty0ad", "_TZE284_q9xty0ad"}, {{9, "position", false, true}, {8, "position", false, true}});
    t14_cover("TS0601_cover_12", "TS0601", {"_TZE200_mlglxwp3", "_TZE204_tgl8i2np", "_TZE284_a0hirjnh"},
              {{2, "position", false, true}, {3, "position", false, true}});
    t14_cover("TS0601_cover_15", "TS0601", {"_TZE200_bjzrowv2", "_TZE204_bjzrowv2", "_TZE284_bjzrowv2"},
              {{2, "position", false, true}, {3, "position", false, true}});
    t14_cover("RM28-LE", "TS0601", {"_TZE200_fodv6bkr"}, {{2, "position", false, true}, {3, "position", false, true}});
    t14_cover("TS0601_cover_switch_2", "TS0601", {"_TZE204_trwaxi57"}, {{2, "position", false, true}});
    // Done before this task (EPJ-ZB DP104 on dp::cover_position): stays.
    // (z2m sends EPJ-ZB with tuyaSendCommand "sendData", a different frame header: the write is not pinned here.)
    t14_cover("EPJ-ZB", "TS0601", {"_TZ3210_emqmwtym"}, {{104, "position", false, true, true}});
}

// Models that decode `state` from an inverted position (coverPositionInverted): raw 100 = closed.
void t14_inverted_covers() {
    t14_cover("TS0601_cover_6", "TS0601", {"_TZE200_cpbo62rn", "_TZE200_libht6ua", "_TZE284_libht6ua"},
              {{2, "position", true, true}, {3, "position", true, true}});
    t14_cover("TS0601_cover_8", "TS0601", {"_TZE204_r0jdjrvi", "_TZE200_g5xqosu7", "_TZE204_g5xqosu7", "_TZE200_9vpe3fl1", "_TZE28C1000000_alh14edn"},
              {{2, "position", true, true}, {3, "position", true, true}});
    t14_cover("ZM25TQ", "TS0601", {"_TZE200_fzo2pocs", "_TZE284_fzo2pocs"}, {{2, "position", true, true}, {3, "position", true, true}});
    t14_cover("ZM79E-DT", "TS0601", {"_TZE200_ax8a8ahx"}, {{2, "position", true, true}, {3, "position", true, true}});
    t14_cover("MB60L-ZG-ZT-TY", "TS0601", {"_TZE284_2gi1hy8s"}, {{9, "position", true, true}});
    t14_cover("M515EGBZTN", "TS0601", {"_TZE200_vdiuwbkq"}, {{2, "position", true, true}});
    t14_cover("TS0601_cover_11", "TS0601", {"_TZE284_r3szw0xr"}, {{9, "position", true, true}, {8, "position", true, true}});
    // PIMS3028 (tuya.ts:29082-29083): DP2 coverPosition, DP3 coverPositionInverted.
    t14_cover("PIMS3028", "TS0601", {"_TZE200_eqpaxqdv"}, {{2, "position", false, true}, {3, "position", true, true}});
    // Done before this task (own expander in the def): stays, and decodes once.
    t14_cover("TS0601_lqhqj73n", "TS0601", {"_TZE284_lqhqj73n"}, {{2, "position", true, true}, {3, "position", true, true}});
}

// No double inversion: a datapoint decoded through the inversion flag once is still decoded once, and an out-of-range report is
// clamped as it always was (a malformed report is not a negative percent).
void t14_no_double_inversion() {
    RuntimeContext& ctx = test_ctx();
    // Moes GM25TEQ-TYZ-2/25 (moes.ts:2258, coverPositionInverted DP9 / DP8): a def on the plain inversion flag, not changed by this task.
    if (const PreparedDefinition* g = resolve("TS0601", "_TZE204_xtrnjaoz")) {
        check(i_of(tuya_report(*g, 9, 0x02, t14_value(30), ctx), "position", 70) &&
              i_of(tuya_report(*g, 8, 0x02, t14_value(30), ctx), "position", 70),
              "t14_cover_state: GM25TEQ (left on the plain inversion) DP9 / DP8 30 -> position 70, inverted once");
        bytes_are(encode(*g, "position", ival(70), ctx), tuya_frame({9, 0x02, 0, 4, 0, 0, 0, 30}),
                  "t14_cover_state: GM25TEQ (left on the plain inversion) position 70 -> DP9 30, inverted once");
    } else {
        check(false, "t14_cover_state: GM25TEQ TS0601 / _TZE204_xtrnjaoz resolves");
    }
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE200_cpbo62rn")) {
        check(i_of(tuya_report(*d, 2, 0x02, t14_value(130), ctx), "position", 0) && s_is(tuya_report(*d, 2, 0x02, t14_value(130), ctx), "state", "CLOSE"),
              "t14_cover_state: cover_6 DP2 130 -> position 0 + CLOSE (clamped)");
        check(i_of(tuya_report(*d, 2, 0x02, t14_value(-1), ctx), "position", 100) && s_is(tuya_report(*d, 2, 0x02, t14_value(-1), ctx), "state", "OPEN"),
              "t14_cover_state: cover_6 DP2 -1 -> position 100 + OPEN (clamped)");
        bytes_are(encode(*d, "position", ival(130), ctx), tuya_frame({2, 0x02, 0, 4, 0, 0, 0, 0}),
                  "t14_cover_state: cover_6 position 130 -> DP2 0 (clamped)");
    } else {
        check(false, "t14_cover_state: cover_6 TS0601 / _TZE200_cpbo62rn resolves");
    }
}

// Every def that publishes `state` from a position also exposes `state` and `position` (the derived value has somewhere to show).
void t14_state_exposed() {
    for (const char* m : {"_TZE200_cpbo62rn", "_TZE200_p2qzzazi", "_TZE204_2rvvqjoa", "_TZE284_r3szw0xr", "_TZE200_eqpaxqdv", "_TZE200_fodv6bkr",
                          "_TZE204_trwaxi57", "_TZE200_nw1r9hp6", "_TZE200_vdiuwbkq", "_TZE284_2gi1hy8s"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char what[120];
        std::snprintf(what, sizeof what, "t14_cover_state: %s exposes state and position", m);
        // A definition with no expose list of its own gets one from its datapoint map (state and position are in it).
        check(d && (d->exposes_count == 0 || (find_expose(*d, "state") && find_expose(*d, "position"))), what);
    }
}

void t14_cover_state() {
    t14_plain_covers();
    t14_inverted_covers();
    t14_no_double_inversion();
    t14_state_exposed();
}

// ── Task 15: calibration divisors and the DP35 error report ─────────
DispatchResult t15_val(const PreparedDefinition& d, std::uint8_t dp, std::int64_t v, RuntimeContext& ctx) {
    return tuya_report(d, dp, 0x02, t14_value(v), ctx);
}
Bytes t15_val_frame(std::uint8_t dp, std::int64_t v) {
    Bytes f = tuya_frame({dp, 0x02, 0x00, 0x04});
    const Bytes b = t14_value(v);
    f.insert(f.end(), b.begin(), b.end());
    return f;
}
const PreparedDefinition* t15_def(const char* mfr, const char* who) {
    const PreparedDefinition* d = resolve("TS0601", mfr);
    if (!d) {
        char what[160];
        std::snprintf(what, sizeof what, "t15_calibration_error: %s TS0601 / %s resolves", who, mfr);
        check(false, what);
    }
    return d;
}
// The calibration expose: a writable number with z2m's bounds and step (value_decimals applied).
void t15_expose(const PreparedDefinition& d, const char* who, double lo, double hi, double step) {
    char what[200];
    const Expose* x = find_expose(d, "local_temperature_calibration");
    std::snprintf(what, sizeof what, "t15_calibration_error: %s exposes local_temperature_calibration as a writable number", who);
    check(x && x->type == ExposeType::Numeric && x->access == Access::StateSet, what);
    if (!x) return;
    std::snprintf(what, sizeof what, "t15_calibration_error: %s calibration expose %g..%g step %g (got %g..%g step %g)", who, lo, hi, step,
                  expose_min(*x), expose_max(*x), expose_step(*x));
    check(approx(expose_min(*x), lo) && approx(expose_max(*x), hi) && approx(expose_step(*x), step), what);
}

// valueConverter.raw: the device value is the calibration; a signed 32-bit negative reads and writes as such.
void t15_cal_raw(const PreparedDefinition& d, const char* who, std::uint8_t dp) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    std::snprintf(what, sizeof what, "t15_calibration_error: %s DP%u -3 -> local_temperature_calibration -3 (z2m raw)", who, dp);
    check(approx(f_of(t15_val(d, dp, -3, ctx), "local_temperature_calibration"), -3.0), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s DP%u 5 -> local_temperature_calibration 5 (not 0.05)", who, dp);
    check(approx(f_of(t15_val(d, dp, 5, ctx), "local_temperature_calibration"), 5.0), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration -3 -> DP%u 0xFFFFFFFD", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", ival(-3), ctx), t15_val_frame(dp, -3), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration 2 -> DP%u 2 (not 200)", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", ival(2), ctx), t15_val_frame(dp, 2), what);
}
// divideBy10: 1.5 on the device is 15; a negative is a signed 32-bit value.
void t15_cal_div10(const PreparedDefinition& d, const char* who, std::uint8_t dp) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    std::snprintf(what, sizeof what, "t15_calibration_error: %s DP%u 15 -> local_temperature_calibration 1.5, -25 -> -2.5", who, dp);
    check(approx(f_of(t15_val(d, dp, 15, ctx), "local_temperature_calibration"), 1.5) &&
          approx(f_of(t15_val(d, dp, -25, ctx), "local_temperature_calibration"), -2.5), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration 2.5 -> DP%u 25", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", real(2.5f), ctx), t15_val_frame(dp, 25), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration -2.5 -> DP%u 0xFFFFFFE7", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", real(-2.5f), ctx), t15_val_frame(dp, -25), what);
}
// valueConverter.localTemperatureCalibration: 12-bit wrap, no divisor.
void t15_cal_4096(const PreparedDefinition& d, const char* who, std::uint8_t dp) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    struct P { std::int64_t dev, want; };
    for (const P& p : {P{4093, -3}, P{4095, -1}, P{4001, -95}, P{4000, 4000}, P{5, 5}, P{0, 0}}) {
        std::snprintf(what, sizeof what, "t15_calibration_error: %s DP%u %lld -> local_temperature_calibration %lld (v > 4000 ? v - 4096 : v)", who, dp,
                      static_cast<long long>(p.dev), static_cast<long long>(p.want));
        check(approx(f_of(t15_val(d, dp, p.dev, ctx), "local_temperature_calibration"), static_cast<double>(p.want)), what);
    }
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration -3 -> DP%u 4093", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", ival(-3), ctx), t15_val_frame(dp, 4093), what);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration 5 -> DP%u 5 (no divisor)", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", ival(5), ctx), t15_val_frame(dp, 5), what);
    // z2m `to` is v < 0 ? 4096 + v : v and the frame builder rounds that sum (Math.round: halves go up): -1.5 -> 4094.5 -> 4095, 2.5 -> 3.
    std::snprintf(what, sizeof what, "t15_calibration_error: %s local_temperature_calibration -1.5 -> DP%u 4095, 2.5 -> 3 (z2m rounds the sum)", who, dp);
    bytes_are(encode(d, "local_temperature_calibration", real(-1.5f), ctx), t15_val_frame(dp, 4095), what);
    bytes_are(encode(d, "local_temperature_calibration", real(2.5f), ctx), t15_val_frame(dp, 3), what);
}
void t15_cal_4096_all(const char* who, std::initializer_list<const char*> mfrs, std::uint8_t dp) {
    for (const char* m : mfrs) {
        if (const PreparedDefinition* d = t15_def(m, who)) {
            char w[120];
            std::snprintf(w, sizeof w, "%s %s", who, m);
            t15_cal_4096(*d, w, dp);
        }
    }
}

// valueConverter.errorOrBatteryLow: `error` is the value as reported; `key` (when the row has one) is (value === 1).
void t15_error_dp(const PreparedDefinition& d, const char* who, const char* key) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    std::snprintf(what, sizeof what, "t15_calibration_error: %s DP35 is one row (the expander), not a row beside the old %s Bool", who, key ? key : "error");
    check(dp_count(d, 35, key ? key : "x", TuyaDpType::Bool).on_dp == 1, what);
    struct P { std::uint8_t type; std::vector<std::uint8_t> data; std::int64_t value; const char* wire; };
    const P ps[] = {{0x04, {1}, 1, "enum"}, {0x04, {0}, 0, "enum"}, {0x04, {2}, 2, "enum"}, {0x04, {3}, 3, "enum"},
                    {0x02, {0, 0, 0, 1}, 1, "value"}, {0x02, {0, 0, 0, 0}, 0, "value"}, {0x02, {0, 0, 0, 5}, 5, "value"},
                    {0x05, {1}, 1, "bitmap"}};
    for (const P& p : ps) {
        const DispatchResult r = tuya_report(d, 35, p.type, p.data, ctx);
        std::snprintf(what, sizeof what, "t15_calibration_error: %s DP35 %s %lld -> error %lld", who, p.wire, static_cast<long long>(p.value),
                      static_cast<long long>(p.value));
        check(i_of(r, "error", p.value), what);
        if (key) {
            std::snprintf(what, sizeof what, "t15_calibration_error: %s DP35 %s %lld -> %s %s (z2m: value === 1)", who, p.wire,
                          static_cast<long long>(p.value), key, p.value == 1 ? "true" : "false");
            check(b_is(r, key, p.value == 1), what);
        } else {
            std::snprintf(what, sizeof what, "t15_calibration_error: %s DP35 %s %lld -> no fault_alarm / battery_low (z2m key null)", who, p.wire,
                          static_cast<long long>(p.value));
            check(!has(r, "fault_alarm") && !has(r, "battery_low"), what);
        }
    }
    // A Bool-typed report keeps the reading ZHAC's old Bool row had (z2m's strict `=== 1` is false for a boolean true).
    const DispatchResult t = tuya_report(d, 35, 0x01, {1}, ctx);
    const DispatchResult f = tuya_report(d, 35, 0x01, {0}, ctx);
    std::snprintf(what, sizeof what, "t15_calibration_error: %s DP35 bool 1 / 0 -> error 1 / 0%s", who, key ? ", key true / false" : "");
    check(i_of(t, "error", 1) && i_of(f, "error", 0) && (!key || (b_is(t, key, true) && b_is(f, key, false))), what);
}
void t15_error_all(const char* who, std::initializer_list<const char*> mfrs, const char* key) {
    for (const char* m : mfrs) {
        if (const PreparedDefinition* d = t15_def(m, who)) {
            char w[120];
            std::snprintf(w, sizeof w, "%s %s", who, m);
            t15_error_dp(*d, w, key);
        }
    }
}

// TS0601_thermostat_3 (tuya.ts:12169; 20 fingerprints, one shared datapoint table): DP35 key null, DP47 raw, calibration -20..20 step 1.
constexpr const char* kT15Thermostat3[] = {
    "_TZE200_bvu2wnxz", "_TZE200_6rdj8dzm", "_TZE200_9xfjixap", "_TZE200_jkfbph7l", "_TZE200_rxntag7i", "_TZE200_4utwozi2", "_TZE200_yqgbrdyo",
    "_TZE284_p3dbf6qs", "_TZE200_rxq4iti9", "_TZE204_ogx8u5z6", "_TZE200_4utwoz2", "_TZE284_ogx8u5z6", "_TZE284_o3x45p96", "_TZE284_c6wv4xyo",
    "_TZE204_o3x45p96", "_TZE200_ow09xlxm", "_TZE284_rv6iuyxb", "_TZE200_rv6iuyxb", "_TZE200_suxywabt", "_TZE200_d3z1ukqw"};
void t15_thermostat_3() {
    for (const char* m : kT15Thermostat3) {
        const PreparedDefinition* d = t15_def(m, "thermostat_3");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "thermostat_3 %s", m);
        t15_cal_raw(*d, who, 47);
        t15_error_dp(*d, who, nullptr);
        t15_expose(*d, who, -20, 20, 1);
        char what[160];
        std::snprintf(what, sizeof what, "t15_calibration_error: %s exposes `error` (numeric, read only)", who);
        const Expose* e = find_expose(*d, "error");
        check(e && e->type == ExposeType::Numeric && e->access == Access::State, what);
    }
}
// thermostat_4 (:12374) DP35 fault_alarm, DP47 raw, -12..12 step 1; thermostat_5 (:12571, hvaxb2tc) key null, DP47 raw, -20..20; thermostat_6 (:25830)
// fault_alarm, DP47 raw, -12..12.
void t15_trv_family() {
    for (const char* m : {"_TZE204_pcdmj88b", "_TZE284_pcdmj88b"}) {
        const PreparedDefinition* d = t15_def(m, "thermostat_4");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "thermostat_4 %s", m);
        t15_cal_raw(*d, who, 47);
        t15_error_dp(*d, who, "fault_alarm");
        t15_expose(*d, who, -12, 12, 1);
    }
    if (const PreparedDefinition* d = t15_def("_TZE200_hvaxb2tc", "thermostat_5")) {
        t15_cal_raw(*d, "thermostat_5 _TZE200_hvaxb2tc", 47);
        t15_error_dp(*d, "thermostat_5 _TZE200_hvaxb2tc", nullptr);
        t15_expose(*d, "thermostat_5 _TZE200_hvaxb2tc", -20, 20, 1);
    }
    if (const PreparedDefinition* d = t15_def("_TZE284_cgr0rhza", "thermostat_6")) {
        t15_cal_raw(*d, "thermostat_6 _TZE284_cgr0rhza", 47);
        t15_error_dp(*d, "thermostat_6 _TZE284_cgr0rhza", "fault_alarm");
        t15_expose(*d, "thermostat_6 _TZE284_cgr0rhza", -12, 12, 1);
    }
}
// THAH202001 (:12455): DP35 key null, `error` exposed; DP47 divideBy10 stays.
void t15_thah202001() {
    const PreparedDefinition* d = t15_def("_TZE204_m5r5nlxc", "THAH202001");
    if (!d) return;
    t15_error_dp(*d, "THAH202001", nullptr);
    const Expose* e = find_expose(*d, "error");
    check(e && e->type == ExposeType::Numeric && e->access == Access::State, "t15_calibration_error: THAH202001 exposes `error` (numeric, read only)");
    t15_cal_div10(*d, "THAH202001", 47);
}
// _TZE204_3regm3h6 family (:27540, DP19 raw, -9..9 step 1; five fingerprints on one table) and TWC-R01 (:27700, DP19 raw, -8..8 step 0.5).
void t15_pilot_wire() {
    for (const char* m : {"_TZE204_3regm3h6", "_TZE204_0hcjew5p", "_TZE204_6vwfjkcj", "_TZE284_3regm3h6", "_TZE204_ouy7vpm1"}) {
        const PreparedDefinition* d = t15_def(m, "3regm3h6");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "3regm3h6 %s", m);
        t15_cal_raw(*d, who, 19);
        t15_expose(*d, who, -9, 9, 1);
    }
    if (const PreparedDefinition* d = t15_def("_TZE204_ilzkxrav", "TWC-R01")) {
        t15_cal_raw(*d, "TWC-R01", 19);
        t15_expose(*d, "TWC-R01", -8, 8, 0.5);
    }
}
// ZWT198 / ZWT100-BH (tuya.ts:15992, :16074 DP19 divideBy10, -9.9..9.9 step 0.1) and the AVATTO ZWT100 on the same table (avatto.ts, DP19 divideBy10).
void t15_zwt198() {
    for (const char* m : {"_TZE200_viy9ihs7", "_TZE204_lzriup1j", "_TZE204_xnbkhhdr", "_TZE284_xnbkhhdr", "_TZE204_oh8y8pv8", "_TZE204_gops3slb",
                          "_TZE284_gops3slb", "_TZE284_zjhoqbrd", "_TZE204_zjhoqbrd", "_TZE284_aaeaifez"}) {
        const PreparedDefinition* d = t15_def(m, "ZWT198");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "ZWT198 %s", m);
        t15_cal_div10(*d, who, 19);
        if (d->exposes_count) t15_expose(*d, who, -9.9, 9.9, 0.1);   // viy9ihs7 has no list of its own: the hub derives it
    }
}
// TR-M3Z (:25713): DP47 divideBy10, DP35 fault_alarm, calibration -9.5..9.5 step 0.5. The _TZE204 def was /10 already.
void t15_trm3z() {
    for (const char* m : {"_TZE204_eekpf0ft", "_TZE284_eekpf0ft"}) {
        const PreparedDefinition* d = t15_def(m, "TR-M3Z");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "TR-M3Z %s", m);
        t15_cal_div10(*d, who, 47);
        t15_error_dp(*d, who, "fault_alarm");
        if (d->exposes_count) t15_expose(*d, who, -9.5, 9.5, 0.5);
    }
}
// thermostat_14 (:28464, AVATTO): DP35 battery_low, DP47 divideBy10 (unchanged).
void t15_thermostat_14() {
    for (const char* m : {"_TZE204_vjpaih9f", "_TZE284_vjpaih9f"}) {
        const PreparedDefinition* d = t15_def(m, "thermostat_14");
        if (!d) continue;
        char who[80];
        std::snprintf(who, sizeof who, "thermostat_14 %s", m);
        t15_error_dp(*d, who, "battery_low");
        t15_cal_div10(*d, who, 47);
    }
}
// Fan coils: TS0601_thermostat_fancoil (:9242, DP44, -9.9..9.9 step 0.1), BAC-002-ALZB (:9309, DP27, -9..9 step 1), TYBAC-006 (:21886, DP27).
void t15_wrap_4096() {
    t15_cal_4096_all("fancoil", {"_TZE200_xixlazkg"}, 44);
    if (const PreparedDefinition* d = t15_def("_TZE200_xixlazkg", "fancoil")) t15_expose(*d, "fancoil", -9.9, 9.9, 0.1);
    t15_cal_4096_all("BAC-002-ALZB", {"_TZE200_dzuqwsyg", "_TZE204_dzuqwsyg"}, 27);
    for (const char* m : {"_TZE200_dzuqwsyg", "_TZE204_dzuqwsyg"})
        if (const PreparedDefinition* d = t15_def(m, "BAC-002-ALZB")) t15_expose(*d, "BAC-002-ALZB", -9, 9, 1);
    t15_cal_4096_all("TYBAC-006", {"_TZE204_mpbki2zm", "_TZE204_qujphad5"}, 27);
    // The two defs that already used the 12-bit pair (Moes ZHT-002 DP19, BHT-002 DP27) share the write helper whose rounding this task made z2m's.
    t15_cal_4096_all("ZHT-002", {"_TZE204_xalsoe3m"}, 19);
    t15_cal_4096_all("BHT-002", {"_TZE200_aoclfnxz"}, 27);
}

void t15_calibration_error() {
    t15_thermostat_3();
    t15_trv_family();
    t15_thah202001();
    t15_pilot_wire();
    t15_zwt198();
    t15_trm3z();
    t15_thermostat_14();
    t15_wrap_4096();
}

// ── Task 16: enum writes by label, plain-number lookup twins ────────
Bytes t16_enum_frame(std::uint8_t dp, std::uint8_t raw) { return tuya_frame({dp, 0x04, 0x00, 0x01, raw}); }
Bytes t16_value_frame(std::uint8_t dp, std::uint8_t raw) { return tuya_frame({dp, 0x02, 0x00, 0x04, 0x00, 0x00, 0x00, raw}); }

// A numeric-label table: every (label, raw) pair writes `raw` from the number (unsigned and signed) and from its text; a number
// that is no label sends nothing (z2m getFromLookup: lookup[3] is undefined for lookup({"1": ...}) and the converter sends nothing).
struct T16Label { int label; std::uint8_t raw; };
void t16_labels(const PreparedDefinition& d, const char* who, const char* key, std::uint8_t dp,
                std::initializer_list<T16Label> pairs, std::initializer_list<int> not_labels) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    for (const T16Label& p : pairs) {
        char txt[16];
        std::snprintf(txt, sizeof txt, "%d", p.label);
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s Uint %d -> DP%u enum %u", who, key, p.label, unsigned(dp), unsigned(p.raw));
        bytes_are(encode(d, key, uval(static_cast<std::uint64_t>(p.label)), ctx), t16_enum_frame(dp, p.raw), what);
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s Int %d -> DP%u enum %u", who, key, p.label, unsigned(dp), unsigned(p.raw));
        bytes_are(encode(d, key, ival(p.label), ctx), t16_enum_frame(dp, p.raw), what);
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s \"%s\" -> DP%u enum %u", who, key, txt, unsigned(dp), unsigned(p.raw));
        bytes_are(encode(d, key, str(txt), ctx), t16_enum_frame(dp, p.raw), what);
    }
    for (int n : not_labels) {
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s %d names no label: nothing is sent", who, key, n);
        check(!encode(d, key, ival(n), ctx).ok && (n < 0 || !encode(d, key, uval(static_cast<std::uint64_t>(n)), ctx).ok), what);
    }
}

void t16_enum_labels() {
    // TS0601_fan_switch (tuya.ts:18307-18340; TS0601 / _TZE200_r32ctezx, _TZE204_r32ctezx, _TZE28C1000000_z5jz7wpo): DP3 fan_speed =
    // lookup({"1": enum(0) ... "5": enum(4)}), the expose is a number 1..5.
    for (const char* mfr : {"_TZE200_r32ctezx", "_TZE204_r32ctezx", "_TZE28C1000000_z5jz7wpo"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        if (!d) { check(false, "t16_enum_label_twins: fan_switch fingerprint resolves"); continue; }
        t16_labels(*d, mfr, "fan_speed", 3, {{1, 0}, {2, 1}, {3, 2}, {4, 3}, {5, 4}}, {0, 6, -1, 255});
    }
    // TS0601_fan_5_levels_and_light_switch (tuya.ts:18425-18455; _TZE200_lawxy9e2, _TZE204_lawxy9e2): DP3 speed, the same lookup.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE200_lawxy9e2"))
        t16_labels(*d, "_TZE200_lawxy9e2", "speed", 3, {{1, 0}, {3, 2}, {5, 4}}, {0, 6});
    else check(false, "t16_enum_label_twins: fan_5_levels_and_light_switch resolves");
    // TS020C hold_time (tuya.ts:3497-3506), AY-204Z keep_time (:17853-17862), ZG-204ZL keep_time (hobeian.ts:1716-1725): lookup({"10": enum(0),
    // "30": 1, "60": 2, "120": 3}); nbkshs6k keep_time (tuya.ts:23931-23940): {"30": 0, "60": 1, "120": 2}.
    if (const PreparedDefinition* d = resolve("TS020C", "_TZ3000_whatever"))
        t16_labels(*d, "TS020C", "hold_time", 102, {{10, 0}, {30, 1}, {60, 2}, {120, 3}}, {1, 2, 3, 20});
    else check(false, "t16_enum_label_twins: TS020C resolves");
    if (const PreparedDefinition* d = resolve("AY-204Z", "AOYAN"))
        t16_labels(*d, "AY-204Z", "keep_time", 10, {{10, 0}, {30, 1}, {60, 2}, {120, 3}}, {0, 1, 2, 3});
    else check(false, "t16_enum_label_twins: AY-204Z resolves");
    if (const PreparedDefinition* d = resolve("ZG-204ZL", "_TZE200_3towulqd"))
        t16_labels(*d, "ZG-204ZL", "keep_time", 10, {{10, 0}, {30, 1}, {60, 2}, {120, 3}}, {0, 1, 2, 3});
    else check(false, "t16_enum_label_twins: ZG-204ZL resolves");
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_nbkshs6k"))
        t16_labels(*d, "_TZE204_nbkshs6k", "keep_time", 10, {{30, 0}, {60, 1}, {120, 2}}, {0, 1, 2, 10});
    else check(false, "t16_enum_label_twins: _TZE204_nbkshs6k resolves");
    // Mowe MW836P (mowe.ts:170-181; TS0601 / _TZE284_mexuq6lm): DP112 relay_delay lookup({"0": enum(0), "1": 1, "5": 2, "10": 3, "20": 4, "30": 5}).
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE284_mexuq6lm"))
        t16_labels(*d, "MW836P", "relay_delay", 112, {{0, 0}, {1, 1}, {5, 2}, {10, 3}, {20, 4}, {30, 5}}, {2, 3, 4, 6});
    else check(false, "t16_enum_label_twins: MW836P resolves");
    // PIMS3028 (tuya.ts:29087; _TZE200_eqpaxqdv): DP7 work_state lookup({opening: enum(0), closing: enum(1), 123: enum(2)}): the number 123 is
    // the label "123", the number 2 is no label.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE200_eqpaxqdv"))
        t16_labels(*d, "_TZE200_eqpaxqdv", "work_state", 7, {{123, 2}}, {2});
    else check(false, "t16_enum_label_twins: _TZE200_eqpaxqdv resolves");

    // A table with no numeric label keeps the raw index (z2m would send nothing; a rule that wrote the index keeps working), the
    // words write as before. OXT-4CH-RELAY-AC DP14 power_on_behavior_l1 (powerOnBehavior: off 0, on 1, previous 2).
    RuntimeContext& ctx = test_ctx();
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_m9dzckna")) {
        bytes_are(encode(*d, "power_on_behavior_l1", uval(2), ctx), t16_enum_frame(14, 2), "t16_enum_label_twins: OXT-4CH power_on_behavior_l1 Uint 2 (no numeric label) -> DP14 enum 2");
        bytes_are(encode(*d, "power_on_behavior_l1", ival(1), ctx), t16_enum_frame(14, 1), "t16_enum_label_twins: OXT-4CH power_on_behavior_l1 Int 1 (no numeric label) -> DP14 enum 1");
        bytes_are(encode(*d, "power_on_behavior_l1", str("previous"), ctx), t16_enum_frame(14, 2), "t16_enum_label_twins: OXT-4CH power_on_behavior_l1 \"previous\" -> DP14 enum 2");
    } else check(false, "t16_enum_label_twins: OXT-4CH resolves");
    // ZBN-DJ-63 (tuya.ts:3308; _TZE204_lb0fsvba): DP134 relay_power_on_state lookup({Off: 0, On: 1, Restore: 2}): the words write as before.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_lb0fsvba")) {
        bytes_are(encode(*d, "relay_power_on_state", str("Off"), ctx), t16_enum_frame(134, 0), "t16_enum_label_twins: ZBN-DJ-63 relay_power_on_state \"Off\" -> DP134 enum 0");
        bytes_are(encode(*d, "relay_power_on_state", str("On"), ctx), t16_enum_frame(134, 1), "t16_enum_label_twins: ZBN-DJ-63 relay_power_on_state \"On\" -> DP134 enum 1");
        bytes_are(encode(*d, "relay_power_on_state", str("Restore"), ctx), t16_enum_frame(134, 2), "t16_enum_label_twins: ZBN-DJ-63 relay_power_on_state \"Restore\" -> DP134 enum 2");
        check(!encode(*d, "relay_power_on_state", str("restore"), ctx).ok, "t16_enum_label_twins: ZBN-DJ-63 relay_power_on_state \"restore\" (no such label) is refused, as before");
    } else check(false, "t16_enum_label_twins: ZBN-DJ-63 resolves");
}

// ── the twin rows ───────────────────────────────────────────────────
// Every row of every Tuya datapoint map of `d` on datapoint `dp`, in map order.
std::vector<const tuya::TuyaDpMapEntry*> t16_rows(const PreparedDefinition& d, std::uint8_t dp) {
    std::vector<const tuya::TuyaDpMapEntry*> rows;
    for (std::uint8_t i = 0; i < d.from_zigbee_count; ++i) {
        const FzConverter* f = d.from_zigbee[i];
        if (!f || f->family != FrameFamily::TuyaDp || f->fn.tuya_fn != &tuya::fz_tuya_datapoints || !f->user_config) continue;
        const auto* map = static_cast<const tuya::TuyaDatapointMap*>(f->user_config);
        for (std::uint8_t j = 0; j < map->count; ++j)
            if (map->entries[j].dp_id == dp) rows.push_back(&map->entries[j]);
    }
    return rows;
}
// How many times one report of datapoint `dp` (wire type `type`) puts `key` into the payload, over every fz_tuya_datapoints converter of `d`
// (dispatch_from_zigbee merges the payload, so only this sees a double publish).
int t16_emits(const PreparedDefinition& d, std::uint8_t dp, std::uint8_t type, std::vector<std::uint8_t> data, const char* key) {
    RuntimeContext& ctx = test_ctx();
    const TuyaDpRecord rec{dp, type, std::span<const std::uint8_t>(data.data(), data.size())};
    int n = 0;
    for (std::uint8_t i = 0; i < d.from_zigbee_count; ++i) {
        const FzConverter* f = d.from_zigbee[i];
        if (!f || f->family != FrameFamily::TuyaDp || f->fn.tuya_fn != &tuya::fz_tuya_datapoints) continue;
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        DecodedMessage msg{};
        tuya::fz_tuya_datapoints(std::span<const TuyaDpRecord>(&rec, 1), msg, *f, d, ctx, out);
        for (std::uint8_t j = 0; j < out.count; ++j)
            if (std::strcmp(out.items[j].key, key) == 0) ++n;
    }
    return n;
}

struct T16Word { std::uint8_t raw; const char* word; };
struct T16Twin {
    const char* who;            // the z2m model
    const char* zm;             // fingerprint: model id, manufacturer name
    const char* manu;
    std::uint8_t dp;
    const char* key;
    TuyaDpType first;           // the existing row's wire type (it keeps the write type); the twin is the other one
    const T16Word* words;
    std::size_t n;
};

constexpr T16Word kT16PowerOn[] = {{0, "off"}, {1, "on"}, {2, "previous"}};
constexpr T16Word kT16LightType[] = {{0, "led"}, {1, "incandescent"}, {2, "halogen"}};
constexpr T16Word kT16BatteryState[] = {{0, "low"}, {1, "medium"}, {2, "high"}};
constexpr T16Word kT16SelfTest[] = {{0, "checking"}, {1, "check_success"}, {2, "check_failure"}};
constexpr T16Word kT16Fault[] = {{0, "none"}, {1, "fault"}, {2, "serious_fault"}, {3, "sensor_fault"}, {4, "probe_fault"}, {5, "power_fault"}};
constexpr T16Word kT16Garage[] = {{0, "Open Time Alarm"}, {1, "Run Time Alarm"}, {2, "Normal"}};
constexpr T16Word kT16RelayOn[] = {{0, "Off"}, {1, "On"}, {2, "Restore"}};
constexpr T16Word kT16TervixMode[] = {{0, "manual"}, {1, "program"}};
constexpr T16Word kT16TervixWork[] = {{0, "Keeping Warm"}, {1, "Working"}};
constexpr T16Word kT16TervixWindow[] = {{1, "open"}, {0, "close"}};
constexpr T16Word kT16TervixSensor[] = {{0, "in"}, {1, "out"}};
constexpr T16Word kT16TervixRun[] = {{1, "heat_mode"}, {2, "cool_mode"}};
#define T16_N(a) (sizeof(a) / sizeof((a)[0]))

void t16_twin(const T16Twin& c) {
    char what[220];
    const PreparedDefinition* d = resolve(c.zm, c.manu);
    if (!d) {
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s / %s resolves", c.who, c.zm, c.manu);
        check(false, what);
        return;
    }
    RuntimeContext& ctx = test_ctx();
    const TuyaDpType other = c.first == TuyaDpType::Enum ? TuyaDpType::Numeric : TuyaDpType::Enum;
    // Two rows on the datapoint: the existing one (its type, not decode-only), then its decode-only twin of the other wire type on the same
    // table. A third row, or a twin before the row, would double-publish or let the twin take a write.
    const std::vector<const tuya::TuyaDpMapEntry*> rows = t16_rows(*d, c.dp);
    std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s / %s DP%u has exactly two rows, the existing row then its twin", c.who, c.zm, c.manu, unsigned(c.dp));
    const bool pair = rows.size() == 2 && rows[0]->out_key && rows[1]->out_key &&
                      std::strcmp(rows[0]->out_key, c.key) == 0 && std::strcmp(rows[1]->out_key, c.key) == 0 &&
                      rows[0]->type == c.first && !(rows[0]->flags & tuya::kTuyaDpFlagDecodeOnly) &&
                      rows[1]->type == other && (rows[1]->flags & tuya::kTuyaDpFlagDecodeOnly) &&
                      rows[0]->enum_table && rows[1]->enum_table == rows[0]->enum_table && rows[1]->enum_count == rows[0]->enum_count &&
                      ((rows[1]->flags & tuya::kTuyaDpFlagNumericLookup) != 0) == (other == TuyaDpType::Numeric) &&
                      ((rows[0]->flags & tuya::kTuyaDpFlagNumericLookup) != 0) == (c.first == TuyaDpType::Numeric);
    check(pair, what);
    // Decode: the word from an enum datapoint AND from a value datapoint, each published once; a raw value the lookup does not name
    // publishes nothing on either (z2m throws).
    for (std::size_t i = 0; i < c.n; ++i) {
        const T16Word& w = c.words[i];
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s DP%u enum %u -> %s \"%s\" once", c.who, c.manu, unsigned(c.dp), unsigned(w.raw), c.key, w.word);
        check(s_is(tuya_report(*d, c.dp, 0x04, {w.raw}, ctx), c.key, w.word) && t16_emits(*d, c.dp, 0x04, {w.raw}, c.key) == 1, what);
        std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s DP%u value %u -> %s \"%s\" once", c.who, c.manu, unsigned(c.dp), unsigned(w.raw), c.key, w.word);
        check(s_is(tuya_report(*d, c.dp, 0x02, {0, 0, 0, w.raw}, ctx), c.key, w.word) && t16_emits(*d, c.dp, 0x02, {0, 0, 0, w.raw}, c.key) == 1, what);
    }
    std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s DP%u enum 9 / value 9 name no word and publish nothing", c.who, c.manu, unsigned(c.dp));
    check(t16_emits(*d, c.dp, 0x04, {9}, c.key) == 0 && t16_emits(*d, c.dp, 0x02, {0, 0, 0, 9}, c.key) == 0, what);
    // Write: the last word goes out on the EXISTING row's type, as before the twin (ruling Q4: the write type waits for captures).
    const T16Word& last = c.words[c.n - 1];
    std::snprintf(what, sizeof what, "t16_enum_label_twins: %s %s %s \"%s\" is written as the existing row's datapoint type", c.who, c.manu, c.key, last.word);
    bytes_are(encode(*d, c.key, str(last.word), ctx), c.first == TuyaDpType::Enum ? t16_enum_frame(c.dp, last.raw) : t16_value_frame(c.dp, last.raw), what);
}

void t16_twins() {
    // z2m: lib/tuya.ts:1627 powerOnBehavior, :1643 lightType, :1649 batteryState are lookup({...}) of plain numbers (no tuya.enum()); the rows
    // below are the tuya.ts lines that use them.
    static const T16Twin twins[] = {
        // ZBN-DJ-63 tuya.ts:3308 lookup({Off: 0, On: 1, Restore: 2}) (a plain-number lookup inline).
        {"ZBN-DJ-63", "TS0601", "_TZE204_lb0fsvba", 134, "relay_power_on_state", TuyaDpType::Enum, kT16RelayOn, T16_N(kT16RelayOn)},
        // TS0601_dimmer_3 tuya.ts:7003 / :7009 / :7017 light_type_l1 / l2 / l3 (valueConverter.lightType).
        {"dimmer_3", "TS0601", "_TZE200_vm1gyrso", 4, "light_type_l1", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        {"dimmer_3", "TS0601", "_TZE204_1v1dxkck", 10, "light_type_l2", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        {"dimmer_3", "TS0601", "_TZE204_znvwzxkq", 18, "light_type_l3", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        {"dimmer_3", "TS0601", "_TZE284_znvwzxkq", 4, "light_type_l1", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        {"dimmer_3", "TS0601", "_TZE200_vizxbhco", 18, "light_type_l3", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        // TS0601_dimmer_knob tuya.ts:7167-7172 DP4 light_type.
        {"dimmer_knob", "TS0601", "_TZE200_p0gzbqct", 4, "light_type", TuyaDpType::Enum, kT16LightType, T16_N(kT16LightType)},
        // OXT-4CH-RELAY-AC tuya.ts:7677-7680 DP14..17 power_on_behavior_l1..l4 (valueConverter.powerOnBehavior).
        {"OXT-4CH-RELAY-AC", "TS0601", "_TZE28C1000000_f5efvtbv", 14, "power_on_behavior_l1", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"OXT-4CH-RELAY-AC", "TS0601", "_TZE204_m9dzckna", 15, "power_on_behavior_l2", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"OXT-4CH-RELAY-AC", "TS0601", "_TZE204_m9dzckna", 16, "power_on_behavior_l3", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"OXT-4CH-RELAY-AC", "TS0601", "_TZE204_m9dzckna", 17, "power_on_behavior_l4", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        // MG-ZG01W tuya.ts:8454 and MG-AU03GPOZLP-XX :8493 DP14 power_on_behavior (valueConverter.powerOnBehavior).
        {"MG-ZG01W", "TS0601", "_TZE200_gbagoilo", 14, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"MG-ZG01W", "TS0601", "_TZE284_xnwxmj8z", 14, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"MG-AU03GPOZLP-XX", "TS0601", "_TZE284_lq0ffndf", 14, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        // _TZE284_6kijc7nd (Tervix) tuya.ts:15692-15706: plain-number lookups on Numeric rows, the twin is the Enum row.
        {"6kijc7nd", "TS0601", "_TZE284_6kijc7nd", 2, "mode", TuyaDpType::Numeric, kT16TervixMode, T16_N(kT16TervixMode)},
        {"6kijc7nd", "TS0601", "_TZE204_6kijc7nd", 3, "working_status", TuyaDpType::Numeric, kT16TervixWork, T16_N(kT16TervixWork)},
        {"6kijc7nd", "TS0601", "_TZE284_6kijc7nd", 25, "window_state", TuyaDpType::Numeric, kT16TervixWindow, T16_N(kT16TervixWindow)},
        {"6kijc7nd", "TS0601", "_TZE284_6kijc7nd", 43, "sensor_choose", TuyaDpType::Numeric, kT16TervixSensor, T16_N(kT16TervixSensor)},
        {"6kijc7nd", "TS0601", "_TZE284_6kijc7nd", 58, "run_mode", TuyaDpType::Numeric, kT16TervixRun, T16_N(kT16TervixRun)},
        // TS0601_light tuya.ts:20898-20905 DP2 power_on_behavior (five fingerprints on one table).
        {"TS0601_light", "TS0601", "_TZE200_86nbew0j", 2, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"TS0601_light", "TS0601", "_TZE200_io0zdqh1", 2, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"TS0601_light", "TS0601", "_TZE200_drs6j6m5", 2, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"TS0601_light", "TS0601", "_TZE200_ywe90lt0", 2, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"TS0601_light", "TS0601", "_TZE200_qyss8gjy", 2, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        // TS0601_knob_dimmer_switch tuya.ts:26777 DP106 power_on_behavior.
        {"knob_dimmer_switch", "TS0601", "_TZE284_tgeqdjgk", 106, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        {"knob_dimmer_switch", "TS0601", "_TZE200_tgeqdjgk", 106, "power_on_behavior", TuyaDpType::Enum, kT16PowerOn, T16_N(kT16PowerOn)},
        // 228WZH tuya.ts:28622-28626 DP14 battery_state; HS2SA-1 tuya.ts:13862 / 13863 and Moes ZSS-HM-SSD01 (moes.ts:1970-1979) DP9 self_test / DP14 battery_state.
        {"228WZH", "TS0601", "_TZE284_gyzlwu5q", 14, "battery_state", TuyaDpType::Enum, kT16BatteryState, T16_N(kT16BatteryState)},
        {"HS2SA-1", "TS0601", "_TZE204_ai4rqhky", 9, "self_test", TuyaDpType::Enum, kT16SelfTest, T16_N(kT16SelfTest)},
        {"HS2SA-1", "TS0601", "_TZE284_ai4rqhky", 14, "battery_state", TuyaDpType::Enum, kT16BatteryState, T16_N(kT16BatteryState)},
        {"ZSS-HM-SSD01", "TS0601", "_TZE200_vawy74yh", 9, "self_test", TuyaDpType::Enum, kT16SelfTest, T16_N(kT16SelfTest)},
        {"ZSS-HM-SSD01", "TS0601", "_TZE284_vawy74yh", 14, "battery_state", TuyaDpType::Enum, kT16BatteryState, T16_N(kT16BatteryState)},
        // JKD-816COM-Z tuya.ts:30441-30452 and ZB-DG03 DP11 fault: plain-number lookup on a Numeric row, the twin is the Enum row.
        {"JKD-816COM-Z", "TS0601", "_TZE204_qaxkdgyt", 11, "fault", TuyaDpType::Numeric, kT16Fault, T16_N(kT16Fault)},
        {"ZB-DG03", "TS0601", "_TZE204_v6iczj35", 11, "fault", TuyaDpType::Numeric, kT16Fault, T16_N(kT16Fault)},
        // TS0601_garage_door_opener tuya.ts:16479-16486 DP12 status (dpEnumLookup, read from any wire type by getHandlersForDP).
        {"garage_door_opener", "TS0601", "_TZE200_nklqjk62", 12, "status", TuyaDpType::Enum, kT16Garage, T16_N(kT16Garage)},
        {"garage_door_opener", "TS0601", "_TZE284_nklqjk62", 12, "status", TuyaDpType::Enum, kT16Garage, T16_N(kT16Garage)},
    };
    for (const T16Twin& c : twins) t16_twin(c);
}

// The twin must not catch a write and must not add an expose: a synthetic map with the twin BEFORE the row (the order a real table never has)
// still writes on the row, and a derived expose list names the key once.
void t16_twin_order() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* any = resolve("TS0601", "_TZE284_2baujqot");
    if (!any) { check(false, "t16_twin_order: a definition resolves"); return; }
    static constexpr tuya::TuyaEnumEntry kWords[] = { {0, "a"}, {1, "b"} };
    static constexpr tuya::TuyaDpMapEntry kTwinFirst[] = {
        tuya::dp::lookup_twin(3, "mode", kWords, 2, TuyaDpType::Numeric),
        {3, "mode", TuyaDpType::Enum, 1, kWords, 2, 0},
    };
    static constexpr tuya::TuyaDatapointMap kTwinFirstMap{kTwinFirst, 2};
    static constexpr tuya::TuyaDpMapEntry kRowFirst[] = {
        {3, "mode", TuyaDpType::Numeric, 1, kWords, 2, tuya::kTuyaDpFlagNumericLookup},
        tuya::dp::lookup_twin(3, "mode", kWords, 2, TuyaDpType::Enum),
    };
    static constexpr tuya::TuyaDatapointMap kRowFirstMap{kRowFirst, 2};
    for (const tuya::TuyaDatapointMap* m : {&kTwinFirstMap, &kRowFirstMap}) {
        const TzConverter tz{"mode", "manuSpecificTuya", 0xEF00, 0x00, &tuya::tz_tuya_datapoints, m};
        std::uint8_t buf[32] = {};
        std::size_t n = 0;
        const bool ok = tuya::tz_tuya_datapoints("mode", str("b"), tz, *any, ctx, std::span<std::uint8_t>(buf, sizeof(buf)), n);
        const bool numeric_row = m == &kRowFirstMap;
        check(ok && n == (numeric_row ? 13u : 10u) && buf[5] == 3 && buf[6] == (numeric_row ? 0x02 : 0x04) && buf[n - 1] == 1,
              "t16_twin_order: a write of \"b\" goes out on the row that is not decode-only, whatever the order");
    }
    // The twin alone: no row takes the write.
    static constexpr tuya::TuyaDpMapEntry kOnlyTwin[] = { tuya::dp::lookup_twin(3, "mode", kWords, 2, TuyaDpType::Enum) };
    static constexpr tuya::TuyaDatapointMap kOnlyTwinMap{kOnlyTwin, 1};
    const TzConverter tz2{"mode", "manuSpecificTuya", 0xEF00, 0x00, &tuya::tz_tuya_datapoints, &kOnlyTwinMap};
    std::uint8_t buf2[32] = {};
    std::size_t n2 = 0;
    check(!tuya::tz_tuya_datapoints("mode", str("b"), tz2, *any, ctx, std::span<std::uint8_t>(buf2, sizeof(buf2)), n2),
          "t16_twin_order: a decode-only twin alone takes no write");
    // Derived exposes: the pair is ONE `mode` expose, whichever row comes first.
    for (const tuya::TuyaDatapointMap* m : {&kTwinFirstMap, &kRowFirstMap}) {
        Expose out[8] = {};
        const char* labels[16] = {};
        const std::size_t en = tuya::exposes_from_dp_map(*m, out, 8, labels, 16);
        int modes = 0;
        for (std::size_t i = 0; i < en; ++i) if (out[i].name && std::strcmp(out[i].name, "mode") == 0) ++modes;
        check(en == 1 && modes == 1, "t16_twin_order: a derived expose list names the pair's key once");
    }
}

// The flag bits stay one bit each (the static_assert in dp_extra.hpp is the compile-time guard; this pins the value the tables carry).
void t16_flag_bits() {
    const std::uint16_t all[] = {tuya::kTuyaDpFlagInvertBool, tuya::kTuyaDpFlagInvertPosition, tuya::kTuyaDpFlagScheduleDay,
                                 tuya::kTuyaDpFlagBoolEnum, tuya::kTuyaDpFlagEnumBool, tuya::kTuyaDpFlagNumericLookup,
                                 tuya::kTuyaDpFlagSaswellSchedule, tuya::kTuyaDpFlagSigned8, tuya::kTuyaDpFlagSigned16,
                                 tuya::kTuyaDpFlagLookupFallback, tuya::kTuyaDpFlagText, tuya::kTuyaDpFlagDecodeOnly};
    std::uint32_t seen = 0;
    bool distinct = true;
    for (std::uint16_t f : all) { distinct = distinct && (f & (f - 1)) == 0 && (seen & f) == 0; seen |= f; }
    check(distinct, "t16_flag_bits: every TuyaDpMapEntry flag is its own bit, kTuyaDpFlagDecodeOnly included");
    const tuya::TuyaDpMapEntry twin = tuya::dp::lookup_twin(5, "k", nullptr, 0, TuyaDpType::Numeric);
    check((twin.flags & tuya::kTuyaDpFlagDecodeOnly) && (twin.flags & tuya::kTuyaDpFlagNumericLookup) && twin.type == TuyaDpType::Numeric,
          "t16_flag_bits: a Numeric twin is decode-only and a numeric lookup");
    const tuya::TuyaDpMapEntry etwin = tuya::dp::lookup_twin(5, "k", nullptr, 0, TuyaDpType::Enum);
    check((etwin.flags & tuya::kTuyaDpFlagDecodeOnly) && !(etwin.flags & tuya::kTuyaDpFlagNumericLookup) && etwin.type == TuyaDpType::Enum,
          "t16_flag_bits: an Enum twin is decode-only and no numeric lookup");
}

void t16_enum_label_twins() {
    t16_flag_bits();
    t16_enum_labels();
    t16_twins();
    t16_twin_order();
}

// ── Task 17: dataQuery on announce (rest) and the dataQuery poll ────
struct T17Fp { const char* model; const char* mfr; };

std::size_t t17_poll_rows(const PreparedDefinition& d) {
    std::size_t n = 0;
    for (std::size_t i = 0; d.config_steps && i < d.config_steps_count; ++i) n += is_poll_step(d.config_steps[i]);
    return n;
}

void t17_helper() {
    const ConfigStep s = tuya::data_query_poll_step(60, 3);
    check(s.op == ConfigStepOp::Callback && s.endpoint == 1 && s.cmd_id == 3 && s.flags == kStepFlagPoll && s.payload == nullptr &&
              s.payload_len == 0 && s.wait_ms == 60 && s.manu_code == 0 && is_poll_step(s),
          "t17_helper: data_query_poll_step(60, 3) is {Callback, ep 1, cb 3, kStepFlagPoll, interval 60 s}");
    check(tuya::kConfigStepsTuyaPoll10[0].wait_ms == 10 && tuya::kConfigStepsTuyaPoll60[0].wait_ms == 60 &&
              tuya::kConfigStepsTuyaPoll180[0].wait_ms == 180 && tuya::kConfigStepsTuyaPoll600[0].wait_ms == 600 &&
              tuya::kConfigStepsTuyaPollCount == 1 && tuya::kConfigCallbacksTuyaDataQueryCount == 1,
          "t17_helper: the shared poll lists carry 10 / 60 / 180 / 600 s");
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    check(tuya::config_cb_data_query(0x1234, 1, ctx) && r.cmds.size() == 1 && r.cmds[0].ep == 1 && r.cmds[0].cluster == 0xEF00 &&
              r.cmds[0].cmd == 0x03 && r.cmds[0].payload.empty() && r.cmds[0].manu == 0,
          "t17_helper: config_cb_data_query sends dataQuery (0xEF00 cmd 0x03, empty) on endpoint 1");
    check(tuya::config_cb_data_query(0x1234, 2, ctx) && r.cmds.size() == 2 && r.cmds[1].ep == 2,
          "t17_helper: config_cb_data_query sends to the step's endpoint");
    ctx.configure_cmd = nullptr;
    check(!tuya::config_cb_data_query(0x1234, 1, ctx) && r.cmds.size() == 2, "t17_helper: config_cb_data_query is false without configure_cmd");
    g_rec = nullptr;
    check(tuya::kConfigCallbacksTuyaDataQuery[0] == &tuya::config_cb_data_query, "t17_helper: the shared callback list is config_cb_data_query");
}

// z2m queryOnDeviceAnnounce: Announce sends exactly one dataQuery (t8_expect_query's checks; messages carry the Task 17 name).
void t17_expect_announce(const char* model, const char* mfr) {
    char who[96];
    std::snprintf(who, sizeof who, "t17_announce_poll: %s / %s", model, mfr);
    const PreparedDefinition* d = resolve(model, mfr);
    char what[192];
    std::snprintf(what, sizeof what, "%s resolves", who);
    check(d != nullptr, what);
    if (!d) return;
    std::snprintf(what, sizeof what, "%s has an on_event", who);
    check(d->on_event != nullptr, what);
    if (!d->on_event) return;
    const Rec a = t8_announce(*d, EventId::Announce);
    std::snprintf(what, sizeof what, "%s Announce sends exactly one dataQuery {ep 1, 0xEF00, cmd 0x03, empty}", who);
    check(a.cmds.size() == 1 && a.cmds[0].ep == 1 && a.cmds[0].cluster == 0xEF00 && a.cmds[0].cmd == 0x03 && a.cmds[0].payload.empty() &&
              a.cmds[0].manu == 0 && a.reads.empty() && a.binds.empty(), what);
    std::snprintf(what, sizeof what, "%s FirstSeen and Checkin send nothing", who);
    check(t8_announce(*d, EventId::FirstSeen).cmds.empty() && t8_announce(*d, EventId::Checkin).cmds.empty(), what);
}

void t17_expect_no_announce(const char* model, const char* mfr, const char* why) {
    const PreparedDefinition* d = resolve(model, mfr);
    char what[192];
    std::snprintf(what, sizeof what, "t17_announce_poll: %s / %s has no on_event (%s)", model, mfr, why);
    check(d && !d->on_event, what);
}

// A definition with one dataQuery poll row: a Callback of `interval_s` s whose callback (run the way the hub runs a poll: the step's
// endpoint, no configure_sleep) sends dataQuery; run_configure skips it and sends no dataQuery of its own.
void t17_expect_poll(const char* model, const char* mfr, std::uint16_t interval_s) {
    char who[96];
    std::snprintf(who, sizeof who, "t17_announce_poll: %s / %s", model, mfr);
    char what[256];
    const PreparedDefinition* d = resolve(model, mfr);
    std::snprintf(what, sizeof what, "%s resolves", who);
    check(d != nullptr, what);
    if (!d) return;
    std::snprintf(what, sizeof what, "%s has exactly one poll row (at most %zu allowed)", who, kPollRowsMax);
    check(t17_poll_rows(*d) == 1 && t17_poll_rows(*d) <= kPollRowsMax, what);
    const ConfigStep* st = nullptr;
    for (std::size_t i = 0; d->config_steps && i < d->config_steps_count; ++i)
        if (is_poll_step(d->config_steps[i])) st = &d->config_steps[i];
    if (!st) return;
    std::snprintf(what, sizeof what, "%s polls every %u s with a Callback on endpoint 1", who, unsigned(interval_s));
    check(st->op == ConfigStepOp::Callback && st->wait_ms == interval_s && st->wait_ms >= kPollMinS && st->endpoint == 1, what);
    std::snprintf(what, sizeof what, "%s poll callback exists", who);
    const bool cb_ok = d->config_callbacks && st->cmd_id < d->config_callbacks_count && d->config_callbacks[st->cmd_id];
    check(cb_ok, what);
    if (!cb_ok) return;
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    ctx.configure_sleep = nullptr;
    const bool sent = d->config_callbacks[st->cmd_id](0x1234, st->endpoint ? st->endpoint : 1, ctx);
    std::snprintf(what, sizeof what, "%s poll callback sends one dataQuery {ep 1, 0xEF00, cmd 0x03, empty}", who);
    check(sent && r.cmds.size() == 1 && r.cmds[0].ep == 1 && r.cmds[0].cluster == 0xEF00 && r.cmds[0].cmd == 0x03 &&
              r.cmds[0].payload.empty() && r.cmds[0].manu == 0 && r.reads.empty(), what);
    g_rec = nullptr;
    Rec c;
    RuntimeContext& cctx = rec_ctx(c);
    const bool ok = run_configure(*d, cctx);
    g_rec = nullptr;
    std::snprintf(what, sizeof what, "%s configure skips the poll row (no command sent, still succeeds)", who);
    check(ok && c.cmds.empty(), what);
}

void t17_announce() {
    // z2m tuyaBase({queryOnDeviceAnnounce: true}) (tuya.ts line in the header comment).
    t17_expect_announce("TS0601", "_TZE204_davzgqq0");                       // EAYCBM-Z-1P
    t17_expect_announce("TS020C", "_TZ3000_t17ts020c");                      // TS020C (zigbeeModel, any manufacturer)
    // TS0601_temperature_humidity_sensor_2, tuya.ts:4590-4606 (24 fingerprints)
    const char* const sensor2[] = {
        "_TZE200_yjjdcqsq", "_TZE284_9yapgbuv", "_TZE200_9yapgbuv", "_TZE200_utkemkbs", "_TZE204_utkemkbs", "_TZE284_utkemkbs",
        "_TZE204_9yapgbuv", "_TZE204_upagmta9", "_TZE200_cirvgep4", "_TZE204_d7lpruvi", "_TZE200_upagmta9", "_TZE204_yjjdcqsq",
        "_TZE204_jygvp6fk", "_TZE204_cirvgep4", "_TZE284_yjjdcqsq", "_TZE200_d7lpruvi", "_TZE284_hdyjyqjm", "_TZE284_d7lpruvi",
        "_TZE284_upagmta9", "_TZE204_ksz749x8", "_TZE204_1wnh8bqp", "_TZE284_1wnh8bqp", "_TZE284_ksz749x8", "_TZE204_kwi6bbk4"};
    for (const char* m : sensor2) t17_expect_announce("TS0601", m);
    // ZTH05Z (tuya.ts:4680-4691): every manufacturer but _TZE2841000000_qf5mzewi.
    for (const char* m : {"_TZE200_vvmbj46n", "_TZE284_vvmbj46n", "_TZE200_w6n8jeuu", "_TZE284_cwyqwqbf"}) t17_expect_announce("TS0601", m);
    t17_expect_announce("TS0601", "_TZE204_vw5ufrvc");                       // TS0601_air_quality_sensor_3
    t17_expect_announce("TS0601", "_TZE204_pkpfn9hc");                       // TS0601_co2_temperature_humidity_sensor
    t17_expect_announce("TS0601", "_TZE284_rfpyqax9");                       // Pro Line X10 (Tervix)
    t17_expect_announce("TS0601", "_TZE204_rfpyqax9");
    t17_expect_announce("TS0601", "_TZE200_ysm4dsb1");                       // RSH-HS06
    t17_expect_announce("TS0601", "_TZE200_v1jqz5cy");                       // BLE-YL01
    t17_expect_announce("TS0601", "_TZE200_d9mzkhoq");
    t17_expect_announce("TS0601", "_TZE284_roujjevx");                       // TS0601_smart_temperature_switch
    t17_expect_announce("TS0601", "_TZE284_rovbuqdo");                       // MS032Z
    // The shared defs keep their other models: the second definition in the air-quality file is not given the hook.
    const PreparedDefinition* aq2 = named("TS0601_air_quality_sensor_2");
    check(aq2 && !aq2->on_event, "t17_announce_poll: TS0601_air_quality_sensor_2 (no queryOnDeviceAnnounce in z2m) has no on_event");
    // z2m has none of these: PM2.5_airbox tuyaBase({dp: true}) :4960; TOWSMR1 / TO-Q-SYS-JZT / TOQCB2-80 / TO-Q-SA1 only poll.
    t17_expect_no_announce("TS0601", "_TZE284_it9utkro", "PM2.5_airbox tuyaBase({dp: true}), tuya.ts:4960");
    t17_expect_no_announce("TS0601", "_TZE284_kobbcyum", "TOWSMR1 only polls, tuya.ts:22470");
    t17_expect_no_announce("TS0601", "_TZE284_6ocnqlhn", "TO-Q-SYS-JZT only polls, tuya.ts:22743");
    t17_expect_no_announce("TS0601", "_TZE284_q22avxbv", "TOQCB2-80 only polls, tuya.ts:23724");
    t17_expect_no_announce("TS0601", "_TZE284_pglpvdar", "TO-Q-SA1 only polls, tuya.ts:27325");
    // ZTH05Z _TZE284_qf5mzewi shares one definition with _TZE2841000000_qf5mzewi, which z2m must NOT query (tuya.ts:4683-4691: battery
    // drain). The hub gives on_event no manufacturer name, so neither is queried (deferred: report).
    t17_expect_no_announce("TS0601", "_TZE2841000000_qf5mzewi", "z2m excludes it, tuya.ts:4691");
    t17_expect_no_announce("TS0601", "_TZE284_qf5mzewi", "same definition as the excluded _TZE2841000000_qf5mzewi");
}

void t17_poll() {
    for (const char* m : {"_TZE204_kobbcyum", "_TZE284_kobbcyum", "_TZE284_hecsejsb", "_TZE284_432zhuwe", "_TZE204_432zhuwe",
                          "_TZE284_s5vuaadg", "_TZE284_tuhfx7tf", "_TZE204_tuhfx7tf"})
        t17_expect_poll("TS0601", m, 10);                                    // TOWSMR1, queryIntervalSeconds: 10
    t17_expect_poll("TS0601", "_TZE284_6ocnqlhn", 10);                       // TO-Q-SYS-JZT, 10
    for (const char* m : {"_TZE284_q22avxbv", "_TZE204_q22avxbv", "_TZE204_mrffaamu", "_TZE204_tzreobvu", "_TZE284_mrffaamu",
                          "_TZE284_tzreobvu", "_TZE284_9xstqowh", "_TZE284_kv1nvirl", "_TZE284_lyqazpe6", "_TZE204_lyqazpe6"})
        t17_expect_poll("TS0601", m, 180);                                   // TOQCB2-80, 3 * 60
    for (const char* m : {"_TZE284_pglpvdar", "_TZE284_4hdbt6rn"}) t17_expect_poll("TS0601", m, 60);   // TO-Q-SA1, 60
    for (const char* m : {"_TZE200_v1jqz5cy", "_TZE200_d9mzkhoq"}) t17_expect_poll("TS0601", m, 600);  // BLE-YL01, 10 * 60 (backlight poll deferred)
    // A definition that only announces has no poll row: z2m sets no queryIntervalSeconds on it.
    for (const char* m : {"_TZE204_davzgqq0", "_TZE204_vw5ufrvc", "_TZE204_pkpfn9hc", "_TZE284_rfpyqax9", "_TZE200_ysm4dsb1",
                          "_TZE284_roujjevx", "_TZE284_rovbuqdo", "_TZE200_vvmbj46n", "_TZE204_cirvgep4"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char what[128];
        std::snprintf(what, sizeof what, "t17_announce_poll: %s announces only, no poll row", m);
        check(d && t17_poll_rows(*d) == 0, what);
    }
}

// SPM01V2.5 (tuya.ts:19351-19372 onEvent; setupSpm01v25Polling :800-813): a dataQuery on announce and every data_report_duration s
// (default 10, the hub's shortest); _TZE200_iwn0gpzz ignores dataQuery and gets sendDataPointEnum(35, 1) instead.
void t17_spm01v25() {
    struct Fp { const char* mfr; bool dp35; };
    for (const Fp f : {Fp{"_TZE204_iwn0gpzz", false}, Fp{"_TZE284_iwn0gpzz", false}, Fp{"_TZE200_iwn0gpzz", true}}) {
        char who[96];
        std::snprintf(who, sizeof who, "t17_spm01v25: %s", f.mfr);
        char what[256];
        const PreparedDefinition* d = resolve("TS0601", f.mfr);
        std::snprintf(what, sizeof what, "%s is SPM01V2.5", who);
        check(is(d, "SPM01V2.5"), what);
        if (!d) continue;
        if (f.dp35) {
            check(d->on_event != nullptr, "t17_spm01v25: _TZE200_iwn0gpzz has an on_event");
            if (d->on_event) {
                const Rec a = t8_announce(*d, EventId::Announce);
                const Bytes want = {0x00, 0x01, 35, 0x04, 0x00, 0x01, 0x01};   // seq 1, DP35, enum, 1 byte, value 1
                check(a.cmds.size() == 1 && a.cmds[0].ep == 1 && a.cmds[0].cluster == 0xEF00 && a.cmds[0].cmd == 0x00 &&
                          a.cmds[0].payload == want && a.cmds[0].manu == 0,
                      "t17_spm01v25: _TZE200_iwn0gpzz Announce sends DP35 enum 1 (dataRequest), not a dataQuery");
            }
        } else {
            t17_expect_announce("TS0601", f.mfr);
        }
        // The poll: one row, 10 s, callback sends the same query as the announce.
        std::snprintf(what, sizeof what, "%s has exactly one poll row, a Callback every 10 s", who);
        const ConfigStep* st = nullptr;
        for (std::size_t i = 0; d->config_steps && i < d->config_steps_count; ++i)
            if (is_poll_step(d->config_steps[i])) st = &d->config_steps[i];
        check(t17_poll_rows(*d) == 1 && st && st->op == ConfigStepOp::Callback && st->wait_ms == 10 && st->endpoint == 1, what);
        if (!st || !d->config_callbacks || st->cmd_id >= d->config_callbacks_count || !d->config_callbacks[st->cmd_id]) {
            check(false, "t17_spm01v25: poll callback exists");
            continue;
        }
        Rec r;
        RuntimeContext& ctx = rec_ctx(r);
        ctx.configure_sleep = nullptr;
        const bool sent = d->config_callbacks[st->cmd_id](0x1234, 1, ctx);
        g_rec = nullptr;
        if (f.dp35) {
            const Bytes want = {0x00, 0x01, 35, 0x04, 0x00, 0x01, 0x01};
            std::snprintf(what, sizeof what, "%s poll sends DP35 enum 1", who);
            check(sent && r.cmds.size() == 1 && r.cmds[0].cluster == 0xEF00 && r.cmds[0].cmd == 0x00 && r.cmds[0].payload == want, what);
        } else {
            std::snprintf(what, sizeof what, "%s poll sends dataQuery", who);
            check(sent && r.cmds.size() == 1 && r.cmds[0].cluster == 0xEF00 && r.cmds[0].cmd == 0x03 && r.cmds[0].payload.empty(), what);
        }
    }
    // SPM02 / SPM01 (other z2m models in the same file) get neither.
    const PreparedDefinition* spm02 = resolve("TS0601", "_TZE284_ves1ycwx");
    check(spm02 && !spm02->on_event && t17_poll_rows(*spm02) == 0, "t17_spm01v25: SPM02 (_TZE284_ves1ycwx) gets no announce and no poll");
}

void t17_announce_poll() {
    t17_helper();
    t17_announce();
    t17_poll();
    t17_spm01v25();
}

// ── Task 18: IAS zoneStatus on the remaining sensors ────────────────
const PreparedDefinition* t18_def(const char* model_id, const char* manu, const char* model, const char* who) {
    const PreparedDefinition* d = resolve(model_id, manu);
    if (!d || !is(d, model)) {
        char what[160];
        std::snprintf(what, sizeof what, "t18_ias_rest: %s resolves (%s / %s -> %s)", who, model_id, manu, d && d->model ? d->model : "nothing");
        check(false, what);
        return nullptr;
    }
    return d;
}
// The three frames z2m's `m.iasZoneAlarm` / `ias_*_alarm_1(_report)` read: command, attribute report, read response. `key` is the alarm
// key; `bits` is the zoneStatus the frame carries. what = "<who> <frame>".
struct T18Frame { const char* name; Bytes (*make)(std::uint16_t); };
const T18Frame kT18Frames[] = {{"status change", ias_change}, {"attribute report", ias_report}, {"read response", ias_read}};
bool t18_has_none(const DispatchResult& r, std::initializer_list<const char*> keys) {
    for (const char* k : keys)
        if (has(r, k)) return false;
    return true;
}
// One zoneStatus on every one of the three frames: the alarm key, tamper and battery_low as z2m's converter publishes them.
// tamper / battery_low: -1 = the key is not published, 0 / 1 = published with that value.
void t18_frames(const PreparedDefinition& d, const char* who, const char* key, std::uint16_t zs, bool alarm, int tamper, int battery_low,
                std::initializer_list<const T18Frame*> frames) {
    RuntimeContext& ctx = test_ctx();
    for (const T18Frame* f : frames) {
        char what[200];
        const DispatchResult r = zcl(d, 0x0500, f->make(zs), ctx);
        std::snprintf(what, sizeof what, "t18_ias_rest: %s %s 0x%04X -> %s %s", who, f->name, zs, key, alarm ? "true" : "false");
        check(b_is(r, key, alarm), what);
        std::snprintf(what, sizeof what, "t18_ias_rest: %s %s 0x%04X -> tamper %s", who, f->name, zs, tamper < 0 ? "not published" : tamper ? "true" : "false");
        check(tamper < 0 ? !has(r, "tamper") : b_is(r, "tamper", tamper != 0), what);
        std::snprintf(what, sizeof what, "t18_ias_rest: %s %s 0x%04X -> battery_low %s", who, f->name, zs,
                      battery_low < 0 ? "not published" : battery_low ? "true" : "false");
        check(battery_low < 0 ? !has(r, "battery_low") : b_is(r, "battery_low", battery_low != 0), what);
    }
}
const T18Frame* const kAll3[] = {&kT18Frames[0], &kT18Frames[1], &kT18Frames[2]};
// All three frames: zoneStatus bits 0 / 2 / 3 set and clear.
void t18_all3(const PreparedDefinition& d, const char* who, const char* key, bool invert, bool tamper, bool battery_low) {
    const std::initializer_list<const T18Frame*> all = {kAll3[0], kAll3[1], kAll3[2]};
    t18_frames(d, who, key, 0x0001, !invert, tamper ? 0 : -1, battery_low ? 0 : -1, all);
    t18_frames(d, who, key, 0x0000, invert, tamper ? 0 : -1, battery_low ? 0 : -1, all);
    t18_frames(d, who, key, 0x0004, invert, tamper ? 1 : -1, battery_low ? 0 : -1, all);
    t18_frames(d, who, key, 0x0008, invert, tamper ? 0 : -1, battery_low ? 1 : -1, all);
    t18_frames(d, who, key, 0x000D, !invert, tamper ? 1 : -1, battery_low ? 1 : -1, all);
}

// TS0203_1 (tuya.ts:4388): fz ias_contact_alarm_1 + battery + ias_contact_alarm_1_report: contact = !bit 0, tamper, battery_low.
void t18_ts0203_1() {
    const PreparedDefinition* d = t18_def("TS0203", "_TZ3210_jowhpxop", "TS0203_1", "TS0203_1");
    if (!d) return;
    t18_all3(*d, "TS0203_1", "contact", true, true, true);
    RuntimeContext& ctx = test_ctx();
    const DispatchResult dr = zcl(*d, 0x0500, {0x18, ++g_ias_tsn, 0x0B, 0x02, 0x00}, ctx);
    check(t18_has_none(dr, {"contact", "tamper", "battery_low"}), "t18_ias_rest: TS0203_1 Default Response gives no state");
}

// C3007 (tuya.ts:4401): m.iasZoneAlarm({zoneType: "pressure", zoneAttributes: ["alarm_1", "battery_low"]}): pressure = bit 0 (not
// inverted), battery_low = bit 3, no tamper, on all three frames.
void t18_c3007() {
    const PreparedDefinition* d = t18_def("TS0203", "_TZ3000_pjb1ua0m", "C3007", "C3007");
    if (!d) return;
    t18_all3(*d, "C3007", "pressure", false, false, true);
}

// TS020C (tuya.ts:3459): fromZigbee [fz.ias_occupancy_alarm_1, fz.battery, ...]: the status change command only (fromZigbee.ts:1227-1238).
void t18_ts020c() {
    const PreparedDefinition* d = t18_def("TS020C", "_TZ3210_t18ts020c", "TS020C", "TS020C");
    if (!d) return;
    t18_frames(*d, "TS020C", "occupancy", 0x0005, true, 1, 0, {&kT18Frames[0]});
    t18_frames(*d, "TS020C", "occupancy", 0x0008, false, 0, 1, {&kT18Frames[0]});
    RuntimeContext& ctx = test_ctx();
    const DispatchResult rep = zcl(*d, 0x0500, ias_report(0x0001), ctx);
    check(!has(rep, "occupancy"), "t18_ias_rest: TS020C a zoneStatus attribute report publishes no occupancy (z2m ias_occupancy_alarm_1 is the command only)");
    check(find_expose(*d, "action") != nullptr, "t18_ias_rest: TS020C keeps its exposes (the expose list is Task 53's)");
}

// TS0202_3 (tuya.ts:5920): fz ias_occupancy_alarm_1 + battery + ias_occupancy_alarm_1_report; exposes occupancy, battery_low, battery, tamper.
void t18_ts0202_3() {
    const PreparedDefinition* d = t18_def("TS0202", "_TYZB01_vwqnz1sn", "TS0202_3", "TS0202_3");
    if (!d) return;
    t18_all3(*d, "TS0202_3", "occupancy", false, true, true);
    check(binary_state(*d, "occupancy") && !find_expose(*d, "alarm") && binary_state(*d, "tamper") && binary_state(*d, "battery_low") &&
          find_expose(*d, "battery"), "t18_ias_rest: TS0202_3 exposes occupancy (Binary, State) instead of alarm, with tamper, battery_low, battery");
    RuntimeContext& ctx = test_ctx();
    check(!has(zcl(*d, 0x0500, ias_report(0x0001), ctx), "alarm"), "t18_ias_rest: TS0202_3 publishes no `alarm`");
}

// RH3040 (tuya.ts:14715): fz battery + ias_occupancy_alarm_1 (the command); the attribute path the old generic decoder gave it stays, as
// `occupancy`. Exposes occupancy, battery_low, tamper, battery.
void t18_rh3040() {
    const PreparedDefinition* d = t18_def("RH3040", "_TZ3000_t18rh3040", "RH3040", "RH3040");
    if (!d) return;
    t18_all3(*d, "RH3040", "occupancy", false, true, true);
    check(binary_state(*d, "occupancy") && !find_expose(*d, "alarm") && binary_state(*d, "tamper") && binary_state(*d, "battery_low") &&
          find_expose(*d, "battery"), "t18_ias_rest: RH3040 exposes occupancy (Binary, State) instead of alarm, with tamper, battery_low, battery");
    RuntimeContext& ctx = test_ctx();
    check(!has(zcl(*d, 0x0500, ias_change(0x0001), ctx), "alarm"), "t18_ias_rest: RH3040 publishes no `alarm`");
}

// IH012-RT01 (tuya.ts:6057): m.iasZoneAlarm({zoneType: "occupancy", zoneAttributes: ["alarm_1", "battery_low"]}): occupancy and battery_low
// on the command, an attribute report and a read response, no tamper there; plus fzLocal.ZM35HQ_attr (:6063, :2445-2447 =
// ias_occupancy_alarm_1_report), which publishes `tamper` (bit 2) on a zoneStatus report / read response only (fix round 1).
void t18_ih012_rt01() {
    const PreparedDefinition* d = t18_def("TS0202", "_TZ3000_mcxw5ehu", "IH012-RT01", "IH012-RT01");
    if (!d) return;
    struct Z { std::uint16_t zs; bool occupancy; int tamper; int battery_low; };
    for (const Z z : {Z{0x0001, true, 0, 0}, Z{0x0000, false, 0, 0}, Z{0x0004, false, 1, 0}, Z{0x0008, false, 0, 1}, Z{0x000D, true, 1, 1}}) {
        t18_frames(*d, "IH012-RT01", "occupancy", z.zs, z.occupancy, -1, z.battery_low, {&kT18Frames[0]});                 // command: no tamper
        t18_frames(*d, "IH012-RT01", "occupancy", z.zs, z.occupancy, z.tamper, z.battery_low, {&kT18Frames[1], &kT18Frames[2]});   // report / read: tamper
    }
}

// IH012-RT02 (tuya.ts:6086) and ZM-35H-Q (:6039): fz ias_occupancy_alarm_1 (command) + fzLocal.ZM35HQ_attr (:2439-2458), whose zoneStatus
// branch is ias_occupancy_alarm_1_report: occupancy, tamper, battery_low; sensitivity / keep_time from the same frame.
void t18_zm35hq_attr() {
    struct Fp { const char* mfr; const char* model; };
    for (const Fp f : {Fp{"_TZ3000_o4mkahkc", "IH012-RT02"}, Fp{"_TZ3040_fwxuzcf4", "ZM-35H-Q"}, Fp{"_TZ3040_msl6wxk9", "ZM-35H-Q"}}) {
        char who[64];
        std::snprintf(who, sizeof who, "%s (%s)", f.model, f.mfr);
        const PreparedDefinition* d = t18_def("TS0202", f.mfr, f.model, who);
        if (!d) continue;
        t18_all3(*d, who, "occupancy", false, true, true);
        // ZM35HQ_attr in one frame: zoneStatus 0x0005 + currentZoneSensitivityLevel (0x0013) 2 -> occupancy, tamper and sensitivity "high".
        RuntimeContext& ctx = test_ctx();
        const DispatchResult r = zcl(*d, 0x0500, {0x18, ++g_ias_tsn, 0x0A, 0x02, 0x00, 0x19, 0x05, 0x00, 0x13, 0x00, 0x20, 0x02}, ctx);
        char what[200];
        std::snprintf(what, sizeof what, "t18_ias_rest: %s one report with zoneStatus and sensitivity -> occupancy, tamper and sensitivity high", who);
        check(b_is(r, "occupancy", true) && b_is(r, "tamper", true) && s_is(r, "sensitivity", "high"), what);
    }
}

// RB-SRAIN01 (tuya.ts:6209): m.iasZoneAlarm({zoneType: "rain", zoneAttributes: ["alarm_1"]}): `rain` = bit 0 on all three frames, nothing else.
void t18_rb_srain01() {
    for (const char* mfr : {"_TZ3210_p68kms0l", "_TZ3210_tgvtvdoc"}) {
        char who[64];
        std::snprintf(who, sizeof who, "RB-SRAIN01 (%s)", mfr);
        const PreparedDefinition* d = resolve("TS0207", mfr);
        if (!d || !find_expose(*d, "rain_intensity")) { char w[120]; std::snprintf(w, sizeof w, "t18_ias_rest: %s resolves to the rain sensor", who); check(false, w); continue; }
        t18_all3(*d, who, "rain", false, false, false);
        check(binary_state(*d, "rain"), "t18_ias_rest: RB-SRAIN01 exposes rain (Binary, State)");
    }
}

// AY-204Z (tuya.ts:17823): m.iasZoneAlarm({zoneType: "occupancy", zoneAttributes: ["alarm_1", "tamper", "battery_low"]}).
void t18_ay204z() {
    const PreparedDefinition* d = t18_def("AY-204Z", "AOYAN", "AY-204Z", "AY-204Z");
    if (!d) return;
    t18_all3(*d, "AY-204Z", "occupancy", false, true, true);
}

// ZG-101Z (tuya.ts:22315): m.iasZoneAlarm({zoneType: "generic", zoneAttributes: ["battery_low"]}): `battery_low` = bit 3 and nothing else.
void t18_zg101z() {
    struct Fp { const char* model_id; const char* mfr; };
    for (const Fp f : {Fp{"TS0601", "_TZE200_nojsjtj2"}, Fp{"TS0601", "_TZE200_vrcfo4i0"}, Fp{"ZG-101Z", "_TZ3000_t18zg101z"}}) {
        char who[64];
        std::snprintf(who, sizeof who, "ZG-101Z (%s / %s)", f.model_id, f.mfr);
        const PreparedDefinition* d = t18_def(f.model_id, f.mfr, "ZG-101Z", who);
        if (!d) continue;
        RuntimeContext& ctx = test_ctx();
        for (const T18Frame& fr : kT18Frames) {
            char what[200];
            DispatchResult r = zcl(*d, 0x0500, fr.make(0x0008), ctx);
            std::snprintf(what, sizeof what, "t18_ias_rest: %s %s 0x0008 -> battery_low true, nothing else", who, fr.name);
            check(b_is(r, "battery_low", true) && t18_has_none(r, {"tamper", "alarm", "occupancy", "sos"}), what);
            r = zcl(*d, 0x0500, fr.make(0x0007), ctx);
            std::snprintf(what, sizeof what, "t18_ias_rest: %s %s 0x0007 -> battery_low false, no alarm or tamper", who, fr.name);
            check(b_is(r, "battery_low", false) && t18_has_none(r, {"tamper", "alarm", "occupancy", "sos"}), what);
        }
        check(binary_state(*d, "battery_low") && find_expose(*d, "action"), "t18_ias_rest: ZG-101Z exposes battery_low (Binary, State) next to action");
    }
}

// MTD085-ZB (tuya.ts:25270): fromZigbee [fz.ias_occupancy_alarm_1, fz.ias_occupancy_alarm_1_report]: occupancy, tamper, battery_low.
void t18_mtd085zb() {
    for (const char* mfr : {"_TZ321C_fkzihax8", "_TZ321C_4slreunp"}) {
        char who[64];
        std::snprintf(who, sizeof who, "MTD085-ZB (%s)", mfr);
        const PreparedDefinition* d = resolve("TS0225", mfr);
        if (!d || !find_expose(*d, "target_distance")) { char w[120]; std::snprintf(w, sizeof w, "t18_ias_rest: %s resolves to the radar", who); check(false, w); continue; }
        t18_all3(*d, who, "occupancy", false, true, true);
        check(binary_state(*d, "occupancy"), "t18_ias_rest: MTD085-ZB exposes occupancy (Binary, State)");
    }
}

// HS206Z (tuya.ts:26962), HS207Z (:27013): fz ias_occupancy_alarm_1 + _report. HS208Z (:27118): iasZoneAlarm alarm_1 only. HS209Z (:27215):
// iasZoneAlarm alarm_1 + battery_low.
void t18_hs20xz() {
    if (const PreparedDefinition* d = t18_def("TS0202", "_TZD200_rdbronta", "HS206Z", "HS206Z")) t18_all3(*d, "HS206Z", "occupancy", false, true, true);
    if (const PreparedDefinition* d = t18_def("HS206Z", "_TZ3000_t18hs206z", "HS206Z", "HS206Z (model id only)")) t18_all3(*d, "HS206Z (model id only)", "occupancy", false, true, true);
    if (const PreparedDefinition* d = t18_def("TS0202", "_TZD200_8sql5jcj", "HS207Z", "HS207Z")) t18_all3(*d, "HS207Z", "occupancy", false, true, true);
    if (const PreparedDefinition* d = t18_def("TS0202", "_TZD200_sjjp9bti", "HS208Z", "HS208Z")) t18_all3(*d, "HS208Z", "occupancy", false, false, false);
    if (const PreparedDefinition* d = t18_def("TS0202", "_TZD200_bgjlfsuy", "HS209Z", "HS209Z")) t18_all3(*d, "HS209Z", "occupancy", false, false, true);
}

// TS0210 (tuya.ts:16291): fz battery + ias_vibration_alarm_1_with_timeout (fromZigbee.ts:1084-1113, command only): vibration = bit 0, tamper,
// battery_low, `vibration` false 90 s later (the hub's def option vibration_timeout, as Aqara DJT11LM). tz TS0210_sensitivity (tuya.ts:1708):
// toNumber(value) written to ssIasZone currentZoneSensitivityLevel (0x0013, uint8), exposed Numeric 0..50 StateSet.
void t18_ts0210() {
    const PreparedDefinition* d = t18_def("TS0210", "_TZ3000_t18ts0210", "TS0210", "TS0210");
    if (!d) return;
    t18_frames(*d, "TS0210", "vibration", 0x0001, true, 0, 0, {&kT18Frames[0]});
    t18_frames(*d, "TS0210", "vibration", 0x000D, true, 1, 1, {&kT18Frames[0]});
    t18_frames(*d, "TS0210", "vibration", 0x0000, false, 0, 0, {&kT18Frames[0]});
    RuntimeContext& ctx = test_ctx();
    check(!has(zcl(*d, 0x0500, ias_report(0x0001), ctx), "vibration"), "t18_ias_rest: TS0210 a zoneStatus attribute report publishes no vibration (z2m: command only)");
    check(d->vibration_timeout == 90, "t18_ias_rest: TS0210 vibration_timeout 90 s (z2m default, fromZigbee.ts:1090)");
    const Expose* vib = find_expose(*d, "vibration");
    const Expose* sens = find_expose(*d, "sensitivity");
    check(vib && vib->type == ExposeType::Binary && vib->access == Access::State, "t18_ias_rest: TS0210 exposes vibration (Binary, State)");
    check(sens && sens->type == ExposeType::Numeric && sens->access == Access::StateSet && expose_min(*sens) == 0 && expose_max(*sens) == 50,
          "t18_ias_rest: TS0210 exposes sensitivity (Numeric, StateSet, 0..50)");
    check(find_expose(*d, "battery") && find_expose(*d, "voltage"), "t18_ias_rest: TS0210 keeps battery and voltage");
    check(has(zcl(*d, 0x0001, {0x18, ++g_ias_tsn, 0x0A, 0x21, 0x00, 0x20, 0xC8}, ctx), "battery"), "t18_ias_rest: TS0210 still decodes genPowerCfg battery");
    // Writes: the number as given (a numeric string too, parseFloat); a word or a Bool is not a number (z2m throws).
    bytes_are(encode(*d, "sensitivity", uval(25), ctx), {0x10, 0x00, 0x02, 0x13, 0x00, 0x20, 25}, "t18_ias_rest: TS0210 sensitivity 25 -> ssIasZone 0x0013 u8 25");
    bytes_are(encode(*d, "sensitivity", ival(0), ctx), {0x10, 0x00, 0x02, 0x13, 0x00, 0x20, 0}, "t18_ias_rest: TS0210 sensitivity 0 -> ssIasZone 0x0013 u8 0");
    bytes_are(encode(*d, "sensitivity", uval(50), ctx), {0x10, 0x00, 0x02, 0x13, 0x00, 0x20, 50}, "t18_ias_rest: TS0210 sensitivity 50 -> ssIasZone 0x0013 u8 50");
    bytes_are(encode(*d, "sensitivity", str("12"), ctx), {0x10, 0x00, 0x02, 0x13, 0x00, 0x20, 12}, "t18_ias_rest: TS0210 sensitivity \"12\" -> ssIasZone 0x0013 u8 12");
    check(!encode(*d, "sensitivity", str("high"), ctx).ok, "t18_ias_rest: TS0210 sensitivity \"high\" is refused (z2m toNumber throws)");
    check(!encode(*d, "sensitivity", bval(true), ctx).ok, "t18_ias_rest: TS0210 sensitivity Bool is refused");
    check(!encode(*d, "sensitivity", uval(300), ctx).ok, "t18_ias_rest: TS0210 sensitivity 300 is outside uint8, refused");
}

void t18_ias_rest() {
    t18_ts0203_1();
    t18_c3007();
    t18_ts020c();
    t18_ts0202_3();
    t18_rh3040();
    t18_ih012_rt01();
    t18_zm35hq_attr();
    t18_rb_srain01();
    t18_ay204z();
    t18_zg101z();
    t18_mtd085zb();
    t18_hs20xz();
    t18_ts0210();
}

// ── Task 19: scene remotes — TSN dedupe, action lists, own battery ──
// z2m utils.hasAlreadyProcessedMessage (lib/utils.ts:107-160): a frame whose ZCL transaction number this endpoint sent in the last 10 s is
// dropped (store key `<ieee>-<endpoint id>`, so per device and endpoint, not per cluster or command; five numbers, a duplicate does not
// re-arm its 10 s; meta.publishDuplicateTransaction turns it off). Every fz.command_* of fromZigbee.ts:1311-1760 and the m.commands*
// extends (lib/modernExtend.ts:769, :1756, :2767) start with it.
std::uint32_t g_t19_now = 0;
std::uint32_t t19_now() { return g_t19_now; }
// A context whose device store is `st` (device 0) and whose clock is g_t19_now.
RuntimeContext& t19_ctx(RuntimeStore<1>& st) {
    RuntimeContext& c = test_ctx();
    c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0; c.now_ms = t19_now;
    return c;
}
// A cluster-specific command from the device (frame control 0x01), as the remotes send them.
Bytes t19_cmd(std::uint8_t tsn, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload = {}) {
    Bytes f = {0x01, tsn, cmd};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
// `zcl` from endpoint `ep`.
DispatchResult t19_send(const PreparedDefinition& d, std::uint16_t cluster, std::uint8_t ep, const Bytes& frame, RuntimeContext& ctx) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 200;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "t19_remotes: a frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}

// One row per generic command converter: the frame that reaches it and the action z2m publishes for it.
struct T19Conv { const char* name; const FzConverter* fz; std::uint16_t cluster; std::uint8_t cmd; Bytes payload; const char* action; };
const std::vector<T19Conv>& t19_convs() {
    using namespace generic;
    static const std::vector<T19Conv> v = {
        {"kFzCommandOn", &kFzCommandOn, 0x0006, 0x01, {}, "on"},
        {"kFzCommandOff", &kFzCommandOff, 0x0006, 0x00, {}, "off"},
        {"kFzCommandOffWithEffect", &kFzCommandOffWithEffect, 0x0006, 0x40, {0x00, 0x00}, "off"},
        {"kFzCommandToggle", &kFzCommandToggle, 0x0006, 0x02, {}, "toggle"},
        {"kFzCommandMoveToLevel", &kFzCommandMoveToLevel, 0x0008, 0x00, {0x80, 0x0A, 0x00}, "brightness_move_to_level"},
        {"kFzCommandMoveToLevelWithOnOff", &kFzCommandMoveToLevelWithOnOff, 0x0008, 0x04, {0x80, 0x0A, 0x00}, "brightness_move_to_level"},
        {"kFzCommandMove", &kFzCommandMove, 0x0008, 0x01, {0x00, 0x32}, "brightness_move_up"},
        {"kFzCommandMoveWithOnOff", &kFzCommandMoveWithOnOff, 0x0008, 0x05, {0x01, 0x32}, "brightness_move_down"},
        {"kFzCommandStep", &kFzCommandStep, 0x0008, 0x02, {0x00, 0x20, 0x0A, 0x00}, "brightness_step_up"},
        {"kFzCommandStepWithOnOff", &kFzCommandStepWithOnOff, 0x0008, 0x06, {0x01, 0x20, 0x0A, 0x00}, "brightness_step_down"},
        {"kFzCommandStop", &kFzCommandStop, 0x0008, 0x03, {}, "brightness_stop"},
        {"kFzCommandStopWithOnOff", &kFzCommandStopWithOnOff, 0x0008, 0x07, {}, "brightness_stop"},
        {"kFzCommandMoveToHue", &kFzCommandMoveToHue, 0x0300, 0x00, {0x40, 0x00, 0x0A, 0x00}, "move_to_hue"},
        {"kFzCommandMoveHue", &kFzCommandMoveHue, 0x0300, 0x01, {0x01, 0x32}, "hue_move"},
        {"kFzCommandStepHue", &kFzCommandStepHue, 0x0300, 0x02, {0x01, 0x05, 0x0A}, "color_hue_step_up"},
        {"kFzCommandMoveToSaturation", &kFzCommandMoveToSaturation, 0x0300, 0x03, {0x80, 0x0A, 0x00}, "move_to_saturation"},
        {"kFzCommandStepSaturation", &kFzCommandStepSaturation, 0x0300, 0x05, {0x01, 0x05, 0x0A}, "color_saturation_step_up"},
        {"kFzCommandMoveToHueAndSaturation", &kFzCommandMoveToHueAndSaturation, 0x0300, 0x06, {0x7F, 0xFE, 0x07, 0x00}, "move_to_hue_and_saturation"},
        {"kFzCommandMoveToColor", &kFzCommandMoveToColor, 0x0300, 0x07, {0x00, 0x40, 0x00, 0x20, 0x0A, 0x00}, "color_move"},
        {"kFzCommandMoveToColorTemp", &kFzCommandMoveToColorTemp, 0x0300, 0x0A, {0x72, 0x01, 0x0A, 0x00}, "color_temperature_move"},
        {"kFzCommandEnhancedMoveToHueAndSat", &kFzCommandEnhancedMoveToHueAndSat, 0x0300, 0x43, {0x00, 0x80, 0xFE, 0x0A, 0x00},
         "enhanced_move_to_hue_and_saturation"},
        {"kFzCommandColorLoopSet", &kFzCommandColorLoopSet, 0x0300, 0x44, {0x07, 0x01, 0x00, 0x1E, 0x00, 0x00, 0x00}, "color_loop_set"},
        {"kFzCommandStopMoveStep", &kFzCommandStopMoveStep, 0x0300, 0x47, {}, "stop_move_step"},
        {"kFzCommandMoveColorTemperature", &kFzCommandMoveColorTemperature, 0x0300, 0x4B, {0x01, 0x32, 0x00, 0x00, 0x00, 0xFF, 0x00}, "color_temperature_move_up"},
        {"kFzCommandStepColorTemp", &kFzCommandStepColorTemp, 0x0300, 0x4C, {0x01, 0x0A, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x00}, "color_temperature_step_up"},
        {"kFzCommandSceneAdd", &kFzCommandSceneAdd, 0x0005, 0x00, {0x00, 0x00, 0x01, 0x0A, 0x00, 0x00}, "add"},
        {"kFzCommandSceneRemove", &kFzCommandSceneRemove, 0x0005, 0x02, {0x00, 0x00, 0x01}, "remove"},
        {"kFzCommandSceneRemoveAll", &kFzCommandSceneRemoveAll, 0x0005, 0x03, {0x00, 0x00}, "remove_all"},
        {"kFzCommandStore", &kFzCommandStore, 0x0005, 0x04, {0x00, 0x00, 0x01}, "store_1"},
        {"kFzCommandRecall", &kFzCommandRecall, 0x0005, 0x05, {0x00, 0x00, 0x02}, "recall_2"},
        {"kFzCommandCoverOpen", &kFzCommandCoverOpen, 0x0102, 0x00, {}, "open"},
        {"kFzCommandCoverClose", &kFzCommandCoverClose, 0x0102, 0x01, {}, "close"},
        {"kFzCommandCoverStop", &kFzCommandCoverStop, 0x0102, 0x02, {}, "stop"},
    };
    return v;
}

// Every generic command converter, on a bare definition: the same number from the same endpoint twice in 10 s is one action (z2m
// hasAlreadyProcessedMessage), a new number is another, the same number from another endpoint is another (key `<ieee>-<endpoint>`), and
// the number is free again after 10 s. Without a device store (a host with none) nothing is dropped.
void t19_dedupe_one(const T19Conv& c) {
    const FzConverter* const fz[] = {c.fz};
    PreparedDefinition d{};
    d.model = "t19-generic"; d.from_zigbee = fz; d.from_zigbee_count = 1;
    RuntimeStore<1> st{};
    g_t19_now = 50000;
    // The payload is part of the frame: build it per call.
    auto frame = [&](std::uint8_t tsn) { Bytes f = {0x01, tsn, c.cmd}; f.insert(f.end(), c.payload.begin(), c.payload.end()); return f; };
    auto go = [&](std::uint8_t ep, std::uint8_t tsn) {
        RuntimeContext& ctx = t19_ctx(st);
        return t19_send(d, c.cluster, ep, frame(tsn), ctx);
    };
    char what[160];
    DispatchResult r = go(1, 7);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 7 -> action %s", c.name, c.action);
    check(s_is(r, "action", c.action), what);
    r = go(1, 7);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 7 again (same endpoint, 0 s) -> no action", c.name);
    check(!has(r, "action"), what);
    r = go(1, 8);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 8 -> a second action", c.name);
    check(s_is(r, "action", c.action), what);
    r = go(2, 7);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 7 from endpoint 2 -> action (the key is device + endpoint)", c.name);
    check(s_is(r, "action", c.action), what);
    r = go(1, 7);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 7 again after endpoint 2 sent it -> still no action", c.name);
    check(!has(r, "action"), what);
    g_t19_now += 10001;
    r = go(1, 7);
    std::snprintf(what, sizeof what, "t19_dedupe: %s TSN 7 after 10 s -> action again", c.name);
    check(s_is(r, "action", c.action), what);
    // No store: every frame goes through.
    RuntimeContext& bare = test_ctx();
    check(s_is(t19_send(d, c.cluster, 1, frame(9), bare), "action", c.action) && s_is(t19_send(d, c.cluster, 1, frame(9), bare), "action", c.action),
          "t19_dedupe: a host without a device store drops nothing");
}
void t19_dedupe() {
    for (const T19Conv& c : t19_convs()) t19_dedupe_one(c);
    // meta.publishDuplicateTransaction (utils.ts:108): the filter is off.
    const FzConverter* const fz[] = {&generic::kFzCommandOn};
    PreparedDefinition d{};
    d.model = "t19-generic-dup"; d.from_zigbee = fz; d.from_zigbee_count = 1; d.publish_duplicate_transaction = true;
    RuntimeStore<1> st{};
    g_t19_now = 90000;
    RuntimeContext& c1 = t19_ctx(st);
    check(s_is(t19_send(d, 0x0006, 1, t19_cmd(7, 0x01), c1), "action", "on"), "t19_dedupe: publishDuplicateTransaction TSN 7 -> on");
    RuntimeContext& c2 = t19_ctx(st);
    check(s_is(t19_send(d, 0x0006, 1, t19_cmd(7, 0x01), c2), "action", "on"), "t19_dedupe: publishDuplicateTransaction TSN 7 again -> on again");
}

// ── Definitions ─────────────────────────────────────────────────────
const char* const kT19Ts004fActions[] = {
    "on", "off", "brightness_step_up", "brightness_step_down", "brightness_move_up", "brightness_move_down", "color_temperature_step_up",
    "color_temperature_step_down", "brightness_stop", "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold", "3_single", "3_double",
    "3_hold", "4_single", "4_double", "4_hold"};
// "<n>_single", "<n>_double", "<n>_hold" for n = 1..buttons, z2m's order (tuya.ts:9041).
std::vector<std::string> t19_buttons(int buttons) {
    std::vector<std::string> v;
    for (int n = 1; n <= buttons; ++n)
        for (const char* c : {"single", "double", "hold"}) v.push_back(std::to_string(n) + "_" + c);
    return v;
}
bool t19_action_is(const PreparedDefinition& d, const char* who, const std::vector<std::string>& want) {
    const Expose* a = find_expose(d, "action");
    char what[160];
    std::snprintf(what, sizeof what, "t19_remotes: %s exposes `action` as an Enum (State)", who);
    if (!a || a->type != ExposeType::Enum || a->access != Access::State) { check(false, what); return false; }
    bool same = a->enum_count == want.size();
    for (std::size_t i = 0; same && i < want.size(); ++i) same = a->enum_values[i] && want[i] == a->enum_values[i];
    std::snprintf(what, sizeof what, "t19_remotes: %s `action` lists %zu values in z2m's order", who, want.size());
    if (!same && a->enum_count) {
        std::printf("  %s: got %u:", who, static_cast<unsigned>(a->enum_count));
        for (std::size_t i = 0; i < a->enum_count; ++i) std::printf(" %s", a->enum_values[i]);
        std::printf("\n");
    }
    check(same, what);
    return same;
}
bool t19_has_fz(const PreparedDefinition& d, const FzConverter* fz) {
    for (std::size_t i = 0; i < d.from_zigbee_count; ++i)
        if (d.from_zigbee[i] == fz) return true;
    return false;
}
bool t19_report_of(const PreparedDefinition& d, std::uint16_t cluster) {
    for (std::size_t i = 0; i < d.reports_count; ++i)
        if (d.reports[i].cluster_id == cluster) return true;
    return false;
}
// The battery of a remote whose z2m definition is `fz.battery` + `e.battery()` (+ `e.battery_voltage()`), no reporting (#8072): the
// definition decodes genPowerCfg itself and exposes the battery, so the hub's genPowerCfg supplement (zhc_adapter_fallback.cpp
// base_handles_cluster: a genPowerCfg binding, a genPowerCfg fz converter or a battery / voltage expose) adds nothing; it has no
// genPowerCfg bind and no report.
void t19_battery_no_reporting(const PreparedDefinition& d, const char* who, bool voltage) {
    char what[200];
    const Expose* b = find_expose(d, "battery");
    std::snprintf(what, sizeof what, "t19_remotes: %s exposes battery (Numeric %% 0..100, State, diagnostic)", who);
    check(b && b->type == ExposeType::Numeric && b->access == Access::State && b->unit && std::strcmp(b->unit, "%") == 0 &&
          b->category == ExposeCategory::Diagnostic && expose_min(*b) == 0 && expose_max(*b) == 100, what);
    const Expose* v = find_expose(d, "voltage");
    std::snprintf(what, sizeof what, "t19_remotes: %s %s a voltage expose (z2m %s)", who, voltage ? "has" : "has no", voltage ? "e.battery_voltage()" : "e.battery() only");
    check(voltage ? (v && v->type == ExposeType::Numeric && v->unit && std::strcmp(v->unit, "mV") == 0 && v->category == ExposeCategory::Diagnostic) : !v, what);
    std::snprintf(what, sizeof what, "t19_remotes: %s decodes genPowerCfg itself (kFzBattery)", who);
    check(t19_has_fz(d, &generic::kFzBattery), what);
    std::snprintf(what, sizeof what, "t19_remotes: %s binds no genPowerCfg and reports nothing (z2m #8072)", who);
    check(!bound_to(d, 0x0001) && d.reports_count == 0 && !t19_report_of(d, 0x0001), what);
    // A battery report decodes: 0x0021 = 180 half-percent -> 90 %.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = t19_send(d, 0x0001, 1, {0x18, 0x31, 0x0A, 0x21, 0x00, 0x20, 180}, ctx);
    std::snprintf(what, sizeof what, "t19_remotes: %s genPowerCfg 0x0021 = 180 -> battery 90", who);
    check(f_of(r, "battery") == 90.0, what);
}
// z2m configure = tuya.configureMagicPacket (tuya.ts:8975 and the like): the genBasic read goes out once, on endpoint 1.
void t19_magic(const PreparedDefinition& d, const char* who) {
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    const bool ok = run_configure(d, ctx);
    g_rec = nullptr;
    char what[160];
    std::snprintf(what, sizeof what, "t19_remotes: %s configure reads the Tuya magic packet once (genBasic, endpoint 1)", who);
    int packets = 0;
    for (const Sent& s : r.reads) if (s.ep == 1 && s.cluster == 0x0000 && s.payload == kT11Magic && s.manu == 0) ++packets;
    check(ok && packets == 1, what);
    std::snprintf(what, sizeof what, "t19_remotes: %s configure sends no genPowerCfg bind", who);
    bool bat = false;
    for (const Sent& s : r.binds) if (s.cluster == 0x0001) bat = true;
    check(!bat, what);
}
const PreparedDefinition* t19_def(const char* model_id, const char* mfr, const char* model, const char* who) {
    const PreparedDefinition* d = resolve(model_id, mfr);
    if (!d || !is(d, model)) {
        char what[160];
        std::snprintf(what, sizeof what, "t19_remotes: %s resolves (%s / %s -> %s)", who, model_id, mfr, d && d->model ? d->model : "nothing");
        check(false, what);
        return nullptr;
    }
    return d;
}
// A button press frame (genOnOff cmd 0xFD, value 0 / 1 / 2 = single / double / hold) from endpoint `ep`.
DispatchResult t19_press(const PreparedDefinition& d, RuntimeContext& ctx, std::uint8_t ep, std::uint8_t tsn, std::uint8_t click) {
    return t19_send(d, 0x0006, ep, t19_cmd(tsn, 0xFD, {click}), ctx);
}

// TS0041 (tuya.ts:8958-8983), TS0041A (:8985-9004): tuya.fz.on_off_action + fz.battery, exposes battery + action [single, double, hold]
// (TS0041A also battery_voltage), configure = configureMagicPacket, no battery reporting. The button label has no `<ep>_` prefix on
// these two models (lib/tuya.ts:4057-4058).
void t19_single_button() {
    struct One { const char* model_id; const char* mfr; const char* model; bool voltage; };
    for (const One o : {One{"TS0041", "_TZ3000_t19ts0041", "TS0041", false}, One{"TS0041A", "_TZ3000_t19ts041a", "TS0041A", true}}) {
        const PreparedDefinition* d = t19_def(o.model_id, o.mfr, o.model, o.model);
        if (!d) continue;
        t19_action_is(*d, o.model, {"single", "double", "hold"});
        t19_battery_no_reporting(*d, o.model, o.voltage);
        t19_magic(*d, o.model);
        RuntimeStore<1> st{};
        g_t19_now = 20000;
        const char* want[] = {"single", "double", "hold"};
        for (std::uint8_t click = 0; click < 3; ++click) {
            char what[160];
            std::snprintf(what, sizeof what, "t19_remotes: %s click %u -> %s", o.model, click, want[click]);
            check(s_is(t19_press(*d, t19_ctx(st), 1, 0x40 + click, click), "action", want[click]), what);
        }
        // z2m on_off_action dedupes by TSN (lib/tuya.ts:4053: hasAlreadyProcessedMessage(msg, model, msg.data[0])).
        check(!has(t19_press(*d, t19_ctx(st), 1, 0x40, 0), "action"), "t19_remotes: a button frame with TSN 0x40 again publishes no second action");
        check(s_is(t19_press(*d, t19_ctx(st), 1, 0x43, 0), "action", "single"), "t19_remotes: TSN 0x43 is a new press");
    }
}

// TS0042 (tuya.ts:9006-9028), TS0043 (:9030-9051), TS0045 (:16766-16794), TS0046 (:16796-16828): on_off_action + fz.battery, exposes
// battery + action `<n>_single|double|hold` for n buttons, configureMagicPacket, no reporting. The label carries the button number
// (on_off_action: `<endpoint id>_` on a device with more than one endpoint).
void t19_multi_button() {
    struct M { const char* model_id; const char* mfr; const char* model; int buttons; };
    for (const M m : {M{"TS0042", "_TZ3000_t19ts0042", "TS0042", 2}, M{"TS0043", "_TZ3000_t19ts0043", "TS0043", 3},
                      M{"TS0045", "_TZ3000_qfhhb5y4", "TS0045", 5}, M{"TS0046", "_TZ3000_t19ts0046", "TS0046", 6}}) {
        const PreparedDefinition* d = t19_def(m.model_id, m.mfr, m.model, m.model);
        if (!d) continue;
        t19_action_is(*d, m.model, t19_buttons(m.buttons));
        t19_battery_no_reporting(*d, m.model, false);
        t19_magic(*d, m.model);
        RuntimeStore<1> st{};
        g_t19_now = 30000;
        const char* click[] = {"single", "double", "hold"};
        std::uint8_t tsn = 0x50;
        for (int ep = 1; ep <= m.buttons; ++ep)
            for (std::uint8_t c = 0; c < 3; ++c) {
                char want[24], what[160];
                std::snprintf(want, sizeof want, "%d_%s", ep, click[c]);
                std::snprintf(what, sizeof what, "t19_remotes: %s endpoint %d click %u -> %s", m.model, ep, c, want);
                check(s_is(t19_press(*d, t19_ctx(st), static_cast<std::uint8_t>(ep), ++tsn, c), "action", want), what);
            }
        char what[160];
        std::snprintf(what, sizeof what, "t19_remotes: %s the same frame twice is one action", m.model);
        check(s_is(t19_press(*d, t19_ctx(st), 3 <= m.buttons ? 3 : 1, 0x70, 1), "action", 3 <= m.buttons ? "3_double" : "1_double") &&
              !has(t19_press(*d, t19_ctx(st), 3 <= m.buttons ? 3 : 1, 0x70, 1), "action"), what);
    }
    // TS0046 with TSN 0x71 from endpoint 3: "3_double" (the brief's example).
    if (const PreparedDefinition* d = t19_def("TS0046", "_TZ3000_t19ts0046", "TS0046", "TS0046")) {
        RuntimeStore<1> st{};
        check(s_is(t19_press(*d, t19_ctx(st), 3, 0x71, 1), "action", "3_double"), "t19_remotes: TS0046 endpoint 3 double -> 3_double (not a bare `double`)");
    }
}

// TS004F (tuya.ts:9097-9179): tuyaBase + m.battery({voltage: true}) + m.identify; fz on_off_action, operation_mode, command_on / off / step /
// move / stop / step_color_temperature; the 21-value action list; configure = genBasic magic read, write tuyaOperationMode (genOnOff
// 0x8004, enum8) = 1, read it back, bind genOnOff on endpoints 1-4 that exist, and m.battery's genPowerCfg bind + batteryPercentageRemaining
// report {1 h, 65000 (MAX), 10}.
void t19_ts004f() {
    const PreparedDefinition* d = t19_def("TS004F", "_TZ3000_nuombroo", "TS004F", "TS004F");
    if (!d) return;
    t19_action_is(*d, "TS004F", {std::begin(kT19Ts004fActions), std::end(kT19Ts004fActions)});
    check(find_expose(*d, "operation_mode") && find_expose(*d, "operation_mode")->access == Access::StateSet, "t19_remotes: TS004F keeps operation_mode (Enum, StateSet)");
    const Expose* b = find_expose(*d, "battery");
    const Expose* v = find_expose(*d, "voltage");
    check(b && b->type == ExposeType::Numeric && b->category == ExposeCategory::Diagnostic && expose_max(*b) == 100, "t19_remotes: TS004F exposes battery 0..100 (m.battery)");
    check(v && v->type == ExposeType::Numeric && v->unit && std::strcmp(v->unit, "mV") == 0, "t19_remotes: TS004F exposes voltage mV (m.battery({voltage: true}))");
    check(t19_has_fz(*d, &generic::kFzBattery) && t19_has_fz(*d, &tuya::kFzTuyaActionPerEp) && !t19_has_fz(*d, &tuya::kFzTuyaMultiAction),
          "t19_remotes: TS004F decodes the battery and the per-endpoint Tuya action (not the flat legacy one)");

    // Event mode: the clicks, per endpoint, `<ep>_` prefixed.
    RuntimeStore<1> st{};
    g_t19_now = 40000;
    check(s_is(t19_press(*d, t19_ctx(st), 1, 0x10, 0), "action", "1_single"), "t19_remotes: TS004F endpoint 1 click -> 1_single");
    check(s_is(t19_press(*d, t19_ctx(st), 2, 0x11, 2), "action", "2_hold"), "t19_remotes: TS004F endpoint 2 hold -> 2_hold");
    check(s_is(t19_press(*d, t19_ctx(st), 3, 0x12, 1), "action", "3_double"), "t19_remotes: TS004F endpoint 3 double -> 3_double");
    check(s_is(t19_press(*d, t19_ctx(st), 4, 0x13, 0), "action", "4_single"), "t19_remotes: TS004F endpoint 4 click -> 4_single");
    check(!has(t19_press(*d, t19_ctx(st), 4, 0x13, 0), "action"), "t19_remotes: TS004F the same press frame twice is one action");

    // Command mode (group control): fz.command_on / off / step / move / stop / step_color_temperature (fromZigbee.ts:1385-1556), bare labels.
    struct C { std::uint16_t cluster; std::uint8_t cmd; Bytes payload; const char* action; };
    const C cmds[] = {
        {0x0006, 0x01, {}, "on"}, {0x0006, 0x00, {}, "off"},
        {0x0008, 0x02, {0x00, 0x20, 0x0A, 0x00}, "brightness_step_up"}, {0x0008, 0x02, {0x01, 0x20, 0x0A, 0x00}, "brightness_step_down"},
        {0x0008, 0x06, {0x00, 0x20, 0x0A, 0x00}, "brightness_step_up"}, {0x0008, 0x06, {0x01, 0x20, 0x0A, 0x00}, "brightness_step_down"},
        {0x0008, 0x01, {0x00, 0x32}, "brightness_move_up"}, {0x0008, 0x01, {0x01, 0x32}, "brightness_move_down"},
        {0x0008, 0x05, {0x00, 0x32}, "brightness_move_up"}, {0x0008, 0x05, {0x01, 0x32}, "brightness_move_down"},
        {0x0008, 0x03, {}, "brightness_stop"}, {0x0008, 0x07, {}, "brightness_stop"},
        {0x0300, 0x4C, {0x01, 0x0A, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x00}, "color_temperature_step_up"},
        {0x0300, 0x4C, {0x03, 0x0A, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x00}, "color_temperature_step_down"},
    };
    std::uint8_t tsn = 0x20;
    for (const C& c : cmds) {
        Bytes f = {0x01, ++tsn, c.cmd};
        f.insert(f.end(), c.payload.begin(), c.payload.end());
        char what[160];
        std::snprintf(what, sizeof what, "t19_remotes: TS004F 0x%04X cmd 0x%02X -> %s", c.cluster, c.cmd, c.action);
        const DispatchResult r = t19_send(*d, c.cluster, 1, f, t19_ctx(st));
        check(s_is(r, "action", c.action), what);
        std::snprintf(what, sizeof what, "t19_remotes: TS004F 0x%04X cmd 0x%02X again with the same TSN -> no action", c.cluster, c.cmd);
        check(!has(t19_send(*d, c.cluster, 1, f, t19_ctx(st)), "action"), what);
    }
    // The command-mode `on` is the bare word: the Tuya action converter (it also reads genOnOff on / off) leaves the frame to command_on.
    check(s_is(t19_send(*d, 0x0006, 2, t19_cmd(0x60, 0x01), t19_ctx(st)), "action", "on"), "t19_remotes: TS004F command on from endpoint 2 is `on`, not `2_on`");

    // Configure.
    check(t11_has_step(*d), "t19_remotes: TS004F configure reads the Tuya magic packet (genBasic)");
    bool write = false, readback = false;
    for (std::size_t i = 0; i < d->config_steps_count; ++i) {
        const ConfigStep& s = d->config_steps[i];
        if (s.op == ConfigStepOp::Write && s.endpoint == 1 && s.cluster_id == 0x0006 && s.attr_id == 0x8004 && s.attr_type == 0x30 && s.payload_len == 1 && s.payload[0] == 1)
            write = true;
        if (s.op == ConfigStepOp::Read && s.endpoint == 1 && s.cluster_id == 0x0006 && s.payload_len == 2 && s.payload[0] == 0x04 && s.payload[1] == 0x80) readback = true;
    }
    check(write, "t19_remotes: TS004F configure writes tuyaOperationMode (genOnOff 0x8004 enum8) = 1, event mode");
    check(readback, "t19_remotes: TS004F configure reads tuyaOperationMode back");
    std::uint8_t on_off_eps = 0;
    bool power_cfg = false;
    for (std::size_t i = 0; i < d->bindings_count; ++i) {
        if (d->bindings[i].cluster_id == 0x0006) on_off_eps |= static_cast<std::uint8_t>(1u << (d->bindings[i].endpoint - 1));
        if (d->bindings[i].cluster_id == 0x0001 && d->bindings[i].endpoint == 1) power_cfg = true;
    }
    check(on_off_eps == 0x0F && power_cfg && d->bindings_optional_count == 3,
          "t19_remotes: TS004F binds genOnOff on endpoints 1-4 (2-4 optional: not every variant has them) and genPowerCfg on 1");
    bool report = false;
    for (std::size_t i = 0; i < d->reports_count; ++i) {
        const ReportingSpec& s = d->reports[i];
        if (s.endpoint == 1 && s.cluster_id == 0x0001 && s.attr_id == 0x0021 && s.min_interval == 3600 && s.max_interval == 65000 && s.reportable_change == 10) report = true;
    }
    check(d->reports_count == 1 && report, "t19_remotes: TS004F reports batteryPercentageRemaining {3600, 65000, 10} (m.battery default)");
}

// Retransmits on the definitions that mix the Tuya action converter with the generic command ones (YSR-MINI-Z tuya.ts:16830-16887,
// TS004F_6_button :9180): the press frame (0xFD) and the command frames (on / off ...) each give one action, the bare `on` / `off`
// word stays bare, and a re-sent frame gives nothing.
void t19_mixed() {
    struct Dev { const char* mfr; const char* model; int endpoints; };
    for (const Dev dv : {Dev{"_TZ3000_g9g2xnch", "YSR-MINI-Z", 4}, Dev{"_TZ3000_pcqjmcud", "YSR-MINI-Z", 4}, Dev{"_TZ3000_r0o2dahu", "TS004F_6_button", 6}}) {
        const PreparedDefinition* d = t19_def("TS004F", dv.mfr, dv.model, dv.model);
        if (!d) continue;
        RuntimeStore<1> st{};
        g_t19_now = 60000;
        char what[200];
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) command on TSN 5 -> `on` (the bare word, not `1_on`)", dv.model, dv.mfr);
        check(s_is(t19_send(*d, 0x0006, 1, t19_cmd(5, 0x01), t19_ctx(st)), "action", "on"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) command on TSN 5 re-sent -> no second action", dv.model, dv.mfr);
        check(!has(t19_send(*d, 0x0006, 1, t19_cmd(5, 0x01), t19_ctx(st)), "action"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) command off TSN 6 -> off, re-sent -> nothing", dv.model, dv.mfr);
        check(s_is(t19_send(*d, 0x0006, 1, t19_cmd(6, 0x00), t19_ctx(st)), "action", "off") &&
              !has(t19_send(*d, 0x0006, 1, t19_cmd(6, 0x00), t19_ctx(st)), "action"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) endpoint 3 double TSN 7 -> 3_double, re-sent -> nothing", dv.model, dv.mfr);
        check(s_is(t19_press(*d, t19_ctx(st), 3, 7, 1), "action", "3_double") && !has(t19_press(*d, t19_ctx(st), 3, 7, 1), "action"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) step TSN 8 -> brightness_step_up, re-sent -> nothing", dv.model, dv.mfr);
        check(s_is(t19_send(*d, 0x0008, 1, t19_cmd(8, 0x02, {0x00, 0x20, 0x0A, 0x00}), t19_ctx(st)), "action", "brightness_step_up") &&
              !has(t19_send(*d, 0x0008, 1, t19_cmd(8, 0x02, {0x00, 0x20, 0x0A, 0x00}), t19_ctx(st)), "action"), what);
    }
}

// ERS-10TZBVK-AA (tuya.ts:16987, fzLocal.command_stop_move_raw :2460-2473) and HOBEIAN ZG-101ZD (hobeian.ts:1879, :117-127): a
// lightingColorCtrl command 0x47 with no payload (commandStopMove, which herdsman delivers as `raw`) publishes `hue_stop`, deduped by TSN.
void t19_knob_stop() {
    struct K { const char* mfr; const char* model; };
    for (const K k : {K{"_TZ3000_1fqpj6qz", "ERS-10TZBVK-AA"}, K{"_TZ3000_4fjiwweb", "ERS-10TZBVK-AA"}, K{"_TZ3000_402vrq2i", "ZG-101ZD"}}) {
        const PreparedDefinition* d = t19_def("TS004F", k.mfr, k.model, k.model);
        if (!d) continue;
        RuntimeStore<1> st{};
        g_t19_now = 70000;
        char what[160];
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) lightingColorCtrl 0x47 -> hue_stop", k.model, k.mfr);
        check(s_is(t19_send(*d, 0x0300, 1, t19_cmd(0x21, 0x47), t19_ctx(st)), "action", "hue_stop"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) lightingColorCtrl 0x47 re-sent -> no second action", k.model, k.mfr);
        check(!has(t19_send(*d, 0x0300, 1, t19_cmd(0x21, 0x47), t19_ctx(st)), "action"), what);
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) lightingColorCtrl 0x47 with a new TSN -> hue_stop again", k.model, k.mfr);
        check(s_is(t19_send(*d, 0x0300, 1, t19_cmd(0x22, 0x47), t19_ctx(st)), "action", "hue_stop"), what);
        // The rest of the surface stays: moveHue mode 0 is still hue_stop, mode 1 hue_move, toggle and step as before, each deduped.
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) moveHue / toggle / step keep their actions", k.model, k.mfr);
        check(s_is(t19_send(*d, 0x0300, 1, t19_cmd(0x23, 0x01, {0x01, 0x32}), t19_ctx(st)), "action", "hue_move") &&
              s_is(t19_send(*d, 0x0006, 1, t19_cmd(0x24, 0x02), t19_ctx(st)), "action", "toggle") &&
              s_is(t19_send(*d, 0x0008, 1, t19_cmd(0x25, 0x02, {0x00, 0x20, 0x0A, 0x00}), t19_ctx(st)), "action", "brightness_step_up") &&
              !has(t19_send(*d, 0x0008, 1, t19_cmd(0x25, 0x02, {0x00, 0x20, 0x0A, 0x00}), t19_ctx(st)), "action"), what);
        // The Tuya clicks (multi_action: bare labels, retransmits dropped).
        std::snprintf(what, sizeof what, "t19_remotes: %s (%s) click -> single (bare), re-sent -> nothing", k.model, k.mfr);
        check(s_is(t19_press(*d, t19_ctx(st), 1, 0x26, 0), "action", "single") && !has(t19_press(*d, t19_ctx(st), 1, 0x26, 0), "action"), what);
    }
}

// Fix round 1 (review C1, I1): the filter is z2m's, so it must stay off where z2m publishes a repeated number. z2m meta.publishDuplicateTransaction
// (lib/utils.ts:108) is set on Legrand 067646 (legrand.ts:152), 067755 (:51), 067773 (:294), WNRL24 (:311), 067774 (:326), WNAL63 (:803) and
// Vesternet VES-ZB-REM-013 (vesternet.ts:138); WNRCB46WH (:893) has it too but its own recall converter never filtered. Eglo 99099 (eglo.ts) and
// Müller Licht MLI-404011 (muller_licht.ts) use local converters with no filter for ONE frame each: eglo99099_command_on (:19-30) and
// eglo99099_color_temp_step (:112-125), tint404011_move_to_color_temp (:28); their other converters wrap fz.command_* and filter.
const T19Conv* t19_row(const char* name) {
    for (const T19Conv& c : t19_convs())
        if (std::strcmp(c.name, name) == 0) return &c;
    return nullptr;
}
// Sends one frame of `c` twice (same TSN, endpoint 1, no time passing); returns how many of the two published something.
int t19_published_of_two(const PreparedDefinition& d, const T19Conv& c, RuntimeStore<1>& st, std::uint8_t tsn, std::uint8_t frame_control = 0x01) {
    Bytes f = {frame_control, tsn, c.cmd};
    f.insert(f.end(), c.payload.begin(), c.payload.end());
    int n = 0;
    for (int i = 0; i < 2; ++i)
        if (t19_send(d, c.cluster, 1, f, t19_ctx(st)).merged.count != 0) ++n;
    return n;
}
void t19_publish_duplicates() {
    for (const char* model : {"067646", "067755", "067773", "067774", "WNAL63", "WNRL24", "VES-ZB-REM-013"}) {
        const PreparedDefinition* d = named(model);
        char what[200];
        if (!d) { std::snprintf(what, sizeof what, "t19_publish_dup: %s is registered", model); check(false, what); continue; }
        std::snprintf(what, sizeof what, "t19_publish_dup: %s sets publish_duplicate_transaction (z2m meta.publishDuplicateTransaction)", model);
        check(d->publish_duplicate_transaction, what);
        RuntimeStore<1> st{};
        g_t19_now = 120000;
        int rows = 0;
        for (const T19Conv& c : t19_convs()) {
            if (!t19_has_fz(*d, c.fz)) continue;
            ++rows;
            std::snprintf(what, sizeof what, "t19_publish_dup: %s %s TSN 7 twice -> two actions (z2m publishes the repeat)", model, c.name);
            check(t19_published_of_two(*d, c, st, 7) == 2, what);
        }
        std::snprintf(what, sizeof what, "t19_publish_dup: %s lists generic command converters (the rows above ran)", model);
        check(rows > 0, what);
    }
    // WNRCB46WH is no user of a filtered converter: its own recall-by-group converter never filtered, so a repeat publishes (unchanged).
    if (const PreparedDefinition* d = named("WNRCB46WH")) {
        RuntimeStore<1> st{};
        g_t19_now = 121000;
        // The device sends this recall server-to-client (frame control 0x09), the converter's direction.
        const T19Conv rec = {"wnrcb46wh recall", nullptr, 0x0005, 0x05, {0xED, 0xFF, 0x01}, "button_1"};
        check(t19_published_of_two(*d, rec, st, 7, 0x09) == 2, "t19_publish_dup: WNRCB46WH recall TSN 7 twice -> two actions (own converter, no filter, as z2m)");
    } else check(false, "t19_publish_dup: WNRCB46WH is registered");
}
// Eglo 99099: `on` and stepColorTemp are unfiltered in z2m, the rest filter. MLI-404011: moveToColorTemp is unfiltered, the rest filter.
void t19_unfiltered() {
    struct Case { const char* model; const char* conv; int want; const char* why; };
    const Case cases[] = {
        {"99099", "kFzCommandOn", 2, "eglo99099_command_on has no filter (eglo.ts:19-30)"},
        {"99099", "kFzCommandStepColorTemp", 2, "eglo99099_color_temp_step has no filter (eglo.ts:112-125)"},
        {"99099", "kFzCommandOff", 1, "eglo99099_command_off wraps fz.command_off, which filters"},
        {"99099", "kFzCommandStep", 1, "eglo99099_command_step wraps fz.command_step"},
        {"99099", "kFzCommandMoveToLevel", 1, "eglo99099_command_move_to_level wraps fz.command_move_to_level"},
        {"99099", "kFzCommandMoveToColorTemp", 1, "eglo99099_command_move_to_color_temp wraps fz.command_move_to_color_temp"},
        {"99099", "kFzCommandRecall", 1, "eglo99099_command_recall wraps fz.command_recall"},
        {"MLI-404011/MLI-404049", "kFzCommandMoveToColorTemp", 2, "tint404011_move_to_color_temp has no filter (muller_licht.ts:28)"},
        {"MLI-404011/MLI-404049", "kFzCommandOn", 1, "fz.command_on filters"},
        {"MLI-404011/MLI-404049", "kFzCommandStep", 1, "fz.command_step filters"},
        {"MLI-404011/MLI-404049", "kFzCommandMoveToColor", 1, "fz.command_move_to_color filters"},
    };
    for (const Case& k : cases) {
        const PreparedDefinition* d = named(k.model);
        const T19Conv* row = t19_row(k.conv);
        char what[220];
        if (!d || !row) { std::snprintf(what, sizeof what, "t19_unfiltered: %s and %s resolve", k.model, k.conv); check(false, what); continue; }
        RuntimeStore<1> st{};
        g_t19_now = 130000;
        // The def lists a converter for this frame (the row's own or its unfiltered twin): the frame publishes.
        std::snprintf(what, sizeof what, "t19_unfiltered: %s %s TSN 7 twice -> %d action(s): %s", k.model, k.conv, k.want, k.why);
        check(t19_published_of_two(*d, *row, st, 7) == k.want, what);
    }
}

void t19_remotes() {
    t19_dedupe();
    t19_single_button();
    t19_multi_button();
    t19_ts004f();
    t19_mixed();
    t19_knob_stop();
    t19_publish_duplicates();
    t19_unfiltered();
}

// ── Task 20: fixed scene labels and the device-sent dataRequest ─────
namespace {

bool t20_flag(const PreparedDefinition& d) { return d.tuya_accepts_data_request; }
bool t20_decode(const InboundApsFrame& raw, bool accept, DecodedMessage& msg) { return decode_frame(raw, {}, msg, accept); }

// What the hub's adapter does with a frame (zhc_adapter.cpp decode_frame): decode with the definition's flag, split the Tuya datapoint list
// when the frame is a Tuya DP frame, dispatch. `accept` overrides the flag (a caller that passes the wrong one).
struct T20Out { DispatchResult r; FrameFamily family = FrameFamily::Zcl; bool decoded = false; };
T20Out t20_through(const PreparedDefinition& d, const Bytes& frame, RuntimeContext& ctx, int accept = -1) {
    T20Out o{};
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.linkquality = 200;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    o.decoded = t20_decode(raw, accept < 0 ? t20_flag(d) : accept != 0, msg);
    if (!o.decoded) return o;
    o.family = msg.family;
    TuyaDpRecord dps[16];
    std::size_t n = 0;
    if (msg.family == FrameFamily::TuyaDp) {
        ZclHeader hdr{}; std::size_t hlen = 0;
        if (parse_zcl_header(raw.data, hdr, hlen) && raw.data.size() >= hlen + 2)
            parse_tuya_dp_stream(raw.data.subspan(hlen + 2), std::span<TuyaDpRecord>(dps, 16), n);
    }
    o.r = dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(dps, n), d, raw, ctx);
    return o;
}
// A frame as the device sends it: frame control, TSN, command, sequence 0x0001, then the datapoint records.
Bytes t20_frame(std::uint8_t fc, std::uint8_t tsn, std::uint8_t cmd, std::initializer_list<std::uint8_t> dps) {
    Bytes f = {fc, tsn, cmd, 0x00, 0x01};
    f.insert(f.end(), dps.begin(), dps.end());
    return f;
}
constexpr std::uint8_t kClientToServer = 0x01;   // cluster-specific, direction bit clear: how herdsman reads commandDataRequest
constexpr std::uint8_t kServerToClient = 0x09;   // cluster-specific, direction bit set: what a report carries

// A report of `dp` in each wire type a firmware may use (enum 0, bool true, value 1) publishes `want` under `action`.
bool t20_label_any_type(const PreparedDefinition& d, std::uint8_t dp, const char* want, RuntimeContext& ctx) {
    return s_is(tuya_report(d, dp, 0x04, {0}, ctx), "action", want) &&
           s_is(tuya_report(d, dp, 0x01, {1}, ctx), "action", want) &&
           s_is(tuya_report(d, dp, 0x02, {0, 0, 0, 1}, ctx), "action", want);
}
struct T20Scene { std::uint8_t dp; const char* label; };
void t20_def_labels(const char* model_id, const char* manu, const char* who, std::initializer_list<T20Scene> rows,
                    std::initializer_list<std::uint8_t> not_scenes) {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    const PreparedDefinition* d = resolve(model_id, manu);
    if (!d) { std::snprintf(what, sizeof what, "t20_scene_labels: %s (%s / %s) resolves", who, model_id, manu); check(false, what); return; }
    for (const T20Scene& r : rows) {
        std::snprintf(what, sizeof what, "t20_scene_labels: %s %s DP%u (any value, any wire type) -> action \"%s\"", who, manu, r.dp, r.label);
        check(t20_label_any_type(*d, r.dp, r.label, ctx), what);
    }
    for (std::uint8_t dp : not_scenes) {
        std::snprintf(what, sizeof what, "t20_scene_labels: %s %s DP%u is no scene datapoint in z2m: no `action`", who, manu, dp);
        check(!has(tuya_report(*d, dp, 0x01, {1}, ctx), "action"), what);
    }
    std::snprintf(what, sizeof what, "t20_scene_labels: %s `action` takes no write (z2m static has no `to`)", who);
    check(!encode(*d, "action", str("scene_1"), ctx).ok, what);
    const Expose* ex = find_expose(*d, "action");
    std::snprintf(what, sizeof what, "t20_scene_labels: %s still exposes `action` as a State Enum", who);
    check(ex && ex->type == ExposeType::Enum && ex->access == Access::State, what);
}

void t20_scene_labels() {
    RuntimeContext& ctx = test_ctx();
    // M8Pro (tuya.ts:17269-17272).
    t20_def_labels("TS0601", "_TZE284_atuj3i0w", "M8Pro", {{1, "scene_1"}, {2, "scene_2"}, {3, "scene_3"}, {4, "scene_4"}}, {5, 17});
    // M9-zigbee-SL (tuya.ts:20727-20736): the scene buttons are DP101-104 and DP108-111; DP1-6 are the switches (state_l1..l6), not scenes.
    for (const char* manu : {"_TZE200_nvodulvi", "_TZE284_nvodulvi"})
        t20_def_labels("TS0601", manu, "M9-zigbee-SL",
                       {{101, "scene_1"}, {102, "scene_2"}, {103, "scene_3"}, {104, "scene_4"},
                        {108, "scene_5"}, {109, "scene_6"}, {110, "scene_7"}, {111, "scene_8"}},
                       {1, 2, 17, 105, 107});
    {
        const PreparedDefinition* d = resolve("TS0601", "_TZE200_nvodulvi");
        if (d) {
            check(b_is(tuya_report(*d, 1, 0x01, {1}, ctx), "state_l1", true) && !has(tuya_report(*d, 1, 0x01, {1}, ctx), "action"),
                  "t20_scene_labels: M9-zigbee-SL DP1 is state_l1 (z2m :20689), not scene_1");
            check(b_is(tuya_report(*d, 105, 0x01, {1}, ctx), "presence", true),
                  "t20_scene_labels: M9-zigbee-SL DP105 stays presence");
        }
    }
    // M9-zigbee-SL-2 (tuya.ts:20779-20787): DP1-8 scene_1..8 and DP17 scene_0; DP9 is not a datapoint of z2m's list.
    t20_def_labels("TS0601", "_TZE284_yrwmnya3", "M9-zigbee-SL-2",
                   {{1, "scene_1"}, {2, "scene_2"}, {3, "scene_3"}, {4, "scene_4"}, {5, "scene_5"}, {6, "scene_6"}, {7, "scene_7"},
                    {8, "scene_8"}, {17, "scene_0"}}, {9, 101});
    // F3-Pro (tuya.ts:28274-28281), both fingerprints (one shared datapoint table).
    for (const char* manu : {"_TZE284_7zazvlyn", "_TZE284_idn2htgu"})
        t20_def_labels("TS0601", manu, "F3-Pro",
                       {{1, "scene_1"}, {2, "scene_2"}, {3, "scene_3"}, {4, "scene_4"}, {5, "scene_5"}, {6, "scene_6"}, {7, "scene_7"},
                        {8, "scene_8"}}, {9, 17});
    // M9Pro (tuya.ts:28819-28823).
    t20_def_labels("TS0601", "_TZE284_iwyqtclw", "M9Pro",
                   {{1, "scene_1"}, {2, "scene_2"}, {3, "scene_3"}, {4, "scene_4"}, {17, "scene_0"}}, {5});
    // The smart scene knob (tuya.ts:26895-26898).
    t20_def_labels("TS0601", "_TZE284_nj7sfid2", "TS0601_smart_scene_knob",
                   {{1, "scene_1"}, {2, "scene_2"}, {3, "scene_3"}, {4, "scene_4"}}, {5});
}

void t20_y1_in() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_bmdsp6bs");
    if (!d) { check(false, "t20_y1_in: TS0601 / _TZE204_bmdsp6bs resolves"); return; }
    // z2m `[183, null, null]` (tuya.ts:17307): claimed and dropped, never published as `dp_183`.
    const std::vector<std::pair<std::uint8_t, Bytes>> wires = {{0x02, {0, 0, 0, 1}}, {0x01, {1}}, {0x04, {1}}};
    for (const auto& w : wires) {
        const DispatchResult r = tuya_report(*d, 183, w.first, w.second, ctx);
        check(!has(r, "dp_183") && r.merged.count == 0, "t20_y1_in: DP183 publishes nothing (no dp_183)");
    }
    check(approx(f_of(tuya_report(*d, 182, 0x02, {0, 0, 0, 25}, ctx), "target_distance"), 2.5), "t20_y1_in: DP182 25 -> target_distance 2.5 (unchanged)");
    check(b_is(tuya_report(*d, 1, 0x01, {1}, ctx), "presence", true), "t20_y1_in: DP1 -> presence (unchanged)");
}

void t20_to6_action() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_rqhnxkqu");
    if (!d) { check(false, "t20_to6_action: TS0601 / _TZE200_rqhnxkqu resolves"); return; }
    const Expose* a = find_expose(*d, "action");
    check(a && a->access == Access::State && t10_options_are(a, {"scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6"}),
          "t20_to6_action: TO-6 W/B exposes `action` as a State Enum scene_1..scene_6 (tuya.ts:7900)");
    RuntimeContext& ctx = test_ctx();
    // The decode was already z2m's lookup({scene_N: enum(0)}) (:7994-7999): enum 0 -> scene_N, still so.
    for (std::uint8_t n = 1; n <= 6; ++n) {
        char want[16], what[96];
        std::snprintf(want, sizeof want, "scene_%u", n);
        std::snprintf(what, sizeof what, "t20_to6_action: DP%u enum 0 -> action \"%s\" (unchanged)", n, want);
        check(s_is(tuya_report(*d, n, 0x04, {0}, ctx), "action", want), what);
    }
}

void t20_data_request() {
    char what[220];
    const PreparedDefinition* m9 = resolve("TS0601", "_TZE284_iwyqtclw");
    const PreparedDefinition* m8 = resolve("TS0601", "_TZE284_atuj3i0w");
    if (!m9 || !m8) { check(false, "t20_data_request: M9Pro and M8Pro resolve"); return; }

    // The flag: only the M9Pro (z2m fromZigbee :28953) sets it. The smart scene knob's curtain command (:2247, group-addressed, needs kept state)
    // is not ported here, so the knob stays without.
    check(t20_flag(*m9), "t20_data_request: M9Pro sets tuya_accepts_data_request");
    std::size_t flagged = 0;
    for (const PreparedDefinition* d : registries()) if (t20_flag(*d)) ++flagged;
    check(flagged == 1, "t20_data_request: exactly one registered definition accepts a device-sent dataRequest (the M9Pro)");
    check(!t20_flag(*m8), "t20_data_request: M8Pro does not");
    const PreparedDefinition* knob = resolve("TS0601", "_TZE284_nj7sfid2");
    check(knob && !t20_flag(*knob), "t20_data_request: the smart scene knob does not (its curtain command is deferred)");

    // The decoder: cmd 0x00 from the device (direction client to server, herdsman's commandDataRequest) is a Tuya DP frame only when asked.
    {
        const Bytes f = t20_frame(kClientToServer, 7, 0x00, {1, 0x01, 0, 1, 1});
        InboundApsFrame raw{};
        raw.cluster_id = 0xEF00; raw.src_endpoint = 1; raw.dst_endpoint = 1; raw.data = std::span<const std::uint8_t>(f.data(), f.size());
        DecodedMessage a{}, b{}, c{};
        check(decode_frame(raw, {}, a) && a.family == FrameFamily::Zcl,
              "t20_data_request: decode_frame without the flag leaves cmd 0x00 a plain ZCL command (as before)");
        check(t20_decode(raw, false, b) && b.family == FrameFamily::Zcl,
              "t20_data_request: decode_frame(accept = false) leaves cmd 0x00 a plain ZCL command");
        check(t20_decode(raw, true, c) && c.family == FrameFamily::TuyaDp && c.command_id == 0x00 && c.direction == Direction::ClientToServer,
              "t20_data_request: decode_frame(accept = true) reads cmd 0x00 from the device as a Tuya DP frame");
        // A frame carrying the other direction (the coordinator-side reading of cmd 0x00 never is device data here) and other clusters stay as they were.
        const Bytes up = t20_frame(kServerToClient, 7, 0x00, {1, 0x01, 0, 1, 1});
        raw.data = std::span<const std::uint8_t>(up.data(), up.size());
        DecodedMessage e{};
        check(t20_decode(raw, true, e) && e.family == FrameFamily::Zcl,
              "t20_data_request: cmd 0x00 with the direction bit set (server to client) is never a Tuya DP frame, flag or not");
        raw.data = std::span<const std::uint8_t>(f.data(), f.size());
        raw.cluster_id = 0x0006;
        DecodedMessage g{};
        check(t20_decode(raw, true, g) && g.family == FrameFamily::Zcl, "t20_data_request: cmd 0x00 on another cluster is untouched");
        // The report commands decode as before with the flag on.
        raw.cluster_id = 0xEF00;
        const Bytes rep = t20_frame(kServerToClient, 8, 0x02, {1, 0x04, 0, 1, 0});
        raw.data = std::span<const std::uint8_t>(rep.data(), rep.size());
        DecodedMessage h{}, i{};
        check(t20_decode(raw, false, h) && h.family == FrameFamily::TuyaDp && t20_decode(raw, true, i) && i.family == FrameFamily::TuyaDp,
              "t20_data_request: a dataReport (cmd 0x02) is a Tuya DP frame with or without the flag");
    }

    // The M9Pro's own converter (fzLocal.TS0601_smart_thermostat_command, tuya.ts:2362-2389): the first datapoint only.
    RuntimeContext& ctx = test_ctx();
    auto m9_req = [&](std::initializer_list<std::uint8_t> dps) { return t20_through(*m9, t20_frame(kClientToServer, 9, 0x00, dps), ctx); };
    check(b_is(m9_req({1, 0x01, 0, 1, 1}).r, "thermostat", true), "t20_data_request: M9Pro cmd 0x00 DP1 data[0] = 1 -> thermostat true (z2m ON)");
    check(b_is(m9_req({1, 0x01, 0, 1, 0}).r, "thermostat", false), "t20_data_request: M9Pro cmd 0x00 DP1 data[0] = 0 -> thermostat false (z2m OFF)");
    check(b_is(m9_req({1, 0x04, 0, 1, 2}).r, "thermostat", true), "t20_data_request: M9Pro cmd 0x00 DP1 data[0] = 2 (enum type) -> thermostat true: any non-zero byte is ON");
    check(i_of(m9_req({2, 0x02, 0, 4, 0, 0, 0, 22}).r, "current_heating_setpoint", 22),
          "t20_data_request: M9Pro cmd 0x00 DP2 value 22 -> current_heating_setpoint 22 (data[3])");
    check(i_of(m9_req({2, 0x02, 0, 4, 0x12, 0x34, 0x56, 0x78}).r, "current_heating_setpoint", 0x78),
          "t20_data_request: M9Pro cmd 0x00 DP2 -> byte 3 of the data only, as z2m's data[3]");
    check(!has(m9_req({2, 0x02, 0, 2, 0, 22}).r, "current_heating_setpoint"),
          "t20_data_request: M9Pro cmd 0x00 DP2 with fewer than 4 bytes publishes nothing (z2m data[3] is undefined)");
    check(i_of(m9_req({5, 0x04, 0, 1, 2}).r, "fan_mode", 2), "t20_data_request: M9Pro cmd 0x00 DP5 enum 2 -> fan_mode 2 (data[0])");
    {
        const T20Out o = m9_req({3, 0x01, 0, 1, 1});
        check(o.family == FrameFamily::TuyaDp && o.r.merged.count == 0 && !o.r.any_matched,
              "t20_data_request: M9Pro cmd 0x00 DP3 publishes nothing (z2m returns undefined; no dp_3 either)");
    }
    {
        const T20Out o = m9_req({1, 0x01, 0, 1, 1, 2, 0x02, 0, 4, 0, 0, 0, 22});
        check(b_is(o.r, "thermostat", true) && !has(o.r, "current_heating_setpoint"),
              "t20_data_request: M9Pro cmd 0x00 reads only the first datapoint (z2m dpValues[0])");
        const T20Out p = m9_req({3, 0x01, 0, 1, 1, 1, 0x01, 0, 1, 1});
        check(p.r.merged.count == 0, "t20_data_request: M9Pro cmd 0x00 with a leading unknown datapoint publishes nothing (dpValues[0] is DP3)");
    }
    // A request is not a scene press: DP1 on cmd 0x00 is the thermostat switch, DP1 on a dataReport is scene_1.
    check(!has(m9_req({1, 0x04, 0, 1, 0}).r, "action"), "t20_data_request: M9Pro cmd 0x00 DP1 publishes no `action`");
    check(s_is(t20_through(*m9, t20_frame(kServerToClient, 10, 0x02, {1, 0x04, 0, 1, 0}), ctx).r, "action", "scene_1"),
          "t20_data_request: M9Pro dataReport DP1 -> action scene_1 (frame path)");
    // Direction bit set: not decoded as device data even for the flagged def.
    {
        const T20Out o = t20_through(*m9, t20_frame(kServerToClient, 11, 0x00, {1, 0x01, 0, 1, 1}), ctx);
        check(o.family == FrameFamily::Zcl && o.r.merged.count == 0, "t20_data_request: M9Pro cmd 0x00 with the direction bit set publishes nothing");
    }
    // A definition without the flag ignores cmd 0x00 (also when its caller passes the wrong flag: no converter of it reads such a frame, no dp_N row).
    for (const PreparedDefinition* d : {m8, knob}) {
        const char* who = d == m8 ? "M8Pro" : "smart scene knob";
        for (std::uint8_t dp : std::initializer_list<std::uint8_t>{1, 2, 5}) {
            const Bytes f = t20_frame(kClientToServer, 12, 0x00, {dp, 0x01, 0, 1, 1});
            const T20Out plain = t20_through(*d, f, ctx);
            std::snprintf(what, sizeof what, "t20_data_request: %s cmd 0x00 DP%u: not a DP frame, nothing published", who, dp);
            check(plain.family == FrameFamily::Zcl && plain.r.merged.count == 0, what);
            const T20Out forced = t20_through(*d, f, ctx, 1);
            std::snprintf(what, sizeof what, "t20_data_request: %s cmd 0x00 DP%u decoded with the wrong flag still publishes nothing (no action, no dp_N)", who, dp);
            check(forced.r.merged.count == 0, what);
        }
    }
    // The retransmit filter (z2m hasAlreadyProcessedMessage) is tuya.fz.datapoints': z2m's fzLocal command converter has none, and a request's
    // TSN neither starts the 10 s window of a later report.
    {
        RuntimeStore<1> st{};
        RuntimeContext& c = t19_ctx(st);
        g_t19_now = 20000;
        const Bytes req = t20_frame(kClientToServer, 7, 0x00, {1, 0x01, 0, 1, 1});
        check(b_is(t20_through(*m9, req, c).r, "thermostat", true) && b_is(t20_through(*m9, req, c).r, "thermostat", true),
              "t20_data_request: M9Pro the same cmd 0x00 frame (same TSN) twice publishes twice, as z2m's converter has no TSN filter");
        const Bytes rep = t20_frame(kServerToClient, 7, 0x02, {1, 0x04, 0, 1, 0});
        check(s_is(t20_through(*m9, rep, c).r, "action", "scene_1"),
              "t20_data_request: M9Pro a dataReport with the TSN of an earlier request still publishes");
        check(!has(t20_through(*m9, rep, c).r, "action"),
              "t20_data_request: M9Pro the same dataReport again is a retransmit and is dropped (the filter still works)");
    }
    // Dispatch treats a message as a device request only on the device side (direction client to server), as the decoder does: a hand-built
    // TuyaDp message with command 0 and the direction server to client (decode_frame never produces one) is an ordinary report. The TSN
    // filter still drops its repeat, and an unmapped datapoint of it still surfaces as `dp_N`.
    {
        RuntimeStore<1> st{};
        RuntimeContext& c = t19_ctx(st);
        g_t19_now = 40000;
        auto up = [&](std::uint8_t dp, std::uint8_t tsn) {
            const std::uint8_t one = 1;
            const TuyaDpRecord rec{dp, 0x01, std::span<const std::uint8_t>(&one, 1)};
            DecodedMessage msg{};
            msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
            msg.direction = Direction::ServerToClient; msg.command_id = 0x00; msg.src_endpoint = 1; msg.transaction_sequence = tsn;
            InboundApsFrame raw{};
            raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
            return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1), *m9, raw, c);
        };
        check(s_is(up(1, 9), "action", "scene_1"), "t20_data_request: M9Pro cmd 0 with the direction server to client is read as a report (DP1 -> scene_1)");
        check(!has(up(1, 9), "action"), "t20_data_request: M9Pro the repeat of that message (same TSN) is dropped: the retransmit filter applies, it is no request");
        check(has(up(9, 10), "dp_9"), "t20_data_request: M9Pro an unmapped datapoint of that message surfaces as dp_9, it is no request");
    }
}


// ── Task 21: Raw datapoint writers, breaker thresholds ──────────────
// The state the hub keeps for the device (ctx.state_text, z2m meta.state); text as the shadow bridge answers: a Bool "1" / "0", a number as
// decimal text, a string as it is.
struct T21Kept { const char* key; const char* text; };
std::vector<T21Kept> g_t21_kept;
bool t21_kept_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    for (const T21Kept& k : g_t21_kept) {
        if (std::strcmp(k.key, key) != 0) continue;
        if (std::strlen(k.text) + 1 > cap) return false;
        std::strcpy(out, k.text);
        return true;
    }
    return false;
}
RuntimeContext& t21_ctx(std::initializer_list<T21Kept> kept) {
    g_t21_kept.assign(kept.begin(), kept.end());
    RuntimeContext& c = test_ctx();
    c.state_text = &t21_kept_text;
    return c;
}
// setData frame of one Raw datapoint (type 0x00).
Bytes t21_raw(std::uint8_t dp, const Bytes& payload) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01, dp, 0x00, 0x00, static_cast<std::uint8_t>(payload.size())};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
// One write with the state kept, one message key list when given: the frame must equal `want`.
bool t21_write(const PreparedDefinition& d, std::initializer_list<T21Kept> kept, const char* key, const Value& v, const Bytes& want,
               const char* what, std::initializer_list<KeyValue> message = {}) {
    RuntimeContext& c = t21_ctx(kept);
    std::vector<KeyValue> msg(message.begin(), message.end());
    if (!msg.empty()) { c.tz_message = msg.data(); c.tz_message_count = static_cast<std::uint8_t>(msg.size()); }
    return bytes_are(encode(d, key, v, c), want, what);
}
bool t21_refused(const PreparedDefinition& d, std::initializer_list<T21Kept> kept, const char* key, const Value& v, const char* what) {
    RuntimeContext& c = t21_ctx(kept);
    const bool ok = !encode(d, key, v, c).ok;
    check(ok, what);
    return ok;
}

// DP17 `valueConverter.threshold` (lib/tuya.ts:1910-1922): two 4-byte records. din_2 (_TZE200_lsanae15, _TZE204_lsanae15), din_3 (_TZE200_rhblgy0z,
// _TZE204_rhblgy0z), EA4161C-BI (_TZE204_l6llgoxq).
void t21_threshold8() {
    RuntimeContext& ctx = test_ctx();
    const char* const who[] = {"_TZE200_lsanae15", "_TZE204_lsanae15", "_TZE200_rhblgy0z", "_TZE204_rhblgy0z", "_TZE204_l6llgoxq"};
    char what[200];
    for (const char* m : who) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "t21_threshold8: %s resolves", m);
        check(d != nullptr, what);
        if (!d) continue;
        // [1,1,0,30, 3,0,0,250]: over_current_threshold ON 30 A, over_voltage_threshold OFF 250 V.
        const DispatchResult r = tuya_report(*d, 17, 0x00, {1, 1, 0, 30, 3, 0, 0, 250}, ctx);
        std::snprintf(what, sizeof what, "t21_threshold8: %s DP17 [1,1,0,30, 3,0,0,250] -> threshold_1 over_current_threshold, protection ON, value 30", m);
        check(s_is(r, "threshold_1", "over_current_threshold") && b_is(r, "threshold_1_protection", true) && i_of(r, "threshold_1_value", 30), what);
        std::snprintf(what, sizeof what, "t21_threshold8: %s DP17 -> threshold_2 over_voltage_threshold, protection OFF, value 250", m);
        check(s_is(r, "threshold_2", "over_voltage_threshold") && b_is(r, "threshold_2_protection", false) && i_of(r, "threshold_2_value", 250), what);
        // state 0 not_set, a 16-bit value; a state or protection byte the lookups lack publishes no key (z2m: undefined).
        const DispatchResult q = tuya_report(*d, 17, 0x00, {0, 0, 0x01, 0x2C, 2, 7, 1, 4}, ctx);
        std::snprintf(what, sizeof what, "t21_threshold8: %s DP17 [0,0,1,44, 2,7,1,4] -> not_set, OFF, 300; unknown state / protection bytes publish nothing", m);
        check(s_is(q, "threshold_1", "not_set") && b_is(q, "threshold_1_protection", false) && i_of(q, "threshold_1_value", 300) &&
              !has(q, "threshold_2") && !has(q, "threshold_2_protection") && i_of(q, "threshold_2_value", 260), what);
    }
    // The generic Numeric rows of the same datapoint are gone: no dp_17 leak.
    const PreparedDefinition* din2 = resolve("TS0601", "_TZE200_lsanae15");
    if (din2) {
        const DispatchResult r = tuya_report(*din2, 17, 0x00, {1, 1, 0, 30, 3, 0, 0, 250}, ctx);
        check(!has(r, "dp_17"), "t21_threshold8: din_2 DP17 does not surface as dp_17");
    }
}

// threshold_2 / threshold_3 writes on STB3L-125-ZJ (_TZE200 / _TZE204 / _TZE284 _wbhaespm; ZXB3-125 boards share _TZE204_wbhaespm).
void t21_stb3l() {
    const char* const names[] = {"_TZE200_wbhaespm", "_TZE204_wbhaespm", "_TZE284_wbhaespm"};
    char what[200];
    for (const char* m : names) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "t21_stb3l: %s resolves", m);
        check(d != nullptr, what);
        if (!d) continue;
        // threshold_3 over_current: Buffer.from([1, on, 0, value]), one byte of value (lib/tuya.ts:2005-2021).
        std::snprintf(what, sizeof what, "t21_stb3l: %s over_current_threshold 30 (breaker ON kept) -> DP18 raw [1,1,0,30]", m);
        t21_write(*d, {{"over_current_breaker", "1"}}, "over_current_threshold", uval(30), t21_raw(18, {1, 1, 0, 30}), what);
        std::snprintf(what, sizeof what, "t21_stb3l: %s over_current_threshold 30 (breaker OFF kept) -> DP18 raw [1,0,0,30]", m);
        t21_write(*d, {{"over_current_breaker", "0"}}, "over_current_threshold", uval(30), t21_raw(18, {1, 0, 0, 30}), what);
    }
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_wbhaespm");
    if (!d) return;
    // threshold_3: over_voltage id 3 at 4 (8 bytes, u16 BE), under_voltage id 4 at 8 (12), insufficient_balance id 8 at 12 (16).
    t21_write(*d, {{"over_voltage_breaker", "ON"}}, "over_voltage_threshold", uval(250), t21_raw(18, {0, 0, 0, 0, 3, 1, 0, 250}),
              "t21_stb3l: over_voltage_threshold 250 (breaker ON kept as text) -> [0,0,0,0, 3,1,0,250]");
    t21_write(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", uval(300), t21_raw(18, {0, 0, 0, 0, 3, 1, 1, 0x2C}),
              "t21_stb3l: over_voltage_threshold 300 -> the value is 16-bit big endian [.., 3,1,1,44]");
    t21_write(*d, {{"under_voltage_threshold", "180"}}, "under_voltage_breaker", str("OFF"),
              t21_raw(18, {0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 180}),
              "t21_stb3l: under_voltage_breaker OFF (threshold 180 kept) -> [0 x8, 4,0,0,180]");
    t21_write(*d, {{"under_voltage_threshold", "180"}}, "under_voltage_breaker", bval(true),
              t21_raw(18, {0, 0, 0, 0, 0, 0, 0, 0, 4, 1, 0, 180}),
              "t21_stb3l: under_voltage_breaker true (a Bool, as the Binary expose publishes) -> [0 x8, 4,1,0,180]");
    t21_write(*d, {{"insufficient_balance_breaker", "1"}}, "insufficient_balance_threshold", uval(100),
              t21_raw(18, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 100}),
              "t21_stb3l: insufficient_balance_threshold 100 -> 16 bytes, id 8 at 12");
    // threshold_2 (DP17): overload id 3 at 0 (4 bytes), leakage id 4 at 4, high_temperature id 5 at 8.
    t21_write(*d, {{"overload_breaker", "1"}}, "overload_threshold", uval(10), t21_raw(17, {3, 1, 0, 10}),
              "t21_stb3l: overload_threshold 10 -> DP17 raw [3,1,0,10]");
    t21_write(*d, {{"overload_threshold", "10"}}, "overload_breaker", str("ON"), t21_raw(17, {3, 1, 0, 10}),
              "t21_stb3l: overload_breaker ON (threshold 10 kept) -> DP17 raw [3,1,0,10]");
    t21_write(*d, {{"leakage_breaker", "1"}}, "leakage_threshold", uval(30), t21_raw(17, {0, 0, 0, 0, 4, 1, 0, 30}),
              "t21_stb3l: leakage_threshold 30 -> DP17 [0,0,0,0, 4,1,0,30]");
    t21_write(*d, {{"leakage_threshold", "30"}}, "leakage_breaker", bval(false), t21_raw(17, {0, 0, 0, 0, 4, 0, 0, 30}),
              "t21_stb3l: leakage_breaker OFF (threshold 30 kept) -> DP17 [0,0,0,0, 4,0,0,30]");
    t21_write(*d, {{"high_temperature_breaker", "1"}}, "high_temperature_threshold", uval(80), t21_raw(17, {0, 0, 0, 0, 0, 0, 0, 0, 5, 1, 0, 80}),
              "t21_stb3l: high_temperature_threshold 80 -> DP17 [0 x8, 5,1,0,80]");
    // A decimal value is cut like a Buffer write (30.7 -> 30); a numeric text is a number (toNumber).
    t21_write(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", real(255.9f), t21_raw(18, {0, 0, 0, 0, 3, 1, 0, 255}),
              "t21_stb3l: over_voltage_threshold 255.9 -> 255");
    t21_write(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", str("260"), t21_raw(18, {0, 0, 0, 0, 3, 1, 1, 4}),
              "t21_stb3l: over_voltage_threshold \"260\" -> 260");
    // Unknown partner: z2m's getFromLookup(undefined) / toNumber(undefined) throw, nothing is sent.
    t21_refused(*d, {}, "over_current_threshold", uval(30), "t21_stb3l: over_current_threshold with the breaker unknown sends nothing (z2m throws)");
    t21_refused(*d, {}, "leakage_threshold", uval(30), "t21_stb3l: leakage_threshold with the breaker unknown sends nothing (z2m throws)");
    t21_refused(*d, {}, "over_current_breaker", str("ON"), "t21_stb3l: over_current_breaker with the threshold unknown sends nothing (z2m throws)");
    t21_refused(*d, {{"over_current_breaker", "maybe"}}, "over_current_threshold", uval(30), "t21_stb3l: a breaker state that is no ON / OFF counts as unknown");
    // Values z2m cannot put in the record: out of range, not a number, a word that is no state.
    t21_refused(*d, {{"over_current_breaker", "1"}}, "over_current_threshold", uval(300), "t21_stb3l: over_current_threshold 300 does not fit the one byte: refused, not wrapped");
    t21_refused(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", uval(70000), "t21_stb3l: over_voltage_threshold 70000 does not fit 16 bits");
    t21_refused(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", ival(-1), "t21_stb3l: a negative threshold is refused");
    t21_refused(*d, {{"over_voltage_breaker", "1"}}, "over_voltage_threshold", str("high"), "t21_stb3l: a threshold that is no number is refused");
    t21_refused(*d, {{"over_voltage_threshold", "250"}}, "over_voltage_breaker", str("maybe"), "t21_stb3l: a breaker word that is no ON / OFF is refused, not read as OFF");
    // The expose set: every one of the 14 is StateSet (it was before: the keys were writable as plain value datapoints).
    for (const char* k : {"over_current", "over_voltage", "under_voltage", "insufficient_balance", "overload", "leakage", "high_temperature"}) {
        char b[64], t[64];
        std::snprintf(b, sizeof b, "%s_breaker", k);
        std::snprintf(t, sizeof t, "%s_threshold", k);
        std::snprintf(what, sizeof what, "t21_stb3l: %s and %s are StateSet exposes", b, t);
        check(binary_set(*d, b) && find_expose(*d, t) && find_expose(*d, t)->access == Access::StateSet, what);
    }
    // Decode: DP17 and DP18 now publish (the generic Numeric rows never matched a raw datapoint).
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r17 = tuya_report(*d, 17, 0x00, {3, 1, 0, 10, 4, 0, 0, 30, 5, 1, 0, 80}, ctx);
    check(b_is(r17, "overload_breaker", true) && i_of(r17, "overload_threshold", 10) && b_is(r17, "leakage_breaker", false) &&
          i_of(r17, "leakage_threshold", 30) && b_is(r17, "high_temperature_breaker", true) && i_of(r17, "high_temperature_threshold", 80),
          "t21_stb3l: DP17 [3,1,0,10, 4,0,0,30, 5,1,0,80] -> overload / leakage / high_temperature breaker + threshold");
    const DispatchResult r18 = tuya_report(*d, 18, 0x00, {1, 1, 0, 30, 3, 0, 1, 0x2C, 4, 1, 0, 180, 8, 1, 0, 100}, ctx);
    check(b_is(r18, "over_current_breaker", true) && i_of(r18, "over_current_threshold", 30) && b_is(r18, "over_voltage_breaker", false) &&
          i_of(r18, "over_voltage_threshold", 300) && b_is(r18, "under_voltage_breaker", true) && i_of(r18, "under_voltage_threshold", 180) &&
          b_is(r18, "insufficient_balance_breaker", true) && i_of(r18, "insufficient_balance_threshold", 100),
          "t21_stb3l: DP18 [1,1,0,30, 3,0,1,44, 4,1,0,180, 8,1,0,100] -> the four breakers and thresholds");
    check(!has(r18, "dp_18") && !has(r17, "dp_17"), "t21_stb3l: DP17 / DP18 do not surface as dp_17 / dp_18");
    // Other keys of the same definition keep their own rows.
    t21_write(*d, {}, "state", bval(true), tuya_frame({16, 0x01, 0x00, 0x01, 0x01}), "t21_stb3l: state still writes DP16 bool");
}

// Both halves of a pair in one message: one frame with both new values (tz_take), the partner's own frame is not sent.
void t21_pair_in_message() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_wbhaespm");
    if (!d) { check(false, "t21_pair_in_message: _TZE204_wbhaespm resolves"); return; }
    const KeyValue pair[] = {{"over_current_threshold", uval(25)}, {"over_current_breaker", bval(true)}};
    RuntimeContext& c = t21_ctx({{"over_current_breaker", "0"}});
    c.tz_message = pair; c.tz_message_count = 2;
    const Enc e = encode(*d, "over_current_threshold", uval(25), c);
    bytes_are(e, t21_raw(18, {1, 1, 0, 25}), "t21_pair_in_message: threshold 25 + breaker true in one message -> [1,1,0,25] (the message value, not the kept OFF)");
    check((c.tz_consumed & 2u) != 0, "t21_pair_in_message: the breaker key of the message is consumed (no second frame)");
    // The breaker first: same frame, the threshold is consumed.
    const KeyValue rev[] = {{"over_current_breaker", str("OFF")}, {"over_current_threshold", uval(40)}};
    RuntimeContext& c2 = t21_ctx({});
    c2.tz_message = rev; c2.tz_message_count = 2;
    bytes_are(encode(*d, "over_current_breaker", str("OFF"), c2), t21_raw(18, {1, 0, 0, 40}),
              "t21_pair_in_message: breaker OFF + threshold 40 (breaker first, nothing kept) -> [1,0,0,40]");
    check((c2.tz_consumed & 2u) != 0, "t21_pair_in_message: the threshold key of the message is consumed");
}

// ZBN-DJ-63 (TS0601 / _TZE204_lb0fsvba; tuya.ts:3160-3300): the ten keys z2m lists as `ea.ALL` write; overload and insufficient_balance have no z2m
// row and stay read-only.
void t21_zbn_dj63() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_lb0fsvba");
    if (!d) { check(false, "t21_zbn_dj63: _TZE204_lb0fsvba resolves"); return; }
    char what[200];
    struct K { const char* name; const char* partner; std::uint8_t dp; std::uint8_t off; std::uint8_t id; bool one_byte; };
    // Layout per lib/tuya.ts: DP17 leakage id 4 @4, high_temperature id 5 @8; DP18 over_current id 1 @0 (one byte), over_voltage 3 @4, under_voltage 4 @8.
    const K keys[] = {
        {"over_current", "A", 18, 0, 1, true},   {"over_voltage", "V", 18, 4, 3, false}, {"under_voltage", "V", 18, 8, 4, false},
        {"leakage", "mA", 17, 4, 4, false},      {"high_temperature", "C", 17, 8, 5, false},
    };
    for (const K& k : keys) {
        char brk[64], thr[64];
        std::snprintf(brk, sizeof brk, "%s_breaker", k.name);
        std::snprintf(thr, sizeof thr, "%s_threshold", k.name);
        Bytes want(static_cast<std::size_t>(k.off) + 4, 0);
        want[k.off] = k.id; want[k.off + 1] = 1; want[k.off + 2] = 0; want[k.off + 3] = 42;
        std::snprintf(what, sizeof what, "t21_zbn_dj63: %s writable (threshold 42, breaker ON kept)", thr);
        t21_write(*d, {{brk, "1"}}, thr, uval(42), t21_raw(k.dp, want), what);
        std::snprintf(what, sizeof what, "t21_zbn_dj63: %s writable (breaker ON, threshold 42 kept)", brk);
        t21_write(*d, {{thr, "42"}}, brk, bval(true), t21_raw(k.dp, want), what);
        const Expose* eb = find_expose(*d, brk);
        const Expose* et = find_expose(*d, thr);
        std::snprintf(what, sizeof what, "t21_zbn_dj63: %s and %s are StateSet exposes (z2m ea.ALL)", brk, thr);
        check(eb && et && eb->access == Access::StateSet && et->access == Access::StateSet, what);
        (void)k.one_byte;
    }
    // No z2m row for these (tuya.ts:3279-3290): refused, and the exposes stay State.
    t21_refused(*d, {{"overload_breaker", "1"}}, "overload_threshold", uval(5), "t21_zbn_dj63: overload_threshold has no z2m row: refused");
    t21_refused(*d, {{"overload_threshold", "5"}}, "overload_breaker", bval(true), "t21_zbn_dj63: overload_breaker has no z2m row: refused");
    t21_refused(*d, {{"insufficient_balance_breaker", "1"}}, "insufficient_balance_threshold", uval(5), "t21_zbn_dj63: insufficient_balance_threshold has no z2m row: refused");
    // Decode is unchanged: all four DP18 records and the three DP17 records still publish.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 30, 3, 0, 0, 250, 4, 1, 0, 200, 8, 0, 0, 7}, ctx);
    check(b_is(r, "over_current_breaker", true) && i_of(r, "over_current_threshold", 30) && b_is(r, "over_voltage_breaker", false) &&
          i_of(r, "over_voltage_threshold", 250) && b_is(r, "under_voltage_breaker", true) && i_of(r, "under_voltage_threshold", 200) &&
          b_is(r, "insufficient_balance_breaker", false) && i_of(r, "insufficient_balance_threshold", 7),
          "t21_zbn_dj63: DP18 decode keeps all four records");
}

// RMDZB-1PNL63 (TS0601 / _TZE204_m64smti7; tuya.ts:14176-14254): rows only for high_temperature (DP17) and over_current / over_voltage /
// under_voltage (DP18), but the converter decodes every record it knows.
void t21_rmdzb() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_m64smti7");
    if (!d) { check(false, "t21_rmdzb: _TZE204_m64smti7 resolves"); return; }
    t21_write(*d, {{"over_current_breaker", "1"}}, "over_current_threshold", uval(20), t21_raw(18, {1, 1, 0, 20}), "t21_rmdzb: over_current_threshold 20 -> DP18 [1,1,0,20]");
    t21_write(*d, {{"under_voltage_threshold", "180"}}, "under_voltage_breaker", str("ON"), t21_raw(18, {0, 0, 0, 0, 0, 0, 0, 0, 4, 1, 0, 180}),
              "t21_rmdzb: under_voltage_breaker ON -> DP18 [0 x8, 4,1,0,180]");
    t21_write(*d, {{"high_temperature_breaker", "0"}}, "high_temperature_threshold", uval(90), t21_raw(17, {0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 90}),
              "t21_rmdzb: high_temperature_threshold 90 -> DP17 [0 x8, 5,0,0,90]");
    t21_refused(*d, {{"leakage_breaker", "1"}}, "leakage_threshold", uval(30), "t21_rmdzb: leakage_threshold has no z2m row on this model: refused");
    t21_refused(*d, {{"insufficient_balance_breaker", "1"}}, "insufficient_balance_threshold", uval(30), "t21_rmdzb: insufficient_balance_threshold has no z2m row on this model: refused");
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r17 = tuya_report(*d, 17, 0x00, {0, 0, 0, 0, 0, 0, 0, 0, 5, 1, 0, 80}, ctx);
    check(b_is(r17, "high_temperature_breaker", true) && i_of(r17, "high_temperature_threshold", 80), "t21_rmdzb: DP17 [.. 5,1,0,80] -> high_temperature_breaker true, threshold 80");
    const DispatchResult r18 = tuya_report(*d, 18, 0x00, {1, 1, 0, 30, 3, 0, 1, 0x2C, 4, 1, 0, 180}, ctx);
    check(b_is(r18, "over_current_breaker", true) && i_of(r18, "over_current_threshold", 30) && b_is(r18, "over_voltage_breaker", false) &&
          i_of(r18, "over_voltage_threshold", 300) && b_is(r18, "under_voltage_breaker", true) && i_of(r18, "under_voltage_threshold", 180),
          "t21_rmdzb: DP18 [1,1,0,30, 3,0,1,44, 4,1,0,180] -> over_current / over_voltage / under_voltage");
    check(!has(r18, "dp_18") && !has(r17, "dp_17"), "t21_rmdzb: DP17 / DP18 do not surface as dp_17 / dp_18");
}

// EAYCBM-Z-1P (TS0601 / _TZE204_davzgqq0; tuya.ts:3314-3372, thresholdBlocks lib/tuya.ts:1586-1614): every write sends the three DP18 blocks in
// table order from {...meta.state, ...meta.message}; leakage_* stay State (DP17, no write).
void t21_eaycbm() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_davzgqq0");
    if (!d) { check(false, "t21_eaycbm: _TZE204_davzgqq0 resolves"); return; }
    const std::initializer_list<T21Kept> kept = {{"over_current_breaker", "1"}, {"over_current_threshold", "30"}, {"over_voltage_breaker", "0"},
                                                 {"over_voltage_threshold", "250"}, {"under_voltage_breaker", "1"}, {"under_voltage_threshold", "180"}};
    t21_write(*d, kept, "over_voltage_threshold", uval(260), t21_raw(18, {1, 1, 0, 30, 3, 0, 1, 4, 4, 1, 0, 180}),
              "t21_eaycbm: over_voltage_threshold 260 -> all three blocks [1,1,0,30, 3,0,1,4, 4,1,0,180]");
    t21_write(*d, kept, "under_voltage_breaker", str("OFF"), t21_raw(18, {1, 1, 0, 30, 3, 0, 0, 250, 4, 0, 0, 180}),
              "t21_eaycbm: under_voltage_breaker OFF -> the same three blocks with the new state");
    // thresholds are 16 bit for every alarm, over_current included.
    t21_write(*d, kept, "over_current_threshold", uval(300), t21_raw(18, {1, 1, 1, 0x2C, 3, 0, 0, 250, 4, 1, 0, 180}),
              "t21_eaycbm: over_current_threshold 300 -> (v >> 8) & 255, v & 255 = 1, 44");
    // The message wins over the kept state, and its other keys are consumed.
    {
        const KeyValue m[] = {{"over_current_threshold", uval(25)}, {"over_current_breaker", str("OFF")}};
        RuntimeContext& c = t21_ctx(kept);
        c.tz_message = m; c.tz_message_count = 2;
        bytes_are(encode(*d, "over_current_threshold", uval(25), c), t21_raw(18, {1, 0, 0, 25, 3, 0, 0, 250, 4, 1, 0, 180}),
                  "t21_eaycbm: message {over_current_threshold 25, over_current_breaker OFF} -> [1,0,0,25, ...] (message over state)");
        check((c.tz_consumed & 2u) != 0, "t21_eaycbm: the breaker key of the message is consumed");
    }
    // One value unknown: z2m's getFromLookup / toNumber throw, nothing is sent.
    t21_refused(*d, {{"over_current_breaker", "1"}, {"over_current_threshold", "30"}, {"over_voltage_breaker", "0"}}, "over_voltage_threshold", uval(260),
                "t21_eaycbm: a block value unknown (under_voltage_*) sends nothing");
    // leakage stays read-only.
    t21_refused(*d, {{"leakage_breaker", "1"}}, "leakage_threshold", uval(30), "t21_eaycbm: leakage_threshold stays read-only (z2m ea.STATE, the device ignores DP17 writes)");
    t21_refused(*d, kept, "leakage_breaker", bval(true), "t21_eaycbm: leakage_breaker stays read-only");
    char what[256];
    for (const char* k : {"over_current", "over_voltage", "under_voltage"}) {
        char b[64], t[64];
        std::snprintf(b, sizeof b, "%s_breaker", k);
        std::snprintf(t, sizeof t, "%s_threshold", k);
        std::snprintf(what, sizeof what, "t21_eaycbm: %s and %s are StateSet exposes", b, t);
        check(binary_set(*d, b) && find_expose(*d, t) && find_expose(*d, t)->access == Access::StateSet, what);
    }
    check(find_expose(*d, "leakage_threshold") && find_expose(*d, "leakage_threshold")->access == Access::State &&
          find_expose(*d, "leakage_breaker") && find_expose(*d, "leakage_breaker")->access == Access::State,
          "t21_eaycbm: leakage_breaker / leakage_threshold stay State");
    // Decode is unchanged.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 30, 3, 0, 1, 4, 4, 1, 0, 180}, ctx);
    check(b_is(r, "over_current_breaker", true) && i_of(r, "over_current_threshold", 30) && b_is(r, "over_voltage_breaker", false) &&
          i_of(r, "over_voltage_threshold", 260) && b_is(r, "under_voltage_breaker", true) && i_of(r, "under_voltage_threshold", 180),
          "t21_eaycbm: DP18 decode unchanged");
}

// A Raw row with no writer registered still refuses (Saswell's day program writes as before).
void t21_no_writer() {
    // Rows of every kind a definition can hold for a raw datapoint: plain keyed Raw, an expander without a writer, a keyless expander.
    static constexpr ::zhc::tuya::TuyaDpMapEntry rows[] = {
        { 9,  "blob",  TuyaDpType::Raw, 1, nullptr, 0, 0 },
        { 10, "quiet", TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &::zhc::tuya::tuya_dp_expand_ignore, nullptr },
        ::zhc::tuya::dp::phase_variant2(6, &::zhc::tuya::kTuyaPhaseKeysPlain),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap map{ rows, sizeof(rows) / sizeof(rows[0]) };
    static constexpr TzConverter tz{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                                     .fn = &::zhc::tuya::tz_tuya_datapoints, .user_config = &map };
    const TzConverter* const list[] = {&tz};
    PreparedDefinition d{};
    d.model = "t21-no-writer"; d.to_zigbee = list; d.to_zigbee_count = 1;
    RuntimeContext& c = test_ctx();
    check(!encode(d, "blob", str("00ff"), c).ok, "t21_no_writer: a keyed Raw row without an expander refuses a write");
    check(!encode(d, "blob", uval(1), c).ok, "t21_no_writer: ... of a number as well");
    check(!encode(d, "quiet", str("x"), c).ok, "t21_no_writer: a Raw row whose expander has no registered writer refuses");
    check(!encode(d, "voltage", uval(230), c).ok, "t21_no_writer: a key of a decode-only expander (phase_variant2) is not a row's key: refused");
    check(!encode(d, "over_current_threshold", uval(30), t21_ctx({{"over_current_breaker", "1"}})).ok,
          "t21_no_writer: a threshold key the definition's rows do not write refuses");
    // Saswell: the day program writes DP109 as before.
    {
        const PreparedDefinition* sea = &devices::saswell::kDef_SEA801;
        const Enc e = encode(*sea, "schedule_monday", str("06:00/21 22:00/17"), test_ctx());
        check(e.ok && e.frame.size() == 9 + 18 && e.frame[5] == 109 && e.frame[6] == 0x00, "t21_no_writer: SEA801 schedule_monday still writes DP109 (Saswell day program)");
    }
}

// The hook's interface as later tasks consume it (Tasks 22 / 23 / 24 register encoders in kTuyaRawWriters): the types, the table, the lookups.
static_assert(std::is_same_v<tuya::TuyaRawEncodeFn,
                             bool (*)(const tuya::TuyaDpMapEntry&, std::string_view, const Value&, RuntimeContext&, std::uint8_t*, std::uint16_t,
                                      std::uint16_t&)>,
              "TuyaRawEncodeFn");
static_assert(std::is_same_v<decltype(tuya::TuyaRawWriter::expand), tuya::TuyaDpExpandFn> &&
                  std::is_same_v<decltype(tuya::TuyaRawWriter::encode), tuya::TuyaRawEncodeFn> &&
                  std::is_same_v<decltype(tuya::TuyaRawWriter::keys), const char* const*> &&
                  std::is_same_v<decltype(tuya::TuyaRawWriter::n_keys), std::uint8_t>,
              "TuyaRawWriter");
void t21_hook_table() {
    check(tuya::kTuyaRawWritersCount >= 3, "t21_hook_table: kTuyaRawWriters lists threshold_2, threshold_3 and thresholdBlocks");
    for (std::size_t i = 0; i < tuya::kTuyaRawWritersCount; ++i) {
        const tuya::TuyaRawWriter& w = tuya::kTuyaRawWriters[i];
        check(w.expand && w.encode && w.keys && w.n_keys > 0, "t21_hook_table: every writer has an expander, an encoder and keys");
        // A writer is found by an id the row carries (or, with no id, by its expander); two writers never share an id.
        for (std::size_t k = i + 1; k < tuya::kTuyaRawWritersCount; ++k)
            check(w.id == 0 || w.id != tuya::kTuyaRawWriters[k].id, "t21_hook_table: no two writers share an id");
    }
    const tuya::TuyaDpMapEntry t2 = tuya::dp::threshold_2(17, &tuya::kTuyaThreshold2);
    const tuya::TuyaDpMapEntry t3 = tuya::dp::threshold_3(18, &tuya::kTuyaThreshold3);
    const tuya::TuyaDpMapEntry tb = tuya::dp::threshold_blocks(18, &tuya::kTuyaThreshold3);
    check(tuya::tuya_raw_writer(t2) && tuya::tuya_raw_writer(t3) && tuya::tuya_raw_writer(tb),
          "t21_hook_table: the three threshold rows have a writer");
    const tuya::TuyaDpMapEntry ro = tuya::dp::thresholds(18, &tuya::kTuyaThreshold3);
    const tuya::TuyaDpMapEntry ign = tuya::dp::ignored(5);
    const tuya::TuyaDpMapEntry ph = tuya::dp::phase_variant2(6, &tuya::kTuyaPhaseKeysPlain);
    const tuya::TuyaDpMapEntry plain = { 9, "blob", TuyaDpType::Raw, 1, nullptr, 0, 0 };
    check(!tuya::tuya_raw_writer(ro) && !tuya::tuya_raw_writer(ign) && !tuya::tuya_raw_writer(ph) && !tuya::tuya_raw_writer(plain),
          "t21_hook_table: the read-only expanders (dp::thresholds, ignored, phase_variant2) and a plain Raw row have none");
}

// M2: the three threshold writers are told apart by the id their rows carry, not by the address of their expander (three wrappers of one decoder:
// a linker that folds identical code, --icf=all, would give them one address).
void t21_fix1_ids() {
    const tuya::TuyaDpMapEntry rows[3] = {
        tuya::dp::threshold_2(17, &tuya::kTuyaThreshold2),
        tuya::dp::threshold_3(18, &tuya::kTuyaThreshold3),
        tuya::dp::threshold_blocks(18, &tuya::kTuyaThreshold3),
    };
    const tuya::TuyaRawWriter* w[3];
    for (int i = 0; i < 3; ++i) {
        w[i] = tuya::tuya_raw_writer(rows[i]);
        check(w[i] != nullptr, "t21_fix1_ids: each threshold row has a writer");
    }
    check(w[0] != w[1] && w[0] != w[2] && w[1] != w[2], "t21_fix1_ids: the three writers resolve to three distinct entries");
    check(w[0] && w[1] && w[2] && w[0]->encode != w[1]->encode && w[0]->encode != w[2]->encode && w[1]->encode != w[2]->encode,
          "t21_fix1_ids: ... with three different encoders");
    for (int i = 0; i < 3; ++i) {
        // Identical-code folding: every row's expander replaced by ONE address. The writer is still the row's own.
        tuya::TuyaDpMapEntry folded = rows[i];
        folded.expand = &tuya::tuya_dp_expand_thresholds;
        check(tuya::tuya_raw_writer(folded) == w[i], "t21_fix1_ids: a row whose expander was folded into another address still finds its own writer");
    }
    // An id no writer has is a refusal, not a fall back to the expander; a read-only row with the same expander has no id and no writer.
    tuya::TuyaDpMapEntry unknown = rows[0];
    unknown.enum_count = 200;
    check(tuya::tuya_raw_writer(unknown) == nullptr, "t21_fix1_ids: an unknown writer id has no writer");
    check(tuya::tuya_raw_writer(tuya::dp::thresholds(18, &tuya::kTuyaThreshold3)) == nullptr, "t21_fix1_ids: dp::thresholds (decode only) still has no writer");
}

// T21_DUMP_RAW_USERS=1 ./zhc_parity_tuya_tests lists every Raw row of the registered Tuya datapoint maps by how a write of it goes: the Saswell
// day program, a registered writer, an expander with no writer, a plain Raw row. Diagnostic for the tasks that add writers; asserts nothing.
void t21_dump_raw_users() {
    std::map<std::string, std::map<std::string, std::set<std::string>>> by_kind;   // kind -> "dp key" -> defs
    for (const PreparedDefinition* d : registries()) {
        for (std::uint8_t i = 0; i < d->to_zigbee_count; ++i) {
            const TzConverter* c = d->to_zigbee[i];
            if (!c || c->fn != &tuya::tz_tuya_datapoints || !c->user_config) continue;
            const auto* m = static_cast<const tuya::TuyaDatapointMap*>(c->user_config);
            for (std::uint8_t r = 0; r < m->count; ++r) {
                const tuya::TuyaDpMapEntry& e = m->entries[r];
                if (e.type != TuyaDpType::Raw) continue;
                const char* kind = (e.flags & tuya::kTuyaDpFlagSaswellSchedule) ? "saswell day program (DP 109 write)"
                                   : tuya::tuya_raw_writer(e) ? "registered writer"
                                   : e.expand                                     ? "expander without a writer (refuses)"
                                                                                  : "plain Raw row (refuses)";
                char k[96];
                std::snprintf(k, sizeof k, "dp%u %s", e.dp_id, e.out_key ? e.out_key : "(no key)");
                by_kind[kind][k].insert(std::string(d->model ? d->model : "?") + (d->vendor ? std::string("/") + d->vendor : std::string()));
            }
        }
    }
    for (const auto& [kind, rows] : by_kind) {
        std::size_t defs = 0;
        std::set<std::string> all;
        for (const auto& [k, ds] : rows) all.insert(ds.begin(), ds.end());
        defs = all.size();
        std::printf("RAW %s: %zu distinct rows, %zu definitions\n", kind.c_str(), rows.size(), defs);
        for (const auto& [k, ds] : rows) std::printf("  %s  (%zu def%s)%s\n", k.c_str(), ds.size(), ds.size() == 1 ? "" : "s",
                                                      ds.size() <= 3 ? ("  " + *ds.begin()).c_str() : "");
    }
}

// ── Task 21 fix round 1 ─────────────────────────────────────────────
// M1 / M6: the edges of a record's value. threshold_2 / threshold_3 take a threshold only when it is truthy (lib/tuya.ts:1931ff, :2006ff
// `if (meta.message.over_current_threshold)`): 0 sends nothing. A one-byte record is Buffer.from([id, on, 0, v]) (z2m wraps 256; refused here),
// a 16-bit one writeUInt16BE (throws above 65535, 65535.5 included).
void t21_fix1_values() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_wbhaespm");
    if (!d) { check(false, "t21_fix1: _TZE204_wbhaespm resolves"); return; }
    const std::initializer_list<T21Kept> oc = {{"over_current_breaker", "1"}};
    const std::initializer_list<T21Kept> ov = {{"over_voltage_breaker", "1"}};
    t21_write(*d, oc, "over_current_threshold", uval(255), t21_raw(18, {1, 1, 0, 255}), "t21_fix1: one-byte record: 255 is the largest value and is sent");
    t21_refused(*d, oc, "over_current_threshold", uval(256), "t21_fix1: one-byte record: 256 is refused (z2m wraps it to 0)");
    t21_write(*d, ov, "over_voltage_threshold", uval(65535), t21_raw(18, {0, 0, 0, 0, 3, 1, 255, 255}), "t21_fix1: 16-bit record: 65535 is the largest value and is sent");
    t21_refused(*d, ov, "over_voltage_threshold", uval(65536), "t21_fix1: 16-bit record: 65536 is refused");
    t21_refused(*d, ov, "over_voltage_threshold", real(65535.5f), "t21_fix1: 16-bit record: 65535.5 is refused (writeUInt16BE throws above 65535)");
    // 0 is falsy in z2m's `if (meta.message.x_threshold)`: nothing is sent, for every record of both converters.
    t21_refused(*d, oc, "over_current_threshold", uval(0), "t21_fix1: over_current_threshold 0 sends nothing (z2m's branch is falsy)");
    t21_refused(*d, ov, "over_voltage_threshold", uval(0), "t21_fix1: over_voltage_threshold 0 sends nothing");
    t21_refused(*d, {{"leakage_breaker", "1"}}, "leakage_threshold", ival(0), "t21_fix1: leakage_threshold 0 sends nothing");
    t21_refused(*d, {{"overload_breaker", "1"}}, "overload_threshold", str("0"), "t21_fix1: overload_threshold \"0\" sends nothing");
    t21_refused(*d, ov, "over_voltage_threshold", real(0.5f), "t21_fix1: a threshold below 1 (0.5 would be cut to 0) sends nothing");
    // The partner of a breaker write is a threshold of 0 in the kept state: the same record would carry 0.
    t21_refused(*d, {{"over_current_threshold", "0"}}, "over_current_breaker", str("ON"), "t21_fix1: over_current_breaker with a kept threshold of 0 sends nothing");
    // The partner in the same message is wrong: the whole write is refused (the kept value is not a fallback for a bad message value).
    {
        const KeyValue bad_breaker[] = {{"over_current_breaker", str("maybe")}, {"over_current_threshold", uval(30)}};
        RuntimeContext& c = t21_ctx({{"over_current_breaker", "1"}});
        c.tz_message = bad_breaker; c.tz_message_count = 2;
        check(!encode(*d, "over_current_threshold", uval(30), c).ok, "t21_fix1: message {over_current_breaker \"maybe\", over_current_threshold 30}: the whole write is refused");
        const KeyValue bad_thr[] = {{"over_current_breaker", str("ON")}, {"over_current_threshold", str("high")}};
        RuntimeContext& c2 = t21_ctx({{"over_current_threshold", "30"}});
        c2.tz_message = bad_thr; c2.tz_message_count = 2;
        check(!encode(*d, "over_current_breaker", str("ON"), c2).ok, "t21_fix1: message {breaker ON, threshold \"high\"} written by the breaker: refused");
        const KeyValue zero_thr[] = {{"over_current_breaker", str("ON")}, {"over_current_threshold", uval(0)}};
        RuntimeContext& c3 = t21_ctx({{"over_current_threshold", "30"}});
        c3.tz_message = zero_thr; c3.tz_message_count = 2;
        check(!encode(*d, "over_current_breaker", str("ON"), c3).ok, "t21_fix1: message {breaker ON, threshold 0} written by the breaker: refused, the kept 30 is not used");
    }
    // thresholdBlocks (EAYCBM-Z-1P): 16-bit values for every alarm.
    const PreparedDefinition* e = resolve("TS0601", "_TZE204_davzgqq0");
    if (e) {
        const std::initializer_list<T21Kept> kept = {{"over_current_breaker", "1"}, {"over_current_threshold", "30"}, {"over_voltage_breaker", "0"},
                                                     {"over_voltage_threshold", "250"}, {"under_voltage_breaker", "1"}, {"under_voltage_threshold", "180"}};
        t21_write(*e, kept, "over_current_threshold", uval(65535), t21_raw(18, {1, 1, 255, 255, 3, 0, 0, 250, 4, 1, 0, 180}),
                  "t21_fix1: EAYCBM over_current_threshold 65535 is sent as 255, 255");
        t21_refused(*e, kept, "over_current_threshold", uval(65536), "t21_fix1: EAYCBM over_current_threshold 65536 is refused");
        const KeyValue bad[] = {{"under_voltage_breaker", str("maybe")}, {"over_voltage_threshold", uval(260)}};
        RuntimeContext& c = t21_ctx(kept);
        c.tz_message = bad; c.tz_message_count = 2;
        check(!encode(*e, "over_voltage_threshold", uval(260), c).ok, "t21_fix1: EAYCBM a block value of the same message that is wrong refuses the whole write");
    }
}

// M4: the breaker flag of a decoded record. z2m threshold_2 / threshold_3 read {0: OFF, 1: ON}[byte] (another byte publishes no breaker),
// thresholdBlocks `byte === 1 ? ON : OFF`; the threshold is published either way.
void t21_fix1_flag() {
    RuntimeContext& ctx = test_ctx();
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_wbhaespm");
    if (d) {
        const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 2, 0, 30, 3, 1, 0, 250, 4, 0, 0, 180}, ctx);
        check(!has(r, "over_current_breaker") && i_of(r, "over_current_threshold", 30),
              "t21_fix1: STB3L DP18 flag byte 2 publishes no breaker (z2m: undefined) and the threshold");
        check(b_is(r, "over_voltage_breaker", true) && b_is(r, "under_voltage_breaker", false), "t21_fix1: STB3L DP18 flag bytes 1 and 0 publish true and false");
        const DispatchResult q = tuya_report(*d, 17, 0x00, {3, 255, 0, 10, 4, 1, 0, 30}, ctx);
        check(!has(q, "overload_breaker") && i_of(q, "overload_threshold", 10) && b_is(q, "leakage_breaker", true), "t21_fix1: STB3L DP17 flag byte 255 publishes no breaker");
    }
    const PreparedDefinition* z = resolve("TS0601", "_TZE204_lb0fsvba");
    if (z) {
        const DispatchResult r = tuya_report(*z, 18, 0x00, {1, 2, 0, 30}, ctx);
        check(!has(r, "over_current_breaker") && i_of(r, "over_current_threshold", 30), "t21_fix1: ZBN-DJ-63 DP18 flag byte 2 publishes no breaker");
    }
    const PreparedDefinition* e = resolve("TS0601", "_TZE204_davzgqq0");
    if (e) {
        const DispatchResult r = tuya_report(*e, 18, 0x00, {1, 2, 0, 30, 3, 1, 0, 250, 4, 0, 0, 180}, ctx);
        check(b_is(r, "over_current_breaker", false) && i_of(r, "over_current_threshold", 30) && b_is(r, "over_voltage_breaker", true) &&
              b_is(r, "under_voltage_breaker", false),
              "t21_fix1: EAYCBM DP18 (thresholdBlocks): only a flag byte of 1 is ON, byte 2 is OFF, the threshold is published");
    }
}

// M3: a key goes to a Raw row of THIS definition whose writer lists it AND whose own table has it. A definition with two Raw rows whose writers
// list overlapping keys (threshold_3 and thresholdBlocks both list over_current_* / over_voltage_* / under_voltage_*): the key is not sent to the
// first row only because its writer lists it.
struct T21Syn {
    ::zhc::tuya::TuyaDatapointMap map;
    TzConverter tz;
    const TzConverter* list[1];
    PreparedDefinition d;
};
void t21_syn_init(T21Syn& s, const ::zhc::tuya::TuyaDpMapEntry* rows, std::uint8_t n) {
    s.map = {rows, n};
    s.tz = TzConverter{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                        .fn = &::zhc::tuya::tz_tuya_datapoints, .user_config = &s.map };
    s.list[0] = &s.tz;
    s.d = PreparedDefinition{};
    s.d.model = "t21-syn"; s.d.to_zigbee = s.list; s.d.to_zigbee_count = 1;
}
void t21_fix1_routing() {
    static constexpr ::zhc::tuya::TuyaThresholdDef a_defs[] = { {1, "over_current_breaker", "over_current_threshold"} };
    static constexpr ::zhc::tuya::TuyaThresholdTable a{a_defs, 1};
    static constexpr ::zhc::tuya::TuyaThresholdDef b_defs[] = { {3, "over_voltage_breaker", "over_voltage_threshold"},
                                                                {4, "under_voltage_breaker", "under_voltage_threshold"} };
    static constexpr ::zhc::tuya::TuyaThresholdTable b{b_defs, 2};
    static constexpr ::zhc::tuya::TuyaDpMapEntry t3_first[] = { ::zhc::tuya::dp::threshold_3(18, &a), ::zhc::tuya::dp::threshold_blocks(19, &b) };
    static constexpr ::zhc::tuya::TuyaDpMapEntry blocks_first[] = { ::zhc::tuya::dp::threshold_blocks(19, &b), ::zhc::tuya::dp::threshold_3(18, &a) };
    static T21Syn first, second;
    t21_syn_init(first, t3_first, 2);
    t21_syn_init(second, blocks_first, 2);
    for (T21Syn* s : {&first, &second}) {
        const char* order = s == &first ? "threshold_3 row first" : "thresholdBlocks row first";
        char what[200];
        std::snprintf(what, sizeof what, "t21_fix1_routing (%s): over_current_threshold goes to the DP18 threshold_3 row", order);
        t21_write(s->d, {{"over_current_breaker", "1"}}, "over_current_threshold", uval(30), t21_raw(18, {1, 1, 0, 30}), what);
        std::snprintf(what, sizeof what, "t21_fix1_routing (%s): over_voltage_threshold goes to the DP19 thresholdBlocks row (its table has it), not to the row whose writer merely lists it", order);
        t21_write(s->d, {{"over_voltage_breaker", "1"}, {"under_voltage_breaker", "0"}, {"under_voltage_threshold", "180"}}, "over_voltage_threshold", uval(250),
                  t21_raw(19, {3, 1, 0, 250, 4, 0, 0, 180}), what);
        std::snprintf(what, sizeof what, "t21_fix1_routing (%s): under_voltage_breaker goes to the DP19 row as well", order);
        t21_write(s->d, {{"under_voltage_threshold", "180"}, {"over_voltage_breaker", "1"}, {"over_voltage_threshold", "250"}}, "under_voltage_breaker", bval(true),
                  t21_raw(19, {3, 1, 0, 250, 4, 1, 0, 180}), what);
        std::snprintf(what, sizeof what, "t21_fix1_routing (%s): a key in no table (high_temperature_threshold, insufficient_balance_breaker) is refused", order);
        check(!encode(s->d, "high_temperature_threshold", uval(80), t21_ctx({{"high_temperature_breaker", "1"}})).ok &&
              !encode(s->d, "insufficient_balance_breaker", bval(true), t21_ctx({{"insufficient_balance_threshold", "5"}})).ok, what);
    }
}

void t21_raw_thresholds() {
    t21_threshold8();
    t21_stb3l();
    t21_pair_in_message();
    t21_zbn_dj63();
    t21_rmdzb();
    t21_eaycbm();
    t21_no_writer();
    t21_hook_table();
    t21_fix1_values();
    t21_fix1_flag();
    t21_fix1_routing();
    t21_fix1_ids();
    if (std::getenv("T21_DUMP_RAW_USERS")) t21_dump_raw_users();
}

// ── Task 22: energy meter DP18 settings and TS0601_rcbo protection thresholds ───────────────────
// z2m devices/tuya.ts: spm01v25Thresholds :826-906 (SPM01V2.5 DP18, 24 bytes), spm02Thresholds :910-992 (SPM02 DP18, 28 bytes), the
// data_report_duration templates of SPM01V2 :19144-19199 (24 bytes, records 1 3 4 7 8 9), SPM02V2.5 :19455-19506 and SDM01 :19622-19673 (32 bytes,
// records 1 2 3 4 5 7 8 9; SDM01 x2), tzLocal.TS0601_rcbo_threshold :1441-1495 (DP110 8 B, DP111 5 B, DP112 3 B, DP109 8 B, command sendData 0x04),
// lib/legacy.ts toZigbee.hoch_din :6606-6640 (trip "clear" -> DP116 bool true, clear_device_data -> DP115 bool true, both sendData) and
// fromZigbee.hoch_din :2793-2830 (the packed settings).
using T22Kept = std::vector<T21Kept>;
RuntimeContext& t22_ctx(const T22Kept& kept) {
    g_t21_kept = kept;
    RuntimeContext& c = test_ctx();
    c.state_text = &t21_kept_text;
    return c;
}
T22Kept t22_without(const T22Kept& kept, const char* key) {
    T22Kept k;
    for (const T21Kept& e : kept) if (std::strcmp(e.key, key) != 0) k.push_back(e);
    return k;
}
T22Kept t22_set(const T22Kept& kept, const char* key, const char* text) {
    T22Kept k = t22_without(kept, key);
    k.push_back({key, text});
    return k;
}
// setData (cmd 0) or sendData (cmd 4) frame of one Raw datapoint.
Bytes t22_frame(std::uint8_t cmd, std::uint8_t dp, const Bytes& payload) {
    Bytes f = {0x01, 0x00, cmd, 0x00, 0x01, dp, 0x00, 0x00, static_cast<std::uint8_t>(payload.size())};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
bool t22_write(const PreparedDefinition& d, const T22Kept& kept, const char* key, const Value& v, const Bytes& want, const char* what) {
    return bytes_are(encode(d, key, v, t22_ctx(kept)), want, what);
}
bool t22_refused(const PreparedDefinition& d, const T22Kept& kept, const char* key, const Value& v, const char* what) {
    const bool ok = !encode(d, key, v, t22_ctx(kept)).ok;
    check(ok, what);
    return ok;
}
// With the state kept in full the write goes out; with any ONE of `siblings` missing it is refused (z2m would send its default for it).
void t22_each_missing(const PreparedDefinition& d, const T22Kept& kept, const char* key, const Value& v, std::initializer_list<const char*> siblings,
                      const char* who) {
    char what[240];
    std::snprintf(what, sizeof what, "%s: %s writes when the whole state is known", who, key);
    check(encode(d, key, v, t22_ctx(kept)).ok, what);
    for (const char* s : siblings) {
        if (std::strcmp(s, key) == 0) continue;
        std::snprintf(what, sizeof what, "%s: %s with %s unknown is refused (z2m would send a default)", who, key, s);
        t22_refused(d, t22_without(kept, s), key, v, what);
    }
}
bool t22_expose(const PreparedDefinition& d, const char* key, ExposeType type, Access access, std::int32_t lo, std::int32_t hi, const char* unit, const char* who) {
    const Expose* e = find_expose(d, key);
    char what[200];
    std::snprintf(what, sizeof what, "%s: %s is a %s expose, access %d, %d..%d %s", who, key, type == ExposeType::Binary ? "binary" : type == ExposeType::Enum ? "enum" : "numeric",
                  static_cast<int>(access), lo, hi, unit ? unit : "");
    const bool ok = e && e->access == access && e->type == type &&
                    (type != ExposeType::Numeric || (e->value_min == lo && e->value_max == hi && e->value_decimals == 0 &&
                                                     ((!unit && !e->unit) || (unit && e->unit && std::strcmp(unit, e->unit) == 0))));
    check(ok, what);
    return ok;
}
struct T22Bad { const char* key; Value v; const char* why; };

// ── SPM01V2.5 (TS0601 / _TZE200_ / _TZE204_ / _TZE284_iwn0gpzz; tuya.ts:19344-19429, spm01v25Thresholds :826-906) ──
void t22_spm01v25() {
    const char* const who = "t22_spm01v25";
    char what[260];
    const T22Kept kept = {
        {"over_current_alarm", "1"}, {"over_current_threshold", "60"}, {"over_voltage_alarm", "1"}, {"over_voltage_threshold", "253"},
        {"under_voltage_alarm", "0"}, {"under_voltage_threshold", "180"}, {"reverse_energy_alarm", "1"}, {"data_report_duration", "60"},
        {"device_locating", "0"},
    };
    // The block, in z2m's order: [1, on, thr] [3, on, thr] [4, on, thr] [7, on, 0] [8, 1, dur] [9, on, 0] = 24 bytes.
    auto blk = [](std::uint8_t oc_on, std::uint8_t oc, std::uint8_t ov_on, std::uint8_t ov_hi, std::uint8_t ov, std::uint8_t uv_on, std::uint8_t uv,
                  std::uint8_t rev_on, std::uint8_t dur_hi, std::uint8_t dur, std::uint8_t loc_on) -> Bytes {
        return {1, oc_on, 0, oc, 3, ov_on, ov_hi, ov, 4, uv_on, 0, uv, 7, rev_on, 0, 0, 8, 1, dur_hi, dur, 9, loc_on, 0, 0};
    };
    for (const char* m : {"_TZE200_iwn0gpzz", "_TZE204_iwn0gpzz", "_TZE284_iwn0gpzz"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "%s: %s resolves to SPM01V2.5", who, m);
        check(d != nullptr && is(d, "SPM01V2.5"), what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "%s: %s over_current_threshold 40 -> DP18 24 bytes, the other records from the state", who, m);
        t22_write(*d, kept, "over_current_threshold", uval(40), t22_frame(0, 18, blk(1, 40, 1, 0, 253, 0, 180, 1, 0, 60, 0)), what);
    }
    const PreparedDefinition* d = resolve("TS0601", "_TZE204_iwn0gpzz");
    if (!d) return;
    t22_write(*d, kept, "over_current_alarm", bval(false), t22_frame(0, 18, blk(0, 60, 1, 0, 253, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_current_alarm false -> [1,0,0,60]");
    t22_write(*d, kept, "over_voltage_threshold", ival(250), t22_frame(0, 18, blk(1, 60, 1, 0, 250, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_voltage_threshold 250");
    t22_write(*d, kept, "over_voltage_alarm", str("OFF"), t22_frame(0, 18, blk(1, 60, 0, 0, 253, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_voltage_alarm \"OFF\" (z2m's word) -> 0");
    t22_write(*d, kept, "under_voltage_threshold", real(200.0f), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 200, 1, 0, 60, 0)), "t22_spm01v25: under_voltage_threshold 200.0 -> 200");
    t22_write(*d, kept, "under_voltage_alarm", bval(true), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 1, 180, 1, 0, 60, 0)),
              "t22_spm01v25: under_voltage_alarm true (a Bool, as the Binary expose publishes) -> 1");
    t22_write(*d, kept, "reverse_energy_alarm", str("0"), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 0, 0, 60, 0)), "t22_spm01v25: reverse_energy_alarm \"0\" -> [7,0,0,0]");
    t22_write(*d, kept, "device_locating", bval(true), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 60, 1)), "t22_spm01v25: device_locating true -> [9,1,0,0]");
    // data_report_duration: id 8 = [8, 1, max(30, clamp(round(v), 5, 3600))] (tuya.ts:889-901).
    t22_write(*d, kept, "data_report_duration", uval(120), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 120, 0)), "t22_spm01v25: data_report_duration 120 -> [8,1,0,120]");
    t22_write(*d, kept, "data_report_duration", uval(10), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 30, 0)), "t22_spm01v25: data_report_duration 10 -> the device gets 30 (z2m max(30, dur))");
    t22_write(*d, kept, "data_report_duration", uval(3), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 30, 0)), "t22_spm01v25: data_report_duration 3 -> clamped to 5, sent as 30");
    t22_write(*d, kept, "data_report_duration", uval(4000), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0x0E, 0x10, 0)), "t22_spm01v25: data_report_duration 4000 -> clamped to 3600 = 0x0E10");
    t22_write(*d, kept, "data_report_duration", real(89.5f), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 90, 0)), "t22_spm01v25: data_report_duration 89.5 -> Math.round 90");
    t22_write(*d, kept, "data_report_duration", str("90"), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 180, 1, 0, 90, 0)), "t22_spm01v25: data_report_duration \"90\" -> 90");
    // The written threshold at both ends of the expose range; and past them.
    t22_write(*d, kept, "over_current_threshold", uval(1), t22_frame(0, 18, blk(1, 1, 1, 0, 253, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_current_threshold 1 (min)");
    t22_write(*d, kept, "over_current_threshold", uval(63), t22_frame(0, 18, blk(1, 63, 1, 0, 253, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_current_threshold 63 (max)");
    t22_write(*d, kept, "over_voltage_threshold", uval(220), t22_frame(0, 18, blk(1, 60, 1, 0, 220, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_voltage_threshold 220 (min)");
    t22_write(*d, kept, "over_voltage_threshold", uval(280), t22_frame(0, 18, blk(1, 60, 1, 0x01, 0x18, 0, 180, 1, 0, 60, 0)), "t22_spm01v25: over_voltage_threshold 280 (max) -> 16 bit 0x0118");
    t22_write(*d, kept, "under_voltage_threshold", uval(100), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 100, 1, 0, 60, 0)), "t22_spm01v25: under_voltage_threshold 100 (min)");
    t22_write(*d, kept, "under_voltage_threshold", uval(220), t22_frame(0, 18, blk(1, 60, 1, 0, 253, 0, 220, 1, 0, 60, 0)), "t22_spm01v25: under_voltage_threshold 220 (max)");
    const T22Bad bad[] = {
        {"over_current_threshold", uval(0), "0"}, {"over_current_threshold", uval(64), "64"}, {"over_current_threshold", ival(-1), "-1"},
        {"over_current_threshold", real(63.5f), "63.5"}, {"over_current_threshold", str("many"), "\"many\""}, {"over_current_threshold", bval(true), "true"},
        {"over_voltage_threshold", uval(219), "219"}, {"over_voltage_threshold", uval(281), "281"}, {"over_voltage_threshold", uval(65536), "65536"},
        {"under_voltage_threshold", uval(99), "99"}, {"under_voltage_threshold", uval(221), "221"},
        {"over_current_alarm", str("maybe"), "\"maybe\""}, {"over_current_alarm", uval(2), "2"}, {"device_locating", real(0.5f), "0.5"},
        {"reverse_energy_alarm", str(""), "\"\""}, {"data_report_duration", str("soon"), "\"soon\""}, {"data_report_duration", bval(true), "true"},
    };
    for (const T22Bad& b : bad) {
        std::snprintf(what, sizeof what, "t22_spm01v25: %s %s is refused, nothing is sent", b.key, b.why);
        t22_refused(*d, kept, b.key, b.v, what);
    }
    t22_each_missing(*d, kept, "over_current_threshold", uval(40),
                     {"over_current_alarm", "over_voltage_alarm", "over_voltage_threshold", "under_voltage_alarm", "under_voltage_threshold", "reverse_energy_alarm",
                      "data_report_duration", "device_locating"}, who);
    t22_each_missing(*d, kept, "device_locating", bval(true),
                     {"over_current_alarm", "over_current_threshold", "over_voltage_alarm", "over_voltage_threshold", "under_voltage_alarm", "under_voltage_threshold",
                      "reverse_energy_alarm", "data_report_duration"}, who);
    // A kept value that is no number / word counts as unknown (the write never repeats what it cannot read); a kept value past the expose range
    // goes back as it is (it is the device's own, not the user's).
    t22_refused(*d, t22_set(kept, "over_current_threshold", "high"), "device_locating", bval(true), "t22_spm01v25: a kept threshold that is no number is unknown: refused");
    t22_refused(*d, t22_set(kept, "over_current_alarm", "maybe"), "device_locating", bval(true), "t22_spm01v25: a kept alarm that is no ON / OFF is unknown: refused");
    t22_write(*d, t22_set(kept, "over_current_threshold", "0"), "device_locating", bval(true), t22_frame(0, 18, blk(1, 0, 1, 0, 253, 0, 180, 1, 0, 60, 1)),
              "t22_spm01v25: a kept over_current_threshold of 0 (the device's own value) is sent back unchanged");
    // Several keys of one message: ONE frame with all the new values, every key of the block consumed (z2m sends the same full frame once per key).
    {
        const KeyValue msg[] = {{"over_voltage_threshold", uval(250)}, {"over_voltage_alarm", bval(false)}, {"data_report_duration", uval(300)}};
        RuntimeContext& c = t22_ctx(t22_without(t22_without(t22_without(kept, "over_voltage_threshold"), "over_voltage_alarm"), "data_report_duration"));
        c.tz_message = msg; c.tz_message_count = 3;
        bytes_are(encode(*d, "over_voltage_threshold", uval(250), c), t22_frame(0, 18, blk(1, 60, 0, 0, 250, 0, 180, 1, 0x01, 0x2C, 0)),
                  "t22_spm01v25: threshold + alarm + duration in one message (none of them kept) -> one frame with all three");
        check((c.tz_consumed & 6u) == 6u, "t22_spm01v25: the other two keys of the message are consumed (no second frame)");
    }
    // The report, as spm01v25Thresholds: the nine keys; a flag byte other than 1 is OFF (`{0: OFF, 1: ON}[b] ?? "OFF"`).
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 63, 3, 0, 1, 3, 4, 1, 0, 180, 7, 1, 0, 0, 8, 1, 0, 60, 9, 0, 0, 0}, ctx);
    check(b_is(r, "over_current_alarm", true) && i_of(r, "over_current_threshold", 63) && b_is(r, "over_voltage_alarm", false) && i_of(r, "over_voltage_threshold", 259) &&
          b_is(r, "under_voltage_alarm", true) && i_of(r, "under_voltage_threshold", 180) && b_is(r, "reverse_energy_alarm", true) &&
          i_of(r, "data_report_duration", 60) && b_is(r, "device_locating", false), "t22_spm01v25: DP18 report -> the nine keys with z2m's values");
    const DispatchResult r2 = tuya_report(*d, 18, 0x00, {1, 2, 0, 63, 3, 255, 0, 250, 4, 0, 0, 180, 7, 3, 0, 0, 8, 1, 0, 60, 9, 2, 0, 0}, ctx);
    check(b_is(r2, "over_current_alarm", false) && b_is(r2, "over_voltage_alarm", false) && b_is(r2, "reverse_energy_alarm", false) && b_is(r2, "device_locating", false) &&
          i_of(r2, "over_current_threshold", 63) && i_of(r2, "over_voltage_threshold", 250), "t22_spm01v25: a flag byte 2 / 255 / 3 is OFF, as z2m (it was published as ON); the values still publish");
    // Exposes: the nine keys are StateSet with z2m's bounds (tuya.ts:19382-19397); the high-power pair stays State.
    t22_expose(*d, "data_report_duration", ExposeType::Numeric, Access::StateSet, 5, 3600, "s", who);
    t22_expose(*d, "over_current_threshold", ExposeType::Numeric, Access::StateSet, 1, 63, "A", who);
    t22_expose(*d, "over_voltage_threshold", ExposeType::Numeric, Access::StateSet, 220, 280, "V", who);
    t22_expose(*d, "under_voltage_threshold", ExposeType::Numeric, Access::StateSet, 100, 220, "V", who);
    for (const char* k : {"over_current_alarm", "over_voltage_alarm", "under_voltage_alarm", "reverse_energy_alarm", "device_locating"})
        t22_expose(*d, k, ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
    const Expose* dd = find_expose(*d, "data_report_duration");
    check(dd && dd->description && std::strstr(dd->description, "V3.2.2"), "t22_spm01v25: data_report_duration keeps z2m's firmware warning (V3.2.2)");
    const Expose* hp = find_expose(*d, "high_power_threshold");
    check(hp && hp->access == Access::State && !encode(*d, "high_power_threshold", uval(5), t22_ctx(kept)).ok, "t22_spm01v25: high_power_threshold stays read-only");
    check(!encode(*d, "unbalanced_load_threshold", uval(10), t22_ctx(kept)).ok && !encode(*d, "phase_loss_alarm", bval(true), t22_ctx(kept)).ok,
          "t22_spm01v25: SPM02's unbalanced_load / phase_loss keys are not written on a SPM01V2.5");
    // The frame is a setData (command 0) frame like the other DP writes of the definition.
    {
        std::uint8_t buf[96] = {};
        const TzDispatchResult tr = dispatch_to_zigbee(*d, "device_locating", bval(true), t22_ctx(kept), std::span<std::uint8_t>(buf, sizeof buf));
        check(tr.ok && tr.cluster_id == 0xEF00 && tr.command_id == 0x00 && tr.frame_size == 9 + 24, "t22_spm01v25: cluster 0xEF00, command 0, 33 bytes");
    }
}

// ── SPM02 (TS0601 / _TZE200_ / _TZE204_ / _TZE284_ves1ycwx; tuya.ts:19074-19130, spm02Thresholds :910-992) ──
void t22_spm02() {
    const char* const who = "t22_spm02";
    char what[260];
    const T22Kept kept = {
        {"over_current_alarm", "1"}, {"over_current_threshold", "60"}, {"unbalanced_load_alarm", "0"}, {"unbalanced_load_threshold", "10"},
        {"over_voltage_alarm", "1"}, {"over_voltage_threshold", "253"}, {"under_voltage_alarm", "0"}, {"under_voltage_threshold", "180"},
        {"phase_loss_alarm", "1"}, {"reverse_energy_alarm", "1"}, {"device_locating", "0"},
    };
    // [1 over current] [2 unbalanced] [3 over voltage] [4 under voltage] [5 phase loss, 0] [7 reverse, 0] [9 locate, 0] = 28 bytes.
    struct S { std::uint8_t oc_on, oc, ub_on, ub, ov_on, ov, uv_on, uv, loss, rev, loc; };
    auto blk = [](const S& s) -> Bytes {
        return {1, s.oc_on, 0, s.oc, 2, s.ub_on, 0, s.ub, 3, s.ov_on, 0, s.ov, 4, s.uv_on, 0, s.uv, 5, s.loss, 0, 0, 7, s.rev, 0, 0, 9, s.loc, 0, 0};
    };
    const S base{1, 60, 0, 10, 1, 253, 0, 180, 1, 1, 0};
    for (const char* m : {"_TZE200_ves1ycwx", "_TZE204_ves1ycwx", "_TZE284_ves1ycwx"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "%s: %s resolves to SPM02", who, m);
        check(d != nullptr && is(d, "SPM02"), what);
        if (!d) continue;
        S s = base; s.oc = 32;
        std::snprintf(what, sizeof what, "%s: %s over_current_threshold 32 -> DP18 28 bytes", who, m);
        t22_write(*d, kept, "over_current_threshold", uval(32), t22_frame(0, 18, blk(s)), what);
    }
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_ves1ycwx");
    if (!d) return;
    auto with = [&](auto f) { S s = base; f(s); return t22_frame(0, 18, blk(s)); };
    t22_write(*d, kept, "over_current_alarm", bval(false), with([](S& s) { s.oc_on = 0; }), "t22_spm02: over_current_alarm false");
    t22_write(*d, kept, "unbalanced_load_threshold", uval(100), with([](S& s) { s.ub = 100; }), "t22_spm02: unbalanced_load_threshold 100 (max)");
    t22_write(*d, kept, "unbalanced_load_threshold", uval(1), with([](S& s) { s.ub = 1; }), "t22_spm02: unbalanced_load_threshold 1 (min)");
    t22_write(*d, kept, "unbalanced_load_alarm", str("ON"), with([](S& s) { s.ub_on = 1; }), "t22_spm02: unbalanced_load_alarm ON");
    t22_write(*d, kept, "over_voltage_threshold", uval(240), with([](S& s) { s.ov = 240; }), "t22_spm02: over_voltage_threshold 240");
    t22_write(*d, kept, "over_voltage_alarm", bval(false), with([](S& s) { s.ov_on = 0; }), "t22_spm02: over_voltage_alarm false");
    t22_write(*d, kept, "under_voltage_threshold", uval(150), with([](S& s) { s.uv = 150; }), "t22_spm02: under_voltage_threshold 150");
    t22_write(*d, kept, "under_voltage_alarm", bval(true), with([](S& s) { s.uv_on = 1; }), "t22_spm02: under_voltage_alarm true");
    t22_write(*d, kept, "phase_loss_alarm", bval(false), with([](S& s) { s.loss = 0; }), "t22_spm02: phase_loss_alarm false -> [5,0,0,0]");
    t22_write(*d, kept, "reverse_energy_alarm", bval(false), with([](S& s) { s.rev = 0; }), "t22_spm02: reverse_energy_alarm false -> [7,0,0,0]");
    t22_write(*d, kept, "device_locating", bval(true), with([](S& s) { s.loc = 1; }), "t22_spm02: device_locating true -> [9,1,0,0]");
    const T22Bad bad[] = {
        {"unbalanced_load_threshold", uval(0), "0"}, {"unbalanced_load_threshold", uval(101), "101"}, {"over_current_threshold", uval(64), "64"},
        {"over_voltage_threshold", uval(219), "219"}, {"under_voltage_threshold", uval(221), "221"}, {"phase_loss_alarm", str("maybe"), "\"maybe\""},
        {"device_locating", uval(2), "2"}, {"over_current_alarm", str("loud"), "\"loud\""},
    };
    for (const T22Bad& b : bad) {
        std::snprintf(what, sizeof what, "t22_spm02: %s %s is refused", b.key, b.why);
        t22_refused(*d, kept, b.key, b.v, what);
    }
    t22_each_missing(*d, kept, "phase_loss_alarm", bval(false),
                     {"over_current_alarm", "over_current_threshold", "unbalanced_load_alarm", "unbalanced_load_threshold", "over_voltage_alarm", "over_voltage_threshold",
                      "under_voltage_alarm", "under_voltage_threshold", "reverse_energy_alarm", "device_locating"}, who);
    // The report decode keeps its keys (ids 1-4 alarm + value, 5 / 7 / 9 flag only), a flag byte other than 1 is OFF.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 60, 2, 0, 0, 10, 3, 1, 0, 253, 4, 0, 0, 180, 5, 1, 0, 0, 7, 2, 0, 0, 9, 0, 0, 0}, ctx);
    check(b_is(r, "over_current_alarm", true) && i_of(r, "over_current_threshold", 60) && b_is(r, "unbalanced_load_alarm", false) && i_of(r, "unbalanced_load_threshold", 10) &&
          b_is(r, "over_voltage_alarm", true) && i_of(r, "over_voltage_threshold", 253) && b_is(r, "under_voltage_alarm", false) && i_of(r, "under_voltage_threshold", 180) &&
          b_is(r, "phase_loss_alarm", true) && b_is(r, "reverse_energy_alarm", false) && b_is(r, "device_locating", false) && !has(r, "dp_18"),
          "t22_spm02: DP18 report -> the eleven keys (reverse flag byte 2 is OFF)");
    // Exposes (tuya.ts:19092-19099).
    t22_expose(*d, "over_current_threshold", ExposeType::Numeric, Access::StateSet, 1, 63, "A", who);
    t22_expose(*d, "unbalanced_load_threshold", ExposeType::Numeric, Access::StateSet, 1, 100, "%", who);
    t22_expose(*d, "over_voltage_threshold", ExposeType::Numeric, Access::StateSet, 220, 280, "V", who);
    t22_expose(*d, "under_voltage_threshold", ExposeType::Numeric, Access::StateSet, 100, 220, "V", who);
    for (const char* k : {"over_current_alarm", "unbalanced_load_alarm", "over_voltage_alarm", "under_voltage_alarm", "phase_loss_alarm", "reverse_energy_alarm", "device_locating"})
        t22_expose(*d, k, ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
    check(!encode(*d, "data_report_duration", uval(60), t22_ctx(kept)).ok && !encode(*d, "high_power_alarm", bval(true), t22_ctx(kept)).ok,
          "t22_spm02: SPM01V2.5's data_report_duration / high_power keys are not written on a SPM02");
}

// ── data_report_duration fixed templates: SPM01V2 (tuya.ts:19144-19199), SPM02V2.5 (:19455-19506), SDM01 (:19622-19673) ──
// z2m builds the whole DP18 block from fixed factory records and the duration: no state is read. Records sent besides the duration:
// over current ON / 60 A [1,1,0,0x3C], unbalanced OFF / 10 % [2,0,0,0x0A] (32-byte ones), over voltage ON / 253 V [3,1,0,0xFD], under voltage OFF / 180 V
// [4,0,0,0xB4], phase loss ON [5,1,0,0] (32-byte ones), reverse energy ON [7,1,0,0], locate OFF [9,0,0,0].
void t22_templates() {
    const char* const who = "t22_templates";
    char what[260];
    auto t24 = [](std::uint8_t hi, std::uint8_t lo) { return t22_frame(0, 18, {1, 1, 0, 0x3C, 3, 1, 0, 0xFD, 4, 0, 0, 0xB4, 7, 1, 0, 0, 8, 1, hi, lo, 9, 0, 0, 0}); };
    auto t32 = [](std::uint8_t hi, std::uint8_t lo) {
        return t22_frame(0, 18, {1, 1, 0, 0x3C, 2, 0, 0, 0x0A, 3, 1, 0, 0xFD, 4, 0, 0, 0xB4, 5, 1, 0, 0, 7, 1, 0, 0, 8, 1, hi, lo, 9, 0, 0, 0});
    };
    // SPM01V2: _TZE200_ / _TZE204_ / _TZE284_qhlxve78, min 30.
    for (const char* m : {"_TZE200_qhlxve78", "_TZE204_qhlxve78", "_TZE284_qhlxve78"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "%s: %s resolves", who, m);
        check(d != nullptr, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "%s: SPM01V2 %s data_report_duration 60 -> the 24-byte DP18 frame [1,1,0,60, 3,1,0,253, 4,0,0,180, 7,1,0,0, 8,1,0,60, 9,0,0,0]", who, m);
        bytes_are(encode(*d, "data_report_duration", uval(60), t22_ctx({})), t24(0, 60), what);
    }
    const PreparedDefinition* v2 = resolve("TS0601", "_TZE204_qhlxve78");
    if (v2) {
        bytes_are(encode(*v2, "data_report_duration", uval(30), t22_ctx({})), t24(0, 30), "t22_templates: SPM01V2 30 -> 0x001E");
        bytes_are(encode(*v2, "data_report_duration", uval(29), t22_ctx({})), t24(0, 30), "t22_templates: SPM01V2 29 -> clamped to 30");
        bytes_are(encode(*v2, "data_report_duration", uval(1), t22_ctx({})), t24(0, 30), "t22_templates: SPM01V2 1 -> clamped to 30");
        bytes_are(encode(*v2, "data_report_duration", uval(3600), t22_ctx({})), t24(0x0E, 0x10), "t22_templates: SPM01V2 3600 -> 0x0E10");
        bytes_are(encode(*v2, "data_report_duration", uval(4000), t22_ctx({})), t24(0x0E, 0x10), "t22_templates: SPM01V2 4000 -> clamped to 3600");
        bytes_are(encode(*v2, "data_report_duration", real(59.5f), t22_ctx({})), t24(0, 60), "t22_templates: SPM01V2 59.5 -> Math.round 60");
        bytes_are(encode(*v2, "data_report_duration", real(59.4f), t22_ctx({})), t24(0, 59), "t22_templates: SPM01V2 59.4 -> 59");
        bytes_are(encode(*v2, "data_report_duration", str("120"), t22_ctx({})), t24(0, 120), "t22_templates: SPM01V2 \"120\" -> 120");
        bytes_are(encode(*v2, "data_report_duration", real(1e30f), t22_ctx({})), t24(0x0E, 0x10), "t22_templates: SPM01V2 a huge duration is clamped to 3600, as z2m");
        check(!encode(*v2, "data_report_duration", str("soon"), t22_ctx({})).ok && !encode(*v2, "data_report_duration", bval(true), t22_ctx({})).ok,
              "t22_templates: SPM01V2 a duration that is no number is refused (z2m would send 10)");
        t22_expose(*v2, "data_report_duration", ExposeType::Numeric, Access::Set, 30, 3600, nullptr, who);
        {   // the write also resets the other alarm records: the setting says so (SPM02V2.5 and SDM01 below the same, with their two more records)
            const Expose* e = find_expose(*v2, "data_report_duration");
            check(e && e->description && std::strstr(e->description, "also resets the meter's other alarm settings to the values the hub sends with it") &&
                  std::strstr(e->description, "over-current on at 60 A") && !std::strstr(e->description, "factory"),
                  "t22_templates: SPM01V2 data_report_duration says that it also resets the other alarm settings");
        }
        const Expose* e = find_expose(*v2, "data_report_duration");
        check(e && e->description && std::strstr(e->description, "V3.1.3"), "t22_templates: SPM01V2 keeps z2m's firmware warning (V3.1.3)");
        RuntimeContext& ctx = test_ctx();
        const DispatchResult r = tuya_report(*v2, 18, 0x00, {1, 1, 0, 60, 3, 1, 0, 253, 4, 0, 0, 180, 7, 1, 0, 0, 8, 1, 0, 60, 9, 0, 0, 0}, ctx);
        check(!has(r, "dp_18") && !has(r, "data_report_duration"), "t22_templates: SPM01V2 a DP18 report publishes nothing (z2m has no from), not as dp_18 either");
    }
    // SPM02V2.5: _TZE200_ / _TZE204_ / _TZE284_ny94onlb, min 30, the 32-byte template.
    for (const char* m : {"_TZE200_ny94onlb", "_TZE204_ny94onlb", "_TZE284_ny94onlb"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "%s: %s resolves", who, m);
        check(d != nullptr, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "%s: SPM02V2.5 %s data_report_duration 60 -> the 32-byte DP18 frame", who, m);
        bytes_are(encode(*d, "data_report_duration", uval(60), t22_ctx({})), t32(0, 60), what);
    }
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_ny94onlb")) {
        bytes_are(encode(*d, "data_report_duration", uval(10), t22_ctx({})), t32(0, 30), "t22_templates: SPM02V2.5 10 -> clamped to 30");
        bytes_are(encode(*d, "data_report_duration", uval(3600), t22_ctx({})), t32(0x0E, 0x10), "t22_templates: SPM02V2.5 3600 -> 0x0E10");
        bytes_are(encode(*d, "data_report_duration", uval(9999), t22_ctx({})), t32(0x0E, 0x10), "t22_templates: SPM02V2.5 9999 -> clamped to 3600");
        t22_expose(*d, "data_report_duration", ExposeType::Numeric, Access::Set, 30, 3600, nullptr, who);
        {
            const Expose* e = find_expose(*d, "data_report_duration");
            check(e && e->description && std::strstr(e->description, "also resets the meter's other alarm settings to the values the hub sends with it") &&
                  std::strstr(e->description, "unbalanced load off at 10 %") && std::strstr(e->description, "phase loss on") && !std::strstr(e->description, "factory"),
                  "t22_templates: SPM02V2.5 data_report_duration says that it also resets the other alarm settings (incl. unbalanced load and phase loss)");
        }
        const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 60, 2, 0, 0, 10, 3, 1, 0, 253, 4, 0, 0, 180, 5, 1, 0, 0, 7, 1, 0, 0, 8, 1, 0, 60, 9, 0, 0, 0}, test_ctx());
        check(!has(r, "dp_18") && !has(r, "data_report_duration"), "t22_templates: SPM02V2.5 a DP18 report publishes nothing");
    }
    // SDM01: _TZE200_ / _TZE204_ugekduaj, 5..3600, the value is sent twice (the meter reports twice within the interval).
    for (const char* m : {"_TZE200_ugekduaj", "_TZE204_ugekduaj"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        std::snprintf(what, sizeof what, "%s: %s resolves", who, m);
        check(d != nullptr, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "%s: SDM01 %s data_report_duration 60 -> value x 2 = 120 in the 32-byte frame", who, m);
        bytes_are(encode(*d, "data_report_duration", uval(60), t22_ctx({})), t32(0, 120), what);
    }
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_ugekduaj")) {
        bytes_are(encode(*d, "data_report_duration", uval(5), t22_ctx({})), t32(0, 10), "t22_templates: SDM01 5 -> 10");
        bytes_are(encode(*d, "data_report_duration", uval(3), t22_ctx({})), t32(0, 10), "t22_templates: SDM01 3 -> clamped to 5, sent as 10");
        bytes_are(encode(*d, "data_report_duration", uval(30), t22_ctx({})), t32(0, 60), "t22_templates: SDM01 30 -> 60");
        bytes_are(encode(*d, "data_report_duration", uval(3600), t22_ctx({})), t32(0x1C, 0x20), "t22_templates: SDM01 3600 -> 7200 = 0x1C20");
        bytes_are(encode(*d, "data_report_duration", uval(4000), t22_ctx({})), t32(0x1C, 0x20), "t22_templates: SDM01 4000 -> clamped to 3600, 7200");
        bytes_are(encode(*d, "data_report_duration", real(7.5f), t22_ctx({})), t32(0, 16), "t22_templates: SDM01 7.5 -> Math.round 8, x 2 = 16");
        check(!encode(*d, "data_report_duration", str("soon"), t22_ctx({})).ok, "t22_templates: SDM01 a duration that is no number is refused");
        t22_expose(*d, "data_report_duration", ExposeType::Numeric, Access::Set, 5, 3600, nullptr, who);
        {
            const Expose* e = find_expose(*d, "data_report_duration");
            check(e && e->description && std::strstr(e->description, "also resets the meter's other alarm settings to the values the hub sends with it") &&
                  std::strstr(e->description, "unbalanced load off at 10 %") && std::strstr(e->description, "phase loss on") && !std::strstr(e->description, "factory"),
                  "t22_templates: SDM01 data_report_duration says that it also resets the other alarm settings (incl. unbalanced load and phase loss)");
        }
        const DispatchResult r = tuya_report(*d, 18, 0x00, {1, 1, 0, 60, 2, 0, 0, 10, 3, 1, 0, 253, 4, 0, 0, 180, 5, 1, 0, 0, 7, 1, 0, 0, 8, 1, 0, 60, 9, 0, 0, 0}, test_ctx());
        check(!has(r, "dp_18") && !has(r, "data_report_duration"), "t22_templates: SDM01 a DP18 report publishes nothing");
        // The other rows of the shared table keep working.
        const DispatchResult en = tuya_report(*d, 1, 0x02, {0, 0, 0x04, 0xD2}, test_ctx());
        check(approx(f_of(en, "energy"), 12.34) && !has(en, "dp_1"), "t22_templates: SDM01 DP1 energy /100 still decodes");
    }
}

// ── TS0601_rcbo (TS0601 / _TZE200_hkdl5fmv, _TZE284_hkdl5fmv; tuya.ts:16892, tzLocal.TS0601_rcbo_threshold :1441-1495) ──
void t22_rcbo_decode() {
    const char* const who = "t22_rcbo_decode";
    for (const char* m : {"_TZE200_hkdl5fmv", "_TZE284_hkdl5fmv"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char what[200];
        std::snprintf(what, sizeof what, "%s: %s resolves", who, m);
        check(d != nullptr, what);
        if (!d) continue;
        RuntimeContext& ctx = test_ctx();
        // DP110 hochVoltageThreshold (legacy.ts:2793): [ov be16 /10, trip, alarm, uv be16 /10, trip, alarm].
        const DispatchResult v = tuya_report(*d, 110, 0x00, {0x0A, 0xF0, 1, 0, 0x05, 0xDC, 0, 1}, ctx);
        std::snprintf(what, sizeof what, "%s: %s DP110 [0AF0,1,0, 05DC,0,1] -> over_voltage 280 trip ON alarm OFF, under_voltage 150 trip OFF alarm ON", who, m);
        check(approx(f_of(v, "over_voltage_threshold"), 280.0) && b_is(v, "over_voltage_trip", true) && b_is(v, "over_voltage_alarm", false) &&
              approx(f_of(v, "under_voltage_threshold"), 150.0) && b_is(v, "under_voltage_trip", false) && b_is(v, "under_voltage_alarm", true) && !has(v, "dp_110"), what);
        const DispatchResult v2 = tuya_report(*d, 110, 0x00, {0x09, 0xC9, 0, 1, 0x01, 0xF4, 1, 0}, ctx);
        check(approx(f_of(v2, "over_voltage_threshold"), 250.5) && approx(f_of(v2, "under_voltage_threshold"), 50.0), "t22_rcbo_decode: DP110 0.1 V steps (250.5, 50.0)");
        // DP111 hochCurrentThreshold: [oc be24 /1000, trip, alarm].
        const DispatchResult c = tuya_report(*d, 111, 0x00, {0x00, 0xF6, 0x18, 1, 0}, ctx);
        check(approx(f_of(c, "over_current_threshold"), 63.0) && b_is(c, "over_current_trip", true) && b_is(c, "over_current_alarm", false) && !has(c, "dp_111"),
              "t22_rcbo_decode: DP111 [00F618,1,0] -> over_current 63 trip ON alarm OFF");
        check(approx(f_of(tuya_report(*d, 111, 0x00, {0x01, 0x86, 0xA0, 0, 1}, ctx), "over_current_threshold"), 100.0), "t22_rcbo_decode: DP111 24 bits: 100000 -> 100");
        // DP112 hochTemperatureThreshold: [t (a set high bit is negative: (v - 128) * -1), trip, alarm].
        const DispatchResult t = tuya_report(*d, 112, 0x00, {0x50, 1, 0}, ctx);
        check(i_of(t, "over_temperature_threshold", 80) && b_is(t, "over_temperature_trip", true) && b_is(t, "over_temperature_alarm", false) && !has(t, "dp_112"),
              "t22_rcbo_decode: DP112 [80,1,0] -> over_temperature 80 trip ON alarm OFF");
        check(i_of(tuya_report(*d, 112, 0x00, {0x85, 0, 1}, ctx), "over_temperature_threshold", -5), "t22_rcbo_decode: DP112 0x85 -> -5");
        // DP109 hochLeakageParameters: [days, hours, auto, leak be16, trip, alarm, self_test].
        const DispatchResult l = tuya_report(*d, 109, 0x00, {7, 10, 1, 0, 30, 1, 0, 0}, ctx);
        check(i_of(l, "self_test_auto_days", 7) && i_of(l, "self_test_auto_hours", 10) && b_is(l, "self_test_auto", true) && i_of(l, "over_leakage_current_threshold", 30) &&
              b_is(l, "over_leakage_current_trip", true) && b_is(l, "over_leakage_current_alarm", false) && s_is(l, "self_test", "clear") && !has(l, "dp_109"),
              "t22_rcbo_decode: DP109 [7,10,1,0,30,1,0,0] -> days 7, hours 10, auto ON, leakage 30 trip ON alarm OFF, self_test clear");
        check(s_is(tuya_report(*d, 109, 0x00, {0, 0, 0, 0x01, 0x2C, 0, 1, 1}, ctx), "self_test", "test") &&
              i_of(tuya_report(*d, 109, 0x00, {0, 0, 0, 0x01, 0x2C, 0, 1, 1}, ctx), "over_leakage_current_threshold", 300),
              "t22_rcbo_decode: DP109 byte 7 = 1 -> self_test test; 16-bit leakage 300");
        // A payload shorter than the record publishes nothing (z2m would publish NaN).
        check(!has(tuya_report(*d, 110, 0x00, {0x0A, 0xF0, 1, 0, 0x05, 0xDC, 0}, ctx), "over_voltage_threshold") && !has(tuya_report(*d, 111, 0x00, {0, 0xF6, 0x18, 1}, ctx), "over_current_threshold") &&
              !has(tuya_report(*d, 112, 0x00, {0x50, 1}, ctx), "over_temperature_threshold") && !has(tuya_report(*d, 109, 0x00, {7, 10, 1, 0, 30, 1, 0}, ctx), "self_test"),
              "t22_rcbo_decode: a payload shorter than its record publishes nothing");
        // DP116 hochLocking: trip = value ? "trip" : "clear".
        check(s_is(tuya_report(*d, 116, 0x01, {1}, ctx), "trip", "trip") && s_is(tuya_report(*d, 116, 0x01, {0}, ctx), "trip", "clear"), "t22_rcbo_decode: DP116 true -> trip \"trip\", false -> \"clear\"");
        // The earlier rows are untouched.
        check(b_is(tuya_report(*d, 1, 0x01, {1}, ctx), "state", true) && b_is(tuya_report(*d, 29, 0x01, {1}, ctx), "child_lock", true) &&
              approx(f_of(tuya_report(*d, 101, 0x00, {0x08, 0xFC}, ctx), "voltage"), 230.0), "t22_rcbo_decode: state / child_lock / voltage still decode");
    }
}

void t22_rcbo_write() {
    const char* const who = "t22_rcbo_write";
    char what[260];
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_hkdl5fmv");
    const PreparedDefinition* d2 = resolve("TS0601", "_TZE284_hkdl5fmv");
    if (!d || !d2) { check(false, "t22_rcbo_write: both fingerprints resolve"); return; }
    const T22Kept kV = {{"over_voltage_threshold", "280"}, {"over_voltage_trip", "1"}, {"over_voltage_alarm", "0"},
                        {"under_voltage_threshold", "150"}, {"under_voltage_trip", "0"}, {"under_voltage_alarm", "1"}};
    const T22Kept kC = {{"over_current_threshold", "63"}, {"over_current_trip", "1"}, {"over_current_alarm", "0"}};
    const T22Kept kT = {{"over_temperature_threshold", "80"}, {"over_temperature_trip", "0"}, {"over_temperature_alarm", "1"}};
    const T22Kept kL = {{"self_test_auto_days", "7"}, {"self_test_auto_hours", "10"}, {"self_test_auto", "1"}, {"over_leakage_current_threshold", "30"},
                        {"over_leakage_current_trip", "1"}, {"over_leakage_current_alarm", "0"}, {"self_test", "test"}};
    auto f = [](std::uint8_t dp, const Bytes& p) { return t22_frame(0x04, dp, p); };   // sendData, as z2m's sendDataPointRaw(..., "sendData")
    for (const PreparedDefinition* m : {d, d2}) {
        std::snprintf(what, sizeof what, "%s: %s over_voltage_threshold 250 -> DP110 sendData [0x09C4, 1, 0, 0x05DC, 0, 1] (the others from the state)", who, m == d ? "_TZE200" : "_TZE284");
        t22_write(*m, kV, "over_voltage_threshold", uval(250), f(110, {0x09, 0xC4, 1, 0, 0x05, 0xDC, 0, 1}), what);
    }
    // DP110: Math.round(v * 10) as be16, then trip, alarm; for each of the six keys.
    t22_write(*d, kV, "over_voltage_threshold", real(250.5f), f(110, {0x09, 0xC9, 1, 0, 0x05, 0xDC, 0, 1}), "t22_rcbo_write: over_voltage_threshold 250.5 -> 2505");
    t22_write(*d, kV, "over_voltage_threshold", uval(200), f(110, {0x07, 0xD0, 1, 0, 0x05, 0xDC, 0, 1}), "t22_rcbo_write: over_voltage_threshold 200 (min)");
    t22_write(*d, kV, "over_voltage_threshold", uval(300), f(110, {0x0B, 0xB8, 1, 0, 0x05, 0xDC, 0, 1}), "t22_rcbo_write: over_voltage_threshold 300 (max)");
    t22_write(*d, kV, "over_voltage_trip", bval(false), f(110, {0x0A, 0xF0, 0, 0, 0x05, 0xDC, 0, 1}), "t22_rcbo_write: over_voltage_trip false");
    t22_write(*d, kV, "over_voltage_alarm", str("ON"), f(110, {0x0A, 0xF0, 1, 1, 0x05, 0xDC, 0, 1}), "t22_rcbo_write: over_voltage_alarm \"ON\"");
    t22_write(*d, kV, "under_voltage_threshold", uval(120), f(110, {0x0A, 0xF0, 1, 0, 0x04, 0xB0, 0, 1}), "t22_rcbo_write: under_voltage_threshold 120 -> 1200");
    t22_write(*d, kV, "under_voltage_threshold", uval(50), f(110, {0x0A, 0xF0, 1, 0, 0x01, 0xF4, 0, 1}), "t22_rcbo_write: under_voltage_threshold 50 (min of the superset: _TZE200_hkdl5fmv reports 50)");
    t22_write(*d, kV, "under_voltage_threshold", uval(215), f(110, {0x0A, 0xF0, 1, 0, 0x08, 0x66, 0, 1}), "t22_rcbo_write: under_voltage_threshold 215 (max)");
    t22_write(*d, kV, "under_voltage_trip", bval(true), f(110, {0x0A, 0xF0, 1, 0, 0x05, 0xDC, 1, 1}), "t22_rcbo_write: under_voltage_trip true");
    t22_write(*d, kV, "under_voltage_alarm", bval(false), f(110, {0x0A, 0xF0, 1, 0, 0x05, 0xDC, 0, 0}), "t22_rcbo_write: under_voltage_alarm false");
    // DP111: Math.round(v * 1000) as be24, trip, alarm.
    t22_write(*d, kC, "over_current_threshold", uval(32), f(111, {0x00, 0x7D, 0x00, 1, 0}), "t22_rcbo_write: over_current_threshold 32 -> DP111 [32000 be24, 1, 0]");
    t22_write(*d, kC, "over_current_threshold", uval(1), f(111, {0x00, 0x03, 0xE8, 1, 0}), "t22_rcbo_write: over_current_threshold 1 (min)");
    t22_write(*d, kC, "over_current_threshold", uval(100), f(111, {0x01, 0x86, 0xA0, 1, 0}), "t22_rcbo_write: over_current_threshold 100 (max) -> 100000 needs the third byte");
    t22_write(*d, kC, "over_current_threshold", real(63.5f), f(111, {0x00, 0xF8, 0x0C, 1, 0}), "t22_rcbo_write: over_current_threshold 63.5 -> 63500");
    t22_write(*d, kC, "over_current_trip", bval(false), f(111, {0x00, 0xF6, 0x18, 0, 0}), "t22_rcbo_write: over_current_trip false");
    t22_write(*d, kC, "over_current_alarm", bval(true), f(111, {0x00, 0xF6, 0x18, 1, 1}), "t22_rcbo_write: over_current_alarm true");
    // DP112: [t or |t| + 128, trip, alarm].
    t22_write(*d, kT, "over_temperature_threshold", uval(85), f(112, {85, 0, 1}), "t22_rcbo_write: over_temperature_threshold 85 -> DP112 [85, 0, 1]");
    t22_write(*d, kT, "over_temperature_threshold", uval(30), f(112, {30, 0, 1}), "t22_rcbo_write: over_temperature_threshold 30 (min)");
    t22_write(*d, kT, "over_temperature_threshold", uval(100), f(112, {100, 0, 1}), "t22_rcbo_write: over_temperature_threshold 100 (max)");
    t22_write(*d, kT, "over_temperature_trip", bval(true), f(112, {80, 1, 1}), "t22_rcbo_write: over_temperature_trip true");
    t22_write(*d, kT, "over_temperature_alarm", bval(false), f(112, {80, 0, 0}), "t22_rcbo_write: over_temperature_alarm false");
    t22_write(*d, t22_set(kT, "over_temperature_threshold", "-5"), "over_temperature_trip", bval(true), f(112, {133, 1, 1}),
              "t22_rcbo_write: a kept threshold of -5 goes back as |t| + 128 = 133");
    // DP109: [days, hours, auto, leak be16, trip, alarm, 0]; byte 7 starts a trip test: 0, though the state says self_test "test".
    t22_write(*d, kL, "over_leakage_current_threshold", uval(50), f(109, {7, 10, 1, 0, 50, 1, 0, 0}), "t22_rcbo_write: over_leakage_current_threshold 50 -> DP109 (byte 7 is 0 although self_test is \"test\")");
    t22_write(*d, kL, "over_leakage_current_threshold", uval(10), f(109, {7, 10, 1, 0, 10, 1, 0, 0}), "t22_rcbo_write: over_leakage_current_threshold 10 (min)");
    t22_write(*d, kL, "over_leakage_current_threshold", uval(100), f(109, {7, 10, 1, 0, 100, 1, 0, 0}), "t22_rcbo_write: over_leakage_current_threshold 100 (max)");
    t22_write(*d, kL, "over_leakage_current_trip", bval(false), f(109, {7, 10, 1, 0, 30, 0, 0, 0}), "t22_rcbo_write: over_leakage_current_trip false");
    t22_write(*d, kL, "over_leakage_current_alarm", bval(true), f(109, {7, 10, 1, 0, 30, 1, 1, 0}), "t22_rcbo_write: over_leakage_current_alarm true");
    // Out of the expose range (tuya.ts:16947-17007): refused.
    const T22Bad bad[] = {
        {"over_voltage_threshold", uval(199), "199"}, {"over_voltage_threshold", uval(301), "301"}, {"under_voltage_threshold", uval(49), "49"},
        {"under_voltage_threshold", uval(216), "216"}, {"over_current_threshold", uval(0), "0"}, {"over_current_threshold", uval(101), "101"},
        {"over_current_threshold", real(0.5f), "0.5"}, {"over_temperature_threshold", uval(29), "29"}, {"over_temperature_threshold", uval(101), "101"},
        {"over_leakage_current_threshold", uval(9), "9"}, {"over_leakage_current_threshold", uval(101), "101"}, {"over_voltage_threshold", str("high"), "\"high\""},
        {"over_voltage_trip", str("maybe"), "\"maybe\""}, {"over_current_alarm", uval(2), "2"}, {"over_leakage_current_trip", real(0.5f), "0.5"},
    };
    for (const T22Bad& b : bad) {
        const T22Kept& k = std::strstr(b.key, "voltage") ? kV : !std::strncmp(b.key, "over_current", 12) ? kC : !std::strncmp(b.key, "over_temperature", 16) ? kT : kL;
        std::snprintf(what, sizeof what, "t22_rcbo_write: %s %s is refused", b.key, b.why);
        t22_refused(*d, k, b.key, b.v, what);
    }
    // A setting of the same record the hub has not seen: refused. z2m would send its default (80 C, 280 V, 150 V, 63 A, 30 mA, trip / alarm OFF,
    // self test 0 days / 0 h) and so switch off a trip the user had on.
    t22_each_missing(*d, kV, "over_voltage_threshold", uval(250),
                     {"over_voltage_threshold", "over_voltage_trip", "over_voltage_alarm", "under_voltage_threshold", "under_voltage_trip", "under_voltage_alarm"}, who);
    t22_each_missing(*d, kV, "under_voltage_alarm", bval(true),
                     {"over_voltage_threshold", "over_voltage_trip", "over_voltage_alarm", "under_voltage_threshold", "under_voltage_trip", "under_voltage_alarm"}, who);
    t22_each_missing(*d, kC, "over_current_trip", bval(true), {"over_current_threshold", "over_current_trip", "over_current_alarm"}, who);
    t22_each_missing(*d, kT, "over_temperature_alarm", bval(true), {"over_temperature_threshold", "over_temperature_trip", "over_temperature_alarm"}, who);
    t22_each_missing(*d, kL, "over_leakage_current_threshold", uval(40),
                     {"self_test_auto_days", "self_test_auto_hours", "self_test_auto", "over_leakage_current_threshold", "over_leakage_current_trip", "over_leakage_current_alarm"}, who);
    t22_refused(*d, {}, "over_current_threshold", uval(32), "t22_rcbo_write: nothing kept at all: over_current_threshold is refused");
    t22_refused(*d, t22_set(kC, "over_current_trip", "maybe"), "over_current_threshold", uval(32), "t22_rcbo_write: a kept trip that is no ON / OFF is unknown: refused");
    t22_refused(*d, t22_set(kL, "self_test_auto_days", "300"), "over_leakage_current_threshold", uval(40), "t22_rcbo_write: a kept self-test day count that does not fit a byte: refused");
    // A kept threshold outside the expose range (the device's own value, e.g. 50 V under voltage on some units) goes back unchanged.
    t22_write(*d, t22_set(kV, "under_voltage_threshold", "40"), "over_voltage_trip", bval(false), f(110, {0x0A, 0xF0, 0, 0, 0x01, 0x90, 0, 1}),
              "t22_rcbo_write: a kept under_voltage_threshold of 40 (the device's own) is sent back unchanged");
    // Several keys of one record in one message: one frame, all of them consumed; the keys of another record are not touched.
    {
        const KeyValue msg[] = {{"over_voltage_threshold", uval(250)}, {"over_voltage_trip", bval(false)}, {"over_current_threshold", uval(32)}};
        RuntimeContext& c = t22_ctx(t22_without(t22_without(kV, "over_voltage_threshold"), "over_voltage_trip"));
        for (const T21Kept& k : kC) g_t21_kept.push_back(k);
        c.tz_message = msg; c.tz_message_count = 3;
        bytes_are(encode(*d, "over_voltage_threshold", uval(250), c), f(110, {0x09, 0xC4, 0, 0, 0x05, 0xDC, 0, 1}),
                  "t22_rcbo_write: over_voltage threshold + trip in one message (neither kept) -> one DP110 frame");
        check((c.tz_consumed & 2u) != 0 && (c.tz_consumed & 4u) == 0, "t22_rcbo_write: the trip key is consumed, the over_current key of the other record is not");
        bytes_are(encode(*d, "over_current_threshold", uval(32), c), f(111, {0x00, 0x7D, 0x00, 1, 0}), "t22_rcbo_write: ... and over_current_threshold then writes its own DP111 frame");
    }
    // sendData (command 4), cluster 0xEF00.
    {
        std::uint8_t buf[96] = {};
        const TzDispatchResult tr = dispatch_to_zigbee(*d, "over_current_alarm", bval(true), t22_ctx(kC), std::span<std::uint8_t>(buf, sizeof buf));
        check(tr.ok && tr.cluster_id == 0xEF00 && tr.command_id == 0x04 && tr.frame_size == 9 + 5 && buf[2] == 0x04, "t22_rcbo_write: cluster 0xEF00, command 4 (sendData), 14 bytes");
    }
    // The writes the definition had keep their frames (setData, command 0).
    t22_write(*d, {}, "state", bval(true), tuya_frame({1, 0x01, 0x00, 0x01, 0x01}), "t22_rcbo_write: state still writes DP1 bool (setData)");
    t22_write(*d, {}, "child_lock", bval(true), tuya_frame({29, 0x01, 0x00, 0x01, 0x01}), "t22_rcbo_write: child_lock still writes DP29 bool");
    check(!encode(*d, "voltage", real(230.0f), t22_ctx({})).ok, "t22_rcbo_write: voltage is still read-only");
    // Exposes (tuya.ts:16962-17015): the superset of the under voltage minimum (50, the _TZE200_ unit reports it).
    t22_expose(*d, "over_temperature_threshold", ExposeType::Numeric, Access::StateSet, 30, 100, "°C", who);
    t22_expose(*d, "over_voltage_threshold", ExposeType::Numeric, Access::StateSet, 200, 300, "V", who);
    t22_expose(*d, "under_voltage_threshold", ExposeType::Numeric, Access::StateSet, 50, 215, "V", who);
    t22_expose(*d, "over_current_threshold", ExposeType::Numeric, Access::StateSet, 1, 100, "A", who);
    t22_expose(*d, "over_leakage_current_threshold", ExposeType::Numeric, Access::StateSet, 10, 100, "mA", who);
    for (const char* k : {"over_temperature", "over_voltage", "under_voltage", "over_current", "over_leakage_current"}) {
        char t[64], a[64];
        std::snprintf(t, sizeof t, "%s_trip", k);
        std::snprintf(a, sizeof a, "%s_alarm", k);
        t22_expose(*d, t, ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
        t22_expose(*d, a, ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
    }
    t22_expose(*d, "self_test_auto_days", ExposeType::Numeric, Access::State, 0, 0, "d", who);
    t22_expose(*d, "self_test_auto_hours", ExposeType::Numeric, Access::State, 0, 0, "h", who);
    t22_expose(*d, "self_test_auto", ExposeType::Binary, Access::State, 0, 0, nullptr, who);
    t22_expose(*d, "self_test", ExposeType::Enum, Access::State, 0, 0, nullptr, who);
    t22_expose(*d, "trip", ExposeType::Enum, Access::StateSet, 0, 0, nullptr, who);
    t22_expose(*d, "clear_device_data", ExposeType::Enum, Access::Set, 0, 0, nullptr, who);
    // The keys the definition already decoded and wrote, listed with z2m's access (tuya.ts:16903-16920): a list with only the settings would hide them.
    t22_expose(*d, "state", ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
    t22_expose(*d, "child_lock", ExposeType::Binary, Access::StateSet, 0, 0, nullptr, who);
    t22_expose(*d, "countdown_timer", ExposeType::Numeric, Access::StateSet, 0, 86400, "s", who);
    t22_expose(*d, "voltage", ExposeType::Numeric, Access::State, 0, 0, "V", who);
    t22_expose(*d, "current", ExposeType::Numeric, Access::State, 0, 0, "A", who);
    t22_expose(*d, "power", ExposeType::Numeric, Access::State, 0, 0, "W", who);
    t22_expose(*d, "energy", ExposeType::Numeric, Access::State, 0, 0, "kWh", who);
    t22_expose(*d, "temperature", ExposeType::Numeric, Access::State, 0, 0, "°C", who);
    // Every expose the list names has a reader or a writer behind it (a StateSet / State key is decoded by this definition's fz or written by its tz).
    // Task 36 read the datapoint back (DP27, lib/legacy.ts:2774-2781), so z2m's expose is listed now: e.enum("power_on_behavior", ea.STATE_SET, ["off", "on", "previous"]), tuya.ts:16907.
    // (This line said `!find_expose(*d, "power_on_behavior")` while the hub did not read it back.)
    {
        const Expose* pb = find_expose(*d, "power_on_behavior");
        check(pb && pb->type == ExposeType::Enum && pb->access == Access::StateSet && pb->enum_count == 3, "t22_rcbo_write: power_on_behavior is the StateSet Enum off / on / previous (it is read back since Task 36)");
    }
}

void t22_rcbo_pulses() {
    const char* const who = "t22_rcbo_pulses";
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_hkdl5fmv");
    if (!d) { check(false, "t22_rcbo_pulses: _TZE284_hkdl5fmv resolves"); return; }
    // legacy.ts:6620-6638: trip "clear" -> sendDataPointBool(116, true, "sendData"); "trip" sends nothing; clear_device_data -> sendDataPointBool(115, true, "sendData").
    const Bytes trip = {0x01, 0x00, 0x04, 0x00, 0x01, 116, 0x01, 0x00, 0x01, 0x01};
    const Bytes clr  = {0x01, 0x00, 0x04, 0x00, 0x01, 115, 0x01, 0x00, 0x01, 0x01};
    bytes_are(encode(*d, "trip", str("clear"), t22_ctx({})), trip, "t22_rcbo_pulses: trip \"clear\" -> DP116 bool true, sendData");
    bytes_are(encode(*d, "clear_device_data", str(""), t22_ctx({})), clr, "t22_rcbo_pulses: clear_device_data \"\" (z2m's one enum value) -> DP115 bool true, sendData");
    bytes_are(encode(*d, "clear_device_data", str("clear"), t22_ctx({})), clr, "t22_rcbo_pulses: clear_device_data \"clear\" (the word the hub shows) -> DP115 bool true");
    check(!encode(*d, "trip", str("trip"), t22_ctx({})).ok, "t22_rcbo_pulses: trip \"trip\" sends nothing (z2m sends nothing; the breaker is never tripped by the hub)");
    check(!encode(*d, "trip", bval(true), t22_ctx({})).ok && !encode(*d, "trip", str("CLEAR2"), t22_ctx({})).ok && !encode(*d, "trip", uval(1), t22_ctx({})).ok,
          "t22_rcbo_pulses: trip with a Bool / 1 / another word is refused");
    check(!encode(*d, "clear_device_data", bval(true), t22_ctx({})).ok && !encode(*d, "clear_device_data", str("ON"), t22_ctx({})).ok &&
          !encode(*d, "clear_device_data", uval(1), t22_ctx({})).ok && !encode(*d, "clear_device_data", str("wipe"), t22_ctx({})).ok,
          "t22_rcbo_pulses: clear_device_data (it erases the energy data) takes only \"\" or \"clear\": a Bool / 1 / ON / another word is refused");
    {
        std::uint8_t buf[96] = {};
        const TzDispatchResult tr = dispatch_to_zigbee(*d, "trip", str("clear"), t22_ctx({}), std::span<std::uint8_t>(buf, sizeof buf));
        check(tr.ok && tr.cluster_id == 0xEF00 && tr.command_id == 0x04 && tr.frame_size == 10, "t22_rcbo_pulses: cluster 0xEF00, command 4");
    }
    (void)who;
}

// Hook table: the six new writers, each with its id, expander, encoder and keys; no two share an id.
void t22_hook_table() {
    const std::uint8_t ids[] = {tuya::kTuyaRawWriterMeterV25, tuya::kTuyaRawWriterMeterSpm02, tuya::kTuyaRawWriterDurationSpm01V2,
                                tuya::kTuyaRawWriterDurationSpm02V25, tuya::kTuyaRawWriterDurationSdm01, tuya::kTuyaRawWriterRcbo};
    for (std::uint8_t id : ids) {
        const tuya::TuyaRawWriter* w = nullptr;
        for (std::size_t i = 0; i < tuya::kTuyaRawWritersCount; ++i)
            if (tuya::kTuyaRawWriters[i].id == id) w = &tuya::kTuyaRawWriters[i];
        char what[120];
        std::snprintf(what, sizeof what, "t22_hook_table: writer id %u is registered with an expander, an encoder and keys", id);
        check(w && w->expand && w->encode && w->keys && w->n_keys > 0, what);
    }
    const tuya::TuyaDpMapEntry rows[] = {
        tuya::dp::meter_block(18, &tuya::kTuyaThreshold3, tuya::kTuyaRawWriterMeterV25), tuya::dp::meter_block(18, &tuya::kTuyaThreshold3, tuya::kTuyaRawWriterMeterSpm02),
        tuya::dp::report_duration(18, tuya::kTuyaRawWriterDurationSpm01V2), tuya::dp::report_duration(18, tuya::kTuyaRawWriterDurationSpm02V25),
        tuya::dp::report_duration(18, tuya::kTuyaRawWriterDurationSdm01), tuya::dp::rcbo_settings(110),
    };
    for (std::size_t i = 0; i < std::size(rows); ++i) {
        check(tuya::tuya_raw_writer(rows[i]) != nullptr, "t22_hook_table: every new row kind has a writer");
        for (std::size_t k = i + 1; k < std::size(rows); ++k)
            check(tuya::tuya_raw_writer(rows[i]) != tuya::tuya_raw_writer(rows[k]), "t22_hook_table: rows of different writers resolve to different writers");
    }
    check(tuya::tuya_raw_writer(rows[0]) && tuya::tuya_raw_writer(rows[0])->id == tuya::kTuyaRawWriterMeterV25 &&
          tuya::tuya_raw_writer(rows[1])->id == tuya::kTuyaRawWriterMeterSpm02, "t22_hook_table: two rows with one expander and two ids find their own writer");
}

// A value sent next to the written key in the SAME message is the user's too: it is range-checked and read as a switch word like the written one,
// and one bad value refuses the whole write (a protection frame never carries a value the user did not get checked). The refused write consumes
// nothing (TzDispatchResult::consumed is set only for a frame that goes out), so the sibling keys are not lost with it.
bool t22_message_refused(const PreparedDefinition& d, const T22Kept& kept, std::initializer_list<KeyValue> message, const char* key, const char* what) {
    std::vector<KeyValue> msg(message.begin(), message.end());
    RuntimeContext& c = t22_ctx(kept);
    c.tz_message = msg.data(); c.tz_message_count = static_cast<std::uint8_t>(msg.size());
    Value in{};
    for (const KeyValue& kv : msg) if (std::strcmp(kv.key, key) == 0) in = kv.value;
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, in, c, std::span<std::uint8_t>(buf, sizeof buf));
    const bool ok = !r.ok && r.consumed == 0;
    check(ok, what);
    return ok;
}
bool t22_message_writes(const PreparedDefinition& d, const T22Kept& kept, std::initializer_list<KeyValue> message, const char* key, const char* what) {
    std::vector<KeyValue> msg(message.begin(), message.end());
    RuntimeContext& c = t22_ctx(kept);
    c.tz_message = msg.data(); c.tz_message_count = static_cast<std::uint8_t>(msg.size());
    Value in{};
    for (const KeyValue& kv : msg) if (std::strcmp(kv.key, key) == 0) in = kv.value;
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, in, c, std::span<std::uint8_t>(buf, sizeof buf));
    check(r.ok, what);
    return r.ok;
}
void t22_same_message() {
    const T22Kept kMeter = {
        {"over_current_alarm", "1"}, {"over_current_threshold", "60"}, {"over_voltage_alarm", "1"}, {"over_voltage_threshold", "253"},
        {"under_voltage_alarm", "0"}, {"under_voltage_threshold", "180"}, {"reverse_energy_alarm", "1"}, {"data_report_duration", "60"},
        {"device_locating", "0"},
    };
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_iwn0gpzz")) {
        // SPM01V2.5: the controls first (the same messages with a sibling that fits go out), then the bad siblings.
        t22_message_writes(*d, kMeter, {{"over_current_threshold", uval(40)}, {"over_voltage_threshold", uval(280)}}, "over_current_threshold",
                           "t22_same_message: SPM01V2.5 {over_current_threshold 40, over_voltage_threshold 280} writes (control)");
        t22_message_writes(*d, kMeter, {{"over_current_threshold", uval(40)}, {"over_current_alarm", str("OFF")}}, "over_current_threshold",
                           "t22_same_message: SPM01V2.5 {over_current_threshold 40, over_current_alarm \"OFF\"} writes (control)");
        t22_message_refused(*d, kMeter, {{"over_current_threshold", uval(40)}, {"over_voltage_threshold", uval(300)}}, "over_current_threshold",
                            "t22_same_message: SPM01V2.5 {over_current_threshold 40, over_voltage_threshold 300}: 300 V is past 280, the whole write is refused");
        t22_message_refused(*d, kMeter, {{"over_current_threshold", uval(40)}, {"over_current_alarm", str("maybe")}}, "over_current_threshold",
                            "t22_same_message: SPM01V2.5 {over_current_threshold 40, over_current_alarm \"maybe\"}: a word that is no ON / OFF refuses the whole write");
    } else {
        check(false, "t22_same_message: _TZE204_iwn0gpzz resolves");
    }
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE200_hkdl5fmv")) {
        T22Kept k = {{"over_voltage_threshold", "280"}, {"over_voltage_trip", "1"}, {"over_voltage_alarm", "0"}, {"under_voltage_threshold", "150"},
                     {"under_voltage_trip", "0"}, {"under_voltage_alarm", "1"}, {"over_current_threshold", "63"}, {"over_current_trip", "1"},
                     {"over_current_alarm", "0"}};
        t22_message_writes(*d, k, {{"over_voltage_threshold", uval(250)}, {"under_voltage_threshold", uval(50)}}, "over_voltage_threshold",
                           "t22_same_message: rcbo {over_voltage_threshold 250, under_voltage_threshold 50} writes (control)");
        t22_message_writes(*d, k, {{"over_current_threshold", uval(32)}, {"over_current_trip", str("OFF")}}, "over_current_threshold",
                           "t22_same_message: rcbo {over_current_threshold 32, over_current_trip \"OFF\"} writes (control)");
        t22_message_refused(*d, k, {{"over_voltage_threshold", uval(250)}, {"under_voltage_threshold", uval(49)}}, "over_voltage_threshold",
                            "t22_same_message: rcbo {over_voltage_threshold 250, under_voltage_threshold 49}: 49 V is under 50, the whole write is refused");
        t22_message_refused(*d, k, {{"over_current_threshold", uval(32)}, {"over_current_trip", str("maybe")}}, "over_current_threshold",
                            "t22_same_message: rcbo {over_current_threshold 32, over_current_trip \"maybe\"}: a word that is no ON / OFF refuses the whole write");
    } else {
        check(false, "t22_same_message: _TZE200_hkdl5fmv resolves");
    }
}

void t22_raw_meters() {
    t22_spm01v25();
    t22_spm02();
    t22_templates();
    t22_rcbo_decode();
    t22_rcbo_write();
    t22_rcbo_pulses();
    t22_hook_table();
    t22_same_message();
}


// ── Task 23: thermostat day schedules, codec A ──────────────────────
// z2m lib/tuya.ts:2328-2387: thermostatScheduleDayMultiDP (= ...WithTransitionCount(4)), thermostatScheduleDayMultiDPWithTransitionCount(n,
// {scale 10, minTemperature 5, maxTemperature 35}) and thermostatScheduleDayMultiDPWithDayNumber(day, n, options). A day is [day] + n x [HH][MM][tHi][tLo]
// (day 0 for the first two, the day number for the third), the text "HH:MM/T.T" x n joined by one space. `from` reads transition i at bytes 1+4i
// ("%02d:%02d/%.1f" of byte, byte, ((hi << 8) + lo) / scale), `to` takes exactly n transitions split at " " and "/" and ":", hour 0..24, minute 0..60
// and floor(t * scale) from minTemperature * scale to maxTemperature * scale, and sends [day, h, m, floor >> 8, floor & 255 ...].
//   Deviations (all refusals where z2m would send garbage): a value that is no text, a transition whose hour / minute / temperature is no number
//   (z2m's NaN passes its checks and goes out as zero bytes), a payload shorter than 1 + 4n on decode (z2m prints NaN).
// The models below are the z2m definitions that use them, with the datapoint and the day number of each weekday (Monday first); the manufacturer
// names are the fingerprints ZHAC serves. HHST001's unit-dependent schedule (tuya.ts:2748-2767), AR331's trv603ScheduleConverter (tuya.ts:621-662,
// the same bytes), ZWT198_schedule (lib/tuya.ts:2631-2705) and X5H-GB-B (lib/legacy.ts:1608-1626, :4320-4345) are below.
struct T23Model { const char* z2m; int n; int dp[7]; int day[7]; const char* fps[24]; const char* ex; };   // ex: the example in the expose description
const T23Model kT23Models[] = {
    {"ME168_AVATTO", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE200_4aijvczq", "_TZE200_cxakecfo", "_TZE200_r5ksy7qo", "_TZE200_ybsqljjg"}, "06:00/21.0 08:00/16.0 12:00/21.0 14:00/16.0 18:00/21.0 22:00/16.0"},
    {"TRV26", 4, {17,18,19,20,21,22,23}, {1,2,3,4,5,6,7}, {"_TZE204_xdtnpp1a", "_TZE284_xdtnpp1a"}, "06:00/21.5 17:20/26 20:00/21 24:00/18"},
    {"TRV60_thermostat", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE284_ty5neqqo"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"EONE-230W", 4, {109,110,111,112,113,114,115}, {1,2,3,4,5,6,7}, {"_TZE200_awnadkan", "_TZE204_ca3i8m8p"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"EONE-BATB", 4, {109,110,111,112,113,114,115}, {1,2,3,4,5,6,7}, {"_TZE200_gtouvmvl"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"E25-BATB", 6, {109,110,111,112,113,114,115}, {0,0,0,0,0,0,0}, {"_TZE204_cg8hdnjv"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"EONE", 6, {109,110,111,112,113,114,115}, {0,0,0,0,0,0,0}, {"_TZE204_djurk6p5"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"E40", 4, {109,110,111,112,113,114,115}, {1,2,3,4,5,6,7}, {"_TZE204_glk6viwg", "_TZE204_lnxdk2ch"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TR-M2Z", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_k6rdmisz", "_TZE284_k6rdmisz"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"ZTRV-S01", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE200_ivdc0kwl"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"VNTH-T2_v2", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_p1qrtljn"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"VNTH-T2_v1", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_r7brscr6"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TR-M3Z", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_eekpf0ft", "_TZE284_eekpf0ft"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TYBAC-006", 4, {112,111,110,109,108,107,106}, {1,2,3,4,5,6,7}, {"_TZE204_mpbki2zm", "_TZE204_qujphad5"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_14", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_vjpaih9f", "_TZE284_vjpaih9f"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"AR331Pro", 8, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE284_nbv4tdaz"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_2", 4, {101,102,103,104,105,106,107}, {0,0,0,0,0,0,0}, {"_TZE200_0hg58wyk"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_3", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE200_4utwoz2", "_TZE200_4utwozi2", "_TZE200_6rdj8dzm", "_TZE200_9xfjixap", "_TZE200_bvu2wnxz", "_TZE200_d3z1ukqw", "_TZE200_jkfbph7l", "_TZE200_ow09xlxm", "_TZE200_rv6iuyxb", "_TZE200_rxntag7i", "_TZE200_rxq4iti9", "_TZE200_suxywabt", "_TZE200_yqgbrdyo", "_TZE204_o3x45p96", "_TZE204_ogx8u5z6", "_TZE284_c6wv4xyo", "_TZE284_o3x45p96", "_TZE284_ogx8u5z6", "_TZE284_p3dbf6qs", "_TZE284_rv6iuyxb"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_1", 4, {17,18,19,20,21,22,23}, {1,2,3,4,5,6,7}, {"_TZE200_a4bpgplm", "_TZE200_bvrlmajk", "_TZE200_dv8abrrz", "_TZE200_z1tyspqw"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_floor_thermostat", 4, {110,109,108,107,106,105,101}, {0,0,0,0,0,0,0}, {"_TZE200_edl8pz1k", "_TZE204_edl8pz1k"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_GTZ10", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE200_eo6xhfbo", "_TZE200_pbo8cj0z"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_5", 6, {33,34,28,29,30,31,32}, {6,7,1,2,3,4,5}, {"_TZE200_hvaxb2tc"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TRV602", 4, {17,18,19,20,21,22,23}, {1,2,3,4,5,6,7}, {"_TZE200_rtrmfadk", "_TZE204_9mjy74mp"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TRV601", 4, {17,18,19,20,21,22,23}, {1,2,3,4,5,6,7}, {"_TZE204_cvcu2p6e", "_TZE204_rtrmfadk"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"BAB-1413_Pro", 4, {17,18,19,20,21,22,23}, {1,2,3,4,5,6,7}, {"_TZE204_g2ki0ejr"}, "06:00/21.5 17:20/26 20:00/21 24:00/18"},
    {"TS0601_thermostat_4", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE204_pcdmj88b", "_TZE284_pcdmj88b"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"PRO-900Z", 4, {101,105,106,107,108,109,110}, {1,2,3,4,5,6,7}, {"_TZE204_tagezcph"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"BOT-R9V-ZB", 6, {65,66,67,68,69,70,71}, {1,2,3,4,5,6,7}, {"_TZE204_wc2w9t1s"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_thermostat_6", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE284_cgr0rhza"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    // Rows that were missing: AR331 (trv603ScheduleConverter(day), n = 4 and no range checks in z2m), ME173 (tuya.ts:12345-12351, WithDayNumber(day, 6)),
    // TS0601_floor_thermostat_006 (tuya.ts:23202-23208, MultiDP day 0), HHST001 (tuya.ts:25107-25113, DP112 = Monday .. DP106 = Sunday).
    {"AR331", 4, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE284_noixx2uz"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"ME173", 6, {28,29,30,31,32,33,34}, {1,2,3,4,5,6,7}, {"_TZE200_nhxzhga5"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"TS0601_floor_thermostat_006", 4, {110,109,108,107,106,105,101}, {0,0,0,0,0,0,0}, {"_TZE204_6a4vxfnv", "_TZE204_0hhou4yj"}, "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"},
    {"HHST001", 4, {112,111,110,109,108,107,106}, {1,2,3,4,5,6,7}, {"_TZE204_q12rv9gj", "_TZE284_zgisddrg", "_TZE284_ksqviprv", "_TZE284_6l44ypoc", "_TZE284_qvmmpbye"}, "06:00/20.0 12:00/20.0 18:00/20.0 22:00/20.0"},
};
const char* const kT23Keys[7] = {"schedule_monday", "schedule_tuesday", "schedule_wednesday", "schedule_thursday",
                                 "schedule_friday", "schedule_saturday", "schedule_sunday"};

// A day as the device sends it: [day] + n x [h, m, t hi, t lo]; hours 6, 8, ..., minutes 0 / 30, temperatures 15.0, 16.5, 18.0, ... (tenths).
Bytes t23_day(int n, int day, int scale = 10) {
    Bytes b = {static_cast<std::uint8_t>(day)};
    for (int i = 0; i < n; ++i) {
        const int t = scale == 10 ? 150 + 15 * i : 60 + 2 * i;
        b.insert(b.end(), {static_cast<std::uint8_t>(6 + 2 * i), static_cast<std::uint8_t>(i % 2 ? 30 : 0),
                           static_cast<std::uint8_t>(t >> 8), static_cast<std::uint8_t>(t & 255)});
    }
    return b;
}
// z2m `from` of those bytes: `${pad2(v[i])}:${pad2(v[i + 1])}/${(((v[i + 2] << 8) + v[i + 3]) / scale).toFixed(1)}`, joined by " ".
std::string t23_text(const Bytes& b, int n, int scale = 10) {
    std::string s;
    for (int i = 0; i < n; ++i) {
        const int at = 1 + 4 * i;
        char tmp[40];
        std::snprintf(tmp, sizeof tmp, "%s%02d:%02d/%.1f", i ? " " : "", b[at], b[at + 1], ((b[at + 2] << 8) + b[at + 3]) / static_cast<double>(scale));
        s += tmp;
    }
    return s;
}
Bytes t23_setdata(int dp, const Bytes& payload) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01, static_cast<std::uint8_t>(dp), 0x00, 0x00, static_cast<std::uint8_t>(payload.size())};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
// A write that must produce `payload` on `dp`.
bool t23_writes(const PreparedDefinition& d, const char* key, const std::string& text, int dp, const Bytes& payload, const char* what, RuntimeContext* ctx = nullptr) {
    return bytes_are(encode(d, key, str(text.c_str()), ctx ? *ctx : test_ctx()), t23_setdata(dp, payload), what);
}
bool t23_refuses(const PreparedDefinition& d, const char* key, const Value& v, const char* what, RuntimeContext* ctx = nullptr) {
    const bool ok = !encode(d, key, v, ctx ? *ctx : test_ctx()).ok;
    check(ok, what);
    return ok;
}
// Is `key` a writable text expose of `d`? A definition with no expose list of its own gets it derived from its datapoint map, as the hub does
// (exposes_from_dp_map; zhac_adapter).
// The expose of `key` as the hub lists it. The pointer of a derived one is valid until the next call.
const Expose* t23_expose(const PreparedDefinition& d, const char* key) {
    if (d.exposes_count) return find_expose(d, key);
    static Expose ex[96];
    static const char* labels[96];
    for (std::uint8_t i = 0; i < d.to_zigbee_count; ++i) {
        if (!d.to_zigbee[i] || d.to_zigbee[i]->fn != &tuya::tz_tuya_datapoints) continue;
        const std::size_t n = tuya::exposes_from_dp_map(*static_cast<const tuya::TuyaDatapointMap*>(d.to_zigbee[i]->user_config), ex, 96, labels, 96);
        for (std::size_t k = 0; k < n; ++k)
            if (std::strcmp(ex[k].name, key) == 0) return &ex[k];
    }
    return nullptr;
}
bool t23_text_expose(const PreparedDefinition& d, const char* key) {
    const Expose* x = t23_expose(d, key);
    return x && x->type == ExposeType::String && x->access == Access::StateSet;
}
// z2m scheduleAllDays (lib/tuya.ts:776-779): `Schedule for ${day}, example: "${example}"`.
bool t23_described(const PreparedDefinition& d, const char* key, const std::string& want) {
    const Expose* x = t23_expose(d, key);
    return x && x->description && want == x->description;
}
std::string t23_all_days(const char* key, const char* example) { return std::string("Schedule for ") + (key + 9) + ", example: \"" + example + "\""; }

// Every definition of every model: each weekday's datapoint decodes its own frame and writes it back byte for byte (the day byte is the day number
// of that row), and the key is a writable text expose.
void t23_all_rows() {
    for (const T23Model& m : kT23Models) {
        for (const char* fp : m.fps) {
            if (!fp) break;
            const PreparedDefinition* d = resolve("TS0601", fp);
            char what[220];
            if (!d) { std::snprintf(what, sizeof what, "t23_all_rows: %s %s resolves", m.z2m, fp); check(false, what); continue; }
            for (int w = 0; w < 7; ++w) {
                const Bytes frame = t23_day(m.n, m.day[w]);
                const std::string text = t23_text(frame, m.n);
                std::snprintf(what, sizeof what, "t23_all_rows: %s %s DP%d decodes to %s = %s", m.z2m, fp, m.dp[w], kT23Keys[w], text.c_str());
                check(s_is(tuya_report(*d, static_cast<std::uint8_t>(m.dp[w]), 0x00, frame, test_ctx()), kT23Keys[w], text.c_str()), what);
                std::snprintf(what, sizeof what, "t23_all_rows: %s %s %s writes DP%d with day byte %d", m.z2m, fp, kT23Keys[w], m.dp[w], m.day[w]);
                // HHST001 reads its unit from the kept `temperature_scale` (a write with no known unit is refused, see t23_hhst001).
                RuntimeContext& wctx = std::strcmp(m.z2m, "HHST001") == 0 ? t21_ctx({{"temperature_scale", "celsius"}}) : test_ctx();
                t23_writes(*d, kT23Keys[w], text, m.dp[w], frame, what, &wctx);
                std::snprintf(what, sizeof what, "t23_all_rows: %s %s exposes %s as a writable text", m.z2m, fp, kT23Keys[w]);
                check(t23_text_expose(*d, kT23Keys[w]), what);
                std::snprintf(what, sizeof what, "t23_all_rows: %s %s %s describes itself as z2m's scheduleAllDays does (the day, an example of %d transitions)", m.z2m, fp, kT23Keys[w], m.n);
                check(t23_described(*d, kT23Keys[w], t23_all_days(kT23Keys[w], m.ex)), what);
            }
        }
    }
}

// The values the brief and z2m's own converter fix, by hand: the day of the brief, n = 6, n = 8, day 0.
void t23_schedule_vectors() {
    const PreparedDefinition* t1 = resolve("TS0601", "_TZE200_a4bpgplm");   // TS0601_thermostat_1: DP17 Monday, WithDayNumber(1), n = 4
    if (!t1) { check(false, "t23_vectors: _TZE200_a4bpgplm resolves"); return; }
    const Bytes brief = {1, 6,0,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215};
    check(s_is(tuya_report(*t1, 17, 0x00, brief, test_ctx()), "schedule_monday", "06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"),
          "t23_vectors: [1, 6,0,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215] reads 06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5");
    bytes_are(encode(*t1, "schedule_monday", str("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), test_ctx()),
              {0x01, 0x00, 0x00, 0x00, 0x01, 0x11, 0x00, 0x00, 0x11, 0x01, 0x06, 0x00, 0x00, 0xC8, 0x0B, 0x1E, 0x00, 0xD2, 0x0D, 0x1E, 0x00, 0xC8, 0x11, 0x1E, 0x00, 0xD7},
              "t23_vectors: that text on Monday (DP17, day 1) writes the same bytes");
    bytes_are(encode(*t1, "schedule_tuesday", str("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), test_ctx()),
              {0x01, 0x00, 0x00, 0x00, 0x01, 0x12, 0x00, 0x00, 0x11, 0x02, 0x06, 0x00, 0x00, 0xC8, 0x0B, 0x1E, 0x00, 0xD2, 0x0D, 0x1E, 0x00, 0xC8, 0x11, 0x1E, 0x00, 0xD7},
              "t23_vectors: on Tuesday (DP18) the day byte is 2");
    // The day byte is not read: any value decodes the same, and a longer frame keeps its first four transitions (z2m `from` reads index 1 .. 13).
    Bytes other = brief; other[0] = 9;
    check(s_is(tuya_report(*t1, 17, 0x00, other, test_ctx()), "schedule_monday", "06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), "t23_vectors: the day byte is ignored on decode");
    Bytes longer = brief; longer.insert(longer.end(), {23, 0, 0, 160});
    check(s_is(tuya_report(*t1, 17, 0x00, longer, test_ctx()), "schedule_monday", "06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), "t23_vectors: extra bytes are left unread");
    // A frame too short for four transitions publishes nothing (z2m prints NaN); so does the old 12-byte layout.
    const Bytes shorter(brief.begin(), brief.end() - 1);
    check(!has(tuya_report(*t1, 17, 0x00, shorter, test_ctx()), "schedule_monday"), "t23_vectors: 16 bytes are not a day of four transitions");
    check(!has(tuya_report(*t1, 17, 0x00, {6, 0, 43, 17, 20, 52, 20, 0, 42, 24, 0, 36}, test_ctx()), "schedule_monday"), "t23_vectors: the old 12-byte layout is no schedule");

    // n = 6: thermostat_3 DP29 Tuesday (day 2).
    const PreparedDefinition* t3 = resolve("TS0601", "_TZE200_4utwoz2");
    const Bytes six = {2, 6,0,0,200, 8,0,0,180, 11,30,0,210, 13,30,0,200, 17,30,0,215, 22,0,0,160};
    const char* six_text = "06:00/20.0 08:00/18.0 11:30/21.0 13:30/20.0 17:30/21.5 22:00/16.0";
    if (t3) {
        check(s_is(tuya_report(*t3, 29, 0x00, six, test_ctx()), "schedule_tuesday", six_text), "t23_vectors: n = 6 reads six transitions");
        t23_writes(*t3, "schedule_tuesday", six_text, 29, six, "t23_vectors: n = 6 writes six transitions, day 2");
        t23_refuses(*t3, "schedule_tuesday", str("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), "t23_vectors: four transitions on an n = 6 row are refused");
        t23_refuses(*t3, "schedule_tuesday", str("06:00/20.0 08:00/18.0 11:30/21.0 13:30/20.0 17:30/21.5 22:00/16.0 23:00/16.0"), "t23_vectors: seven transitions on an n = 6 row are refused");
    } else check(false, "t23_vectors: _TZE200_4utwoz2 resolves");

    // n = 8: AR331Pro DP28 Monday (z2m's own example of the schedule).
    const PreparedDefinition* pro = resolve("TS0601", "_TZE284_nbv4tdaz");
    const Bytes eight = {1, 0,0,0,160, 6,0,0,205, 9,0,0,180, 12,0,0,210, 14,0,0,180, 17,0,0,210, 22,0,0,160, 23,0,0,160};
    const char* eight_text = "00:00/16.0 06:00/20.5 09:00/18.0 12:00/21.0 14:00/18.0 17:00/21.0 22:00/16.0 23:00/16.0";
    if (pro) {
        check(s_is(tuya_report(*pro, 28, 0x00, eight, test_ctx()), "schedule_monday", eight_text), "t23_vectors: n = 8 reads eight transitions");
        t23_writes(*pro, "schedule_monday", eight_text, 28, eight, "t23_vectors: n = 8 writes the 33 bytes of eight transitions");
        t23_refuses(*pro, "schedule_monday", str("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), "t23_vectors: four transitions on an n = 8 row are refused");
    } else check(false, "t23_vectors: _TZE284_nbv4tdaz resolves");

    // Day 0 (thermostatScheduleDayMultiDP): floor_thermostat DP110 Monday, the first byte is written 0 whatever the device sent.
    const PreparedDefinition* fl = resolve("TS0601", "_TZE200_edl8pz1k");
    if (fl) {
        check(s_is(tuya_report(*fl, 110, 0x00, other, test_ctx()), "schedule_monday", "06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), "t23_vectors: MultiDP reads the same bytes");
        Bytes zero = brief; zero[0] = 0;
        t23_writes(*fl, "schedule_monday", "06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5", 110, zero, "t23_vectors: MultiDP writes day byte 0");
    } else check(false, "t23_vectors: _TZE200_edl8pz1k resolves");

    // The row's own day number: thermostat_5 numbers the days from Wednesday (DP28 = schedule_wednesday = day 1, DP33 = schedule_monday = day 6).
    const PreparedDefinition* t5 = resolve("TS0601", "_TZE200_hvaxb2tc");
    if (t5) {
        Bytes mon = t23_day(6, 6);
        t23_writes(*t5, "schedule_monday", t23_text(mon, 6), 33, mon, "t23_vectors: thermostat_5 Monday is DP33, day 6");
        Bytes wed = t23_day(6, 1);
        t23_writes(*t5, "schedule_wednesday", t23_text(wed, 6), 28, wed, "t23_vectors: thermostat_5 Wednesday is DP28, day 1");
    } else check(false, "t23_vectors: _TZE200_hvaxb2tc resolves");
}

// The write checks of lib/tuya.ts:2354-2373, one by one, on a four-transition row (thermostat_1 DP17).
void t23_schedule_refusals() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_a4bpgplm");
    if (!d) { check(false, "t23_refusals: _TZE200_a4bpgplm resolves"); return; }
    auto w = [&](const char* text, const char* what) { return t23_refuses(*d, "schedule_monday", str(text), what); };
    auto day = [&](const char* first, const char* what, const Bytes& payload) {
        const std::string t = std::string(first) + " 11:30/21.0 13:30/20.0 17:30/21.5";
        t23_writes(*d, "schedule_monday", t, 17, payload, what);
    };
    // temperature: 5.0 .. 35.0 (floor(t * 10) from 50 to 350)
    w("06:00/36.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: \"06:00/36.0 ...\" is refused (above 35)");
    w("06:00/35.1 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: 35.1 is refused (floor 351 > 350)");
    w("06:00/4.9 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: 4.9 is refused (floor 49 < 50)");
    w("06:00/-3.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a negative temperature is refused");
    day("06:00/35.0", "t23_refusals: 35.0 is the highest temperature (350 = 0x015E)", {1, 6,0,1,0x5E, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/5.0", "t23_refusals: 5.0 is the lowest temperature (50)", {1, 6,0,0,50, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/35.04", "t23_refusals: 35.04 floors to 350 and is sent (z2m's check is on the floored value)", {1, 6,0,1,0x5E, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/20.99", "t23_refusals: 20.99 is cut to 209 (Math.floor, not round)", {1, 6,0,0,209, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/20.55", "t23_refusals: 20.55 is cut to 205", {1, 6,0,0,205, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/21", "t23_refusals: a temperature without a decimal is read (21 = 210)", {1, 6,0,0,210, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:00/20.0\xC2\xB0" "C", "t23_refusals: parseFloat stops at the unit: 20.0\xC2\xB0" "C is 200", {1, 6,0,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    // hour 0..24, minute 0..60
    w("25:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: hour 25 is refused");
    w("-1:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: hour -1 is refused");
    w("06:61/20.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: minute 61 is refused");
    day("24:00/20.0", "t23_refusals: 24:00 is accepted (z2m checks hour > 24)", {1, 24,0,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("06:60/20.0", "t23_refusals: minute 60 is accepted (z2m checks minute > 60)", {1, 6,60,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    day("6:5/20.0", "t23_refusals: 6:5 is hour 6, minute 5 (parseInt)", {1, 6,5,0,200, 11,30,0,210, 13,30,0,200, 17,30,0,215});
    // shape: exactly n transitions, "/" once, a time and a number
    w("06:00/20.0 11:30/21.0 13:30/20.0", "t23_refusals: three transitions on a four-transition row are refused");
    w("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5 20:00/17.0", "t23_refusals: five transitions are refused");
    w("06:00/20.0  11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: two spaces make an empty transition (split(\" \"), count 5)");
    w("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5 ", "t23_refusals: a trailing space makes a fifth, empty transition");
    w("", "t23_refusals: empty text is refused");
    w("06:00 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a transition with no \"/\" is refused (wrong transition format)");
    w("06:00/20.0/1 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a transition with two \"/\" is refused");
    w("0600/20.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a time with no \":\" (minute NaN) is refused (z2m would send zeros)");
    w("ab:cd/20.0 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a time that is no number is refused");
    w("06:00/hot 11:30/21.0 13:30/20.0 17:30/21.5", "t23_refusals: a temperature that is no number is refused");
    t23_refuses(*d, "schedule_monday", uval(5), "t23_refusals: a number is no schedule");
    t23_refuses(*d, "schedule_monday", bval(true), "t23_refusals: a Bool is no schedule");
    // The buffer of the hub's write is 64 bytes: eight transitions (33 + 9) fit, so the row is not cut short.
    std::uint8_t small[20] = {};
    const TzDispatchResult r = dispatch_to_zigbee(*d, "schedule_monday", str("06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5"), test_ctx(), std::span<std::uint8_t>(small, sizeof small));
    check(!r.ok, "t23_refusals: a buffer too small for the frame refuses (no partial frame)");
}

// A report of two datapoints in one frame, in that order (z2m reads the unit from any datapoint of the message; the hub sees the ones before).
DispatchResult t23_report2(const PreparedDefinition& d, const TuyaDpRecord& a, const TuyaDpRecord& b, RuntimeContext& ctx) {
    const TuyaDpRecord recs[2] = {a, b};
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    msg.transaction_sequence = 0x0001;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs, 2), d, raw, ctx);
}
// One write with a message of several keys; `consumed` is what the frame carries too.
struct T23Sent { bool ok = false; Bytes frame; std::uint32_t consumed = 0; };
T23Sent t23_send(const PreparedDefinition& d, const char* key, const Value& v, std::initializer_list<KeyValue> message, RuntimeContext& c) {
    std::vector<KeyValue> msg(message.begin(), message.end());
    c.tz_message = msg.empty() ? nullptr : msg.data();
    c.tz_message_count = static_cast<std::uint8_t>(msg.size());
    std::uint8_t buf[96] = {};
    const TzDispatchResult r = dispatch_to_zigbee(d, key, v, c, std::span<std::uint8_t>(buf, sizeof buf));
    c.tz_message = nullptr; c.tz_message_count = 0;
    T23Sent o;
    o.ok = r.ok; o.consumed = r.consumed;
    if (r.ok) o.frame.assign(buf, buf + r.frame_size);
    return o;
}

// HHST001 (tuya.ts:2748-2767 hhst001Schedule, :25107-25113): the schedule is WithDayNumber(day, 4) in Celsius (scale 10, 5..45) or Fahrenheit (scale 1,
// 32..104). `from`: DP46 of the same message (1 = Fahrenheit), else the kept `temperature_scale`; `to`: `meta.message.temperature_scale ?? meta.state
// .temperature_scale`, anything but "celsius" / "fahrenheit" throws. The message's own temperature_scale is NOT part of the schedule frame.
void t23_hhst001() {
    for (const char* fp : {"_TZE204_q12rv9gj", "_TZE284_6l44ypoc"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { check(false, "t23_hhst001: the HHST001 fingerprint resolves"); continue; }
        const Bytes c = t23_day(4, 1);
        const std::string ct = t23_text(c, 4);
        const Bytes f = t23_day(4, 1, 1);
        const std::string ft = t23_text(f, 4, 1);
        check(s_is(tuya_report(*d, 112, 0x00, c, t21_ctx({{"temperature_scale", "celsius"}})), "schedule_monday", ct.c_str()), "t23_hhst001: Celsius state reads tenths");
        check(s_is(tuya_report(*d, 112, 0x00, c, t21_ctx({})), "schedule_monday", ct.c_str()), "t23_hhst001: no unit known reads Celsius (z2m: converters[unit === fahrenheit ? ... : celsius])");
        check(s_is(tuya_report(*d, 112, 0x00, f, t21_ctx({{"temperature_scale", "fahrenheit"}})), "schedule_monday", ft.c_str()), "t23_hhst001: Fahrenheit state reads whole degrees");
        const Bytes one = {1}, zero = {0};
        const TuyaDpRecord unit_f{46, 0x04, std::span<const std::uint8_t>(one.data(), one.size())};
        const TuyaDpRecord unit_c{46, 0x04, std::span<const std::uint8_t>(zero.data(), zero.size())};
        const TuyaDpRecord day_f{112, 0x00, std::span<const std::uint8_t>(f.data(), f.size())};
        const TuyaDpRecord day_c{112, 0x00, std::span<const std::uint8_t>(c.data(), c.size())};
        check(s_is(t23_report2(*d, unit_f, day_f, t21_ctx({{"temperature_scale", "celsius"}})), "schedule_monday", ft.c_str()), "t23_hhst001: DP46 = 1 earlier in the report wins over a Celsius state");
        check(s_is(t23_report2(*d, unit_c, day_c, t21_ctx({{"temperature_scale", "fahrenheit"}})), "schedule_monday", ct.c_str()), "t23_hhst001: DP46 = 0 earlier in the report wins over a Fahrenheit state");

        const char* text_c = "06:00/45.0 12:00/20.0 18:00/20.0 22:00/20.0";
        const Bytes pc = {1, 6,0,1,0xC2, 12,0,0,200, 18,0,0,200, 22,0,0,200};
        t23_writes(*d, "schedule_monday", text_c, 112, pc, "t23_hhst001: Celsius writes up to 45.0 (450 = 0x01C2)", &t21_ctx({{"temperature_scale", "celsius"}}));
        t23_refuses(*d, "schedule_monday", str("06:00/45.1 12:00/20.0 18:00/20.0 22:00/20.0"), "t23_hhst001: Celsius 45.1 is refused (the maximum is 45)", &t21_ctx({{"temperature_scale", "celsius"}}));
        t23_refuses(*d, "schedule_monday", str("06:00/4.9 12:00/20.0 18:00/20.0 22:00/20.0"), "t23_hhst001: Celsius 4.9 is refused", &t21_ctx({{"temperature_scale", "celsius"}}));
        const char* text_f = "06:00/68.0 12:00/70.0 18:00/72.0 22:00/64.0";
        const Bytes pf = {1, 6,0,0,68, 12,0,0,70, 18,0,0,72, 22,0,0,64};
        t23_writes(*d, "schedule_monday", text_f, 112, pf, "t23_hhst001: Fahrenheit state writes whole degrees", &t21_ctx({{"temperature_scale", "fahrenheit"}}));
        {
            RuntimeContext& cx = t21_ctx({{"temperature_scale", "celsius"}});
            const T23Sent sent = t23_send(*d, "schedule_monday", str(text_f), {{"temperature_scale", str("fahrenheit")}, {"schedule_monday", str(text_f)}}, cx);
            check(sent.ok && sent.frame == t23_setdata(112, pf), "t23_hhst001: the unit in the message wins over the kept one");
            check(sent.consumed == 0, "t23_hhst001: temperature_scale of the message is not consumed (it has its own frame, DP46)");
        }
        t23_writes(*d, "schedule_monday", "06:00/104.0 12:00/104.5 18:00/32.0 22:00/32.9", 112, {1, 6,0,0,104, 12,0,0,104, 18,0,0,32, 22,0,0,32}, "t23_hhst001: Fahrenheit 32 .. 104 (floor of 104.5 is 104)",
                   &t21_ctx({{"temperature_scale", "fahrenheit"}}));
        t23_refuses(*d, "schedule_monday", str("06:00/105.0 12:00/70.0 18:00/72.0 22:00/64.0"), "t23_hhst001: Fahrenheit 105 is refused", &t21_ctx({{"temperature_scale", "fahrenheit"}}));
        t23_refuses(*d, "schedule_monday", str("06:00/31.9 12:00/70.0 18:00/72.0 22:00/64.0"), "t23_hhst001: Fahrenheit 31.9 is refused (floor 31 < 32)", &t21_ctx({{"temperature_scale", "fahrenheit"}}));
        t23_refuses(*d, "schedule_monday", str(text_c), "t23_hhst001: no unit known: the write is refused (\"Select a temperature unit and wait for its report\")", &t21_ctx({}));
        t23_refuses(*d, "schedule_monday", str(text_c), "t23_hhst001: a unit that is neither celsius nor fahrenheit is refused", &t21_ctx({{"temperature_scale", "kelvin"}}));
        check(t23_text_expose(*d, "schedule_sunday"), "t23_hhst001: schedule_sunday is a writable text");
    }
}

// ZWT198 (lib/tuya.ts:2631-2705 ZWT198_schedule, DP109): ONE datapoint of eight [h][m][t hi][t lo] (no day byte) split into schedule_weekday (the first six)
// and schedule_holiday (the last two), the text "HH:MM/T.T°C". `to`: the key written plus the other one (z2m: meta.state; here the same message first), exactly 6
// and 2 whitespace-separated items, hour 0..23, minute 0..59, 5 <= t < 35, Math.round(t * 10).
void t23_zwt198() {
    Bytes p;
    std::string wk, ho;
    for (int i = 0; i < 8; ++i) {
        const int t = 150 + 15 * i, h = 6 + 2 * i, m = i % 2 ? 30 : 0;
        p.insert(p.end(), {static_cast<std::uint8_t>(h), static_cast<std::uint8_t>(m), static_cast<std::uint8_t>(t >> 8), static_cast<std::uint8_t>(t & 255)});
        char tmp[40];
        std::snprintf(tmp, sizeof tmp, "%s%02d:%02d/%.1f\xC2\xB0" "C", (i % 6) ? " " : "", h, m, t / 10.0);
        (i < 6 ? wk : ho) += tmp;
    }
    for (const char* fp : {"_TZE200_viy9ihs7", "_TZE204_lzriup1j", "_TZE284_gops3slb", "_TZE204_oh8y8pv8", "_TZE284_zjhoqbrd"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { check(false, "t23_zwt198: the ZWT198 fingerprint resolves"); continue; }
        const DispatchResult r = tuya_report(*d, 109, 0x00, p, test_ctx());
        check(s_is(r, "schedule_weekday", wk.c_str()) && s_is(r, "schedule_holiday", ho.c_str()), "t23_zwt198: DP109 reads the first six as schedule_weekday and the last two as schedule_holiday");
        check(!has(tuya_report(*d, 109, 0x00, Bytes(p.begin(), p.end() - 1), test_ctx()), "schedule_weekday"), "t23_zwt198: 31 bytes are no schedule");
        t23_writes(*d, "schedule_weekday", wk, 109, p, "t23_zwt198: schedule_weekday writes the six, the holiday half from the kept state", &t21_ctx({{"schedule_holiday", ho.c_str()}}));
        t23_writes(*d, "schedule_holiday", ho, 109, p, "t23_zwt198: schedule_holiday writes the two, the weekday half from the kept state", &t21_ctx({{"schedule_weekday", wk.c_str()}}));
        t23_refuses(*d, "schedule_weekday", str(wk.c_str()), "t23_zwt198: the other half unknown: refused (z2m throws on undefined.trim())", &t21_ctx({}));
        {
            RuntimeContext& cx = t21_ctx({});
            const T23Sent sent = t23_send(*d, "schedule_weekday", str(wk.c_str()), {{"schedule_holiday", str(ho.c_str())}, {"schedule_weekday", str(wk.c_str())}}, cx);
            check(sent.ok && sent.frame == t23_setdata(109, p), "t23_zwt198: both halves in one message make one frame");
            check(sent.consumed == 1u, "t23_zwt198: ... and the partner key of the message is consumed (bit 0 = schedule_holiday, listed first)");
        }
        auto hol = [&](const char* what, const char* text) { t23_refuses(*d, "schedule_weekday", str(text), what, &t21_ctx({{"schedule_holiday", ho.c_str()}})); };
        hol("t23_zwt198: five weekday items are refused", "06:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21");
        hol("t23_zwt198: seven weekday items are refused", "06:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 17:00/20");
        hol("t23_zwt198: hour 24 is refused (hour >= 24)", "24:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        hol("t23_zwt198: minute 60 is refused (minute >= 60)", "06:60/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        hol("t23_zwt198: 35.0 is refused (t >= 35)", "06:00/35.0 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        hol("t23_zwt198: 4.9 is refused (t < 5)", "06:00/4.9 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        hol("t23_zwt198: a transition with no \"/\" is refused", "06:00 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        hol("t23_zwt198: a time that is no number is refused", "ab:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5");
        t23_writes(*d, "schedule_weekday", "06:00/34.9 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5", 109,
                   {6,0,1,0x5D, 8,30,0,165, 10,0,0,180, 12,30,0,195, 14,0,0,210, 16,30,0,225, 18,0,0,240, 20,30,0,255}, "t23_zwt198: 34.9 is the highest (349 = 0x015D), \"°C\" is optional",
                   &t21_ctx({{"schedule_holiday", ho.c_str()}}));
        t23_writes(*d, "schedule_weekday", "  06:00/20.05   08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5  ", 109,
                   {6,0,0,201, 8,30,0,165, 10,0,0,180, 12,30,0,195, 14,0,0,210, 16,30,0,225, 18,0,0,240, 20,30,0,255}, "t23_zwt198: items are split at any run of white space and t * 10 is rounded (20.05 = 201)",
                   &t21_ctx({{"schedule_holiday", ho.c_str()}}));
        t23_refuses(*d, "schedule_holiday", str("18:00/24.0 20:30/25.5 21:00/20.0"), "t23_zwt198: three holiday items are refused", &t21_ctx({{"schedule_weekday", wk.c_str()}}));
        check(t23_text_expose(*d, "schedule_weekday") && t23_text_expose(*d, "schedule_holiday"), "t23_zwt198: both keys are writable text exposes");
        check(t23_described(*d, "schedule_weekday", "Workdays (6 times `hh:mm/cc.c\xC2\xB0" "C`)") && t23_described(*d, "schedule_holiday", "Holidays (2 times `hh:mm/cc.c\xC2\xB0" "C)`"),
              "t23_zwt198: the descriptions are z2m's (tuya.ts:16028-16029): Workdays (6 times ...), Holidays (2 times ...)");
    }
    // _TZE284_aaeaifez is AVATTO ZWT100 (avatto.ts:674, a different converter set): it shared the ZWT198 table and keeps what it had, the raw bytes.
    if (const PreparedDefinition* z100 = resolve("TS0601", "_TZE284_aaeaifez")) {
        const DispatchResult r = tuya_report(*z100, 109, 0x00, p, test_ctx());
        const Value* v = r.merged.find("schedule_weekday");
        check(v && v->type == ValueType::BytesRef, "t23_zwt198: _TZE284_aaeaifez (ZWT100) still publishes the raw bytes it published before");
        check(!encode(*z100, "schedule_weekday", str(wk.c_str()), t21_ctx({{"schedule_holiday", ho.c_str()}})).ok, "t23_zwt198: _TZE284_aaeaifez still refuses a schedule write");
    } else check(false, "t23_zwt198: _TZE284_aaeaifez resolves");
}

// X5H-GB-B (legacy fromZigbee.x5h_thermostat lib/legacy.ts:1608-1626, toZigbee.x5h_thermostat :4320-4345; DP30, tuya.ts:15877-15885): eight [h][m][t hi][t lo],
// the text "HH:MM/T" with T as a JavaScript number (20.5, 15). `to`: eight periods, hour 0..23, minute 0..59, 5 <= t <= 60, Math.round(t * 10).
void t23_x5h() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_2ekuz3dz");
    if (!d) { check(false, "t23_x5h: _TZE200_2ekuz3dz resolves"); return; }
    Bytes p;
    for (int i = 0; i < 8; ++i) {
        const int t = 150 + 15 * i;
        p.insert(p.end(), {static_cast<std::uint8_t>(6 + 2 * i), static_cast<std::uint8_t>(i % 2 ? 30 : 0), static_cast<std::uint8_t>(t >> 8), static_cast<std::uint8_t>(t & 255)});
    }
    const char* text = "06:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5";
    check(s_is(tuya_report(*d, 30, 0x00, p, test_ctx()), "schedule", text), "t23_x5h: DP30 reads eight periods, 15.0 as 15 and 16.5 as 16.5");
    check(!has(tuya_report(*d, 30, 0x00, Bytes(p.begin(), p.end() - 1), test_ctx()), "schedule"), "t23_x5h: 31 bytes are no schedule");
    t23_writes(*d, "schedule", text, 30, p, "t23_x5h: the text writes the eight periods back");
    t23_writes(*d, "schedule", "06:00/60 08:30/5 10:00/18.05 12:30/19.5 14:00/21 16:30/22.5 18:00/24 23:59/25.5", 30,
               {6,0,0x02,0x58, 8,30,0,50, 10,0,0,181, 12,30,0,195, 14,0,0,210, 16,30,0,225, 18,0,0,240, 23,59,0,255}, "t23_x5h: 60 is the highest, 5 the lowest, 18.05 rounds to 181");
    auto bad = [&](const char* what, const char* t) { t23_refuses(*d, "schedule", str(t), what); };
    bad("t23_x5h: 60.1 is refused", "06:00/60.1 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5");
    bad("t23_x5h: 4.9 is refused", "06:00/4.9 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5");
    bad("t23_x5h: hour 24 is refused (h >= 24)", "24:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5");
    bad("t23_x5h: minute 60 is refused (m >= 60)", "06:60/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5");
    bad("t23_x5h: seven periods are refused (z2m: periods[7].split throws)", "06:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24");
    bad("t23_x5h: nine periods are refused (z2m would drop the ninth)", "06:00/15 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5 21:00/20");
    bad("t23_x5h: a period with no \"/\" is refused", "06:00 08:30/16.5 10:00/18 12:30/19.5 14:00/21 16:30/22.5 18:00/24 20:30/25.5");
    check(t23_text_expose(*d, "schedule"), "t23_x5h: schedule is a writable text expose");
    check(t23_described(*d, "schedule",
                        "There are 8 periods in the schedule in total. 6 for workdays and 2 for holidays. It should be set in the following format for each of the periods: "
                        "`hours:minutes/temperature`. All periods should be set at once and delimited by the space symbol. "
                        "For example: `06:00/20.5 08:00/15 11:30/15 13:30/15 17:00/22 22:00/15 06:00/20 22:00/15`. "
                        "The thermostat doesn't report the schedule by itself even if you change it manually from device"),
          "t23_x5h: the description is z2m's (tuya.ts:15877-15885)");
}

// Review M1: a schedule row is named by the writer id it carries (Task 21's rule, `tuya_raw_writer`), never by the address of its expander: with every
// expander replaced by ONE address (identical-code folding) the derived exposes are still there, and a row with the expander but no id is no schedule row.
void t23_fix1_writer_id() {
    tuya::TuyaDpMapEntry rows[3] = {
        tuya::dp::schedule_day(17, "schedule_monday", 4, 1),
        tuya::dp::schedule_zwt198(109, "schedule_weekday", false),
        tuya::dp::schedule_x5h(30, "schedule"),
    };
    const tuya::TuyaDpMapEntry originals[3] = {rows[0], rows[1], rows[2]};
    for (tuya::TuyaDpMapEntry& r : rows) r.expand = &tuya::tuya_dp_expand_thresholds;   // folded
    const tuya::TuyaDatapointMap folded{rows, 3};
    Expose ex[8] = {};
    const char* labels[8] = {};
    const std::size_t n = tuya::exposes_from_dp_map(folded, ex, 8, labels, 8);
    check(n == 3 && ex[0].type == ExposeType::String && ex[1].type == ExposeType::String && ex[2].type == ExposeType::String &&
              ex[0].access == Access::StateSet && ex[1].access == Access::StateSet && ex[2].access == Access::StateSet,
          "t23_fix1_writer_id: three schedule rows whose expanders were folded into one address still derive a writable text expose each");
    check(ex[0].description && std::strcmp(ex[0].description, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"") == 0 &&
              ex[1].description && ex[2].description,
          "t23_fix1_writer_id: ... with their descriptions (by writer id, not by expander)");
    // A row with the expander and no id: not a schedule row (it has no writer either).
    tuya::TuyaDpMapEntry no_id = originals[0];
    no_id.enum_count = 0;
    const tuya::TuyaDatapointMap lone{&no_id, 1};
    check(tuya::exposes_from_dp_map(lone, ex, 8, labels, 8) == 0 && tuya::tuya_raw_writer(no_id) == nullptr, "t23_fix1_writer_id: the expander without the writer id is no schedule row");
    // Another writer's Raw row (a threshold row) and a plain Raw row derive nothing.
    const tuya::TuyaDpMapEntry others[2] = {tuya::dp::threshold_2(17, &tuya::kTuyaThreshold2), {9, "blob", TuyaDpType::Raw, 1, nullptr, 0, 0}};
    const tuya::TuyaDatapointMap other_map{others, 2};
    check(tuya::exposes_from_dp_map(other_map, ex, 8, labels, 8) == 0, "t23_fix1_writer_id: a threshold row and a plain Raw row derive no expose");
}

// What was there before keeps working: the variants Task 24 owns, the Saswell day program and the schedule DPs that were never ScheduleDay rows.
void t23_earlier_schedules() {
    // TV02-Zigbee (thermostatScheduleDaySingleDP, tuya.ts:12057, lib/tuya.ts:2227-2255; Task 24): z2m's 30-byte day, not the old 12-byte layout; still no write (ea.STATE).
    if (const PreparedDefinition* tv = resolve("TS0601", "_TZE200_hue3yfsn")) {
        check(s_is(tuya_report(*tv, 108, 0x00, {36, 0, 215, 104, 1, 4, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180}, test_ctx()),
                        "schedule_monday", "06:00/21.5 17:20/26 24:00/18"),
              "t23_earlier: TV02 schedule_monday (DP108) reads z2m's single-datapoint day (Task 24; was the 12-byte layout)");
        check(!encode(*tv, "schedule_monday", str("06:00/21.5 17:20/26.0 20:00/21.0 24:00/18.0"), test_ctx()).ok, "t23_earlier: TV02 schedule_monday is still not written");
        const Expose* x = find_expose(*tv, "schedule_monday");
        check(x && x->access == Access::State, "t23_earlier: TV02 schedule_monday stays a read-only expose (z2m ea.STATE, tuya.ts:12021)");
    } else check(false, "t23_earlier: _TZE200_hue3yfsn resolves");
    // TRV602Z (tuya.ts:13139, lib/tuya.ts:2389-2452) and TRV603-WZ (tuya.ts:13364, lib/tuya.ts:2453-2503): their own codecs now, read and written (Task 24; were the 12-byte layout, no write).
    for (const char* fp : {"_TZE204_ltwbm23f", "_TZE284_ymldrmzx"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { check(false, "t23_earlier: TRV602Z / TRV603-WZ resolves"); continue; }
        const bool trv603 = std::strcmp(fp, "_TZE284_ymldrmzx") == 0;
        const int dp = trv603 ? 103 : 102;
        const Bytes frame = trv603 ? Bytes{0x07, 0x10, 0x3c, 0x2a, 0x53, 0x21, 0x78, 0x2a, 0x8c, 0x20, 0xad, 0x2b, 0xbe, 0x22, 0xd2, 0x2a, 0xdf, 0x1f}
                                   : Bytes{1, 0xc1, 0x68, 0x30, 0xd7, 0xc1, 0xfe, 0x20, 0xa0, 0xc2, 0xd0, 0x30, 0xd7, 0xc3, 0x48, 0x20, 0xa0, 0xc4, 0x38, 0x30, 0xd7, 0xc5, 0x46, 0x20, 0xa0};
        const char* text = trv603 ? "06:00/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"
                                  : "06:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2";
        check(s_is(tuya_report(*d, static_cast<std::uint8_t>(dp), 0x00, frame, test_ctx()), "schedule_monday", text),
              "t23_earlier: TRV602Z / TRV603-WZ schedule_monday reads z2m's own codec (Task 24)");
        check(encode(*d, "schedule_monday", str(text), test_ctx()).ok, "t23_earlier: TRV602Z / TRV603-WZ schedule_monday is written (Task 24)");
    }
    // Saswell SEA801 (kTuyaDpFlagSaswellSchedule): DP123 = Sunday reports [mode 4] + 4 x [minutes BE, tenths BE], DP109 takes a day.
    const PreparedDefinition* sea = &devices::saswell::kDef_SEA801;
    const Bytes sunday = {4, 0x01,0x68,0x00,0xC8, 0x01,0xE0,0x00,0x96, 0x03,0xFC,0x00,0xD2, 0x05,0x28,0x00,0x96};
    check(s_is(tuya_report(*sea, 123, 0x00, sunday, test_ctx()), "schedule_sunday", "06:00/20.0 08:00/15.0 17:00/21.0 22:00/15.0"), "t23_earlier: Saswell DP123 still reads schedule_sunday");
    bytes_are(encode(*sea, "schedule_monday", str("06:00/20.0 08:00/15.0 17:00/21.0 22:00/15.0"), test_ctx()),
              t23_setdata(109, {0x02, 0x04, 0x01,0x68,0x00,0xC8, 0x01,0xE0,0x00,0x96, 0x03,0xFC,0x00,0xD2, 0x05,0x28,0x00,0x96}), "t23_earlier: Saswell schedule_monday still writes DP109");
}

// T23_DUMP_SCHEDULE=1 lists every registered definition with a schedule row (the old ScheduleDay flag or one of the schedule writers): fingerprints, rows,
// the codec of each row, its expose, and what it publishes for one frame (the old rows for the 17-byte frame of the brief, the new ones for a day of their
// own n and day number).
void t23_dump_schedule() {
    const Bytes sample = {1, 6, 0, 0, 200, 11, 30, 0, 210, 13, 30, 0, 200, 17, 30, 0, 215};
    auto is_new = [](const tuya::TuyaDpMapEntry& e) {
        return e.type == TuyaDpType::Raw && (e.enum_count == tuya::kTuyaRawWriterScheduleDay || e.enum_count == tuya::kTuyaRawWriterScheduleZwt198 ||
                                             e.enum_count == tuya::kTuyaRawWriterScheduleX5h);
    };
    for (const PreparedDefinition* d : registries()) {
        std::vector<const tuya::TuyaDpMapEntry*> rows;
        std::set<const void*> seen;
        auto scan = [&](const void* cfg) {
            if (!cfg || !seen.insert(cfg).second) return;
            const auto* m = static_cast<const tuya::TuyaDatapointMap*>(cfg);
            for (std::uint8_t r = 0; r < m->count; ++r)
                if (m->entries[r].type == TuyaDpType::Raw && ((m->entries[r].flags & tuya::kTuyaDpFlagScheduleDay) || is_new(m->entries[r]))) rows.push_back(&m->entries[r]);
        };
        for (std::uint8_t i = 0; i < d->to_zigbee_count; ++i)
            if (d->to_zigbee[i] && d->to_zigbee[i]->fn == &tuya::tz_tuya_datapoints) scan(d->to_zigbee[i]->user_config);
        for (std::uint8_t i = 0; i < d->from_zigbee_count; ++i)
            if (d->from_zigbee[i] && d->from_zigbee[i]->family == FrameFamily::TuyaDp && d->from_zigbee[i]->fn.tuya_fn == &tuya::fz_tuya_datapoints) scan(d->from_zigbee[i]->user_config);
        if (rows.empty()) continue;
        std::string fps;
        for (std::uint8_t i = 0; i < d->fingerprints_count; ++i) fps += std::string(d->fingerprints[i].model ? d->fingerprints[i].model : "*") + "/" + (d->fingerprints[i].manufacturer ? d->fingerprints[i].manufacturer : "*") + " ";
        for (std::uint8_t i = 0; i < d->manufacturer_names_count; ++i) fps += std::string("TS0601/") + d->manufacturer_names[i] + " ";
        std::printf("DEF %s/%s fp: %s\n", d->model ? d->model : "?", d->vendor ? d->vendor : "?", fps.c_str());
        for (const tuya::TuyaDpMapEntry* e : rows) {
            const Expose* x = find_expose(*d, e->out_key);
            const char* xs = !x ? "none" : x->access == Access::StateSet ? "StateSet" : x->access == Access::State ? "State" : "other";
            if (!is_new(*e)) {
                const DispatchResult r = tuya_report(*d, e->dp_id, 0x00, sample, test_ctx());
                const Value* v = r.merged.find(e->out_key);
                std::printf("    dp%u %s div=%d ec=%u expose=%s -> %s\n", e->dp_id, e->out_key, static_cast<int>(e->divisor), e->enum_count, xs, v && v->type == ValueType::StringRef ? v->str : "(nothing)");
                continue;
            }
            const auto* cfg = static_cast<const tuya::TuyaScheduleDayCfg*>(e->expand_cfg);
            const bool day_codec = e->enum_count == tuya::kTuyaRawWriterScheduleDay;
            const int n = day_codec ? e->divisor : 8;
            const Bytes frame = day_codec ? t23_day(n, cfg->day) : t23_day(n, 0);
            const Bytes shown = day_codec ? frame : Bytes(frame.begin() + 1, frame.end());
            const DispatchResult r = tuya_report(*d, e->dp_id, 0x00, shown, test_ctx());
            const Value* v = r.merged.find(e->out_key);
            std::printf("    dp%u %s new writer=%u n=%d day=%d%s expose=%s -> %s\n", e->dp_id, e->out_key, e->enum_count, n, day_codec ? cfg->day : -1,
                        day_codec && cfg->by_unit ? " by_unit" : "", xs, v && v->type == ValueType::StringRef ? v->str : "(nothing)");
        }
    }
}

void t23_schedule_codec() {
    if (std::getenv("T23_DUMP_SCHEDULE")) t23_dump_schedule();
    t23_all_rows();
    t23_schedule_vectors();
    t23_schedule_refusals();
    t23_hhst001();
    t23_zwt198();
    t23_x5h();
    t23_fix1_writer_id();
    t23_earlier_schedules();
}


// ── Task 24: the other thermostat schedule formats ─────────────────────────────────────────────────────────────────────────────────────────
// Every vector below comes from running z2m's own converters (zhac-tools/parity/tuya_2026_12_11/scripts/t24_z2m_vectors.js on the v26.139.0 oracle
// bundle; its output is in the report), never from the code under test. A write that z2m refuses (it throws) is refused here too; the places where
// ZHAC refuses MORE than z2m (z2m would send a wrapped, truncated or dropped value) are named in the checks that pin them ("stricter").
//   TRV602Z   (tuya.ts:13139-13145, lib/tuya.ts:2389-2452)  [day] + 6 x [0xC0|min>>8][min&255][preset<<4][temp x10], text HH:MM/T.T/P
//   TRV603-WZ (tuya.ts:13364-13371, lib/tuya.ts:2453-2503)  [7][count][hour*10+min/10][2*T] x8, text HH:MM/TT.T; holiday_time = two unix times
//   TV02      (tuya.ts:12021-12063, lib/tuya.ts:2164-2327)  one DP per day, 10 x [min/10][T hi][T lo]; `schedule` composite {week_day, schedule} on
//                                                           DP106; holiday_start_stop = 24 digits as a Tuya string
//   thermosphere (tuya.ts:2559-2595)  DP16: [day bitmask] + [slot, h, m, T hi, T lo] records, one slot per message
//   BAC-002-ALZB (tuya.ts:9494-9540) DP101: 12 x [h][m][2*T], text HH:MM/T; PO-BOCO-ELEC (lib/tuya.ts:2707-2860)
//   legacy TS0601_thermostat (lib/legacy.ts:2395-2418, :5628-5654)  DP112 / 113: 6 x [h][m][T]
//   TS0601_smart_temperature_switch (lib/tuya.ts thermostatSchedule)  DP7: base64 string of 12-byte records <-> a list of objects
constexpr const char* kDescTv02Holiday =
    "The holiday mode will automatically start at the set time starting point and run the holiday temperature. Can be defined in the following format: `startYear/startMonth/startDay startHours:startMinutes | endYear/endMonth/endDay endHours:endMinutes`. For example: `2022/10/01 16:30 | 2022/10/21 18:10`. After the end of holiday mode, it switches to \"auto\" mode and uses schedule.";
constexpr const char* kDescTv02Schedule =
    "Schedule will work with \"auto\" preset. In this mode, the device executes a preset week programming temperature time and temperature. Before using these properties, check `working_day` property. Each day can contain up to 10 segments. At least 1 segment should be defined. Different count of segments can be defined for each day, e.g., 3 segments for Monday, 5 segments for Thursday, etc. It should be defined in the following format: `hours:minutes/temperature`. Minutes can be only tens, i.e., 00, 10, 20, 30, 40, 50. Segments should be divided by space symbol. Each day should end with the last segment of 24:00. Examples: `04:00/20 08:30/22 10:10/18 18:40/24 22:50/19.5`; `06:00/21.5 17:20/26 24:00/18`. The temperature will be set from the beginning/start of one period and until the next period, e.g., `04:00/20 24:00/22` means that from 00:00 to 04:00 temperature will be 20 degrees and from 04:00 to 00:00 temperature will be 22 degrees.";
constexpr const char* kDescTv02Day =
    "Schedule for monday, example: \"HH:MM/C\"";
constexpr const char* kDescTrv603Holiday =
    "Holiday start and end time in format YYYY/MM/DD HH:MM | YYYY/MM/DD HH:MM";
constexpr const char* kDescTrv603Day =
    "Schedule in 8 segments format: HH:MM/TT.T HH:MM/TT.T ...";
constexpr const char* kDescTrv602zDay =
    "Schedule for monday, example: \"HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P HH:MM/C/P\"";
constexpr const char* kDescLegacyWorkdays =
    "Workdays schedule, 6 entries max, example: \"00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C\"";
constexpr const char* kDescLegacyHolidays =
    "Holidays schedule, 6 entries max, example: \"00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C\"";
constexpr const char* kDescBac002 =
    "Weekly schedule in the format \"HH:MM/TT HH:MM/TT ...\".\n                    Example for 12 segments:\n                    \"06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20\".\n                    Each segment contains:\n                    - HH:MM: Time in 24-hour format.\n                    - TT: Temperature in °C.\n                    Ensure all 12 segments are defined and separated by spaces.";
constexpr const char* kDescBocoDay =
    "Schedule for the auto mode. Can be defined in the following format: `mode / hours:minutes / mode`. For example: `comfort / 06:00 / eco / 12:00 / off`. Note: Minutes can only be set by multiple of 5. Your limited to 9 modes max.";
constexpr const char* kDescBocoHoliday =
    "The holiday mode will automatically start at the set time starting point and run the holiday mode. Can be defined in the following format: `startYear/startMonth/startDay startHours:startMinutes | endYear/endMonth/endDay endHours:endMinutes  | mode`. For example: `2024/12/12 09:00 | 2024/12/14 10:00 | comfort`Note: You cannot set an interval superior at 255 hours. The end date minutes will be ignore.";
constexpr const char* kDescSwitch =
    "Schedules for automatic mode work at certain week day and time";
constexpr const char* kDescThermosphereDay =
    "Schedule for monday, example: \"06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0\"";


Bytes t24_ascii(const std::string& s) { return Bytes(s.begin(), s.end()); }
// setData frame of one datapoint of any wire type.
Bytes t24_frame(int dp, int type, const Bytes& payload) {
    Bytes f = {0x01, 0x00, 0x00, 0x00, 0x01, static_cast<std::uint8_t>(dp), static_cast<std::uint8_t>(type),
               static_cast<std::uint8_t>(payload.size() >> 8), static_cast<std::uint8_t>(payload.size() & 255)};
    f.insert(f.end(), payload.begin(), payload.end());
    return f;
}
Bytes t24_with_day(int day, const Bytes& rest) { Bytes b = {static_cast<std::uint8_t>(day)}; b.insert(b.end(), rest.begin(), rest.end()); return b; }
bool t24_described(const PreparedDefinition& d, const char* key, const char* want) {
    const Expose* x = find_expose(d, key);
    return x && x->description && std::strcmp(x->description, want) == 0;
}
std::string t24_day_key_desc(const char* tmpl, const char* key) {      // the text of kDesc*Day for another day
    std::string s = tmpl;
    const std::size_t at = s.find("monday");
    if (at != std::string::npos) s.replace(at, 6, key + 9);
    return s;
}
bool t24_reads(const PreparedDefinition& d, int dp, int type, const Bytes& bytes, const char* key, const char* text, const char* what, RuntimeContext* ctx = nullptr) {
    const bool ok = s_is(tuya_report(d, static_cast<std::uint8_t>(dp), static_cast<std::uint8_t>(type), bytes, ctx ? *ctx : test_ctx()), key, text);
    check(ok, what);
    return ok;
}
bool t24_silent(const PreparedDefinition& d, int dp, int type, const Bytes& bytes, const char* key, const char* what, RuntimeContext* ctx = nullptr) {
    const bool ok = !has(tuya_report(d, static_cast<std::uint8_t>(dp), static_cast<std::uint8_t>(type), bytes, ctx ? *ctx : test_ctx()), key);
    check(ok, what);
    return ok;
}

// ── TRV602Z ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_trv602z() {
    const char* const fps[] = {"_TZE204_ltwbm23f", "_TZE204_qyr2m29i", "_TZE284_ltwbm23f"};
    const char* const text = "06:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2";
    const Bytes rest = {0xc1, 0x68, 0x30, 0xd7, 0xc1, 0xfe, 0x20, 0xa0, 0xc2, 0xd0, 0x30, 0xd7, 0xc3, 0x48, 0x20, 0xa0, 0xc4, 0x38, 0x30, 0xd7, 0xc5, 0x46, 0x20, 0xa0};
    for (const char* fp : fps) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        char what[200];
        if (!d) { check(false, "t24_trv602z: the fingerprint resolves"); continue; }
        for (int w = 0; w < 7; ++w) {
            const Bytes frame = t24_with_day(w + 1, rest);
            std::snprintf(what, sizeof what, "t24_trv602z: %s DP%d reads %s as z2m's TRV602Z converter prints it", fp, 102 + w, kT23Keys[w]);
            t24_reads(*d, 102 + w, 0x00, frame, kT23Keys[w], text, what);
            std::snprintf(what, sizeof what, "t24_trv602z: %s %s writes DP%d with the day byte %d", fp, kT23Keys[w], 102 + w, w + 1);
            t23_writes(*d, kT23Keys[w], text, 102 + w, frame, what);
            std::snprintf(what, sizeof what, "t24_trv602z: %s %s is a writable text with z2m's description", fp, kT23Keys[w]);
            check(t23_text_expose(*d, kT23Keys[w]) && t24_described(*d, kT23Keys[w], t24_day_key_desc(kDescTrv602zDay, kT23Keys[w]).c_str()), what);
        }
        // z2m throws: not 6 transitions, a transition that is not time/temperature/preset, preset other than 2 / 3, temperature outside 5.0..30.0, hour > 24, minute > 60.
        t23_refuses(*d, "schedule_monday", str("06:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3"), "t24_trv602z: 5 transitions are refused (z2m: there should be 6)");
        t23_refuses(*d, "schedule_monday", str("06:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2 23:00/16.0/2"), "t24_trv602z: 7 transitions are refused");
        t23_refuses(*d, "schedule_monday", str("06:00/21.5 08:30/16.0 12:00/21.5 14:00/16.0 18:00/21.5 22:30/16.0"), "t24_trv602z: a transition without its preset is refused (wrong transition format)");
        t23_refuses(*d, "schedule_monday", str("06:00/21.5/1 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: preset 1 is refused (2 = eco, 3 = comfort)");
        t23_refuses(*d, "schedule_monday", str("06:00/4.9/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: 4.9 degrees are refused (z2m: below 5)");
        t23_refuses(*d, "schedule_monday", str("25:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: hour 25 is refused");
        t23_refuses(*d, "schedule_monday", str("06:61/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: minute 61 is refused");
        t23_refuses(*d, "schedule_monday", str("06:xx/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: a minute that is no number is refused (z2m would send NaN as 0)");
        t23_refuses(*d, "schedule_monday", ival(5), "t24_trv602z: a value that is no text is refused");
        // z2m accepts hour 24 (minutes 1440 = c5 a0): the same bytes.
        t23_writes(*d, "schedule_sunday", "06:00/21.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 24:00/16.0/2", 108,
                   {7, 0xc1, 0x68, 0x30, 0xd7, 0xc1, 0xfe, 0x20, 0xa0, 0xc2, 0xd0, 0x30, 0xd7, 0xc3, 0x48, 0x20, 0xa0, 0xc4, 0x38, 0x30, 0xd7, 0xc5, 0xa0, 0x20, 0xa0}, "t24_trv602z: 24:00 is sent as z2m sends it (c5 a0)");
        // Stricter than z2m: the temperature byte holds 0..25.5 degrees (tenths in ONE byte); z2m accepts up to 30.0 and sends the byte wrapped (26.0 -> 0x04 = 0.4 degrees).
        t23_refuses(*d, "schedule_monday", str("06:00/26.0/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2"), "t24_trv602z: 26.0 degrees are refused (stricter: z2m wraps the byte to 0.4)");
        t23_writes(*d, "schedule_monday", "06:00/25.5/3 08:30/16.0/2 12:00/21.5/3 14:00/16.0/2 18:00/21.5/3 22:30/16.0/2", 102,
                   {1, 0xc1, 0x68, 0x30, 0xff, 0xc1, 0xfe, 0x20, 0xa0, 0xc2, 0xd0, 0x30, 0xd7, 0xc3, 0x48, 0x20, 0xa0, 0xc4, 0x38, 0x30, 0xd7, 0xc5, 0x46, 0x20, 0xa0}, "t24_trv602z: 25.5 degrees fit the byte (0xff)");
    }
    // z2m prints what the arithmetic gives for a slot whose first byte is below 0xC0: ((b - 192) << 8) | next, floor(/60) and % 60 keep their sign.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_ltwbm23f")) {
        const Bytes odd = {1, 0, 5, 48, 215, 193, 104, 48, 215, 193, 104, 48, 215, 193, 104, 48, 215, 193, 104, 48, 215, 193, 104, 48, 215};
        t24_reads(*d, 102, 0x00, odd, "schedule_monday", "-820:-7/21.5/3 06:00/21.5/3 06:00/21.5/3 06:00/21.5/3 06:00/21.5/3 06:00/21.5/3", "t24_trv602z: a slot below 0xC0 prints as z2m prints it");
        t24_silent(*d, 102, 0x00, Bytes(rest.begin(), rest.begin() + 20), "schedule_monday", "t24_trv602z: a frame shorter than the day publishes nothing (z2m prints NaN)");
    }
}

// ── TRV603-WZ ───────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_trv603wz() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_ymldrmzx");
    if (!d) { check(false, "t24_trv603wz: _TZE284_ymldrmzx resolves"); return; }
    const char* const text = "06:00/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5";
    const Bytes frame = {0x07, 0x10, 0x3c, 0x2a, 0x53, 0x21, 0x78, 0x2a, 0x8c, 0x20, 0xad, 0x2b, 0xbe, 0x22, 0xd2, 0x2a, 0xdf, 0x1f};
    char what[200];
    for (int w = 0; w < 7; ++w) {
        std::snprintf(what, sizeof what, "t24_trv603wz: DP%d reads %s", 103 + w, kT23Keys[w]);
        t24_reads(*d, 103 + w, 0x00, frame, kT23Keys[w], text, what);
        std::snprintf(what, sizeof what, "t24_trv603wz: %s writes DP%d (meta 7, count 16, 8 pairs)", kT23Keys[w], 103 + w);
        t23_writes(*d, kT23Keys[w], text, 103 + w, frame, what);
        std::snprintf(what, sizeof what, "t24_trv603wz: %s is a writable text with z2m's description", kT23Keys[w]);
        check(t23_text_expose(*d, kT23Keys[w]) && t24_described(*d, kT23Keys[w], kDescTrv603Day), what);
    }
    t24_reads(*d, 103, 0x00, {7, 0}, "schedule_monday", "", "t24_trv603wz: a frame shorter than 4 bytes reads as the empty text (z2m: `if (!v || v.length < 4) return \"\"`)");
    // z2m refuses a segment that is not ^(\d{2}):(\d{2})/(\d{1,2}(.5|.0)?)$, hour 24, minute 60.
    const char* const seven = "06:00/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0";
    t23_refuses(*d, "schedule_monday", str("6:00/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: a one-digit hour is refused (z2m: wrong format)");
    t23_refuses(*d, "schedule_monday", str("06:00/21.3 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: 21.3 is refused (z2m: only .0 and .5)");
    t23_refuses(*d, "schedule_monday", str("24:00/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: hour 24 is refused (z2m: must be 0-23)");
    t23_refuses(*d, "schedule_monday", str("06:60/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: minute 60 is refused");
    t23_refuses(*d, "schedule_monday", ival(1), "t24_trv603wz: a value that is no text is refused");
    // Stricter than z2m (it sends what the regex lets through): exactly 8 segments, a minute on the 10-minute grid (z2m truncates 06:35 to 06:30), 5..35 degrees.
    t23_refuses(*d, "schedule_monday", str(seven), "t24_trv603wz: 7 segments are refused (stricter: the device takes 8, z2m sends count 14)");
    t23_refuses(*d, "schedule_monday", str((std::string(text) + " 23:00/15.0").c_str()), "t24_trv603wz: 9 segments are refused");
    t23_refuses(*d, "schedule_monday", str("06:35/21.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: minute 35 is refused (stricter: z2m sends 06:30)");
    t23_refuses(*d, "schedule_monday", str("06:00/40.0 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: 40.0 degrees are refused (stricter: 5..35, the model's setpoint range)");
    t23_refuses(*d, "schedule_monday", str("06:00/4.5 08:30/16.5 12:00/21.0 14:00/16.0 17:30/21.5 19:00/17.0 21:00/21.0 22:30/15.5"), "t24_trv603wz: 4.5 degrees are refused");
    // holiday_time: DP110, two big-endian unix times (UTC), "YYYY/MM/DD HH:MM | YYYY/MM/DD HH:MM".
    const Bytes hol = {0x6b, 0x1d, 0x0d, 0x10, 0x6b, 0x1f, 0xc5, 0x28};
    t24_reads(*d, 110, 0x00, hol, "holiday_time", "2026/12/12 09:00 | 2026/12/14 10:30", "t24_trv603wz: DP110 reads holiday_time");
    bytes_are(encode(*d, "holiday_time", str("2026/12/12 09:00 | 2026/12/14 10:30"), test_ctx()), t23_setdata(110, hol), "t24_trv603wz: holiday_time writes the two unix times");
    t24_reads(*d, 110, 0x00, {0xff, 0xff, 0xff, 0xff, 0, 0, 0, 0}, "holiday_time", "1969/12/31 23:59 | 1970/01/01 00:00", "t24_trv603wz: the unix times are signed 32-bit, as in JavaScript (-1 is 1969/12/31 23:59)");
    t24_reads(*d, 110, 0x00, {0x6d, 0x67, 0x39, 0xc4, 0x6d, 0x67, 0x3a, 0x00}, "holiday_time", "2028/02/29 23:59 | 2028/03/01 00:00", "t24_trv603wz: a leap day reads as z2m prints it");
    bytes_are(encode(*d, "holiday_time", str("2028/02/29 23:59 | 2028/03/01 00:00"), test_ctx()), t23_setdata(110, {0x6d, 0x67, 0x39, 0xc4, 0x6d, 0x67, 0x3a, 0x00}), "t24_trv603wz: a leap day writes as z2m writes it");
    t23_refuses(*d, "holiday_time", str("2027/02/29 23:59 | 2027/03/01 00:00"), "t24_trv603wz: 29 February of a year that has none is refused (stricter: z2m's Date.UTC rolls it to 1 March)");
    t24_reads(*d, 110, 0x00, {1, 2, 3, 4, 5, 6, 7}, "holiday_time", "", "t24_trv603wz: a holiday frame that is not 8 bytes reads as the empty text (z2m: `v?.length !== 8`)");
    for (const char* bad : {"2026/13/12 09:00 | 2026/12/14 10:30", "2026/12/12 09:00", "2026/12/32 09:00 | 2026/12/14 10:30", "2026/12/12 25:00 | 2026/12/14 10:30",
                            "2026/12/12 09:60 | 2026/12/14 10:30", "2026-12-12 09:00 | 2026-12-14 10:30", "soon | later"}) {
        std::snprintf(what, sizeof what, "t24_trv603wz: holiday_time \"%s\" is refused", bad);
        t23_refuses(*d, "holiday_time", str(bad), what);
    }
    check(t23_text_expose(*d, "holiday_time") && t24_described(*d, "holiday_time", kDescTrv603Holiday), "t24_trv603wz: holiday_time is a writable text with z2m's description");
}

// ── TV02-Zigbee ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_tv02() {
    const char* const fps[] = {"_TZE200_7yoranx2", "_TZE200_e9ba97vf", "_TZE200_fsow0qsk", "_TZE200_hue3yfsn", "_TZE200_k1tumq4t", "_TZE200_kds0pmmv", "_TZE200_lhzapfg9",
                               "_TZE200_lllliz3p", "_TZE200_lnbfnyxd", "_TZE200_py4cm3he", "_TZE200_sur6q7ko", "_TZE200_wsbfwodu", "_TZE200_x9axofse"};
    const int dps[7] = {108, 112, 109, 113, 110, 114, 111};
    const Bytes rep = {36, 0, 215, 104, 1, 4, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180, 144, 0, 180};
    const Bytes ten = {36, 0, 215, 40, 0, 220, 50, 1, 4, 60, 0, 180, 70, 0, 190, 80, 0, 200, 90, 0, 210, 100, 0, 220, 110, 0, 230, 120, 0, 240};
    const std::string shown = "06:00/21.5 17:20/26 24:00/18";
    const std::string json_ok = "{\"week_day\":\"monday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}";
    Bytes day_pad = {};                                    // [bitmap] + 3 periods + 7 x the padding period
    auto composite = [&](int bits) { Bytes b = {static_cast<std::uint8_t>(bits), 36, 0, 215, 104, 1, 4, 144, 0, 180}; for (int i = 0; i < 7; ++i) b.insert(b.end(), {144, 0, 180}); return b; };
    char what[260];
    for (const char* fp : fps) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { std::snprintf(what, sizeof what, "t24_tv02: %s resolves", fp); check(false, what); continue; }
        for (int w = 0; w < 7; ++w) {
            std::snprintf(what, sizeof what, "t24_tv02: %s DP%d reads %s as thermostatScheduleDaySingleDP prints it", fp, dps[w], kT23Keys[w]);
            t24_reads(*d, dps[w], 0x00, rep, kT23Keys[w], shown.c_str(), what);
            std::snprintf(what, sizeof what, "t24_tv02: %s %s stays read-only (z2m ea.STATE) with z2m's description", fp, kT23Keys[w]);
            const Expose* x = find_expose(*d, kT23Keys[w]);
            check(x && x->type == ExposeType::String && x->access == Access::State && t24_described(*d, kT23Keys[w], t24_day_key_desc(kDescTv02Day, kT23Keys[w]).c_str()), what);
            std::snprintf(what, sizeof what, "t24_tv02: %s %s is not written", fp, kT23Keys[w]);
            t23_refuses(*d, kT23Keys[w], str(shown.c_str()), what);
        }
        std::snprintf(what, sizeof what, "t24_tv02: %s DP106 reads `schedule` with the same converter", fp);
        t24_reads(*d, 106, 0x00, rep, "schedule", shown.c_str(), what);
        // The composite write: separate days by default (no working_day kept), the day bit; padded to 10 periods with 24:00 / 18 degrees.
        std::snprintf(what, sizeof what, "t24_tv02: %s `schedule` {monday} with no working_day writes DP106 [1, ...]", fp);
        bytes_are(encode(*d, "schedule", str(json_ok.c_str()), t21_ctx({})), t23_setdata(106, composite(1)), what);
        std::snprintf(what, sizeof what, "t24_tv02: %s `schedule` is a settable composite with z2m's description", fp);
        const Expose* sx = find_expose(*d, "schedule");
        check(sx && sx->type == ExposeType::String && sx->access == Access::Set && t24_described(*d, "schedule", kDescTv02Schedule), what);
        std::snprintf(what, sizeof what, "t24_tv02: %s holiday_start_stop is a writable text with z2m's description", fp);
        const Expose* hx = find_expose(*d, "holiday_start_stop");
        check(hx && hx->type == ExposeType::String && hx->access == Access::StateSet && t24_described(*d, "holiday_start_stop", kDescTv02Holiday), what);
    }
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_hue3yfsn");
    if (!d) { check(false, "t24_tv02: _TZE200_hue3yfsn resolves"); return; }
    t24_reads(*d, 108, 0x00, ten, "schedule_monday", "06:00/21.5 06:40/22 08:20/26 10:00/18 11:40/19 13:20/20 15:00/21 16:40/22 18:20/23 20:00/24", "t24_tv02: ten periods read as z2m prints them");
    t24_reads(*d, 108, 0x00, {6, 0, 205, 144, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, "schedule_monday", "01:00/20.5 24:00/18",
                "t24_tv02: reading stops after the first 24:00 period (z2m: `if (rHours === 24) break`)");
    t24_silent(*d, 108, 0x00, {6, 0, 43, 17, 20, 52, 20, 0, 42, 24, 0, 36}, "schedule_monday", "t24_tv02: the 12-byte frame of the old reader publishes nothing (stricter: z2m prints NaN for the missing periods)");
    // Fix round 1 (M1): z2m reads period by period and stops at the first hour 24, so a frame that ENDS at that period reads as z2m prints it.
    t24_reads(*d, 108, 0x00, {6, 0, 205, 144, 0, 180}, "schedule_monday", "01:00/20.5 24:00/18", "t24_tv02: a 6-byte frame that ends at its 24:00 period reads as z2m prints it");
    t24_reads(*d, 106, 0x00, {6, 0, 205, 144, 0, 180}, "schedule", "01:00/20.5 24:00/18", "t24_tv02: DP106 `schedule` reads the same short frame");
    t24_reads(*d, 112, 0x00, {144, 0, 180}, "schedule_tuesday", "24:00/18", "t24_tv02: a 3-byte frame with 24:00 first reads as `24:00/18`");
    t24_silent(*d, 108, 0x00, {6, 0, 205}, "schedule_monday", "t24_tv02: a frame that ends before any 24:00 publishes nothing (stricter: z2m prints NaN:NaN/0 for the rest)");
    t24_silent(*d, 108, 0x00, {6, 0, 205, 144, 0}, "schedule_monday", "t24_tv02: a frame cut inside a period publishes nothing (stricter: z2m prints that period with temperature 0)");
    auto write = [&](const char* json, std::initializer_list<T21Kept> kept, const Bytes& want, const char* label) {
        std::snprintf(what, sizeof what, "t24_tv02: %s", label);
        bytes_are(encode(*d, "schedule", str(json), t21_ctx(kept)), t23_setdata(106, want), what);
    };
    auto refused = [&](const char* json, std::initializer_list<T21Kept> kept, const char* label) {
        std::snprintf(what, sizeof what, "t24_tv02: %s", label);
        t23_refuses(*d, "schedule", str(json), what, &t21_ctx(kept));
    };
    write("{\"week_day\":\"sunday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}", {{"working_day", "separate"}}, composite(64), "sunday with working_day separate sets bit 64");
    write("{\"week_day\":\"wednesday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}", {{"working_day", "mon_sun"}}, composite(127), "mon_sun sets every day (127) whatever the day");
    write("{\"week_day\":\"friday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}", {{"working_day", "mon_fri+sat+sun"}}, composite(31), "mon_fri+sat+sun: a workday sets 31");
    write("{\"week_day\":\"saturday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}", {{"working_day", "mon_fri+sat+sun"}}, composite(32), "mon_fri+sat+sun: saturday keeps its own bit (32)");
    {
        Bytes b = {2, 24, 0, 200, 51, 0, 220, 61, 0, 180, 112, 0, 240, 137, 0, 195};          // 04:00/20 08:30/22 10:10/18 18:40/24 22:50/19.5
        for (int i = 0; i < 5; ++i) b.insert(b.end(), {144, 0, 180});
        write("{\"week_day\":\"tuesday\",\"schedule\":\"04:00/20 08:30/22 10:10/18 18:40/24 22:50/19.5\"}", {}, b, "five periods are padded with five 24:00 / 18 periods");
    }
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:00/21.5 24:00/18\"}", {{"working_day", "weekly"}}, "a working_day z2m does not know is refused (it throws)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"24:00/18\"}", {}, "one period is refused (at least 2)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"01:00/20 02:00/20 03:00/20 04:00/20 05:00/20 06:00/20 07:00/20 08:00/20 09:00/20 10:00/20 24:00/20\"}", {}, "eleven periods are refused (at most 10)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:15/21.5 24:00/18\"}", {}, "minute 15 is refused (tens only)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:00/30.5 24:00/18\"}", {}, "30.5 degrees are refused (5..30)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:00/4.5 24:00/18\"}", {}, "4.5 degrees are refused");
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:00/20.2 24:00/18\"}", {}, "20.2 degrees are refused (steps of 0.5)");
    refused("{\"week_day\":\"monday\",\"schedule\":\"08:00/20 06:00/18\"}", {}, "an hour that goes back is refused");
    refused("{\"week_day\":\"someday\",\"schedule\":\"06:00/20 24:00/18\"}", {}, "an unknown week_day is refused");
    refused("{\"schedule\":\"06:00/20 24:00/18\"}", {}, "a message without week_day is refused");
    refused("{\"week_day\":\"monday\"}", {}, "a message without the schedule is refused");
    refused("{\"week_day\":\"monday\",\"schedule\":5}", {}, "a schedule that is no text is refused");
    refused("{\"week_day\":\"monday\",\"schedule\":\"xx:00/20 24:00/18\"}", {}, "an hour that is no number is refused (z2m lets NaN through as 0)");
    refused("\"06:00/20 24:00/18\"", {}, "a bare text instead of the composite is refused");
    refused("{\"week_day\":\"monday\",\"schedule\":\"06:00/20 24:10/18\"}", {}, "24:10 is refused (stricter: z2m sends segment 145, past the day)");
    // holiday_start_stop, DP46, a Tuya STRING of 24 digits.
    const char* const digits = "202210011630202210211810";
    t24_reads(*d, 46, 0x03, t24_ascii(digits), "holiday_start_stop", "2022/10/01 16:30 | 2022/10/21 18:10", "t24_tv02: DP46 reads the digits as `YYYY/MM/DD hh:mm | YYYY/MM/DD hh:mm`");
    bytes_are(encode(*d, "holiday_start_stop", str("2022/10/01 16:30 | 2022/10/21 18:10"), test_ctx()), t24_frame(46, 0x03, t24_ascii(digits)), "t24_tv02: holiday_start_stop writes the digits as a string datapoint");
    t23_refuses(*d, "holiday_start_stop", str("2022/1/1 6:30 | 2022/10/21 18:10"), "t24_tv02: a holiday text that is not 24 digits is refused (stricter: z2m sends 21 digits)");
    t23_refuses(*d, "holiday_start_stop", str("2022/10/01 16:30 | 2022/10/21 18:1"), "t24_tv02: 23 digits are refused (stricter: z2m sends them)");
    t23_refuses(*d, "holiday_start_stop", str("2022/10/01 16:30 | 2022/10/21 18:100"), "t24_tv02: 25 digits are refused (stricter: z2m sends them)");
    t23_refuses(*d, "holiday_start_stop", str("no dates"), "t24_tv02: a text with no digits is refused (z2m throws)");
    t23_refuses(*d, "holiday_start_stop", str("2022/13/01 16:30 | 2022/10/21 18:10"), "t24_tv02: month 13 is refused (stricter)");
    t23_refuses(*d, "holiday_start_stop", str("2022/10/01 24:30 | 2022/10/21 18:10"), "t24_tv02: hour 24 is refused (stricter)");
    // Fix round 1 (M2): a day that the month does not have (z2m sends "202202311630..." as it is).
    t23_refuses(*d, "holiday_start_stop", str("2022/02/31 16:30 | 2022/10/21 18:10"), "t24_tv02: 31 February is refused (stricter)");
    t23_refuses(*d, "holiday_start_stop", str("2023/02/29 16:30 | 2023/03/01 18:10"), "t24_tv02: 29 February of a common year is refused");
    t23_refuses(*d, "holiday_start_stop", str("2100/02/29 16:30 | 2100/03/01 18:10"), "t24_tv02: 29 February 2100 (no leap year) is refused");
    t23_refuses(*d, "holiday_start_stop", str("2022/04/01 16:30 | 2022/04/31 18:10"), "t24_tv02: 31 April as the end is refused");
    bytes_are(encode(*d, "holiday_start_stop", str("2024/02/29 16:30 | 2024/03/01 18:10"), test_ctx()), t24_frame(46, 0x03, t24_ascii("202402291630202403011810")),
              "t24_tv02: 29 February 2024 (a leap year) is written as z2m writes it");
    bytes_are(encode(*d, "holiday_start_stop", str("2022/04/30 16:30 | 2022/05/31 18:10"), test_ctx()), t24_frame(46, 0x03, t24_ascii("202204301630202205311810")), "t24_tv02: 30 April and 31 May are fine");
    t24_silent(*d, 46, 0x03, t24_ascii("2022100116302022102118"), "holiday_start_stop", "t24_tv02: a short DP46 string publishes nothing (stricter: z2m slices what it has)");
    // The two keys the old tz converter wrote (frost_protection) are untouched.
    bytes_are(encode(*d, "frost_protection", bval(true), test_ctx()), t24_frame(10, 0x01, {1}), "t24_tv02: frost_protection ON still writes DP10 true (TV02FrostProtection)");
}


// ── thermosphere ────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// DP16 carries a day bitmask (bit 0 = Monday) and [slot, hour, minute, T hi, T lo] records; z2m merges each record into the kept day text (four slots,
// default "00:00/16.0"), writes one message per slot: [1 << day, slot, h, m, T hi, T lo].
void t24_thermosphere() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_ha0vwoew");
    if (!d) { check(false, "t24_thermosphere: _TZE200_ha0vwoew resolves"); return; }
    const char* const def4 = "00:00/16.0 00:00/16.0 00:00/16.0 00:00/16.0";
    const char* const kept = "06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0";
    t24_reads(*d, 16, 0x00, {1, 1, 8, 30, 0, 200}, "schedule_monday", "00:00/16.0 08:30/20.0 00:00/16.0 00:00/16.0", "t24_thermosphere: slot 1 of Monday with no kept text starts from four 00:00/16.0", &t21_ctx({}));
    t24_reads(*d, 16, 0x00, {4, 2, 16, 0, 0, 250}, "schedule_wednesday", kept, "t24_thermosphere: a record equal to the kept slot leaves the day as it was", &t21_ctx({{"schedule_wednesday", kept}}));
    t24_reads(*d, 16, 0x00, {4, 2, 17, 15, 0, 235}, "schedule_wednesday", "06:00/19.0 09:00/16.0 17:15/23.5 23:30/16.0", "t24_thermosphere: slot 2 of Wednesday replaces that slot of the kept text", &t21_ctx({{"schedule_wednesday", kept}}));
    {
        const DispatchResult r = tuya_report(*d, 16, 0x00, {5, 0, 6, 0, 0, 190, 3, 23, 30, 0, 160}, t21_ctx({}));
        check(s_is(r, "schedule_monday", "06:00/19.0 00:00/16.0 00:00/16.0 23:30/16.0") && s_is(r, "schedule_wednesday", "06:00/19.0 00:00/16.0 00:00/16.0 23:30/16.0") && !has(r, "schedule_tuesday"),
              "t24_thermosphere: bits 0 and 2 update Monday and Wednesday with both records (slots 0 and 3), not Tuesday");
    }
    {
        const DispatchResult r = tuya_report(*d, 16, 0x00, {5, 0, 7, 5, 0, 180}, t21_ctx({{"schedule_monday", kept}}));
        check(s_is(r, "schedule_monday", "07:05/18.0 09:00/16.0 16:00/25.0 23:30/16.0") && s_is(r, "schedule_wednesday", "07:05/18.0 00:00/16.0 00:00/16.0 00:00/16.0"),
              "t24_thermosphere: each day of the bitmask merges into its own kept text");
    }
    t24_reads(*d, 16, 0x00, {1, 4, 8, 30, 0, 200}, "schedule_monday", def4, "t24_thermosphere: slot 4 is no slot and is skipped (the day is still published)", &t21_ctx({}));
    t24_reads(*d, 16, 0x00, {1, 1, 8, 30, 0}, "schedule_monday", def4, "t24_thermosphere: a partial record is skipped", &t21_ctx({}));
    // Writes: one message per slot, the first is the main frame (the sender asks for the three after it).
    const char* const text = "06:00/19.0 09:00/16.0 16:00/25.0 23:30/16.0";
    const Bytes want[4] = {t23_setdata(16, {4, 0, 6, 0, 0, 0xbe}), t23_setdata(16, {4, 1, 9, 0, 0, 0xa0}), t23_setdata(16, {4, 2, 16, 0, 0, 0xfa}), t23_setdata(16, {4, 3, 23, 30, 0, 0xa0})};
    RuntimeContext& ctx = test_ctx();                       // one context for the four frames: frame 0 keeps the converter the others ask
    for (int f = 0; f < 4; ++f) {
        const Enc3 e = encode_n(*d, "schedule_wednesday", str(text), ctx, static_cast<std::uint8_t>(f));
        char what[160];
        std::snprintf(what, sizeof what, "t24_thermosphere: schedule_wednesday frame %d is slot %d of day bit 4", f, f);
        bytes_are(e, want[f], what);
        std::snprintf(what, sizeof what, "t24_thermosphere: frame %d %s", f, f == 0 ? "asks for three more" : "asks for no more");
        check(e.ok && e.before == 0 && e.after == (f == 0 ? 3 : 0), what);
    }
    check(!encode_n(*d, "schedule_wednesday", str(text), ctx, 4).ok, "t24_thermosphere: there is no fifth frame");
    {
        RuntimeContext& c2 = test_ctx();
        bytes_are(encode_n(*d, "schedule_monday", str(text), c2, 0), t23_setdata(16, {1, 0, 6, 0, 0, 0xbe}), "t24_thermosphere: Monday is bit 1");
        RuntimeContext& c3 = test_ctx();
        bytes_are(encode_n(*d, "schedule_sunday", str(text), c3, 0), t23_setdata(16, {64, 0, 6, 0, 0, 0xbe}), "t24_thermosphere: Sunday is bit 64");
        bytes_are(encode_n(*d, "schedule_sunday", str(text), c3, 3), t23_setdata(16, {64, 3, 23, 30, 0, 0xa0}), "t24_thermosphere: ... and its slot 3 follows");
    }
    t23_refuses(*d, "schedule_monday", str("06:00/19.0 09:00/16.0 16:00/25.0"), "t24_thermosphere: three transitions are refused (z2m: there should be 4)");
    t23_refuses(*d, "schedule_monday", str("06:00/36.0 09:00/16.0 16:00/25.0 23:30/16.0"), "t24_thermosphere: 36.0 degrees are refused (5..35)");
    t23_refuses(*d, "schedule_monday", str("06:00/19.0 09:00/16.0 16:00/25.0 23:30/4.9"), "t24_thermosphere: 4.9 degrees are refused");
    t23_refuses(*d, "schedule_monday", ival(3), "t24_thermosphere: a value that is no text is refused");
    for (int w = 0; w < 7; ++w) {
        char what[160];
        std::snprintf(what, sizeof what, "t24_thermosphere: %s is a writable text with z2m's description", kT23Keys[w]);
        check(t23_text_expose(*d, kT23Keys[w]) && t24_described(*d, kT23Keys[w], t24_day_key_desc(kDescThermosphereDay, kT23Keys[w]).c_str()), what);
    }
}

// ── BAC-002-ALZB ────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_bac002() {
    const Bytes data = {6, 0, 40, 11, 30, 42, 13, 30, 44, 17, 30, 46, 6, 0, 48, 12, 0, 46, 14, 30, 44, 17, 30, 42, 6, 0, 38, 12, 30, 40, 14, 30, 42, 18, 30, 40};
    const char* const text = "06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20";
    for (const char* fp : {"_TZE200_dzuqwsyg", "_TZE204_dzuqwsyg"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        char what[200];
        if (!d) { check(false, "t24_bac002: the fingerprint resolves"); continue; }
        std::snprintf(what, sizeof what, "t24_bac002: %s DP101 reads the 36 bytes as z2m's format() prints them (temperature byte / 2)", fp);
        t24_reads(*d, 101, 0x00, data, "schedule_text", text, what);
        std::snprintf(what, sizeof what, "t24_bac002: %s schedule_text writes the 36 bytes to DP101", fp);
        bytes_are(encode(*d, "schedule_text", str(text), test_ctx()), t23_setdata(101, data), what);
        // 20.5 is byte 41 (z2m: Number(t) * 2).
        Bytes half = data; half[35] = 41;
        t23_writes(*d, "schedule_text", "06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20.5", 101, half, "t24_bac002: 20.5 degrees are byte 41");
        t24_reads(*d, 101, 0x00, half, "schedule_text", "06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20.5", "t24_bac002: byte 41 reads as 20.5");
        t23_refuses(*d, "schedule_text", str("06:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21"), "t24_bac002: 11 segments are refused (z2m: matches.length !== 12, nothing is sent)");
        t23_refuses(*d, "schedule_text", str((std::string(text) + " 19:00/20").c_str()), "t24_bac002: 13 segments are refused");
        t23_refuses(*d, "schedule_text", str("6:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20"), "t24_bac002: a one-digit hour does not match z2m's regex and is refused");
        t23_refuses(*d, "schedule_text", str("24:00/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20"), "t24_bac002: hour 24 does not match ([01][0-9]|2[0-3])");
        t23_refuses(*d, "schedule_text", str("06:60/20 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20"), "t24_bac002: minute 60 does not match ([0-5][0-9])");
        // Stricter than z2m: its regex scan reads "40" as "4" (byte 8) and "20.7" as "20", a token must be one whole HH:MM/T.
        t23_refuses(*d, "schedule_text", str("06:00/40 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20"), "t24_bac002: 40 degrees are refused (stricter: z2m sends 4 degrees)");
        t23_refuses(*d, "schedule_text", str("06:00/20.7 11:30/21 13:30/22 17:30/23 06:00/24 12:00/23 14:30/22 17:30/21 06:00/19 12:30/20 14:30/21 18:30/20"), "t24_bac002: 20.7 is refused");
        t23_refuses(*d, "schedule_text", ival(7), "t24_bac002: a value that is no text is refused");
        t24_silent(*d, 101, 0x00, Bytes(data.begin(), data.begin() + 30), "schedule_text", "t24_bac002: a report shorter than 36 bytes publishes nothing", nullptr);
        // Fix round 1 (M4): z2m's DP101 `from` returns `schedule` (and keeps `schedule_text` in its state): both keys are published; `schedule` is read-only.
        {
            const DispatchResult r = tuya_report(*d, 101, 0x00, data, test_ctx());
            std::snprintf(what, sizeof what, "t24_bac002: %s DP101 publishes `schedule` as well, with the same text (z2m returns `schedule`)", fp);
            check(s_is(r, "schedule", text) && s_is(r, "schedule_text", text), what);
        }
        t23_refuses(*d, "schedule", str(text), "t24_bac002: `schedule` is read-only (z2m: the writing key is schedule_text)");
        check(find_expose(*d, "schedule") == nullptr, "t24_bac002: `schedule` has no expose (z2m exposes schedule_text only)");
        std::snprintf(what, sizeof what, "t24_bac002: %s schedule_text is a writable text with z2m's description", fp);
        check(t23_text_expose(*d, "schedule_text") && t24_described(*d, "schedule_text", kDescBac002), what);
    }
}

// ── legacy TS0601_thermostat ────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_legacy() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_2atgpdho");
    if (!d) { check(false, "t24_legacy: _TZE200_2atgpdho resolves"); return; }
    check(is(d, "TS0601_thermostat"), "t24_legacy: _TZE200_2atgpdho is the legacy TS0601_thermostat definition");
    t24_reads(*d, 112, 0x00, {6, 0, 20, 0x48, 0, 15, 11, 30, 15, 12, 30, 15, 17, 30, 20, 22, 0, 15}, "workdays_schedule", "06:00/20°C 08:00/15°C 11:30/15°C 12:30/15°C 17:30/20°C 22:00/15°C",
              "t24_legacy: DP112 reads workdays_schedule (bit 0x40 of the hour is the current-slot flag, not part of the hour)");
    t24_reads(*d, 113, 0x00, {6, 0, 20, 8, 0, 15, 11, 30, 15, 12, 30, 15, 17, 30, 20, 22, 0, 15}, "holidays_schedule", "06:00/20°C 08:00/15°C 11:30/15°C 12:30/15°C 17:30/20°C 22:00/15°C", "t24_legacy: DP113 reads holidays_schedule");
    t24_silent(*d, 112, 0x00, {6, 0, 20, 8, 0, 15}, "workdays_schedule", "t24_legacy: a report shorter than 18 bytes publishes nothing");
    const char* const ex = "00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C";
    bytes_are(encode(*d, "workdays_schedule", str(ex), test_ctx()), t23_setdata(112, {0, 20, 5, 1, 20, 5, 6, 59, 15, 18, 0, 5, 20, 0, 5, 23, 30, 5}), "t24_legacy: workdays_schedule writes DP112 as z2m's example does");
    bytes_are(encode(*d, "holidays_schedule", str("06:00/20°C 08:00/15°C 11:30/15°C 12:30/15°C 17:30/20°C 22:00/15°C"), test_ctx()),
              t23_setdata(113, {6, 0, 20, 8, 0, 15, 11, 30, 15, 12, 30, 15, 17, 30, 20, 22, 0, 15}), "t24_legacy: holidays_schedule writes DP113");
    t23_refuses(*d, "workdays_schedule", str("00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C"), "t24_legacy: 5 entries are refused (z2m: undefined.split throws)");
    t23_refuses(*d, "workdays_schedule", str("00:20/4°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C"), "t24_legacy: 4 degrees are refused (5..34)");
    t23_refuses(*d, "workdays_schedule", str("00:20/35°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C"), "t24_legacy: 35 degrees are refused");
    t23_refuses(*d, "workdays_schedule", str("24:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C"), "t24_legacy: hour 24 is refused");
    t23_refuses(*d, "workdays_schedule", str("00:60/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C"), "t24_legacy: minute 60 is refused");
    t23_refuses(*d, "workdays_schedule", str("xx:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 23:30/5°C"), "t24_legacy: an hour that is no number is refused (z2m lets NaN through as 0)");
    t23_refuses(*d, "workdays_schedule", ival(3), "t24_legacy: a value that is no text is refused");
    t23_refuses(*d, "workdays_schedule", str("00:20/5°C 01:20/5°C 6:59/15°C 18:00/5°C 20:00/5°C 22:00/5°C 23:30/5°C"), "t24_legacy: 7 entries are refused (stricter: z2m sends the first six and drops the seventh)");
    for (const char* key : {"workdays_schedule", "holidays_schedule"}) {
        const Expose* x = find_expose(*d, key);
        char what[160];
        std::snprintf(what, sizeof what, "t24_legacy: %s is a writable text with z2m's description", key);
        check(x && x->type == ExposeType::String && x->access == Access::StateSet &&
                  t24_described(*d, key, std::strcmp(key, "workdays_schedule") == 0 ? kDescLegacyWorkdays : kDescLegacyHolidays), what);
    }
    // What the definition already did is still there.
    bytes_are(encode(*d, "current_heating_setpoint", real(21.5f), test_ctx()), t24_frame(2, 0x02, {0, 0, 0, 215}), "t24_legacy: the setpoint still writes DP2 x10");
}

// ── PO-BOCO-ELEC ────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_boco() {
    const int dps[7] = {114, 115, 116, 117, 118, 119, 120};
    for (const char* fp : {"_TZE204_d6i25bwg", "_TZE204_3q3maeoo"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        char what[220];
        if (!d) { check(false, "t24_boco: the fingerprint resolves"); continue; }
        for (int w = 0; w < 7; ++w) {
            std::snprintf(what, sizeof what, "t24_boco: %s DP%d reads %s with the day byte %d in front", fp, dps[w], kT23Keys[w], 81 + w);
            t24_reads(*d, dps[w], 0x00, {static_cast<std::uint8_t>(81 + w), 0, 72, 3, 144, 5}, kT23Keys[w], "comfort / 06:00 / eco / 12:00 / off", what);
            std::snprintf(what, sizeof what, "t24_boco: %s %s writes DP%d with the day byte %d", fp, kT23Keys[w], dps[w], 81 + w);
            t23_writes(*d, kT23Keys[w], "comfort / 06:00 / eco / 12:00 / off", dps[w], {static_cast<std::uint8_t>(81 + w), 0, 72, 3, 144, 5}, what);
            std::snprintf(what, sizeof what, "t24_boco: %s %s is a writable text with z2m's description", fp, kT23Keys[w]);
            check(t23_text_expose(*d, kT23Keys[w]) && t24_described(*d, kT23Keys[w], kDescBocoDay), what);
        }
        // A time after 21:15 does not fit a byte: bit 0x40 of the mode byte before it is bit 8; 24:00 is 288 and ends the list.
        t24_reads(*d, 114, 0x00, {81, 0x40, 8, 3}, "schedule_monday", "comfort / 22:00 / eco", "t24_boco: the time byte 8 with bit 0x40 on the mode byte is 22:00");
        t23_writes(*d, "schedule_sunday", "comfort / 06:00 / eco / 22:00 / off", 120, {87, 0, 72, 0x43, 8, 5}, "t24_boco: 22:00 is 264, byte 8 and bit 0x40 on the mode before it");
        t24_reads(*d, 114, 0x00, {81, 0, 72, 0x43, 32, 5}, "schedule_monday", "comfort / 06:00 / eco", "t24_boco: 24:00 (288) ends the schedule; the bytes after it are padding");
        t23_writes(*d, "schedule_tuesday", "comfort / 06:00 / eco / 24:00 / off", 115, {82, 0, 72, 0x43, 0x20, 5}, "t24_boco: 24:00 is written as 288 (byte 32, bit 0x40)");
        t24_reads(*d, 114, 0x00, {81, 0, 72, 9, 144, 5}, "schedule_monday", "comfort / 06:00", "t24_boco: an unknown mode byte ends the list");
        t24_reads(*d, 114, 0x00, {81}, "schedule_monday", "", "t24_boco: a frame with only the day byte reads as the empty text");
        t23_writes(*d, "schedule_monday", "antifrost", 114, {81, 4}, "t24_boco: a single mode is [day, mode]");
        t23_refuses(*d, "schedule_monday", str("comfort / eco"), "t24_boco: two modes in a row are refused (stricter: z2m sends [81, 0, 3])");
        t23_refuses(*d, "schedule_monday", str("comfort / 06:00"), "t24_boco: a list that does not end with a mode is refused");
        t23_refuses(*d, "schedule_monday", str("06:00 / comfort"), "t24_boco: a list that does not start with a mode is refused");
        t23_refuses(*d, "schedule_monday", str("comfort / 06:07 / off"), "t24_boco: minute 7 is refused (stricter: z2m sends 06:05)");
        t23_refuses(*d, "schedule_monday", str("comfort / 00:00 / off"), "t24_boco: 00:00 is refused (stricter: z2m drops the time and sends [81, 0, 5])");
        t23_refuses(*d, "schedule_monday", str("comfort / 25:00 / off"), "t24_boco: hour 25 is refused");
        t23_refuses(*d, "schedule_monday", str("comfort / 24:05 / off"), "t24_boco: 24:05 is refused");
        t23_refuses(*d, "schedule_monday", str("comfort / 06:00 / boost"), "t24_boco: an unknown mode is refused");
        t23_refuses(*d, "schedule_monday", str("comfort / 01:00 / eco / 02:00 / off / 03:00 / eco / 04:00 / off / 05:00 / eco / 06:00 / off / 07:00 / eco / 08:00 / off / 09:00 / comfort / 10:00 / off"), "t24_boco: ten modes are refused (z2m's own description: 9 at most)");
        t23_refuses(*d, "schedule_monday", ival(1), "t24_boco: a value that is no text is refused");
        // holiday_start_stop, DP143: [yy, month, day, hour, minute, mode, 0, hours]; the end minutes are those of the start (z2m).
        t24_reads(*d, 143, 0x00, {26, 12, 12, 9, 0, 0, 0, 49}, "holiday_start_stop", "2026/12/12 09:00 | 2026/12/14 10:00 | comfort", "t24_boco: DP143 reads start, start + 49 hours and the mode");
        t24_reads(*d, 143, 0x00, {26, 12, 30, 22, 15, 3, 0, 10}, "holiday_start_stop", "2026/12/30 22:15 | 2026/12/31 08:15 | eco", "t24_boco: the end rolls into the next day and keeps the start's minutes");
        bytes_are(encode(*d, "holiday_start_stop", str("2026/12/12 09:00 | 2026/12/14 10:00 | comfort"), test_ctx()), t23_setdata(143, {26, 12, 12, 9, 0, 0, 0, 49}), "t24_boco: holiday_start_stop writes DP143");
        bytes_are(encode(*d, "holiday_start_stop", str("2026/12/12 09:00 | 2026/12/12 21:30 | eco"), test_ctx()), t23_setdata(143, {26, 12, 12, 9, 0, 3, 0, 12}), "t24_boco: the end minutes of the text are ignored (12 hours)");
        t23_refuses(*d, "holiday_start_stop", str("2026/12/12 09:00 | 2027/01/12 10:00 | comfort"), "t24_boco: more than 255 hours is refused (z2m throws)");
        t23_refuses(*d, "holiday_start_stop", str("2026/12/14 09:00 | 2026/12/12 10:00 | comfort"), "t24_boco: a negative interval is refused (z2m throws)");
        t23_refuses(*d, "holiday_start_stop", str("2026/12/12 09:00 | 2026/12/14 10:00 | boost"), "t24_boco: an unknown holiday mode is refused (z2m: syntax error)");
        t23_refuses(*d, "holiday_start_stop", str("2026/12/12 09:00 | 2026/12/14 10:00"), "t24_boco: a holiday without the mode is refused");
        t23_refuses(*d, "holiday_start_stop", str("2026/13/12 09:00 | 2026/12/14 10:00 | comfort"), "t24_boco: month 13 is refused (stricter)");
        t23_refuses(*d, "holiday_start_stop", str("2026/12/12 24:00 | 2026/12/14 10:00 | comfort"), "t24_boco: hour 24 is refused (stricter)");
        t23_refuses(*d, "holiday_start_stop", str("2100/12/12 09:00 | 2100/12/14 10:00 | comfort"), "t24_boco: year 2100 is refused (stricter: the byte holds the year since 2000)");
        t24_silent(*d, 143, 0x00, {26, 12, 12, 9, 0}, "holiday_start_stop", "t24_boco: a holiday frame shorter than 8 bytes publishes nothing (stricter: z2m throws)");
        std::snprintf(what, sizeof what, "t24_boco: %s holiday_start_stop is a writable text with z2m's description", fp);
        check(t23_text_expose(*d, "holiday_start_stop") && t24_described(*d, "holiday_start_stop", kDescBocoHoliday), what);
    }
}

// ── TS0601_smart_temperature_switch ─────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_switch() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_roujjevx");
    if (!d) { check(false, "t24_switch: _TZE284_roujjevx resolves"); return; }
    const std::string one_json =
        "[{\"enabled\":true,\"work_mode\":\"cooling\",\"temperature_f\":68.5,\"start\":{\"hour\":6,\"minute\":30},\"end\":{\"hour\":22,\"minute\":0},"
        "\"week_days\":{\"sunday\":false,\"monday\":true,\"tuesday\":false,\"wednesday\":false,\"thursday\":false,\"friday\":true,\"saturday\":false}}]";
    const std::string two_json =
        "[{\"enabled\":true,\"work_mode\":\"cooling\",\"temperature_f\":68.5,\"start\":{\"hour\":6,\"minute\":30},\"end\":{\"hour\":22,\"minute\":0},"
        "\"week_days\":{\"sunday\":false,\"monday\":true,\"tuesday\":false,\"wednesday\":false,\"thursday\":false,\"friday\":true,\"saturday\":false}},"
        "{\"enabled\":false,\"work_mode\":\"heating\",\"temperature_f\":72,\"start\":{\"hour\":0,\"minute\":0},\"end\":{\"hour\":23,\"minute\":59},"
        "\"week_days\":{\"sunday\":true,\"monday\":false,\"tuesday\":false,\"wednesday\":false,\"thursday\":false,\"friday\":false,\"saturday\":true}}]";
    const std::string one_b64 = "AIACgq0BhgUoIgKH";                           // 00 80 02 82 ad 01 86 05 28 22 02 87
    const std::string two_b64 = "AIACgq0BhgUoIgKHAAAAgtAAAAWfQQI3";           // + 00 00 00 82 d0 00 00 05 9f 41 02 37
    auto published = [&](const std::string& b64) {
        const DispatchResult r = tuya_report(*d, 7, 0x03, t24_ascii(b64), test_ctx());
        const Value* v = r.merged.find("schedules");
        return v && v->type == ValueType::StringRef && v->str ? std::string(v->str) : std::string("(nothing)");
    };
    const std::string mark(1, '\x1D');
    check(published(one_b64) == mark + one_json, "t24_switch: DP7 (a base64 string) reads as the list z2m's thermostatSchedule.from makes: one object per 12-byte record");
    check(published(two_b64) == mark + two_json, "t24_switch: two records read as two objects (a flag byte 0x80 = enabled, the day mask 0x01 sunday .. 0x40 saturday, T = (raw - 0x8000) / 10)");
    check(published(one_b64.substr(0, 12)) == "(nothing)", "t24_switch: a record that is cut short publishes nothing (stricter: z2m throws on the short slice)");
    check(published("!!!!") == "(nothing)", "t24_switch: a DP7 that is no base64 publishes nothing");
    bytes_are(encode(*d, "schedules", str(one_json.c_str()), test_ctx()), t24_frame(7, 0x03, t24_ascii(one_b64)), "t24_switch: one schedule writes DP7 as a base64 string (the checksum byte is the sum of the first ten)");
    bytes_are(encode(*d, "schedules", str(two_json.c_str()), test_ctx()), t24_frame(7, 0x03, t24_ascii(two_b64)), "t24_switch: two schedules write 24 bytes of base64");
    bytes_are(encode(*d, "schedules", str("[]"), test_ctx()), t24_frame(7, 0x03, {}), "t24_switch: an empty list writes the empty string");
    // The temperature is Math.round(F * 10) + 0x8000: -4 F is 0x7fd8.
    {
        std::string neg = two_json;
        neg.replace(neg.find("\"temperature_f\":72"), 18, "\"temperature_f\":-4");
        neg = "[" + neg.substr(neg.find("{\"enabled\":false"));
        bytes_are(encode(*d, "schedules", str(neg.c_str()), test_ctx()), t24_frame(7, 0x03, t24_ascii("AAAAf9gAAAWfQQI8")), "t24_switch: -4 F is 0x7fd8");
    }
    // z2m's expose is `ea.SET` of at most 3 schedules; the converter itself checks nothing, ZHAC refuses what the record cannot hold or the device cannot take.
    std::string four = "[" + one_json.substr(1, one_json.size() - 2);
    four += "," + one_json.substr(1, one_json.size() - 2) + "," + one_json.substr(1, one_json.size() - 2) + "," + one_json.substr(1, one_json.size() - 2) + "]";
    t23_refuses(*d, "schedules", str(four.c_str()), "t24_switch: four schedules are refused (the expose allows 3)");
    t23_refuses(*d, "schedules", str("{\"enabled\":true}"), "t24_switch: an object that is no list is refused");
    t23_refuses(*d, "schedules", str("[1]"), "t24_switch: a list of numbers is refused");
    t23_refuses(*d, "schedules", ival(1), "t24_switch: a value that is no text is refused");
    auto bad = [&](const char* from, const char* to, const char* what) {
        std::string s = one_json;
        const std::size_t at = s.find(from);
        s.replace(at, std::strlen(from), to);
        t23_refuses(*d, "schedules", str(s.c_str()), what);
    };
    bad("\"hour\":6", "\"hour\":24", "t24_switch: hour 24 is refused (the expose: 0..23)");
    bad("\"minute\":30", "\"minute\":60", "t24_switch: minute 60 is refused");
    bad("\"hour\":6", "\"hour\":6.5", "t24_switch: a fractional hour is refused (stricter: z2m truncates)");
    bad("\"cooling\"", "\"fan\"", "t24_switch: a work_mode that is neither heating nor cooling is refused");
    bad("\"enabled\":true", "\"enabled\":\"yes\"", "t24_switch: `enabled` that is no boolean is refused");
    bad("68.5", "300", "t24_switch: 300 F is refused (stricter: the setpoint range of the model is -4..221)");
    bad("\"temperature_f\":68.5,", "", "t24_switch: a schedule with no temperature is refused (stricter: z2m writes 0x0000 = -3276.8 F)");
    bad("\"monday\":true", "\"monday\":1", "t24_switch: a day that is no boolean is refused");
    const Expose* x = find_expose(*d, "schedules");
    check(x && x->type == ExposeType::String && x->access == Access::Set && x->description && std::strcmp(x->description, kDescSwitch) == 0,
          "t24_switch: `schedules` is a settable list with z2m's description");
}

// ── the writers and the rows ────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t24_hook_table() {
    struct W { std::uint8_t id; std::uint8_t wire; };
    const W ws[] = {{tuya::kTuyaRawWriterScheduleTrv602z, 0}, {tuya::kTuyaRawWriterScheduleTrv603wz, 0}, {tuya::kTuyaRawWriterHolidayUnixTs, 0},
                    {tuya::kTuyaRawWriterScheduleTv02, 0}, {tuya::kTuyaRawWriterHolidayTv02, 3}, {tuya::kTuyaRawWriterScheduleLegacy, 0},
                    {tuya::kTuyaRawWriterScheduleBac002, 0}, {tuya::kTuyaRawWriterScheduleBoco, 0}, {tuya::kTuyaRawWriterHolidayBoco, 0},
                    {tuya::kTuyaRawWriterSchedulesList, 3}, {tuya::kTuyaRawWriterThermosphere, 0}};
    for (const W& w : ws) {
        const tuya::TuyaRawWriter* found = nullptr;
        int same = 0;
        for (std::size_t i = 0; i < tuya::kTuyaRawWritersCount; ++i)
            if (tuya::kTuyaRawWriters[i].id == w.id) { found = &tuya::kTuyaRawWriters[i]; ++same; }
        char what[160];
        std::snprintf(what, sizeof what, "t24_hook_table: writer id %u is registered once with an expander, an encoder and keys", w.id);
        check(same == 1 && found && found->expand && found->encode && found->keys && found->n_keys > 0, what);
        std::snprintf(what, sizeof what, "t24_hook_table: writer id %u sends a datapoint of wire type %u (3 = string, 0 = raw)", w.id, w.wire);
        check(found && found->wire_type == w.wire, what);
    }
    check(tuya::kTuyaRawWriterScheduleTrv602z == 13 && tuya::kTuyaRawWriterThermosphere == 23, "t24_hook_table: the ids follow Task 23's 10, 11, 12 without a gap");
    const tuya::TuyaDpMapEntry rows[] = {
        tuya::dp::schedule_trv602z(102, "schedule_monday", 1), tuya::dp::schedule_trv603wz(103, "schedule_monday"), tuya::dp::holiday_unix_ts(110, "holiday_time"),
        tuya::dp::schedule_tv02(106, "schedule"), tuya::dp::holiday_tv02(46, "holiday_start_stop"), tuya::dp::schedule_legacy(112, "workdays_schedule"),
        tuya::dp::schedule_bac002(101, "schedule_text"), tuya::dp::schedule_boco(114, "schedule_monday", 1), tuya::dp::holiday_boco(143, "holiday_start_stop"),
        tuya::dp::schedules_list(7, "schedules"), tuya::dp::schedule_thermosphere(16),
    };
    for (std::size_t i = 0; i < std::size(rows); ++i) {
        const tuya::TuyaRawWriter* w = tuya::tuya_raw_writer(rows[i]);
        check(w && w->id == ws[i].id, "t24_hook_table: each row constructor names its own writer");
        // Identical-code folding: every expander replaced by ONE address; the id still finds the writer.
        tuya::TuyaDpMapEntry folded = rows[i];
        folded.expand = &tuya::tuya_dp_expand_thresholds;
        check(tuya::tuya_raw_writer(folded) == w, "t24_hook_table: a row whose expander was folded into another address still finds its own writer");
    }
    // TV02: the day rows share the DP106 row's expander and have no writer (z2m ea.STATE).
    const tuya::TuyaDpMapEntry day = tuya::dp::schedule_single_read(108, "schedule_monday");
    check(day.expand == rows[3].expand && tuya::tuya_raw_writer(day) == nullptr, "t24_hook_table: a TV02 day row has the composite row's decoder and no writer");
    // None of these rows derives an expose: every definition lists its own (z2m's descriptions).
    const tuya::TuyaDatapointMap all{rows, static_cast<std::uint8_t>(std::size(rows))};
    Expose ex[16] = {};
    const char* labels[8] = {};
    check(tuya::exposes_from_dp_map(all, ex, 16, labels, 8) == 0, "t24_hook_table: the new rows derive no expose of their own");
    // The thermosphere row is found by the keys of its writer, the seven days.
    const tuya::TuyaDpMapEntry th[] = {tuya::dp::schedule_thermosphere(16)};
    const tuya::TuyaDatapointMap thm{th, 1};
    for (const char* k : kT23Keys) check(tuya::tuya_raw_row_for_key(thm, k) == &th[0], "t24_hook_table: a day key is routed to the thermosphere row");
    check(tuya::tuya_raw_row_for_key(thm, "schedule") == nullptr && tuya::tuya_raw_row_for_key(thm, "schedule_text") == nullptr, "t24_hook_table: other keys are not");
}

// Where the rows are: every registered definition's datapoint maps. No Raw row carries the old ScheduleDay flag any more (TV02, TRV602Z and TRV603-WZ were the
// last); T24_DUMP=1 lists the rows of the new writers per definition.
void t24_rows_in_registry() {
    int flagged = 0;
    std::map<std::uint8_t, int> by_writer;
    std::set<const void*> seen;
    for (const PreparedDefinition* d : registries()) {
        auto scan = [&](const void* cfg) {
            if (!cfg) return;
            const auto* m = static_cast<const tuya::TuyaDatapointMap*>(cfg);
            if (!seen.insert(m->entries).second) return;       // definitions that share a table count it once
            for (std::uint8_t r = 0; r < m->count; ++r) {
                const tuya::TuyaDpMapEntry& e = m->entries[r];
                if (e.type != TuyaDpType::Raw) continue;
                if (e.flags & tuya::kTuyaDpFlagScheduleDay) ++flagged;
                if (!e.enum_table && e.enum_count >= tuya::kTuyaRawWriterScheduleTrv602z && e.enum_count <= tuya::kTuyaRawWriterThermosphere) ++by_writer[e.enum_count];
            }
        };
        for (std::uint8_t i = 0; i < d->to_zigbee_count; ++i)
            if (d->to_zigbee[i] && d->to_zigbee[i]->fn == &tuya::tz_tuya_datapoints) scan(d->to_zigbee[i]->user_config);
        for (std::uint8_t i = 0; i < d->from_zigbee_count; ++i)
            if (d->from_zigbee[i] && d->from_zigbee[i]->family == FrameFamily::TuyaDp && d->from_zigbee[i]->fn.tuya_fn == &tuya::fz_tuya_datapoints) scan(d->from_zigbee[i]->user_config);
    }
    if (std::getenv("T24_DUMP")) for (const auto& kv : by_writer) std::printf("  writer %u: %d row(s) in %zu distinct map(s) scanned\n", kv.first, kv.second, seen.size());
    check(flagged == 0, "t24_rows_in_registry: no registered Raw row carries the old ScheduleDay flag (4 x [h, m, t * 2], z2m's format of none of them)");
    // Distinct rows (maps shared by several definitions count once): 13 TV02 defs share one table.
    check(by_writer[tuya::kTuyaRawWriterScheduleTv02] == 1 && by_writer[tuya::kTuyaRawWriterHolidayTv02] == 1, "t24_rows_in_registry: the TV02 table carries the composite and the holiday row once");
    check(by_writer[tuya::kTuyaRawWriterScheduleTrv602z] == 7 && by_writer[tuya::kTuyaRawWriterScheduleTrv603wz] == 7 && by_writer[tuya::kTuyaRawWriterHolidayUnixTs] == 1,
          "t24_rows_in_registry: TRV602Z (one shared table) and TRV603-WZ carry seven day rows each, TRV603-WZ the holiday row");
    check(by_writer[tuya::kTuyaRawWriterScheduleBoco] == 7 && by_writer[tuya::kTuyaRawWriterHolidayBoco] == 1 && by_writer[tuya::kTuyaRawWriterScheduleBac002] == 1 &&
          by_writer[tuya::kTuyaRawWriterScheduleLegacy] == 2 && by_writer[tuya::kTuyaRawWriterSchedulesList] == 1 && by_writer[tuya::kTuyaRawWriterThermosphere] == 1,
          "t24_rows_in_registry: PO-BOCO-ELEC, BAC-002-ALZB, the legacy thermostat, the switch and the thermosphere carry their rows");
}

// The older tests pin what the variants did before; Task 24 changes it where z2m says so (listed in the report, "Earlier fixes changed").
void t24_schedule_variants() {
    t24_trv602z();
    t24_trv603wz();
    t24_tv02();
    t24_thermosphere();
    t24_bac002();
    t24_legacy();
    t24_boco();
    t24_switch();
    t24_hook_table();
    t24_rows_in_registry();
}


// ── Task 25: packed per-phase datapoints ────────────────────────────
// One 8-byte blob and what z2m's four converters make of it (t25_z2m_vectors.js): voltage (all), current / power of phaseVariant2WithPhase (24 bit,
// negative rules), of phaseVariant3 (24 bit, unsigned) and of phaseVariant2 (the narrow reads).
struct T25Vec {
    const char* name; Bytes blob;
    double volt, cur24; std::int64_t p_signed, p_unsigned;   // 2WithPhase / 3
    double cur16; std::int64_t p16;                          // phaseVariant2
};
const T25Vec kT25Vecs[] = {
    {"brief -20 W offset form", {9, 38, 0, 0, 146, 153, 153, 134}, 234.2, 0.146, -20, 10066310, 0.146, 39302},
    {"brief -9 W two's complement", {9, 38, 0, 0, 29, 255, 255, 247}, 234.2, 0.029, -9, 16777207, 0.029, 65527},
    {"50 W", {9, 38, 0, 0, 146, 0, 0, 50}, 234.2, 0.146, 50, 50, 0.146, 50},
    {"0 W", {9, 38, 0, 0, 146, 0, 0, 0}, 234.2, 0.146, 0, 0, 0.146, 0},
    {"wide current and power", {9, 38, 1, 2, 3, 18, 52, 86}, 234.2, 66.051, 1193046, 1193046, 0.515, 13398},
    {"0x7fffff W", {9, 38, 0, 0, 146, 127, 255, 255}, 234.2, 0.146, 8388607, 8388607, 0.146, 65535},
    {"0x800000 W", {9, 38, 0, 0, 146, 128, 0, 0}, 234.2, 0.146, -1677722, 8388608, 0.146, 0},
    {"0x99999a W", {9, 38, 0, 0, 146, 153, 153, 154}, 234.2, 0.146, 0, 10066330, 0.146, 39322},
    {"0x99999b W", {9, 38, 0, 0, 146, 153, 153, 155}, 234.2, 0.146, -6710885, 10066331, 0.146, 39323},
};
// phaseVariant1 (TS0601_din_1): voltage = (b[14] | b[13] << 8) / 10, current = (b[12] | b[11] << 8) / 1000.
const Bytes kT25V1Blob16 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 146, 9, 38, 99};     // 234.2 V, 0.146 A
const Bytes kT25V1Blob15 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 244, 8, 252};          // 230.0 V, 0.5 A

enum class T25Kind { V1, V2, V2P, V3 };
struct T25Row { std::uint8_t dp; const char* volt; const char* cur; const char* pow; };
constexpr T25Row kT25Plain[] = {{6, "voltage", "current", "power"}};
constexpr T25Row kT25ABC[] = {{6, "voltage_a", "current_a", "power_a"}, {7, "voltage_b", "current_b", "power_b"}, {8, "voltage_c", "current_c", "power_c"}};
constexpr T25Row kT25L12[] = {{6, "voltage_l1", "current_l1", "power_l1"}, {7, "voltage_l2", "current_l2", "power_l2"}};
constexpr T25Row kT25CBA[] = {{6, "voltage_c", "current_c", "power_c"}, {7, "voltage_b", "current_b", "power_b"}, {8, "voltage_a", "current_a", "power_a"}};

// `rows` of one definition against z2m's converter `kind`: every vector, the exact keys (and none of the other phases' or the plain ones), and the
// exposes behind the keys.
template <std::size_t N>
void t25_decode(const PreparedDefinition* d, const char* who, T25Kind kind, const T25Row (&rows)[N]) {
    char what[240];
    if (!d) { std::snprintf(what, sizeof what, "t25_decode: %s resolves", who); check(false, what); return; }
    RuntimeContext& ctx = test_ctx();
    for (const T25Row& row : rows) {
        if (d->exposes) {
            for (const char* k : {row.volt, row.cur, kind == T25Kind::V1 ? nullptr : row.pow}) {
                if (!k) continue;
                std::snprintf(what, sizeof what, "t25_decode: %s has the expose %s", who, k);
                check(find_expose(*d, k) != nullptr, what);
            }
        }
        if (kind == T25Kind::V1) {
            const struct { const char* name; const Bytes* blob; double v, c; } v1[] = {
                {"16 bytes", &kT25V1Blob16, 234.2, 0.146}, {"15 bytes", &kT25V1Blob15, 230.0, 0.5}};
            for (const auto& x : v1) {
                const DispatchResult r = tuya_report(*d, row.dp, 0x00, *x.blob, ctx);
                std::snprintf(what, sizeof what, "t25_decode: %s DP%u %s (phaseVariant1) -> %s %.1f, %s %.3f, no power", who, row.dp, x.name, row.volt, x.v, row.cur, x.c);
                check(approx(f_of(r, row.volt), x.v) && approx(f_of(r, row.cur), x.c) && !has(r, row.pow) && !has(r, "power"), what);
            }
            // z2m publishes 0 V / 0 A from the missing bytes of a short blob; the hub publishes nothing for a payload that is not one.
            const Bytes shorter(kT25V1Blob15.begin(), kT25V1Blob15.end() - 1);
            const DispatchResult r = tuya_report(*d, row.dp, 0x00, shorter, ctx);
            std::snprintf(what, sizeof what, "t25_decode: %s DP%u a 14-byte payload publishes no voltage / current (and no dp_%u)", who, row.dp, row.dp);
            check(!has(r, row.volt) && !has(r, row.cur), what);
            continue;
        }
        for (const T25Vec& v : kT25Vecs) {
            const DispatchResult r = tuya_report(*d, row.dp, 0x00, v.blob, ctx);
            const double want_c = kind == T25Kind::V2 ? v.cur16 : v.cur24;
            const std::int64_t want_p = kind == T25Kind::V2 ? v.p16 : kind == T25Kind::V2P ? v.p_signed : v.p_unsigned;
            std::snprintf(what, sizeof what, "t25_decode: %s DP%u %s -> %s %.1f, %s %.3f, %s %lld", who, row.dp, v.name, row.volt, v.volt, row.cur, want_c,
                          row.pow, static_cast<long long>(want_p));
            check(approx(f_of(r, row.volt), v.volt) && approx(f_of(r, row.cur), want_c) && i_of(r, row.pow, want_p), what);
        }
        // The other phases' keys and the plain triple are not published by this datapoint.
        const DispatchResult r = tuya_report(*d, row.dp, 0x00, kT25Vecs[2].blob, ctx);
        for (const T25Row& other : rows) {
            if (&other == &row) continue;
            std::snprintf(what, sizeof what, "t25_decode: %s DP%u publishes no %s / %s / %s", who, row.dp, other.volt, other.cur, other.pow);
            check(!has(r, other.volt) && !has(r, other.cur) && !has(r, other.pow), what);
        }
        if (kind == T25Kind::V2P) {
            std::snprintf(what, sizeof what, "t25_decode: %s DP%u publishes no plain voltage / current / power", who, row.dp);
            check(!has(r, "voltage") && !has(r, "current") && !has(r, "power"), what);
        }
        std::snprintf(what, sizeof what, "t25_decode: %s DP%u does not surface as dp_%u", who, row.dp, row.dp);
        char key[16]; std::snprintf(key, sizeof key, "dp_%u", row.dp);
        check(!has(r, key), what);
    }
}

template <std::size_t N>
void t25_model(const char* z2m_model, std::initializer_list<const char*> manufacturers, T25Kind kind, const T25Row (&rows)[N]) {
    for (const char* m : manufacturers) {
        char who[120];
        std::snprintf(who, sizeof who, "%s (%s)", z2m_model, m);
        t25_decode(resolve("TS0601", m), who, kind, rows);
    }
}

// The expanders by themselves: what z2m's converters do with a payload of the wrong size, and the keys they are given.
bool t25_expand(const tuya::TuyaDpMapEntry& e, const Bytes& b, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value raw{}; raw.type = ValueType::BytesRef; raw.bytes = std::span<const std::uint8_t>(b.data(), b.size());
    return e.expand && e.expand(e, raw, test_ctx(), out);
}
void t25_expanders() {
    const tuya::TuyaPhaseKeys custom{"v", "i", nullptr};
    {   // phaseVariant1: voltage and current only; a null power key is no key, a power key is ignored.
        const tuya::TuyaDpMapEntry e = tuya::dp::phase_variant1(6, &custom);
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        check(t25_expand(e, kT25V1Blob16, out) && out.find("v") && out.find("i") && out.find("power") == nullptr,
              "t25_expanders: phase_variant1 with a null power key publishes the two keys it was given");
        const tuya::TuyaDpMapEntry p = tuya::dp::phase_variant1(6, &tuya::kTuyaPhaseKeysPlain);
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o2{};
        check(t25_expand(p, kT25V1Blob16, o2) && o2.find("voltage") && o2.find("current") && o2.find("power") == nullptr,
              "t25_expanders: phase_variant1 never publishes power (z2m reads no power from the blob)");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o3{};
        check(!t25_expand(p, Bytes(14, 7), o3) && o3.find("voltage") == nullptr, "t25_expanders: phase_variant1 abstains on 14 bytes");
        Bytes longer = kT25V1Blob16; longer.insert(longer.end(), {7, 7, 7});
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o4{};
        check(t25_expand(p, longer, o4) && approx(o4.find("voltage") ? o4.find("voltage")->f : -1, 234.2),
              "t25_expanders: phase_variant1 reads a longer payload at the same offsets");
    }
    {   // phaseVariant3: unsigned, 8 bytes.
        const tuya::TuyaDpMapEntry e = tuya::dp::phase_variant3(6, &tuya::kTuyaPhaseKeysPlain);
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        check(t25_expand(e, kT25Vecs[1].blob, out) && out.find("power") && out.find("power")->type == ValueType::Int &&
                  out.find("power")->i == 16777207,
              "t25_expanders: phase_variant3 0xFFFFF7 is 16777207 (z2m has no negative-power rule for it)");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o2{};
        check(!t25_expand(e, Bytes(7, 1), o2) && o2.find("voltage") == nullptr, "t25_expanders: phase_variant3 abstains on 7 bytes");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o3{};
        check(t25_expand(tuya::dp::phase_variant2_with_phase(6, &tuya::kTuyaPhaseKeysPlain), kT25Vecs[1].blob, o3) && o3.find("power") &&
                  o3.find("power")->i == -9,
              "t25_expanders: phase_variant2_with_phase keeps the negative-power rules (0xFFFFF7 is -9)");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o4{};
        check(t25_expand(tuya::dp::phase_variant2(6, &tuya::kTuyaPhaseKeysPlain), kT25Vecs[4].blob, o4) && approx(o4.find("current")->f, 0.515) &&
                  o4.find("power")->i == 13398,
              "t25_expanders: phase_variant2 keeps the narrow reads (current 0.515, power 13398 of the wide blob)");
    }
    {   // The per-phase key triples: voltage_<p> / current_<p> / power_<p>, which tuya.exposes.*WithPhase publish.
        struct { const tuya::TuyaPhaseKeys* k; const char* p; } ks[] = {
            {&tuya::kTuyaPhaseKeysA, "a"}, {&tuya::kTuyaPhaseKeysB, "b"}, {&tuya::kTuyaPhaseKeysC, "c"},
            {&tuya::kTuyaPhaseKeysL1, "l1"}, {&tuya::kTuyaPhaseKeysL2, "l2"}};
        for (const auto& x : ks) {
            char v[24], c[24], p[24], what[120];
            std::snprintf(v, sizeof v, "voltage_%s", x.p); std::snprintf(c, sizeof c, "current_%s", x.p); std::snprintf(p, sizeof p, "power_%s", x.p);
            std::snprintf(what, sizeof what, "t25_expanders: kTuyaPhaseKeys for phase %s is %s / %s / %s", x.p, v, c, p);
            check(std::strcmp(x.k->voltage, v) == 0 && std::strcmp(x.k->current, c) == 0 && std::strcmp(x.k->power, p) == 0, what);
        }
    }
}

// The datapoints behind the keys, by z2m model (tuya.ts line of the DP6 row in the comment).
void t25_phases() {
    t25_expanders();
    // phaseVariant3 (unsigned): SPM01V1-GT :19857, TS0601_bidirectional_energy meter :20069.
    t25_model("SPM01V1-GT", {"_TZE204_d2zfgtij", "_TZE284_d2zfgtij", "_TZE200_d2zfgtij"}, T25Kind::V3, kT25Plain);
    t25_model("TS0601_bidirectional_energy meter", {"_TZE204_ac0fhfiq", "_TZE284_ac0fhfiq", "_TZE28C1000000_ac0fhfiq"}, T25Kind::V3, kT25Plain);
    // phaseVariant2WithPhase a / b / c: SPM02V1-GT :19910, SDM01V1-GT :19975, TS0601_3_phase_clamp_meter_relay :18190, TOQCB2-80 :23819, ATMS10013Z3 :26079.
    t25_model("SPM02V1-GT", {"_TZE204_wjk6rurm", "_TZE284_wjk6rurm", "_TZE200_wjk6rurm"}, T25Kind::V2P, kT25ABC);
    t25_model("SDM01V1-GT", {"_TZE204_s4sa1mcx", "_TZE284_s4sa1mcx", "_TZE200_s4sa1mcx"}, T25Kind::V2P, kT25ABC);
    t25_model("TS0601_3_phase_clamp_meter_relay", {"_TZE200_x8fp01wi", "_TZE204_x8fp01wi"}, T25Kind::V2P, kT25ABC);
    t25_model("TOQCB2-80", {"_TZE284_q22avxbv", "_TZE204_q22avxbv", "_TZE204_mrffaamu", "_TZE204_tzreobvu", "_TZE284_mrffaamu", "_TZE284_tzreobvu",
                            "_TZE284_9xstqowh", "_TZE284_kv1nvirl", "_TZE284_lyqazpe6", "_TZE204_lyqazpe6"}, T25Kind::V2P, kT25ABC);
    t25_model("ATMS10013Z3", {"_TZE284_a14rjslz", "_TZE284_73llxjvf"}, T25Kind::V2P, kT25ABC);
    // phaseVariant2WithPhase l1 / l2: SDM02V1-GT :20033.
    t25_model("SDM02V1-GT", {"_TZE204_x8diwkqb", "_TZE284_x8diwkqb", "_TZE200_x8diwkqb"}, T25Kind::V2P, kT25L12);
    // phaseVariant2 (narrow): TOWSMR1 :22631, EA4161C-BI :22968, TS0601_din_2 :14556, TS0601_din_3 :14625, TS0601_din_4 :24248, TO-Q-SA1 :27403.
    t25_model("TOWSMR1", {"_TZE204_kobbcyum", "_TZE284_kobbcyum", "_TZE284_hecsejsb", "_TZE284_432zhuwe", "_TZE204_432zhuwe", "_TZE284_s5vuaadg",
                          "_TZE284_tuhfx7tf", "_TZE204_tuhfx7tf"}, T25Kind::V2, kT25Plain);
    t25_model("EA4161C-BI", {"_TZE204_l6llgoxq"}, T25Kind::V2, kT25Plain);
    t25_model("TS0601_din_2", {"_TZE200_lsanae15", "_TZE204_lsanae15"}, T25Kind::V2, kT25Plain);
    t25_model("TS0601_din_3", {"_TZE200_rhblgy0z", "_TZE204_rhblgy0z"}, T25Kind::V2, kT25Plain);
    t25_model("TS0601_din_4", {"_TZE204_fhvdgeuh", "_TZE200_abatw3kj", "_TZE204_4bjixefp"}, T25Kind::V2, kT25Plain);
    t25_model("TO-Q-SA1", {"_TZE284_pglpvdar", "_TZE284_4hdbt6rn"}, T25Kind::V2, kT25Plain);
    // phaseVariant1: TS0601_din_1 :14151.
    t25_model("TS0601_din_1", {"_TZE200_bkkmqmyo", "_TZE200_eaac7dkw", "_TZE204_bkkmqmyo"}, T25Kind::V1, kT25Plain);
    // Already there before this task, kept: the 3-phase clamp meter (:18158) and the STB3L-125-ZJ boards (:14341, no applicationVersion known).
    t25_model("TS0601_3_phase_clamp_meter", {"_TZE200_nslr42tt"}, T25Kind::V2P, kT25ABC);
    t25_model("STB3L-125-ZJ", {"_TZE200_wbhaespm", "_TZE204_wbhaespm", "_TZE284_wbhaespm"}, T25Kind::V2P, kT25ABC);
}

// SDM02V1-GT: DP54 = energy_l2 and DP57 = energy_produced_l1 (tuya.ts:20041-20042; the two keys were swapped). Every energy DP of the three
// per-phase models, /100 (divideBy100).
void t25_energy_keys() {
    RuntimeContext& ctx = test_ctx();
    char what[200];
    struct Row { std::uint8_t dp; const char* key; };
    const Row sdm02[] = {{53, "energy_l1"}, {54, "energy_l2"}, {57, "energy_produced_l1"}, {58, "energy_produced_l2"}};
    const Row spm02[] = {{53, "energy_a"}, {54, "energy_b"}, {55, "energy_c"}, {57, "energy_produced_a"}, {58, "energy_produced_b"}, {59, "energy_produced_c"}};
    for (const char* m : {"_TZE204_x8diwkqb", "_TZE284_x8diwkqb", "_TZE200_x8diwkqb"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        if (!d) { check(false, "t25_energy_keys: SDM02V1-GT resolves"); continue; }
        for (const Row& r : sdm02) {
            const DispatchResult res = tuya_report(*d, r.dp, 0x02, {0, 0, 0x30, 0x39}, ctx);   // 12345 -> 123.45
            std::snprintf(what, sizeof what, "t25_energy_keys: SDM02V1-GT (%s) DP%u 12345 -> %s 123.45 and no other energy key", m, r.dp, r.key);
            int keys = 0;
            for (const Row& o : sdm02) keys += has(res, o.key);
            check(approx(f_of(res, r.key), 123.45) && keys == 1, what);
            std::snprintf(what, sizeof what, "t25_energy_keys: SDM02V1-GT (%s) exposes %s", m, r.key);
            check(!d->exposes || find_expose(*d, r.key), what);
        }
    }
    for (const char* m : {"_TZE204_wjk6rurm", "_TZE204_s4sa1mcx"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        if (!d) { check(false, "t25_energy_keys: SPM02V1-GT / SDM01V1-GT resolves"); continue; }
        for (const Row& r : spm02) {
            const DispatchResult res = tuya_report(*d, r.dp, 0x02, {0, 0, 0x30, 0x39}, ctx);
            std::snprintf(what, sizeof what, "t25_energy_keys: (%s) DP%u 12345 -> %s 123.45 (unchanged)", m, r.dp, r.key);
            check(approx(f_of(res, r.key), 123.45), what);
        }
    }
}

// ZXB3-125 (tuya.ts:14375-14509): TS0601 / _TZE204_wbhaespm with applicationVersion 74 (priority 1) beats the STB3L-125-ZJ definition on the same
// manufacturer name; DP6 / 7 / 8 are phase c / b / a. The hub passes the Basic applicationVersion only (zhc_adapter.cpp find_definition), so the
// fingerprint is that version.
const PreparedDefinition* t25_find(const char* manu, int app_version, std::span<const DeviceEndpoint> eps = {}) {
    return find_definition("TS0601", manu, all(), eps, app_version);
}
void t25_zxb3() {
    const PreparedDefinition* zx = t25_find("_TZE204_wbhaespm", 74);
    const PreparedDefinition* stb = resolve("TS0601", "_TZE204_wbhaespm");
    if (!zx || !stb) { check(false, "t25_zxb3: both definitions resolve"); return; }
    check(is(zx, "ZXB3-125") && zx->vendor && std::strcmp(zx->vendor, "SMTONOFF") == 0, "t25_zxb3: _TZE204_wbhaespm with applicationVersion 74 is ZXB3-125 / SMTONOFF");
    check(!is(stb, "ZXB3-125") && stb == t25_find("_TZE204_wbhaespm", -1) && stb == t25_find("_TZE204_wbhaespm", 73) && stb == t25_find("_TZE204_wbhaespm", 75),
          "t25_zxb3: without version 74 (unknown, 73, 75) the manufacturer name is the STB3L-125-ZJ definition");
    check(t25_find("_TZE200_wbhaespm", 74) == resolve("TS0601", "_TZE200_wbhaespm") && !is(t25_find("_TZE200_wbhaespm", 74), "ZXB3-125") &&
              !is(t25_find("_TZE284_wbhaespm", 74), "ZXB3-125"),
          "t25_zxb3: z2m's ZXB3-125 fingerprint is _TZE204_wbhaespm only; _TZE200_ / _TZE284_wbhaespm at version 74 stay STB3L-125-ZJ");
    check(!is(t25_find("_TZE204_other", 74), "ZXB3-125") && !is(t25_find("_TZE284_nslr42tt", 74), "ZXB3-125"),
          "t25_zxb3: another manufacturer name at version 74 is not ZXB3-125");
    // Endpoints known as well (a host that passes them): the version decides, and a def whose layout names the device vetoes nothing else.
    static const std::uint16_t kIn1[] = {0x0000, 0x0004, 0x0005, 0xef00}, kOut1[] = {0x000a, 0x0019}, kOut242[] = {0x0021};
    const DeviceEndpoint eps[] = {{1, 0x0104, 0x0051, std::span<const std::uint16_t>(kIn1), std::span<const std::uint16_t>(kOut1)},
                                  {242, 0xa1e0, 0x0061, std::span<const std::uint16_t>(), std::span<const std::uint16_t>(kOut242)}};
    check(is(t25_find("_TZE204_wbhaespm", 74, eps), "ZXB3-125") && !is(t25_find("_TZE204_wbhaespm", 73, eps), "ZXB3-125"),
          "t25_zxb3: with the endpoint list passed too, version 74 is ZXB3-125 and 73 is not");

    t25_decode(zx, "ZXB3-125 (_TZE204_wbhaespm, version 74)", T25Kind::V2P, kT25CBA);
    t25_decode(stb, "STB3L-125-ZJ (_TZE204_wbhaespm)", T25Kind::V2P, kT25ABC);
    // DP6 is phase c on a ZXB3 board and phase a on an STB3L board: the same blob, the opposite keys.
    RuntimeContext& ctx = test_ctx();
    const DispatchResult rz = tuya_report(*zx, 6, 0x00, kT25Vecs[0].blob, ctx);
    const DispatchResult rs = tuya_report(*stb, 6, 0x00, kT25Vecs[0].blob, ctx);
    check(i_of(rz, "power_c", -20) && !has(rz, "power_a") && i_of(rs, "power_a", -20) && !has(rs, "power_c"),
          "t25_zxb3: DP6 [9,38,0,0,146,153,153,134] is power_c on ZXB3-125 and power_a on STB3L-125-ZJ");
    const DispatchResult rz8 = tuya_report(*zx, 8, 0x00, kT25Vecs[1].blob, ctx);
    check(i_of(rz8, "power_a", -9) && approx(f_of(rz8, "current_a"), 0.029) && !has(rz8, "power_c"), "t25_zxb3: DP8 [9,38,0,0,29,255,255,247] is power_a -9 on ZXB3-125");

    // The rest of tuya.ts:14485-14512 is the STB3L list: the same rows (energy /100, state, temperature /10, leakage_test, threshold_2 / _3).
    const DispatchResult e = tuya_report(*zx, 1, 0x02, {0, 0, 0x04, 0xD2}, ctx);
    check(approx(f_of(e, "energy"), 12.34), "t25_zxb3: DP1 1234 -> energy 12.34");
    const DispatchResult st = tuya_report(*zx, 16, 0x01, {1}, ctx);
    check(b_is(st, "state", true), "t25_zxb3: DP16 true -> state true");
    const DispatchResult t = tuya_report(*zx, 102, 0x02, {0, 0, 0x01, 0x2C}, ctx);
    check(approx(f_of(t, "temperature"), 30.0), "t25_zxb3: DP102 300 -> temperature 30.0");
    const DispatchResult lt = tuya_report(*zx, 21, 0x01, {1}, ctx);
    check(b_is(lt, "leakage_test", true), "t25_zxb3: DP21 true -> leakage_test true");
    t21_write(*zx, {}, "state", bval(true), tuya_frame({16, 0x01, 0x00, 0x01, 0x01}), "t25_zxb3: state writes DP16 bool");
    t21_write(*zx, {{"over_current_breaker", "1"}}, "over_current_threshold", uval(30), t21_raw(18, {1, 1, 0, 30}),
              "t25_zxb3: over_current_threshold 30 (breaker ON kept) -> DP18 raw [1,1,0,30], as STB3L-125-ZJ");
    t21_write(*zx, {{"overload_breaker", "1"}}, "overload_threshold", uval(10), t21_raw(17, {3, 1, 0, 10}), "t25_zxb3: overload_threshold 10 -> DP17 raw [3,1,0,10]");
    const DispatchResult r18 = tuya_report(*zx, 18, 0x00, {1, 1, 0, 30, 3, 0, 1, 0x2C, 4, 1, 0, 180, 8, 1, 0, 100}, ctx);
    check(b_is(r18, "over_current_breaker", true) && i_of(r18, "over_current_threshold", 30) && i_of(r18, "over_voltage_threshold", 300) &&
              i_of(r18, "insufficient_balance_threshold", 100) && !has(r18, "dp_18"),
          "t25_zxb3: DP18 decodes the four breakers and thresholds");
    check(find_expose(*zx, "state") && find_expose(*zx, "energy") && find_expose(*zx, "temperature") && find_expose(*zx, "leakage_test") &&
              find_expose(*zx, "over_current_threshold") && find_expose(*zx, "high_temperature_threshold") &&
              find_expose(*zx, "high_temperature_threshold")->access == Access::StateSet,
          "t25_zxb3: the exposes of tuya.ts:14405-14477 (state, energy, temperature, leakage_test, the 14 settings)");
    // The STB3L definition keeps working at version 74 on its other names (nothing moved with the new fingerprint).
    check(resolve("TS0601", "_TZE200_wbhaespm") != nullptr && resolve("TS0601", "_TZE284_wbhaespm") != nullptr, "t25_zxb3: _TZE200_ / _TZE284_wbhaespm still resolve");
}

// ── Task 26: signed power, breaker fault list, SDM01 V1 / V2 ────────
// The wire value is the signed int32 of a 4-byte number datapoint (z2m convertBufferToNumber, signed); the results are z2m's own
// (task-26-z2m-vectors.txt, "valueConverter.power").
struct T26PowerVec { std::int64_t wire; std::int64_t want; };
constexpr T26PowerVec kT26PowerVecs[] = {
    {0x19999990, -12}, {500, 500}, {0, 0}, {1, 1}, {-1, -1}, {-5, -5}, {0x0fffffff, 268435455}, {0x10000000, -161061276},
    {0x1999999b, -1}, {0x1999999c, 0}, {0x1999999d, 1}, {0x7fffffff, 1717986915}, {-2147483648LL, -2147483648LL},
};

void t26_power(const char* manu, const char* who, std::uint8_t dp, const char* key) {
    char what[200];
    const PreparedDefinition* d = resolve("TS0601", manu);
    if (!d) { std::snprintf(what, sizeof what, "t26_power: %s (%s) resolves", who, manu); check(false, what); return; }
    for (const T26PowerVec& v : kT26PowerVecs) {
        const DispatchResult r = t13_value(*d, dp, v.wire, test_ctx());
        std::snprintf(what, sizeof what, "t26_power: %s (%s) DP%u %lld (0x%llx) -> %s %lld", who, manu, dp, static_cast<long long>(v.wire),
                      static_cast<unsigned long long>(v.wire) & 0xffffffffULL, key, static_cast<long long>(v.want));
        check(i_of(r, key, v.want), what);
    }
    char dpkey[16]; std::snprintf(dpkey, sizeof dpkey, "dp_%u", dp);
    check(!has(t13_value(*d, dp, 500, test_ctx()), dpkey), "t26_power: the datapoint does not surface as dp_N");
    // z2m's valueConverter.power has no `to`: a state key, never written.
    std::snprintf(what, sizeof what, "t26_power: %s (%s) %s is read only (a write is refused)", who, manu, key);
    check(!encode(*d, key, ival(5), test_ctx()).ok, what);
    const Expose* ex = find_expose(*d, key);
    std::snprintf(what, sizeof what, "t26_power: %s (%s) exposes %s (State)", who, manu, key);
    check(ex && ex->access == Access::State, what);
}

// A power key z2m reads with valueConverter.raw stays unsigned: the offset form is a plain 429496720.
void t26_power_unsigned(const char* manu, const char* who, std::uint8_t dp, const char* key) {
    char what[200];
    const PreparedDefinition* d = resolve("TS0601", manu);
    if (!d) { std::snprintf(what, sizeof what, "t26_power_unsigned: %s (%s) resolves", who, manu); check(false, what); return; }
    const DispatchResult r = t13_value(*d, dp, 0x19999990, test_ctx());
    std::snprintf(what, sizeof what, "t26_power_unsigned: %s (%s) DP%u 0x19999990 -> %s 429496720 (z2m raw, not signed)", who, manu, dp, key);
    check(i_of(r, key, 429496720), what);
}

void t26_power_signed() {
    t26_power("_TZE200_nslr42tt", "TS0601_3_phase_clamp_meter", 9, "power");
    for (const char* m : {"_TZE200_x8fp01wi", "_TZE204_x8fp01wi"}) t26_power(m, "TS0601_3_phase_clamp_meter_relay", 9, "power");
    for (const char* m : {"_TZE284_a14rjslz", "_TZE284_73llxjvf"}) {
        t26_power(m, "ATMS10013Z3", 29, "power");
        t26_power(m, "ATMS10013Z3", 30, "power_reactive");
    }
    // Not signed in z2m (valueConverter.raw): TS0601_din_1 DP103 / DP110, SDM01 DP111 and the V2-only DP29 (sdm01V2Only(raw)), the clamp meter's
    // current, ATMS10013Z3 power factor.
    t26_power_unsigned("_TZE200_bkkmqmyo", "TS0601_din_1", 103, "power");
    t26_power_unsigned("_TZE200_bkkmqmyo", "TS0601_din_1", 110, "power_reactive");
    t26_power_unsigned("_TZE204_ugekduaj", "SDM01", 111, "power");
    t26_power_unsigned("_TZE204_ugekduaj", "SDM01", 29, "power");
    t26_power_unsigned("_TZE284_a14rjslz", "ATMS10013Z3", 50, "power_factor");
    // The helper by itself: the divisor is ZHAC's own (z2m has none), 1 gives an Int.
    {
        const tuya::TuyaDpMapEntry e = tuya::dp::power_signed(9, "p", 10);
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        Value raw = ival(500);
        check(e.expand && e.expand(e, raw, test_ctx(), out) && out.find("p") && out.find("p")->type == ValueType::Float && approx(out.find("p")->f, 50.0),
              "t26_power_signed: dp::power_signed with a divisor of 10 publishes 500 as 50.0");
        const tuya::TuyaDpMapEntry e1 = tuya::dp::power_signed(9, "p");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o1{};
        check(e1.expand && e1.expand(e1, ival(0x19999990), test_ctx(), o1) && o1.find("p") && o1.find("p")->type == ValueType::Int && o1.find("p")->i == -12,
              "t26_power_signed: dp::power_signed with no divisor publishes 0x19999990 as the Int -12");
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> o2{};
        check(!e1.expand(e1, uval(5), test_ctx(), o2) && o2.find("p") == nullptr, "t26_power_signed: a wire type that is not a number abstains");
    }
}

// ── breaker faults ──
// z2m circuitBreakerFaultList (lib/tuya.ts:315-333), written out from the source: the word of bit N.
constexpr const char* kT26Z2mFaults[] = {
    "short_circuit", "surge", "overload", "leakage_current", "temperature", "fire", "high_power", "self_test", "over_current",
    "unbalance", "over_voltage", "under_voltage", "miss_phase", "outage", "magnetism", "credit", "no_balance",
};
constexpr const char* kT26AllFaults =
    "short_circuit,surge,overload,leakage_current,temperature,fire,high_power,self_test,over_current,unbalance,over_voltage,under_voltage,"
    "miss_phase,outage,magnetism,credit,no_balance";
// The bitmap and what circuitBreakerFaults answers for it (task-26-z2m-vectors.txt), joined by ",".
struct T26FaultVec { std::uint32_t bits; const char* want; };
constexpr T26FaultVec kT26FaultVecs[] = {
    {(1u << 2) | (1u << 14), "overload,magnetism"}, {0, ""}, {1u << 0, "short_circuit"}, {1u << 14, "magnetism"}, {0x1ffff, kT26AllFaults},
    {1u << 16, "no_balance"}, {1u << 17, ""}, {(1u << 17) | (1u << 3), "leakage_current"}, {0x3ffff, kT26AllFaults},
};

void t26_faults_of(const PreparedDefinition* d, const char* who) {
    char what[240];
    if (!d) { std::snprintf(what, sizeof what, "t26_faults: %s resolves", who); check(false, what); return; }
    for (const T26FaultVec& v : kT26FaultVecs) {
        const DispatchResult r = tuya_report(*d, 9, 0x05, t13_be4(v.bits), test_ctx());
        std::snprintf(what, sizeof what, "t26_faults: %s DP9 bitmap 0x%x -> faults \"%s\"", who, v.bits, v.want);
        check(s_is(r, "faults", v.want), what);
    }
    // A number datapoint (type 2) and shorter bitmaps carry the same bits (z2m getDataValue reads both as a number).
    std::snprintf(what, sizeof what, "t26_faults: %s DP9 as a value datapoint 0x4004 -> overload,magnetism", who);
    check(s_is(tuya_report(*d, 9, 0x02, t13_be4(0x4004), test_ctx()), "faults", "overload,magnetism"), what);
    std::snprintf(what, sizeof what, "t26_faults: %s DP9 as a 2-byte bitmap 0x4004 -> overload,magnetism", who);
    check(s_is(tuya_report(*d, 9, 0x05, {0x40, 0x04}, test_ctx()), "faults", "overload,magnetism"), what);
    std::snprintf(what, sizeof what, "t26_faults: %s DP9 as a 1-byte bitmap 0x04 -> overload", who);
    check(s_is(tuya_report(*d, 9, 0x05, {0x04}, test_ctx()), "faults", "overload"), what);
    std::snprintf(what, sizeof what, "t26_faults: %s DP9 does not surface as dp_9 / fault_code", who);
    const DispatchResult r = tuya_report(*d, 9, 0x05, t13_be4(0x4004), test_ctx());
    check(!has(r, "dp_9") && !has(r, "fault_code") && !has(r, "negative_power"), what);
    const Expose* ex = find_expose(*d, "faults");
    std::snprintf(what, sizeof what, "t26_faults: %s exposes faults (String, State, Diagnostic)", who);
    check(ex && ex->type == ExposeType::String && ex->access == Access::State && ex->category == ExposeCategory::Diagnostic, what);
    // z2m `faults` is not writable.
    std::snprintf(what, sizeof what, "t26_faults: %s faults is read only", who);
    check(!encode(*d, "faults", ival(1), test_ctx()).ok, what);
}

void t26_faults() {
    // The list itself.
    check(tuya::kTuyaCircuitBreakerFaultTable.count == sizeof(kT26Z2mFaults) / sizeof(kT26Z2mFaults[0]) && sizeof(kT26Z2mFaults) / sizeof(kT26Z2mFaults[0]) == 17,
          "t26_faults: kTuyaCircuitBreakerFaultTable has z2m's 17 words");
    for (std::size_t i = 0; i < sizeof(kT26Z2mFaults) / sizeof(kT26Z2mFaults[0]) && i < tuya::kTuyaCircuitBreakerFaultTable.count; ++i) {
        char what[120]; std::snprintf(what, sizeof what, "t26_faults: bit %zu is %s", i, kT26Z2mFaults[i]);
        check(tuya::kTuyaCircuitBreakerFaults[i] && std::strcmp(tuya::kTuyaCircuitBreakerFaults[i], kT26Z2mFaults[i]) == 0, what);
    }
    // TS0601_din_1 (3), RMDZB-1PNL63, STB3L-125-ZJ (3), ZXB3-125 (applicationVersion 74), TS0601_din_4 (3), SMKG-2KNL-SD.
    for (const char* m : {"_TZE200_bkkmqmyo", "_TZE200_eaac7dkw", "_TZE204_bkkmqmyo"}) {
        char who[80]; std::snprintf(who, sizeof who, "TS0601_din_1 (%s)", m); t26_faults_of(resolve("TS0601", m), who);
    }
    t26_faults_of(resolve("TS0601", "_TZE204_m64smti7"), "RMDZB-1PNL63 (_TZE204_m64smti7)");
    for (const char* m : {"_TZE200_wbhaespm", "_TZE204_wbhaespm", "_TZE284_wbhaespm"}) {
        char who[80]; std::snprintf(who, sizeof who, "STB3L-125-ZJ (%s)", m); t26_faults_of(resolve("TS0601", m), who);
    }
    t26_faults_of(t25_find("_TZE204_wbhaespm", 74), "ZXB3-125 (_TZE204_wbhaespm, version 74)");
    for (const char* m : {"_TZE204_fhvdgeuh", "_TZE200_abatw3kj", "_TZE204_4bjixefp"}) {
        char who[80]; std::snprintf(who, sizeof who, "TS0601_din_4 (%s)", m); t26_faults_of(resolve("TS0601", m), who);
    }
    t26_faults_of(resolve("TS0601", "_TZE284_5m4nchbm"), "SMKG-2KNL-SD (_TZE284_5m4nchbm)");

    // DS-1450WN (tuya.ts:28381-28463) has no circuitBreakerFaults row (its DP9 is countdown_plug_1): no `faults` on it.
    for (const char* m : {"_TZE204_mvtclclq", "_TZE284_mvtclclq"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        check(d && !find_expose(*d, "faults") && !has(tuya_report(*d, 9, 0x05, t13_be4(0x4004), test_ctx()), "faults"),
              "t26_faults: DS-1450WN has no faults (its z2m definition has no circuitBreakerFaults row)");
    }
    // The meters whose z2m converter is circuitBreakerFaults1 keep `negative_power` at bit 14 (SPM02, SPM01V2.5 here; the Nous D4Z / D4Z-M tables
    // are pinned by their own tests), Nous D1Z keeps `magnetism` (nous.ts:531 circuitBreakerFaults).
    for (const char* m : {"_TZE204_ves1ycwx", "_TZE204_iwn0gpzz", "_TZE200_bcusnqt8"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        check(d && s_is(tuya_report(*d, 9, 0x05, t13_be4(0x4004), test_ctx()), "faults", "overload,negative_power"),
              "t26_faults: SPM01 / SPM02 / SPM01V2.5 still publish negative_power at bit 14 (z2m circuitBreakerFaults1)");
    }
    {
        const PreparedDefinition* d = resolve("TS0601", "_TZE204_vfnf7zhq");
        check(d && s_is(tuya_report(*d, 9, 0x05, t13_be4(0x4004), test_ctx()), "faults", "overload,magnetism"),
              "t26_faults: Nous D1Z still publishes magnetism at bit 14 (z2m circuitBreakerFaults)");
    }
}

void t26_power_faults() {
    t26_power_signed();
    t26_faults();
}

// ── SDM01 V1 / V2 ──
RuntimeContext& t26_ctx(RuntimeStore<1>& st) {
    RuntimeContext& c = test_ctx();
    c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
    return c;
}
// The twelve datapoints that change meaning (sdm01Variant) at the probe value 1234: (dp, V1 key, V1 value, V2 key, V2 value), from z2m.
struct T26Variant { std::uint8_t dp; const char* v1; double v1v; const char* v2; double v2v; };
constexpr T26Variant kT26Variants[] = {
    {103, "current_a", 1.234, "voltage_a", 123.4},        {104, "power_a", 1234, "current_a", 1.234},
    {105, "voltage_b", 123.4, "power_a", 1234},           {108, "voltage_c", 123.4, "power_factor_a", 1234},
    {109, "current_c", 1.234, "energy_a", 12.34},         {110, "power_c", 1234, "energy_produced_a", 12.34},
    {112, "energy_a", 12.34, "voltage_b", 123.4},         {113, "energy_produced_a", 12.34, "current_b", 1.234},
    {114, "energy_b", 12.34, "power_b", 1234},            {117, "energy_produced_c", 12.34, "power_factor_b", 1234},
    {118, "power_factor_a", 1234, "energy_b", 12.34},     {119, "power_factor_b", 1234, "energy_produced_b", 12.34},
};
// The datapoints that mean the same on both generations, and the ten that only a V2 sends (sdm01V2Only: they set the flag).
struct T26Key { std::uint8_t dp; const char* key; double v; };
constexpr T26Key kT26Plain[] = {
    {102, "voltage_a", 123.4}, {106, "current_b", 1.234}, {107, "power_b", 1234}, {111, "power", 1234}, {115, "energy_produced_b", 12.34},
    {116, "energy_c", 12.34}, {120, "power_factor_c", 1234}, {101, "ac_frequency", 12.34},
};
constexpr T26Key kT26V2Only[] = {
    {23, "produced_energy", 12.34}, {29, "power", 1234}, {32, "ac_frequency", 12.34}, {50, "power_factor", 1234}, {121, "voltage_c", 123.4},
    {122, "current_c", 1.234}, {123, "power_c", 1234}, {126, "power_factor_c", 1234}, {127, "energy_c", 12.34}, {128, "energy_produced_c", 12.34},
};
constexpr std::int64_t kT26Probe = 1234;

// z2m's fz.datapoints drops a frame whose transaction number the device sent in the last 10 s (hasAlreadyProcessedMessage; the hub does the same
// when it has a device store), so every frame here carries the next number.
std::uint8_t g_t26_tsn = 0;

// One report of several datapoints, in this order (z2m runs the converters in the order of the message).
DispatchResult t26_report_many(const PreparedDefinition& d, std::initializer_list<std::pair<std::uint8_t, std::int64_t>> dps, RuntimeContext& ctx) {
    std::vector<Bytes> data; data.reserve(dps.size());
    std::vector<TuyaDpRecord> recs; recs.reserve(dps.size());
    for (const auto& p : dps) {
        data.push_back(t13_be4(p.second));
        recs.push_back(TuyaDpRecord{p.first, 0x02, std::span<const std::uint8_t>(data.back().data(), data.back().size())});
    }
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1; msg.transaction_sequence = ++g_t26_tsn;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs.data(), recs.size()), d, raw, ctx);
}
DispatchResult t26_dp(const PreparedDefinition& d, std::uint8_t dp, std::int64_t n, RuntimeContext& ctx) { return t26_report_many(d, {{dp, n}}, ctx); }

void t26_sdm01(const char* manu) {
    char what[240];
    const PreparedDefinition* d = resolve("TS0601", manu);
    if (!d) { std::snprintf(what, sizeof what, "t26_sdm01: %s resolves", manu); check(false, what); return; }

    // A V1 unit (or a V2 unit before its first V2-only datapoint): the V1 key for every datapoint, and the V2 key of it not at all.
    {
        RuntimeStore<1> st{};
        for (const T26Variant& v : kT26Variants) {
            const DispatchResult r = t26_dp(*d, v.dp, kT26Probe, t26_ctx(st));
            std::snprintf(what, sizeof what, "t26_sdm01: %s V1 (no V2-only datapoint yet) DP%u %lld -> %s %.3f and not %s", manu, v.dp, static_cast<long long>(kT26Probe), v.v1, v.v1v, v.v2);
            check(approx(f_of(r, v.v1), v.v1v) && !has(r, v.v2), what);
        }
        for (const T26Key& k : kT26Plain) {
            const DispatchResult r = t26_dp(*d, k.dp, kT26Probe, t26_ctx(st));
            std::snprintf(what, sizeof what, "t26_sdm01: %s DP%u -> %s %.3f (the same on V1 and V2)", manu, k.dp, k.key, k.v);
            check(approx(f_of(r, k.key), k.v), what);
        }
        check(st.devices[0].scratch[tuya::kSdm01V2Slot] == 0, "t26_sdm01: the V1 and plain datapoints leave the V2 flag off");
    }
    // Each V2-only datapoint switches the unit to V2 (a fresh unit each time): its own key, then the twelve under their V2 keys.
    for (const T26Key& first : kT26V2Only) {
        RuntimeStore<1> st{};
        const DispatchResult r0 = t26_dp(*d, first.dp, kT26Probe, t26_ctx(st));
        std::snprintf(what, sizeof what, "t26_sdm01: %s V2-only DP%u -> %s %.3f", manu, first.dp, first.key, first.v);
        check(approx(f_of(r0, first.key), first.v), what);
        for (const T26Variant& v : kT26Variants) {
            const DispatchResult r = t26_dp(*d, v.dp, kT26Probe, t26_ctx(st));
            std::snprintf(what, sizeof what, "t26_sdm01: %s after V2-only DP%u: DP%u -> %s %.3f and not %s", manu, first.dp, v.dp, v.v2, v.v2v, v.v1);
            check(approx(f_of(r, v.v2), v.v2v) && !has(r, v.v1), what);
        }
        for (const T26Key& k : kT26Plain) {
            const DispatchResult r = t26_dp(*d, k.dp, kT26Probe, t26_ctx(st));
            std::snprintf(what, sizeof what, "t26_sdm01: %s after V2-only DP%u: DP%u still -> %s %.3f", manu, first.dp, k.dp, k.key, k.v);
            check(approx(f_of(r, k.key), k.v), what);
        }
    }
    // z2m's own sequence (task-26-z2m-vectors.txt): V1 reads, the first V2-only datapoint, then V2 reads; the flag stays.
    {
        RuntimeStore<1> st{};
        check(approx(f_of(t26_dp(*d, 103, 1500, t26_ctx(st)), "current_a"), 1.5), "t26_sdm01: sequence DP103 1500 -> current_a 1.5");
        check(approx(f_of(t26_dp(*d, 23, 1234, t26_ctx(st)), "produced_energy"), 12.34), "t26_sdm01: sequence DP23 1234 -> produced_energy 12.34");
        check(approx(f_of(t26_dp(*d, 103, 2300, t26_ctx(st)), "voltage_a"), 230.0), "t26_sdm01: sequence DP103 2300 -> voltage_a 230");
        check(approx(f_of(t26_dp(*d, 104, 1500, t26_ctx(st)), "current_a"), 1.5), "t26_sdm01: sequence DP104 1500 -> current_a 1.5");
        check(approx(f_of(t26_dp(*d, 29, 900, t26_ctx(st)), "power"), 900), "t26_sdm01: sequence DP29 900 -> power 900");
        const DispatchResult r = t26_dp(*d, 103, 2301, t26_ctx(st));
        check(approx(f_of(r, "voltage_a"), 230.1) && !has(r, "current_a"), "t26_sdm01: sequence DP103 2301 -> voltage_a 230.1");
    }
    // One report: the datapoints are read in order, so a V2-only datapoint switches the ones after it (z2m runs the converters in message order).
    {
        RuntimeStore<1> st{};
        const DispatchResult r = t26_report_many(*d, {{103, 1500}, {23, 1234}, {104, 1500}}, t26_ctx(st));
        check(approx(f_of(r, "current_a"), 1.5) && approx(f_of(r, "produced_energy"), 12.34) && !has(r, "voltage_a") && !has(r, "power_a"),
              "t26_sdm01: one report [DP103, DP23, DP104]: DP103 is V1 current_a, DP104 (after DP23) is V2 current_a, no power_a / voltage_a");
        const DispatchResult r2 = t26_report_many(*d, {{103, 2300}, {104, 1500}}, t26_ctx(st));
        check(approx(f_of(r2, "voltage_a"), 230.0) && approx(f_of(r2, "current_a"), 1.5) && !has(r2, "power_a"), "t26_sdm01: the next report starts as V2");
    }
    // The flag is per device: another slot is still V1; a host with no store never leaves V1.
    {
        RuntimeStore<1> a{}, b{};
        t26_dp(*d, 23, kT26Probe, t26_ctx(a));
        check(approx(f_of(t26_dp(*d, 103, kT26Probe, t26_ctx(b)), "current_a"), 1.234), "t26_sdm01: a second device is still V1");
        RuntimeContext& nostore = test_ctx();
        t26_dp(*d, 23, kT26Probe, nostore);
        const DispatchResult r = t26_dp(*d, 103, kT26Probe, test_ctx());
        check(approx(f_of(r, "current_a"), 1.234) && !has(r, "voltage_a"), "t26_sdm01: with no device store every datapoint reads as V1");
        // A slot the host hands to another device (RuntimeStore::reset) starts V1 again.
        a.reset(0);
        check(approx(f_of(t26_dp(*d, 103, kT26Probe, t26_ctx(a)), "current_a"), 1.234), "t26_sdm01: a reset slot is V1 again");
    }
    // No datapoint surfaces under dp_N, and none of the rows takes a write.
    {
        RuntimeStore<1> st{};
        bool leaked = false, writable = false;
        for (const T26Variant& v : kT26Variants) {
            char key[16]; std::snprintf(key, sizeof key, "dp_%u", v.dp);
            leaked |= has(t26_dp(*d, v.dp, kT26Probe, t26_ctx(st)), key);
            writable |= encode(*d, v.v1, ival(5), test_ctx()).ok;
        }
        for (const T26Key& k : kT26V2Only) {
            char key[16]; std::snprintf(key, sizeof key, "dp_%u", k.dp);
            leaked |= has(t26_dp(*d, k.dp, kT26Probe, t26_ctx(st)), key);
        }
        check(!leaked, "t26_sdm01: no datapoint of the table surfaces as dp_N");
        check(!writable, "t26_sdm01: the V1 / V2 keys are read only");
    }
    // The earlier Task 22 write still works (the DP18 template).
    check(encode(*d, "data_report_duration", uval(60), test_ctx()).ok, "t26_sdm01: data_report_duration is still writable");
}

void t26_sdm01_v1_v2() {
    for (const char* m : {"_TZE204_ugekduaj", "_TZE200_ugekduaj"}) t26_sdm01(m);
}

// ── Task 27: tuyaOnOff settings of the TS011F-type plugs ────────────
// What the shadow answers for `state` (zhc_state_text: a Bool is "1" / "0", a word is the word); nullptr = nothing kept.
const char* g_t27_state = nullptr;
bool t27_state_text(std::uint16_t, const char* key, char* out, std::size_t cap) {
    if (!g_t27_state || std::strcmp(key, "state") != 0) return false;
    std::snprintf(out, cap, "%s", g_t27_state);
    return true;
}
// A context for one decode: with the hub's hook (the kept `state` text) or, with `hook` false, without any.
RuntimeContext& t27_ctx(const char* state, bool hook = true) {
    RuntimeContext& c = test_ctx();
    g_t27_state = state;
    c.state_text = hook ? &t27_state_text : nullptr;
    return c;
}
std::uint8_t g_t27_tsn = 0x30;
// One attribute report (command 0x0A) / read response (command 0x01, status 0) record.
DispatchResult t27_rep(const PreparedDefinition& d, std::uint16_t cluster, std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> v,
                       RuntimeContext& ctx, bool read_response = false) {
    Bytes f = {0x18, ++g_t27_tsn, std::uint8_t(read_response ? 0x01 : 0x0A), std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8)};
    if (read_response) f.push_back(0x00);
    f.push_back(type);
    f.insert(f.end(), v.begin(), v.end());
    return zcl(d, cluster, f, ctx);
}
// A write of one attribute as the hub sends it (header 10 00 02, attribute little endian, type, value).
Bytes t27_wr(std::uint16_t attr, std::uint8_t type, std::uint8_t v) { return {0x10, 0x00, 0x02, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type, v}; }
Bytes t27_countdown_frame(std::uint16_t s) {   // onWithTimedOff {ctrlbits 0, ontime, offwaittime}
    return {0x11, 0x00, 0x42, 0x00, std::uint8_t(s & 0xFF), std::uint8_t(s >> 8), std::uint8_t(s & 0xFF), std::uint8_t(s >> 8)};
}

bool t27_enum(const PreparedDefinition& d, const char* key, std::initializer_list<const char*> vals, ExposeCategory cat, bool with_cat = true) {
    const Expose* e = find_expose(d, key);
    if (!e || e->type != ExposeType::Enum || e->access != Access::StateSet || e->enum_count != vals.size()) return false;
    if (with_cat && e->category != cat) return false;
    std::size_t i = 0;
    for (const char* v : vals)
        if (std::strcmp(e->enum_values[i++], v) != 0) return false;
    return true;
}

// Which settings of the bundle a definition has (z2m exposes list, oracle).
struct T27Has {
    bool countdown, child_lock, button, indicator_on;   // indicator_on: the `on` word of indicator_mode is in the expose (TS0121: not)
    bool config_category;                                // z2m .withCategory("config") on the enums (tuyaExposes); TS0121 uses plain e.enum
};
constexpr T27Has kT27Plug1{true, true, true, true, true};
constexpr T27Has kT27Plug3{true, true, false, true, true};
constexpr T27Has kT27Th{true, true, false, true, true};
constexpr T27Has kT27Ts0121{false, false, false, false, false};

void t27_settings(const PreparedDefinition* d, const char* who, const T27Has& h, bool power_on_behavior_alias = false) {
    char w[220];
    auto ck = [&](bool ok, const char* what) { std::snprintf(w, sizeof w, "t27_plugs: %s %s", who, what); check(ok, w); };
    if (!d) { ck(false, "resolves"); return; }
    const ExposeCategory cfg = ExposeCategory::Config;

    // Exposes (oracle: tuyaOnOff order state, countdown, power_outage_memory, switch_type_button, indicator_mode, power, current, voltage, energy, child_lock).
    const Expose* st = find_expose(*d, "state");
    ck(st && st->type == ExposeType::Binary && st->access == Access::StateSet, "exposes state (binary, set)");
    ck(t27_enum(*d, "power_outage_memory", {"on", "off", "restore"}, cfg, h.config_category), "power_outage_memory is an enum {on, off, restore}");
    if (h.indicator_on) ck(t27_enum(*d, "indicator_mode", {"off", "off/on", "on/off", "on"}, cfg, h.config_category), "indicator_mode is an enum {off, off/on, on/off, on}");
    else ck(t27_enum(*d, "indicator_mode", {"off", "off/on", "on/off"}, cfg, h.config_category), "indicator_mode is an enum {off, off/on, on/off}");
    ck(!find_expose(*d, "power_on_behavior"), "no power_on_behavior expose (z2m has power_outage_memory instead)");
    const Expose* cd = find_expose(*d, "countdown");
    if (h.countdown)
        ck(cd && cd->type == ExposeType::Numeric && cd->access == Access::StateSet && cd->value_min == 0 && cd->value_max == 43200 && cd->value_step == 1 &&
               cd->unit && std::strcmp(cd->unit, "s") == 0, "countdown is a number 0..43200 s step 1");
    else ck(!cd, "no countdown");
    const Expose* cl = find_expose(*d, "child_lock");
    if (h.child_lock) ck(cl && cl->type == ExposeType::Binary && cl->access == Access::StateSet, "child_lock is a binary (set)");
    else ck(!cl, "no child_lock");
    if (h.button) ck(t27_enum(*d, "switch_type_button", {"release", "press"}, cfg), "switch_type_button is an enum {release, press}");
    else ck(!find_expose(*d, "switch_type_button"), "no switch_type_button");
    for (const char* k : {"power", "current", "voltage", "energy"}) ck(find_expose(*d, k), "still exposes the meter keys");

    // Decode: genOnOff 0x8002 -> power_outage_memory (never power_on_behavior), 0x8001 -> indicator_mode, 0x8000 -> child_lock, 0x4001 / 0x4002 -> countdown,
    // manuSpecificTuya3 0xD030 -> switch_type_button. z2m's own results are in task-27-z2m-vectors.txt.
    RuntimeContext& c0 = test_ctx();
    const char* pom[] = {"off", "on", "restore"};
    for (std::uint8_t raw = 0; raw < 3; ++raw) {
        const DispatchResult r = t27_rep(*d, 0x0006, 0x8002, 0x30, {raw}, c0);
        ck(s_is(r, "power_outage_memory", pom[raw]) && !has(r, "power_on_behavior"), "0x8002 decodes as power_outage_memory");
    }
    ck(!has(t27_rep(*d, 0x0006, 0x8002, 0x30, {3}, c0), "power_outage_memory"), "0x8002 = 3 decodes to nothing");
    const char* ind[] = {"off", "off/on", "on/off", "on"};
    for (std::uint8_t raw = 0; raw < 4; ++raw) ck(s_is(t27_rep(*d, 0x0006, 0x8001, 0x30, {raw}, c0), "indicator_mode", ind[raw]), "0x8001 decodes as indicator_mode");
    ck(!has(t27_rep(*d, 0x0006, 0x8001, 0x30, {4}, c0), "indicator_mode"), "0x8001 = 4 decodes to nothing");
    if (h.child_lock) {
        ck(b_is(t27_rep(*d, 0x0006, 0x8000, 0x10, {1}, c0), "child_lock", true), "0x8000 = 1 -> child_lock true (LOCK)");
        ck(b_is(t27_rep(*d, 0x0006, 0x8000, 0x10, {0}, c0), "child_lock", false), "0x8000 = 0 -> child_lock false (UNLOCK)");
    } else ck(!has(t27_rep(*d, 0x0006, 0x8000, 0x10, {1}, c0), "child_lock"), "0x8000 is not decoded");
    if (h.countdown) {
        ck(i_of(t27_rep(*d, 0x0006, 0x4001, 0x21, {0x78, 0x00}, c0), "countdown", 120), "onTime 120 -> countdown 120");
        ck(i_of(t27_rep(*d, 0x0006, 0x4001, 0x21, {0x00, 0x00}, c0), "countdown", 0), "onTime 0 -> countdown 0");
        ck(i_of(t27_rep(*d, 0x0006, 0x4002, 0x21, {0x3C, 0x00}, c0), "countdown", 60), "offWaitTime 60 -> countdown 60");
        const Bytes both = {0x18, ++g_t27_tsn, 0x0A, 0x01, 0x40, 0x21, 0x78, 0x00, 0x02, 0x40, 0x21, 0x3C, 0x00};
        ck(i_of(zcl(*d, 0x0006, both, c0), "countdown", 60), "onTime 120 + offWaitTime 60 in one report -> countdown 60 (the later fz wins, as z2m)");
    } else ck(!has(t27_rep(*d, 0x0006, 0x4001, 0x21, {0x78, 0x00}, c0), "countdown"), "onTime is not decoded");
    if (h.button) {
        ck(s_is(t27_rep(*d, 0xE001, 0xD030, 0x30, {0}, c0), "switch_type_button", "release"), "0xD030 = 0 -> release");
        ck(s_is(t27_rep(*d, 0xE001, 0xD030, 0x30, {1}, c0), "switch_type_button", "press"), "0xD030 = 1 -> press");
        ck(!has(t27_rep(*d, 0xE001, 0xD030, 0x30, {2}, c0), "switch_type_button"), "0xD030 = 2 decodes to nothing");
    } else ck(!has(t27_rep(*d, 0xE001, 0xD030, 0x30, {1}, c0), "switch_type_button"), "0xD030 is not decoded");

    // Write: z2m tuyaTz (power_on_behavior_1 / backlight_indicator_mode_1 / child_lock / switch_type_button / on_off_countdown).
    auto wrote = [&](const char* key, const Value& v, std::uint16_t cluster, const Bytes& want, const char* what) {
        const Enc e = encode(*d, key, v, test_ctx());
        ck(e.ok && e.cluster == cluster && e.frame == want, what);
    };
    auto refused = [&](const char* key, const Value& v, const char* what) { ck(!encode(*d, key, v, test_ctx()).ok, what); };
    wrote("power_outage_memory", str("on"), 0x0006, t27_wr(0x8002, 0x30, 1), "write power_outage_memory on -> 0x8002 = 1");
    wrote("power_outage_memory", str("off"), 0x0006, t27_wr(0x8002, 0x30, 0), "write power_outage_memory off -> 0x8002 = 0");
    wrote("power_outage_memory", str("restore"), 0x0006, t27_wr(0x8002, 0x30, 2), "write power_outage_memory restore -> 0x8002 = 2");
    refused("power_outage_memory", str("previous"), "power_outage_memory previous is refused");
    if (power_on_behavior_alias) {   // z2m's power_on_behavior_1 also answers the key power_on_behavior (off 0 / on 1 / previous 2)
        wrote("power_on_behavior", str("off"), 0x0006, t27_wr(0x8002, 0x30, 0), "write power_on_behavior off (z2m converter key) -> 0x8002 = 0");
        wrote("power_on_behavior", str("previous"), 0x0006, t27_wr(0x8002, 0x30, 2), "write power_on_behavior previous (z2m converter key) -> 0x8002 = 2");
        refused("power_on_behavior", str("restore"), "power_on_behavior restore is refused");
    }
    for (std::uint8_t raw = 0; raw < 4; ++raw) wrote("indicator_mode", str(ind[raw]), 0x0006, t27_wr(0x8001, 0x30, raw), "write indicator_mode -> 0x8001");
    refused("indicator_mode", str("toggle"), "indicator_mode toggle is refused");
    if (h.child_lock) {
        wrote("child_lock", str("LOCK"), 0x0006, t27_wr(0x8000, 0x10, 1), "write child_lock LOCK -> 0x8000 = true");
        wrote("child_lock", str("UNLOCK"), 0x0006, t27_wr(0x8000, 0x10, 0), "write child_lock UNLOCK -> 0x8000 = false");
        wrote("child_lock", str("lock"), 0x0006, t27_wr(0x8000, 0x10, 1), "write child_lock lock -> 0x8000 = true");
        wrote("child_lock", str("unlock"), 0x0006, t27_wr(0x8000, 0x10, 0), "write child_lock unlock -> 0x8000 = false");
        refused("child_lock", str("ON"), "child_lock ON is refused (z2m: not lock / unlock)");
    } else refused("child_lock", str("LOCK"), "no child_lock writer");
    if (h.button) {
        wrote("switch_type_button", str("release"), 0xE001, t27_wr(0xD030, 0x30, 0), "write switch_type_button release -> manuSpecificTuya3 0xD030 = 0");
        wrote("switch_type_button", str("press"), 0xE001, t27_wr(0xD030, 0x30, 1), "write switch_type_button press -> manuSpecificTuya3 0xD030 = 1");
        refused("switch_type_button", str("toggle"), "switch_type_button toggle is refused");
    } else refused("switch_type_button", str("press"), "no switch_type_button writer");
    if (h.countdown) {
        wrote("countdown", uval(0), 0x0006, t27_countdown_frame(0), "write countdown 0 -> onWithTimedOff 0 / 0");
        wrote("countdown", uval(120), 0x0006, t27_countdown_frame(120), "write countdown 120 -> onWithTimedOff 120 / 120");
        wrote("countdown", uval(43200), 0x0006, t27_countdown_frame(43200), "write countdown 43200 -> onWithTimedOff 43200 / 43200");
        refused("countdown", uval(43201), "countdown 43201 is refused");
        refused("countdown", ival(-1), "countdown -1 is refused");
        refused("countdown", real(1.5f), "countdown 1.5 is refused (z2m: integer)");
    } else refused("countdown", uval(120), "no countdown writer");
    wrote("state", str("ON"), 0x0006, {0x11, 0x00, 0x01}, "state ON still sends on");
    wrote("state", str("OFF"), 0x0006, {0x11, 0x00, 0x00}, "state OFF still sends off");
}

// The `power` rule of tuya.fz.TS011F_electrical_measurement (lib/tuya.ts:4131-4134): state OFF -> every haElectricalMeasurement frame also publishes
// power 0; current and voltage stay as reported. With `rule` false (fz.electrical_measurement: TS0121, plug_3) nothing changes.
void t27_meter(const PreparedDefinition* d, const char* who, bool rule) {
    char w[220];
    auto ck = [&](bool ok, const char* what) { std::snprintf(w, sizeof w, "t27_meter: %s %s", who, what); check(ok, w); };
    if (!d) { ck(false, "resolves"); return; }
    // rmsVoltage 232 V, rmsCurrent 111 (acCurrentDivisor 1000 -> 0.111 A; the shared meter decoder rounds to two decimals as z2m's publisher does: 0.11), activePower 18 W.
    const Bytes all3 = {0x18, 0x42, 0x0A, 0x05, 0x05, 0x21, 0xE8, 0x00, 0x08, 0x05, 0x21, 0x6F, 0x00, 0x0B, 0x05, 0x29, 0x12, 0x00};
    for (const char* off : {"0", "OFF"}) {
        RuntimeContext& c = t27_ctx(off);
        const DispatchResult r = zcl(*d, 0x0B04, all3, c);
        if (rule) ck(f_of(r, "power") == 0 && approx(f_of(r, "current"), 0.111, 0.0015) && f_of(r, "voltage") == 232, "state OFF: power 0, current 0.111 and voltage 232 as reported");
        else ck(f_of(r, "power") == 18 && approx(f_of(r, "current"), 0.111, 0.0015) && f_of(r, "voltage") == 232, "state OFF: the meter reads as reported");
        const DispatchResult p = t27_rep(*d, 0x0B04, 0x050B, 0x29, {0x12, 0x00}, t27_ctx(off));
        ck(f_of(p, "power") == (rule ? 0 : 18), "state OFF: activePower 18 alone");
        const DispatchResult v = t27_rep(*d, 0x0B04, 0x0505, 0x21, {0xE8, 0x00}, t27_ctx(off));
        ck(f_of(v, "voltage") == 232 && has(v, "power") == rule && (!rule || f_of(v, "power") == 0), "state OFF: a voltage-only frame adds power 0 (z2m)");
        const DispatchResult a = t27_rep(*d, 0x0B04, 0x0603, 0x21, {0xE8, 0x03}, t27_ctx(off));
        ck(has(a, "power") == rule && (!rule || f_of(a, "power") == 0), "state OFF: a frame with no reading still publishes power 0 (z2m)");
        const DispatchResult rr = t27_rep(*d, 0x0B04, 0x050B, 0x29, {0x12, 0x00}, t27_ctx(off), true);
        ck(f_of(rr, "power") == (rule ? 0 : 18), "state OFF: a read response (the poll) too");
    }
    for (const char* on : {"1", "ON"}) {
        const DispatchResult r = zcl(*d, 0x0B04, all3, t27_ctx(on));
        ck(f_of(r, "power") == 18 && approx(f_of(r, "current"), 0.111, 0.0015), "state ON: the meter reads as reported");
        const DispatchResult v = t27_rep(*d, 0x0B04, 0x0505, 0x21, {0xE8, 0x00}, t27_ctx(on));
        ck(!has(v, "power"), "state ON: a voltage-only frame has no power");
    }
    const DispatchResult none = zcl(*d, 0x0B04, all3, t27_ctx(nullptr));
    ck(f_of(none, "power") == 18, "state not kept: power as reported");
    const DispatchResult nohook = zcl(*d, 0x0B04, all3, t27_ctx(nullptr, false));
    ck(f_of(nohook, "power") == 18, "no state hook: power as reported");
    g_t27_state = nullptr;
}

void t27_plugs() {
    // TS011F_plug_1: zigbeeModel TS011F + its five fingerprints + the white labels; the generic fingerprints land on it too.
    for (const char* manu : {"_TZ3000_typdpbpg", "_TZ3008_tary5dvv", "_TZ3210_iooniers", "_TZ3000_okaz9tjs"}) {
        char who[64];
        std::snprintf(who, sizeof who, "TS011F/%s", manu);
        t27_settings(resolve("TS011F", manu), who, kT27Plug1, true);
    }
    t27_settings(resolve("TS011F", nullptr), "TS011F (no manufacturer)", kT27Plug1, true);
    // TS011F_plug_3 (fingerprints by manufacturer here: _TZ3000_2uollq9d, _TZ3000_cehuw1lw): countdown is new, switch_type_button is not z2m's.
    t27_settings(resolve("TS011F", "_TZ3000_2uollq9d"), "plug_3 _TZ3000_2uollq9d", kT27Plug3);
    t27_settings(resolve("TS011F", "_TZ3000_cehuw1lw"), "plug_3 _TZ3000_cehuw1lw", kT27Plug3);
    // TS011F_with_threshold already had the bundle; its two definitions (temperature or not).
    t27_settings(resolve("TS011F", "_TZ3000_cayepv1a"), "with_threshold _TZ3000_cayepv1a", kT27Th);
    t27_settings(resolve("TS011F", "_TZ3000_303avxxt"), "with_threshold _TZ3000_303avxxt", kT27Th);
    // TS0121_plug: power_outage_memory and indicator_mode (three words in the expose, all four decoded and written, as the z2m converters).
    t27_settings(resolve("TS0121", "_TZ3000_8nkb7mof"), "TS0121", kT27Ts0121);
    const PreparedDefinition* t121 = resolve("TS0121", "_TZ3000_8nkb7mof");
    if (t121) {
        // The oracle's order: state, power, current, voltage, energy, power_outage_memory, indicator_mode.
        check(t121->exposes_count == 7, "t27_plugs: TS0121 has exactly the seven exposes of z2m");
        // z2m's expose omits `on`, its converters do not.
        const DispatchResult r = t27_rep(*t121, 0x0006, 0x8001, 0x30, {3}, test_ctx());
        check(s_is(r, "indicator_mode", "on"), "t27_plugs: TS0121 0x8001 = 3 still decodes as on (z2m converter)");
    }
}

void t27_meter_rule() {
    // plug_1: the generic fingerprint, a z2m fingerprint, the Elivco LSPA9 def (polled every 60 s, see below); with_threshold: both defs.
    t27_meter(resolve("TS011F", "_TZ3000_typdpbpg"), "TS011F_plug_1 _TZ3000_typdpbpg", true);
    t27_meter(resolve("TS011F", "_TZ3008_tary5dvv"), "TS011F_plug_1 _TZ3008_tary5dvv", true);
    t27_meter(resolve("TS011F", nullptr), "TS011F_plug_1 (no manufacturer)", true);
    t27_meter(resolve("TS011F", "_TZ3000_okaz9tjs"), "TS011F_plug_1 _TZ3000_okaz9tjs", true);
    t27_meter(resolve("TS011F", "_TZ3000_cayepv1a"), "TS011F_with_threshold _TZ3000_cayepv1a", true);
    t27_meter(resolve("TS011F", "_TZ3000_303avxxt"), "TS011F_with_threshold _TZ3000_303avxxt", true);
    // fz.electrical_measurement (no rule): TS0121_plug, TS011F_plug_3.
    t27_meter(resolve("TS0121", "_TZ3000_8nkb7mof"), "TS0121_plug", false);
    t27_meter(resolve("TS011F", "_TZ3000_2uollq9d"), "TS011F_plug_3 _TZ3000_2uollq9d", false);
    t27_meter(resolve("TS011F", "_TZ3000_cehuw1lw"), "TS011F_plug_3 _TZ3000_cehuw1lw", false);
    // The Elivco LSPA9 keeps its poll (electrical + metering); the generic plug_1 has none.
    const PreparedDefinition* okaz = resolve("TS011F", "_TZ3000_okaz9tjs");
    const PreparedDefinition* gen = resolve("TS011F", "_TZ3000_typdpbpg");
    check(okaz && okaz->meter_poll == (kMeterPollElectrical | kMeterPollMetering), "t27_meter: _TZ3000_okaz9tjs is still polled (electrical + metering)");
    check(gen && gen->meter_poll == 0, "t27_meter: the generic TS011F plug has no poll");
}

// z2m tuyaBase (TS0121_plug, tuya.ts:13501) and configureMagicPacket (TS011F_plug_1, :13594); ZHAC sends the packet last (Task 11). kDefTS0121 and the generic kDefTS011F were
// left out of Task 11 for a per-definition check (task-11-report "Deferred"); both z2m definitions send it.
void t27_magic() {
    static const T11Pair kPairs[] = {
        {"TS0121", "_TZ3000_8nkb7mof"}, {"TS011F", "_TZ3000_typdpbpg"}, {"TS011F", "_TZ3008_tary5dvv"}, {"TS011F", "_TZ3210_iooniers"},
    };
    t11_pairs(kPairs, std::size(kPairs), 1, "t27:");
    // TS0121 still ends with its genOnOff read (z2m tuya.ts:13488: onOff, moesStartUpOnOff 0x8002, tuyaBacklightMode 0x8001).
    Rec r;
    bool resolved = false;
    t11_configure("TS0121", "_TZ3000_8nkb7mof", r, resolved);
    bool end_read = false;
    for (const Sent& s : r.reads) end_read |= s.cluster == 0x0006 && s.payload == Bytes{0x00, 0x00, 0x02, 0x80, 0x01, 0x80};
    check(resolved && end_read, "t27_magic: TS0121 still reads onOff / 0x8002 / 0x8001 at the end of configure");
}


// ── Task 28: tuyaLight bundle ───────────────────────────────────────
// Expose rows: name, type, access, bounds (hi > lo = checked), enum values in z2m's order (empty = not checked).
struct T28Ex {
    const char* name; ExposeType type; Access access; std::int32_t lo; std::int32_t hi; std::vector<const char*> values;
};
const std::vector<const char*> kT28Eff6 = {"blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect"};
const std::vector<const char*> kT28Eff8 = {"blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop"};
const std::vector<const char*> kT28Cpob = {"initial", "previous", "customized"};
const std::vector<const char*> kT28Pob4 = {"off", "on", "toggle", "previous"};
const T28Ex kT28State{"state", ExposeType::Binary, Access::StateSet, 0, 0, {}};
const T28Ex kT28Bri{"brightness", ExposeType::Numeric, Access::StateSet, 0, 254, {}};
const T28Ex kT28Dnd{"do_not_disturb", ExposeType::Binary, Access::StateSet, 0, 0, {}};
const T28Ex kT28Cp{"color_power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, kT28Cpob};

void t28_exposes(const char* label, const PreparedDefinition* d, const std::vector<T28Ex>& want, const std::vector<const char*>& absent) {
    if (!d) return;
    char what[200];
    for (const T28Ex& w : want) {
        const Expose* x = find_expose(*d, w.name);
        std::snprintf(what, sizeof what, "t28_tuya_lights: %s exposes %s", label, w.name);
        check(x != nullptr, what);
        if (!x) continue;
        std::snprintf(what, sizeof what, "t28_tuya_lights: %s %s type / access as z2m", label, w.name);
        check(x->type == w.type && x->access == w.access, what);
        if (w.hi > w.lo) {
            std::snprintf(what, sizeof what, "t28_tuya_lights: %s %s range %d..%d", label, w.name, w.lo, w.hi);
            check(x->value_min == w.lo && x->value_max == w.hi, what);
        }
        if (!w.values.empty()) {
            bool same = x->enum_count == w.values.size();
            for (std::size_t i = 0; same && i < w.values.size(); ++i) same = std::strcmp(x->enum_values[i], w.values[i]) == 0;
            std::snprintf(what, sizeof what, "t28_tuya_lights: %s %s values as z2m", label, w.name);
            check(same, what);
        }
    }
    for (const char* a : absent) {
        std::snprintf(what, sizeof what, "t28_tuya_lights: %s has no %s expose (z2m has none)", label, a);
        check(find_expose(*d, a) == nullptr, what);
    }
}

const PreparedDefinition* t28_def(const char* label, const char* zm, const char* manu) {
    const PreparedDefinition* d = resolve(zm, manu);
    char what[160];
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s resolves (%s / %s)", label, zm, manu ? manu : "-");
    check(d != nullptr, what);
    return d;
}

// What configure sends, in order: binds, reports, reads (cluster + attribute bytes).
struct T28Cfg {
    std::vector<std::uint16_t> binds;
    struct Rep { std::uint16_t cluster, attr, min, max; std::uint32_t change; };
    std::vector<Rep> reports;
    struct Rd { std::uint16_t cluster; Bytes attrs; };
    std::vector<Rd> reads;
};
T28Cfg* g_t28 = nullptr;
bool t28_bind(std::uint16_t, std::uint8_t, std::uint16_t cl) { g_t28->binds.push_back(cl); return true; }
bool t28_report(std::uint16_t, std::uint8_t, std::uint16_t cl, std::uint16_t attr, std::uint8_t, std::uint16_t mn, std::uint16_t mx, std::uint32_t ch,
                std::uint16_t) { g_t28->reports.push_back({cl, attr, mn, mx, ch}); return true; }
bool t28_read(std::uint16_t, std::uint8_t, std::uint16_t cl, const std::uint8_t* ids, std::uint8_t n, std::uint16_t) {
    g_t28->reads.push_back({cl, Bytes(ids, ids + 2 * n)});
    return true;
}
bool t28_configure(const PreparedDefinition& d, T28Cfg& out) {
    RuntimeContext& ctx = test_ctx();
    ctx.configure_bind = t28_bind; ctx.configure_report = t28_report; ctx.configure_read = t28_read;
    g_t28 = &out;
    const bool ok = run_configure(d, ctx);
    g_t28 = nullptr;
    return ok;
}
// light.ts configure (lib/light.ts:98-115, via modernExtend.ts:1422 lightConfigure): colorCapabilities 0x400A, then colorTempPhysicalMin / Max
// 0x400B / 0x400C, on lightingColorCtrl.
const Bytes kT28ReadCaps = {0x0A, 0x40};
const Bytes kT28ReadMinMax = {0x0B, 0x40, 0x0C, 0x40};
bool t28_colour_reads(const T28Cfg& c, std::size_t at) {
    return c.reads.size() >= at + 2 && c.reads[at].cluster == 0x0300 && c.reads[at].attrs == kT28ReadCaps &&
           c.reads[at + 1].cluster == 0x0300 && c.reads[at + 1].attrs == kT28ReadMinMax;
}
const Bytes kT28Magic = {0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x05, 0x00, 0x07, 0x00, 0xFE, 0xFF};

// genLevelCtrl 0xF000 (uint16): tuyaFz.brightness = mapNumberRange(v, 0, 1000, 0, 255) (lib/tuya.ts:3875-3883).
DispatchResult t28_f000(const PreparedDefinition& d, std::uint16_t v) {
    return t27_rep(d, 0x0008, 0xF000, 0x21, {std::uint8_t(v & 0xFF), std::uint8_t(v >> 8)}, test_ctx());
}
void t28_brightness_report(const char* label, const PreparedDefinition* d, bool decoded) {
    if (!d) return;
    char what[160];
    if (!decoded) {
        // m.light has no tuyaFz.brightness: the attribute publishes nothing.
        std::snprintf(what, sizeof what, "t28_tuya_lights: %s: 0xF000 = 500 publishes no brightness (m.light, no tuyaFz.brightness)", label);
        check(!has(t28_f000(*d, 500), "brightness"), what);
        return;
    }
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s: 0xF000 = 500 -> brightness 128", label);
    check(i_of(t28_f000(*d, 500), "brightness", 128), what);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s: 0xF000 = 0 -> brightness 0", label);
    check(i_of(t28_f000(*d, 0), "brightness", 0), what);
    // z2m: mapNumberRange(1000, 0, 1000, 0, 255) = 255; the library clamps to the light's 0..254 on purpose (fz_tuya_brightness).
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s: 0xF000 = 1000 -> brightness 254 (z2m 255, clamped to the exposed 0..254)", label);
    check(i_of(t28_f000(*d, 1000), "brightness", 254), what);
}
// tz.effect (toZigbee.ts:1486-1510): the identify effects = genIdentify triggerEffect {effectid, variant 0}, colorloop = moveHue up rate 17.
void t28_effect_writes(const char* label, const PreparedDefinition* d, bool colour) {
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    char what[160];
    const Enc blink = encode(*d, "effect", str("blink"), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s effect blink -> genIdentify triggerEffect {0, 0}", label);
    check(blink.ok && blink.cluster == 0x0003 && blink.frame.size() == 5 && blink.frame[2] == 0x40 && blink.frame[3] == 0 && blink.frame[4] == 0, what);
    const Enc okay = encode(*d, "effect", str("okay"), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s effect okay -> effectid 2", label);
    check(okay.ok && okay.cluster == 0x0003 && okay.frame.size() == 5 && okay.frame[3] == 2, what);
    if (!colour) return;
    const Enc loop = encode(*d, "effect", str("colorloop"), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s effect colorloop -> lightingColorCtrl moveHue {up, rate 17}", label);
    check(loop.ok && loop.cluster == 0x0300 && loop.frame.size() == 7 && loop.frame[2] == 0x01 && loop.frame[3] == 0x01 && loop.frame[4] == 17, what);
}
// light_onoff_brightness / light_colortemp: state, brightness and (colour temperature lights) color_temp have a writer.
void t28_basic_writes(const char* label, const PreparedDefinition* d, std::uint16_t ct) {
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    char what[160];
    const Enc on = encode(*d, "state", str("ON"), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s state ON writes genOnOff", label);
    check(on.ok && on.cluster == 0x0006, what);
    const Enc bri = encode(*d, "brightness", uval(100), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s brightness 100 writes genLevelCtrl", label);
    check(bri.ok && bri.cluster == 0x0008, what);
    if (!ct) return;
    const Enc t = encode(*d, "color_temp", uval(ct), ctx);
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s color_temp %u -> moveToColorTemp", label, ct);
    check(t.ok && t.cluster == 0x0300 && t.frame.size() >= 5 && t.frame[2] == 0x0A && t.frame[3] == (ct & 0xFF) && t.frame[4] == (ct >> 8), what);
}
void t28_do_not_disturb(const char* label, const PreparedDefinition* d) {
    if (!d) return;
    char what[160];
    const Enc e = encode(*d, "do_not_disturb", bval(true), test_ctx());
    std::snprintf(what, sizeof what, "t28_tuya_lights: %s do_not_disturb true -> lightingColorCtrl 0xFA {1}", label);
    check(e.ok && e.cluster == 0x0300 && e.frame.size() == 4 && e.frame[2] == 0xFA && e.frame[3] == 1, what);
}

// ── exposes, converters and configure of the tuyaLight lights ──
void t28_lights() {
    // TS0505 = m.light({colorTemp [153, 500], color xy + hs}) (tuya.ts:5615). Was the leftover stub: one `action` row, no writers.
    const PreparedDefinition* ts0505 = t28_def("TS0505", "TS0505", nullptr);
    t28_exposes("TS0505", ts0505,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 153, 500, {}},
                 {"color_temp_startup", ExposeType::Numeric, Access::StateSet, 153, 500, {}},
                 {"color_x", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"color_y", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"hue", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"saturation", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8},
                 {"power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, kT28Pob4}},
                {"action", "do_not_disturb", "color_power_on_behavior"});
    t28_basic_writes("TS0505", ts0505, 300);
    t28_effect_writes("TS0505", ts0505, true);
    t28_brightness_report("TS0505", ts0505, false);
    if (ts0505) {
        RuntimeContext& ctx = test_ctx();
        const Enc pob = encode(*ts0505, "power_on_behavior", str("previous"), ctx);
        check(pob.ok && pob.cluster == 0x0006, "t28_tuya_lights: TS0505 power_on_behavior writes genOnOff startUpOnOff");
        const Enc cts = encode(*ts0505, "color_temp_startup", uval(300), ctx);
        check(cts.ok && cts.cluster == 0x0300, "t28_tuya_lights: TS0505 color_temp_startup writes lightingColorCtrl");
        // m.light colour has no applyRedFix: 0.701 / 0.299 goes out as 45940 / 19595 (z2m vector), not the 0.7006 / 0.2993 fix.
        const Enc red = encode(*ts0505, "color_xy", str("0.701,0.299"), ctx);
        check(red.ok && red.cluster == 0x0300 && red.frame.size() >= 7 && red.frame[2] == 0x07 &&
              red.frame[3] == (45940 & 0xFF) && red.frame[4] == (45940 >> 8) && red.frame[5] == (19595 & 0xFF) && red.frame[6] == (19595 >> 8),
              "t28_tuya_lights: TS0505 colour xy is the plain moveToColor (no red fix)");
        check(!encode(*ts0505, "do_not_disturb", bval(true), ctx).ok, "t28_tuya_lights: TS0505 has no do_not_disturb writer (m.light)");
        // `action` was the junk row of the stub: genOnOff on / off / toggle is a light's state, not a button.
        check(!has(zcl(*ts0505, 0x0006, {0x19, 0x01, 0x01}, test_ctx()), "action"), "t28_tuya_lights: TS0505 genOnOff on is not an `action`");
        T28Cfg c;
        t28_configure(*ts0505, c);
        check(c.binds.empty() && ts0505->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: TS0505 configure = the two colour reads, no binds, no reports (configureReporting false)");
    }

    // CK-BL702-AL-01(7008_Z102LG01-1) = tuyaBase + tuyaLight({colorTemp [142, 500], color: true}) + power_on_behavior (tuya.ts:5583).
    for (const char* zm : {"CK-BL702-AL-01(7008_Z102LG01-1)", "CK-BL702-AL-02(7008)-1"}) {
        const PreparedDefinition* d = t28_def("CK-BL702-AL-01 7008", zm, nullptr);
        t28_exposes("CK-BL702-AL-01 7008", d,
                    {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 142, 500, {}},
                     {"color_x", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"color_y", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                     {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8}, kT28Dnd, kT28Cp,
                     {"power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, kT28Pob4}},
                    {"hue", "saturation"});   // z2m colour = xy only (oracle: x, y, no hue / saturation)
    }
    const PreparedDefinition* bl702 = t28_def("CK-BL702-AL-01 7008", "CK-BL702-AL-01(7008_Z102LG01-1)", nullptr);
    t28_effect_writes("CK-BL702-AL-01 7008", bl702, true);
    t28_basic_writes("CK-BL702-AL-01 7008", bl702, 300);
    t28_brightness_report("CK-BL702-AL-01 7008", bl702, true);
    t28_do_not_disturb("CK-BL702-AL-01 7008", bl702);
    if (bl702) {
        T28Cfg c;
        t28_configure(*bl702, c);
        // tuyaBase first (the magic packet, genBasic), then lightConfigure; no binds, no reports (z2m configureReporting false).
        check(c.binds.empty() && bl702->reports_count == 0 && c.reads.size() == 3 && c.reads[0].cluster == 0x0000 && c.reads[0].attrs == kT28Magic &&
              t28_colour_reads(c, 1),
              "t28_tuya_lights: CK-BL702 7008 configure = magic packet, then the two colour reads; no binds, no reports");
    }

    // CK-TLSR8258-L5PI-01(7009) = m.light({colorTemp [153, 370], effect, powerOnBehavior, color xy + hs}) (tuya.ts:5834).
    const PreparedDefinition* l5pi = t28_def("CK-TLSR8258-L5PI-01(7009)", "CK-TLSR8258-L5PI-01(7009)", nullptr);
    t28_exposes("CK-TLSR8258-L5PI-01(7009)", l5pi,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 153, 370, {}},
                 {"color_temp_startup", ExposeType::Numeric, Access::StateSet, 153, 370, {}},   // withColorTempStartup(colorTemp.range)
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8},
                 {"power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, kT28Pob4}},
                {"do_not_disturb", "color_power_on_behavior"});
    t28_brightness_report("CK-TLSR8258-L5PI-01(7009)", l5pi, false);
    if (l5pi) {
        T28Cfg c;
        t28_configure(*l5pi, c);
        check(c.binds.empty() && l5pi->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: CK-TLSR8258-L5PI-01(7009) configure = the two colour reads, no binds (configureReporting false)");
    }

    // TS0504B = tuyaLight({colorTemp [454, 500], startup false, color: true}) + tzLocal.TS0504B_color (tuya.ts:5856).
    const PreparedDefinition* ts0504b = t28_def("TS0504B", "TS0504B", nullptr);
    t28_exposes("TS0504B", ts0504b,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 454, 500, {}},
                 {"color_x", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"color_y", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8}, kT28Dnd, kT28Cp},
                {"color_temp_startup"});
    t28_effect_writes("TS0504B", ts0504b, true);
    t28_basic_writes("TS0504B", ts0504b, 480);
    t28_brightness_report("TS0504B", ts0504b, true);
    t28_do_not_disturb("TS0504B", ts0504b);
    if (ts0504b) {
        T28Cfg c;
        t28_configure(*ts0504b, c);
        check(c.binds.empty() && ts0504b->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: TS0504B configure = the two colour reads, no binds (configureReporting false)");
    }

    // TS0501A = tuyaLight() (tuya.ts:5864): on/off, brightness, the six identify effects, do_not_disturb.
    const PreparedDefinition* ts0501a = t28_def("TS0501A", "TS0501A", nullptr);
    t28_exposes("TS0501A", ts0501a, {kT28State, kT28Bri, {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd},
                {"color_temp", "color_x", "color_power_on_behavior"});
    t28_effect_writes("TS0501A", ts0501a, false);
    t28_basic_writes("TS0501A", ts0501a, 0);
    t28_brightness_report("TS0501A", ts0501a, true);
    t28_do_not_disturb("TS0501A", ts0501a);
    if (ts0501a) {
        T28Cfg c;
        t28_configure(*ts0501a, c);
        check(t28_colour_reads(c, 0), "t28_tuya_lights: TS0501A configure reads the colour attributes (light.ts configure)");
    }

    // TS0501B_dimmer = tuyaLight({colorTemp [153, 500], configureReporting: true, effect: false}) (tuya.ts:5876): no battery, no effect.
    const PreparedDefinition* dim = t28_def("TS0501B_dimmer", "TS0501B", "_TZB210_rkgngb5o");
    t28_exposes("TS0501B_dimmer", dim, {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 153, 500, {}}, kT28Dnd},
                {"battery", "voltage", "effect", "color_x"});
    t28_basic_writes("TS0501B_dimmer", dim, 300);
    t28_brightness_report("TS0501B_dimmer", dim, true);
    t28_do_not_disturb("TS0501B_dimmer", dim);
    if (dim) {
        RuntimeContext& ctx = test_ctx();
        check(i_of(t27_rep(*dim, 0x0008, 0x0000, 0x20, {200}, ctx), "brightness", 200), "t28_tuya_lights: TS0501B_dimmer decodes currentLevel (fz.brightness)");
        check(i_of(t27_rep(*dim, 0x0300, 0x0007, 0x21, {0x2C, 0x01}, ctx), "color_temp", 300), "t28_tuya_lights: TS0501B_dimmer decodes colorTemperature (fz.color_colortemp)");
        check(b_is(t27_rep(*dim, 0x0006, 0x0000, 0x10, {1}, ctx), "state", true), "t28_tuya_lights: TS0501B_dimmer decodes onOff");
        check(!has(t27_rep(*dim, 0x0001, 0x0021, 0x20, {200}, ctx), "battery"), "t28_tuya_lights: TS0501B_dimmer decodes no battery (mains dimmer)");
        T28Cfg c;
        t28_configure(*dim, c);
        // z2m (oracle): lightConfigure reads, then per cluster bind + Configure Reporting + read: onOff {0, 65000, 1}, currentLevel {5, 65000, 1},
        // colorTemperature {10, 65000, 1} (lib/modernExtend.ts:1428-1437, setupAttributes :185-232). No magic packet: the definition has no tuyaBase.
        check(c.binds.size() == 3 && c.binds[0] == 0x0006 && c.binds[1] == 0x0008 && c.binds[2] == 0x0300,
              "t28_tuya_lights: TS0501B_dimmer binds genOnOff, genLevelCtrl, lightingColorCtrl");
        check(c.reports.size() == 3 && c.reports[0].cluster == 0x0006 && c.reports[0].attr == 0x0000 && c.reports[0].min == 0 && c.reports[0].max == 65000 &&
              c.reports[0].change == 1 &&
              c.reports[1].cluster == 0x0008 && c.reports[1].attr == 0x0000 && c.reports[1].min == 5 && c.reports[1].max == 65000 && c.reports[1].change == 1 &&
              c.reports[2].cluster == 0x0300 && c.reports[2].attr == 0x0007 && c.reports[2].min == 10 && c.reports[2].max == 65000 && c.reports[2].change == 1,
              "t28_tuya_lights: TS0501B_dimmer reports onOff {0, 65000, 1}, currentLevel {5, 65000, 1}, colorTemperature {10, 65000, 1}");
        check(c.reads.size() == 5 && t28_colour_reads(c, 0) && c.reads[2].cluster == 0x0006 && c.reads[2].attrs == Bytes{0x00, 0x00} &&
              c.reads[3].cluster == 0x0008 && c.reads[3].attrs == Bytes{0x00, 0x00} && c.reads[4].cluster == 0x0300 && c.reads[4].attrs == Bytes{0x07, 0x00},
              "t28_tuya_lights: TS0501B_dimmer reads the colour attributes, then onOff, currentLevel, colorTemperature");
    }

    // TS0501B_dimmer_2 = tuyaLight({minBrightness: "command", effect: false}) (tuya.ts:5884).
    const PreparedDefinition* dim2 = t28_def("TS0501B_dimmer_2", "TS0501B", "_TZB210_g01ie5wu");
    t28_exposes("TS0501B_dimmer_2", dim2,
                {kT28State, kT28Bri, {"min_brightness", ExposeType::Numeric, Access::StateSet, 1, 255, {}}, kT28Dnd},
                {"battery", "voltage", "effect", "color_temp"});
    t28_basic_writes("TS0501B_dimmer_2", dim2, 0);
    t28_brightness_report("TS0501B_dimmer_2", dim2, true);
    t28_do_not_disturb("TS0501B_dimmer_2", dim2);
    if (dim2) {
        RuntimeContext& ctx = test_ctx();
        // tuyaTz.min_brightness_command (lib/tuya.ts:3275-3287): lightingColorCtrl command 0xE0 {minimum: u16 LE}; z2m vector 1, 100, 255.
        bytes_are(encode(*dim2, "min_brightness", uval(100), ctx), {0x01, 0x00, 0xE0, 100, 0x00}, "t28_tuya_lights: dimmer_2 min_brightness 100 -> 0x0300 cmd 0xE0 {100}");
        bytes_are(encode(*dim2, "min_brightness", uval(1), ctx), {0x01, 0x00, 0xE0, 1, 0x00}, "t28_tuya_lights: dimmer_2 min_brightness 1 -> 0xE0 {1}");
        bytes_are(encode(*dim2, "min_brightness", uval(255), ctx), {0x01, 0x00, 0xE0, 255, 0x00}, "t28_tuya_lights: dimmer_2 min_brightness 255 -> 0xE0 {255}");
        const Enc m = encode(*dim2, "min_brightness", uval(100), ctx);
        check(m.ok && m.cluster == 0x0300, "t28_tuya_lights: dimmer_2 min_brightness goes to lightingColorCtrl (not the genLevelCtrl 0xFC00 attribute)");
        check(!encode(*dim2, "min_brightness", uval(0), ctx).ok && !encode(*dim2, "min_brightness", uval(256), ctx).ok,
              "t28_tuya_lights: dimmer_2 min_brightness outside the exposed 1..255 is refused (z2m would send it)");
        T28Cfg c;
        t28_configure(*dim2, c);
        check(c.binds.empty() && dim2->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: TS0501B_dimmer_2 configure = the two colour reads, no binds, no reports");
    }

    // ECD-ZB-REPEATER = tuyaLight() on _TZ3210_cmnwaylf (tuya.ts:5891): exposes and converters were right; the configure reads were missing.
    const PreparedDefinition* ecd = t28_def("ECD-ZB-REPEATER", "TS0501B", "_TZ3210_cmnwaylf");
    t28_exposes("ECD-ZB-REPEATER", ecd, {kT28State, kT28Bri, {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd}, {"color_temp"});
    t28_brightness_report("ECD-ZB-REPEATER", ecd, true);
    if (ecd) {
        T28Cfg c;
        t28_configure(*ecd, c);
        check(c.binds.empty() && ecd->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: ECD-ZB-REPEATER configure = the two colour reads (lightConfigure), nothing else");
    }

    // TS0503A = tuyaLight({color: true}) (tuya.ts:8691; the model match is Task 29): effect with colorloop, 0xF000, colour reads.
    const PreparedDefinition* ts0503a = t28_def("TS0503A", "TS0503A", "_TZ3000_obacbukl");
    t28_exposes("TS0503A", ts0503a,
                {kT28State, kT28Bri, {"color_x", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"color_y", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8}, kT28Dnd, kT28Cp},
                {"color_temp"});
    t28_effect_writes("TS0503A", ts0503a, true);
    t28_brightness_report("TS0503A", ts0503a, true);
    if (ts0503a) {
        T28Cfg c;
        t28_configure(*ts0503a, c);
        check(t28_colour_reads(c, 0), "t28_tuya_lights: TS0503A configure reads the colour attributes");
    }

    // TS0502A = tuyaLight({colorTemp [153, 500]}) (tuya.ts:8707).
    const PreparedDefinition* ts0502a = t28_def("TS0502A", "TS0502A", nullptr);
    t28_exposes("TS0502A", ts0502a,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 153, 500, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd},
                {"color_x", "color_power_on_behavior"});
    t28_effect_writes("TS0502A", ts0502a, false);
    t28_basic_writes("TS0502A", ts0502a, 300);
    t28_brightness_report("TS0502A", ts0502a, true);
    t28_do_not_disturb("TS0502A", ts0502a);
    if (ts0502a) {
        T28Cfg c;
        t28_configure(*ts0502a, c);
        check(t28_colour_reads(c, 0), "t28_tuya_lights: TS0502A configure reads the colour attributes");
    }

    // TS0504A = tuyaLight({colorTemp: {range: undefined}, color: true}) (tuya.ts:8773): color_temp 150..500 (exposes.ts default).
    const PreparedDefinition* ts0504a = t28_def("TS0504A", "TS0504A", nullptr);
    t28_exposes("TS0504A", ts0504a,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 150, 500, {}},
                 {"color_x", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"color_y", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8}, kT28Dnd, kT28Cp},
                {});
    t28_effect_writes("TS0504A", ts0504a, true);
    t28_brightness_report("TS0504A", ts0504a, true);
    if (ts0504a) {
        T28Cfg c;
        t28_configure(*ts0504a, c);
        check(t28_colour_reads(c, 0), "t28_tuya_lights: TS0504A configure reads the colour attributes");
    }
}

// ── TS0504B_color (tuya.ts:1256-1282): the white pick ──
void t28_ts0504b_white() {
    const PreparedDefinition* d = resolve("TS0504B", nullptr);
    if (!d) { check(false, "t28_tuya_lights: TS0504B resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    // enableWhite = RGB (1, 1, 1) [r / 255: so 255, 255, 255 or #FFFFFF; {r: 1, g: 1, b: 1} is NOT white] || xy x 0.3125 || y 0.32894736842105265
    // (z2m frontend white) || x 0.323 || y 0.329 (Home Assistant white picker): `||`, one axis is enough. White = lightingColorCtrl tuyaRgbMode {enable: 0}
    // and nothing else; any other colour is tz.light_color (moveToColor 0x07).
    struct W { const char* key; const char* val; bool white; const char* what; };
    const W cases[] = {
        {"color_xy", "0.3125,0.3289", true, "xy 0.3125 / 0.3289 (z2m frontend white)"},
        {"color_xy", "0.323,0.329", true, "xy 0.323 / 0.329 (Home Assistant white)"},
        {"color_xy", "0.3125,0.5", true, "xy x = 0.3125 alone"},
        {"color_xy", "0.5,0.329", true, "xy y = 0.329 alone"},
        {"color_xy", "0.5,0.32894736842105265", true, "xy y = 0.32894736842105265 alone"},
        {"color_xy", "0.323,0.5", true, "xy x = 0.323 alone"},
        {"color_xy", "0.5,0.4", false, "xy 0.5 / 0.4"},
        {"color_xy", "0.3126,0.4", false, "xy 0.3126 / 0.4 (not the white values)"},
        {"color", "rgb(255,255,255)", true, "rgb 255, 255, 255"},
        {"color", "rgb(255, 255, 255)", true, "rgb 255, 255, 255 with blanks"},
        {"color", "ffffff", true, "bare ffffff"},
        {"color_hex", "#FFFFFF", true, "hex #FFFFFF"},
        {"color_hex", "#ffffff", true, "hex #ffffff"},
        {"color_hex", "#fefefe", false, "hex #fefefe"},
        {"color_hex", "#010101", false, "hex #010101 (rgb 1, 1, 1 of 255)"},
        {"color", "rgb(1,1,1)", false, "rgb 1, 1, 1 (not white: red = 1 / 255)"},
        {"color_hex", "#FF0000", false, "hex #FF0000"},
    };
    for (const W& c : cases) {
        char what[160];
        const Enc e = encode(*d, c.key, str(c.val), ctx);
        if (c.white) {
            std::snprintf(what, sizeof what, "t28_tuya_lights: TS0504B %s %s (%s) -> tuyaRgbMode {0}, no colour frame", c.key, c.val, c.what);
            check(e.ok && e.cluster == 0x0300 && e.frame.size() == 4 && e.frame[2] == 0xF0 && e.frame[3] == 0x00, what);
        } else {
            std::snprintf(what, sizeof what, "t28_tuya_lights: TS0504B %s %s (%s) -> moveToColor", c.key, c.val, c.what);
            check(e.ok && e.cluster == 0x0300 && e.frame.size() >= 3 && e.frame[2] == 0x07, what);
        }
    }
    // The red fix of tuyaLight({color: true}) stays on the colours that are not white: 0.701 / 0.299 -> 0.7006 / 0.2993 (z2m vector 45914 / 19615).
    const Enc red = encode(*d, "color_xy", str("0.701,0.299"), ctx);
    check(red.ok && red.frame.size() >= 7 && red.frame[2] == 0x07 && red.frame[3] == (45914 & 0xFF) && red.frame[4] == (45914 >> 8) &&
          red.frame[5] == (19615 & 0xFF) && red.frame[6] == (19615 >> 8), "t28_tuya_lights: TS0504B colour xy keeps the red fix");
    // Another colour key is not the white pick's business.
    check(encode(*d, "color_x", real(0.3125f), ctx).ok, "t28_tuya_lights: TS0504B color_x still goes to the colour writer");
}

// ── WZ5_dim_2 (tuya.ts:5781, tzLocal.led_control :1128): tuyaRgbMode before a command in a new mode ──
RuntimeContext& t28_ctx(RuntimeStore<1>& st) {
    RuntimeContext& c = test_ctx();
    c.store = &st; c.store_get = &RuntimeStore<1>::get; c.device_index = 0;
    return c;
}
bool t28_rgb_mode(const Enc3& e, std::uint8_t enable) {
    return e.ok && e.cluster == 0x0300 && e.frame == Bytes{0x01, 0x00, 0xF0, enable};
}
// All frames of one write: [before..., main, after...] with their clusters, as a sender builds them.
void t28_wz5() {
    const PreparedDefinition* d = resolve("TS0505B", "_TZB210_3zfp8mki");
    if (!d) { check(false, "t28_tuya_lights: WZ5_dim_2 resolves"); return; }
    // Exposes (oracle): light {state, brightness, color_temp 153..500, color hs = hue + saturation}, effect (colorloop), do_not_disturb, color_power_on_behavior.
    t28_exposes("WZ5_dim_2", d,
                {kT28State, kT28Bri, {"color_temp", ExposeType::Numeric, Access::StateSet, 153, 500, {}},
                 {"hue", ExposeType::Numeric, Access::StateSet, 0, 0, {}}, {"saturation", ExposeType::Numeric, Access::StateSet, 0, 0, {}},
                 {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff8}, kT28Dnd, kT28Cp},
                {"color_hs", "power_on_behavior"});
    t28_brightness_report("WZ5_dim_2", d, true);
    t28_effect_writes("WZ5_dim_2", d, true);
    {
        T28Cfg c;
        t28_configure(*d, c);
        check(c.binds.empty() && d->reports_count == 0 && c.reads.size() == 2 && t28_colour_reads(c, 0),
              "t28_tuya_lights: WZ5_dim_2 configure = the two colour reads, no binds, no reports (configureReporting false)");
    }
    RuntimeStore<1> st{};
    RuntimeContext& ctx = t28_ctx(st);
    // Fresh device (no color_mode in the state): z2m's colorMode defaults to color_temp, which differs from `undefined`, so even a brightness write sends
    // tuyaRgbMode {0} first (vector: brightness 100, state {} -> [tuyaRgbMode 0, moveToLevel 100]).
    Enc3 m = encode_n(*d, "brightness", uval(100), ctx, 0);
    check(m.ok && m.cluster == 0x0008 && m.frame.size() == 8 && m.frame[2] == 0x00 && m.frame[3] == 100 && m.before == 1 && m.after == 0,
          "t28_tuya_lights: WZ5_dim_2 fresh brightness: moveToLevel, one frame before");
    check(t28_rgb_mode(encode_n(*d, "brightness", uval(100), ctx, 1), 0), "t28_tuya_lights: WZ5_dim_2 fresh brightness: the frame before is tuyaRgbMode {0}");
    // Now in white mode (color_mode color_temp): brightness is the level alone.
    m = encode_n(*d, "brightness", uval(120), ctx, 0);
    check(m.ok && m.cluster == 0x0008 && m.before == 0 && m.after == 0, "t28_tuya_lights: WZ5_dim_2 white mode brightness: no tuyaRgbMode");
    m = encode_n(*d, "color_temp", uval(300), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame.size() >= 5 && m.frame[2] == 0x0A && m.frame[3] == 0x2C && m.frame[4] == 0x01 && m.before == 0,
          "t28_tuya_lights: WZ5_dim_2 white mode color_temp: moveToColorTemp alone");
    // Colour from white: [tuyaRgbMode 1, 0xE1 {hue, saturation, brightness}].
    m = encode_n(*d, "color_hs", uval(0), ctx, 0);   // not a "h,s" text: refused, mode stays white
    check(!m.ok, "t28_tuya_lights: WZ5_dim_2 color_hs needs a \"h,s\" text");
    m = encode_n(*d, "color_hs", str("120,50"), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame.size() == 9 && m.frame[2] == 0xE1 && m.frame[3] == 120 && m.frame[4] == 0 && m.frame[5] == (500 & 0xFF) &&
          m.frame[6] == (500 >> 8) && m.frame[7] == (472 & 0xFF) && m.frame[8] == (472 >> 8) && m.before == 1 && m.after == 0,
          "t28_tuya_lights: WZ5_dim_2 colour from white: 0xE1 {120, 500, 472}, one frame before");   // 120 / 254 * 1000 = 472 (brightness 120 kept)
    check(t28_rgb_mode(encode_n(*d, "color_hs", str("120,50"), ctx, 1), 1), "t28_tuya_lights: WZ5_dim_2 colour from white: the frame before is tuyaRgbMode {1}");
    // In colour mode: colour and brightness are 0xE1 alone, no tuyaRgbMode.
    m = encode_n(*d, "color_hex", str("#FF0000"), ctx, 0);
    check(m.ok && m.frame.size() == 9 && m.frame[2] == 0xE1 && m.before == 0, "t28_tuya_lights: WZ5_dim_2 colour mode colour: 0xE1 alone");
    m = encode_n(*d, "brightness", uval(200), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame.size() == 9 && m.frame[2] == 0xE1 && m.frame[7] == (787 & 0xFF) && m.frame[8] == (787 >> 8) && m.before == 0,
          "t28_tuya_lights: WZ5_dim_2 colour mode brightness 200: 0xE1 with 787 (z2m vector), no tuyaRgbMode");
    // hue / saturation, the rows the hs colour is exposed as (hue 0..254, saturation 0..254 as kFzColor publishes): the other axis is the kept one.
    m = encode_n(*d, "hue", uval(127), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame.size() == 9 && m.frame[2] == 0xE1 && m.frame[3] == (180 & 0xFF) && m.frame[4] == (180 >> 8) &&
          m.frame[5] == (1000 & 0xFF) && m.frame[6] == (1000 >> 8) && m.before == 0,
          "t28_tuya_lights: WZ5_dim_2 hue 127 (180 degrees) keeps the saturation (#FF0000: 100 %) and goes as 0xE1");
    m = encode_n(*d, "saturation", uval(127), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame.size() == 9 && m.frame[2] == 0xE1 && m.frame[3] == (180 & 0xFF) && m.frame[5] == (500 & 0xFF) &&
          m.frame[6] == (500 >> 8) && m.before == 0, "t28_tuya_lights: WZ5_dim_2 saturation 127 (50 %) keeps the hue and goes as 0xE1");
    // Back to white: [tuyaRgbMode 0, moveToColorTemp] (vector: color_temp 300, state hs).
    m = encode_n(*d, "color_temp", uval(300), ctx, 0);
    check(m.ok && m.cluster == 0x0300 && m.frame[2] == 0x0A && m.before == 1, "t28_tuya_lights: WZ5_dim_2 colour -> color_temp: moveToColorTemp, one frame before");
    check(t28_rgb_mode(encode_n(*d, "color_temp", uval(300), ctx, 1), 0), "t28_tuya_lights: WZ5_dim_2 colour -> color_temp: the frame before is tuyaRgbMode {0}");
    // And a colour after that goes through tuyaRgbMode {1} again.
    m = encode_n(*d, "color_hex", str("#00FF00"), ctx, 0);
    check(m.ok && m.frame[2] == 0xE1 && m.before == 1 && t28_rgb_mode(encode_n(*d, "color_hex", str("#00FF00"), ctx, 1), 1),
          "t28_tuya_lights: WZ5_dim_2 white -> colour again: tuyaRgbMode {1} first");
}

// ── WZ5_dim_2, fix round 1: brightness + colour in ONE message ──
// z2m led_control is one convertSet per message (tuya.ts:1128-1240): a message with a colour (any key order) sends tuyaRgbMode {1} when the mode
// changes and ONE 0xE1 carrying the message's brightness and colour. Expected frames: task-28-z2m-vectors.txt ("brightness + colour in one message").
struct T28Frame { std::uint16_t cluster; Bytes frame; };
// The sender of dispatch.hpp (rules 1-2): keys in message order, a key an earlier result consumed sends nothing, frames before, main, after.
std::vector<T28Frame> t28_send(const PreparedDefinition& d, RuntimeContext& ctx, const std::vector<KeyValue>& msg) {
    std::vector<T28Frame> out;
    ctx.tz_message = msg.data();
    ctx.tz_message_count = static_cast<std::uint8_t>(msg.size());
    std::uint32_t consumed = 0;
    for (std::size_t i = 0; i < msg.size(); ++i) {
        if (consumed & (std::uint32_t{1} << i)) continue;
        std::uint8_t buf[96] = {};
        ctx.tz_frame = 0;
        const TzDispatchResult r = dispatch_to_zigbee(d, msg[i].key, msg[i].value, ctx, std::span<std::uint8_t>(buf, sizeof buf));
        if (!r.ok) continue;
        consumed |= r.consumed;
        const T28Frame main{r.cluster_id, Bytes(buf, buf + r.frame_size)};
        std::vector<T28Frame> after;
        for (std::uint8_t f = 1; f <= r.frames_before + r.frames_after; ++f) {
            std::uint8_t xb[96] = {};
            ctx.tz_frame = f;
            const TzDispatchResult x = dispatch_to_zigbee(d, msg[i].key, msg[i].value, ctx, std::span<std::uint8_t>(xb, sizeof xb));
            ctx.tz_frame = 0;
            if (!x.ok) continue;
            (f <= r.frames_before ? out : after).push_back({x.cluster_id, Bytes(xb, xb + x.frame_size)});
        }
        out.push_back(main);
        out.insert(out.end(), after.begin(), after.end());
    }
    ctx.tz_frame = 0; ctx.tz_message = nullptr; ctx.tz_message_count = 0;
    return out;
}
bool t28_frames_are(const std::vector<T28Frame>& got, const std::vector<T28Frame>& want, const char* what) {
    bool ok = got.size() == want.size();
    for (std::size_t i = 0; ok && i < want.size(); ++i) ok = got[i].cluster == want[i].cluster && got[i].frame == want[i].frame;
    if (!ok) {
        std::printf("  %s: got %zu frame(s):", what, got.size());
        for (const T28Frame& f : got) { std::printf(" [%04X", f.cluster); for (std::uint8_t b : f.frame) std::printf(" %02X", b); std::printf("]"); }
        std::printf("\n");
    }
    check(ok, what);
    return ok;
}
// 0xE1 {hue u16, saturation u16 (0..1000), brightness u16 (0..1000)} and tuyaRgbMode {enable}, as the hub frames them (control byte 0x01).
T28Frame t28_e1(std::uint16_t hue, std::uint16_t sat, std::uint16_t bri) {
    return {0x0300, {0x01, 0x00, 0xE1, std::uint8_t(hue & 0xFF), std::uint8_t(hue >> 8), std::uint8_t(sat & 0xFF), std::uint8_t(sat >> 8),
                     std::uint8_t(bri & 0xFF), std::uint8_t(bri >> 8)}};
}
T28Frame t28_rgb(std::uint8_t enable) { return {0x0300, {0x01, 0x00, 0xF0, enable}}; }

void t28_wz5_one_message() {
    const PreparedDefinition* d = resolve("TS0505B", "_TZB210_3zfp8mki");
    if (!d) { check(false, "t28_tuya_lights: WZ5_dim_2 resolves (one message)"); return; }
    const KeyValue bri100{"brightness", uval(100)}, hs{"color_hs", str("120,50")}, hex{"color_hex", str("#00FF00")}, bri200{"brightness", uval(200)};
    // z2m {brightness: 100, color: {h: 120, s: 50}}: [tuyaRgbMode 1, 0xE1 {brightness 394, hue 120, saturation 500}] on a fresh device and from white
    // (state color_mode color_temp); from colour (state hs) the 0xE1 alone. 100 / 254 * 1000 = 394.
    for (int order = 0; order < 2; ++order) {
        const std::vector<KeyValue> msg = order == 0 ? std::vector<KeyValue>{bri100, hs} : std::vector<KeyValue>{hs, bri100};
        const char* o = order == 0 ? "brightness first" : "colour first";
        char what[200];
        {
            RuntimeStore<1> st{};
            std::snprintf(what, sizeof what, "t28_tuya_lights: WZ5_dim_2 fresh device, brightness + color_hs in one message (%s): tuyaRgbMode {1}, one 0xE1", o);
            t28_frames_are(t28_send(*d, t28_ctx(st), msg), {t28_rgb(1), t28_e1(120, 500, 394)}, what);
        }
        {
            RuntimeStore<1> st{};
            RuntimeContext& ctx = t28_ctx(st);
            check(encode_n(*d, "color_temp", uval(300), ctx, 0).ok, "t28_tuya_lights: WZ5_dim_2 one message: put the light in white mode");
            std::snprintf(what, sizeof what, "t28_tuya_lights: WZ5_dim_2 from white, brightness + color_hs in one message (%s): tuyaRgbMode {1}, one 0xE1", o);
            t28_frames_are(t28_send(*d, ctx, msg), {t28_rgb(1), t28_e1(120, 500, 394)}, what);
            // Now in colour mode: the same message is the 0xE1 alone.
            std::snprintf(what, sizeof what, "t28_tuya_lights: WZ5_dim_2 from colour, brightness + color_hs in one message (%s): one 0xE1, no tuyaRgbMode", o);
            t28_frames_are(t28_send(*d, ctx, msg), {t28_e1(120, 500, 394)}, what);
        }
    }
    // The other colour keys: z2m {brightness: 200, color: {hex: "#00FF00"}} from white = [tuyaRgbMode 1, 0xE1 {brightness 787, hue 120, saturation 1000}].
    for (int order = 0; order < 2; ++order) {
        const std::vector<KeyValue> msg = order == 0 ? std::vector<KeyValue>{bri200, hex} : std::vector<KeyValue>{hex, bri200};
        RuntimeStore<1> st{};
        RuntimeContext& ctx = t28_ctx(st);
        check(encode_n(*d, "color_temp", uval(300), ctx, 0).ok, "t28_tuya_lights: WZ5_dim_2 one message: put the light in white mode (hex)");
        t28_frames_are(t28_send(*d, ctx, msg), {t28_rgb(1), t28_e1(120, 1000, 787)},
                       order == 0 ? "t28_tuya_lights: WZ5_dim_2 brightness + color_hex in one message (brightness first)"
                                  : "t28_tuya_lights: WZ5_dim_2 brightness + color_hex in one message (colour first)");
    }
    // The state afterwards is the message's: colour mode, hue 120, saturation 50 %, brightness 100: the next brightness write is a 0xE1 with them.
    {
        RuntimeStore<1> st{};
        RuntimeContext& ctx = t28_ctx(st);
        t28_send(*d, ctx, {bri100, hs});
        t28_frames_are(t28_send(*d, ctx, {bri200}), {t28_e1(120, 500, 787)}, "t28_tuya_lights: WZ5_dim_2 after a brightness + colour message the kept colour is the message's");
    }
    // A colour that does not parse is not the message's colour: the brightness goes out on its own, as z2m would refuse the colour.
    {
        RuntimeStore<1> st{};
        const KeyValue bad{"color_hs", str("nonsense")};
        const std::vector<T28Frame> f = t28_send(*d, t28_ctx(st), {bri100, bad});
        check(f.size() == 2 && f[0].frame == t28_rgb(0).frame && f[1].cluster == 0x0008 && f[1].frame.size() == 8 && f[1].frame[2] == 0x00 && f[1].frame[3] == 100,
              "t28_tuya_lights: WZ5_dim_2 brightness + an unreadable colour: the brightness alone (tuyaRgbMode {0}, moveToLevel)");
    }
    // Brightness + color_temp stays the white path: [tuyaRgbMode 0, moveToLevel 100, moveToColorTemp 300] on a fresh device (z2m vector).
    {
        RuntimeStore<1> st{};
        const KeyValue ct{"color_temp", uval(300)};
        const std::vector<T28Frame> f = t28_send(*d, t28_ctx(st), {bri100, ct});
        check(f.size() == 3 && f[0].frame == t28_rgb(0).frame && f[1].cluster == 0x0008 && f[1].frame[3] == 100 && f[2].cluster == 0x0300 && f[2].frame[2] == 0x0A,
              "t28_tuya_lights: WZ5_dim_2 brightness + color_temp is still tuyaRgbMode {0}, level, colour temperature");
    }
}

void t28_tuya_lights() {
    t28_lights();
    t28_ts0504b_white();
    t28_wz5();
    t28_wz5_one_message();
}

// ── Task 29: dimmer modules, TYZS1L, CSP051 / 052, TS0901 ───────────
const PreparedDefinition* t29_def(const char* label, const char* zm, const char* manu) {
    const PreparedDefinition* d = resolve(zm, manu);
    char what[160];
    std::snprintf(what, sizeof what, "t29_dimmer_modules: %s resolves (%s / %s)", label, zm, manu ? manu : "-");
    check(d != nullptr, what);
    return d;
}
void t29_exposes(const char* label, const PreparedDefinition* d, const std::vector<T28Ex>& want, const std::vector<const char*>& absent) {
    if (!d) return;
    char what[200];
    for (const T28Ex& w : want) {
        const Expose* x = find_expose(*d, w.name);
        std::snprintf(what, sizeof what, "t29_dimmer_modules: %s exposes %s", label, w.name);
        check(x != nullptr, what);
        if (!x) continue;
        std::snprintf(what, sizeof what, "t29_dimmer_modules: %s %s type / access as z2m", label, w.name);
        check(x->type == w.type && x->access == w.access, what);
        if (w.hi > w.lo) {
            std::snprintf(what, sizeof what, "t29_dimmer_modules: %s %s range %d..%d", label, w.name, w.lo, w.hi);
            check(x->value_min == w.lo && x->value_max == w.hi, what);
        }
        if (!w.values.empty()) {
            bool same = x->enum_count == w.values.size();
            for (std::size_t i = 0; same && i < w.values.size(); ++i) same = std::strcmp(x->enum_values[i], w.values[i]) == 0;
            std::snprintf(what, sizeof what, "t29_dimmer_modules: %s %s values as z2m", label, w.name);
            check(same, what);
        }
    }
    for (const char* a : absent) {
        std::snprintf(what, sizeof what, "t29_dimmer_modules: %s has no %s expose (z2m has none)", label, a);
        check(find_expose(*d, a) == nullptr, what);
    }
}
// An attribute report (command 0x0A) from endpoint `ep`.
DispatchResult t29_rep(const PreparedDefinition& d, std::uint8_t ep, std::uint16_t cluster, std::uint16_t attr, std::uint8_t type,
                       std::initializer_list<std::uint8_t> v) {
    Bytes f = {0x18, ++g_t27_tsn, 0x0A, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type};
    f.insert(f.end(), v.begin(), v.end());
    return t19_send(d, cluster, ep, f, test_ctx());
}
bool t29_wire(const Enc& e, std::uint16_t cluster, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.cluster == cluster && e.frame == want;
    if (!ok) { std::printf("  %s: got %s cluster %04X:", what, e.ok ? "" : "(refused)", e.cluster); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
bool t29_wire(const Enc3& e, std::uint16_t cluster, const Bytes& want, const char* what) {
    const bool ok = e.ok && e.cluster == cluster && e.frame == want;
    if (!ok) { std::printf("  %s: got %s cluster %04X:", what, e.ok ? "" : "(refused)", e.cluster); print_frame(e.frame); }
    check(ok, what);
    return ok;
}
std::string t29_msg(const char* label, const char* what) { return std::string("t29_dimmer_modules: ") + label + " " + what; }

// m.light's writers (z2m vectors "toZigbee state / brightness / effect / brightness_move / brightness_step on the dimmer modules").
void t29_light_writes(const char* label, const PreparedDefinition* d, bool with_effect = true) {
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    t29_wire(encode(*d, "state", str("ON"), ctx), 0x0006, {0x11, 0x00, 0x01}, t29_msg(label, "state ON -> genOnOff on").c_str());
    t29_wire(encode(*d, "state", str("OFF"), ctx), 0x0006, {0x11, 0x00, 0x00}, t29_msg(label, "state OFF -> genOnOff off").c_str());
    t29_wire(encode(*d, "brightness", uval(100), ctx), 0x0008, {0x11, 0x00, 0x04, 100, 0, 0, 0, 0}, t29_msg(label, "brightness 100 -> moveToLevelWithOnOff").c_str());
    if (with_effect)
        t29_wire(encode(*d, "effect", str("blink"), ctx), 0x0003, {0x11, 0x00, 0x40, 0x00, 0x00}, t29_msg(label, "effect blink -> genIdentify triggerEffect {0, 0}").c_str());
    // z2m light_brightness_move: movemode = value > 0 ? 0 : 1, rate = |value|, options 0 / 0; light_brightness_step: stepmode likewise, stepsize, transtime 0, options 0 / 0.
    t29_wire(encode(*d, "brightness_move", ival(20), ctx), 0x0008, {0x11, 0x00, 0x01, 0, 20, 0, 0}, t29_msg(label, "brightness_move 20 -> move {up, 20}").c_str());
    t29_wire(encode(*d, "brightness_move", ival(-20), ctx), 0x0008, {0x11, 0x00, 0x01, 1, 20, 0, 0}, t29_msg(label, "brightness_move -20 -> move {down, 20}").c_str());
    t29_wire(encode(*d, "brightness_step", ival(20), ctx), 0x0008, {0x11, 0x00, 0x02, 0, 20, 0, 0, 0, 0}, t29_msg(label, "brightness_step 20 -> step {up, 20}").c_str());
    t29_wire(encode(*d, "brightness_step", ival(-20), ctx), 0x0008, {0x11, 0x00, 0x02, 1, 20, 0, 0, 0, 0}, t29_msg(label, "brightness_step -20 -> step {down, 20}").c_str());
}

// genLevelCtrl 0xFC00 = min << 8 | 0xFF (u16, no default response): z2m min_brightness_attribute writes `parseInt(hex(min) + "ff", 16)`.
void t29_min_brightness_writes(const char* label, const PreparedDefinition* d) {
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    t29_wire(encode(*d, "min_brightness", uval(1), ctx), 0x0008, {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21, 0xFF, 0x01}, t29_msg(label, "min_brightness 1 -> 0xFC00 = 0x01FF").c_str());
    t29_wire(encode(*d, "min_brightness", uval(5), ctx), 0x0008, {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21, 0xFF, 0x05}, t29_msg(label, "min_brightness 5 -> 0xFC00 = 0x05FF").c_str());
    t29_wire(encode(*d, "min_brightness", uval(16), ctx), 0x0008, {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21, 0xFF, 0x10}, t29_msg(label, "min_brightness 16 -> 0xFC00 = 0x10FF").c_str());
    t29_wire(encode(*d, "min_brightness", uval(100), ctx), 0x0008, {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21, 0xFF, 0x64}, t29_msg(label, "min_brightness 100 -> 0xFC00 = 0x64FF").c_str());
    t29_wire(encode(*d, "min_brightness", uval(255), ctx), 0x0008, {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21, 0xFF, 0xFF}, t29_msg(label, "min_brightness 255 -> 0xFC00 = 0xFFFF").c_str());
}

// ── TS1101 dimmer modules ──
void t29_ts1101() {
    const std::vector<T28Ex> ex1 = {
        kT28State, kT28Bri, {"min_brightness", ExposeType::Numeric, Access::StateSet, 1, 255, {}},
        {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd};
    // 1ch: tuyaLight({minBrightness: "attribute"}) (tuya.ts:14664). Was the battery-switch stub (state / battery / voltage).
    const PreparedDefinition* d1 = t29_def("TS1101 1ch", "TS1101", "_TZ3000_xfs39dbf");
    t29_exposes("TS1101 1ch", d1, ex1, {"battery", "voltage", "power_on_behavior", "color_temp"});
    if (d1) {
        // The oracle's order: light (state, brightness, min_brightness), effect, do_not_disturb.
        check(d1->exposes_count == 5, "t29_dimmer_modules: TS1101 1ch has exactly the five exposes of z2m");
        check(d1->endpoint_map_count == 0, "t29_dimmer_modules: TS1101 1ch has no endpoint map");
        // Decode: onOff, currentLevel (fz.on_off, fz.brightness), tuyaFz.brightness 0xF000 = mapNumberRange(v, 0, 1000, 0, 255), min_brightness_attribute.
        check(b_is(t29_rep(*d1, 1, 0x0006, 0x0000, 0x10, {1}), "state", true), "t29_dimmer_modules: TS1101 1ch onOff 1 -> state true");
        check(i_of(t29_rep(*d1, 1, 0x0008, 0x0000, 0x20, {200}), "brightness", 200), "t29_dimmer_modules: TS1101 1ch currentLevel 200 -> brightness 200");
        check(i_of(t29_rep(*d1, 1, 0x0008, 0xF000, 0x21, {0xF4, 0x01}), "brightness", 128), "t29_dimmer_modules: TS1101 1ch 0xF000 = 500 -> brightness 128");
        check(i_of(t29_rep(*d1, 1, 0x0008, 0xF000, 0x21, {0x00, 0x00}), "brightness", 0), "t29_dimmer_modules: TS1101 1ch 0xF000 = 0 -> brightness 0");
        // z2m min_brightness_attribute reads the first two hex digits of the value: 0x10FF -> 16, 0xFFFF -> 255, 0x00FF -> 255 (z2m's own quirk: a minimum below 16 reads
        // wrong there, 0x05FF = 95; the high byte is the minimum, so 5 here).
        check(i_of(t29_rep(*d1, 1, 0x0008, 0xFC00, 0x21, {0xFF, 0x10}), "min_brightness", 16), "t29_dimmer_modules: TS1101 1ch 0xFC00 = 0x10FF -> min_brightness 16");
        check(i_of(t29_rep(*d1, 1, 0x0008, 0xFC00, 0x21, {0xFF, 0xFF}), "min_brightness", 255), "t29_dimmer_modules: TS1101 1ch 0xFC00 = 0xFFFF -> min_brightness 255");
        check(i_of(t29_rep(*d1, 1, 0x0008, 0xFC00, 0x21, {0xFF, 0x05}), "min_brightness", 5), "t29_dimmer_modules: TS1101 1ch 0xFC00 = 0x05FF -> min_brightness 5 (the high byte; z2m reads 95)");
        check(!has(t29_rep(*d1, 1, 0x0001, 0x0021, 0x20, {200}), "battery"), "t29_dimmer_modules: TS1101 1ch decodes no battery (mains dimmer module)");
        t29_light_writes("TS1101 1ch", d1);
        t29_min_brightness_writes("TS1101 1ch", d1);
        t29_wire(encode(*d1, "do_not_disturb", bval(true), test_ctx()), 0x0300, {0x11, 0x00, 0xFA, 0x01}, "t29_dimmer_modules: TS1101 1ch do_not_disturb true -> lightingColorCtrl 0xFA {1}");
        // z2m configure: nothing (no tuyaBase, no configureReporting; the module lists no lightingColorCtrl: oracle `[]`) and no binds.
        T28Cfg c;
        check(t28_configure(*d1, c) && c.binds.empty() && c.reports.empty() && c.reads.empty() && d1->bindings_count == 0 && d1->reports_count == 0,
              "t29_dimmer_modules: TS1101 1ch configure sends nothing (z2m: no bind, no reporting, no magic packet)");
    }

    // 2ch: m.deviceEndpoints {l1: 1, l2: 2} + tuyaLight({minBrightness: "attribute", endpointNames, configureReporting: true}) + configureMagicPacket (tuya.ts:14671).
    const std::vector<T28Ex> ex2 = {
        {"state_l1", ExposeType::Binary, Access::StateSet, 0, 0, {}}, {"brightness_l1", ExposeType::Numeric, Access::StateSet, 0, 254, {}},
        {"min_brightness_l1", ExposeType::Numeric, Access::StateSet, 1, 255, {}},
        {"state_l2", ExposeType::Binary, Access::StateSet, 0, 0, {}}, {"brightness_l2", ExposeType::Numeric, Access::StateSet, 0, 254, {}},
        {"min_brightness_l2", ExposeType::Numeric, Access::StateSet, 1, 255, {}},
        {"effect_l1", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, {"effect_l2", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd};
    const PreparedDefinition* d2 = t29_def("TS1101 2ch", "TS1101", "_TZ3000_7ysdnebc");
    t29_exposes("TS1101 2ch", d2, ex2, {"state", "brightness", "min_brightness", "effect", "battery", "voltage"});
    if (d2) {
        check(d2->exposes_count == 9, "t29_dimmer_modules: TS1101 2ch has exactly the nine exposes of z2m");
        check(d2->endpoint_map_count == 2 && d2->endpoint_map[0].endpoint == 1 && std::strcmp(d2->endpoint_map[0].label, "l1") == 0 &&
              d2->endpoint_map[1].endpoint == 2 && std::strcmp(d2->endpoint_map[1].label, "l2") == 0,
              "t29_dimmer_modules: TS1101 2ch endpoint map {l1: 1, l2: 2}");
        // Endpoint 2 has its own channel: every key carries the suffix of the endpoint the report came from.
        check(b_is(t29_rep(*d2, 2, 0x0006, 0x0000, 0x10, {1}), "state_l2", true), "t29_dimmer_modules: TS1101 2ch onOff on endpoint 2 -> state_l2 true");
        check(b_is(t29_rep(*d2, 1, 0x0006, 0x0000, 0x10, {0}), "state_l1", false), "t29_dimmer_modules: TS1101 2ch onOff on endpoint 1 -> state_l1 false");
        check(i_of(t29_rep(*d2, 2, 0x0008, 0x0000, 0x20, {100}), "brightness_l2", 100), "t29_dimmer_modules: TS1101 2ch currentLevel on endpoint 2 -> brightness_l2 100");
        check(i_of(t29_rep(*d2, 2, 0x0008, 0xF000, 0x21, {0xF4, 0x01}), "brightness_l2", 128), "t29_dimmer_modules: TS1101 2ch 0xF000 = 500 on endpoint 2 -> brightness_l2 128");
        check(i_of(t29_rep(*d2, 1, 0x0008, 0xF000, 0x21, {0xF4, 0x01}), "brightness_l1", 128), "t29_dimmer_modules: TS1101 2ch 0xF000 = 500 on endpoint 1 -> brightness_l1 128");
        check(i_of(t29_rep(*d2, 1, 0x0008, 0xFC00, 0x21, {0xFF, 0x10}), "min_brightness_l1", 16), "t29_dimmer_modules: TS1101 2ch 0xFC00 on endpoint 1 -> min_brightness_l1 16");
        check(i_of(t29_rep(*d2, 2, 0x0008, 0xFC00, 0x21, {0xFF, 0x1F}), "min_brightness_l2", 31), "t29_dimmer_modules: TS1101 2ch 0xFC00 = 0x1FFF on endpoint 2 -> min_brightness_l2 31");
        t29_light_writes("TS1101 2ch", d2);
        t29_min_brightness_writes("TS1101 2ch", d2);
        // configure: z2m reads the magic packet, then per cluster and per endpoint bind + report + read (setupAttributes): onOff {0, 65000, 1}, currentLevel {5, 65000, 1}.
        T28Cfg c;
        const bool ok = t28_configure(*d2, c);
        check(ok && c.binds == std::vector<std::uint16_t>({0x0006, 0x0008, 0x0006, 0x0008}),
              "t29_dimmer_modules: TS1101 2ch binds genOnOff and genLevelCtrl on both endpoints");
        check(c.reports.size() == 4 && c.reports[0].cluster == 0x0006 && c.reports[0].attr == 0x0000 && c.reports[0].min == 0 && c.reports[0].max == 65000 && c.reports[0].change == 1 &&
              c.reports[1].cluster == 0x0008 && c.reports[1].attr == 0x0000 && c.reports[1].min == 5 && c.reports[1].max == 65000 && c.reports[1].change == 1 &&
              c.reports[2].cluster == 0x0006 && c.reports[3].cluster == 0x0008,
              "t29_dimmer_modules: TS1101 2ch reports onOff {0, 65000, 1} and currentLevel {5, 65000, 1} on both endpoints");
        bool reads_onoff = false, reads_level = false, magic = false;
        for (const T28Cfg::Rd& r : c.reads) {
            reads_onoff |= r.cluster == 0x0006 && r.attrs == Bytes{0x00, 0x00};
            reads_level |= r.cluster == 0x0008 && r.attrs == Bytes{0x00, 0x00};
            magic |= r.cluster == 0x0000 && r.attrs == kT28Magic;
        }
        check(reads_onoff && reads_level, "t29_dimmer_modules: TS1101 2ch reads onOff and currentLevel after the reports (setupAttributes read: true)");
        check(magic && c.reads.size() == 5 && c.reads[0].cluster == 0x0000, "t29_dimmer_modules: TS1101 2ch sends the magic packet once, first (z2m configureMagicPacket), then the four reads");
        check(d2->white_labels_count == 1 && std::strcmp(d2->white_labels[0].vendor, "OXT") == 0 && std::strcmp(d2->white_labels[0].model, "SWTZ25") == 0,
              "t29_dimmer_modules: TS1101 2ch keeps the OXT SWTZ25 white label");
    }
}

// ── TS110E dimmers: TS110E_light_onoff_brightness ──
// z2m (lib/tuya.ts:3563-3573) sends genOnOff `on` before light_onoff_brightness when message.state === "ON" or the message has a numeric brightness > 1.
void t29_ts110e_light(const char* label, const PreparedDefinition* d) {
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    const Bytes on = {0x11, 0x00, 0x01};
    auto level = [](std::uint8_t l) { return Bytes{0x11, 0x00, 0x04, l, 0, 0, 0, 0}; };
    struct B { std::uint8_t v; bool before; };
    for (const B b : {B{200, true}, B{2, true}, B{1, false}, B{0, false}}) {
        char w[100];
        std::snprintf(w, sizeof w, "brightness %u: moveToLevelWithOnOff", b.v);
        const Enc3 m = encode_n(*d, "brightness", uval(b.v), ctx, 0);
        t29_wire(m, 0x0008, level(b.v), t29_msg(label, w).c_str());
        std::snprintf(w, sizeof w, "brightness %u: %s", b.v, b.before ? "one frame before" : "no frame before");
        check(m.ok && m.before == (b.before ? 1 : 0) && m.after == 0, t29_msg(label, w).c_str());
        if (b.before) {
            std::snprintf(w, sizeof w, "brightness %u: the frame before is genOnOff on", b.v);
            t29_wire(encode_n(*d, "brightness", uval(b.v), ctx, 1), 0x0006, on, t29_msg(label, w).c_str());
        }
    }
    // state: ON is [on, on] (the extra one and light_onoff_brightness' own), OFF and TOGGLE one frame.
    const Enc3 s_on = encode_n(*d, "state", str("ON"), ctx, 0);
    t29_wire(s_on, 0x0006, on, t29_msg(label, "state ON: genOnOff on").c_str());
    check(s_on.ok && s_on.before == 1, t29_msg(label, "state ON: one more genOnOff on before it (z2m sends two)").c_str());
    t29_wire(encode_n(*d, "state", str("ON"), ctx, 1), 0x0006, on, t29_msg(label, "state ON: the frame before is genOnOff on").c_str());
    const Enc3 s_off = encode_n(*d, "state", str("OFF"), ctx, 0);
    t29_wire(s_off, 0x0006, {0x11, 0x00, 0x00}, t29_msg(label, "state OFF: genOnOff off").c_str());
    check(s_off.ok && s_off.before == 0, t29_msg(label, "state OFF: nothing before it").c_str());
    const Enc3 s_tog = encode_n(*d, "state", str("TOGGLE"), ctx, 0);
    t29_wire(s_tog, 0x0006, {0x11, 0x00, 0x02}, t29_msg(label, "state TOGGLE: genOnOff toggle").c_str());
    check(s_tog.ok && s_tog.before == 0, t29_msg(label, "state TOGGLE: nothing before it").c_str());
    // One message, both keys (z2m vectors "TS110E_light_onoff_brightness"): the extra `on` goes once, whichever key comes first.
    const KeyValue st_on{"state", str("ON")}, st_off{"state", str("OFF")}, b200{"brightness", uval(200)}, b1{"brightness", uval(1)}, b100{"brightness", uval(100)};
    const T28Frame f_on{0x0006, on}, f_off{0x0006, {0x11, 0x00, 0x00}};
    t28_frames_are(t28_send(*d, ctx, {st_on, b200}), {f_on, {0x0008, level(200)}}, t29_msg(label, "{state ON, brightness 200}: [on, level 200]").c_str());
    t28_frames_are(t28_send(*d, ctx, {b200, st_on}), {f_on, {0x0008, level(200)}}, t29_msg(label, "{brightness 200, state ON}: [on, level 200]").c_str());
    t28_frames_are(t28_send(*d, ctx, {st_off, b200}), {f_on, f_off}, t29_msg(label, "{state OFF, brightness 200}: [on, off] (z2m sends the on first too)").c_str());
    t28_frames_are(t28_send(*d, ctx, {b1, st_on}), {f_on, {0x0008, level(1)}}, t29_msg(label, "{brightness 1, state ON}: [on, level 1]").c_str());
    t28_frames_are(t28_send(*d, ctx, {b100}), {f_on, {0x0008, level(100)}}, t29_msg(label, "{brightness 100}: [on, level 100]").c_str());
    t28_frames_are(t28_send(*d, ctx, {b1}), {{0x0008, level(1)}}, t29_msg(label, "{brightness 1}: [level 1] only").c_str());
    // light_brightness_move / light_brightness_step come with m.light.
    t29_wire(encode(*d, "brightness_move", ival(20), ctx), 0x0008, {0x11, 0x00, 0x01, 0, 20, 0, 0}, t29_msg(label, "brightness_move 20 -> move {up, 20}").c_str());
    t29_wire(encode(*d, "brightness_step", ival(20), ctx), 0x0008, {0x11, 0x00, 0x02, 0, 20, 0, 0, 0, 0}, t29_msg(label, "brightness_step 20 -> step {up, 20}").c_str());
    t29_wire(encode(*d, "brightness_step", ival(-20), ctx), 0x0008, {0x11, 0x00, 0x02, 1, 20, 0, 0, 0, 0}, t29_msg(label, "brightness_step -20 -> step {down, 20}").c_str());
}

void t29_ts110e() {
    // TS110E_1gang_1 (tuya.ts:17960): power_on_behavior, switch_type, min_brightness, max_brightness, light (state, brightness); effect: false.
    const std::vector<T28Ex> ex = {
        {"power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, {"off", "previous", "on"}},
        {"switch_type", ExposeType::Enum, Access::StateSet, 0, 0, {"toggle", "state", "momentary"}},
        {"min_brightness", ExposeType::Numeric, Access::StateSet, 1, 255, {}}, {"max_brightness", ExposeType::Numeric, Access::StateSet, 1, 255, {}},
        kT28State, kT28Bri};
    for (const char* manu : {"_TZ3210_zxbtub8r", "_TZ3210_cyuyd5az"}) {
        char label[40];
        std::snprintf(label, sizeof label, "TS110E_1gang_1 %s", manu);
        const PreparedDefinition* d = t29_def(label, "TS110E", manu);
        t29_exposes(label, d, ex, {"effect", "do_not_disturb", "color_temp"});
        if (!d) continue;
        check(d->exposes_count == 6, t29_msg(label, "has exactly the six exposes of z2m").c_str());
        // tuya.fz.TS110E: 0xFC03 / 0xFC04 (0..1000 -> 1..255), 0xF000 (0..1000 -> 0..255; mapNumberRange rounds).
        check(i_of(t29_rep(*d, 1, 0x0008, 0xFC03, 0x21, {0xF4, 0x01}), "min_brightness", 128), t29_msg(label, "0xFC03 = 500 -> min_brightness 128").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0xFC03, 0x21, {0x00, 0x00}), "min_brightness", 1), t29_msg(label, "0xFC03 = 0 -> min_brightness 1").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0xFC04, 0x21, {0xE8, 0x03}), "max_brightness", 255), t29_msg(label, "0xFC04 = 1000 -> max_brightness 255").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0xFC04, 0x21, {0xF4, 0x01}), "max_brightness", 128), t29_msg(label, "0xFC04 = 500 -> max_brightness 128").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0xF000, 0x21, {0xF4, 0x01}), "brightness", 128), t29_msg(label, "0xF000 = 500 -> brightness 128").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0xF000, 0x21, {0x00, 0x00}), "brightness", 0), t29_msg(label, "0xF000 = 0 -> brightness 0").c_str());
        check(i_of(t29_rep(*d, 1, 0x0008, 0x0000, 0x20, {200}), "brightness", 200), t29_msg(label, "currentLevel 200 -> brightness 200 (fz.brightness)").c_str());
        // tuya.tz.TS110E_options: min_brightness = mapNumberRange(v, 1, 255, 0, 1000) u16 on 0xFC03, max_brightness on 0xFC04.
        RuntimeContext& ctx = test_ctx();
        t29_wire(encode(*d, "min_brightness", uval(128), ctx), 0x0008, {0x10, 0x00, 0x02, 0x03, 0xFC, 0x21, 0xF4, 0x01}, t29_msg(label, "min_brightness 128 -> 0xFC03 = 500").c_str());
        t29_wire(encode(*d, "min_brightness", uval(1), ctx), 0x0008, {0x10, 0x00, 0x02, 0x03, 0xFC, 0x21, 0x00, 0x00}, t29_msg(label, "min_brightness 1 -> 0xFC03 = 0").c_str());
        t29_wire(encode(*d, "max_brightness", uval(255), ctx), 0x0008, {0x10, 0x00, 0x02, 0x04, 0xFC, 0x21, 0xE8, 0x03}, t29_msg(label, "max_brightness 255 -> 0xFC04 = 1000").c_str());
        t29_wire(encode(*d, "switch_type", str("state"), ctx), 0x0008, {0x10, 0x00, 0x02, 0x02, 0xFC, 0x20, 0x02}, t29_msg(label, "switch_type state -> 0xFC02 = 2").c_str());
        t29_ts110e_light(label, d);
        // configure is the magic packet only (z2m configureReporting: false; no colour cluster), unchanged.
        T28Cfg c;
        check(t28_configure(*d, c) && c.binds.empty() && c.reports.empty() && c.reads.size() == 1 && c.reads[0].attrs == kT28Magic,
              t29_msg(label, "configure is the magic packet only (no bind, no reporting)").c_str());
    }
    // TS110E_2gang_1 (tuya.ts:18052): the same light writer per gang, brightness_step added (m.light).
    const PreparedDefinition* g = t29_def("TS110E_2gang_1", "TS110E", "_TZ3210_wdexaypg");
    if (g) {
        t29_ts110e_light("TS110E_2gang_1", g);
        check(find_expose(*g, "min_brightness_l1") && find_expose(*g, "max_brightness_l2") && find_expose(*g, "effect_l2") && g->exposes_count == 13,
              "t29_dimmer_modules: TS110E_2gang_1 exposes are unchanged (thirteen, per gang)");
    }
    // The bare TS110E (no manufacturer pin, not a z2m definition) keeps its writers: state ON is one frame.
    const PreparedDefinition* bare = resolve("TS110E", "_TZ3210_unlisted");
    if (bare) check(encode_n(*bare, "brightness", uval(200), test_ctx(), 0).before == 0, "t29_dimmer_modules: the generic TS110E sends no extra on (not a z2m definition)");
    // EKAC-T3096Z: DP2 / DP8 scaled and the magic packet since Tasks 11 / 13; only the model name is left (Task 32).
    const PreparedDefinition* ek = t29_def("EKAC-T3096Z", "TS110E", "_TZE200_ubgdwsnr");
    if (ek) {
        check(i_of(tuya_report(*ek, 2, 0x02, {0x00, 0x00, 0x01, 0xF4}, test_ctx()), "brightness_l1", 127), "t29_dimmer_modules: EKAC-T3096Z DP2 500 -> brightness_l1 127 (scale0_254to0_1000)");
        check(i_of(tuya_report(*ek, 8, 0x02, {0x00, 0x00, 0x03, 0xE8}, test_ctx()), "brightness_l2", 254), "t29_dimmer_modules: EKAC-T3096Z DP8 1000 -> brightness_l2 254");
        Rec r;
        bool resolved = false;
        t11_configure("TS110E", "_TZE200_ubgdwsnr", r, resolved);
        check(resolved && t11_magic_reads(r) == 1, "t29_dimmer_modules: EKAC-T3096Z configure sends the magic packet once (tuyaBase)");
    }
}

// ── TS0503A pin and TYZS1L ──
void t29_tyzs1l() {
    // z2m: TS0503A / _TZ3000_obacbukl is the xy colour light (tuya.ts:8691); every other TS0503A is TYZS1L (:8698, zigbeeModel).
    const PreparedDefinition* xy = t29_def("TS0503A", "TS0503A", "_TZ3000_obacbukl");
    check(is(xy, "TS0503A") && find_expose(*xy, "color_x"), "t29_dimmer_modules: TS0503A / _TZ3000_obacbukl is the xy colour light");
    for (const char* manu : {"_TZ3000_other", "_TZ3000_xxxx", "", "_TZ3000_obacbukl2"}) {
        char what[120];
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TS0503A / \"%s\" is TYZS1L", manu);
        check(is(resolve("TS0503A", manu), "TYZS1L"), what);
    }
    check(is(resolve("TS0503A", nullptr), "TYZS1L"), "t29_dimmer_modules: TS0503A without a manufacturer name is TYZS1L");
    // TYZS1L is registered after the pinned TS0503A, and no other TS0503A manufacturer name is claimed.
    std::size_t at_pin = ~std::size_t{0}, at_tyzs1l = ~std::size_t{0};
    std::size_t i = 0;
    for (const PreparedDefinition* d : registries()) {
        if (is(d, "TS0503A")) at_pin = i;
        if (is(d, "TYZS1L")) at_tyzs1l = i;
        ++i;
    }
    check(at_pin != ~std::size_t{0} && at_tyzs1l != ~std::size_t{0} && at_pin < at_tyzs1l, "t29_dimmer_modules: TYZS1L is registered after the pinned TS0503A");
    check(xy && xy->manufacturer_names_count == 1 && std::strcmp(xy->manufacturer_names[0], "_TZ3000_obacbukl") == 0, "t29_dimmer_modules: TS0503A is pinned to _TZ3000_obacbukl");

    const PreparedDefinition* d = t29_def("TYZS1L", "TS0503A", "_TZ3000_other");
    if (!d) return;
    check(std::strcmp(d->vendor, "Tuya") == 0, "t29_dimmer_modules: TYZS1L vendor Tuya");
    t29_exposes("TYZS1L", d, {kT28State, kT28Bri, {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6}, kT28Dnd},
                {"color_temp", "color_x", "color_y", "color_power_on_behavior", "min_brightness", "power_on_behavior", "battery"});
    check(d->exposes_count == 4, "t29_dimmer_modules: TYZS1L has exactly the four exposes of z2m");
    RuntimeContext& ctx = test_ctx();
    // fz: on_off, brightness, tuyaFz.brightness (0xF000), led_controller (colorTemperature, tuyaBrightness 0xF001, tuyaRgbMode 0xF000).
    check(b_is(t29_rep(*d, 1, 0x0006, 0x0000, 0x10, {1}), "state", true), "t29_dimmer_modules: TYZS1L onOff 1 -> state true");
    check(i_of(t29_rep(*d, 1, 0x0008, 0xF000, 0x21, {0xF4, 0x01}), "brightness", 128), "t29_dimmer_modules: TYZS1L genLevelCtrl 0xF000 = 500 -> brightness 128");
    check(i_of(t29_rep(*d, 1, 0x0300, 0xF001, 0x20, {120}), "brightness", 120), "t29_dimmer_modules: TYZS1L lightingColorCtrl tuyaBrightness 120 -> brightness 120 (led_controller)");
    check(s_is(t29_rep(*d, 1, 0x0300, 0xF000, 0x20, {1}), "color_mode", "hs"), "t29_dimmer_modules: TYZS1L tuyaRgbMode 1 -> color_mode hs");
    check(s_is(t29_rep(*d, 1, 0x0300, 0xF000, 0x20, {0}), "color_mode", "color_temp"), "t29_dimmer_modules: TYZS1L tuyaRgbMode 0 -> color_mode color_temp");
    check(i_of(t29_rep(*d, 1, 0x0300, 0x0007, 0x21, {0x2C, 0x01}), "color_temp", 300), "t29_dimmer_modules: TYZS1L colorTemperature 300 -> color_temp 300");
    // tuya.tz.led_controller state: ON (anything but "off", TOGGLE included) = moveToLevelWithOnOff {255, 0}, OFF = offWithEffect {1, 1}.
    const Bytes full = {0x11, 0x00, 0x04, 0xFF, 0, 0, 0, 0}, off_fx = {0x11, 0x00, 0x40, 0x01, 0x01};
    for (const char* v : {"ON", "on", "TOGGLE"}) {
        char what[100];
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TYZS1L state %s -> moveToLevelWithOnOff 255", v);
        t29_wire(encode(*d, "state", str(v), ctx), 0x0008, full, what);
    }
    t29_wire(encode(*d, "state", bval(true), ctx), 0x0008, full, "t29_dimmer_modules: TYZS1L state true -> moveToLevelWithOnOff 255");
    for (const char* v : {"OFF", "off"}) {
        char what[100];
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TYZS1L state %s -> offWithEffect {1, 1}", v);
        t29_wire(encode(*d, "state", str(v), ctx), 0x0006, off_fx, what);
    }
    t29_wire(encode(*d, "state", bval(false), ctx), 0x0006, off_fx, "t29_dimmer_modules: TYZS1L state false -> offWithEffect {1, 1}");
    // m.light's brightness (light_onoff_brightness: 255 is sent as 254), effect, do_not_disturb, brightness_move / step.
    t29_wire(encode(*d, "brightness", uval(100), ctx), 0x0008, {0x11, 0x00, 0x04, 100, 0, 0, 0, 0}, "t29_dimmer_modules: TYZS1L brightness 100 -> moveToLevelWithOnOff 100");
    t29_wire(encode(*d, "brightness", uval(255), ctx), 0x0008, {0x11, 0x00, 0x04, 254, 0, 0, 0, 0}, "t29_dimmer_modules: TYZS1L brightness 255 -> moveToLevelWithOnOff 254");
    t29_wire(encode(*d, "effect", str("okay"), ctx), 0x0003, {0x11, 0x00, 0x40, 0x02, 0x00}, "t29_dimmer_modules: TYZS1L effect okay -> triggerEffect {2, 0}");
    t29_wire(encode(*d, "do_not_disturb", bval(true), ctx), 0x0300, {0x11, 0x00, 0xFA, 0x01}, "t29_dimmer_modules: TYZS1L do_not_disturb true -> 0xFA {1}");
    t29_wire(encode(*d, "brightness_step", ival(20), ctx), 0x0008, {0x11, 0x00, 0x02, 0, 20, 0, 0, 0, 0}, "t29_dimmer_modules: TYZS1L brightness_step 20");
    // No colour_temp writer, no hue / saturation writer (z2m: "no converter").
    check(!encode(*d, "color_temp", uval(300), ctx).ok && !encode(*d, "hue", uval(100), ctx).ok, "t29_dimmer_modules: TYZS1L has no color_temp / hue writer (z2m has none)");
    // color {h, s} = moveToHue {mapNumberRange(h, 0, 360, 0, 254)} then moveToSaturation {mapNumberRange(s, 0, 100, 0, 254)}, transtime 0 (the hub's key is `color_hs` "h,s").
    struct Hs { const char* text; std::uint8_t hue, sat; };
    for (const Hs h : {Hs{"120,50", 85, 127}, Hs{"0,0", 0, 0}, Hs{"360,100", 254, 254}, Hs{"180,100", 127, 254}}) {
        char what[120];
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TYZS1L color_hs %s -> moveToHue %u, then moveToSaturation %u", h.text, h.hue, h.sat);
        const Enc3 m = encode_n(*d, "color_hs", str(h.text), ctx, 0);
        t29_wire(m, 0x0300, {0x11, 0x00, 0x00, h.hue, 0, 0, 0, 0, 0}, what);
        check(m.ok && m.before == 0 && m.after == 1, "t29_dimmer_modules: TYZS1L color_hs is two frames (hue, then saturation)");
        t29_wire(encode_n(*d, "color_hs", str(h.text), ctx, 1), 0x0300, {0x11, 0x00, 0x03, h.sat, 0, 0, 0, 0}, "t29_dimmer_modules: TYZS1L color_hs second frame is moveToSaturation");
    }
    check(!encode(*d, "color_hs", str("nonsense"), ctx).ok && !encode(*d, "color_hs", str("361,10"), ctx).ok && !encode(*d, "color_hs", str("10,101"), ctx).ok,
          "t29_dimmer_modules: TYZS1L color_hs refuses a text that is no \"h,s\" in 0..360 / 0..100");
    // configure (m.light -> light.ts): the colour attribute reads, no bind, no reporting, no magic packet (no tuyaBase).
    T28Cfg c;
    check(t28_configure(*d, c) && c.binds.empty() && c.reports.empty() && c.reads.size() == 2 && t28_colour_reads(c, 0), "t29_dimmer_modules: TYZS1L configure reads the colour attributes only");
}

// ── CSP051 / CSP052: brightness_step ──
void t29_csp() {
    const PreparedDefinition* c1 = t29_def("CSP051", "TS110F", "_TZ3000_estfrmup");
    const PreparedDefinition* c1b = t29_def("CSP051 (Lonsonho)", "TS110F", "_TZ3000_ktuoyvt5");
    const PreparedDefinition* c2 = t29_def("CSP052", "TS110F", "_TZ3000_hexqj6ls");
    for (const PreparedDefinition* d : {c1, c1b, c2}) {
        if (!d) continue;
        const char* label = d == c2 ? "CSP052" : "CSP051";
        t29_light_writes(label, d);
        check(find_expose(*d, "brightness_step") == nullptr && find_expose(*d, "brightness_move") == nullptr, t29_msg(label, "brightness_move / brightness_step are writers without an expose (as z2m)").c_str());
    }
    if (c1) t29_wire(encode(*c1, "power_on_behavior", str("previous"), test_ctx()), 0x0006, {0x10, 0x00, 0x02, 0x03, 0x40, 0x30, 0xFF}, "t29_dimmer_modules: CSP051 power_on_behavior previous is still written");
}

// ── TS0901 (m.battery() + m.light()) ──
void t29_ts0901() {
    const PreparedDefinition* d = t29_def("TS0901", "TS0901", nullptr);
    if (!d) return;
    t29_exposes("TS0901", d, {kT28State, kT28Bri, {"effect", ExposeType::Enum, Access::Set, 0, 0, kT28Eff6},
                              {"power_on_behavior", ExposeType::Enum, Access::StateSet, 0, 0, kT28Pob4}}, {"action"});
    // The old `action` row (a genOnOff command from the device) is gone: the command publishes nothing, as fz.on_off in z2m.
    check(!has(zcl(*d, 0x0006, {0x01, 0x30, 0x01}, test_ctx()), "action"), "t29_dimmer_modules: TS0901 genOnOff command on is no `action`");
    check(!has(zcl(*d, 0x0006, {0x01, 0x31, 0x00}, test_ctx()), "action"), "t29_dimmer_modules: TS0901 genOnOff command off is no `action`");
    check(b_is(t29_rep(*d, 1, 0x0006, 0x0000, 0x10, {1}), "state", true), "t29_dimmer_modules: TS0901 onOff 1 -> state true");
    check(i_of(t29_rep(*d, 1, 0x0008, 0x0000, 0x20, {100}), "brightness", 100), "t29_dimmer_modules: TS0901 currentLevel 100 -> brightness 100");
    // fz.power_on_behavior (genOnOff startUpOnOff 0x4003): {0 off, 1 on, 2 toggle, 255 previous}.
    struct P { std::uint8_t raw; const char* word; };
    for (const P p : {P{0, "off"}, P{1, "on"}, P{2, "toggle"}, P{255, "previous"}}) {
        char what[100];
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TS0901 startUpOnOff %u -> power_on_behavior %s", p.raw, p.word);
        check(s_is(t29_rep(*d, 1, 0x0006, 0x4003, 0x30, {p.raw}), "power_on_behavior", p.word), what);
        std::snprintf(what, sizeof what, "t29_dimmer_modules: TS0901 power_on_behavior %s -> write 0x4003 = %u", p.word, p.raw);
        t29_wire(encode(*d, "power_on_behavior", str(p.word), test_ctx()), 0x0006, {0x10, 0x00, 0x02, 0x03, 0x40, 0x30, p.raw}, what);
    }
    t29_light_writes("TS0901", d);
}

// ── Fix round 1 ──
void t29_fix1_tyzs1l() {
    const PreparedDefinition* d = t29_def("TYZS1L (fix 1)", "TS0503A", "_TZ3000_other");
    if (!d || !is(d, "TYZS1L")) return;
    RuntimeContext& ctx = test_ctx();
    const Bytes off_fx = {0x11, 0x00, 0x40, 0x01, 0x01}, off = {0x11, 0x00, 0x00};
    auto level = [](std::uint8_t l) { return Bytes{0x11, 0x00, 0x04, l, 0, 0, 0, 0}; };
    const T28Frame f_fx{0x0006, off_fx}, f_off{0x0006, off};
    const KeyValue st_off{"state", str("OFF")}, st_off_lc{"state", str("off")}, st_on{"state", str("ON")}, b100{"brightness", uval(100)}, b200{"brightness", uval(200)},
        b1{"brightness", uval(1)}, b0{"brightness", uval(0)}, b300{"brightness", uval(300)};
    // z2m (task-29-z2m-vectors.txt "TYZS1L state + brightness in ONE message"): state = led_controller's offWithEffect, brightness = light_onoff_brightness which sees
    // state "off" and sends genOnOff `off` (brightness 0: moveToLevelWithOnOff 0). Either key order, the light ends off.
    t28_frames_are(t28_send(*d, ctx, {st_off, b100}), {f_fx, f_off}, "t29_dimmer_modules: TYZS1L {state OFF, brightness 100}: [offWithEffect, off]");
    t28_frames_are(t28_send(*d, ctx, {b100, st_off}), {f_off, f_fx}, "t29_dimmer_modules: TYZS1L {brightness 100, state OFF}: [off, offWithEffect], ends off");
    t28_frames_are(t28_send(*d, ctx, {st_off_lc, b200}), {f_fx, f_off}, "t29_dimmer_modules: TYZS1L {state off, brightness 200}: [offWithEffect, off]");
    t28_frames_are(t28_send(*d, ctx, {st_off, b1}), {f_fx, f_off}, "t29_dimmer_modules: TYZS1L {state OFF, brightness 1}: [offWithEffect, off]");
    t28_frames_are(t28_send(*d, ctx, {st_off, b0}), {f_fx, {0x0008, level(0)}}, "t29_dimmer_modules: TYZS1L {state OFF, brightness 0}: [offWithEffect, moveToLevelWithOnOff 0]");
    t28_frames_are(t28_send(*d, ctx, {b0, st_off}), {{0x0008, level(0)}, f_fx}, "t29_dimmer_modules: TYZS1L {brightness 0, state OFF}: [moveToLevelWithOnOff 0, offWithEffect]");
    // A brightness z2m refuses is dropped, the state still goes; the others are as before.
    t28_frames_are(t28_send(*d, ctx, {st_off, b300}), {f_fx}, "t29_dimmer_modules: TYZS1L {state OFF, brightness 300}: the state alone");
    t28_frames_are(t28_send(*d, ctx, {st_on, b100}), {{0x0008, level(255)}, {0x0008, level(100)}}, "t29_dimmer_modules: TYZS1L {state ON, brightness 100}: state converter then brightness converter (z2m calls the same two; its key sort sends [100, 255])");
    t28_frames_are(t28_send(*d, ctx, {st_off}), {f_fx}, "t29_dimmer_modules: TYZS1L {state OFF}: offWithEffect alone");
    t28_frames_are(t28_send(*d, ctx, {b100}), {{0x0008, level(100)}}, "t29_dimmer_modules: TYZS1L {brightness 100}: moveToLevelWithOnOff 100 alone");
    // colorloop / stop_colorloop (tz.effect): moveHue {mode, rate 17 / 1, options 0 / 0}; the expose keeps the six values.
    t29_wire(encode(*d, "effect", str("colorloop"), ctx), 0x0300, {0x11, 0x00, 0x01, 0x01, 17, 0, 0}, "t29_dimmer_modules: TYZS1L effect colorloop -> moveHue {up, 17}");
    t29_wire(encode(*d, "effect", str("stop_colorloop"), ctx), 0x0300, {0x11, 0x00, 0x01, 0x00, 1, 0, 0}, "t29_dimmer_modules: TYZS1L effect stop_colorloop -> moveHue {stop, 1}");
    t29_wire(encode(*d, "effect", str("blink"), ctx), 0x0003, {0x11, 0x00, 0x40, 0x00, 0x00}, "t29_dimmer_modules: TYZS1L effect blink is still genIdentify");
    const Expose* eff = find_expose(*d, "effect");
    check(eff && eff->enum_count == 6, "t29_dimmer_modules: TYZS1L effect expose keeps the six values");
    // value_as_bool: the numbers 0 / 1 and the words read as on / off; any other number is refused (not "on"); any other word is on, as z2m.
    t29_wire(encode(*d, "state", uval(1), ctx), 0x0008, level(255), "t29_dimmer_modules: TYZS1L state 1 -> on");
    t29_wire(encode(*d, "state", uval(0), ctx), 0x0006, off_fx, "t29_dimmer_modules: TYZS1L state 0 -> off");
    t29_wire(encode(*d, "state", str("0"), ctx), 0x0006, off_fx, "t29_dimmer_modules: TYZS1L state \"0\" -> off (house rule)");
    t29_wire(encode(*d, "state", str("false"), ctx), 0x0006, off_fx, "t29_dimmer_modules: TYZS1L state \"false\" -> off (house rule)");
    check(!encode(*d, "state", uval(5), ctx).ok && !encode(*d, "state", ival(2), ctx).ok && !encode(*d, "state", real(0.5f), ctx).ok,
          "t29_dimmer_modules: TYZS1L state 5 / 2 / 0.5 are refused, not read as on");
}

void t29_fix1_ts0901_battery() {
    const PreparedDefinition* d = t29_def("TS0901 (fix 1)", "TS0901", nullptr);
    if (!d) return;
    // z2m m.battery() (modernExtend.ts:393-520): the expose `battery` only (0..100, diagnostic), fz genPowerCfg, bind genPowerCfg, report
    // batteryPercentageRemaining {1 h, MAX, 10} and a read of it; no voltage.
    t29_exposes("TS0901", d, {{"battery", ExposeType::Numeric, Access::State, 0, 100, {}}}, {"voltage"});
    check(d->exposes_count == 5, "t29_dimmer_modules: TS0901 has the five exposes of z2m (state, brightness, effect, power_on_behavior, battery)");
    check(i_of(t29_rep(*d, 1, 0x0001, 0x0021, 0x20, {200}), "battery", 100), "t29_dimmer_modules: TS0901 batteryPercentageRemaining 200 -> battery 100");
    check(f_of(t29_rep(*d, 1, 0x0001, 0x0021, 0x20, {151}), "battery") == 75.5, "t29_dimmer_modules: TS0901 batteryPercentageRemaining 151 -> battery 75.5");
    T28Cfg c;
    check(t28_configure(*d, c) && c.binds == std::vector<std::uint16_t>({0x0001}), "t29_dimmer_modules: TS0901 binds genPowerCfg only");
    check(c.reports.size() == 1 && c.reports[0].cluster == 0x0001 && c.reports[0].attr == 0x0021 && c.reports[0].min == 3600 && c.reports[0].max == 65000 && c.reports[0].change == 10,
          "t29_dimmer_modules: TS0901 reports batteryPercentageRemaining {3600, 65000, 10} (and no voltage)");
    check(c.reads.size() == 1 && c.reads[0].cluster == 0x0001 && c.reads[0].attrs == Bytes{0x21, 0x00}, "t29_dimmer_modules: TS0901 reads batteryPercentageRemaining after the report, no magic packet");
    // What the hub supplement asks (zhc_adapter_fallback.cpp base_handles_cluster, emit_power_cfg): a bind, a from-zigbee converter on genPowerCfg or an expose named battery /
    // voltage on the definition leaves the cluster to it, so it adds no `voltage`.
    bool binds = false, decodes = false;
    for (std::size_t i = 0; i < d->bindings_count; ++i) binds |= d->bindings[i].cluster_id == 0x0001;
    for (std::size_t i = 0; i < d->from_zigbee_count; ++i) decodes |= d->from_zigbee[i] && d->from_zigbee[i]->cluster && std::strcmp(d->from_zigbee[i]->cluster, "genPowerCfg") == 0;
    check(binds && decodes && find_expose(*d, "battery"), "t29_dimmer_modules: TS0901 handles genPowerCfg itself (bind, decoder, battery expose), so the supplement adds nothing");
}

void t29_fix1_ts110e_bool() {
    // ts110e_is_on reads the state through value_as_bool: true / 1 / the words are ON (one frame before), false / 0 are not.
    const PreparedDefinition* d = t29_def("TS110E_1gang_1 (fix 1)", "TS110E", "_TZ3210_zxbtub8r");
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    check(encode_n(*d, "state", bval(true), ctx, 0).before == 1, "t29_dimmer_modules: TS110E state true sends the extra on");
    check(encode_n(*d, "state", uval(1), ctx, 0).before == 1, "t29_dimmer_modules: TS110E state 1 sends the extra on");
    check(encode_n(*d, "state", str("on"), ctx, 0).before == 1, "t29_dimmer_modules: TS110E state \"on\" sends the extra on");
    const Enc3 f = encode_n(*d, "state", bval(false), ctx, 0);
    check(f.ok && f.before == 0, "t29_dimmer_modules: TS110E state false sends no extra on");
    const Enc3 z = encode_n(*d, "state", uval(0), ctx, 0);
    check(z.ok && z.before == 0, "t29_dimmer_modules: TS110E state 0 sends no extra on");
}

void t29_dimmer_modules() {
    t29_ts1101();
    t29_ts110e();
    t29_tyzs1l();
    t29_csp();
    t29_ts0901();
    t29_fix1_tyzs1l();
    t29_fix1_ts0901_battery();
    t29_fix1_ts110e_bool();
}

// ── Task 30: battery percentage curve, the TS0201 filter, battery reads ──
// Expected values: scripts/t30_z2m_vectors.js (z2m's own converters; task-30-z2m-vectors.txt).
struct T30Attr { std::uint16_t attr; std::uint8_t type; std::uint32_t v; };
constexpr T30Attr t30_v(std::uint32_t x) { return {0x0020, 0x20, x}; }   // batteryVoltage, units of 100 mV
constexpr T30Attr t30_p(std::uint32_t x) { return {0x0021, 0x20, x}; }   // batteryPercentageRemaining, half percent
constexpr T30Attr t30_a(std::uint32_t x) { return {0x003E, 0x1B, x}; }   // batteryAlarmState
struct T30Case { const char* what; std::vector<T30Attr> in; bool read_response; int volt; double batt; int low; };   // volt -1 / batt -1 / low -1: key absent

const PreparedDefinition* t30_def(const char* label, const char* zm, const char* manu) {
    const PreparedDefinition* d = resolve(zm, manu);
    char what[160];
    std::snprintf(what, sizeof what, "t30_battery: %s resolves (%s / %s)", label, zm, manu ? manu : "-");
    check(d != nullptr, what);
    return d;
}
// A genPowerCfg frame carrying the attributes: an attribute report (0x0A) or a read response (0x01, status 0 per record).
DispatchResult t30_send(const PreparedDefinition& d, const std::vector<T30Attr>& attrs, bool read_response) {
    Bytes f = {0x18, ++g_t27_tsn, std::uint8_t(read_response ? 0x01 : 0x0A)};
    for (const T30Attr& a : attrs) {
        f.push_back(std::uint8_t(a.attr & 0xFF)); f.push_back(std::uint8_t(a.attr >> 8));
        if (read_response) f.push_back(0x00);
        f.push_back(a.type);
        for (int i = 0; i < (a.type == 0x1B ? 4 : 1); ++i) f.push_back(std::uint8_t((a.v >> (8 * i)) & 0xFF));
    }
    return t19_send(d, 0x0001, 1, f, test_ctx());
}
void t30_cases(const char* label, const PreparedDefinition* d, const std::vector<T30Case>& cases) {
    if (!d) return;
    for (const T30Case& c : cases) {
        const DispatchResult r = t30_send(*d, c.in, c.read_response);
        char what[200];
        std::snprintf(what, sizeof what, "t30_battery: %s %s: voltage %s", label, c.what, c.volt < 0 ? "absent" : "as z2m");
        check(c.volt < 0 ? !has(r, "voltage") : i_of(r, "voltage", c.volt), what);
        std::snprintf(what, sizeof what, "t30_battery: %s %s: battery %s", label, c.what, c.batt < 0 ? "absent" : "as z2m");
        check(c.batt < 0 ? !has(r, "battery") : f_of(r, "battery") == c.batt, what);
        if (c.low >= 0) {
            std::snprintf(what, sizeof what, "t30_battery: %s %s: battery_low as z2m", label, c.what);
            check(b_is(r, "battery_low", c.low == 1), what);
        }
    }
}
// What the hub supplement asks (zhc_adapter_fallback.cpp base_handles_cluster, emit_power_cfg): a bind, or a from-zigbee converter on
// genPowerCfg (TS0202_2 binds nothing, as z2m), leaves the cluster to the definition, so the supplement adds no second set of reports.
void t30_supplement_off(const char* label, const PreparedDefinition* d) {
    if (!d) return;
    bool binds = false, decodes = false;
    for (std::size_t i = 0; i < d->bindings_count; ++i) binds |= d->bindings[i].cluster_id == 0x0001;
    for (std::size_t i = 0; i < d->from_zigbee_count; ++i) decodes |= d->from_zigbee[i] && d->from_zigbee[i]->cluster && std::strcmp(d->from_zigbee[i]->cluster, "genPowerCfg") == 0;
    char what[160];
    std::snprintf(what, sizeof what, "t30_battery: %s handles genPowerCfg itself (its decoder): the hub supplement stays off", label);
    check(decodes && (binds || std::strcmp(label, "TS0202_2") == 0), what);
}
// configure with a bind hook that refuses ssIasZone (0x0500): z2m binds genPowerCfg only, ZHAC's IAS bind is a trailing optional one.
bool t30_bind_no_ias(std::uint16_t, std::uint8_t, std::uint16_t cl) { g_t28->binds.push_back(cl); return cl != 0x0500; }
bool t30_configure_no_ias(const PreparedDefinition& d, T28Cfg& out) {
    RuntimeContext& ctx = test_ctx();
    ctx.configure_bind = t30_bind_no_ias; ctx.configure_report = t28_report; ctx.configure_read = t28_read;
    g_t28 = &out;
    const bool ok = run_configure(d, ctx);
    g_t28 = nullptr;
    return ok;
}
// The battery reads of a configure (genPowerCfg), in order, each as its attribute-id bytes.
std::vector<Bytes> t30_battery_reads(const T28Cfg& c) {
    std::vector<Bytes> v;
    for (const T28Cfg::Rd& r : c.reads) if (r.cluster == 0x0001) v.push_back(r.attrs);
    return v;
}
std::size_t t30_magic_reads(const T28Cfg& c) {
    std::size_t n = 0;
    for (const T28Cfg::Rd& r : c.reads) n += r.cluster == 0x0000 && r.attrs == kT28Magic;
    return n;
}
// Reports on genPowerCfg: z2m reporting.batteryPercentageRemaining / batteryVoltage = HOUR .. MAX (65000, constants.ts:9), change 0.
bool t30_report_is(const T28Cfg::Rep& r, std::uint16_t attr, std::uint16_t mn, std::uint16_t mx, std::uint32_t change) {
    return r.cluster == 0x0001 && r.attr == attr && r.min == mn && r.max == mx && r.change == change;
}
const Bytes kT30Pct = {0x21, 0x00}, kT30Volt = {0x20, 0x00};

// -- the curve: TS0203, ZG-102ZA --
const std::vector<T30Case> kT30CurveCases = {
    {"voltage 28 (2800 mV)", {t30_v(28)}, false, 2800, 100, -1},
    {"voltage 25 (2500 mV)", {t30_v(25)}, false, 2500, 87, -1},
    {"voltage 20", {t30_v(20)}, false, 2000, 50, -1},
    {"voltage 30", {t30_v(30)}, false, 3000, 100, -1},
    {"voltage 0", {t30_v(0)}, false, 0, 0, -1},
    {"voltage 254", {t30_v(254)}, false, 25400, 100, -1},
    {"voltage 255 is invalid", {t30_v(255)}, false, -1, -1, -1},
    {"voltage 15", {t30_v(15)}, false, 1500, 0, -1},
    {"voltage 18", {t30_v(18)}, false, 1800, 30, -1},
    {"voltage 22", {t30_v(22)}, false, 2200, 67, -1},
    {"voltage 24", {t30_v(24)}, false, 2400, 81, -1},
    {"voltage 27", {t30_v(27)}, false, 2700, 98, -1},
    {"percentage 200 alone publishes nothing", {t30_p(200)}, false, -1, -1, -1},
    {"percentage 151 alone publishes nothing", {t30_p(151)}, false, -1, -1, -1},
    {"percentage 210 alone publishes nothing", {t30_p(210)}, false, -1, -1, -1},
    {"voltage 28 + percentage 200: the percentage is ignored", {t30_v(28), t30_p(200)}, false, 2800, 100, -1},
    {"voltage 25 + percentage 200: the percentage is ignored", {t30_v(25), t30_p(200)}, false, 2500, 87, -1},
    {"voltage 25 + percentage 190", {t30_v(25), t30_p(190)}, false, 2500, 87, -1},
    {"voltage 28 + percentage 151", {t30_v(28), t30_p(151)}, false, 2800, 100, -1},
    {"voltage 28 + alarm state 1", {t30_v(28), t30_a(1)}, false, 2800, 100, 1},
    {"voltage 28 + alarm state 0", {t30_v(28), t30_a(0)}, false, 2800, 100, 0},
    {"read response voltage 25", {t30_v(25)}, true, 2500, 87, -1},
    {"read response voltage 25 + percentage 200", {t30_v(25), t30_p(200)}, true, 2500, 87, -1},
};

// -- fz.battery as it was (the filter's other half, and the defs z2m leaves on plain fz.battery) --
const std::vector<T30Case> kT30PlainCases = {
    {"voltage 28", {t30_v(28)}, false, 2800, -1, -1},
    {"percentage 200", {t30_p(200)}, false, -1, 100, -1},
    {"percentage 151", {t30_p(151)}, false, -1, 75.5, -1},
    {"percentage 255 is invalid", {t30_p(255)}, false, -1, -1, -1},
    {"voltage 25 + percentage 200", {t30_v(25), t30_p(200)}, false, 2500, 100, -1},
    {"voltage 28 + percentage 151", {t30_v(28), t30_p(151)}, false, 2800, 75.5, -1},
    {"read response voltage 25 + percentage 200", {t30_v(25), t30_p(200)}, true, 2500, 100, -1},
};

// -- TS0201_battery (tuya.ts:1912-1927): raw 200 with a voltage under 30 drops the message; nothing else does --
const std::vector<T30Case> kT30FilterCases = {
    {"voltage 28", {t30_v(28)}, false, 2800, -1, -1},
    {"percentage 200 alone", {t30_p(200)}, false, -1, 100, -1},
    {"percentage 151", {t30_p(151)}, false, -1, 75.5, -1},
    {"percentage 254 (no clamp: 127)", {t30_p(254)}, false, -1, 127, -1},
    {"percentage 255 is invalid", {t30_p(255)}, false, -1, -1, -1},
    {"voltage 28 + percentage 200: dropped", {t30_v(28), t30_p(200)}, false, -1, -1, -1},
    {"voltage 25 + percentage 200: dropped", {t30_v(25), t30_p(200)}, false, -1, -1, -1},
    {"voltage 29 + percentage 200: dropped", {t30_v(29), t30_p(200)}, false, -1, -1, -1},
    {"voltage 30 + percentage 200: kept (3.0 V is not under 3.0 V)", {t30_v(30), t30_p(200)}, false, 3000, 100, -1},
    {"voltage 25 + percentage 190: kept", {t30_v(25), t30_p(190)}, false, 2500, 95, -1},
    {"voltage 25 + percentage 201: kept (only 200 is dropped)", {t30_v(25), t30_p(201)}, false, 2500, 100.5, -1},
    {"voltage 28 + percentage 210: kept, 105 % as z2m", {t30_v(28), t30_p(210)}, false, 2800, 105, -1},
    {"voltage 25 + percentage 210: kept, 105 % as z2m", {t30_v(25), t30_p(210)}, false, 2500, 105, -1},
    {"voltage 28 + alarm state 1", {t30_v(28), t30_a(1)}, false, 2800, -1, 1},
    {"read response voltage 25 + percentage 200: dropped", {t30_v(25), t30_p(200)}, true, -1, -1, -1},
    {"read response voltage 25", {t30_v(25)}, true, 2500, -1, -1},
};
// WSD500A: the filter, then the curve (meta.battery 3V_1500_2800).
const std::vector<T30Case> kT30FilterCurveCases = {
    {"voltage 28", {t30_v(28)}, false, 2800, 100, -1},
    {"voltage 25", {t30_v(25)}, false, 2500, 87, -1},
    {"voltage 20", {t30_v(20)}, false, 2000, 50, -1},
    {"voltage 18", {t30_v(18)}, false, 1800, 30, -1},
    {"voltage 15", {t30_v(15)}, false, 1500, 0, -1},
    {"voltage 255 is invalid", {t30_v(255)}, false, -1, -1, -1},
    {"percentage 200 alone publishes nothing", {t30_p(200)}, false, -1, -1, -1},
    {"percentage 151 alone publishes nothing", {t30_p(151)}, false, -1, -1, -1},
    {"voltage 28 + percentage 200: dropped", {t30_v(28), t30_p(200)}, false, -1, -1, -1},
    {"voltage 25 + percentage 200: dropped", {t30_v(25), t30_p(200)}, false, -1, -1, -1},
    {"voltage 29 + percentage 200: dropped", {t30_v(29), t30_p(200)}, false, -1, -1, -1},
    {"voltage 30 + percentage 200: kept", {t30_v(30), t30_p(200)}, false, 3000, 100, -1},
    {"voltage 25 + percentage 190: kept, the percentage is ignored", {t30_v(25), t30_p(190)}, false, 2500, 87, -1},
    {"voltage 28 + percentage 210: kept, the percentage is ignored", {t30_v(28), t30_p(210)}, false, 2800, 100, -1},
    {"voltage 25 + percentage 201: kept, the percentage is ignored", {t30_v(25), t30_p(201)}, false, 2500, 87, -1},
    {"voltage 28 + alarm state 1", {t30_v(28), t30_a(1)}, false, 2800, 100, 1},
    {"read response voltage 25 + percentage 200: dropped", {t30_v(25), t30_p(200)}, true, -1, -1, -1},
    {"read response voltage 25", {t30_v(25)}, true, 2500, 87, -1},
};
// IH-K009: TS0201_battery + m.battery() (percentage / 2, no voltage). z2m runs both: the dropped message still publishes the percentage.
const std::vector<T30Case> kT30FilterKeepCases = {
    {"voltage 28", {t30_v(28)}, false, 2800, -1, -1},
    {"percentage 200 alone", {t30_p(200)}, false, -1, 100, -1},
    {"percentage 151", {t30_p(151)}, false, -1, 75.5, -1},
    {"percentage 255 is invalid", {t30_p(255)}, false, -1, -1, -1},
    {"voltage 28 + percentage 200: battery only", {t30_v(28), t30_p(200)}, false, -1, 100, -1},
    {"voltage 25 + percentage 200: battery only", {t30_v(25), t30_p(200)}, false, -1, 100, -1},
    {"voltage 29 + percentage 200: battery only", {t30_v(29), t30_p(200)}, false, -1, 100, -1},
    {"voltage 30 + percentage 200: kept", {t30_v(30), t30_p(200)}, false, 3000, 100, -1},
    {"voltage 25 + percentage 190", {t30_v(25), t30_p(190)}, false, 2500, 95, -1},
    {"voltage 28 + percentage 210", {t30_v(28), t30_p(210)}, false, 2800, 105, -1},
    {"voltage 28 + alarm state 1", {t30_v(28), t30_a(1)}, false, 2800, -1, 1},
    {"read response voltage 25 + percentage 200: battery only", {t30_v(25), t30_p(200)}, true, -1, 100, -1},
    {"read response voltage 25", {t30_v(25)}, true, 2500, -1, -1},
};

void t30_curve() {
    // The z2m table (lib/utils.ts:312-316) at the whole volts of the converter's range.
    struct Pt { std::uint32_t raw; int pct; };
    for (const Pt p : {Pt{15, 0}, Pt{18, 30}, Pt{20, 50}, Pt{22, 67}, Pt{24, 81}, Pt{25, 87}, Pt{26, 93}, Pt{27, 98}, Pt{28, 100}, Pt{29, 100}, Pt{30, 100}, Pt{31, 100}}) {
        char what[120];
        std::snprintf(what, sizeof what, "t30_battery: curve %u mV -> %d %%", unsigned(p.raw * 100), p.pct);
        check(generic::battery_3v_1500_2800(p.raw * 100) == std::uint64_t(p.pct), what);
    }
    t30_cases("TS0203", t30_def("TS0203", "TS0203", "_TZ3000_other"), kT30CurveCases);
    t30_cases("TS0203 AY-101Z", t30_def("TS0203 AY-101Z", "AY-101Z", "AOYAN  "), {{"voltage 25", {t30_v(25), t30_p(200)}, false, 2500, 87, -1}});
    t30_cases("ZG-102ZA", t30_def("ZG-102ZA", "ZG-102Z", "HOBEIAN"), kT30CurveCases);
}

void t30_ts0201_filter() {
    const PreparedDefinition* base = t30_def("TS0201", "TS0201", "_TZ3000_other");
    t30_cases("TS0201", base, kT30FilterCases);
    // The five fzLocal.TS0201_humidity manufacturers are the same z2m definition: the same filter.
    for (const char* m : {"_TZ3210_ncw88jfq", "_TZ3000_ywagc4rj", "_TZ3000_isw9u95y", "_TZ3000_yupc0pb7", "_TZ3000_wol32olt"}) {
        char label[60];
        std::snprintf(label, sizeof label, "TS0201 %s", m);
        t30_cases(label, t30_def(label, "TS0201", m), kT30FilterCases);
    }
    // `_TZ3000_lqmvrwa2` (SEDEA eTH730) is the one name z2m exempts: plain fz.battery, no filter. It is its own definition of the same model.
    const PreparedDefinition* sedea = t30_def("TS0201 lqmvrwa2", "TS0201", "_TZ3000_lqmvrwa2");
    t30_cases("TS0201 _TZ3000_lqmvrwa2", sedea, kT30PlainCases);
    t30_cases("TS0201 _TZ3000_lqmvrwa2", sedea, {{"voltage 28 + percentage 200 is kept", {t30_v(28), t30_p(200)}, false, 2800, 100, -1},
                                                  {"voltage 29 + percentage 200 is kept", {t30_v(29), t30_p(200)}, false, 2900, 100, -1}});
    if (base && sedea) {
        check(base != sedea && is(sedea, "TS0201") && is(base, "TS0201"), "t30_battery: TS0201 `_TZ3000_lqmvrwa2` is a second definition of the model TS0201");
        // The split changes nothing else: same exposes and bindings (the humidity of a plain TS0201 is /100, UZ-05T "Wing" stays on the base).
        check(sedea->exposes_count == base->exposes_count && sedea->bindings_count == base->bindings_count, "t30_battery: the `_TZ3000_lqmvrwa2` definition has the exposes and binds of TS0201");
        const Bytes h = {0x18, 0x01, 0x0A, 0x00, 0x00, 0x21, 0x7C, 0x15};   // msRelativeHumidity 5500
        check(f_of(t19_send(*sedea, 0x0405, 1, h, test_ctx()), "humidity") == 55.0, "t30_battery: `_TZ3000_lqmvrwa2` humidity 5500 -> 55 (plain /100)");
        check(f_of(t19_send(*base, 0x0405, 1, h, test_ctx()), "humidity") == 55.0, "t30_battery: TS0201 humidity 5500 -> 55 (plain /100)");
    }
    // Another sensor's wiring did not change: kFzBattery still publishes the device's own percentage (TS0207 stays on it).
    t30_cases("TS0207", t30_def("TS0207", "TS0207", "_TZ3000_other"), kT30PlainCases);
}

void t30_wsd500a_ih_k009() {
    const PreparedDefinition* w = t30_def("WSD500A", "TS0201", "_TZ3000_bguser20");
    t30_cases("WSD500A", w, kT30FilterCurveCases);
    for (const char* m : {"_TZ3000_yd2e749y", "_TZ3000_6uzkisv2", "_TZ3000_xr3htd96", "_TZ3000_fllyghyj", "_TZ3000_saiqcn0y", "_TZ3000_bjawzodf"}) {
        char label[60];
        std::snprintf(label, sizeof label, "WSD500A %s", m);
        const PreparedDefinition* x = t30_def(label, "TS0201", m);
        check(w && x == w, "t30_battery: every WSD500A manufacturer is the one definition");
    }
    if (w) check(is(w, "WSD500A"), "t30_battery: _TZ3000_bguser20 is WSD500A");
    const PreparedDefinition* ih = t30_def("IH-K009", "TS0201", "_TZ3000_dowj6gyi");
    t30_cases("IH-K009", ih, kT30FilterKeepCases);
    if (ih) check(is(ih, "IH-K009"), "t30_battery: _TZ3000_dowj6gyi is IH-K009");
    // z2m's fourth fingerprint, {manufacturerName: "_TZ3000_zl1kmjqx"} (no modelID, tuya.ts:8887; white label RSH-HS06_1): the device reports TS0201, so it is
    // on IH-K009 instead of the bare TS0201 (the hub resolves by model id: an empty one resolves nothing, so there is no model-less row to add).
    const PreparedDefinition* rsh = t30_def("IH-K009 _TZ3000_zl1kmjqx", "TS0201", "_TZ3000_zl1kmjqx");
    check(rsh && ih && rsh == ih, "t30_battery: TS0201 / _TZ3000_zl1kmjqx resolves to IH-K009");
    check(find_definition("TS0201", "_TZ3000_zl1kmjqx", all()) != resolve("TS0201", "_TZ3000_other"), "t30_battery: _TZ3000_zl1kmjqx no longer falls to the bare TS0201");
    for (const char* m : {"_TZ3000_dowj6gyi", "_TZ3000_8ybe88nf", "_TZ3000_akqdg6g7", "_TZ3000_zl1kmjqx"}) {
        const PreparedDefinition* x = resolve("TS0201", m);
        check(x && is(x, "IH-K009"), "t30_battery: all four IH-K009 manufacturers resolve to IH-K009");
    }
    // IH-K009 m.battery(): bind genPowerCfg, report batteryPercentageRemaining {HOUR, MAX, 10}, read it; the magic packet (tuyaBase) once. No voltage report.
    if (ih) {
        T28Cfg c;
        check(t28_configure(*ih, c) && c.binds == std::vector<std::uint16_t>({0x0001}), "t30_battery: IH-K009 binds genPowerCfg");
        check(c.reports.size() == 1 && t30_report_is(c.reports[0], 0x0021, 3600, 65000, 10), "t30_battery: IH-K009 reports batteryPercentageRemaining {3600, 65000, 10} only");
        check(t30_battery_reads(c) == std::vector<Bytes>({kT30Pct}) && t30_magic_reads(c) == 1, "t30_battery: IH-K009 reads batteryPercentageRemaining after the report, the magic packet once");
    }
}

void t30_configure_defs() {
    struct Row { const char* label; const char* zm; const char* manu; const char* model; bool volt_report; bool reads_volt; bool optional_reports; bool magic; };
    // z2m configure per definition (devices/tuya.ts; every call recorded by scripts/t30_z2m_vectors.js):
    //   TS0203 / ZG-102ZA / ZP01 (try/catch): bind, pct report + read, voltage report + read      -> optional reports
    //   IH012-RT01 / IH012-RT02 / TS0202_2 (no try/catch): the same (TS0202_2 binds nothing)      -> mandatory reports
    //   TS0202_1 / SM0202: bind, pct report + read only
    //   KCTW1Z: bind, read [voltage, pct], pct report + read (magic packet from tuyaBase)
    const Row rows[] = {
        {"TS0203", "TS0203", "_TZ3000_other", "TS0203", true, true, true, false},
        {"ZG-102ZA", "ZG-102Z", "HOBEIAN", "ZG-102ZA", true, true, true, false},
        {"ZP01", "TS0202", "_TZ3000_lf56vpxj", "ZP01", true, true, true, false},
        {"IH012-RT01", "TS0202", "_TZ3000_mcxw5ehu", "IH012-RT01", true, true, false, false},
        {"IH012-RT02", "TS0202", "_TZ3000_o4mkahkc", "IH012-RT02", true, true, false, false},
        {"TS0202_2", "TS0202", "_TZ3210_cwamkvua", "TS0202_2", true, true, false, true},
        {"TS0202_1", "TS0202", "_TZ3000_lltemgsf", "TS0202_1", false, false, false, false},
        {"SM0202", "SM0202", "_TYZB01_z2umiwvq", "SM0202", false, false, false, false},
        {"KCTW1Z", "TS0201", "_TZ3000_itnrsufe", "KCTW1Z", false, true, false, true},
    };
    for (const Row& r : rows) {
        const PreparedDefinition* d = t30_def(r.label, r.zm, r.manu);
        if (!d) continue;
        char what[200];
        std::snprintf(what, sizeof what, "t30_battery: %s manufacturer %s is %s", r.label, r.manu, r.model);
        check(is(d, r.model), what);
        T28Cfg c;
        const bool ok = t28_configure(*d, c);
        std::snprintf(what, sizeof what, "t30_battery: %s configure succeeds", r.label);
        check(ok, what);
        // Binds: genPowerCfg (z2m reporting.bind); TS0202_2 binds nothing; KCTW1Z also binds temperature / humidity in z2m (the hub supplement does).
        const bool no_bind = std::strcmp(r.model, "TS0202_2") == 0;
        const bool binds_pc = std::find(c.binds.begin(), c.binds.end(), 0x0001) != c.binds.end();
        std::snprintf(what, sizeof what, "t30_battery: %s %s genPowerCfg", r.label, no_bind ? "does not bind (z2m binds nothing)" : "binds");
        check(no_bind ? !binds_pc : binds_pc, what);
        // Reports: batteryPercentageRemaining {3600, 65000, 0} (+ batteryVoltage for the long form), nothing else on genPowerCfg.
        std::size_t pc = 0;
        bool has_pct = false, has_volt = false;
        for (const T28Cfg::Rep& x : c.reports) {
            pc += x.cluster == 0x0001;
            has_pct |= t30_report_is(x, 0x0021, 3600, 65000, 0);
            has_volt |= t30_report_is(x, 0x0020, 3600, 65000, 0);
        }
        std::snprintf(what, sizeof what, "t30_battery: %s reports batteryPercentageRemaining {3600, 65000, 0}%s", r.label, r.volt_report ? " and batteryVoltage {3600, 65000, 0}" : " only");
        check(pc == (r.volt_report ? 2u : 1u) && has_pct && has_volt == r.volt_report, what);
        // Reads: the attribute read back after each reporting, percentage first; the magic packet exactly once where z2m sends it.
        const std::vector<Bytes> want = r.reads_volt ? std::vector<Bytes>{kT30Pct, kT30Volt} : std::vector<Bytes>{kT30Pct};
        std::snprintf(what, sizeof what, "t30_battery: %s reads %s", r.label, r.reads_volt ? "0x0021 then 0x0020" : "0x0021 only");
        check(t30_battery_reads(c) == want, what);
        std::snprintf(what, sizeof what, "t30_battery: %s sends the magic packet %s", r.label, r.magic ? "once" : "never");
        check(t30_magic_reads(c) == (r.magic ? 1u : 0u), what);
        // z2m wraps the report calls of TS0203 / ZG-102ZA / ZP01 in try/catch: a refused report must not stop the rest.
        bool all_optional = d->reports_count > 0;
        for (std::size_t i = 0; i < d->reports_count; ++i)
            if (d->reports[i].cluster_id == 0x0001) all_optional &= (d->reports[i].flags & kReportFlagOptional) != 0;
        std::snprintf(what, sizeof what, "t30_battery: %s report flags: %s (z2m %s)", r.label, r.optional_reports ? "optional" : "mandatory", r.optional_reports ? "try/catch" : "no try/catch");
        check(all_optional == r.optional_reports, what);
        t30_supplement_off(r.label, d);
    }
    // TS0202_1 / SM0202 / TS0203 bind ssIasZone as a trailing optional extra (z2m binds genPowerCfg only): a refused IAS bind must not stop the battery setup.
    for (const Row* r : {&rows[0], &rows[6], &rows[7]}) {
        const PreparedDefinition* d = resolve(r->zm, r->manu);
        if (!d) continue;
        T28Cfg c;
        const bool ok = t30_configure_no_ias(*d, c);
        char what[200];
        std::snprintf(what, sizeof what, "t30_battery: %s configure still succeeds when the ssIasZone bind is refused", r->label);
        check(ok, what);
        std::size_t pc = 0;
        for (const T28Cfg::Rep& x : c.reports) pc += x.cluster == 0x0001;
        std::snprintf(what, sizeof what, "t30_battery: %s battery reports and reads still go out when the ssIasZone bind is refused", r->label);
        check(pc == (r->volt_report ? 2u : 1u) && !t30_battery_reads(c).empty(), what);
    }
    // TS0202_1's own form (the brief's RED): bind 0x0001, report 0x0021 {3600, 65000, 0}, one read, no voltage.
    if (const PreparedDefinition* d = resolve("TS0202", "_TZ3000_lltemgsf")) {
        T28Cfg c;
        t28_configure(*d, c);
        check(c.binds.size() >= 1 && c.binds[0] == 0x0001, "t30_battery: TS0202_1 binds genPowerCfg first");
        check(c.reports.size() == 1 && c.reports[0].cluster == 0x0001 && c.reports[0].attr == 0x0021 && c.reports[0].min == 3600 &&
              c.reports[0].max == 65000 && c.reports[0].change == 0, "t30_battery: TS0202_1 reports 0x0021 {3600, 65000, 0}");
        check(c.reads.size() == 1 && c.reads[0].cluster == 0x0001 && c.reads[0].attrs == kT30Pct, "t30_battery: TS0202_1 sends one read, 0x0021");
        check(is(d, "TS0202_1") && d->occupancy_timeout == 90, "t30_battery: TS0202_1 keeps its 90 s occupancy timeout");
    }
}

void t30_shared_pair() {
    using namespace generic;
    check(kConfigReadBatteryPctVoltCount == 2 && kConfigReadBatteryPctCount == 1, "t30_battery: the shared read pair has two steps, its first alone is the percentage read");
    for (std::size_t i = 0; i < 2; ++i) {
        const ConfigStep& s = kConfigReadBatteryPctVolt[i];
        check(s.op == ConfigStepOp::Read && s.cluster_id == 0x0001 && s.endpoint == 0 && (s.flags & kStepFlagEveryEndpoint) && s.payload_len == 2,
              "t30_battery: each shared read step is an every-endpoint genPowerCfg read of one attribute");
    }
    check(kConfigReadBatteryPctVolt[0].payload[0] == 0x21 && kConfigReadBatteryPctVolt[0].payload[1] == 0x00 &&
          kConfigReadBatteryPctVolt[1].payload[0] == 0x20 && kConfigReadBatteryPctVolt[1].payload[1] == 0x00, "t30_battery: the pair reads 0x0021, then 0x0020");
    // The unchanged neighbours still send their own, earlier reads: the generic TS0202 (z2m try/catch pair) is not touched.
    if (const PreparedDefinition* d = resolve("TS0202", "_TZ3000_other")) {
        T28Cfg c;
        t28_configure(*d, c);
        check(t30_battery_reads(c) == std::vector<Bytes>({kT30Pct, kT30Volt}), "t30_battery: the generic TS0202 still reads 0x0021 then 0x0020");
    }
}

// ── Fix round 1 ──
// A frame z2m's converter takes and publishes nothing for (the percentage the curve ignores, a message TS0201_battery drops) is HANDLED: a converter that
// matched returns {} in z2m, so the hub must not count it as unhandled (the 32-slot Diagnostics ring and a ZCL_RAW event; dispatch.cpp any_matched).
void t30_handled_no_keys(const char* label, const PreparedDefinition* d, const std::vector<T30Attr>& in, bool read_response, const char* what_frame) {
    if (!d) return;
    const DispatchResult r = t30_send(*d, in, read_response);
    char what[200];
    std::snprintf(what, sizeof what, "t30_battery: %s %s is matched (handled), not unhandled", label, what_frame);
    check(r.any_matched, what);
    std::snprintf(what, sizeof what, "t30_battery: %s %s publishes no key", label, what_frame);
    check(r.merged.count == 0, what);
}
bool t30_bind_refuse_all(std::uint16_t, std::uint8_t, std::uint16_t cl) { g_t28->binds.push_back(cl); return false; }
void t30_fix1() {
    const PreparedDefinition* ts0203 = resolve("TS0203", "_TZ3000_other");
    const PreparedDefinition* zg = resolve("ZG-102Z", "HOBEIAN");
    const PreparedDefinition* wsd = resolve("TS0201", "_TZ3000_bguser20");
    const PreparedDefinition* ts0201 = resolve("TS0201", "_TZ3000_other");
    const PreparedDefinition* huml = resolve("TS0201", "_TZ3210_ncw88jfq");
    for (const auto& c : {std::pair<const char*, const PreparedDefinition*>{"TS0203", ts0203}, {"ZG-102ZA", zg}, {"WSD500A", wsd}}) {
        t30_handled_no_keys(c.first, c.second, {t30_p(200)}, false, "percentage-only report");
        t30_handled_no_keys(c.first, c.second, {t30_p(151)}, false, "percentage 151 report");
        t30_handled_no_keys(c.first, c.second, {t30_p(200)}, true, "percentage-only read response");
    }
    // The filter drops the whole message: still matched, no key (z2m returns undefined from TS0201_battery and the other converters publish nothing else).
    t30_handled_no_keys("TS0201", ts0201, {t30_v(25), t30_p(200)}, false, "voltage 25 + percentage 200 (filtered)");
    t30_handled_no_keys("TS0201", ts0201, {t30_v(25), t30_p(200)}, true, "read response voltage 25 + percentage 200 (filtered)");
    t30_handled_no_keys("TS0201 humidity x10", huml, {t30_v(28), t30_p(200)}, false, "voltage 28 + percentage 200 (filtered)");
    t30_handled_no_keys("WSD500A", wsd, {t30_v(25), t30_p(200)}, false, "voltage 25 + percentage 200 (filtered)");
    // A frame the converters never take stays unhandled: a genPowerCfg frame on a def without a battery converter is not claimed by these ones.
    if (const PreparedDefinition* b = resolve("TS0201", "_TZ3000_dowj6gyi")) {   // IH-K009: the percentage is published, so matched with a key
        const DispatchResult r = t30_send(*b, {t30_v(25), t30_p(200)}, false);
        check(r.any_matched && r.merged.count == 1 && has(r, "battery"), "t30_battery: IH-K009 filtered frame still publishes `battery` only");
    }
    // z2m binds genPowerCfg inside the try/catch of TS0203 and ZG-102ZA: every bind is optional, a refused one still sends the battery set-up.
    const std::pair<const char*, const PreparedDefinition*> bound[] = {{"TS0203", ts0203}, {"ZG-102ZA", zg}};
    for (const auto& c : bound) {
        if (!c.second) continue;
        T28Cfg cfg;
        RuntimeContext& ctx = test_ctx();
        ctx.configure_bind = t30_bind_refuse_all; ctx.configure_report = t28_report; ctx.configure_read = t28_read;
        g_t28 = &cfg;
        const bool ok = run_configure(*c.second, ctx);
        g_t28 = nullptr;
        char what[200];
        std::snprintf(what, sizeof what, "t30_battery: %s configure succeeds when every bind is refused (z2m: try/catch)", c.first);
        check(ok, what);
        std::size_t pc = 0;
        for (const T28Cfg::Rep& x : cfg.reports) pc += x.cluster == 0x0001;
        std::snprintf(what, sizeof what, "t30_battery: %s still sends both battery reports and both reads when every bind is refused", c.first);
        check(pc == 2 && t30_battery_reads(cfg) == std::vector<Bytes>({kT30Pct, kT30Volt}), what);
        std::snprintf(what, sizeof what, "t30_battery: %s binds are all optional", c.first);
        check(c.second->bindings_optional_count == c.second->bindings_count, what);
    }
}

void t30_battery() {
    t30_curve();
    t30_ts0201_filter();
    t30_wsd500a_ih_k009();
    t30_configure_defs();
    t30_shared_pair();
    t30_fix1();
    // The defs z2m leaves on plain fz.battery keep it (and its percentage).
    t30_cases("TS0202_1", resolve("TS0202", "_TZ3000_lltemgsf"), kT30PlainCases);
    t30_cases("SM0202", resolve("SM0202", "_TYZB01_z2umiwvq"), kT30PlainCases);
    t30_cases("ZP01", resolve("TS0202", "_TZ3000_lf56vpxj"), kT30PlainCases);
    t30_cases("IH012-RT01", resolve("TS0202", "_TZ3000_mcxw5ehu"), kT30PlainCases);
    t30_cases("IH012-RT02", resolve("TS0202", "_TZ3000_o4mkahkc"), kT30PlainCases);
    t30_cases("TS0202_2", resolve("TS0202", "_TZ3210_cwamkvua"), kT30PlainCases);
    t30_cases("KCTW1Z", resolve("TS0201", "_TZ3000_itnrsufe"), kT30PlainCases);
}

// ── Task 31: system_mode, the cross-DP expander and the Bool rows ───
// Expected values: zhac-tools/parity/tuya_2026_12_11/scripts/t31_z2m_vectors.js (z2m's own converters; task-31-z2m-vectors.txt).
// BAC-001 (tuya.ts:9508-9560, bac001SystemMode :618), BAC-002-ALZB (:9309-9444) and L2-T-F-MF (:30624-30735): DP1 is the power, DP2 the mode
// {cool 0, heat 1, fan_only 2}; the published system_mode is "off" while the power is off, else the kept mode (`system_mode_device`), else the
// default (cool / cool / fan_only). BAC-001 keeps `power_state_device` and its DP2 reports follow it; BAC-002 and L2-T-F-MF do not (a DP2 report
// publishes its mode whatever the power). A write is DP1 false for "off", else DP1 true and then DP2 enum.
struct T31Dp { std::uint8_t dp, type; Bytes data; };
DispatchResult t31_dps(const PreparedDefinition& d, const std::vector<T31Dp>& dps, RuntimeContext& ctx) {
    std::vector<TuyaDpRecord> recs;
    for (const T31Dp& x : dps) recs.push_back({x.dp, x.type, std::span<const std::uint8_t>(x.data.data(), x.data.size())});
    DecodedMessage msg{};
    msg.family = FrameFamily::TuyaDp; msg.cluster = "manuSpecificTuya"; msg.type = MessageType::Command;
    msg.direction = Direction::ServerToClient; msg.command_id = 0x02; msg.src_endpoint = 1;
    msg.transaction_sequence = 0x0001;
    InboundApsFrame raw{};
    raw.cluster_id = 0xEF00; raw.src_endpoint = 1;
    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(recs.data(), recs.size()), d, raw, ctx);
}
T31Dp t31_b(std::uint8_t dp, bool v) { return {dp, 0x01, {std::uint8_t(v ? 1 : 0)}}; }
T31Dp t31_e(std::uint8_t dp, std::uint8_t v) { return {dp, 0x04, {v}}; }
Bytes t31_wb(std::uint8_t dp, bool v) { return tuya_frame({dp, 0x01, 0x00, 0x01, std::uint8_t(v ? 1 : 0)}); }
Bytes t31_we(std::uint8_t dp, std::uint8_t v) { return tuya_frame({dp, 0x04, 0x00, 0x01, v}); }
bool t31_no(const DispatchResult& r, const char* key) { return r.merged.find(key) == nullptr; }

struct T31Cross { const char* label; const char* mfr; const char* fallback; bool follows_power; };
void t31_cross(const T31Cross& c) {
    const PreparedDefinition* d = resolve("TS0601", c.mfr);
    char w[200];
    auto W = [&](const char* s) { std::snprintf(w, sizeof w, "t31_system_mode: %s %s: %s", c.label, c.mfr, s); return w; };
    if (!d) { check(false, W("resolves")); return; }
    const char* kModes[] = {"cool", "heat", "fan_only"};
    // Expose: the four words, settable.
    const Expose* ex = find_expose(*d, "system_mode");
    check(ex && ex->type == ExposeType::Enum && ex->access == Access::StateSet && ex->enum_count == 4 &&
              std::strcmp(ex->enum_values[0], "off") == 0 && std::strcmp(ex->enum_values[1], "cool") == 0 &&
              std::strcmp(ex->enum_values[2], "heat") == 0 && std::strcmp(ex->enum_values[3], "fan_only") == 0,
          W("exposes system_mode [off, cool, heat, fan_only] StateSet"));

    // Unknown DP2 (nothing kept, a host with no state hook too): DP1 true publishes the default mode, DP1 false "off".
    for (bool hook : {true, false}) {
        RuntimeContext& ctx = hook ? t21_ctx({}) : test_ctx();
        const DispatchResult r1 = t31_dps(*d, {t31_b(1, true)}, ctx);
        check(s_is(r1, "system_mode", c.fallback) && t31_no(r1, "system_mode_device"), W(hook ? "DP1 true, nothing kept -> the default mode" : "DP1 true, no state hook -> the default mode"));
        RuntimeContext& ctx2 = hook ? t21_ctx({}) : test_ctx();
        const DispatchResult r0 = t31_dps(*d, {t31_b(1, false)}, ctx2);
        check(s_is(r0, "system_mode", "off"), W("DP1 false -> off"));
        check(c.follows_power ? b_is(r0, "power_state_device", false) : t31_no(r0, "power_state_device"),
              W(c.follows_power ? "DP1 false keeps power_state_device false" : "no power_state_device key"));
    }
    // A kept mode wins over the default; a kept text no row names is no mode.
    for (int m = 0; m < 3; ++m) {
        RuntimeContext& ctx = t21_ctx({{"system_mode_device", kModes[m]}});
        const DispatchResult r = t31_dps(*d, {t31_b(1, true)}, ctx);
        char what[80]; std::snprintf(what, sizeof what, "DP1 true with kept %s -> %s", kModes[m], kModes[m]);
        check(s_is(r, "system_mode", kModes[m]), W(what));
    }
    check(s_is(t31_dps(*d, {t31_b(1, true)}, t21_ctx({{"system_mode_device", "dry"}})), "system_mode", c.fallback), W("DP1 true with a kept text no row names -> the default mode"));
    check(s_is(t31_dps(*d, {t31_b(1, false)}, t21_ctx({{"system_mode_device", "heat"}})), "system_mode", "off"), W("DP1 false with kept heat -> off"));
    // DP2: the mode word, kept as system_mode_device.
    for (int m = 0; m < 3; ++m) {
        char what[80];
        const DispatchResult r = t31_dps(*d, {t31_e(2, std::uint8_t(m))}, t21_ctx({}));
        std::snprintf(what, sizeof what, "DP2 %d -> %s (+ system_mode_device)", m, kModes[m]);
        check(s_is(r, "system_mode", kModes[m]) && s_is(r, "system_mode_device", kModes[m]), W(what));
        const DispatchResult off = t31_dps(*d, {t31_e(2, std::uint8_t(m))}, t21_ctx({{"power_state_device", "0"}}));
        std::snprintf(what, sizeof what, "DP2 %d with the power kept off -> %s", m, c.follows_power ? "off" : kModes[m]);
        check(s_is(off, "system_mode", c.follows_power ? "off" : kModes[m]) && s_is(off, "system_mode_device", kModes[m]), W(what));
        const DispatchResult on = t31_dps(*d, {t31_e(2, std::uint8_t(m))}, t21_ctx({{"power_state_device", "1"}}));
        check(s_is(on, "system_mode", kModes[m]), W("DP2 with the power kept on -> the mode"));
    }
    // DP2 3 names no mode: nothing is published and nothing kept. z2m BAC-001 publishes its default ("cool", or "off" with the power kept off) and
    // forgets the kept mode; BAC-002-ALZB and L2-T-F-MF publish nothing. The devices send no such value; a guessed "cool" would be a lie.
    {
        const DispatchResult r = t31_dps(*d, {t31_e(2, 3)}, t21_ctx({}));
        check(t31_no(r, "system_mode") && t31_no(r, "system_mode_device"), W("DP2 3 (names no mode) publishes nothing and keeps nothing"));
    }
    // One report with both datapoints. z2m runs them in order on one meta.state, which is what the DP1-then-DP2 and the [DP2, DP1 true] cases below follow.
    // DELIBERATE DEVIATION, not z2m parity: [DP2 heat, DP1 false] is "off" here (the unit is off), but z2m publishes "heat": its merge of one report's results
    // keeps the value the earlier DP2 returned (lib/tuya.ts:4035, `{...from(), ...result}` for BAC-001's null-key DP1; BAC-002-ALZB / L2-T-F-MF only write
    // meta.state.system_mode, which the payload value beats). Devices send DP1 before DP2, so z2m's order is not seen in practice.
    {
        const DispatchResult a = t31_dps(*d, {t31_e(2, 1), t31_b(1, false)}, t21_ctx({}));
        check(s_is(a, "system_mode", "off"), W("[DP2 heat, DP1 false] -> off (deliberate deviation: z2m's merge gives heat)"));
        const DispatchResult b = t31_dps(*d, {t31_e(2, 1), t31_b(1, true)}, t21_ctx({}));
        check(s_is(b, "system_mode", "heat"), W("[DP2 heat, DP1 true] -> heat (DP1 reads the mode of the same report)"));
        const DispatchResult cc = t31_dps(*d, {t31_b(1, false), t31_e(2, 1)}, t21_ctx({}));
        check(s_is(cc, "system_mode", c.follows_power ? "off" : "heat"), W(c.follows_power ? "[DP1 false, DP2 heat] -> off" : "[DP1 false, DP2 heat] -> heat (the DP2 report is last)"));
        const DispatchResult dd = t31_dps(*d, {t31_b(1, true), t31_e(2, 2)}, t21_ctx({}));
        check(s_is(dd, "system_mode", "fan_only"), W("[DP1 true, DP2 fan_only] -> fan_only"));
    }
    // Writes. "off": DP1 false and nothing else. Any mode: DP1 true first, DP2 enum after it; the DP2 frame goes only when the DP1 frame was handed to the radio.
    RuntimeContext& ctx = test_ctx();
    {
        const Enc3 e = encode_n(*d, "system_mode", str("off"), ctx, 0);
        bytes_are(e, t31_wb(1, false), W("write off -> DP1 bool false"));
        check(e.ok && e.before == 0 && e.after == 0, W("write off is one frame"));
        check(!encode_n(*d, "system_mode", str("off"), ctx, 1).ok, W("write off has no second frame"));
    }
    for (int m = 0; m < 3; ++m) {
        char what[100];
        const Enc3 e0 = encode_n(*d, "system_mode", str(kModes[m]), ctx, 0);
        std::snprintf(what, sizeof what, "write %s -> DP1 bool true first", kModes[m]);
        bytes_are(e0, t31_wb(1, true), W(what));
        check(e0.ok && e0.before == 0 && e0.after == 1, W("the mode frame is the one AFTER the power frame (it goes only when the power frame was handed to the radio)"));
        const Enc3 e1 = encode_n(*d, "system_mode", str(kModes[m]), ctx, 1);
        std::snprintf(what, sizeof what, "write %s -> then DP2 enum %d", kModes[m], m);
        bytes_are(e1, t31_we(2, std::uint8_t(m)), W(what));
        check(!encode_n(*d, "system_mode", str(kModes[m]), ctx, 2).ok, W("no third frame"));
    }
    // A word z2m cannot send is refused before any frame (z2m BAC-001 sends DP1 true and then throws; BAC-002 / L2-T-F-MF send DP1 true alone).
    for (const char* bad : {"auto", "dry", "heat_cool"}) {
        char what[80]; std::snprintf(what, sizeof what, "write %s is refused before DP1 goes", bad);
        check(!encode_n(*d, "system_mode", str(bad), ctx, 0).ok, W(what));
    }
    check(!encode_n(*d, "system_mode", bval(true), ctx, 0).ok, W("a Bool is no mode"));
    // The hidden state keys are never written.
    check(!encode_n(*d, "power_state_device", bval(true), ctx, 0).ok && !encode_n(*d, "system_mode_device", str("heat"), ctx, 0).ok, W("the kept-state keys take no write"));
}

// A Bool datapoint z2m reads as lookup({<on>: true, off: false}): `on` for a report of true, "off" for false; a write sends the Bool. The expose access is
// z2m's (the oracle's z2m_exposes.json): StateSet, but State on TR-M3Z and the 3regm3h6 family (ea.STATE, tuya.ts:25726, :27564); the key still takes a write there.
struct T31Row { const char* label; const char* mfr; std::uint8_t dp; const char* on; bool derived_expose; Access access; };
void t31_bool_row(const T31Row& c, const char* model_id = "TS0601") {
    const PreparedDefinition* d = resolve(model_id, c.mfr);
    char w[200];
    auto W = [&](const char* s) { std::snprintf(w, sizeof w, "t31_system_mode: %s %s: %s", c.label, c.mfr, s); return w; };
    if (!d) { check(false, W("resolves")); return; }
    RuntimeContext& ctx = test_ctx();
    check(s_is(t31_dps(*d, {t31_b(c.dp, true)}, ctx), "system_mode", c.on), W("DP bool true -> the on word"));
    check(s_is(t31_dps(*d, {t31_b(c.dp, false)}, test_ctx()), "system_mode", "off"), W("DP bool false -> off"));
    check(t31_no(t31_dps(*d, {t31_b(c.dp, true)}, test_ctx()), "system_mode_device"), W("no kept-state key"));
    bytes_are(encode(*d, "system_mode", str("off"), ctx), t31_wb(c.dp, false), W("write off -> DP bool 0"));
    bytes_are(encode(*d, "system_mode", str(c.on), ctx), t31_wb(c.dp, true), W("write the on word -> DP bool 1"));
    const Enc3 e = encode_n(*d, "system_mode", str(c.on), ctx, 0);
    check(e.ok && e.before == 0 && e.after == 0, W("one frame"));
    for (const char* bad : {"cool", "fan_only", "dry"}) {
        char what[60]; std::snprintf(what, sizeof what, "write %s is refused (z2m getFromLookup throws)", bad);
        check(!encode(*d, "system_mode", str(bad), ctx).ok, W(what));
    }
    if (!c.derived_expose) {
        const Expose* ex = find_expose(*d, "system_mode");
        check(ex && ex->type == ExposeType::Enum && ex->access == c.access && ex->enum_count == 2 && std::strcmp(ex->enum_values[0], "off") == 0 &&
                  std::strcmp(ex->enum_values[1], c.on) == 0, W("exposes system_mode [off, on word] with z2m's access"));
    }
}

void t31_system_mode() {
    // Cross-DP.
    t31_cross({"BAC-001", "_TZE204_hpkusvom", "cool", true});
    t31_cross({"BAC-002-ALZB", "_TZE200_dzuqwsyg", "cool", false});
    t31_cross({"BAC-002-ALZB", "_TZE204_dzuqwsyg", "cool", false});
    t31_cross({"L2-T-F-MF", "_TZE284_4vbj3fxh", "fan_only", false});
    // BAC-001 spot checks of z2m's own run (vectors file): DP1 true with kept DP2 value 0 / 1 / 2 and the power state kept.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_hpkusvom")) {
        check(s_is(t31_dps(*d, {t31_b(1, true)}, t21_ctx({{"system_mode_device", "cool"}, {"power_state_device", "0"}})), "system_mode", "cool"), "t31_system_mode: BAC-001 DP1 true, kept cool (power was off) -> cool");
        check(s_is(t31_dps(*d, {t31_b(1, true)}, t21_ctx({{"system_mode_device", "heat"}})), "system_mode", "heat"), "t31_system_mode: BAC-001 DP1 true, kept DP2 value 1 (heat) -> heat");
        check(b_is(t31_dps(*d, {t31_b(1, true)}, t21_ctx({})), "power_state_device", true), "t31_system_mode: BAC-001 DP1 true keeps power_state_device true");
    }
    // Bool rows.
    const T31Row rows[] = {
        {"ZWT07", "_TZE200_g9a3awaj", 1, "heat", false, Access::StateSet},
        {"BOT-R15W", "_TZE284_agcxaw3f", 1, "heat", true, Access::StateSet},
        {"ZWT198 viy9ihs7", "_TZE200_viy9ihs7", 1, "heat", true, Access::StateSet},
        {"ZWT198 lzriup1j", "_TZE204_lzriup1j", 1, "heat", false, Access::StateSet},
        {"ZWT198 xnbkhhdr", "_TZE204_xnbkhhdr", 1, "heat", false, Access::StateSet},
        {"ZWT198 xnbkhhdr", "_TZE284_xnbkhhdr", 1, "heat", false, Access::StateSet},
        {"ZWT198 oh8y8pv8", "_TZE204_oh8y8pv8", 1, "heat", false, Access::StateSet},
        {"ZWT198 gops3slb", "_TZE204_gops3slb", 1, "heat", false, Access::StateSet},
        {"ZWT198 gops3slb", "_TZE284_gops3slb", 1, "heat", false, Access::StateSet},
        {"ZWT198 zjhoqbrd", "_TZE204_zjhoqbrd", 1, "heat", false, Access::StateSet},
        {"ZWT198 zjhoqbrd", "_TZE284_zjhoqbrd", 1, "heat", false, Access::StateSet},
        {"TGM50-ZB mwomyz5n", "_TZE204_mwomyz5n", 1, "heat", true, Access::StateSet},
        {"TGM50-ZB cvub6xbb", "_TZE204_cvub6xbb", 1, "heat", false, Access::StateSet},
        {"TGM50-ZB cvub6xbb", "_TZE284_cvub6xbb", 1, "heat", false, Access::StateSet},
        {"SAS936RHB-7-Z03", "_TZE284_madl8ejv", 101, "heat", false, Access::StateSet},
        {"HD-T1000", "_TZE200_spyvfeti", 1, "heat", false, Access::StateSet},
        {"TR-M3Z", "_TZE204_eekpf0ft", 101, "heat", true, Access::State},
        {"TR-M3Z", "_TZE284_eekpf0ft", 101, "heat", false, Access::State},
        {"thermostat_2", "_TZE200_0hg58wyk", 1, "heat", false, Access::StateSet},
        {"floor_thermostat", "_TZE200_edl8pz1k", 1, "heat", false, Access::StateSet},
        {"floor_thermostat", "_TZE204_edl8pz1k", 1, "heat", false, Access::StateSet},
        {"PRO-900Z", "_TZE204_tagezcph", 1, "heat", false, Access::StateSet},
        {"BOT-R9V-ZB", "_TZE204_wc2w9t1s", 1, "heat", false, Access::StateSet},
        {"ZG-WK-DA-Wh-Zigbee", "_TZE204_atdqo4nj", 1, "heat", false, Access::StateSet},
        {"thermosphere", "_TZE200_ha0vwoew", 1, "auto", false, Access::StateSet},
        {"3regm3h6 family", "_TZE204_3regm3h6", 1, "heat", false, Access::State},
        {"3regm3h6 family", "_TZE284_3regm3h6", 1, "heat", false, Access::State},
        {"3regm3h6 family", "_TZE204_0hcjew5p", 1, "heat", false, Access::State},
        {"3regm3h6 family", "_TZE204_6vwfjkcj", 1, "heat", false, Access::State},
        {"3regm3h6 family", "_TZE204_ouy7vpm1", 1, "heat", false, Access::State},
    };
    for (const T31Row& r : rows) t31_bool_row(r);
}

// Pro Line X10 DP111 (tuya.ts:15742-15752): from `Number(v) === 1 ? "heat" : "cool"` (a bool echo and any other value too), to enum(v === "heat" ? 1 : 0).
void t31_x10() {
    for (const char* m : {"_TZE284_rfpyqax9", "_TZE204_rfpyqax9"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char w[160];
        auto W = [&](const char* s) { std::snprintf(w, sizeof w, "t31_x10: %s: %s", m, s); return w; };
        if (!d) { check(false, W("resolves")); continue; }
        RuntimeContext& ctx = test_ctx();
        check(s_is(t31_dps(*d, {t31_e(111, 0)}, test_ctx()), "system_mode", "cool"), W("enum 0 -> cool"));
        check(s_is(t31_dps(*d, {t31_e(111, 1)}, test_ctx()), "system_mode", "heat"), W("enum 1 -> heat"));
        check(s_is(t31_dps(*d, {t31_e(111, 2)}, test_ctx()), "system_mode", "cool"), W("enum 2 -> cool (z2m: anything but 1)"));
        check(s_is(t31_dps(*d, {t31_e(111, 7)}, test_ctx()), "system_mode", "cool"), W("enum 7 -> cool"));
        check(s_is(t31_dps(*d, {t31_b(111, true)}, test_ctx()), "system_mode", "heat"), W("bool echo true -> heat"));
        check(s_is(t31_dps(*d, {t31_b(111, false)}, test_ctx()), "system_mode", "cool"), W("bool echo false -> cool"));
        const DispatchResult r = t31_dps(*d, {t31_e(111, 1)}, test_ctx());
        check(r.merged.count == 1, W("one key per report (the Bool twin reads the enum report too; the Enum row, listed last, wins the merge)"));
        const DispatchResult rb = t31_dps(*d, {t31_b(111, true)}, test_ctx());
        check(rb.merged.count == 1, W("one key per bool report (the enum row abstains)"));
        bytes_are(encode(*d, "system_mode", str("heat"), ctx), t31_we(111, 1), W("write heat -> enum 1"));
        bytes_are(encode(*d, "system_mode", str("cool"), ctx), t31_we(111, 0), W("write cool -> enum 0 (an enum, not a bool)"));
        check(!encode(*d, "system_mode", str("off"), ctx).ok, W("write off is refused"));
    }
}

// TV02-Zigbee (lib/tuya.ts:2863-2883 TV02SystemMode.to): system_mode "off" / heating_stop "ON" -> DP107 bool true; any other -> DP2 enum 1 (manual).
// The hub offers system_mode [off, heat] only (tuya.ts:11967): another word is refused.
void t31_tv02() {
    for (const char* m : {"_TZE200_sur6q7ko", "_TZE200_hue3yfsn", "_TZE200_e9ba97vf", "_TZE200_lnbfnyxd", "_TZE200_fsow0qsk", "_TZE200_lllliz3p", "_TZE200_7yoranx2",
                          "_TZE200_kds0pmmv", "_TZE200_py4cm3he", "_TZE200_wsbfwodu", "_TZE200_x9axofse", "_TZE200_lhzapfg9", "_TZE200_k1tumq4t"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char w[160];
        auto W = [&](const char* s) { std::snprintf(w, sizeof w, "t31_tv02: %s: %s", m, s); return w; };
        if (!d) { check(false, W("resolves")); continue; }
        RuntimeContext& ctx = test_ctx();
        bytes_are(encode(*d, "system_mode", str("off"), ctx), t31_wb(107, true), W("system_mode off -> DP107 bool true"));
        bytes_are(encode(*d, "system_mode", str("heat"), ctx), t31_we(2, 1), W("system_mode heat -> DP2 enum 1 (manual), not DP107 false"));
        check(!encode(*d, "system_mode", str("auto"), ctx).ok && !encode(*d, "system_mode", str("cool"), ctx).ok, W("another word is refused"));
        bytes_are(encode(*d, "heating_stop", str("ON"), ctx), t31_wb(107, true), W("heating_stop ON -> DP107 bool true"));
        bytes_are(encode(*d, "heating_stop", bval(true), ctx), t31_wb(107, true), W("heating_stop Bool true -> DP107 bool true"));
        bytes_are(encode(*d, "heating_stop", str("OFF"), ctx), t31_we(2, 1), W("heating_stop OFF -> DP2 enum 1 (manual), not DP107 false"));
        bytes_are(encode(*d, "heating_stop", bval(false), ctx), t31_we(2, 1), W("heating_stop Bool false -> DP2 enum 1"));
        check(!encode(*d, "heating_stop", str("maybe"), ctx).ok && !encode(*d, "heating_stop", uval(2), ctx).ok, W("heating_stop of no Bool form is refused"));
        // What was already right stays: the frost protection writer and the DP107 report.
        bytes_are(encode(*d, "frost_protection", str("ON"), ctx), t31_wb(10, true), W("frost_protection ON -> DP10 bool true"));
        bytes_are(encode(*d, "frost_protection", str("OFF"), ctx), t31_we(2, 1), W("frost_protection OFF -> DP2 enum 1"));
        const DispatchResult r0 = t31_dps(*d, {t31_b(107, false)}, test_ctx());
        check(s_is(r0, "system_mode", "heat") && b_is(r0, "heating_stop", false), W("DP107 false -> heat, heating_stop OFF"));
        const DispatchResult r1 = t31_dps(*d, {t31_b(107, true)}, test_ctx());
        check(s_is(r1, "system_mode", "off") && b_is(r1, "heating_stop", true), W("DP107 true -> off, heating_stop ON"));
    }
}

// GTZ10 DP2 (tuya.ts:24764-24814, lib/tuya.ts:2960-2974 thermostatSystemModeAndPresetMap). Device value -> preset / system_mode:
// 0 manual / heat, 1 auto / auto, 2 holiday / heat, 3 comfort / heat, 4 eco / heat, 5 off / off. Writes: preset {manual 0, auto 1, holiday 2,
// comfort 3, eco 4, off 5}, system_mode {heat 0, auto 1, off 5}; any other word is refused (getFromLookup throws).
void t31_gtz10() {
    for (const char* m : {"_TZE200_pbo8cj0z", "_TZE200_eo6xhfbo"}) {
        const PreparedDefinition* d = resolve("TS0601", m);
        char w[160];
        auto W = [&](const char* s) { std::snprintf(w, sizeof w, "t31_gtz10: %s: %s", m, s); return w; };
        if (!d) { check(false, W("resolves")); continue; }
        const char* preset[6] = {"manual", "auto", "holiday", "comfort", "eco", "off"};
        const char* mode[6]   = {"heat", "auto", "heat", "heat", "heat", "off"};
        for (int v = 0; v < 6; ++v) {
            const DispatchResult r = t31_dps(*d, {t31_e(2, std::uint8_t(v))}, test_ctx());
            char what[80]; std::snprintf(what, sizeof what, "DP2 %d -> preset %s, system_mode %s", v, preset[v], mode[v]);
            check(s_is(r, "preset", preset[v]) && s_is(r, "system_mode", mode[v]), W(what));
        }
        check(t31_no(t31_dps(*d, {t31_e(2, 6)}, test_ctx()), "preset") && t31_no(t31_dps(*d, {t31_e(2, 6)}, test_ctx()), "system_mode"), W("DP2 6 names nothing"));
        RuntimeContext& ctx = test_ctx();
        for (int v = 0; v < 6; ++v) {
            char what[80]; std::snprintf(what, sizeof what, "write preset %s -> DP2 enum %d", preset[v], v);
            bytes_are(encode(*d, "preset", str(preset[v]), ctx), t31_we(2, std::uint8_t(v)), W(what));
        }
        bytes_are(encode(*d, "system_mode", str("heat"), ctx), t31_we(2, 0), W("write system_mode heat -> DP2 enum 0"));
        bytes_are(encode(*d, "system_mode", str("auto"), ctx), t31_we(2, 1), W("write system_mode auto -> DP2 enum 1"));
        bytes_are(encode(*d, "system_mode", str("off"), ctx), t31_we(2, 5), W("write system_mode off -> DP2 enum 5"));
        check(!encode(*d, "system_mode", str("cool"), ctx).ok && !encode(*d, "system_mode", str("manual"), ctx).ok, W("system_mode cool / manual refused"));
        check(!encode(*d, "preset", str("heat"), ctx).ok, W("preset heat refused"));
    }
}

void t31_all() {
    t31_system_mode();
    t31_x10();
    t31_tv02();
    t31_gtz10();
}


// ---- Task 32: model and vendor names as z2m ----------------------------------------------------------------------
// Expected (model, vendor) are z2m's: the `model:` / `vendor:` of the tuya.ts definition that lists the fingerprint.
struct T32Pin { const char* model_id; const char* mfr; const char* model; const char* vendor; const char* z2m; };

void t32_model_names() {
    static const T32Pin kPins[] = {
        {"TS0601", "_TZE204_v6iczj35", "ZB-DG03", "Spacetronik", "tuya.ts:5247-5248"},
        {"TS0601", "_TZE204_ai4rqhky", "HS2SA-1", "Heiman", "tuya.ts:13848-13849"},
        {"TS0601", "_TZE284_mul9abs3", "AE-720K", "ACMELEC", "tuya.ts:25956-25957"},
        {"TS0601", "_TZE200_0zaf1cr8", "TS0601_smoke_1", "Tuya", "tuya.ts:13817-13818"},
        {"TS0601", "_TZE200_ioxkjvuz", "GA01", "Meian", "tuya.ts:5228-5229"},
        {"TS0601", "_TZE284_6ycgarab", "TS0601_smoke_co", "Tuya", "tuya.ts:14036-14037"},
        {"TS0601", "_TZE200_dhke3p9w", "F00YK04-18-1", "FORIA", "tuya.ts:4552-4553"},
        // hand-made names that were not z2m's: another model name, only the vendor, a raw fingerprint as the model
        {"TS0601", "_TZE200_wfxuhoea", "GDC311ZBQ1", "Tuya", "tuya.ts:16490-16492"},
        {"TS0601", "_TZE284_hkdl5fmv", "TS0601_rcbo", "Tuya", "tuya.ts:16891-16893"},
        {"TS0601", "_TZE204_tgl8i2np", "TS0601_cover_12", "Tuya", "tuya.ts:27796-27798"},
        {"TS0601", "_TZE284_a0hirjnh", "TS0601_cover_12", "Tuya", "tuya.ts:27796-27798"},
        {"TS0601", "_TZE284_zofmmt9s", "ZSM-01", "Novato", "tuya.ts:3373-3375"},
        {"TS0601", "_TZE284_hyssaqjk", "QZ-4x4-6 W/B", "Nova Digital", "tuya.ts:7812-7814"},
        {"TS0601", "_TZE200_rgeapp2c", "_TZE200_rgeapp2c", "Tuya", "tuya.ts:10652-10654"},
    };
    for (const T32Pin& p : kPins) {
        const PreparedDefinition* d = resolve(p.model_id, p.mfr);
        char w[240];
        std::snprintf(w, sizeof w, "t32_model_names: %s/%s -> model %s (z2m %s)", p.model_id, p.mfr, p.model, p.z2m);
        check(d && d->model && std::strcmp(d->model, p.model) == 0, w);
        std::snprintf(w, sizeof w, "t32_model_names: %s/%s -> vendor %s (z2m %s)", p.model_id, p.mfr, p.vendor, p.z2m);
        check(d && d->vendor && std::strcmp(d->vendor, p.vendor) == 0, w);
    }
    // The brand z2m spells NEO / TNCE (tuya.ts:22083, :14177) is spelled Neo / Tnce by the other ZHAC definitions of that brand: these two
    // definitions get the model only and keep their vendor until the casing is settled for the whole brand.
    const PreparedDefinition* neo = resolve("TS0601", "_TZE204_kyhbrfyl");
    check(is(neo, "NAS-PS09B2"), "t32_model_names: _TZE204_kyhbrfyl -> model NAS-PS09B2 (tuya.ts:22081-22083)");
    const PreparedDefinition* tnce = resolve("TS0601", "_TZE204_m64smti7");
    check(is(tnce, "RMDZB-1PNL63"), "t32_model_names: _TZE204_m64smti7 -> model RMDZB-1PNL63 (tuya.ts:14175-14177)");
}

// A registered definition whose model is still `TSxxxx__<manufacturer>` after the rename: none, except these. Each one is either a stub
// SYNTHESIS S4 sends to its own task (Tasks 37-44 repoint or replace it and name the result), the def that serves two z2m models
// (STB3L-125-ZJ / ZXB3-125), or serves a fingerprint tuya.ts does not list (z2m names it in another brand file).
bool t32_generated(const char* model) {
    if (std::strlen(model) < 8 || model[0] != 'T' || model[1] != 'S' || model[6] != '_' || model[7] != '_') return false;
    for (int i = 2; i < 6; ++i)
        if (!std::isxdigit(static_cast<unsigned char>(model[i])) || std::islower(static_cast<unsigned char>(model[i]))) return false;
    return true;
}

void t32_no_generated_names() {
    static const char* const kLeft[] = {
        "TS004F__TZ3000_402vrq2i", "TS004F__TZ3000_gwkzibhs",
        "TS0601__TZE200_2dpplnsn", "TS0601__TZE200_npj9bug3",
        "TS0601__TZE200_wrmhp6b3", "TS0601__TZE200_wv90ladg", "TS0601__TZE200_xby0s3ta", "TS0601__TZE200_znzs7yaw", "TS0601__TZE200_zyrdrmno",
        "TS0601__TZE204_bvfld3xc", "TS0601__TZE204_wbhaespm", "TS0601__TZE284_aaeaifez", "TS0601__TZE284_awepdiwi",
        "TS0601__TZE284_koxaopnk",
    };
    int generated = 0, unexpected = 0;
    for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) {
        const PreparedDefinition* d = devices::tuya::kTuyaRegistry[i];
        if (!d || !d->model || !t32_generated(d->model)) continue;
        ++generated;
        bool listed = false;
        for (const char* l : kLeft) listed |= std::strcmp(l, d->model) == 0;
        if (!listed) {
            ++unexpected;
            if (unexpected <= 10) std::printf("  t32: Tuya definition still named %s\n", d->model);
        }
    }
    check(unexpected == 0, "t32_no_generated_names: no Tuya definition keeps a generated TSxxxx__<manufacturer> model but the listed ones");
    check(generated <= static_cast<int>(sizeof(kLeft) / sizeof(kLeft[0])), "t32_no_generated_names: the listed ones are at most 14 (later tasks only shrink the list)");
}

void t32_all() {
    t32_model_names();
    t32_no_generated_names();
}


// ---- Task 33: white labels ----------------------------------------------------------------------------------------
// One row per registered definition a z2m definition with white labels reaches (see the header comment): a (model id, manufacturer) that
// resolves to it and z2m's list for it. Generated from z2m's whiteLabel lists by scripts/white_labels.py.
#include "test_parity_tuya_t33_white_labels.inc"

bool t33_has(const PreparedDefinition* d, const char* vendor, const char* model) {
    if (!d) return false;
    for (std::size_t i = 0; i < d->white_labels_count; ++i)
        if (std::strcmp(d->white_labels[i].vendor, vendor) == 0 && std::strcmp(d->white_labels[i].model, model) == 0) return true;
    return false;
}

// The definition's list is exactly `want`: same pairs in the same order, nothing else.
bool t33_is(const PreparedDefinition* d, const WhiteLabel* want, std::size_t n) {
    if (!d || d->white_labels_count != n) return false;
    for (std::size_t i = 0; i < n; ++i)
        if (std::strcmp(d->white_labels[i].vendor, want[i].vendor) != 0 || std::strcmp(d->white_labels[i].model, want[i].model) != 0) return false;
    return true;
}

template <std::size_t N>
bool t33_is(const PreparedDefinition* d, const WhiteLabel (&want)[N]) { return t33_is(d, want, N); }

// Same pairs, any order (a definition that already had z2m's set keeps its own order), each once.
bool t33_same_set(const PreparedDefinition* d, const WhiteLabel* want, std::size_t n) {
    if (!d || d->white_labels_count != n) return false;
    for (std::size_t i = 0; i < n; ++i) {
        bool found = false;
        for (std::size_t j = 0; j < n && !found; ++j)
            found = std::strcmp(d->white_labels[j].vendor, want[i].vendor) == 0 && std::strcmp(d->white_labels[j].model, want[i].model) == 0;
        if (!found) return false;
    }
    return true;
}

void t33_white_labels() {
    // TS0203 (tuya.ts:3576-3607): zigbeeModel TS0203 / AY-101Z, 20 white labels, the AOYAN one carries a modelID fingerprint.
    static const WhiteLabel kTs0203[] = {
        {"CR Smart Home", "TS0203"}, {"Tuya", "iH-F001"}, {"Tesla Smart", "TSL-SEN-DOOR"}, {"Cleverio", "SS100"}, {"AOYAN", "AY-101Z"},
        {"Niceboy", "ORBIS Windows & Door Sensor"}, {"Tuya", "ZD06"}, {"Tuya", "ZD08"}, {"Tuya", "MC500A"}, {"Tuya", "19DZT"}, {"Tuya", "DS04"},
        {"Moes", "ZSS-JM-GWM-C-MS"}, {"Moes", "ZSS-S01-GWM-C-MS"}, {"Moes", "ZSS-X-GWM-C"}, {"Luminea", "ZX-5232"}, {"QA", "QASD1"},
        {"Nous", "E3"}, {"Woox", "R7047"}, {"Wing", "WZDA1"}, {"Mowe", "MW811D"},
    };
    const PreparedDefinition* ts0203 = resolve("TS0203", nullptr);
    check(is(ts0203, "TS0203") && t33_has(ts0203, "AOYAN", "AY-101Z"), "t33_white_labels: TS0203 includes AOYAN / AY-101Z (tuya.ts:3588-3592)");
    check(t33_is(ts0203, kTs0203), "t33_white_labels: TS0203 has z2m's 20 white labels in z2m's order (tuya.ts:3583-3607)");
    check(resolve("AY-101Z", nullptr) == ts0203, "t33_white_labels: the AY-101Z model id is the same definition");

    // TS0207_water_leak_detector (tuya.ts:6143-6183): 14 white labels.
    static const WhiteLabel kTs0207[] = {
        {"CR Smart Home", "TS0207"}, {"AOYAN", "AY222Z"}, {"HYSYIOT", "HS222Z"}, {"Meian", "SW02"}, {"Aubess", "IH-K665"}, {"HOBEIAN", "ZG-222ZA"},
        {"Tuya", "_TZ3000_mqiev3jk"}, {"Tuya", "TS0207_water_leak_detector_1"}, {"Tuya", "TS0207_water_leak_detector_3"}, {"Moes", "ZSS-QY-WL-C-MS"},
        {"Tuya", "899WZ"}, {"Niceboy", "ORBIS Water Sensor"}, {"Nous", "E4"}, {"Mowe", "MW815R"},
    };
    const PreparedDefinition* ts0207 = resolve("TS0207", nullptr);
    check(is(ts0207, "TS0207_water_leak_detector") && t33_is(ts0207, kTs0207), "t33_white_labels: TS0207_water_leak_detector has z2m's 14 (tuya.ts:6150-6182)");

    // TS0601_smoke_co (_TZE284_6ycgarab; JKD-513COM-Z tuya.ts:14039), TS0601_smoke_3 (_TZE200_ux5v4dbd; SMOAL024 :13905), GDC311ZBQ1 (_TZE200_wfxuhoea; :16496).
    const PreparedDefinition* smoke_co = resolve("TS0601", "_TZE284_6ycgarab");
    check(is(smoke_co, "TS0601_smoke_co") && t33_has(smoke_co, "Moes", "JKD-513COM-Z"), "t33_white_labels: TS0601_smoke_co includes Moes / JKD-513COM-Z");
    const PreparedDefinition* smoke_3 = resolve("TS0601", "_TZE200_ux5v4dbd");
    check(smoke_3 && t33_has(smoke_3, "KnockautX", "SMOAL024"), "t33_white_labels: TS0601_smoke_3 includes KnockautX / SMOAL024");
    const PreparedDefinition* gdc = resolve("TS0601", "_TZE200_wfxuhoea");
    check(is(gdc, "GDC311ZBQ1") && t33_has(gdc, "LoraTap", "GDC311ZBQ1"), "t33_white_labels: GDC311ZBQ1 includes LoraTap / GDC311ZBQ1");

    // A z2m whiteLabel without a vendor takes the definition's (index.ts:513): ZS-300Z's `{model: "ZS-304Z"}` is Arteco / ZS-304Z (tuya.ts:27883).
    const PreparedDefinition* zs = resolve("TS0601", "_TZE284_k7p2q5d9");
    check(is(zs, "ZS-300Z") && t33_has(zs, "Arteco", "ZS-302Z") && t33_has(zs, "Arteco", "ZS-304Z"), "t33_white_labels: ZS-300Z has Arteco / ZS-302Z and Arteco / ZS-304Z");

    // z2m lists no `Nova Digital / SYZB-6W` on TS0601_switch_6_gang (that is its own definition, nova_digital.ts:114), no `Moes / ZC-LS02` on
    // TS0601_cover_10 (moes.ts:914) and no `Tuya / 872WZ` on ME201WZ (tuya.ts:24883-24886: ME202WZ); they were ZHAC cross-links.
    const PreparedDefinition* sw6 = resolve("TS0601", "_TZE200_mwvfvw8g");
    check(is(sw6, "TS0601_switch_6_gang") && !t33_has(sw6, "Nova Digital", "SYZB-6W") && t33_has(sw6, "Ekaza", "EKGD-T4085P-4Z") &&
          t33_has(sw6, "JWCOM", "SA-ZB417F-BR"), "t33_white_labels: TS0601_switch_6_gang lists z2m's white labels, not SYZB-6W");
    const PreparedDefinition* cov10 = resolve("TS0601", "_TZE200_clm4gdw4");
    check(is(cov10, "TS0601_cover_10") && !t33_has(cov10, "Moes", "ZC-LS02"), "t33_white_labels: TS0601_cover_10 does not list Moes / ZC-LS02");
    const PreparedDefinition* me201 = resolve("TS0601", "_TZE284_kyyu8rbj");
    check(is(me201, "ME201WZ") && t33_has(me201, "Tuya", "ME202WZ") && !t33_has(me201, "Tuya", "872WZ"), "t33_white_labels: ME201WZ lists ME202WZ, not 872WZ");

    // Fix round 1 (review M4): z2m gives Nova Digital ZTS-8W-B (`_TZE204_nvxorhcj`, nova_digital.ts:159-161) and Nous D4Z (`_TZE204_loejka0i`,
    // `_TZE284_loejka0i`, `_TZE200_loejka0i`, nous.ts:263-265) their own definitions and no tuya.ts definition lists either as a white label;
    // ZHAC serves both with a definition of their own, so the eight TS0601_switch_8 and the two SDM01 definitions that carried them lose them.
    check(is(resolve("TS0601", "_TZE204_nvxorhcj"), "ZTS-8W-B"), "t33_white_labels: _TZE204_nvxorhcj is the ZTS-8W-B definition");
    check(is(resolve("TS0601", "_TZE204_loejka0i"), "D4Z") && is(resolve("TS0601", "_TZE284_loejka0i"), "D4Z"), "t33_white_labels: _TZE204_loejka0i / _TZE284_loejka0i are the D4Z definition");
    static const char* const kSwitch8[] = {"_TZE200_vmcgja59", "_TZE204_dvosyycn", "_TZE284_dvosyycn", "_TZE200_wktrysab", "_TZE204_wktrysab",
                                           "_TZE204_tdhnhhiy", "_TZE204_ad2jkxwh", "_TZE204_72bewjky"};
    for (const char* mfr : kSwitch8) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        char w[160];
        std::snprintf(w, sizeof w, "t33_white_labels: TS0601_switch_8 %s carries no white label (z2m lists none)", mfr);
        check(is(d, "TS0601_switch_8") && d->white_labels_count == 0, w);
    }
    for (const char* mfr : {"_TZE200_ugekduaj", "_TZE204_ugekduaj"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        char w[160];
        std::snprintf(w, sizeof w, "t33_white_labels: SDM01 %s carries no white label (z2m lists none)", mfr);
        check(is(d, "SDM01") && d->white_labels_count == 0 && !t33_has(d, "Nous", "D4Z"), w);
    }
    // The hobeian ZG-106Z / HS106Z ids are served by this definition (test_domraem_parity.cpp:564), so the names stay on it.
    const PreparedDefinition* ts0222 = resolve("ZG-106Z", "HOBEIAN");
    check(is(ts0222, "TS0222") && t33_has(ts0222, "HOBEIAN", "ZG-106Z") && t33_has(ts0222, "HYSYIOT", "HS106Z"), "t33_white_labels: TS0222 keeps HOBEIAN ZG-106Z and HYSYIOT HS106Z");

    // No definition lists its own (vendor, model) as a white label.
    int own = 0;
    for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) {
        const PreparedDefinition* d = devices::tuya::kTuyaRegistry[i];
        if (d && d->model && d->vendor && t33_has(d, d->vendor, d->model)) {
            if (++own <= 5) std::printf("  t33: %s / %s lists itself\n", d->vendor, d->model);
        }
    }
    check(own == 0, "t33_white_labels: no Tuya definition lists its own (vendor, model) as a white label");
}

// Every row: the fingerprint resolves to a definition that has exactly z2m's pairs (a pair z2m does not list is a failure too, as is a repeat).
void t33_table() {
    constexpr std::size_t kRows = sizeof(kT33Rows) / sizeof(kT33Rows[0]);
    check(kRows >= 500, "t33_table: the generated table has its rows");
    for (const T33Row& r : kT33Rows) {
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        char w[300];
        std::snprintf(w, sizeof w, "t33_table: %s/%s (z2m %s) has z2m's %zu white labels", r.model_id, r.manufacturer ? r.manufacturer : "-", r.z2m_model, r.count);
        const bool ok = t33_same_set(d, r.list, r.count);
        check(ok, w);
        if (!ok && d) {
            std::printf("    got %zu:", std::size_t(d->white_labels_count));
            for (std::size_t i = 0; i < d->white_labels_count && i < 4; ++i) std::printf(" %s/%s;", d->white_labels[i].vendor, d->white_labels[i].model);
            std::printf("\n");
        }
    }
}

// One table per z2m definition: the definitions one z2m definition reaches share its array (one copy in flash). A table is never shared by
// content between two z2m definitions' new lists (the arrays the earlier rounds shared by content are untouched: their users have z2m's list).
void t33_shared_tables() {
    std::size_t sw6 = 0;
    const PreparedDefinition* first = nullptr;
    for (const T33Row& r : kT33Rows) {
        if (std::strcmp(r.z2m_model, "TS0601_switch_6_gang") != 0) continue;
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        if (!d || !d->white_labels) continue;
        if (!first) first = d;
        if (d->white_labels == first->white_labels) ++sw6;
    }
    check(sw6 > 5, "t33_shared_tables: the TS0601_switch_6_gang definitions point at one array");
    // Fix round 1 (review M3): the TS0601_cover definition serves the TS0601_cover_1 ids and the M3TYW-2.0-13 id; M3TYW lists no names, so it uses the one
    // TS0601_cover_1 array, not a second one with the same 25 pairs.
    const PreparedDefinition* cover = resolve("TS0601", "_TZE204_xu4a5rhj");
    const PreparedDefinition* cover1 = resolve("TS0601", "_TZE200_zpzndjez");
    check(cover && cover1 && cover != cover1 && cover->white_labels && cover->white_labels == cover1->white_labels,
          "t33_shared_tables: TS0601_cover and a TS0601_cover_1 definition share one array");
    const PreparedDefinition* a = resolve("TS0601", "_TZE200_mwvfvw8g");
    const PreparedDefinition* b = resolve("TS0601", "_TZE200_aqnazj70");
    check(a && b && a != b && a->white_labels && b->white_labels && a->white_labels != b->white_labels,
          "t33_shared_tables: a switch_6_gang and a TS0601_switch_4_gang_1 definition do not share an array");
}

// Task 30 carry: `_TZ3000_lqmvrwa2` (SEDEA eTH730) is its own definition, split off z2m's TS0201 (tuya.ts:1921, :8837); it and the other
// TS0201 splits get the 13 white labels of z2m's TS0201 (tuya.ts:8829-8845, BlitzWolf BW-IS4 included).
void t33_split_defs() {
    static const WhiteLabel kTs0201[] = {
        {"BlitzWolf", "BW-IS4"}, {"Tuya", "TS0201_1"}, {"Tuya", "ZTH01/ZTH02"}, {"Tuya", "ZY-ZTH02"}, {"SEDEA", "eTH730"}, {"Moes", "ZSS-S01-TH"},
        {"Danfoss", "014G2480"}, {"Tuya", "HS09"}, {"Nedis", "ZBSC10WT"}, {"Tuya", "TH09Z"}, {"Tuya", "ZTH05_1"}, {"Tuya", "TS0201_2"},
        {"Shenzhen Forever Young Technology", "UZ-05T"},
    };
    const PreparedDefinition* plain = resolve("TS0201", "_TZ3000_other");
    const PreparedDefinition* lq = resolve("TS0201", "_TZ3000_lqmvrwa2");
    check(plain && lq && plain != lq, "t33_split_defs: _TZ3000_lqmvrwa2 is not the plain TS0201 definition");
    check(t33_is(lq, kTs0201), "t33_split_defs: the _TZ3000_lqmvrwa2 definition has all 13 white labels of TS0201 (Task 30 carry, review M3)");
    check(t33_is(resolve("TS0201", "_TZ3000_isw9u95y"), kTs0201), "t33_split_defs: _TZ3000_isw9u95y (TH09Z) is a TS0201 split with the same 13");
    // The plain TS0201 keeps what it had: SEDEA eTH730 is the `_TZ3000_lqmvrwa2` definition's label, as Hejhome GKZ-SA141 is the TS0216 split's (Task 9).
    check(plain && plain->white_labels_count == 12 && !t33_has(plain, "SEDEA", "eTH730") && t33_has(plain, "BlitzWolf", "BW-IS4") &&
          t33_has(plain, "Shenzhen Forever Young Technology", "UZ-05T"), "t33_split_defs: the plain TS0201 has the other 12, not SEDEA / eTH730");
    // Elivco LSPA9 / Girier JR-ZPM03 `_TZ3000_okaz9tjs` is named by TS011F_plug_1 and TS011F_plug_3 (tuya.ts:13549, :13730): the union on its own definition.
    const PreparedDefinition* okaz = resolve("TS011F", "_TZ3000_okaz9tjs");
    const PreparedDefinition* ts011f = resolve("TS011F", nullptr);
    check(okaz && ts011f && okaz != ts011f && t33_has(okaz, "Elivco", "LSPA9") && t33_has(okaz, "Girier", "JR-ZPM03"),
          "t33_split_defs: _TZ3000_okaz9tjs has Elivco / LSPA9 and Girier / JR-ZPM03");
    check(ts011f && !t33_has(ts011f, "Elivco", "LSPA9") && t33_has(ts011f, "Girier", "JR-ZPM03"), "t33_split_defs: the generic TS011F has the Girier one, not Elivco / LSPA9");
    // The plain TS0216 carries none (Task 9, tuya.ts:15515): the Hejhome label is _TYZB01_sbpc1zrb's.
    const PreparedDefinition* sbpc = resolve("TS0216", "_TYZB01_sbpc1zrb");
    const PreparedDefinition* ts0216 = resolve("TS0216", nullptr);
    check(sbpc && ts0216 && sbpc != ts0216 && t33_has(sbpc, "Hejhome", "GKZ-SA141") && ts0216->white_labels_count == 0,
          "t33_split_defs: Hejhome / GKZ-SA141 is on the _TYZB01_sbpc1zrb TS0216 only");
}

void t33_all() {
    t33_white_labels();
    t33_table();
    t33_shared_tables();
    t33_split_defs();
}

#include "test_parity_tuya_t34_power_source.inc"

// The field shares the byte of the two Tuya flags: the 32-bit layout is packed with no tail padding, a plain byte would cost 4 per definition
// (~22 KB over ~5,500). 184 is the 64-bit host's size (108 on riscv32, checked with riscv32-esp-elf-g++ -mstrict-align).
static_assert(sizeof(void*) != 8 || sizeof(PreparedDefinition) == 184, "PreparedDefinition grew: keep power_source_when_unknown in the flags byte");
static_assert(offsetof(PreparedDefinition, meter_poll) - offsetof(PreparedDefinition, tuya_time_start) == 2,
              "tuya_time_start, the flags byte, meter_poll: the new field must not take a byte of its own");

// (model id, manufacturer) -> the definition has this when-unknown code and this always-wins override.
void t34_expect(const char* label, const char* model_id, const char* manufacturer, std::uint8_t when_unknown, std::uint8_t force) {
    const PreparedDefinition* d = resolve(model_id, manufacturer);
    char w[240];
    std::snprintf(w, sizeof w, "t34_power_source: %s (%s/%s) when_unknown %#04x override %#04x", label, model_id, manufacturer ? manufacturer : "-", when_unknown, force);
    check(d && d->power_source_when_unknown == when_unknown && d->power_source_override == force, w);
}

void t34_power_source() {
    // tuya.modernExtend.tuyaOnOff (lib/tuya.ts:5338) -> "Mains (single phase)" when unknown: TS011F_plug_1 (tuya.ts:13519), by its own
    // fingerprint and by the owner's Elivco LSPA9 (_TZ3000_okaz9tjs, a white label of plug_1).
    t34_expect("TS011F_plug_1", "TS011F", "_TZ3008_tary5dvv", 0x01, 0);
    t34_expect("TS011F_plug_1 (LSPA9)", "TS011F", "_TZ3000_okaz9tjs", 0x01, 0);
    // m.battery() with its default percentage reporting (modernExtend.ts:517) -> "Battery": IH-K009 (tuya.ts:8883), TS0222_solar_light (:16283,
    // m.illuminance() + m.battery(), a macro-built definition), TS0901 (:26090, m.battery() + m.light(): the battery extend runs first, so the
    // light's "Mains (single phase)" no longer finds the power source unknown).
    t34_expect("IH-K009", "TS0201", "_TZ3000_dowj6gyi", 0x03, 0);
    t34_expect("TS0222_solar_light", "TS0222", "_TZ3000_j6adk9id", 0x03, 0);
    t34_expect("TS0901", "TS0901", nullptr, 0x03, 0);
    // m.onOff() (modernExtend.ts:656) in a macro-built definition: TS0002_basic (tuya.ts, tuyaOnOff); TS0001 serves one fingerprint of the
    // Scimagic 1-ZB-WSD too (tuyaBase only, no power source) and keeps the Tuya TS0001 value (S4 stray, a later task repoints it).
    t34_expect("TS0002_basic", "TS0002", "_TZ3000_01gpyda5", 0x01, 0);
    t34_expect("TS0001", "TS0001", nullptr, 0x01, 0);
    // `_TZE21C_i2ij4rb3` was a stray on the plain TS0001 (mains when unknown) until Task 39 gave it z2m's 1-ZB-WSD definition (tuya.ts:26601-26606,
    // tuyaBase({dp: true}); z2m's own configure leaves the power source Unknown, task-34-z2m-power-source.json): none.
    t34_expect("1-ZB-WSD (Scimagic, was the TS0001 stray)", "TS0001", "_TZE21C_i2ij4rb3", 0x00, 0);
    // m.forcePowerSource({powerSource: "Mains (single phase)"}): always wins, so the override and no when-unknown value. TS0601_cover_8
    // (tuya.ts:10772), ZM25TQ (:10834), TS0012_switch_module (:14857), TS0013_switch_module (:14919, macro), AY-601ZL (:14958), ME201WZ
    // (:24897), TLC2206 (:24945), 872WZ (:24977).
    t34_expect("TS0601_cover_8", "TS0601", "_TZE200_g5xqosu7", 0, 0x01);
    t34_expect("ZM25TQ", "TS0601", "_TZE200_fzo2pocs", 0, 0x01);
    t34_expect("TS0012_switch_module", "TS0012", nullptr, 0, 0x01);
    t34_expect("TS0013_switch_module", "TS0013", "_TZ3000_ypgri8yz", 0, 0x01);
    t34_expect("AY-601ZL", "AY-601ZL", nullptr, 0, 0x01);
    t34_expect("ME201WZ", "TS0601", "_TZE284_kyyu8rbj", 0, 0x01);
    t34_expect("TLC2206", "TS0601", "_TZE200_lvkk0hdg", 0, 0x01);
    t34_expect("872WZ", "TS0601", "_TZE204_7yyuo8sr", 0, 0x01);
    // `device.powerSource = "Mains (single phase)"` in the definition's own configure (tuya.ts:14787-14806 TS0011 / TS0012 family,
    // :18670 / :18698) is the same always-wins assignment: TS0011 keeps its override.
    t34_expect("TS0011", "TS0011", nullptr, 0, 0x01);
    // tuyaBase({dp: true}) alone (CTL-Mini-DTP-TYZ/AC, tuya.ts:2780) sets nothing.
    t34_expect("CTL-Mini-DTP-TYZ/AC", "TS0601", "_TZE284_5qfrnbqs", 0, 0);
    // The field holds the codes the z2m side uses and nothing wider: 2 bits, 0x01 and 0x03.
    PreparedDefinition x{};
    x.power_source_when_unknown = 0x03;
    check(x.power_source_when_unknown == 0x03 && !x.tuya_query_on_configure && !x.tuya_accepts_data_request && x.meter_poll == 0,
          "t34_power_source: 0x03 fits the 2-bit field without touching the Tuya flags of its byte");
    x.tuya_query_on_configure = true; x.tuya_accepts_data_request = true;
    check(x.power_source_when_unknown == 0x03 && x.tuya_query_on_configure && x.tuya_accepts_data_request,
          "t34_power_source: the flags of the byte do not disturb the field");
}

// Every row of the generated table: the fingerprint resolves to a definition with z2m's outcome; a def never has both fields.
void t34_table() {
    constexpr std::size_t kRows = sizeof(kT34Rows) / sizeof(kT34Rows[0]);
    check(kRows >= 150, "t34_table: the generated table has its rows");
    for (const T34Row& r : kT34Rows) {
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        char w[300];
        std::snprintf(w, sizeof w, "t34_table: %s/%s (z2m %s) when_unknown %#04x override %#04x", r.model_id, r.manufacturer ? r.manufacturer : "-", r.z2m_model, r.when_unknown, r.force);
        check(d && d->power_source_when_unknown == r.when_unknown && d->power_source_override == r.force, w);
    }
    // The when-unknown value is only ever one z2m uses (0x01, 0x03), and a definition with an always-wins override has none of its own.
    int bad = 0;
    for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) {
        const PreparedDefinition* d = devices::tuya::kTuyaRegistry[i];
        if (!d) continue;
        const unsigned wu = d->power_source_when_unknown;
        if (wu == 0x02 || (d->power_source_override && wu)) {
            if (++bad <= 5) std::printf("  t34: %s / %s: when_unknown %u with override %u\n", d->vendor, d->model, wu, (unsigned)d->power_source_override);
        }
    }
    check(bad == 0, "t34_table: no Tuya definition has an impossible code or both a when-unknown value and an override");
}

void t34_all() {
    t34_power_source();
    t34_table();
}

// ── Task 35: fractional bounds and dropped enum labels (S11) ──────────────────────────────────────────────────────────────────────────────
// z2m's numeric exposes carry min / max / step like 5..30 / 0.5, -9.5..9.5 / 0.5, 0..9.5 / 0.15 (tuya.ts withSetpoint, withLocalTemperatureCalibration,
// withValueStep). Expose::value_decimals holds them: min, max and step in units of 10^-decimals (types.hpp). kT35Rows is the oracle's own output
// (z2m_oracle/dump.js, per fingerprint for a dynamic list) for every fingerprint whose definition exposes the key as a Numeric. Enum labels the generator
// dropped (a label with `/` or `+`): lookup({off: 0, "off/on": 1, on: 2}) DP12 `indicator` (tuya.ts:18413), lookup({mon_sun: 0, "mon_fri+sat+sun": 1,
// separate: 2}) TV02 DP31 `working_day` (:12036-12041), lookup({Normal: 0, "Occupancy detection": 1}) MTD085-ZB DP120 `distance_report_mode` (:25420-25426).
// The shared Numeric writer rounds as z2m does (convertDecimalValueTo4ByteHexArray, lib/tuya.ts:589: `Math.round`, a half goes up: -0.5 -> 0, -1.5 -> -1).
#include "test_parity_tuya_t35_bounds.inc"

bool t35_near(double a, double b) { return std::fabs(a - b) <= 1e-9 * std::max(1.0, std::fabs(b)); }

// The row of `key` as the definition for (model id, manufacturer) lists it; null when the fingerprint, the key or the Numeric type is missing.
const Expose* t35_row(const char* mid, const char* mfr, const char* key, const PreparedDefinition** out = nullptr) {
    const PreparedDefinition* d = resolve(mid, mfr);
    if (out) *out = d;
    const Expose* x = d ? find_expose(*d, key) : nullptr;
    return x && x->type == ExposeType::Numeric ? x : nullptr;
}

// A row's raw fields: min, max, step as stored (units of 10^-decimals) and the decimals.
bool t35_raw(const char* mid, const char* mfr, const char* key, int mn, int mx, int st, int dec, const char* what) {
    const Expose* x = t35_row(mid, mfr, key);
    const bool ok = x && x->value_min == mn && x->value_max == mx && x->value_step == st && x->value_decimals == dec;
    if (!ok && x) std::printf("  %s: stored %d, %d, %d, decimals %d\n", what, (int)x->value_min, (int)x->value_max, (int)x->value_step, (int)x->value_decimals);
    check(ok, what);
    return ok;
}

// Every z2m row: the fingerprint's definition has z2m's numbers (in the unit of the expose).
void t35_table() {
    constexpr std::size_t kRows = sizeof(kT35Rows) / sizeof(kT35Rows[0]);
    check(kRows >= 500, "t35_table: the generated table has its rows");
    for (const T35Row& r : kT35Rows) {
        char w[300];
        const Expose* x = t35_row(r.model_id, r.manufacturer, r.key);
        std::snprintf(w, sizeof w, "t35_table: %s/%s (z2m %s) `%s` is a Numeric expose", r.model_id, r.manufacturer ? r.manufacturer : "-", r.z2m_model, r.key);
        if (!x) { check(false, w); continue; }
        const bool mn = r.min == kNo || t35_near(expose_min(*x), r.min);
        const bool mx = r.max == kNo || t35_near(expose_max(*x), r.max);
        const bool st = r.step == kNo || t35_near(expose_step(*x), r.step);
        if (!(mn && mx && st))
            std::printf("  t35_table: %s/%s `%s`: z2m %g..%g step %g (z2m %s), ZHAC %g..%g step %g\n", r.model_id, r.manufacturer ? r.manufacturer : "-", r.key,
                        r.min == kNo ? NAN : r.min, r.max == kNo ? NAN : r.max, r.step == kNo ? NAN : r.step, r.z2m_model, expose_min(*x), expose_max(*x), expose_step(*x));
        std::snprintf(w, sizeof w, "t35_table: %s/%s (z2m %s) `%s` has z2m's min, max and step", r.model_id, r.manufacturer ? r.manufacturer : "-", r.z2m_model, r.key);
        check(mn && mx && st, w);
    }
}

// The Tuya setData frame a write produced: dp, wire type, data (header: 01 00 00 | status 00, sequence 01).
struct T35Wire { bool ok = false; std::uint8_t dp = 0, type = 0; Bytes data; };
T35Wire t35_wire(const Enc& e) {
    T35Wire w{};
    if (!e.ok || e.cluster != 0xEF00 || e.frame.size() < 9) return w;
    const std::size_t len = (static_cast<std::size_t>(e.frame[7]) << 8) | e.frame[8];
    if (e.frame.size() < 9 + len) return w;
    w.ok = true; w.dp = e.frame[5]; w.type = e.frame[6];
    w.data.assign(e.frame.begin() + 9, e.frame.begin() + 9 + static_cast<std::ptrdiff_t>(len));
    return w;
}

// What a decimal write does on the wire. `accepted`: the writer takes a Float. `exact`: the same number comes back from the device's own report of that
// datapoint. `scaled`: it does not (the device scale is coarser than the expose step: z2m's own raw converters); `negative_half`: such a row whose
// negative value lands on a half of the device scale (the Math.round rows).
struct T35Stats { int rows = 0, accepted = 0, exact = 0, scaled = 0, other = 0, negative_half = 0; };

// A value of the row's own grid inside its range, with a fraction: one step above the middle (20.5 on 5..35 step 0.5, 0.1 on -9..9 step 0.1).
double t35_pick(const Expose& x) {
    const double mn = expose_min(x), mx = expose_max(x), st = expose_step(x);
    if (!x.value_step || mx <= mn) return 3 * (st > 0 ? st : 0.5);
    const double mid = mn + std::floor((mx - mn) / st / 2.0 + 0.5) * st;
    return mid + st <= mx + 1e-9 ? mid + st : mid;
}

void t35_write_one(const PreparedDefinition& d, const char* mid, const char* mfr, const char* key, double v, T35Stats& st, bool verbose) {
    RuntimeContext& ctx = test_ctx();
    char w[300];
    std::snprintf(w, sizeof w, "t35_float_write: %s/%s `%s` accepts the decimal %g", mid, mfr ? mfr : "-", key, v);
    ++st.rows;
    const Enc e = encode(d, key, real(static_cast<float>(v)), ctx);
    check(e.ok, w);
    if (!e.ok) { if (verbose) std::printf("T35_NO_WRITER|%s|%s|%s\n", mid, mfr ? mfr : "", key); return; }
    ++st.accepted;
    const T35Wire wire = t35_wire(e);
    if (!wire.ok || wire.type != 0x02 || wire.data.size() != 4) { ++st.other; return; }
    const DispatchResult back = tuya_report(d, wire.dp, wire.type, wire.data, test_ctx());
    const double got = f_of(back, key);
    if (got < -1e17) { ++st.other; return; }
    // the device scale (decoding 1000 gives 1000 / divisor); scripts/t35_scale_check.py compares it with z2m's own converter's
    const DispatchResult k = tuya_report(d, wire.dp, wire.type, Bytes{0, 0, 0x03, 0xE8}, test_ctx());
    const double unit = f_of(k, key) / 1000.0;
    if (verbose && v > 0) std::printf("T35_UNIT|%s|%s|%s|%g\n", mid, mfr ? mfr : "", key, unit);
    if (std::fabs(got - v) <= 1e-4 * std::max(1.0, std::fabs(v))) { ++st.exact; return; }
    ++st.scaled;
    // where the value falls on the device scale
    const double n = unit > 0 ? std::fabs(v / unit) : 0.0;
    const bool half = v < 0 && std::fabs((n - std::floor(n)) - 0.5) < 1e-3;
    if (half) ++st.negative_half;
    if (verbose) std::printf("  t35_scaled: %s/%s `%s` writes %g -> device %d (reads back %g)%s\n", mid, mfr ? mfr : "-", key, v,
                             (int)((wire.data[0] << 24) | (wire.data[1] << 16) | (wire.data[2] << 8) | wire.data[3]), got, half ? "  NEGATIVE HALF" : "");
}

void t35_write(const PreparedDefinition& d, const char* mid, const char* mfr, const char* key, const Expose& x, T35Stats& st, bool verbose) {
    const double v = t35_pick(x);
    t35_write_one(d, mid, mfr, key, v, st, verbose);
    if (x.value_min < 0 && -v >= expose_min(x)) t35_write_one(d, mid, mfr, key, -v, st, verbose);   // the negative side of a calibration
}

// Every writable row z2m gives fractional numbers for takes a Float: a converter that only took integers would refuse 21.5 now that the UI offers it.
void t35_float_writes() {
    const bool verbose = std::getenv("T35_VERBOSE") != nullptr;
    T35Stats st;
    std::set<std::pair<const PreparedDefinition*, std::string>> seen;
    for (const T35Row& r : kT35Rows) {
        const PreparedDefinition* d = nullptr;
        const Expose* x = t35_row(r.model_id, r.manufacturer, r.key, &d);
        if (!x || !r.writable || x->access == Access::State || !seen.insert({d, r.key}).second) continue;
        t35_write(*d, r.model_id, r.manufacturer, r.key, *x, st, verbose);
    }
    // the rows an earlier task already gave decimals to (Task 15 calibrations, ...) on the Tuya registry
    for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) {
        const PreparedDefinition* d = devices::tuya::kTuyaRegistry[i];
        if (!d) continue;
        for (std::size_t k = 0; k < d->exposes_count; ++k) {
            const Expose& x = d->exposes[k];
            if (x.type != ExposeType::Numeric || x.access == Access::State || !x.value_decimals || !x.name || !seen.insert({d, x.name}).second) continue;
            t35_write(*d, d->model, nullptr, x.name, x, st, verbose);
        }
    }
    std::printf("t35_float_writes: %d decimal writes, %d accepted; %d come back exactly from the device's report, %d are rounded by the device scale (z2m's own "
                "raw converters), %d of them on a negative half; %d have no plain value datapoint\n", st.rows, st.accepted, st.exact, st.scaled, st.negative_half, st.other);
}

// Which rows can send a negative half through the shared Numeric writer: a writable Numeric datapoint row with a negative range. On its own grid (the
// expose's min + k * step) it reaches a half when the step is finer than the device scale (TWC-R01: -8..8 step 0.5 on a raw datapoint); from the API
// (scripts, rules) any of them can be sent an off-grid -0.25.
void t35_negative_half_survey() {
    const bool verbose = std::getenv("T35_VERBOSE") != nullptr;
    int rows = 0, grid = 0;
    std::set<const PreparedDefinition*> defs, grid_defs;
    for (const PreparedDefinition* d : registries()) {
        if (!d) continue;
        const tuya::TuyaDatapointMap* map = nullptr;
        for (std::size_t f = 0; f < d->from_zigbee_count && !map; ++f) {
            const FzConverter* fz = d->from_zigbee[f];
            if (fz && fz->family == FrameFamily::TuyaDp && fz->user_config && fz->fn.tuya_fn == &tuya::fz_tuya_datapoints) map = static_cast<const tuya::TuyaDatapointMap*>(fz->user_config);
        }
        if (!map) continue;
        for (std::size_t k = 0; k < d->exposes_count; ++k) {
            const Expose& x = d->exposes[k];
            if (x.type != ExposeType::Numeric || x.access == Access::State || x.value_min >= 0 || !x.name) continue;
            const tuya::TuyaDpMapEntry* row = nullptr;
            for (std::uint8_t e = 0; e < map->count; ++e)
                if (map->entries[e].out_key && std::strcmp(map->entries[e].out_key, x.name) == 0 && map->entries[e].type == TuyaDpType::Numeric && !map->entries[e].expand) row = &map->entries[e];
            if (!row) continue;
            ++rows; defs.insert(d);
            const double unit = row->divisor_f != 0.0f ? 1.0 / row->divisor_f : row->divisor > 1 ? 1.0 / row->divisor : 1.0;
            const double mn = expose_min(x), mx = expose_max(x), st = expose_step(x);
            bool half = false;
            for (int j = 0; st > 0 && j <= 4000 && mn + j * st <= mx + 1e-9; ++j) {
                const double v = mn + j * st;
                if (v >= 0) break;
                const double n = std::fabs(v / unit);
                if (std::fabs((n - std::floor(n)) - 0.5) < 1e-6) { half = true; break; }
            }
            if (half) { ++grid; grid_defs.insert(d); }
            if (verbose && half) std::printf("  t35_negative_half: %s / %s `%s` %g..%g step %g on a device scale of %g\n", d->vendor ? d->vendor : "-", d->model ? d->model : "-", x.name, mn, mx, st, unit);
        }
    }
    std::printf("t35_negative_half: %d writable Numeric datapoint rows (%d definitions) have a negative range and go through the shared writer; %d rows (%d definitions) reach a half on their own grid\n",
                rows, (int)defs.size(), grid, (int)grid_defs.size());
}

// The z2m numbers the task names, as stored.
void t35_named() {
    // TV02-Zigbee (tuya.ts:11959-12000): `withSetpoint("current_heating_setpoint", 5, 30, 0.5)`, calibration -5..5 step 0.1.
    t35_raw("TS0601", "_TZE200_7yoranx2", "current_heating_setpoint", 50, 300, 5, 1, "t35_named: TV02 current_heating_setpoint 5..30 step 0.5");
    t35_raw("TS0601", "_TZE200_7yoranx2", "local_temperature_calibration", -50, 50, 1, 1, "t35_named: TV02 local_temperature_calibration -5..5 step 0.1");
    // ZWT07 5..60 step 0.5; TRV602 / TRV601 calibration -30..30 step 0.1; floor thermostat -9..9 step 0.1.
    t35_raw("TS0601", "_TZE200_g9a3awaj", "current_heating_setpoint", 50, 600, 5, 1, "t35_named: ZWT07 current_heating_setpoint 5..60 step 0.5");
    t35_raw("TS0601", "_TZE200_rtrmfadk", "local_temperature_calibration", -300, 300, 1, 1, "t35_named: TRV602 local_temperature_calibration -30..30 step 0.1");
    t35_raw("TS0601", "_TZE204_6a4vxfnv", "local_temperature_calibration", -90, 90, 1, 1, "t35_named: floor_thermostat_006 local_temperature_calibration -9..9 step 0.1");
    // TS0601_smart_human_presence_sensor_1 (tuya.ts:23950): minimum_range / maximum_range 0..9.5 step 0.15, decimals 2.
    t35_raw("TS0601", "_TZE200_ikvncluo", "minimum_range", 0, 950, 15, 2, "t35_named: smart_human_presence_1 minimum_range 0..9.5 step 0.15");
    t35_raw("TS0601", "_TZE200_ikvncluo", "maximum_range", 0, 950, 15, 2, "t35_named: smart_human_presence_1 maximum_range 0..9.5 step 0.15");
    // Task 15 carry M7: thermostat_14 _TZE284_vjpaih9f calibration -9.5..9.5 step 0.5 (tuya.ts:28477).
    t35_raw("TS0601", "_TZE284_vjpaih9f", "local_temperature_calibration", -95, 95, 5, 1, "t35_named: thermostat_14 _TZE284_vjpaih9f local_temperature_calibration -9.5..9.5 step 0.5");
    // ME173 (tuya.ts:12199 area): the flat setpoint row says 5..35 step 0.5 now.
    // The rows Task 15 set are not rescaled (decimals stay 1, the same stored numbers).
    t35_raw("TS0601", "_TZE204_ilzkxrav", "local_temperature_calibration", -80, 80, 5, 1, "t35_named: TWC-R01 calibration keeps Task 15's -8..8 step 0.5");
    t35_raw("TS0601", "_TZE284_eekpf0ft", "local_temperature_calibration", -95, 95, 5, 1, "t35_named: TR-M3Z _TZE284 calibration keeps Task 15's -9.5..9.5 step 0.5");
    t35_raw("TS0601", "_TZE200_xixlazkg", "local_temperature_calibration", -99, 99, 1, 1, "t35_named: fancoil calibration keeps Task 15's -9.9..9.9 step 0.1");
    t35_raw("TS0601", "_TZE204_gops3slb", "local_temperature_calibration", -99, 99, 1, 1, "t35_named: ZWT198 calibration keeps Task 15's -9.9..9.9 step 0.1");
    // An expose that is not fractional stays whole.
    const Expose* whole = t35_row("TS0601", "_TZE200_7yoranx2", "boost_timeset_countdown");
    check(!whole || whole->value_decimals == 0, "t35_named: a whole-number TV02 row keeps decimals 0");
}

// The dropped labels.
void t35_labels() {
    char w[200];
    // DP12 `indicator` {off 0, "off/on" 1, on 2} on the two fan_dimmer_and_light_switch ids (tuya.ts:18413).
    for (const char* fp : {"_TZE204_bql5khqx", "_TZE204_2jnoy8dj"}) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { check(false, "t35_labels: fan_dimmer_and_light_switch resolves"); continue; }
        const char* names[] = {"off", "off/on", "on"};
        for (int raw = 0; raw < 3; ++raw) {
            std::snprintf(w, sizeof w, "t35_labels: %s DP12 enum %d reads `indicator` %s", fp, raw, names[raw]);
            check(s_is(tuya_report(*d, 12, 0x04, {static_cast<std::uint8_t>(raw)}, test_ctx()), "indicator", names[raw]), w);
            std::snprintf(w, sizeof w, "t35_labels: %s `indicator` %s writes DP12 enum %d", fp, names[raw], raw);
            bytes_are(encode(*d, "indicator", str(names[raw]), test_ctx()), tuya_frame({12, 0x04, 0x00, 0x01, static_cast<std::uint8_t>(raw)}), w);
        }
    }
    // MTD085-ZB DP120 `distance_report_mode` {Normal 0, "Occupancy detection" 1} (tuya.ts:25420).
    for (const char* fp : {"_TZ321C_fkzihax8", "_TZ321C_4slreunp"}) {
        const PreparedDefinition* d = resolve("TS0225", fp);
        if (!d) { check(false, "t35_labels: MTD085-ZB resolves"); continue; }
        const char* names[] = {"Normal", "Occupancy detection"};
        for (int raw = 0; raw < 2; ++raw) {
            std::snprintf(w, sizeof w, "t35_labels: %s DP120 enum %d reads `distance_report_mode` %s", fp, raw, names[raw]);
            check(s_is(tuya_report(*d, 120, 0x04, {static_cast<std::uint8_t>(raw)}, test_ctx()), "distance_report_mode", names[raw]), w);
            std::snprintf(w, sizeof w, "t35_labels: %s `distance_report_mode` %s writes DP120 enum %d", fp, names[raw], raw);
            // `tuyaSendCommand: "sendData"` (tuya.ts:25365): command 0x04, not setData 0x00.
            bytes_are(encode(*d, "distance_report_mode", str(names[raw]), test_ctx()), Bytes{0x01, 0x00, 0x04, 0x00, 0x01, 120, 0x04, 0x00, 0x01, static_cast<std::uint8_t>(raw)}, w);
        }
    }
}

// TV02-Zigbee `working_day` {mon_sun 0, "mon_fri+sat+sun" 1, separate 2} (tuya.ts:12036-12041), and the Task 24 carry: with the mode published by the device,
// the `schedule` composite (DP106) writes z2m's bitmap for it (lib/tuya.ts:2277: a workday 31, saturday / sunday their own bit).
void t35_tv02_working_day() {
    const char* const fps[] = {"_TZE200_7yoranx2", "_TZE200_e9ba97vf", "_TZE200_fsow0qsk", "_TZE200_hue3yfsn", "_TZE200_k1tumq4t", "_TZE200_kds0pmmv", "_TZE200_lhzapfg9",
                               "_TZE200_lllliz3p", "_TZE200_lnbfnyxd", "_TZE200_py4cm3he", "_TZE200_sur6q7ko", "_TZE200_wsbfwodu", "_TZE200_x9axofse"};
    const char* const names[] = {"mon_sun", "mon_fri+sat+sun", "separate"};
    const int raws[] = {0, 1, 2};
    auto composite = [](int bits) { Bytes b = {static_cast<std::uint8_t>(bits), 36, 0, 215, 104, 1, 4, 144, 0, 180}; for (int i = 0; i < 7; ++i) b.insert(b.end(), {144, 0, 180}); return b; };
    char w[260];
    for (const char* fp : fps) {
        const PreparedDefinition* d = resolve("TS0601", fp);
        if (!d) { std::snprintf(w, sizeof w, "t35_tv02: %s resolves", fp); check(false, w); continue; }
        for (int i = 0; i < 3; ++i) {
            std::snprintf(w, sizeof w, "t35_tv02: %s DP31 enum %d reads `working_day` %s", fp, raws[i], names[i]);
            check(s_is(tuya_report(*d, 31, 0x04, {static_cast<std::uint8_t>(raws[i])}, test_ctx()), "working_day", names[i]), w);
            std::snprintf(w, sizeof w, "t35_tv02: %s `working_day` %s writes DP31 enum %d", fp, names[i], raws[i]);
            bytes_are(encode(*d, "working_day", str(names[i]), test_ctx()), tuya_frame({31, 0x04, 0x00, 0x01, static_cast<std::uint8_t>(raws[i])}), w);
        }
        // the expose lists the three words (unchanged), and the report is what the hub keeps as the state for the composite
        const Expose* x = find_expose(*d, "working_day");
        std::snprintf(w, sizeof w, "t35_tv02: %s `working_day` is an Enum of three words", fp);
        check(x && x->type == ExposeType::Enum && x->enum_count == 3 && std::strcmp(x->enum_values[1], "mon_fri+sat+sun") == 0, w);
        const DispatchResult r = tuya_report(*d, 31, 0x04, {1}, test_ctx());
        const Value* kept = r.merged.find("working_day");
        if (!kept || kept->type != ValueType::StringRef) { std::snprintf(w, sizeof w, "t35_tv02: %s publishes the mode", fp); check(false, w); continue; }
        const char* friday   = "{\"week_day\":\"friday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}";
        const char* saturday = "{\"week_day\":\"saturday\",\"schedule\":\"06:00/21.5 17:20/26 24:00/18\"}";
        std::snprintf(w, sizeof w, "t35_tv02: %s mode reported by the device -> `schedule` friday writes the workday bitmap 31", fp);
        bytes_are(encode(*d, "schedule", str(friday), t21_ctx({{"working_day", kept->str}})), t23_setdata(106, composite(31)), w);
        std::snprintf(w, sizeof w, "t35_tv02: %s mode reported by the device -> `schedule` saturday writes its own bit 32", fp);
        bytes_are(encode(*d, "schedule", str(saturday), t21_ctx({{"working_day", kept->str}})), t23_setdata(106, composite(32)), w);
    }
}

// The shared Numeric writer: z2m's Math.round, a half goes up (-0.5 -> 0, -1.5 -> -1, -2.5 -> -2, 2.5 -> 3), on the integer-divisor path (raw converters,
// TWC-R01 DP19 as-is) and with a divisor (ZWT198 DP19 / 10: -0.25 -> -2.5 -> -2).
void t35_rounding() {
    const PreparedDefinition* twc = resolve("TS0601", "_TZE204_ilzkxrav");
    if (!twc) { check(false, "t35_rounding: TWC-R01 resolves"); return; }
    struct C { double in; std::int32_t raw; };
    // z2m tuya.ts:27741 DP19 valueConverter.raw -> convertDecimalValueTo4ByteHexArray(Math.round(v))
    const C raw_cases[] = {{-0.5, 0}, {0.5, 1}, {-1.5, -1}, {1.5, 2}, {-2.5, -2}, {2.5, 3}, {-7.5, -7}, {-0.4, 0}, {-0.6, -1}, {-3, -3}, {4, 4}};
    char w[200];
    for (const C& c : raw_cases) {
        const std::int32_t u = c.raw;
        const Bytes want = tuya_frame({19, 0x02, 0x00, 0x04, static_cast<std::uint8_t>((u >> 24) & 0xFF), static_cast<std::uint8_t>((u >> 16) & 0xFF),
                                       static_cast<std::uint8_t>((u >> 8) & 0xFF), static_cast<std::uint8_t>(u & 0xFF)});
        std::snprintf(w, sizeof w, "t35_rounding: TWC-R01 calibration %g -> device %d (Math.round)", c.in, (int)c.raw);
        bytes_are(encode(*twc, "local_temperature_calibration", real(static_cast<float>(c.in)), test_ctx()), want, w);
    }
    const PreparedDefinition* zwt = resolve("TS0601", "_TZE204_gops3slb");   // ZWT198 DP19 divideBy10
    if (!zwt) { check(false, "t35_rounding: ZWT198 resolves"); return; }
    const C ten_cases[] = {{-0.25, -2}, {0.25, 3}, {-0.35, -3}, {-2.5, -25}, {2.5, 25}, {-0.05, 0}, {-0.15, -1}};
    for (const C& c : ten_cases) {
        const std::int32_t u = c.raw;
        const Bytes want = tuya_frame({19, 0x02, 0x00, 0x04, static_cast<std::uint8_t>((u >> 24) & 0xFF), static_cast<std::uint8_t>((u >> 16) & 0xFF),
                                       static_cast<std::uint8_t>((u >> 8) & 0xFF), static_cast<std::uint8_t>(u & 0xFF)});
        std::snprintf(w, sizeof w, "t35_rounding: ZWT198 calibration %g -> device %d (divideBy10, Math.round)", c.in, (int)c.raw);
        bytes_are(encode(*zwt, "local_temperature_calibration", real(static_cast<float>(c.in)), test_ctx()), want, w);
    }
}

// Task 15 carry M2: the 12-bit calibration writer takes a Float, and a number outside the 32-bit device value is refused (it was an unbounded double cast to
// int64).
void t35_calibration_4096_guard() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_xixlazkg");   // fancoil DP44
    if (!d) { check(false, "t35_cal4096: fancoil resolves"); return; }
    auto wire = [](std::uint32_t v) { return tuya_frame({44, 0x02, 0x00, 0x04, static_cast<std::uint8_t>(v >> 24), static_cast<std::uint8_t>(v >> 16), static_cast<std::uint8_t>(v >> 8), static_cast<std::uint8_t>(v)}); };
    bytes_are(encode(*d, "local_temperature_calibration", real(-1.5f), test_ctx()), wire(4095), "t35_cal4096: -1.5 -> 4095 (4096 - 1.5 = 4094.5, Math.round)");
    bytes_are(encode(*d, "local_temperature_calibration", real(2.5f), test_ctx()), wire(3), "t35_cal4096: 2.5 -> 3");
    bytes_are(encode(*d, "local_temperature_calibration", real(-3.0f), test_ctx()), wire(4093), "t35_cal4096: -3 -> 4093");
    check(!encode(*d, "local_temperature_calibration", real(1e30f), test_ctx()).ok, "t35_cal4096: 1e30 is refused");
    check(!encode(*d, "local_temperature_calibration", real(-1e30f), test_ctx()).ok, "t35_cal4096: -1e30 is refused");
    check(!encode(*d, "local_temperature_calibration", real(5e9f), test_ctx()).ok, "t35_cal4096: 5e9 (beyond the 32-bit value) is refused");
    check(!encode(*d, "local_temperature_calibration", ival(INT64_MAX), test_ctx()).ok, "t35_cal4096: INT64_MAX is refused");
    check(!encode(*d, "local_temperature_calibration", ival(INT64_MIN), test_ctx()).ok, "t35_cal4096: INT64_MIN is refused");
    check(!encode(*d, "local_temperature_calibration", real(NAN), test_ctx()).ok, "t35_cal4096: NaN is refused");
    check(encode(*d, "local_temperature_calibration", ival(2000000000), test_ctx()).ok, "t35_cal4096: a number inside the 32-bit value is still written");
}

// Sweep: an expose Enum value with `/` or `+` in its text must be a label of the datapoint table of the same key (the generator dropped such labels).
void t35_label_sweep() {
    int bad = 0;
    for (std::size_t i = 0; i < devices::tuya::kTuyaRegistryCount; ++i) {
        const PreparedDefinition* d = devices::tuya::kTuyaRegistry[i];
        if (!d) continue;
        for (std::size_t f = 0; f < d->from_zigbee_count; ++f) {
            const FzConverter* fz = d->from_zigbee[f];
            if (!fz || fz->family != FrameFamily::TuyaDp || !fz->user_config || fz->fn.tuya_fn != &tuya::fz_tuya_datapoints) continue;
            const auto* map = static_cast<const tuya::TuyaDatapointMap*>(fz->user_config);
            for (std::size_t k = 0; k < d->exposes_count; ++k) {
                const Expose& x = d->exposes[k];
                if (x.type != ExposeType::Enum || !x.name) continue;
                for (std::size_t v = 0; v < x.enum_count; ++v) {
                    const char* want = x.enum_values[v];
                    if (!want || !std::strpbrk(want, "/+")) continue;
                    bool entry_seen = false, label_seen = false;
                    for (std::uint8_t e = 0; e < map->count; ++e) {
                        const tuya::TuyaDpMapEntry& row = map->entries[e];
                        if (!row.out_key || std::strcmp(row.out_key, x.name) != 0 || row.type != TuyaDpType::Enum || !row.enum_table) continue;
                        entry_seen = true;
                        for (std::uint8_t t = 0; t < row.enum_count; ++t) if (row.enum_table[t].label && std::strcmp(row.enum_table[t].label, want) == 0) label_seen = true;
                    }
                    if (entry_seen && !label_seen) {
                        ++bad;
                        std::printf("  t35_label_sweep: %s / %s: `%s` lists \"%s\" but its datapoint table has no such label\n", d->vendor ? d->vendor : "-", d->model ? d->model : "-", x.name, want);
                    }
                }
            }
        }
    }
    check(bad == 0, "t35_label_sweep: every Enum expose value with `/` or `+` is a label of its datapoint table");
}

void t35_all() {
    t35_table();
    t35_named();
    t35_float_writes();
    t35_negative_half_survey();
    t35_labels();
    t35_tv02_working_day();
    t35_rounding();
    t35_calibration_4096_guard();
    t35_label_sweep();
}

// ── Task 36: ignored datapoints and explicit expose lists (S27, S28) ──────────────────────────────────────────────────────────────────────
// z2m `[dp, null, null]` (tuya.ts:5122, :11882, :12086, :14162-14576, :16517, :16676-16681, :17307, :22367, :22966-22988, :23817, :26448; essentials.ts:123-129;
// movesmart.ts:58; nous.ts:478, :539) claims a datapoint and publishes nothing. The hub must consume it silently (no `dp_<id>` key) AND count the frame as
// handled: a frame no converter takes goes to the Diagnostics ring and raises a ZCL_RAW event (Task 30). `dp::ignored(<id>)` rows do both; the table of
// tests/test_parity_tuya_t36_ignored.inc is every z2m row on every fingerprint of its definition (scripts/ignored_dps.py).
// Explicit expose lists (S28): the definitions whose `.exposes` was nullptr (the hub derived a list from the datapoint map: access guessed by key name, no
// bounds, no units, keys z2m does not expose) now list z2m's own exposes (oracle: name, type, access, unit, min / max / step, enum values) for the keys they
// have a converter for; tests/test_parity_tuya_t36_exposes.inc (scripts/t36_explicit_exposes.py). TS0601_rcbo (tuya.ts:16892, lib/legacy.ts:2718-2829 fz,
// :6606-6640 tz; expected values scripts/t36_z2m_vectors.js, task-36-z2m-vectors.txt): the read side (alarm, power_on_behavior, power_l1..3, energy_consumed,
// meter_number, voltage_rms, current_average, trip "clear" with every ON, lib/legacy.ts:2731) and power_on_behavior written as sendData 0x04.
#include "test_parity_tuya_t36_ignored.inc"
#include "test_parity_tuya_t36_exposes.inc"

int g_t36_unhandled = 0;
void t36_unhandled_cb(const InboundApsFrame&, const PreparedDefinition*, RuntimeContext&) { ++g_t36_unhandled; }
RuntimeContext& t36_ctx() { RuntimeContext& c = test_ctx(); c.unhandled = &t36_unhandled_cb; return c; }

struct T36Wire { std::uint8_t type; Bytes data; };
const T36Wire kT36Wires[] = { {0x02, {0, 0, 0, 1}}, {0x01, {1}}, {0x04, {1}}, {0x00, {1, 2, 3, 4, 5}}, {0x03, {'a', 'b'}}, {0x05, {1}} };

// A frame with only the ignored datapoint: matched (handled, not on the unhandled hook), no key at all, no dp_<id>.
void t36_ignored() {
    check(sizeof(kT36Ign) / sizeof(kT36Ign[0]) >= 130, "t36_ignored: the generated table has its rows");
    for (const T36IgnRow& r : kT36Ign) {
        char what[300];
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        if (!d) { std::snprintf(what, sizeof what, "t36_ignored: %s / %s resolves", r.model_id, r.manufacturer); check(false, what); continue; }
        int bad = 0;
        for (const T36Wire& w : kT36Wires) {
            RuntimeContext& ctx = t36_ctx();
            const int before = g_t36_unhandled;
            const DispatchResult res = tuya_report(*d, static_cast<std::uint8_t>(r.dp), w.type, w.data, ctx);
            char key[16];
            std::snprintf(key, sizeof key, "dp_%d", r.dp);
            const bool ok = res.any_matched && res.merged.count == 0 && !has(res, key) && g_t36_unhandled == before;
            if (!ok) {
                ++bad;
                std::printf("  t36_ignored: %s / %s (%s) DP%d wire 0x%02x: matched %d, keys %u, dp_ key %d, unhandled hook %d\n", r.model_id, r.manufacturer, d->model, r.dp,
                            w.type, res.any_matched, static_cast<unsigned>(res.merged.count), has(res, key), g_t36_unhandled - before);
            }
        }
        std::snprintf(what, sizeof what, "t36_ignored: %s / %s DP%d (z2m %s %s:%d) is consumed silently and counts as handled", r.model_id, r.manufacturer, r.dp, r.z2m_model,
                      r.z2m_file, r.line);
        check(bad == 0, what);
    }
}

// The rows next to the new ones still decode, and a datapoint z2m does not ignore still surfaces as dp_<id> where the definition has no row for it.
void t36_ignored_siblings() {
    struct Real { const char* mid; const char* mfr; std::uint8_t dp; std::uint8_t type; Bytes data; const char* key; double want; };
    const Real rows[] = {
        {"TS0601", "_TZE200_bkkmqmyo", 1, 0x02, {0, 0, 0x30, 0x39}, "energy", 123.45},         // din_1 (shared table, in place)
        {"TS0601", "_TZE200_lsanae15", 1, 0x02, {0, 0, 0x30, 0x39}, "energy", 123.45},         // din_2
        {"TS0601", "_TZE204_l6llgoxq", 1, 0x02, {0, 0, 0x30, 0x39}, "energy", 123.45},         // EA4161C-BI (same table as din_2)
        {"TS0601", "_TZE200_rhblgy0z", 1, 0x02, {0, 0, 0x30, 0x39}, "energy", 123.45},         // din_3
        {"TS0601", "_TZE204_lyqazpe6", 131, 0x02, {0, 0, 0, 253}, "temperature", 25.3},        // TOQCB2-80
        {"TS0601", "_TZE284_9xstqowh", 131, 0x02, {0, 0, 0, 253}, "temperature", 25.3},        // TOQCB2-80 (another user of the table)
        {"TS0601", "_TZE200_jkbljri7", 103, 0x02, {0, 0, 0, 42}, "illuminance", 42.0},         // MIR-HE200-TY (a copy of the table)
        {"TS0601", "_TZE204_jcwbwckh", 1, 0x02, {0, 0, 0x30, 0x39}, "energy", 123.45},         // ZBN-JT-63
    };
    for (const Real& r : rows) {
        const PreparedDefinition* d = resolve(r.mid, r.mfr);
        char what[200];
        std::snprintf(what, sizeof what, "t36_ignored_siblings: %s / %s DP%u still decodes %s", r.mid, r.mfr, static_cast<unsigned>(r.dp), r.key);
        check(d && approx(f_of(tuya_report(*d, r.dp, r.type, r.data, t36_ctx()), r.key), r.want, 0.001), what);
    }
    // A datapoint z2m does not ignore is not swallowed: DP250 has no row anywhere here, so it still shows as dp_250.
    for (const char* mfr : {"_TZE200_bkkmqmyo", "_TZE200_lsanae15", "_TZE200_rhblgy0z", "_TZE204_lyqazpe6", "_TZE200_jkbljri7", "_TZE204_jcwbwckh", "_TZE204_m64smti7"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        char what[160];
        std::snprintf(what, sizeof what, "t36_ignored_siblings: %s DP250 is still reported as dp_250", mfr);
        check(d && has(tuya_report(*d, 250, 0x02, {0, 0, 0, 7}, t36_ctx()), "dp_250"), what);
    }
    // ZY-ZHPS01-24G (_TZE204_bvfld3xc) shared the MIR-HE200-TY table; it has its own list of datapoints (z2m tuya.ts:16687) and keeps the old table: DP104 is
    // not ignored there (it is no `[104, null, null]` of its z2m definition), so it still surfaces.
    if (const PreparedDefinition* d = resolve("TS0601", "_TZE204_bvfld3xc"))
        check(has(tuya_report(*d, 104, 0x02, {0, 0, 0, 1}, t36_ctx()), "dp_104"), "t36_ignored_siblings: _TZE204_bvfld3xc (old MIR table, left alone) still shows DP104 as dp_104");
    else check(false, "t36_ignored_siblings: _TZE204_bvfld3xc resolves");
}

// ── explicit expose lists ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────
std::vector<std::string> t36_split(const char* s) {
    std::vector<std::string> out;
    if (!s || !*s) return out;
    std::string cur;
    for (const char* p = s; ; ++p) {
        if (*p == '|' || *p == '\0') { out.push_back(cur); cur.clear(); if (!*p) break; }
        else cur += *p;
    }
    return out;
}

bool t36_same(double a, double b) { return std::fabs(a - b) <= 1e-9 * std::max(1.0, std::fabs(b)); }

// The expose row as z2m's oracle has it: type, access, unit, bounds, enum values in z2m's order.
bool t36_row_ok(const T36ExpRow& r, const Expose& x, char* why, std::size_t cap) {
    auto fail = [&](const char* m) { std::snprintf(why, cap, "%s", m); return false; };
    static constexpr ExposeType kT[] = {ExposeType::Numeric, ExposeType::Enum, ExposeType::Binary, ExposeType::String};
    static constexpr Access kA[] = {Access::State, Access::Set, Access::StateSet};
    if (x.type != kT[r.type]) return fail("type");
    if (x.access != kA[r.access - 1]) return fail("access");
    if ((r.unit == nullptr) != (x.unit == nullptr) || (r.unit && std::strcmp(r.unit, x.unit) != 0)) return fail("unit");
    if (std::isnan(r.min) || std::isnan(r.max)) {
        if (x.value_max > x.value_min) return fail("bounds set where z2m has none");
    } else if (!t36_same(expose_min(x), r.min) || !t36_same(expose_max(x), r.max)) return fail("min / max");
    if (std::isnan(r.step) ? x.value_step != 0 : !t36_same(expose_step(x), r.step)) return fail("step");
    const std::vector<std::string> vals = t36_split(r.values);
    if (x.enum_count != vals.size()) return fail("enum value count");
    for (std::size_t i = 0; i < vals.size(); ++i)
        if (!x.enum_values || std::strcmp(x.enum_values[i], vals[i].c_str()) != 0) return fail("enum value");
    return true;
}

void t36_expose_rows() {
    std::map<std::string, std::size_t> per_def;             // "model id|manufacturer" -> rows of the table
    for (const T36ExpRow& r : kT36Exp) ++per_def[std::string(r.model_id) + "|" + r.manufacturer];
    check(per_def.size() >= 12 && sizeof(kT36Exp) / sizeof(kT36Exp[0]) >= 170, "t36_expose_rows: the generated table has its rows");
    for (const T36ExpRow& r : kT36Exp) {
        char what[300], why[80] = "";
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        std::snprintf(what, sizeof what, "t36_expose_rows: %s / %s `%s` is z2m's expose", r.model_id, r.manufacturer, r.key);
        const Expose* x = d && d->exposes && d->exposes_count ? find_expose(*d, r.key) : nullptr;
        if (!x) { check(false, what); continue; }
        const bool ok = t36_row_ok(r, *x, why, sizeof why);
        if (!ok) std::printf("  t36_expose_rows: %s / %s `%s`: %s differs\n", r.model_id, r.manufacturer, r.key, why);
        check(ok, what);
    }
    // No other key: every key the derived list had that z2m does not expose is gone (Task 36 lists them in the CHANGELOG), nothing else was added.
    std::set<std::string> done;
    for (const T36ExpRow& r : kT36Exp) {
        const std::string id = std::string(r.model_id) + "|" + r.manufacturer;
        if (!done.insert(id).second) continue;
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        char what[200];
        std::snprintf(what, sizeof what, "t36_expose_rows: %s / %s lists exactly the %zu keys of the table", r.model_id, r.manufacturer, per_def[id]);
        check(d && d->exposes_count == per_def[id], what);
    }
}

// Every listed key has a converter behind it: a report of its datapoint publishes it, an Enum shows exactly z2m's words, a writable one takes a write.
void t36_expose_converters() {
    for (const T36ExpRow& r : kT36Exp) {
        if (r.wire == 0) continue;                           // a schedule: Tasks 23 / 24 pin its codec
        const PreparedDefinition* d = resolve(r.model_id, r.manufacturer);
        if (!d) continue;                                    // reported by t36_expose_rows
        char what[260];
        const std::uint8_t dp = static_cast<std::uint8_t>(r.dp);
        if (r.type == 1) {                                   // Enum: the words a datapoint value shows are z2m's, and every z2m word is one of them
            std::set<std::string> shown;
            for (unsigned raw = 0; raw < (r.wire == 1 ? 2u : 16u); ++raw) {
                const DispatchResult res = r.wire == 1 ? tuya_report(*d, dp, 0x01, {static_cast<std::uint8_t>(raw)}, t36_ctx())
                                                       : tuya_report(*d, dp, 0x04, {static_cast<std::uint8_t>(raw)}, t36_ctx());
                const Value* v = res.merged.find(r.key);
                if (v && v->type == ValueType::StringRef && v->str) shown.insert(v->str);
            }
            const std::vector<std::string> vals = t36_split(r.values);
            bool same = shown.size() == vals.size();
            for (const std::string& s : vals) same = same && shown.count(s) == 1;
            if (!same) { std::printf("  t36_expose_converters: %s / %s `%s` shows:", r.model_id, r.manufacturer, r.key); for (const std::string& s : shown) std::printf(" %s", s.c_str()); std::printf("\n"); }
            std::snprintf(what, sizeof what, "t36_expose_converters: %s / %s `%s` (DP%d) shows exactly z2m's words", r.model_id, r.manufacturer, r.key, r.dp);
            check(same, what);
        } else {
            const T36Wire w = r.wire == 1 ? T36Wire{0x01, {1}} : r.wire == 4 ? T36Wire{0x04, {1}} : T36Wire{0x02, {0, 0, 0, 21}};
            std::snprintf(what, sizeof what, "t36_expose_converters: %s / %s `%s` (DP%d) is published when the datapoint reports", r.model_id, r.manufacturer, r.key, r.dp);
            check(has(tuya_report(*d, dp, w.type, w.data, t36_ctx()), r.key), what);
        }
        if (r.access & 2) {                                  // writable: some value goes out as a datapoint frame
            RuntimeContext& ctx = t36_ctx();
            bool wrote = false;
            if (r.type == 2) wrote = encode(*d, r.key, bval(true), ctx).ok;
            else if (r.type == 0) {
                const double mid = std::isnan(r.min) ? 21.0 : r.min + (std::isnan(r.step) || r.step <= 0 ? 0.0 : std::floor((r.max - r.min) / r.step / 2.0) * r.step);
                wrote = encode(*d, r.key, real(static_cast<float>(mid)), ctx).ok || encode(*d, r.key, ival(static_cast<std::int64_t>(mid)), ctx).ok;
            } else {
                for (const std::string& s : t36_split(r.values)) wrote = wrote || encode(*d, r.key, str(ctx.alloc_str(s.c_str(), s.size())), ctx).ok;
            }
            std::snprintf(what, sizeof what, "t36_expose_converters: %s / %s `%s` is writable in z2m and takes a write", r.model_id, r.manufacturer, r.key);
            check(wrote, what);
        }
    }
}

// What the explicit lists named in the task say, and the keys that left the list (z2m does not expose them; the decode stays).
void t36_expose_named() {
    char what[240];
    auto row = [&](const char* mid, const char* mfr, const char* key) -> const Expose* {
        const PreparedDefinition* d = resolve(mid, mfr);
        return d && d->exposes_count ? find_expose(*d, key) : nullptr;
    };
    // XFY-CGQ-ZIGB: illuminance is a read-only sensor in lx (tuya.ts:17064-17069), the brightness class too.
    for (const char* mfr : {"_TZE200_yi4jtqq1", "_TZE200_khx7nnka", "_TZE204_khx7nnka"}) {
        const Expose* x = row("TS0601", mfr, "illuminance");
        std::snprintf(what, sizeof what, "t36_expose_named: XFY-CGQ-ZIGB %s illuminance is State, unit lx", mfr);
        check(x && x->access == Access::State && x->unit && std::strcmp(x->unit, "lx") == 0, what);
        const Expose* b = row("TS0601", mfr, "brightness_state");
        std::snprintf(what, sizeof what, "t36_expose_named: XFY-CGQ-ZIGB %s brightness_state is a State Enum low / middle / high / strong", mfr);
        check(b && b->access == Access::State && b->type == ExposeType::Enum && b->enum_count == 4, what);
    }
    // TR-M3Z _TZE204_eekpf0ft: system_mode read-only (Task 31 carry: it was settable until this list), the error expose, calibration -9.5..9.5 step 0.5 (Task 15 carry).
    const Expose* sm = row("TS0601", "_TZE204_eekpf0ft", "system_mode");
    check(sm && sm->access == Access::State && sm->type == ExposeType::Enum && sm->enum_count == 2, "t36_expose_named: TR-M3Z _TZE204 system_mode is a State Enum off / heat (tuya.ts:25726)");
    const Expose* er = row("TS0601", "_TZE204_eekpf0ft", "error");
    check(er && er->access == Access::State && er->type == ExposeType::Numeric, "t36_expose_named: TR-M3Z _TZE204 exposes `error` (State Numeric, tuya.ts:25769)");
    t35_raw("TS0601", "_TZE204_eekpf0ft", "local_temperature_calibration", -95, 95, 5, 1, "t36_expose_named: TR-M3Z _TZE204 calibration -9.5..9.5 step 0.5");
    t35_raw("TS0601", "_TZE204_vjpaih9f", "local_temperature_calibration", -95, 95, 5, 1, "t36_expose_named: thermostat_14 _TZE204 calibration -9.5..9.5 step 0.5");
    t35_raw("TS0601", "_TZE204_mpbki2zm", "local_temperature_calibration", -90, 90, 5, 1, "t36_expose_named: TYBAC-006 calibration -9..9 step 0.5");
    t35_raw("TS0601", "_TZE200_viy9ihs7", "local_temperature_calibration", -99, 99, 1, 1, "t36_expose_named: ZWT198 _TZE200_viy9ihs7 calibration -9.9..9.9 step 0.1");
    // TR-M3Z window_open (tuya.ts:25737 lookup({CLOSE: enum(0), OPEN: enum(1)}), :25790 binary(OPEN, CLOSE) STATE): a State Binary that publishes true / false on both fingerprints
    // (the W6-T7c2 rule; _TZE204 used to publish the words "OPEN" / "CLOSE" with an Enum expose while _TZE284 already published a Bool).
    for (const char* mfr : {"_TZE204_eekpf0ft", "_TZE284_eekpf0ft"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        const Expose* wo = row("TS0601", mfr, "window_open");
        std::snprintf(what, sizeof what, "t36_expose_named: TR-M3Z %s window_open is a State Binary", mfr);
        check(wo && wo->type == ExposeType::Binary && wo->access == Access::State, what);
        std::snprintf(what, sizeof what, "t36_expose_named: TR-M3Z %s DP15 enum 1 -> window_open true, enum 0 -> false (no words)", mfr);
        check(d && b_is(tuya_report(*d, 15, 0x04, {1}, t36_ctx()), "window_open", true) && b_is(tuya_report(*d, 15, 0x04, {0}, t36_ctx()), "window_open", false), what);
    }
    // thermostat_14 keeps battery_low (DP35 `battery_low`, errorOrBatteryLow) and the error expose is listed (tuya.ts:28465-).
    check(row("TS0601", "_TZE204_vjpaih9f", "battery_low") && row("TS0601", "_TZE204_vjpaih9f", "error"), "t36_expose_named: thermostat_14 _TZE204 lists battery_low and error");

    // Keys that left the lists: not exposed by z2m, still decoded.
    struct Gone { const char* mfr; const char* key; std::uint8_t dp; std::uint8_t type; Bytes data; const char* why; };
    const Gone gone[] = {
        {"_TZE200_viy9ihs7", "faultalarm", 11, 0x02, {0, 0, 0, 1}, "ZWT198 DP11 `faultalarm` (tuya.ts:16072, raw, not in the exposes :15999-16033)"},
        {"_TZE284_khah2lkr", "system_mode", 125, 0x01, {1}, "TE-1Z DP125 `system_mode` (tuya.ts:23346; the expose is commented out :23255)"},
        {"_TZE284_khah2lkr", "temperature_return_difference", 110, 0x02, {0, 0, 0, 5}, "TE-1Z DP110 (tuya.ts:23324, raw, no expose)"},
        {"_TZE204_eekpf0ft", "fault_alarm", 35, 0x01, {1}, "TR-M3Z DP35 `fault_alarm` (tuya.ts:25815; the exposes are `error` :25769 and battery_low :25720)"},
    };
    for (const Gone& g : gone) {
        const PreparedDefinition* d = resolve("TS0601", g.mfr);
        std::snprintf(what, sizeof what, "t36_expose_named: %s: %s is not in the expose list and is still published", g.mfr, g.why);
        check(d && !row("TS0601", g.mfr, g.key) && has(tuya_report(*d, g.dp, g.type, g.data, t36_ctx()), g.key), what);
    }
}

// ── TS0601_rcbo ───────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
void t36_rcbo() {
    for (const char* mfr : {"_TZE200_hkdl5fmv", "_TZE284_hkdl5fmv"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        char what[200];
        std::snprintf(what, sizeof what, "t36_rcbo: %s resolves", mfr);
        check(d != nullptr, what);
        if (!d) continue;
        auto W = [&](const char* s) { std::snprintf(what, sizeof what, "t36_rcbo: %s %s", mfr, s); return what; };
        // fz hoch_din, z2m's own output (task-36-z2m-vectors.txt).
        const DispatchResult on = tuya_report(*d, 1, 0x01, {1}, t36_ctx());
        check(b_is(on, "state", true) && s_is(on, "trip", "clear"), W("DP1 true -> state ON and trip \"clear\""));
        const DispatchResult off = tuya_report(*d, 1, 0x01, {0}, t36_ctx());
        check(b_is(off, "state", false) && !has(off, "trip"), W("DP1 false -> state OFF, no trip key"));
        struct Alarm { std::uint8_t v; const char* word; };
        for (const Alarm a : {Alarm{0, "clear"}, Alarm{1, "over voltage threshold"}, Alarm{2, "under voltage threshold"}, Alarm{4, "over current threshold"},
                              Alarm{8, "over temperature threshold"}, Alarm{10, "over leakage current threshold"}, Alarm{16, "trip test"}, Alarm{128, "safety lock"}}) {
            std::snprintf(what, sizeof what, "t36_rcbo: %s DP26 %u -> alarm \"%s\"", mfr, static_cast<unsigned>(a.v), a.word);
            check(s_is(tuya_report(*d, 26, 0x04, {a.v}, t36_ctx()), "alarm", a.word), what);
        }
        check(!has(tuya_report(*d, 26, 0x04, {3}, t36_ctx()), "alarm") && !has(tuya_report(*d, 26, 0x04, {255}, t36_ctx()), "alarm"), W("DP26 a code z2m's lookup lacks publishes no alarm"));
        for (const T36Wire& w : {T36Wire{0x04, {3}}, T36Wire{0x04, {255}}, T36Wire{0x02, {0, 0, 0, 3}}, T36Wire{0x05, {3}}}) {
            const int before = g_t36_unhandled;
            const DispatchResult r26 = tuya_report(*d, 26, w.type, w.data, t36_ctx());
            std::snprintf(what, sizeof what, "t36_rcbo: %s DP26 code %u (wire 0x%02x) is claimed and publishes nothing: no dp_26, handled", mfr, static_cast<unsigned>(w.data.back()), w.type);
            check(r26.any_matched && r26.merged.count == 0 && !has(r26, "dp_26") && g_t36_unhandled == before, what);
        }
        check(s_is(tuya_report(*d, 26, 0x02, {0, 0, 0, 8}, t36_ctx()), "alarm", "over temperature threshold") && s_is(tuya_report(*d, 26, 0x05, {128}, t36_ctx()), "alarm", "safety lock"),
              W("DP26 as a value (4 bytes) or a bitmap reads the same"));
        check(!has(tuya_report(*d, 26, 0x04, {4}, t36_ctx()), "dp_26"), W("DP26 does not surface as dp_26"));
        for (unsigned v = 0; v < 3; ++v) {
            static constexpr const char* kPob[] = {"off", "on", "previous"};
            std::snprintf(what, sizeof what, "t36_rcbo: %s DP27 %u -> power_on_behavior \"%s\"", mfr, v, kPob[v]);
            check(s_is(tuya_report(*d, 27, 0x04, {static_cast<std::uint8_t>(v)}, t36_ctx()), "power_on_behavior", kPob[v]), what);
        }
        check(!has(tuya_report(*d, 27, 0x04, {3}, t36_ctx()), "power_on_behavior"), W("DP27 3 publishes nothing (z2m's lookup has no 3)"));
        {
            const int before = g_t36_unhandled;
            const DispatchResult r27 = tuya_report(*d, 27, 0x04, {3}, t36_ctx()), r27b = tuya_report(*d, 27, 0x04, {255}, t36_ctx());
            check(r27.any_matched && r27.merged.count == 0 && !has(r27, "dp_27") && r27b.any_matched && r27b.merged.count == 0 && !has(r27b, "dp_27") && g_t36_unhandled == before,
                  W("DP27 3 / 255 are claimed and publish nothing: no dp_27, handled"));
        }
        const Bytes p3 = {0x00, 0x08, 0xFC}, p6 = {0x00, 0x08, 0xFC, 0x00, 0x00, 0x64}, p9 = {0x00, 0x08, 0xFC, 0x00, 0x00, 0x64, 0x00, 0x01, 0x2C},
                    p12 = {0x00, 0x08, 0xFC, 0x00, 0x00, 0x64, 0x00, 0x01, 0x2C, 0x00, 0x02, 0x58};
        const DispatchResult w3 = tuya_report(*d, 103, 0x00, p3, t36_ctx()), w6 = tuya_report(*d, 103, 0x00, p6, t36_ctx()), w9 = tuya_report(*d, 103, 0x00, p9, t36_ctx()),
                             w12 = tuya_report(*d, 103, 0x00, p12, t36_ctx());
        check(approx(f_of(w3, "power"), 230.0) && !has(w3, "power_l1"), W("DP103 3 bytes -> power 230, no phase"));
        check(approx(f_of(w6, "power"), 230.0) && approx(f_of(w6, "power_l1"), 10.0) && !has(w6, "power_l2"), W("DP103 6 bytes -> power 230, power_l1 10"));
        check(approx(f_of(w9, "power_l1"), 10.0) && approx(f_of(w9, "power_l2"), 30.0) && !has(w9, "power_l3"), W("DP103 9 bytes -> power_l1 10, power_l2 30"));
        check(approx(f_of(w12, "power_l1"), 10.0) && approx(f_of(w12, "power_l2"), 30.0) && approx(f_of(w12, "power_l3"), 60.0), W("DP103 12 bytes -> power_l1 10, power_l2 30, power_l3 60"));
        const DispatchResult e = tuya_report(*d, 113, 0x02, {0, 0, 0x30, 0x39}, t36_ctx());
        check(approx(f_of(e, "energy_consumed"), 123.45) && approx(f_of(e, "energy"), 123.45), W("DP113 12345 -> energy_consumed 123.45 and energy 123.45"));
        check(approx(f_of(tuya_report(*d, 113, 0x02, {0, 0, 0, 0}, t36_ctx()), "energy_consumed"), 0.0), W("DP113 0 -> energy_consumed 0"));
        check(s_is(tuya_report(*d, 114, 0x03, {' ', ' ', '1', '2', '3', '4', '5', '6', '7', '8', ' '}, t36_ctx()), "meter_number", "12345678") &&
              s_is(tuya_report(*d, 114, 0x03, {'A', 'B', '1', '2'}, t36_ctx()), "meter_number", "AB12"), W("DP114 string -> meter_number, trimmed"));
        check(approx(f_of(tuya_report(*d, 118, 0x00, {0x08, 0xFC}, t36_ctx()), "voltage_rms"), 230.0) && approx(f_of(tuya_report(*d, 118, 0x00, {0x09, 0x60}, t36_ctx()), "voltage_rms"), 240.0),
              W("DP118 -> voltage_rms (be16 / 10)"));
        check(approx(f_of(tuya_report(*d, 119, 0x00, {0x00, 0x01, 0x2C}, t36_ctx()), "current_average"), 0.3) && approx(f_of(tuya_report(*d, 119, 0x00, {0x00, 0x00, 0x64}, t36_ctx()), "current_average"), 0.1),
              W("DP119 -> current_average (bytes 1-2 / 1000, as z2m)"));
        // The older keys are untouched.
        check(b_is(tuya_report(*d, 29, 0x01, {1}, t36_ctx()), "child_lock", true) && approx(f_of(tuya_report(*d, 101, 0x00, {0x08, 0xFC}, t36_ctx()), "voltage"), 230.0) &&
              approx(f_of(tuya_report(*d, 102, 0x00, {0x00, 0x01, 0x2C}, t36_ctx()), "current"), 0.3), W("child_lock / voltage / current still decode"));
        // Writes: power_on_behavior goes out as command sendData 0x04 (lib/legacy.ts:6626), the others as dataRequest 0x00.
        RuntimeContext& ctx = t36_ctx();
        const char* const pob[] = {"off", "on", "previous"};
        for (unsigned v = 0; v < 3; ++v) {
            std::snprintf(what, sizeof what, "t36_rcbo: %s write power_on_behavior %s -> sendData DP27 enum %u", mfr, pob[v], v);
            bytes_are(encode(*d, "power_on_behavior", str(pob[v]), ctx), {0x01, 0x00, 0x04, 0x00, 0x01, 0x1B, 0x04, 0x00, 0x01, static_cast<std::uint8_t>(v)}, what);
        }
        bytes_are(encode(*d, "state", str("ON"), ctx), {0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01}, W("write state ON -> dataRequest 0x00 DP1 bool 1"));
        bytes_are(encode(*d, "child_lock", bval(false), ctx), {0x01, 0x00, 0x00, 0x00, 0x01, 0x1D, 0x01, 0x00, 0x01, 0x00}, W("write child_lock OFF -> dataRequest 0x00 DP29 bool 0"));
        bytes_are(encode(*d, "countdown_timer", ival(600), ctx), {0x01, 0x00, 0x00, 0x00, 0x01, 0x09, 0x02, 0x00, 0x04, 0x00, 0x00, 0x02, 0x58}, W("write countdown_timer 600 -> dataRequest 0x00 DP9 value 600"));
        check(!encode(*d, "power_on_behavior", str("sometimes"), ctx).ok, W("write power_on_behavior with a word z2m's lookup lacks sends nothing"));
        // The explicit list was extended, not replaced: Task 22's keys are all still there, and z2m's other read-side keys are new.
        for (const char* k : {"state", "child_lock", "countdown_timer", "voltage", "current", "power", "energy", "temperature", "trip", "clear_device_data", "self_test_auto_days",
                              "self_test_auto_hours", "self_test_auto", "self_test", "over_temperature_threshold", "over_temperature_trip", "over_temperature_alarm", "over_voltage_threshold",
                              "over_voltage_trip", "over_voltage_alarm", "under_voltage_threshold", "under_voltage_trip", "under_voltage_alarm", "over_current_threshold", "over_current_trip",
                              "over_current_alarm", "over_leakage_current_threshold", "over_leakage_current_trip", "over_leakage_current_alarm"}) {
            std::snprintf(what, sizeof what, "t36_rcbo: %s keeps the expose `%s` of Task 22", mfr, k);
            check(find_expose(*d, k) != nullptr, what);
        }
        struct NewX { const char* key; ExposeType type; Access access; const char* unit; };
        for (const NewX& n : {NewX{"meter_number", ExposeType::String, Access::State, nullptr}, NewX{"alarm", ExposeType::String, Access::State, nullptr},
                              NewX{"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr}, NewX{"voltage_rms", ExposeType::Numeric, Access::State, "V"},
                              NewX{"current_average", ExposeType::Numeric, Access::State, "A"}, NewX{"power_l1", ExposeType::Numeric, Access::State, "W"},
                              NewX{"power_l2", ExposeType::Numeric, Access::State, "W"}, NewX{"power_l3", ExposeType::Numeric, Access::State, "W"},
                              NewX{"energy_consumed", ExposeType::Numeric, Access::State, "kWh"}}) {
            const Expose* x = find_expose(*d, n.key);
            std::snprintf(what, sizeof what, "t36_rcbo: %s exposes `%s` as z2m does (tuya.ts:16899-16925)", mfr, n.key);
            check(x && x->type == n.type && x->access == n.access && ((n.unit == nullptr) == (x->unit == nullptr)) && (!n.unit || std::strcmp(n.unit, x->unit) == 0), what);
        }
        const Expose* pb = find_expose(*d, "power_on_behavior");
        check(pb && pb->enum_count == 3 && std::strcmp(pb->enum_values[0], "off") == 0 && std::strcmp(pb->enum_values[1], "on") == 0 && std::strcmp(pb->enum_values[2], "previous") == 0,
              W("power_on_behavior is the Enum off / on / previous"));
    }
}

void t36_all() {
    t36_ignored();
    t36_ignored_siblings();
    t36_expose_rows();
    t36_expose_converters();
    t36_expose_named();
    t36_rcbo();
}

// ── Task 37: temperature / humidity and air-quality sensors on the right definitions ───────────────────────────────────────────────────────
// Expected values: scripts/t37_z2m_vectors.js (z2m's own converters; output in task-37-z2m-vectors.txt). Every fingerprint is resolved, never
// named: the models are z2m's (tuya.ts:4456 TS0601_temperature_humidity_sensor_1, :4896 TS0601_air_quality_sensor, :4997
// TS0601_smart_air_house_keeper, :5013 TS0601_temperature_humidity_co2_sensor, :5022 TS0601_co2_sensor).
Bytes t37_num(std::uint32_t n) {
    return {static_cast<std::uint8_t>(n >> 24), static_cast<std::uint8_t>(n >> 16), static_cast<std::uint8_t>(n >> 8), static_cast<std::uint8_t>(n)};
}

// One datapoint report: the decode lands on exactly one key (a second one would be a double publish) with z2m's value.
void t37_one(const PreparedDefinition& d, const char* who, std::uint8_t dp, std::uint8_t type, const Bytes& data, const char* key, double want) {
    char what[260];
    const DispatchResult r = tuya_report(d, dp, type, data, test_ctx());
    std::snprintf(what, sizeof what, "t37: %s DP%d -> %s = %g, and no other key", who, dp, key, want);
    const bool ok = r.any_matched && r.merged.count == 1 && has(r, key) && approx(f_of(r, key), want);
    if (!ok) std::printf("  t37: %s DP%d gave %u key(s), %s = %g\n", who, dp, static_cast<unsigned>(r.merged.count), key, f_of(r, key));
    check(ok, what);
}

bool t37_expose(const PreparedDefinition& d, const char* key, ExposeType type, Access access, const char* unit) {
    const Expose* x = find_expose(d, key);
    return x && x->type == type && x->access == access && ((unit == nullptr) == (x->unit == nullptr)) && (!unit || std::strcmp(unit, x->unit) == 0);
}

// z2m legacy.fromZigbee.tuya_temperature_humidity_sensor (lib/legacy.ts:3110-3135): DP1 temperature with the sign quirk, DP2 humidity (/10 for
// _TZE200_bjawzodf and _TZE200_zl1kmjqx, raw for the rest), DP3 battery_level + battery_low (value === 0), DP4 battery. toZigbee [], no extend:
// no configure. Exposes (tuya.ts:4460-4476): temperature, humidity, battery; battery_low and battery_level on the qyflbnbj ids (the hub lists them
// for every id of the definition: the keys are published for all, the list a function of the device is the superset).
void t37_th_sensors() {
    struct Fp { const char* mfr; bool tenth; };
    const Fp fps[] = {{"_TZE200_bq5c8xfe", false}, {"_TZE200_bjawzodf", true}, {"_TZE200_44af8vyi", false}, {"_TZE200_zl1kmjqx", true},
                      {"_TZE200_qyflbnbj", false}, {"_TZE204_qyflbnbj", false}, {"_TZE284_qyflbnbj", false}};
    for (const Fp& f : fps) {
        char who[80], what[260];
        const PreparedDefinition* d = resolve("TS0601", f.mfr);
        std::snprintf(who, sizeof who, "TS0601 / %s", f.mfr);
        std::snprintf(what, sizeof what, "t37_th_sensors: %s is TS0601_temperature_humidity_sensor_1 (tuya.ts:4446-4456)", who);
        check(is(d, "TS0601_temperature_humidity_sensor_1"), what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "t37_th_sensors: %s sends no configure (legacy fromZigbee, no tuyaBase: tuya.ts:4456-4476)", who);
        check(d->configure == nullptr, what);
        t37_one(*d, who, 1, 0x02, t37_num(251), "temperature", 25.1);                      // oracle: {"temperature":25.1}
        t37_one(*d, who, 1, 0x02, t37_num(0xFFF6), "temperature", -0.9);                   // 65526 - 65535 = -9 -> -0.9 (lib/legacy.ts:3119)
        t37_one(*d, who, 1, 0x02, t37_num(0xFFFFFFF7u), "temperature", -0.9);              // int32 -9
        t37_one(*d, who, 1, 0x02, t37_num(8192), "temperature", 819.2);                    // not above 0x2000
        t37_one(*d, who, 1, 0x02, t37_num(8193), "temperature", -5734.2);                  // above 0x2000: v - 0xffff
        if (f.tenth) t37_one(*d, who, 2, 0x02, t37_num(652), "humidity", 65.2);
        else         t37_one(*d, who, 2, 0x02, t37_num(652), "humidity", 652);
        t37_one(*d, who, 4, 0x02, t37_num(87), "battery", 87);
        for (unsigned v = 0; v < 4; ++v) {                                                    // oracle: 0 low/true, 1 middle/false, 2 high/false, 3 only battery_low false
            const DispatchResult r = tuya_report(*d, 3, 0x04, {static_cast<std::uint8_t>(v)}, test_ctx());
            const char* lvl[] = {"low", "middle", "high"};
            std::snprintf(what, sizeof what, "t37_th_sensors: %s DP3 enum %u -> battery_low %s%s (lib/legacy.ts:3122-3127)", who, v, v == 0 ? "true" : "false", v < 3 ? " + battery_level" : ", no battery_level");
            const bool ok = b_is(r, "battery_low", v == 0) && (v < 3 ? s_is(r, "battery_level", lvl[v]) : !has(r, "battery_level")) && r.merged.count == (v < 3 ? 2u : 1u);
            check(ok, what);
        }
        // The switch / plug these two ids used to be: nothing of it is left.
        std::snprintf(what, sizeof what, "t37_th_sensors: %s has no state / current / voltage key any more", who);
        const DispatchResult s = tuya_report(*d, 1, 0x01, {1}, test_ctx());
        const DispatchResult c = tuya_report(*d, 18, 0x02, t37_num(2000), test_ctx());
        const DispatchResult v = tuya_report(*d, 19, 0x02, t37_num(2322), test_ctx());
        check(!has(s, "state") && !has(c, "current") && !has(v, "voltage"), what);
        // battery_low is the decode-only twin of the battery_level row (z2m: toZigbee [], tuya.ts:4458): the row carries the flag, and a write of it
        // sends nothing (the definition has no datapoint writer at all).
        bool twin_flag = false;
        for (std::size_t i = 0; i < d->from_zigbee_count; ++i) {
            const FzConverter* fz = d->from_zigbee[i];
            if (!fz || fz->family != FrameFamily::TuyaDp || fz->fn.tuya_fn != &tuya::fz_tuya_datapoints || !fz->user_config) continue;
            const auto* map = static_cast<const tuya::TuyaDatapointMap*>(fz->user_config);
            for (std::uint8_t k = 0; k < map->count; ++k)
                if (map->entries[k].out_key && std::strcmp(map->entries[k].out_key, "battery_low") == 0)
                    twin_flag = (map->entries[k].flags & tuya::kTuyaDpFlagDecodeOnly) != 0;
        }
        std::snprintf(what, sizeof what, "t37_th_sensors: %s DP3 battery_low row is flagged decode-only", who);
        check(twin_flag, what);
        std::snprintf(what, sizeof what, "t37_th_sensors: %s refuses a write of battery_low (the DP3 twin row is decode only)", who);
        check(!encode(*d, "battery_low", bval(true), test_ctx()).ok && !encode(*d, "battery_low", bval(false), test_ctx()).ok &&
              !encode(*d, "battery_low", str("low"), test_ctx()).ok && !encode(*d, "battery_low", uval(0), test_ctx()).ok, what);
        // Exposes (tuya.ts:4460-4476): z2m's own, battery 0..100 as diagnostic, no on / off.
        std::snprintf(what, sizeof what, "t37_th_sensors: %s exposes temperature, humidity, battery, battery_low, battery_level", who);
        const Expose* bat = find_expose(*d, "battery");
        const Expose* lv = find_expose(*d, "battery_level");
        check(d->exposes_count == 5 && t37_expose(*d, "temperature", ExposeType::Numeric, Access::State, "°C") &&
              t37_expose(*d, "humidity", ExposeType::Numeric, Access::State, "%") &&
              t37_expose(*d, "battery", ExposeType::Numeric, Access::State, "%") && bat && bat->value_min == 0 && bat->value_max == 100 &&
              t37_expose(*d, "battery_low", ExposeType::Binary, Access::State, nullptr) &&
              t37_expose(*d, "battery_level", ExposeType::Enum, Access::State, nullptr) && lv && lv->enum_count == 3 &&
              std::strcmp(lv->enum_values[0], "low") == 0 && std::strcmp(lv->enum_values[1], "middle") == 0 && std::strcmp(lv->enum_values[2], "high") == 0 &&
              !find_expose(*d, "state"), what);
    }
}

// z2m legacy.fromZigbee.tuya_air_quality (lib/legacy.ts:2052-2097). Per manufacturer: the default branch DP2 co2, DP22 formaldehyd; dwcarsat and
// ryfmq5rl / mja3fuja remap DP2 / DP22; every one decodes DP20 -> formaldehyd (tuyaSahkFormaldehyd, :2089-2090), DP18 temperature with the sign quirk
// (:2061), DP19 humidity / 10, DP21 voc (/ 10 on ryfmq5rl).
struct T37Vec { std::uint8_t dp; std::uint32_t raw; const char* key; double want; };   // key null: the report is dropped, nothing published
void t37_vectors(const char* mid, const char* mfr, const char* model, std::initializer_list<T37Vec> vecs) {
    char who[80], what[200];
    std::snprintf(who, sizeof who, "%s / %s", mid, mfr);
    const PreparedDefinition* d = resolve(mid, mfr);
    std::snprintf(what, sizeof what, "t37_air_quality: %s is %s", who, model);
    check(is(d, model), what);
    if (!d) return;
    std::snprintf(what, sizeof what, "t37_air_quality: %s sends no configure (legacy fromZigbee, no tuyaBase)", who);
    check(d->configure == nullptr, what);
    for (const T37Vec& v : vecs) {
        if (v.key) { t37_one(*d, who, v.dp, 0x02, t37_num(v.raw), v.key, v.want); continue; }
        const DispatchResult r = tuya_report(*d, v.dp, 0x02, t37_num(v.raw), test_ctx());
        std::snprintf(what, sizeof what, "t37_air_quality: %s DP%d %u is dropped (nothing published)", who, v.dp, v.raw);
        check(r.any_matched && r.merged.count == 0, what);
    }
}

void t37_air_quality() {
    // The default branch: 8ygsuhe1 (was a presence zone radar), yvx5lh6k, c2fmom5z, and their _TZE204 twins. Oracle (TS0601_air_quality_sensor).
    for (const char* mfr : {"_TZE200_8ygsuhe1", "_TZE200_yvx5lh6k", "_TZE200_c2fmom5z", "_TZE204_c2fmom5z", "_TZE204_yvx5lh6k"})
        t37_vectors("TS0601", mfr, "TS0601_air_quality_sensor",
                    {{18, 251, "temperature", 25.1}, {18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "co2", 800}, {2, 1001, "co2", 1001},
                     {20, 5, "formaldehyd", 5}, {21, 100, "voc", 100}, {22, 358, "formaldehyd", 358}});
    t37_vectors("TS0601", "_TZE200_mja3fuja", "TS0601_air_quality_sensor",
                {{18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "formaldehyd", 800}, {20, 5, "formaldehyd", 5}, {21, 100, "voc", 100},
                 {22, 358, "co2", 358}});
    // ryfmq5rl (was a radar_v5): DP2 formaldehyd / 100, DP21 voc / 10, DP22 co2.
    t37_vectors("TS0601", "_TZE200_ryfmq5rl", "TS0601_air_quality_sensor",
                {{18, 251, "temperature", 25.1}, {18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "formaldehyd", 8}, {2, 1000, "formaldehyd", 10},
                 {2, 1001, "formaldehyd", 10.01}, {20, 5, "formaldehyd", 5}, {21, 100, "voc", 10}, {22, 358, "co2", 358}});
    // The Smart Air Housekeeper: dwcarsat remaps DP22 -> co2 and DP2 -> pm25 (above 1000 dropped); blfcpsxz is the default branch.
    for (const char* mfr : {"_TZE200_dwcarsat", "_TZE204_dwcarsat"})
        t37_vectors("TS0601", mfr, "TS0601_smart_air_house_keeper",
                    {{18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "pm25", 800}, {2, 1000, "pm25", 1000}, {2, 1001, nullptr, 0},
                     {20, 5, "formaldehyd", 5}, {21, 100, "voc", 100}, {22, 358, "co2", 358}});
    t37_vectors("TS0601", "_TZE200_blfcpsxz", "TS0601_smart_air_house_keeper",
                {{18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "co2", 800}, {2, 1001, "co2", 1001}, {20, 5, "formaldehyd", 5},
                 {21, 100, "voc", 100}, {22, 358, "formaldehyd", 358}});
    // The CO2 sensors on the same converter: the default branch (tuya.ts:5013, :5022).
    for (const char* mfr : {"_TZE200_ogkdpgy2", "_TZE200_3ejwxpmu", "_TZE204_3ejwxpmu"})
        t37_vectors("TS0601", mfr, "TS0601_temperature_humidity_co2_sensor",
                    {{18, 0xFFF6, "temperature", -0.9}, {19, 426, "humidity", 42.6}, {2, 800, "co2", 800}, {22, 358, "formaldehyd", 358}});
    t37_vectors("TS0601", "_TZE204_ogkdpgy2", "TS0601_co2_sensor", {{18, 0xFFF6, "temperature", -0.9}, {2, 800, "co2", 800}, {22, 358, "formaldehyd", 358}});
}

// The exposes z2m lists for each (tuya.ts:4901, :5008, :5018, :5027): units as there, pm25 0..999 step 1, the CO2 sensors only what they name.
void t37_aq_exposes() {
    char what[200];
    for (const char* mfr : {"_TZE200_8ygsuhe1", "_TZE200_yvx5lh6k", "_TZE200_c2fmom5z", "_TZE204_c2fmom5z", "_TZE204_yvx5lh6k", "_TZE200_mja3fuja", "_TZE200_ryfmq5rl"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        std::snprintf(what, sizeof what, "t37_aq_exposes: %s lists temperature, humidity, co2, voc (ppb), formaldehyd (µg/m³) as State and nothing else", mfr);
        check(d && d->exposes_count == 5 && t37_expose(*d, "temperature", ExposeType::Numeric, Access::State, "°C") &&
              t37_expose(*d, "humidity", ExposeType::Numeric, Access::State, "%") && t37_expose(*d, "co2", ExposeType::Numeric, Access::State, "ppm") &&
              t37_expose(*d, "voc", ExposeType::Numeric, Access::State, "ppb") &&
              t37_expose(*d, "formaldehyd", ExposeType::Numeric, Access::State, "µg/m³") && !find_expose(*d, "formaldehyde"), what);
    }
    for (const char* mfr : {"_TZE200_dwcarsat", "_TZE204_dwcarsat", "_TZE200_blfcpsxz"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        const Expose* pm = d ? find_expose(*d, "pm25") : nullptr;
        std::snprintf(what, sizeof what, "t37_aq_exposes: %s lists the six of TS0601_smart_air_house_keeper, pm25 0..999 step 1", mfr);
        check(d && d->exposes_count == 6 && t37_expose(*d, "temperature", ExposeType::Numeric, Access::State, "°C") &&
              t37_expose(*d, "humidity", ExposeType::Numeric, Access::State, "%") && t37_expose(*d, "co2", ExposeType::Numeric, Access::State, "ppm") &&
              t37_expose(*d, "voc", ExposeType::Numeric, Access::State, "ppb") &&
              t37_expose(*d, "formaldehyd", ExposeType::Numeric, Access::State, "µg/m³") &&
              t37_expose(*d, "pm25", ExposeType::Numeric, Access::State, "µg/m³") && pm && pm->value_min == 0 && pm->value_max == 999 && pm->value_step == 1, what);
    }
    for (const char* mfr : {"_TZE200_ogkdpgy2", "_TZE200_3ejwxpmu", "_TZE204_3ejwxpmu"}) {
        const PreparedDefinition* d = resolve("TS0601", mfr);
        std::snprintf(what, sizeof what, "t37_aq_exposes: %s lists temperature, humidity and co2 only", mfr);
        check(d && d->exposes_count == 3 && t37_expose(*d, "temperature", ExposeType::Numeric, Access::State, "°C") &&
              t37_expose(*d, "humidity", ExposeType::Numeric, Access::State, "%") && t37_expose(*d, "co2", ExposeType::Numeric, Access::State, "ppm"), what);
    }
    const PreparedDefinition* co2 = resolve("TS0601", "_TZE204_ogkdpgy2");
    check(co2 && co2->exposes_count == 1 && t37_expose(*co2, "co2", ExposeType::Numeric, Access::State, "ppm"), "t37_aq_exposes: _TZE204_ogkdpgy2 lists co2 only");
}

// What the moved fingerprints were: nothing of it is left, and the stale definitions are gone from the registry.
void t37_moved() {
    for (const char* gone : {"TS0601_bq5c8xfe", "TS0601_plug_bjawzodf", "TS0601_presence_zone", "TS0601_radar_v5", "TS0601_air_quality"}) {
        char what[160];
        std::snprintf(what, sizeof what, "t37_moved: no registered definition is called %s", gone);
        check(named(gone) == nullptr, what);
    }
    const PreparedDefinition* zone = resolve("TS0601", "_TZE200_8ygsuhe1");
    check(zone && !find_expose(*zone, "presence") && !find_expose(*zone, "zone_1_presence"), "t37_moved: _TZE200_8ygsuhe1 is not a presence radar any more (tuya.ts:4888)");
    const PreparedDefinition* radar = resolve("TS0601", "_TZE200_ryfmq5rl");
    check(radar && !find_expose(*radar, "presence") && !find_expose(*radar, "sensitivity"), "t37_moved: _TZE200_ryfmq5rl is not a radar any more (tuya.ts:4890)");
}

// dp::temperature_legacy_sign(dp, key): z2m `(value > 0x2000 ? value - 0xffff : value) / 10` (lib/legacy.ts:2061, :3119). Read only; a value datapoint only.
void t37_legacy_sign() {
    const tuya::TuyaDpMapEntry e = tuya::dp::temperature_legacy_sign(18, "temperature");
    check(e.dp_id == 18 && e.out_key && std::strcmp(e.out_key, "temperature") == 0 && e.divisor == 10 && e.expand != nullptr && (e.flags & tuya::kTuyaDpFlagDecodeOnly),
          "t37_legacy_sign: the row is a decode-only /10 expander on the key it is given");
    const tuya::TuyaDpMapEntry k = tuya::dp::temperature_legacy_sign(1, "local_temperature");
    check(k.out_key && std::strcmp(k.out_key, "local_temperature") == 0, "t37_legacy_sign: the key is the caller's");
    struct V { std::int64_t raw; double want; };
    for (const V& v : {V{251, 25.1}, V{0, 0.0}, V{-9, -0.9}, V{0xFFF6, -0.9}, V{0x2000, 819.2}, V{0x2001, -5734.2}, V{0xFFFF, 0.0}, V{0xFFFF + 1, 0.1}}) {
        char what[120];
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
        const bool ok = tuya::tuya_dp_expand_legacy_sign(e, ival(v.raw), test_ctx(), out);
        const Value* r = out.find("temperature");
        std::snprintf(what, sizeof what, "t37_legacy_sign: raw %lld -> %g", static_cast<long long>(v.raw), v.want);
        check(ok && r && r->type == ValueType::Float && approx(r->f, v.want), what);
    }
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    check(!tuya::tuya_dp_expand_legacy_sign(e, bval(true), test_ctx(), out) && !tuya::tuya_dp_expand_legacy_sign(e, uval(3), test_ctx(), out) && out.count == 0,
          "t37_legacy_sign: a bool or an enum report abstains, as a Numeric row does");
}

void t37_th_aq() {
    t37_legacy_sign();
    t37_th_sensors();
    t37_air_quality();
    t37_aq_exposes();
    t37_moved();
}

// ── Task 38: sensor stubs graduated ──────────────────────────────────────────────────────────────────────────────────────────────────────
// S-LUX-ZB (tuya.ts:7282), TS0601_pir (:17792), ZPIR-10 (:24522), SZT06 V2.0 (:22992), ZS-SF00 (:29430), DHT0001 (:29870), ZG-105NTH (:29955), ZG-103V (:30226).
// Expected values: scripts/t38_z2m_vectors.js (z2m's own converters; task-38-z2m-vectors.txt). The exposes are z2m's (scripts/t38_exposes_inc.py from the oracle).
// Every fingerprint is resolved, never named.
#include "test_parity_tuya_t38_exposes.inc"

void t38_one(const PreparedDefinition& d, const char* who, std::uint8_t dp, std::uint8_t type, const Bytes& data, const char* key, double want) {
    char what[260];
    const DispatchResult r = tuya_report(d, dp, type, data, test_ctx());
    std::snprintf(what, sizeof what, "t38: %s DP%d -> %s = %g, and no other key", who, dp, key, want);
    const bool ok = r.any_matched && r.merged.count == 1 && has(r, key) && approx(f_of(r, key), want, 1e-4);
    if (!ok) std::printf("  t38: %s DP%d gave %u key(s), %s = %g\n", who, dp, static_cast<unsigned>(r.merged.count), key, f_of(r, key));
    check(ok, what);
}
void t38_word(const PreparedDefinition& d, const char* who, std::uint8_t dp, std::uint8_t type, const Bytes& data, const char* key, const char* word) {
    char what[260];
    const DispatchResult r = tuya_report(d, dp, type, data, test_ctx());
    std::snprintf(what, sizeof what, "t38: %s DP%d type %d -> %s = %s, and no other key", who, dp, type, key, word);
    check(r.any_matched && r.merged.count == 1 && s_is(r, key, word), what);
}
void t38_bool(const PreparedDefinition& d, const char* who, std::uint8_t dp, std::uint8_t type, const Bytes& data, const char* key, bool want) {
    char what[260];
    const DispatchResult r = tuya_report(d, dp, type, data, test_ctx());
    std::snprintf(what, sizeof what, "t38: %s DP%d type %d -> %s = %s, and no other key", who, dp, type, key, want ? "true" : "false");
    check(r.any_matched && r.merged.count == 1 && b_is(r, key, want), what);
}
// A write of a numeric setting: one value datapoint (type 0x02, four bytes, two's complement), as z2m's tz.datapoints sends it.
void t38_write(const PreparedDefinition& d, const char* who, const char* key, double v, std::uint8_t dp, std::uint32_t raw) {
    char what[260];
    std::snprintf(what, sizeof what, "t38: %s write %s = %g -> DP%u value %u (z2m dataRequest)", who, key, v, static_cast<unsigned>(dp), static_cast<unsigned>(raw));
    bytes_are(encode(d, key, real(static_cast<float>(v)), test_ctx()),
              tuya_frame({dp, 0x02, 0x00, 0x04, static_cast<std::uint8_t>(raw >> 24), static_cast<std::uint8_t>(raw >> 16), static_cast<std::uint8_t>(raw >> 8),
                          static_cast<std::uint8_t>(raw)}), what);
}

bool t38_words(const Expose& e, const char* csv) {
    std::vector<std::string> w;
    const std::string s(csv);
    for (std::size_t p = 0;;) {
        const std::size_t q = s.find(',', p);
        w.push_back(s.substr(p, q == std::string::npos ? std::string::npos : q - p));
        if (q == std::string::npos) break;
        p = q + 1;
    }
    if (e.enum_count != w.size()) return false;
    for (std::size_t i = 0; i < w.size(); ++i)
        if (!e.enum_values || std::strcmp(e.enum_values[i], w[i].c_str()) != 0) return false;
    return true;
}

// The definition lists exactly z2m's exposes (same keys, types, access, units, bounds, words), nothing else.
// `hidden`: a key z2m's list leaves out for this device (its exposes are a function of the manufacturer, tuya.ts:17799-17806): the oracle rows minus that
// key, and the definition must not list it.
void t38_exposes_of(const PreparedDefinition& d, const char* who, const char* model, const char* hidden = nullptr) {
    std::size_t rows = 0;
    for (const T38Expose& x : kT38Exposes) {
        if (std::strcmp(x.model, model) != 0) continue;
        if (hidden && std::strcmp(x.key, hidden) == 0) continue;
        ++rows;
        char what[260];
        std::snprintf(what, sizeof what, "t38_exposes: %s lists %s (%s, access %u)", who, x.key, x.type, x.access);
        const Expose* e = find_expose(d, x.key);
        if (!e) { check(false, what); continue; }
        const ExposeType want_t = std::strcmp(x.type, "numeric") == 0 ? ExposeType::Numeric : std::strcmp(x.type, "enum") == 0 ? ExposeType::Enum : ExposeType::Binary;
        const unsigned acc = e->access == Access::State ? 1u : e->access == Access::Set ? 2u : 3u;
        bool ok = e->type == want_t && acc == x.access && ((x.unit == nullptr) == (e->unit == nullptr)) && (!x.unit || std::strcmp(x.unit, e->unit) == 0);
        if (x.min != kT38None) ok = ok && approx(expose_min(*e), x.min, 1e-9);
        if (x.max != kT38None) ok = ok && approx(expose_max(*e), x.max, 1e-9);
        if (x.step != kT38None) ok = ok && approx(expose_step(*e), x.step, 1e-9);
        else ok = ok && e->value_step == 0;
        if (x.min == kT38None && x.max == kT38None) ok = ok && e->value_min == 0 && e->value_max == 0;   // z2m sets no bounds: neither does the def
        if (want_t == ExposeType::Enum) ok = ok && t38_words(*e, x.values);
        if (!ok) std::printf("  t38_exposes: %s %s: type %d access %u unit %s min %g max %g step %g\n", who, x.key, static_cast<int>(e->type), acc,
                             e->unit ? e->unit : "-", expose_min(*e), expose_max(*e), expose_step(*e));
        check(ok, what);
    }
    char what[200];
    std::snprintf(what, sizeof what, "t38_exposes: %s lists exactly z2m's %zu exposes (found %zu)", who, rows, static_cast<std::size_t>(d.exposes_count));
    check(rows > 0 && d.exposes_count == rows, what);
    if (hidden) {
        std::snprintf(what, sizeof what, "t38_exposes: %s does not list %s (z2m hides it on this manufacturer)", who, hidden);
        check(find_expose(d, hidden) == nullptr, what);
    }
    // z2m: e.battery() is a diagnostic 0..100 %.
    if (hidden && std::strcmp(hidden, "battery") == 0) return;
    const Expose* b = find_expose(d, "battery");
    std::snprintf(what, sizeof what, "t38_exposes: %s battery is a diagnostic 0..100", who);
    check(b && b->category == ExposeCategory::Diagnostic && b->value_min == 0 && b->value_max == 100, what);
}

struct T38Def { const char* model; const char* vendor; const char* mid; const char* mfr; bool magic; const char* hidden = nullptr; };
const T38Def kT38Defs[] = {
    {"S-LUX-ZB", "Tuya", "TS0601", "_TZE200_pisltm67", false},
    {"S-LUX-ZB", "Tuya", "isltm67", "_TYST11_pisltm67", false},
    {"TS0601_pir", "Tuya", "TS0601", "_TZE200_f1pvdgoh", true},
    {"TS0601_pir", "Tuya", "TS0601", "_TZE200_me6wtiqs", true},
    {"TS0601_pir", "Tuya", "TS0601", "_TZE200_ghynnvos", true, "battery"},   // z2m: no battery expose on the Conecto COZIGPMS (tuya.ts:17799-17806)
    {"TS0601_pir", "Tuya", "?B", "_TZE200_f1pvdgoh", true},   // z2m `\u0000B`: the hub renders a leading NUL as `?`
    {"ZPIR-10", "Tuya", "TS0601", "_TZE200_ppuj1vem", true},
    {"SZT06 V2.0", "Tuya", "TS0601", "_TZ3000_kkerjand", false},
    {"ZS-SF00", "Arteco", "Arteco", "A89G12C", true},
    {"DHT0001", "Excellux", "Excellux", "DHT0001", true},
    {"DHT0001", "Excellux", "Excellux", "DHTA001", true},
    {"ZG-105NTH", "Excellux", "Excellux", "NTCHT01", true},
    {"ZG-105NTH", "Excellux", "Excellux", "NTCHT02", true},
    {"ZG-105NTH", "Excellux", "Excellux", "NTCHT03", true},
    {"ZG-103V", "Excellux", "Excellux", "VABRATE", true},
};

// Identity (model and vendor as z2m), the magic packet (tuyaBase({dp: true}) sends it, S-LUX-ZB and SZT06 have none: legacy fromZigbee / modern extends
// without tuyaBase), no phantom `state` / `voltage` exposes, no genOnOff bind, and the exposes of the model once.
void t38_identity() {
    std::map<std::string, const PreparedDefinition*> first;   // model (+ the key hidden on it) -> its definition
    for (const T38Def& f : kT38Defs) {
        char who[100], what[260];
        std::snprintf(who, sizeof who, "%s (%s / %s)", f.model, f.mid, f.mfr);
        const PreparedDefinition* d = resolve(f.mid, f.mfr);
        std::snprintf(what, sizeof what, "t38_identity: %s resolves", who);
        check(d != nullptr, what);
        if (!d) continue;
        std::snprintf(what, sizeof what, "t38_identity: %s is model %s, vendor %s", who, f.model, f.vendor);
        check(is(d, f.model) && d->vendor && std::strcmp(d->vendor, f.vendor) == 0, what);
        Rec r;
        bool resolved = false;
        t11_configure(f.mid, f.mfr, r, resolved);
        std::snprintf(what, sizeof what, "t38_identity: %s gets %d magic read(s) (z2m: %s)", who, f.magic ? 1 : 0, f.magic ? "tuyaBase({dp: true})" : "no tuyaBase");
        check(t11_magic_reads(r) == (f.magic ? 1 : 0), what);
        std::snprintf(what, sizeof what, "t38_identity: %s carries the stub or a magic step, not both", who);
        check(!(t11_has_stub(*d) && t11_has_step(*d)), what);
        std::snprintf(what, sizeof what, "t38_identity: %s has no genOnOff bind and no `state` expose", who);
        check(!bound_to(*d, 0x0006) && !find_expose(*d, "state"), what);
        if (std::strcmp(f.model, "SZT06 V2.0") != 0) {
            std::snprintf(what, sizeof what, "t38_identity: %s has no phantom `voltage` expose and binds / reports nothing (z2m binds nothing)", who);
            check(!find_expose(*d, "voltage") && !bound_to(*d, 0x0001) && d->reports_count == 0, what);
        }
        const std::string key = std::string(f.model) + "/" + (f.hidden ? f.hidden : "");
        const auto it = first.find(key);
        if (it == first.end()) {
            first[key] = d;
            t38_exposes_of(*d, f.model, f.model, f.hidden);
        } else {
            std::snprintf(what, sizeof what, "t38_identity: %s is the same definition as the first fingerprint of %s", who, f.model);
            check(it->second == d, what);
        }
    }
    // The stub and the wrong device they were: no definition carries the old names.
    for (const char* m : {"TS0601_body", "TS0601_hcho_co2", "TS0601__TZE200_f1pvdgoh", "TS0601__TZE200_me6wtiqs", "TS0601__TZE200_ghynnvos", "TS0601__TZ3000_kkerjand"}) {
        char what[160];
        std::snprintf(what, sizeof what, "t38_identity: no definition is called %s any more", m);
        check(named(m) == nullptr, what);
    }
}

// S-LUX-ZB: legacy.fromZigbee.SLUXZB (lib/legacy.ts:4009-4028): DP2 illuminance, DP4 battery, DP1 brightness_level {0 low, 1 middle, 2 high} from any wire type; the
// body-presence rows it replaces (presence, fall_detected, heart_rate) are gone. z2m binds genBasic only (tuya.ts:7286-7290), no configure of its own.
void t38_slux() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_pisltm67");
    if (!d) { check(false, "t38_slux: resolves"); return; }
    const char* who = "S-LUX-ZB";
    check(d->bindings_count == 1 && d->bindings[0].cluster_id == 0x0000 && d->bindings[0].endpoint == 1, "t38_slux: binds genBasic on endpoint 1 and nothing else (tuya.ts:7286-7290)");
    check(d->tuya_legacy_datapoints, "t38_slux: legacy Tuya converter, no retransmit filter");
    t38_one(*d, who, 2, 0x02, t37_num(123), "illuminance", 123);       // oracle: {"illuminance":123}
    t38_one(*d, who, 2, 0x02, t37_num(0), "illuminance", 0);
    t38_one(*d, who, 4, 0x02, t37_num(87), "battery", 87);              // {"battery":87}
    const char* lvl[] = {"low", "middle", "high"};
    for (std::uint8_t v = 0; v < 3; ++v) {
        t38_word(*d, who, 1, 0x04, {v}, "brightness_level", lvl[v]);   // enum
        t38_word(*d, who, 1, 0x02, t37_num(v), "brightness_level", lvl[v]);   // value
    }
    // z2m: no word for 3, so the converter returns {} and publishes no brightness_level (the hub's runtime lists the unmapped datapoint as `dp_1`).
    check(!has(tuya_report(*d, 1, 0x04, {3}, test_ctx()), "brightness_level"), "t38_slux: DP1 enum 3 has no word and publishes no brightness_level (oracle {})");
    for (const char* k : {"presence", "fall_detected", "heart_rate", "state"}) {
        char what[120];
        std::snprintf(what, sizeof what, "t38_slux: DP1 / DP2 / DP3 reports publish no %s", k);
        const DispatchResult a = tuya_report(*d, 1, 0x01, {1}, test_ctx());
        const DispatchResult b = tuya_report(*d, 2, 0x01, {1}, test_ctx());
        const DispatchResult c = tuya_report(*d, 3, 0x02, t37_num(60), test_ctx());
        check(!has(a, k) && !has(b, k) && !has(c, k), what);
    }
    const Expose* bl = find_expose(*d, "brightness_level");
    check(bl && bl->type == ExposeType::Enum && bl->access == Access::State, "t38_slux: brightness_level is a read-only enum");
}

// TS0601_pir (tuya.ts:17792-17828) and ZPIR-10 (:24522-24533): DP1 occupancy = trueFalse0 (`v === 0`), DP4 battery raw, DP101 illuminance raw.
void t38_presence(const PreparedDefinition& d, const char* who) {
    t38_bool(d, who, 1, 0x04, {0}, "occupancy", true);                 // oracle: enum 0 -> true
    t38_bool(d, who, 1, 0x04, {1}, "occupancy", false);
    t38_bool(d, who, 1, 0x02, t37_num(0), "occupancy", true);          // value 0 -> true
    t38_bool(d, who, 1, 0x02, t37_num(1), "occupancy", false);
    t38_one(d, who, 4, 0x02, t37_num(100), "battery", 100);
    t38_one(d, who, 101, 0x02, t37_num(215), "illuminance", 215);
    t38_one(d, who, 101, 0x02, t37_num(2312), "illuminance", 2312);
    for (const char* k : {"state", "voltage", "formaldehyde", "co2", "humidity"}) {
        char what[160];
        std::snprintf(what, sizeof what, "t38_presence: %s publishes no %s", who, k);
        const DispatchResult a = tuya_report(d, 2, 0x02, t37_num(1000), test_ctx());
        const DispatchResult b = tuya_report(d, 3, 0x02, t37_num(500), test_ctx());
        const DispatchResult c = tuya_report(d, 18, 0x02, t37_num(215), test_ctx());
        const DispatchResult e = tuya_report(d, 19, 0x02, t37_num(500), test_ctx());
        check(!has(a, k) && !has(b, k) && !has(c, k) && !has(e, k), what);
    }
}

void t38_pir_zpir() {
    // `_TZE200_ghynnvos` (Conecto COZIGPMS) has a definition of its own: z2m lists no battery expose for it (tuya.ts:17799-17806; scripts/t38_z2m_vectors.js
    // prints the lists per manufacturer) but decodes DP4 for every manufacturer.
    const PreparedDefinition* ids[] = {resolve("TS0601", "_TZE200_f1pvdgoh"), resolve("TS0601", "_TZE200_me6wtiqs"), resolve("?B", "_TZE200_f1pvdgoh")};
    const char* names[] = {"TS0601_pir _TZE200_f1pvdgoh", "TS0601_pir _TZE200_me6wtiqs", "TS0601_pir ?B / _TZE200_f1pvdgoh"};
    for (int i = 0; i < 3; ++i) {
        if (!ids[i]) { check(false, "t38_pir: resolves"); continue; }
        t38_presence(*ids[i], names[i]);
        char what[160];
        std::snprintf(what, sizeof what, "t38_pir: %s is one definition with the other ids that list battery", names[i]);
        check(ids[i] == ids[0], what);
    }
    const PreparedDefinition* g = resolve("TS0601", "_TZE200_ghynnvos");
    if (!g) check(false, "t38_pir: _TZE200_ghynnvos resolves");
    else {
        t38_presence(*g, "TS0601_pir _TZE200_ghynnvos");
        check(g != ids[0] && is(g, "TS0601_pir"), "t38_pir: _TZE200_ghynnvos is its own TS0601_pir definition (no battery expose)");
        check(find_expose(*g, "battery") == nullptr && find_expose(*g, "occupancy") && find_expose(*g, "illuminance") && g->exposes_count == 2,
              "t38_pir: _TZE200_ghynnvos lists occupancy and illuminance only, as z2m");
        check(t33_has(g, "Conecto", "COZIGPMS"), "t38_pir: _TZE200_ghynnvos keeps the white label Conecto COZIGPMS");
    }
    // z2m's white labels of the model (tuya.ts:17811-17814): Immax 07527L (_TZE200_me6wtiqs), Conecto COZIGPMS (_TZE200_ghynnvos).
    check(t33_has(ids[0], "Immax", "07527L"), "t38_pir: white label Immax 07527L");
    check(find_expose(*ids[0], "battery") != nullptr, "t38_pir: the other ids list battery");
    if (const PreparedDefinition* z = resolve("TS0601", "_TZE200_ppuj1vem")) t38_presence(*z, "ZPIR-10 _TZE200_ppuj1vem");
    else check(false, "t38_zpir: resolves");
}

// ZS-SF00 (tuya.ts:29469-29486): the soil sensor datapoints; seven settings are writable, the calibrations as raw int32 (a negative one in two's complement).
struct T38Row { std::uint8_t dp; const char* key; std::uint32_t raw; double want; };
struct T38Wr { const char* key; double v; std::uint8_t dp; std::uint32_t raw; };
void t38_rows(const PreparedDefinition& d, const char* who, std::initializer_list<T38Row> rows) {
    for (const T38Row& r : rows) t38_one(d, who, r.dp, 0x02, t37_num(r.raw), r.key, r.want);
}
void t38_writes(const PreparedDefinition& d, const char* who, std::initializer_list<T38Wr> ws) {
    for (const T38Wr& w : ws) t38_write(d, who, w.key, w.v, w.dp, w.raw);
}
void t38_levels(const PreparedDefinition& d, const char* who, std::uint8_t dp, const char* key, std::initializer_list<const char*> words) {
    std::uint8_t v = 0;
    for (const char* w : words) t38_word(d, who, dp, 0x04, {v++}, key, w);
}

void t38_sf00() {
    const PreparedDefinition* d = resolve("Arteco", "A89G12C");
    if (!d) { check(false, "t38_sf00: resolves"); return; }
    const char* who = "ZS-SF00";
    t38_rows(*d, who, {{3, "soil_moisture", 215, 215}, {5, "temperature", 215, 21.5}, {5, "temperature", 0xFFFFFFFBu, -0.5}, {14, "battery", 100, 100},
                       {101, "humidity", 215, 215}, {102, "illuminance", 2312, 2312}, {103, "soil_sampling", 100, 100}, {104, "soil_calibration", 0xFFFFFFFBu, -5},
                       {105, "humidity_calibration", 215, 215}, {106, "illuminance_calibration", 0xFFFFFFFBu, -5}, {107, "temperature_calibration", 215, 21.5},
                       {107, "temperature_calibration", 0xFFFFFFFBu, -0.5}, {110, "soil_warning", 100, 100}, {112, "soil_fertility", 2312, 2312},
                       {114, "soil_fertility_warning_setting", 215, 215}});
    t38_levels(*d, who, 111, "water_warning", {"none", "alarm"});
    t38_levels(*d, who, 115, "soil_fertility_warning", {"none", "alarm"});
    t38_writes(*d, who, {{"soil_sampling", 5, 103, 5}, {"soil_calibration", -5, 104, 0xFFFFFFFBu}, {"humidity_calibration", 1, 105, 1}, {"illuminance_calibration", 21.5, 106, 22},
                         {"temperature_calibration", 1, 107, 10}, {"temperature_calibration", -0.5, 107, 0xFFFFFFFBu}, {"temperature_calibration", 0.01, 107, 0},
                         {"soil_warning", 5, 110, 5}, {"soil_fertility_warning_setting", 5, 114, 5}});
}

// DHT0001 (tuya.ts:29937-29952): temperature / humidity / calibrations / thresholds all /100; the warnings are {none 0, low 1, high 2}.
void t38_dht() {
    for (const char* mfr : {"DHT0001", "DHTA001"}) {
        const PreparedDefinition* d = resolve("Excellux", mfr);
        if (!d) { check(false, "t38_dht: resolves"); continue; }
        char who[40];
        std::snprintf(who, sizeof who, "DHT0001 %s", mfr);
        t38_rows(*d, who, {{4, "battery", 100, 100}, {5, "temperature", 2312, 23.12}, {5, "temperature", 0xFFFFFFFBu, -0.05}, {101, "sampling_interval", 215, 215},
                           {114, "temperature_calibration", 215, 2.15}, {115, "temperature_v0_set", 2312, 23.12}, {116, "temperature_v1_set", 0xFFFFFFFBu, -0.05},
                           {118, "humidity", 2312, 23.12}, {119, "humidity_calibration", 100, 1}, {120, "humidity_v0_set", 215, 2.15}, {121, "humidity_v1_set", 100, 1}});
        t38_levels(*d, who, 117, "temperature_warning", {"none", "low", "high"});
        t38_levels(*d, who, 122, "humidity_warning", {"none", "low", "high"});
    }
    const PreparedDefinition* d = resolve("Excellux", "DHT0001");
    if (!d) return;
    t38_writes(*d, "DHT0001", {{"sampling_interval", 5, 101, 5}, {"temperature_calibration", 0.01, 114, 1}, {"temperature_calibration", 23.12, 114, 2312},
                               {"temperature_calibration", -0.5, 114, 0xFFFFFFCEu}, {"temperature_v0_set", 1, 115, 100}, {"temperature_v1_set", -23.12, 116, 0xFFFFF6F8u},
                               {"humidity_calibration", -0.5, 119, 0xFFFFFFCEu}, {"humidity_v0_set", 21.5, 120, 2150}, {"humidity_v1_set", 5, 121, 500}});
    check(t33_has(d, "Excellux", "DHTA001"), "t38_dht: white label Excellux DHTA001 (tuya.ts:29874)");
}

// ZG-105NTH (tuya.ts:30061-30081): the probe on /10, the rest as DHT0001; two white labels (tuya.ts:29959-29962).
void t38_105nth() {
    for (const char* mfr : {"NTCHT01", "NTCHT02", "NTCHT03"}) {
        const PreparedDefinition* d = resolve("Excellux", mfr);
        if (!d) { check(false, "t38_105nth: resolves"); continue; }
        char who[40];
        std::snprintf(who, sizeof who, "ZG-105NTH %s", mfr);
        t38_rows(*d, who, {{1, "probe_temperature", 215, 21.5}, {1, "probe_temperature", 0xFFFFFFFBu, -0.5}, {4, "battery", 100, 100}, {5, "temperature", 2312, 23.12},
                           {101, "sampling_interval", 215, 215}, {108, "probe_temperature_calibration", 215, 21.5}, {109, "probe_temperature_v0_set", 2312, 231.2},
                           {110, "probe_temperature_v1_set", 0xFFFFFFFBu, -0.5}, {114, "temperature_calibration", 215, 2.15}, {115, "temperature_v0_set", 2312, 23.12},
                           {116, "temperature_v1_set", 100, 1}, {118, "humidity", 2312, 23.12}, {119, "humidity_calibration", 215, 2.15}, {120, "humidity_v0_set", 100, 1},
                           {121, "humidity_v1_set", 0xFFFFFFFBu, -0.05}});
        t38_levels(*d, who, 112, "probe_temperature_warning", {"none", "low", "high"});
        t38_levels(*d, who, 117, "temperature_warning", {"none", "low", "high"});
        t38_levels(*d, who, 122, "humidity_warning", {"none", "low", "high"});
    }
    const PreparedDefinition* d = resolve("Excellux", "NTCHT01");
    if (!d) return;
    t38_writes(*d, "ZG-105NTH", {{"sampling_interval", 5, 101, 5}, {"probe_temperature_calibration", 1, 108, 10}, {"probe_temperature_calibration", -0.5, 108, 0xFFFFFFFBu},
                                 {"probe_temperature_v0_set", 21.5, 109, 215}, {"probe_temperature_v1_set", -5, 110, 0xFFFFFFCEu}, {"temperature_calibration", 0.01, 114, 1},
                                 {"temperature_v0_set", 23.12, 115, 2312}, {"temperature_v1_set", -0.5, 116, 0xFFFFFFCEu}, {"humidity_calibration", 5, 119, 500},
                                 {"humidity_v0_set", 1, 120, 100}, {"humidity_v1_set", 23.12, 121, 2312}});
    check(t33_has(d, "Excellux", "ZG-106NTH") && t33_has(d, "Excellux", "EZ-L01NTH"), "t38_105nth: white labels ZG-106NTH and EZ-L01NTH");
}

// ZG-103V (tuya.ts:30241-30247): DP3 vibration (raw: a bool datapoint), DP4 battery, DP6 vibration_sensitivity (0..50, writable).
void t38_103v() {
    const PreparedDefinition* d = resolve("Excellux", "VABRATE");
    if (!d) { check(false, "t38_103v: resolves"); return; }
    const char* who = "ZG-103V";
    t38_bool(*d, who, 3, 0x01, {1}, "vibration", true);                // oracle: bool 1 -> true
    t38_bool(*d, who, 3, 0x01, {0}, "vibration", false);
    t38_rows(*d, who, {{4, "battery", 100, 100}, {6, "vibration_sensitivity", 215, 215}});
    t38_writes(*d, who, {{"vibration_sensitivity", 5, 6, 5}, {"vibration_sensitivity", 0, 6, 0}, {"vibration_sensitivity", 21.5, 6, 22}});
}

// SZT06 V2.0 (tuya.ts:22992-22998): m.temperature() + m.humidity() + m.identify({isSleepy}) + m.battery({voltage: true}); a plain Zigbee device (no 0xEF00).
Bytes t38_report(std::uint16_t attr, std::uint8_t type, std::initializer_list<std::uint8_t> value) {
    Bytes f = {0x18, ++g_t27_tsn, 0x0A, std::uint8_t(attr & 0xFF), std::uint8_t(attr >> 8), type};
    f.insert(f.end(), value.begin(), value.end());
    return f;
}
void t38_szt06() {
    const PreparedDefinition* d = resolve("TS0601", "_TZ3000_kkerjand");
    if (!d) { check(false, "t38_szt06: resolves"); return; }
    RuntimeContext& ctx = test_ctx();
    DispatchResult r = zcl(*d, 0x0402, t38_report(0x0000, 0x29, {0x08, 0x09}), ctx);          // 2312 -> 23.12
    check(r.merged.count == 1 && approx(f_of(r, "temperature"), 23.12, 1e-4), "t38_szt06: temperature 2312 -> 23.12 (oracle {temperature: 23.12})");
    r = zcl(*d, 0x0402, t38_report(0x0000, 0x29, {0x00, 0xFE}), ctx);                           // -512 -> -5.12
    check(r.merged.count == 1 && approx(f_of(r, "temperature"), -5.12, 1e-4), "t38_szt06: temperature -512 -> -5.12");
    r = zcl(*d, 0x0405, t38_report(0x0000, 0x21, {0x8F, 0x19}), ctx);                          // 6543 -> 65.43
    check(r.merged.count == 1 && approx(f_of(r, "humidity"), 65.43, 1e-4), "t38_szt06: humidity 6543 -> 65.43 (oracle {humidity: 65.43})");
    Bytes both = {0x18, ++g_t27_tsn, 0x0A, 0x21, 0x00, 0x20, 150, 0x20, 0x00, 0x20, 30};       // percentage 150 (half percent) + voltage 30 (x 100 mV)
    r = zcl(*d, 0x0001, both, ctx);
    check(r.merged.count == 2 && approx(f_of(r, "battery"), 75, 1e-4) && approx(f_of(r, "voltage"), 3000, 1e-4), "t38_szt06: battery 150 -> 75 %, voltage 30 -> 3000 mV (oracle)");
    r = zcl(*d, 0x0001, t38_report(0x0021, 0x20, {0xFF}), ctx);
    check(!has(r, "battery"), "t38_szt06: battery 255 is invalid and publishes nothing (oracle {})");
    r = zcl(*d, 0x0006, t38_report(0x0000, 0x10, {1}), ctx);
    check(!has(r, "state"), "t38_szt06: a genOnOff report publishes no `state` (z2m has none)");
    // Binds and reporting as z2m's configure (m.temperature / m.humidity {10 s, 1 h, 100}, m.battery {1 h, MAX, 10}); no genOnOff bind.
    check(d->bindings_count == 3 && bound_to(*d, 0x0402) && bound_to(*d, 0x0405) && bound_to(*d, 0x0001) && !bound_to(*d, 0x0006), "t38_szt06: binds msTemperatureMeasurement, msRelativeHumidity, genPowerCfg");
    auto rep = [&](std::uint16_t cl, std::uint16_t attr, std::uint16_t mn, std::uint16_t mx, std::uint32_t ch) {
        for (std::size_t i = 0; i < d->reports_count; ++i) {
            const ReportingSpec& s = d->reports[i];
            if (s.cluster_id == cl && s.attr_id == attr) return s.min_interval == mn && s.max_interval == mx && s.reportable_change == ch;
        }
        return false;
    };
    check(d->reports_count == 3 && rep(0x0402, 0x0000, 10, 3600, 100) && rep(0x0405, 0x0000, 10, 3600, 100) && rep(0x0001, 0x0021, 3600, 65000, 10),
          "t38_szt06: reporting {10 s, 1 h, 100} for temperature and humidity, {1 h, MAX, 10} for the battery percentage (oracle configure)");
    // The configure reads the three attributes back, in z2m's order, and sends no magic packet.
    Rec rc;
    bool resolved = false;
    t11_configure("TS0601", "_TZ3000_kkerjand", rc, resolved);
    std::vector<std::pair<std::uint16_t, Bytes>> reads;
    for (const Sent& s : rc.reads) reads.push_back({s.cluster, s.payload});
    const std::vector<std::pair<std::uint16_t, Bytes>> want = {{0x0402, {0x00, 0x00}}, {0x0405, {0x00, 0x00}}, {0x0001, {0x21, 0x00}}};
    check(reads == want, "t38_szt06: configure reads temperature, humidity, then battery percentage (oracle configure order), no magic packet");
    check(d->power_source_when_unknown == 0x03 && d->configure == nullptr, "t38_szt06: power source Battery when unknown (m.battery), no configure stub");
    // identify: genIdentify identify {identifytime: 3}, a settable enum in the config category; the battery voltage is a diagnostic mV.
    const Enc e = encode(*d, "identify", str("identify"), ctx);
    check(e.ok && e.cluster == 0x0003 && e.frame.size() >= 5 && e.frame[2] == 0x00 && e.frame[e.frame.size() - 2] == 3 && e.frame[e.frame.size() - 1] == 0,
          "t38_szt06: identify -> genIdentify identify {identifytime 3} (oracle)");
    const Expose* idf = find_expose(*d, "identify");
    const Expose* vol = find_expose(*d, "voltage");
    check(idf && idf->category == ExposeCategory::Config && vol && vol->category == ExposeCategory::Diagnostic, "t38_szt06: identify is config, voltage is diagnostic (modernExtend.ts:410, :567)");
}

void t38_sensor_graduations() {
    t38_identity();
    t38_slux();
    t38_pir_zpir();
    t38_sf00();
    t38_dht();
    t38_105nth();
    t38_103v();
    t38_szt06();
}

// ── Task 39: switches, dimmers and a DIN meter on the wrong definition ───────────────────────────────────────────────────────────────────
// SYNTHESIS S4 #5 TS0601_dimmer_1_gang_2 (tuya.ts:6853, `_TZE200_whpb9yts`; was an illuminance sensor), #6 TS0601_dimmer_2 (:6901,
// `_TZE200_e3oitdyu`; was a read-only 2-gang switch), #9 / #10 / #11 TS0601_switch (:7439, `_TZE200_oisqyl4o` was a light sensor,
// `_TZ3000_uim07oem` a placeholder, `_TZE200_7deq70b8` a 3-gang switch + the stray model id ZG-302Z3, which z2m gives to TS0013 :14872),
// #23 TS0601_din (:14650, `_TZE200_fsb6zw01`; was a 4-gang switch), #41 1-ZB-WSD (:26601, `_TZE21C_dohbhb5k` / `_TZE21C_i2ij4rb3`; a battery
// stub and the plain TS0001 switch). Expected values: scripts/t39_z2m_vectors.js (z2m's own converters, task-39-z2m-vectors.txt). The exposes
// are z2m's (the same script, per manufacturer: tests/test_parity_tuya_t39_exposes.inc). Every fingerprint is resolved, never named.
#include "test_parity_tuya_t39_exposes.inc"

// The definition lists exactly z2m's exposes for `tag` ("<z2m model>/<manufacturer>"): key, type, access, unit, bounds, words; nothing else.
void t39_exposes_of(const PreparedDefinition& d, const char* who, const char* tag) {
    std::size_t rows = 0;
    for (const T38Expose& x : kT39Exposes) {
        if (std::strcmp(x.model, tag) != 0) continue;
        ++rows;
        char what[260];
        std::snprintf(what, sizeof what, "t39_exposes: %s lists %s (%s, access %u)", who, x.key, x.type, x.access);
        const Expose* e = find_expose(d, x.key);
        if (!e) { check(false, what); continue; }
        const ExposeType want_t = std::strcmp(x.type, "numeric") == 0 ? ExposeType::Numeric : std::strcmp(x.type, "enum") == 0 ? ExposeType::Enum : ExposeType::Binary;
        const unsigned acc = e->access == Access::State ? 1u : e->access == Access::Set ? 2u : 3u;
        bool ok = e->type == want_t && acc == x.access && ((x.unit == nullptr) == (e->unit == nullptr)) && (!x.unit || std::strcmp(x.unit, e->unit) == 0);
        if (x.min != kT38None) ok = ok && approx(expose_min(*e), x.min, 1e-9);
        if (x.max != kT38None) ok = ok && approx(expose_max(*e), x.max, 1e-9);
        if (x.step != kT38None) ok = ok && approx(expose_step(*e), x.step, 1e-9);
        else ok = ok && e->value_step == 0;
        if (x.min == kT38None && x.max == kT38None) ok = ok && e->value_min == 0 && e->value_max == 0;
        if (want_t == ExposeType::Enum) ok = ok && t38_words(*e, x.values);
        if (!ok) std::printf("  t39_exposes: %s %s: type %d access %u unit %s min %g max %g step %g\n", who, x.key, static_cast<int>(e->type), acc,
                             e->unit ? e->unit : "-", expose_min(*e), expose_max(*e), expose_step(*e));
        check(ok, what);
    }
    char what[200];
    std::snprintf(what, sizeof what, "t39_exposes: %s lists exactly z2m's %zu exposes (found %zu)", who, rows, static_cast<std::size_t>(d.exposes_count));
    check(rows > 0 && d.exposes_count == rows, what);
}

bool t39_label(const PreparedDefinition& d, const char* vendor, const char* model) {
    for (std::size_t i = 0; i < d.white_labels_count; ++i)
        if (std::strcmp(d.white_labels[i].vendor, vendor) == 0 && std::strcmp(d.white_labels[i].model, model) == 0) return true;
    return false;
}

// z2m's description of every expose of `tag` that has one (tests/test_parity_tuya_t39_exposes.inc, kT39Descs), word for word.
void t39_descriptions(const PreparedDefinition& d, const char* who, const char* tag) {
    std::size_t rows = 0;
    for (const T39Desc& x : kT39Descs) {
        if (std::strcmp(x.model, tag) != 0) continue;
        ++rows;
        const Expose* e = find_expose(d, x.key);
        char what[260];
        std::snprintf(what, sizeof what, "t39_descriptions: %s %s reads \"%s\" (z2m)", who, x.key, x.desc);
        check(e && e->description && std::strcmp(e->description, x.desc) == 0, what);
    }
    char what[160];
    std::snprintf(what, sizeof what, "t39_descriptions: %s has z2m descriptions to compare with", who);
    check(rows > 0, what);
}

// z2m's TS0601_switch configure sends the magic packet FIRST and binds afterwards (tuya.ts:7457-7463), so a refused bind cannot withhold it:
// every fingerprint, every genOnOff bind refused, the packet is read once and before the first bind (the sequence is r b ..., never b ... r).
std::vector<char> g_t39_ev;
bool t39_ev_bind(std::uint16_t, std::uint8_t, std::uint16_t) { g_t39_ev.push_back('b'); return false; }
bool t39_ev_read(std::uint16_t, std::uint8_t ep, std::uint16_t cl, const std::uint8_t*, std::uint8_t, std::uint16_t) {
    if (cl == 0x0000 && ep == 1) g_t39_ev.push_back('r');
    return true;
}
void t39_magic_first(const char* mid, const char* mfr) {
    const PreparedDefinition* d = resolve(mid, mfr);
    char what[260];
    std::snprintf(what, sizeof what, "t39_magic_first: %s / %s resolves", mid, mfr);
    check(d != nullptr, what);
    if (!d) return;
    RuntimeContext& ctx = test_ctx();
    const auto b = ctx.configure_bind; const auto r = ctx.configure_read;
    ctx.configure_bind = t39_ev_bind; ctx.configure_read = t39_ev_read;
    g_t39_ev.clear();
    run_configure(*d, ctx);
    ctx.configure_bind = b; ctx.configure_read = r;
    const std::string seq(g_t39_ev.begin(), g_t39_ev.end());
    std::snprintf(what, sizeof what, "t39_magic_first: %s / %s sends the magic packet once, before the first bind, though every bind is refused (z2m tuya.ts:7458; got \"%s\")", mid, mfr, seq.c_str());
    check(!seq.empty() && seq[0] == 'r' && std::count(seq.begin(), seq.end(), 'r') == 1 && std::count(seq.begin(), seq.end(), 'b') >= 1, what);
}

// The hub's configure of a device with this fingerprint: `magic` reads of the Tuya magic packet (z2m: tuyaBase / tuyaMagicPacket /
// configureMagicPacket = 1, none = 0) and exactly the binds in `want` (endpoint, cluster), in order, every bind accepted.
void t39_configure(const char* who, const char* mid, const char* mfr, int magic, std::initializer_list<std::pair<int, int>> want) {
    Rec r;
    bool resolved = false;
    t11_configure(mid, mfr, r, resolved);
    char what[260];
    std::snprintf(what, sizeof what, "t39_configure: %s (%s / %s) resolves", who, mid, mfr);
    check(resolved, what);
    std::snprintf(what, sizeof what, "t39_configure: %s (%s / %s) sends %d magic read(s)", who, mid, mfr, magic);
    check(t11_magic_reads(r) == magic, what);
    bool same = r.binds.size() == want.size();
    std::size_t i = 0;
    for (const auto& w : want) {
        if (same && (r.binds[i].ep != w.first || r.binds[i].cluster != w.second)) same = false;
        ++i;
    }
    std::snprintf(what, sizeof what, "t39_configure: %s (%s / %s) binds exactly z2m's %zu cluster(s)", who, mid, mfr, want.size());
    if (!same) {
        std::printf("  t39_configure: %s binds:", who);
        for (const Sent& b : r.binds) std::printf(" ep%u/0x%04X", b.ep, b.cluster);
        std::printf("\n");
    }
    check(same, what);
}

// A write: the frame the hub sends for key = value, byte for byte (Bool / enum / value datapoint).
void t39_bool_write(const PreparedDefinition& d, const char* who, const char* key, bool on, std::uint8_t dp) {
    char what[200];
    std::snprintf(what, sizeof what, "t39: %s write %s = %s -> DP%u bool %d (z2m dataRequest)", who, key, on ? "true" : "false", dp, on ? 1 : 0);
    bytes_are(encode(d, key, bval(on), test_ctx()), tuya_frame({dp, 0x01, 0x00, 0x01, static_cast<std::uint8_t>(on ? 1 : 0)}), what);
}
void t39_enum_write(const PreparedDefinition& d, const char* who, const char* key, const char* word, std::uint8_t dp, std::uint8_t raw) {
    char what[200];
    std::snprintf(what, sizeof what, "t39: %s write %s = %s -> DP%u enum %u", who, key, word, dp, raw);
    bytes_are(encode(d, key, str(word), test_ctx()), tuya_frame({dp, 0x04, 0x00, 0x01, raw}), what);
}
// A read-back of the key writes nothing at the hub's own datapoint writer (no row): used for the keys the old definition had.
bool t39_unknown_key(const PreparedDefinition& d, const char* key) { return !encode(d, key, bval(true), test_ctx()).ok; }

// ── TS0601_dimmer_1_gang_2 ──────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// tuyaBase({dp: true}) (tuya.ts:6853-6876). DP1 state (onOff), DP3 brightness and DP5 max_brightness scale0_254to0_1000 (Math.round: 100 -> 25,
// 127 -> 32, 215 -> 55, 250 -> 64), DP6 countdown raw, DP4 light_type / DP14 power_on_behavior plain-number lookups (a value or an enum
// datapoint, Q4: the hub writes the Enum row, z2m a value datapoint), DP21 backlight_mode enum. Exposes state, brightness, countdown, light_type,
// power_on_behavior, backlight_mode; binds nothing; the magic packet.
void t39_dimmer_1() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_whpb9yts");
    if (!d) { check(false, "t39_dimmer_1: _TZE200_whpb9yts resolves"); return; }
    const char* who = "TS0601_dimmer_1_gang_2";
    check(is(d, "TS0601_dimmer_1_gang_2") && d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t39_dimmer_1: _TZE200_whpb9yts is Tuya / TS0601_dimmer_1_gang_2 (tuya.ts:6853-6855)");
    check(d->white_labels_count == 0 && !d->tuya_legacy_datapoints, "t39_dimmer_1: z2m lists no white label and uses the modern datapoint handler (tuyaBase({dp: true}))");
    t38_bool(*d, who, 1, 0x01, {1}, "state", true);
    t38_bool(*d, who, 1, 0x01, {0}, "state", false);
    for (const auto& [raw, want] : std::initializer_list<std::pair<std::uint32_t, double>>{{0, 0}, {2, 1}, {100, 25}, {127, 32}, {215, 55}, {250, 64}, {500, 127}, {1000, 254}}) {
        t38_one(*d, who, 3, 0x02, t37_num(raw), "brightness", want);
        t38_one(*d, who, 5, 0x02, t37_num(raw), "max_brightness", want);
    }
    t38_one(*d, who, 6, 0x02, t37_num(60), "countdown", 60);
    t38_one(*d, who, 6, 0x02, t37_num(43200), "countdown", 43200);
    for (const auto& [raw, word] : std::initializer_list<std::pair<std::uint8_t, const char*>>{{0, "led"}, {1, "incandescent"}, {2, "halogen"}}) {
        t38_word(*d, who, 4, 0x04, {raw}, "light_type", word);                  // enum datapoint
        t38_word(*d, who, 4, 0x02, t37_num(raw), "light_type", word);           // value datapoint (the plain-number lookup)
    }
    for (const auto& [raw, word] : std::initializer_list<std::pair<std::uint8_t, const char*>>{{0, "off"}, {1, "on"}, {2, "previous"}}) {
        t38_word(*d, who, 14, 0x04, {raw}, "power_on_behavior", word);
        t38_word(*d, who, 14, 0x02, t37_num(raw), "power_on_behavior", word);
    }
    for (const auto& [raw, word] : std::initializer_list<std::pair<std::uint8_t, const char*>>{{0, "off"}, {1, "normal"}, {2, "inverted"}})
        t38_word(*d, who, 21, 0x04, {raw}, "backlight_mode", word);
    // The illuminance sensor it was: DP2 / DP14 no longer mean illuminance / battery.
    const DispatchResult old = tuya_report(*d, 2, 0x02, t37_num(215), test_ctx());
    check(!has(old, "illuminance") && !has(old, "battery"), "t39_dimmer_1: DP2 is no illuminance any more");   // an unmapped datapoint is listed as dp_2, the house fallback
    // writes: z2m dataRequest (oracle task-39-z2m-vectors.txt)
    t39_bool_write(*d, who, "state", true, 1);
    t39_bool_write(*d, who, "state", false, 1);
    for (const auto& [v, raw] : std::initializer_list<std::pair<int, std::uint32_t>>{{0, 0}, {1, 4}, {100, 394}, {127, 500}, {254, 1000}}) {
        char what[200];
        std::snprintf(what, sizeof what, "t39: %s write brightness = %d -> DP3 value %u", who, v, static_cast<unsigned>(raw));
        bytes_are(encode(*d, "brightness", real(static_cast<float>(v)), test_ctx()),
                  tuya_frame({3, 0x02, 0x00, 0x04, static_cast<std::uint8_t>(raw >> 24), static_cast<std::uint8_t>(raw >> 16), static_cast<std::uint8_t>(raw >> 8),
                              static_cast<std::uint8_t>(raw)}), what);
    }
    t38_write(*d, who, "max_brightness", 127, 5, 500);
    t38_write(*d, who, "max_brightness", 254, 5, 1000);
    t38_write(*d, who, "countdown", 60, 6, 60);
    t38_write(*d, who, "countdown", 43200, 6, 43200);
    // Q4: z2m writes light_type / power_on_behavior as a value datapoint; the hub keeps the Enum row (decode takes both).
    t39_enum_write(*d, who, "light_type", "incandescent", 4, 1);
    t39_enum_write(*d, who, "power_on_behavior", "previous", 14, 2);
    t39_enum_write(*d, who, "backlight_mode", "inverted", 21, 2);
    check(t39_unknown_key(*d, "illuminance") && t39_unknown_key(*d, "battery"), "t39_dimmer_1: no writer for the sensor's old keys");
    t39_exposes_of(*d, who, "TS0601_dimmer_1_gang_2/_TZE200_whpb9yts");
    t39_descriptions(*d, who, "TS0601_dimmer_1_gang_2/_TZE200_whpb9yts");
    t39_configure(who, "TS0601", "_TZE200_whpb9yts", 1, {});   // tuyaBase({dp: true}): the magic packet, no bind
    check(d->power_source_when_unknown == 0 && d->power_source_override == 0, "t39_dimmer_1: z2m's configure sets no power source");
    check(named("TS0601_illum") == nullptr, "t39_dimmer_1: no definition is called TS0601_illum any more");
}

// ── TS0601_dimmer_2 `_TZE200_e3oitdyu` ──────────────────────────────────────────────────────────────────────────────────────────────────────
// The definition of `_TZE200_fjjbhx9d` (tuya.ts:6901-6969; Moes MS-105B is its white label): two dpLight channels (DP1 / 2 / 3 / 5 and DP7 / 8 /
// 9 / 11 state, brightness, min, max, brightness scaled 0..1000 -> 0..254), a countdown per channel (DP6 / DP12), power_on_behavior DP14 and
// backlight_mode DP21 as enums; tuyaMagicPacket, no bind.
void t39_dimmer_2() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_e3oitdyu");
    const PreparedDefinition* sib = resolve("TS0601", "_TZE200_fjjbhx9d");
    if (!d || !sib) { check(false, "t39_dimmer_2: resolves"); return; }
    const char* who = "TS0601_dimmer_2 (_TZE200_e3oitdyu)";
    check(is(d, "TS0601_dimmer_2") && d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t39_dimmer_2: _TZE200_e3oitdyu is Tuya / TS0601_dimmer_2");
    check(d == sib && is(resolve("TS0601", "_TZE200_gwkapsoq"), "TS0601_dimmer_2") && is(resolve("TS0601", "_TZE204_zenj4lxv"), "TS0601_dimmer_2"),
          "t39_dimmer_2: `_TZE200_e3oitdyu` is the definition of `_TZE200_fjjbhx9d`; all four fingerprints of z2m's TS0601_dimmer_2 are that model (tuya.ts:6903)");
    check(t39_label(*d, "Moes", "MS-105B") && t39_label(*d, "Moes", "ZS-EUD_2gang") && t39_label(*d, "Moes", "ZS-SR-EUD-2"), "t39_dimmer_2: white labels MS-105B, ZS-EUD_2gang, ZS-SR-EUD-2 (tuya.ts:6906-6908)");
    t38_bool(*d, who, 1, 0x01, {1}, "state_l1", true);
    t38_bool(*d, who, 7, 0x01, {0}, "state_l2", false);
    for (const auto& [raw, want] : std::initializer_list<std::pair<std::uint32_t, double>>{{0, 0}, {100, 25}, {127, 32}, {250, 64}, {500, 127}, {1000, 254}}) {
        t38_one(*d, who, 2, 0x02, t37_num(raw), "brightness_l1", want);     // the datapoint the old definition decoded as nothing
        t38_one(*d, who, 8, 0x02, t37_num(raw), "brightness_l2", want);
    }
    t38_one(*d, who, 3, 0x02, t37_num(1000), "min_brightness_l1", 254);
    t38_one(*d, who, 5, 0x02, t37_num(500), "max_brightness_l1", 127);
    t38_one(*d, who, 9, 0x02, t37_num(1000), "min_brightness_l2", 254);
    t38_one(*d, who, 11, 0x02, t37_num(500), "max_brightness_l2", 127);
    t38_one(*d, who, 6, 0x02, t37_num(60), "countdown_l1", 60);
    t38_one(*d, who, 12, 0x02, t37_num(60), "countdown_l2", 60);
    t38_word(*d, who, 14, 0x04, {2}, "power_on_behavior", "previous");
    t38_word(*d, who, 21, 0x04, {2}, "backlight_mode", "inverted");
    t39_bool_write(*d, who, "state_l1", true, 1);
    t39_bool_write(*d, who, "state_l2", false, 7);
    for (const auto& [v, raw] : std::initializer_list<std::pair<int, std::uint32_t>>{{0, 0}, {1, 4}, {100, 394}, {127, 500}, {254, 1000}}) {
        char what[200];
        std::snprintf(what, sizeof what, "t39: %s write brightness_l1 = %d -> DP2 value %u", who, v, static_cast<unsigned>(raw));
        bytes_are(encode(*d, "brightness_l1", real(static_cast<float>(v)), test_ctx()),
                  tuya_frame({2, 0x02, 0x00, 0x04, static_cast<std::uint8_t>(raw >> 24), static_cast<std::uint8_t>(raw >> 16), static_cast<std::uint8_t>(raw >> 8),
                              static_cast<std::uint8_t>(raw)}), what);
    }
    t38_write(*d, who, "brightness_l2", 127, 8, 500);
    t38_write(*d, who, "min_brightness_l1", 127, 3, 500);
    t38_write(*d, who, "max_brightness_l2", 254, 11, 1000);
    t38_write(*d, who, "countdown_l1", 60, 6, 60);
    t38_write(*d, who, "countdown_l2", 43200, 12, 43200);
    t39_enum_write(*d, who, "power_on_behavior", "previous", 14, 2);
    t39_enum_write(*d, who, "backlight_mode", "inverted", 21, 2);
    t39_exposes_of(*d, who, "TS0601_dimmer_2/_TZE200_e3oitdyu");
    t39_configure(who, "TS0601", "_TZE200_e3oitdyu", 1, {});   // tuyaMagicPacket() (tuya.ts:6914), no bind
    check(named("TS0601_e3oitdyu") == nullptr, "t39_dimmer_2: no definition is called TS0601_e3oitdyu any more");
}

// ── TS0601_switch ───────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// tuya.ts:7439-7468: legacy fz tuya_switch (legacy.ts:3664-3682: DP1..4 -> state_l1..state_l4, on = a non-zero value; any other datapoint is
// ignored), tz tuya_switch_state (:5104: state_lN -> DP N, a bool); exposes state_l1..4 (StateSet); configure = the magic packet + genOnOff binds
// on endpoint 1, and on 2 / 3 / 4 when the device has them.
void t39_switch() {
    const char* who = "TS0601_switch";
    const PreparedDefinition* ref = resolve("TS0601", "_TZE200_js3mgbjb");
    if (!ref) { check(false, "t39_switch: _TZE200_js3mgbjb resolves"); return; }
    check(is(ref, "TS0601_switch") && ref->vendor && std::strcmp(ref->vendor, "Tuya") == 0, "t39_switch: _TZE200_js3mgbjb is Tuya / TS0601_switch");
    for (const char* mfr : {"_TZE200_oisqyl4o", "_TZ3000_uim07oem", "_TZE200_js3mgbjb", "_TZE200_7deq70b8", "_TZE204_ptaqh9tk"}) {
        char w[160], what[260];
        std::snprintf(w, sizeof w, "TS0601_switch (%s)", mfr);
        const PreparedDefinition* d = resolve("TS0601", mfr);
        std::snprintf(what, sizeof what, "t39_switch: %s is the one TS0601_switch definition (tuya.ts:7441-7442)", mfr);
        check(d == ref, what);
        if (d != ref) continue;
        for (std::uint8_t n = 1; n <= 4; ++n) {
            char key[16];
            std::snprintf(key, sizeof key, "state_l%u", n);
            t38_bool(*d, w, n, 0x01, {1}, key, true);
            t38_bool(*d, w, n, 0x01, {0}, key, false);
            t39_bool_write(*d, w, key, true, n);
            t39_bool_write(*d, w, key, false, n);
        }
        // z2m: a datapoint above 4 is ignored (`endpoint in model.endpoint(...)`); the old light sensor's DP4 battery / DP5 tamper are state_l4 / no key
        const DispatchResult dp5 = tuya_report(*d, 5, 0x01, {1}, test_ctx());
        std::snprintf(what, sizeof what, "t39_switch: %s DP5 is no gang and no tamper (z2m: null)", mfr);
        check(!has(dp5, "tamper") && !has(dp5, "state_l1") && !has(dp5, "state_l2") && !has(dp5, "state_l3") && !has(dp5, "state_l4"), what);
        t39_configure(w, "TS0601", mfr, 1, {{1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}});
        std::snprintf(what, sizeof what, "t39_switch: %s binds genOnOff on endpoint 1, endpoints 2..4 are optional (z2m: only when the device has them)", mfr);
        check(binds(*d, 1, 0x0006) && d->bindings_optional_count == 3 && d->bindings[0].endpoint == 1, what);
        std::snprintf(what, sizeof what, "t39_switch: %s sets no power source (z2m's configure sets none)", mfr);
        check(d->power_source_when_unknown == 0 && d->power_source_override == 0, what);
        std::snprintf(what, sizeof what, "t39_switch: %s legacy datapoint handler, 4 white labels (tuya.ts:7451-7456)", mfr);
        check(d->tuya_legacy_datapoints && t39_label(*d, "Norklmes", "MKS-CM-W5") && t39_label(*d, "Somgoms", "ZSQB-SMB-ZB") && t39_label(*d, "Moes", "WS-EUB1-ZG") &&
              t39_label(*d, "AVATTO", "ZGB-WS-EU"), what);
    }
    // the zigbeeModel ids z2m lists next to the fingerprints
    check(resolve("qnazj70", "_TZE200_anything") == ref && resolve("kjintbl", "_TZE200_anything") == ref, "t39_switch: qnazj70 / kjintbl are TS0601_switch (tuya.ts:7440)");
    t39_exposes_of(*ref, who, "TS0601_switch/_TZE200_7deq70b8");
    for (const char* mfr : {"_TZE200_oisqyl4o", "_TZ3000_uim07oem", "_TZE200_js3mgbjb", "_TZE200_7deq70b8", "_TZE204_ptaqh9tk"}) t39_magic_first("TS0601", mfr);
    t39_magic_first("qnazj70", "_TZE200_anything");
    t39_magic_first("kjintbl", "_TZE200_anything");
    // The 3-gang definition and its stray model id: z2m's ZG-302Z3 is TS0013's (tuya.ts:14872).
    const PreparedDefinition* stray = resolve("ZG-302Z3", "_TZE200_7deq70b8");
    check(is(stray, "TS0013") && stray == resolve("ZG-302Z3", "HOBEIAN"), "t39_switch: ZG-302Z3 from `_TZE200_7deq70b8` is TS0013, as from any other manufacturer (tuya.ts:14872)");
    for (const char* m : {"TS0601_light_sensor", "TS0601__TZ3000_uim07oem", "TS0601_switch_3gang", "TS0601_switch_4g"}) {
        char what[160];
        std::snprintf(what, sizeof what, "t39_switch: no definition is called %s any more", m);
        check(named(m) == nullptr, what);
    }
}

// ── TS0601_din `_TZE200_fsb6zw01` ───────────────────────────────────────────────────────────────────────────────────────────────────────────
// tuya.ts:14650-14661, legacy fz tuya_dinrail_switch (legacy.ts:3684-3710): DP1 state, DP17 energy / 100, DP18 current / 1000, DP19 power / 10, DP20
// voltage / 10 (any other datapoint ignored); tz tuya_switch_state DP1 bool; exposes state (StateSet), voltage, power, current, energy;
// configure binds genOnOff on endpoint 1 only (no magic packet).
void t39_din() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE200_fsb6zw01");
    const PreparedDefinition* sib = resolve("TS0601", "_TZE200_byzdayie");
    if (!d || !sib) { check(false, "t39_din: resolves"); return; }
    const char* who = "TS0601_din (_TZE200_fsb6zw01)";
    check(is(d, "TS0601_din") && d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t39_din: _TZE200_fsb6zw01 is Tuya / TS0601_din");
    check(d == sib && d == resolve("TS0601", "_TZE200_ewxhg6o9"), "t39_din: the three fingerprints of z2m's TS0601_din are one definition (tuya.ts:14650)");
    t38_bool(*d, who, 1, 0x01, {1}, "state", true);
    t38_bool(*d, who, 1, 0x01, {0}, "state", false);
    t38_one(*d, who, 17, 0x02, t37_num(12345), "energy", 123.45);       // oracle: {"energy":123.45}
    t38_one(*d, who, 18, 0x02, t37_num(12345), "current", 12.345);
    t38_one(*d, who, 19, 0x02, t37_num(2312), "power", 231.2);
    t38_one(*d, who, 20, 0x02, t37_num(2312), "voltage", 231.2);
    t38_one(*d, who, 20, 0x02, t37_num(2301), "voltage", 230.1);
    t38_one(*d, who, 19, 0x02, t37_num(100), "power", 10);
    // the 4-gang switch it was: DP2..DP4 are no gangs, no state_lN is published
    for (std::uint8_t n = 2; n <= 4; ++n) {
        const DispatchResult r = tuya_report(*d, n, 0x01, {1}, test_ctx());
        char what[160];
        std::snprintf(what, sizeof what, "t39_din: DP%u is no gang any more (z2m ignores it)", n);
        check(!has(r, "state_l2") && !has(r, "state_l3") && !has(r, "state_l4"), what);
    }
    t39_bool_write(*d, who, "state", true, 1);
    t39_bool_write(*d, who, "state", false, 1);
    t39_exposes_of(*d, who, "TS0601_din/_TZE200_fsb6zw01");
    t39_descriptions(*d, who, "TS0601_din/_TZE200_fsb6zw01");
    check(t39_unknown_key(*d, "state_l3"), "t39_din: no writer for state_l3 any more");
    t39_configure(who, "TS0601", "_TZE200_fsb6zw01", 0, {{1, 0x0006}});   // a legacy definition: no tuyaBase, only the genOnOff bind
    check(!t11_has_stub(*d) && !t11_has_step(*d) && d->tuya_legacy_datapoints, "t39_din: legacy handler, no magic packet");
}

// ── 1-ZB-WSD ────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// tuya.ts:26601-26707, tuyaBase({dp: true}); TS0001 / `_TZE21C_dohbhb5k` and `_TZE21C_i2ij4rb3` (Scimagic). The datapoint table is the same for
// both; the expose list is a function of the manufacturer (humidity, humidity_calibration, humidity_range, humidity_target and the words dehumidify /
// wet only on `_TZE21C_i2ij4rb3`), so the two manufacturers are two definitions with one model.
void t39_wsd_one(const PreparedDefinition& d, const char* who) {
    t38_bool(d, who, 2, 0x01, {1}, "state", true);
    t38_bool(d, who, 2, 0x01, {0}, "state", false);
    t38_one(d, who, 27, 0x02, t37_num(215), "temperature", 21.5);                 // divideBy10
    t38_one(d, who, 27, 0x02, t37_num(0xFFFFFFFBu), "temperature", -0.5);
    t38_one(d, who, 30, 0x02, t37_num(1), "temperature_calibration", 0.5);         // divideBy2
    t38_one(d, who, 30, 0x02, t37_num(0xFFFFFFFBu), "temperature_calibration", -2.5);
    t38_one(d, who, 29, 0x02, t37_num(25), "temperature_range", 2.5);              // divideBy10
    t38_bool(d, who, 9, 0x01, {1}, "auto_work", true);
    t38_bool(d, who, 9, 0x01, {0}, "auto_work", false);
    t38_one(d, who, 22, 0x02, t37_num(235), "temperature_target", 23.5);           // divideBy10
    t38_one(d, who, 22, 0x02, t37_num(0xFFFFFFFBu), "temperature_target", -0.5);
    for (const auto& [raw, word] : std::initializer_list<std::pair<std::uint8_t, const char*>>{{0, "heating"}, {1, "dehumidify"}, {2, "cooling"}, {3, "wet"}}) {
        t38_word(d, who, 8, 0x04, {raw}, "mode", word);                            // plain-number lookup: an enum datapoint ...
        t38_word(d, who, 8, 0x02, t37_num(raw), "mode", word);                     // ... or a value datapoint
    }
    t38_bool(d, who, 56, 0x01, {1}, "delay", true);
    t38_bool(d, who, 56, 0x01, {0}, "delay", false);
    t38_one(d, who, 55, 0x02, t37_num(5), "delay_time", 5);
    // z2m decodes the humidity rows for both manufacturers (raw); only the expose list differs
    t38_one(d, who, 46, 0x02, t37_num(55), "humidity", 55);
    t38_one(d, who, 47, 0x02, t37_num(0xFFFFFFFFu), "humidity_calibration", -1);
    t38_one(d, who, 41, 0x02, t37_num(50), "humidity_target", 50);
    t38_one(d, who, 42, 0x02, t37_num(5), "humidity_range", 5);
    // writes (task-39-z2m-vectors.txt)
    t39_bool_write(d, who, "state", true, 2);
    t39_bool_write(d, who, "state", false, 2);
    t39_bool_write(d, who, "auto_work", true, 9);
    t39_bool_write(d, who, "delay", false, 56);
    t38_write(d, who, "temperature_calibration", -10, 30, 0xFFFFFFECu);
    t38_write(d, who, "temperature_calibration", -0.5, 30, 0xFFFFFFFFu);
    t38_write(d, who, "temperature_calibration", 2.5, 30, 5);
    t38_write(d, who, "temperature_calibration", 10, 30, 20);
    t38_write(d, who, "temperature_range", 1, 29, 10);
    t38_write(d, who, "temperature_range", 2.5, 29, 25);
    t38_write(d, who, "temperature_range", 10, 29, 100);
    t38_write(d, who, "temperature_target", -100, 22, 0xFFFFFC18u);
    t38_write(d, who, "temperature_target", -0.5, 22, 0xFFFFFFFBu);
    t38_write(d, who, "temperature_target", 23.5, 22, 235);
    t38_write(d, who, "temperature_target", 100, 22, 1000);
    t38_write(d, who, "delay_time", 5, 55, 5);
    t38_write(d, who, "humidity_target", 50, 41, 50);
    t38_write(d, who, "humidity_range", 5, 42, 5);
    t38_write(d, who, "humidity_calibration", -1, 47, 0xFFFFFFFFu);
    // mode: z2m writes a value datapoint (dataRequest dp8 value 0,0,0,1); the Enum row stays the writer (Q4)
    t39_enum_write(d, who, "mode", "dehumidify", 8, 1);
    t39_enum_write(d, who, "mode", "cooling", 8, 2);
    check(d.bindings_count == 0 && d.power_source_when_unknown == 0 && d.power_source_override == 0 && !d.tuya_legacy_datapoints,
          "t39_wsd: binds nothing, sets no power source (tuyaBase({dp: true})), modern datapoint handler");
}

void t39_wsd() {
    const PreparedDefinition* a = resolve("TS0001", "_TZE21C_dohbhb5k");
    const PreparedDefinition* b = resolve("TS0001", "_TZE21C_i2ij4rb3");
    if (!a || !b) { check(false, "t39_wsd: resolves"); return; }
    check(is(a, "1-ZB-WSD") && a->vendor && std::strcmp(a->vendor, "Scimagic") == 0, "t39_wsd: _TZE21C_dohbhb5k is Scimagic / 1-ZB-WSD (tuya.ts:26603-26604)");
    check(is(b, "1-ZB-WSD") && b->vendor && std::strcmp(b->vendor, "Scimagic") == 0, "t39_wsd: _TZE21C_i2ij4rb3 is Scimagic / 1-ZB-WSD (the plain TS0001 switch before)");
    check(a != b, "t39_wsd: the expose list depends on the manufacturer: two definitions");
    t39_wsd_one(*a, "1-ZB-WSD (_TZE21C_dohbhb5k)");
    t39_wsd_one(*b, "1-ZB-WSD (_TZE21C_i2ij4rb3)");
    t39_exposes_of(*a, "1-ZB-WSD (_TZE21C_dohbhb5k)", "1-ZB-WSD/_TZE21C_dohbhb5k");
    t39_exposes_of(*b, "1-ZB-WSD (_TZE21C_i2ij4rb3)", "1-ZB-WSD/_TZE21C_i2ij4rb3");
    t39_descriptions(*a, "1-ZB-WSD (_TZE21C_dohbhb5k)", "1-ZB-WSD/_TZE21C_dohbhb5k");
    t39_descriptions(*b, "1-ZB-WSD (_TZE21C_i2ij4rb3)", "1-ZB-WSD/_TZE21C_i2ij4rb3");
    check(!find_expose(*a, "humidity") && find_expose(*b, "humidity"), "t39_wsd: humidity is listed only on _TZE21C_i2ij4rb3 (tuya.ts:26611)");
    t39_configure("1-ZB-WSD", "TS0001", "_TZE21C_dohbhb5k", 1, {});
    t39_configure("1-ZB-WSD", "TS0001", "_TZE21C_i2ij4rb3", 1, {});
    // the plain TS0001 switch keeps every other manufacturer, with its mains power source (Task 34)
    const PreparedDefinition* plain = resolve("TS0001", "_TZ3000_zzzzzzzz");
    check(is(plain, "TS0001") && plain->power_source_when_unknown == 0x01 && plain != a && plain != b, "t39_wsd: another TS0001 manufacturer is still the plain switch");
    check(named("TYONOFFTS") == nullptr, "t39_wsd: no definition is called TYONOFFTS any more");
}

void t39_switch_repoints() {
    t39_dimmer_1();
    t39_dimmer_2();
    t39_switch();
    t39_din();
    t39_wsd();
}


// ── Task 40: scene switches and remotes ──────────────────────────────────────────────────────────────────────────────────────────────────────
// TS0026 (tuya.ts:15071; fzLocal.scenes_recall_scene_65029 :1903, fzLocal.scene_recall :1891), F00XN00-04-1 (:22429; combineActions of
// commandsOnOff + commandsLevelCtrl, m.battery), TYSCENECUBE (:26708; convLocal.sceneCubeAction :493, dpBattery 0x0a), TLSR82xx_2btn_remote
// (:28956; fzLocal.TLSR82xxAction :1863) and the ZS06 IR blaster (:17537, lib/zosung.ts). Expected values: scripts/t40_z2m_vectors.js (z2m's own
// converters, task-40-z2m-vectors.txt); the exposes are z2m's (tests/test_parity_tuya_t40_exposes.inc, the same script). Every fingerprint is
// resolved, never named.
#include "test_parity_tuya_t40_exposes.inc"

// The definition lists exactly z2m's exposes for `model` (key, type, access, unit, bounds, words), except the keys in `deferred` (which z2m lists
// and the hub does not yet), with z2m's description and category.
void t40_exposes_of(const PreparedDefinition& d, const char* who, const char* model, std::initializer_list<const char*> deferred = {}) {
    std::size_t rows = 0;
    for (const T38Expose& x : kT40Exposes) {
        if (std::strcmp(x.model, model) != 0) continue;
        bool skip = false;
        for (const char* k : deferred) skip = skip || std::strcmp(k, x.key) == 0;
        char what[260];
        if (skip) {
            std::snprintf(what, sizeof what, "t40_exposes: %s does not list %s yet (deferred: the Zosung timings codec)", who, x.key);
            check(find_expose(d, x.key) == nullptr, what);
            continue;
        }
        ++rows;
        std::snprintf(what, sizeof what, "t40_exposes: %s lists %s (%s, access %u)", who, x.key, x.type, x.access);
        const Expose* e = find_expose(d, x.key);
        if (!e) { check(false, what); continue; }
        const ExposeType want_t = std::strcmp(x.type, "numeric") == 0 ? ExposeType::Numeric : std::strcmp(x.type, "enum") == 0 ? ExposeType::Enum
                                : std::strcmp(x.type, "text") == 0 ? ExposeType::String : ExposeType::Binary;
        const unsigned acc = e->access == Access::State ? 1u : e->access == Access::Set ? 2u : 3u;
        bool ok = e->type == want_t && acc == x.access && ((x.unit == nullptr) == (e->unit == nullptr)) && (!x.unit || std::strcmp(x.unit, e->unit) == 0);
        if (x.min != kT38None) ok = ok && approx(expose_min(*e), x.min, 1e-9);
        if (x.max != kT38None) ok = ok && approx(expose_max(*e), x.max, 1e-9);
        if (x.step != kT38None) ok = ok && approx(expose_step(*e), x.step, 1e-9);
        else ok = ok && e->value_step == 0;
        if (x.min == kT38None && x.max == kT38None) ok = ok && e->value_min == 0 && e->value_max == 0;
        if (want_t == ExposeType::Enum) ok = ok && t38_words(*e, x.values);
        if (!ok) std::printf("  t40_exposes: %s %s: type %d access %u unit %s min %g max %g step %g\n", who, x.key, static_cast<int>(e->type), acc,
                             e->unit ? e->unit : "-", expose_min(*e), expose_max(*e), expose_step(*e));
        check(ok, what);
        // z2m's description and category of the same row.
        for (const T40Desc& t : kT40Descs) {
            if (std::strcmp(t.model, model) != 0 || std::strcmp(t.key, x.key) != 0) continue;
            std::snprintf(what, sizeof what, "t40_exposes: %s %s reads \"%s\" (z2m)", who, x.key, t.desc);
            check(e->description && std::strcmp(e->description, t.desc) == 0, what);
        }
        bool diagnostic = false;
        for (const T40Cat& t : kT40Cats)
            diagnostic = diagnostic || (std::strcmp(t.model, model) == 0 && std::strcmp(t.key, x.key) == 0 && std::strcmp(t.cat, "diagnostic") == 0);
        std::snprintf(what, sizeof what, "t40_exposes: %s %s is %s (z2m)", who, x.key, diagnostic ? "diagnostic" : "not diagnostic");
        check((e->category == ExposeCategory::Diagnostic) == diagnostic, what);
    }
    char what[200];
    std::snprintf(what, sizeof what, "t40_exposes: %s lists exactly z2m's %zu exposes (found %zu)", who, rows, static_cast<std::size_t>(d.exposes_count));
    check(rows > 0 && d.exposes_count == rows, what);
}

// A cluster-specific command (or any frame) from the device on `cluster` and endpoint `ep`; `group` != 0 = it was sent to that group.
DispatchResult t40_send(const PreparedDefinition& d, std::uint16_t cluster, std::uint8_t ep, const Bytes& frame, RuntimeContext& ctx, std::uint16_t group = 0) {
    InboundApsFrame raw{};
    raw.cluster_id = cluster; raw.src_endpoint = ep; raw.dst_endpoint = 1; raw.linkquality = 200; raw.group_id = group;
    raw.data = std::span<const std::uint8_t>(frame.data(), frame.size());
    DecodedMessage msg{};
    if (!decode_frame(raw, {}, msg)) { check(false, "t40: a frame decodes"); return {}; }
    return dispatch_from_zigbee(msg, {}, d, raw, ctx);
}
bool t40_action(const DispatchResult& r, const char* want) { return s_is(r, "action", want); }
bool t40_u_is(const DispatchResult& r, const char* key, std::uint64_t want) {
    const Value* v = r.merged.find(key);
    return v && ((v->type == ValueType::Uint && v->u == want) || (v->type == ValueType::Int && v->i >= 0 && static_cast<std::uint64_t>(v->i) == want));
}

// ── TS0026: 6 button scene wall switch ───────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m: fromZigbee [scenes_recall_scene_65029, scene_recall], exposes [action scene_1..6], no configure, no bind, no toZigbee.
//   65029 raw: `scene_<last byte of the frame>`, no transaction filter (tuya.ts:1903-1909).
//   genScenes commandRecall: `scene_<sceneid>` (any id), `action_group` when sent to a group, transaction filter (tuya.ts:1891-1901).
void t40_ts0026() {
    const PreparedDefinition* d = resolve("TS0026", "_TZ3000_anything");
    if (!d || !is(d, "TS0026")) { check(false, "t40_ts0026: TS0026 resolves"); return; }
    const char* who = "TS0026";
    check(d == resolve("TS0026", nullptr) && d->vendor && std::strcmp(d->vendor, "Tuya") == 0, "t40_ts0026: the zigbeeModel alone reaches it; vendor Tuya (tuya.ts:15072-15074)");
    t40_exposes_of(*d, who, "TS0026");
    Rec r;
    bool resolved = false;
    t11_configure("TS0026", "_TZ3000_anything", r, resolved);
    check(resolved && r.binds.empty() && r.reads.empty() && d->bindings_count == 0 && d->reports_count == 0,
          "t40_ts0026: z2m has no configure, no bind (a non-DP scene switch has no 0xEF00 cluster)");
    check(!d->publish_duplicate_transaction && d->to_zigbee_count == 0, "t40_ts0026: z2m has no publishDuplicateTransaction and no toZigbee");

    RuntimeStore<1> st{};
    g_t19_now = 90000;
    // cluster 65029 (0xFE05), cluster-specific frames: the LAST byte is the scene (vectors: [01 10 00 03] -> scene_3, [11 11 00 06] -> scene_6, ...).
    struct Raw { Bytes f; const char* want; };
    for (const Raw& c : {Raw{{0x01, 0x10, 0x00, 0x03}, "scene_3"}, Raw{{0x11, 0x11, 0x00, 0x06}, "scene_6"}, Raw{{0x01, 0x12, 0x00, 0x01}, "scene_1"},
                         Raw{{0x01, 0x00, 0x00, 0x00}, "scene_0"}}) {
        char what[160];
        std::snprintf(what, sizeof what, "t40_ts0026: raw 65029 frame ending 0x%02X -> %s (z2m scenes_recall_scene_65029)", c.f.back(), c.want);
        check(t40_action(t40_send(*d, 0xFE05, 1, c.f, t19_ctx(st)), c.want), what);
    }
    // No transaction filter on a raw frame: the same frame (the same TSN) twice is two actions (z2m fzLocal.scenes_recall_scene_65029 never calls it).
    {
        const Bytes f = {0x01, 0x10, 0x00, 0x03};
        const DispatchResult a = t40_send(*d, 0xFE05, 1, f, t19_ctx(st)), b = t40_send(*d, 0xFE05, 1, f, t19_ctx(st));
        check(t40_action(a, "scene_3") && t40_action(b, "scene_3"), "t40_ts0026: the same 65029 frame twice publishes twice (no TSN filter, as z2m)");
    }
    // A global frame on 65029 (an attribute report) is `scene_undefined` in z2m; the hub publishes nothing (as U86KCJ-ZP, W6-H2 M7).
    check(!has(t40_send(*d, 0xFE05, 1, {0x18, 0x11, 0x0A, 0x00, 0x00, 0x20, 0x03}, t19_ctx(st)), "action"), "t40_ts0026: a global frame on 65029 publishes no scene");

    // genScenes commandRecall (0x05): groupid u16, sceneid u8. TSN filter per device + endpoint, `action_group`, any scene id.
    auto recall = [&](std::uint8_t tsn, std::uint8_t scene, std::uint8_t ep = 1, std::uint16_t group = 0) {
        return t40_send(*d, 0x0005, ep, t19_cmd(tsn, 0x05, {static_cast<std::uint8_t>(group & 0xFF), static_cast<std::uint8_t>(group >> 8), scene}),
                        t19_ctx(st), group);
    };
    g_t19_now = 100000;
    check(t40_action(recall(20, 2), "scene_2") && !has(recall(20, 2), "action"), "t40_ts0026: recall scene 2 -> scene_2; the same TSN again publishes nothing (z2m hasAlreadyProcessedMessage)");
    check(t40_action(recall(21, 3), "scene_3"), "t40_ts0026: recall scene 3 (new TSN) -> scene_3");
    {
        const DispatchResult g = recall(22, 6, 1, 7);
        check(t40_action(g, "scene_6") && t40_u_is(g, "action_group", 7), "t40_ts0026: recall scene 6 sent to group 7 -> scene_6 + action_group 7 (z2m addActionGroup)");
    }
    check(t40_action(recall(23, 0), "scene_0") && t40_action(recall(24, 17), "scene_17"), "t40_ts0026: scene ids are not limited to 1..6: scene_0, scene_17");
    check(t40_action(recall(20, 2, 2), "scene_2"), "t40_ts0026: TSN 20 from endpoint 2 is new (the key is device + endpoint)");
    g_t19_now += 10001;
    check(t40_action(recall(20, 2), "scene_2"), "t40_ts0026: TSN 20 after 10 s is free again");
    check(!has(recall(30, 2), "recall_2") && !has(t40_send(*d, 0x0005, 1, t19_cmd(31, 0x05, {0x00, 0x00, 0x02}), t19_ctx(st)), "recall_2"),
          "t40_ts0026: the label is scene_<n>, not the generic recall_<n>");
    // The old definition decoded genOnOff 0xFD as single / double / hold (kFzTuyaOnOffAction): z2m has no such converter here.
    {
        const DispatchResult r1 = t40_send(*d, 0x0006, 1, t19_cmd(40, 0xFD, {0x00}), t19_ctx(st));
        check(!has(r1, "action"), "t40_ts0026: a genOnOff 0xFD frame publishes no single / double / hold (z2m has no converter for it)");
    }
    t19_ctx(st).store = nullptr;
}

// ── F00XN00-04-1: FORIA dimmer, 4 scenes ─────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m (tuya.ts:22429-22451): tuyaMagicPacket + m.battery({voltage: true}) + combineActions [actionEnumLookup commandTuyaAction scene_1..4 (data[1]),
// commandsOnOff, commandsLevelCtrl]; combineActions keeps the exposes and the fromZigbee only: no bind for the actions, the battery bind + reporting
// + read from m.battery. DEFERRED (Q3, PROGRESS.md "Synthesis": hardware capture first): the scene_1..4 decode from commandTuyaAction and its four
// action values; the other six action values are published.
void t40_f00xn00() {
    const PreparedDefinition* d = resolve("TS1002", "_TZ3000_etufnltx");
    if (!d) { check(false, "t40_f00xn00: _TZ3000_etufnltx resolves"); return; }
    const char* who = "F00XN00-04-1";
    check(is(d, "F00XN00-04-1") && d->vendor && std::strcmp(d->vendor, "FORIA") == 0, "t40_f00xn00: TS1002 / _TZ3000_etufnltx is FORIA / F00XN00-04-1 (tuya.ts:22431-22432)");
    // z2m's action list minus the four scene words (deferred); battery / voltage as z2m.
    const Expose* a = find_expose(*d, "action");
    check(a && a->type == ExposeType::Enum && a->access == Access::State && a->enum_count == 6 && t38_words(*a, "on,off,toggle,brightness_move_up,brightness_move_down,brightness_stop"),
          "t40_f00xn00: action lists on, off, toggle, brightness_move_up / down / stop (z2m's list without the deferred scene_1..4)");
    for (const T38Expose& x : kT40Exposes) {
        if (std::strcmp(x.model, "F00XN00-04-1") != 0 || std::strcmp(x.key, "action") == 0) continue;
        const Expose* e = find_expose(*d, x.key);
        char what[200];
        std::snprintf(what, sizeof what, "t40_f00xn00: %s is %s %s%s%s, access %u, diagnostic (z2m m.battery)", x.key, x.type, x.unit ? "in " : "", x.unit ? x.unit : "", "", x.access);
        check(e && e->type == ExposeType::Numeric && e->access == Access::State && e->unit && std::strcmp(e->unit, x.unit) == 0 && e->category == ExposeCategory::Diagnostic, what);
    }
    {
        const Expose* b = find_expose(*d, "battery");
        check(b && b->value_min == 0 && b->value_max == 100 && b->description && std::strcmp(b->description, "Remaining battery in %") == 0, "t40_f00xn00: battery 0..100, z2m's description");
        const Expose* v = find_expose(*d, "voltage");
        check(v && v->description && std::strcmp(v->description, "Reported battery voltage in millivolts") == 0, "t40_f00xn00: voltage, z2m's description");
        check(a && a->description && std::strcmp(a->description, "Triggered action (e.g. a button click)") == 0 && a->category == ExposeCategory::Diagnostic &&
                  !find_expose(*d, "state"), "t40_f00xn00: z2m's action description and category; no `state` expose (a scene remote has none)");
    }
    // configure: the magic packet once, then exactly m.battery's bind (genPowerCfg on 1), its reporting and its read; no 0xEF00 / genOnOff bind.
    Rec r;
    bool resolved = false;
    t11_configure("TS1002", "_TZ3000_etufnltx", r, resolved);
    check(resolved && t11_magic_reads(r) == 1, "t40_f00xn00: configure sends the magic packet once (tuyaMagicPacket)");
    check(r.binds.size() == 1 && r.binds[0].ep == 1 && r.binds[0].cluster == 0x0001, "t40_f00xn00: binds genPowerCfg on endpoint 1 and nothing else (z2m: combineActions binds nothing)");
    check(d->reports_count == 1 && d->reports[0].cluster_id == 0x0001 && d->reports[0].attr_id == 0x0021 && d->reports[0].min_interval == 3600 &&
              d->reports[0].max_interval == 65000 && d->reports[0].reportable_change == 10, "t40_f00xn00: batteryPercentageRemaining reporting {1 h, MAX, 10} (m.battery)");
    t39_magic_first("TS1002", "_TZ3000_etufnltx");   // z2m's tuyaMagicPacket is the first configure: a refused battery bind cannot withhold it
    check(d->power_source_when_unknown == 0x03, "t40_f00xn00: a device with no power source gets Battery (m.battery -> configureSetPowerSourceWhenUnknown)");
    check(!d->publish_duplicate_transaction, "t40_f00xn00: no publishDuplicateTransaction: the command converters filter a re-sent TSN");

    RuntimeStore<1> st{};
    g_t19_now = 70000;
    auto go = [&](std::uint16_t cluster, std::uint8_t tsn, std::uint8_t cmd, std::initializer_list<std::uint8_t> p, std::uint16_t group = 0) {
        return t40_send(*d, cluster, 1, t19_cmd(tsn, cmd, p), t19_ctx(st), group);
    };
    // genOnOff: on / off / offWithEffect -> off / toggle (commandsOnOff), TSN filter, action_group.
    check(t40_action(go(0x0006, 100, 0x01, {}), "on") && !has(go(0x0006, 100, 0x01, {}), "action"), "t40_f00xn00: commandOn -> on; the same TSN again -> nothing (z2m command_on dedupes)");
    check(t40_action(go(0x0006, 101, 0x00, {}), "off") && t40_action(go(0x0006, 102, 0x40, {0x00, 0x00}), "off") && t40_action(go(0x0006, 103, 0x02, {}), "toggle"),
          "t40_f00xn00: commandOff -> off, commandOffWithEffect -> off, commandToggle -> toggle");
    {
        const DispatchResult g = go(0x0006, 104, 0x02, {}, 9);
        check(t40_action(g, "toggle") && t40_u_is(g, "action_group", 9), "t40_f00xn00: toggle sent to group 9 -> toggle + action_group 9");
    }
    // genLevelCtrl: move up / down (+ action_rate), stop, step, move to level (commandsLevelCtrl's fromZigbee).
    {
        const DispatchResult m1 = go(0x0008, 105, 0x01, {0x00, 0x32}), m2 = go(0x0008, 106, 0x01, {0x01, 0x32}), m3 = go(0x0008, 107, 0x05, {0x00, 0x32});
        check(t40_action(m1, "brightness_move_up") && t40_u_is(m1, "action_rate", 50) && t40_action(m2, "brightness_move_down") && t40_u_is(m2, "action_rate", 50) &&
                  t40_action(m3, "brightness_move_up"), "t40_f00xn00: commandMove / WithOnOff -> brightness_move_up / down + action_rate 50");
    }
    check(t40_action(go(0x0008, 108, 0x03, {}), "brightness_stop") && t40_action(go(0x0008, 109, 0x07, {}), "brightness_stop"), "t40_f00xn00: commandStop / WithOnOff -> brightness_stop");
    {
        const DispatchResult s1 = go(0x0008, 110, 0x02, {0x00, 0x20, 0x0A, 0x00}), s2 = go(0x0008, 111, 0x06, {0x01, 0x20, 0x0A, 0x00});
        check(t40_action(s1, "brightness_step_up") && t40_u_is(s1, "action_step_size", 32) && approx(f_of(s1, "action_transition_time"), 1.0) && t40_action(s2, "brightness_step_down"),
              "t40_f00xn00: commandStep / WithOnOff -> brightness_step_up / down + action_step_size 32 + action_transition_time 1");
        const DispatchResult l1 = go(0x0008, 112, 0x00, {0x80, 0x0A, 0x00}), l2 = go(0x0008, 113, 0x04, {0x80, 0x0A, 0x00});
        check(t40_action(l1, "brightness_move_to_level") && t40_u_is(l1, "action_level", 128) && approx(f_of(l1, "action_transition_time"), 1.0) && t40_action(l2, "brightness_move_to_level"),
              "t40_f00xn00: commandMoveToLevel / WithOnOff -> brightness_move_to_level + action_level 128 + action_transition_time 1");
    }
    // The Tuya 0xFD action: z2m reads the scene from data[1] (deferred); it is not read as a click type (single / double / hold) and not as on / off.
    {
        const DispatchResult t1 = go(0x0006, 114, 0xFD, {0x00, 0x01, 0x02});
        const Value* act = t1.merged.find("action");
        check(!act || !act->str || (std::strcmp(act->str, "single") && std::strcmp(act->str, "double") && std::strcmp(act->str, "hold") && std::strcmp(act->str, "on") && std::strcmp(act->str, "off")),
              "t40_f00xn00: a commandTuyaAction frame is not read as a click type (the scene decode is deferred, Q3)");
    }
    // Battery: genPowerCfg report {percentage 200 -> 100 %, voltage 30 x 100 mV} and a read response {100 -> 50 %}.
    {
        const DispatchResult b = t40_send(*d, 0x0001, 1, {0x18, 0x50, 0x0A, 0x21, 0x00, 0x20, 200, 0x20, 0x00, 0x20, 30}, t19_ctx(st));
        check(approx(f_of(b, "battery"), 100.0) && approx(f_of(b, "voltage"), 3000.0), "t40_f00xn00: battery report 200 -> battery 100, voltage 3000 (z2m fz.battery)");
        const DispatchResult b2 = t40_send(*d, 0x0001, 1, {0x18, 0x51, 0x01, 0x21, 0x00, 0x00, 0x20, 100}, t19_ctx(st));
        check(approx(f_of(b2, "battery"), 50.0), "t40_f00xn00: battery read response 100 -> battery 50");
    }
    // No `state` from a genOnOff attribute report (z2m has no onOff converter on this remote).
    check(!has(t40_send(*d, 0x0006, 1, {0x18, 0x52, 0x0A, 0x00, 0x00, 0x10, 0x01}, t19_ctx(st)), "state"), "t40_f00xn00: a genOnOff attribute report publishes no `state`");
    t19_ctx(st).store = nullptr;
    (void)who;
}

// ── TYSCENECUBE: scene cube ──────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m (tuya.ts:26708-26720): tuyaMagicPacket + sceneCubeAction (convLocal tuya.ts:493: DP1..DP6 dpEnumLookup readOnly lookup {side_1: 0} .. {shake: 0};
// valueConverterBasic.lookup throws on any other value: nothing published) + dpBattery(0x0a) raw. Those handlers (getHandlersForDP) have no transaction
// filter, so a repeated TSN is published again (tuya.fz.datapoints, which has one, is not used): tuya_legacy_datapoints.
void t40_scene_cube() {
    const PreparedDefinition* d = resolve("TS0601", "_TZE284_5ys44kzo");
    if (!d) { check(false, "t40_scene_cube: _TZE284_5ys44kzo resolves"); return; }
    const char* who = "TYSCENECUBE";
    check(is(d, "TYSCENECUBE") && d->vendor && std::strcmp(d->vendor, "iHseno") == 0, "t40_scene_cube: TS0601 / _TZE284_5ys44kzo is iHseno / TYSCENECUBE (tuya.ts:26709-26710)");
    t40_exposes_of(*d, who, "TYSCENECUBE");
    check(!find_expose(*d, "state") && !find_expose(*d, "voltage"), "t40_scene_cube: no `state` / `voltage` expose (the placeholder had them; the cube has neither)");
    Rec r;
    bool resolved = false;
    t11_configure("TS0601", "_TZE284_5ys44kzo", r, resolved);
    check(resolved && t11_magic_reads(r) == 1 && r.binds.empty() && d->bindings_count == 0 && d->reports_count == 0,
          "t40_scene_cube: the magic packet once, no bind, no reporting (z2m: tuyaMagicPacket only)");
    check(!t11_has_stub(*d) || !t11_has_step(*d), "t40_scene_cube: the magic packet comes from one place");
    static const char* const kSides[] = {"side_1", "side_2", "side_3", "side_4", "knock", "shake"};
    for (int i = 0; i < 6; ++i) {
        const std::uint8_t dp = static_cast<std::uint8_t>(i + 1);
        // z2m reads any wire type (getDataValue); the lookup holds 0 only: an enum or a value datapoint 0 is the action, anything else throws (nothing published).
        t38_word(*d, who, dp, 0x04, {0}, "action", kSides[i]);
        t38_word(*d, who, dp, 0x02, t37_num(0), "action", kSides[i]);
        for (const auto& [type, data] : std::initializer_list<std::pair<std::uint8_t, Bytes>>{{0x04, {1}}, {0x04, {2}}, {0x02, t37_num(1)}, {0x02, t37_num(50)}, {0x01, {0}}, {0x01, {1}}}) {
            char what[200];
            std::snprintf(what, sizeof what, "t40_scene_cube: DP%u type %u [%u...] publishes no action (z2m throws: not in the lookup)", dp, type, data.back());
            check(!has(tuya_report(*d, dp, type, data, test_ctx()), "action"), what);
        }
    }
    // dpBattery(0x0a): the raw value.
    t38_one(*d, who, 10, 0x02, t37_num(0), "battery", 0);
    t38_one(*d, who, 10, 0x02, t37_num(50), "battery", 50);
    t38_one(*d, who, 10, 0x02, t37_num(100), "battery", 100);
    // No transaction filter (z2m's dpEnumLookup / dpBattery handlers never call hasAlreadyProcessedMessage): the same TSN twice is two actions. The
    // control: TS0601_pir (tuyaBase({dp: true}), tuya.fz.datapoints) drops the second.
    {
        RuntimeStore<1> st{};
        g_t19_now = 60000;
        const DispatchResult a = tuya_report(*d, 3, 0x04, {0}, t19_ctx(st)), b = tuya_report(*d, 3, 0x04, {0}, t19_ctx(st));
        check(d->tuya_legacy_datapoints && s_is(a, "action", "side_3") && s_is(b, "action", "side_3"), "t40_scene_cube: the same TSN twice publishes side_3 twice (z2m: no filter on these handlers)");
        const PreparedDefinition* pir = resolve("TS0601", "_TZE200_f1pvdgoh");
        if (pir) {
            RuntimeStore<1> st2{};
            const DispatchResult c = tuya_report(*pir, 1, 0x01, {0}, t19_ctx(st2)), e = tuya_report(*pir, 1, 0x01, {0}, t19_ctx(st2));
            check(has(c, "occupancy") && !has(e, "occupancy"), "t40_scene_cube: control: a tuya.fz.datapoints definition (TS0601_pir) drops the same TSN the second time");
        } else check(false, "t40_scene_cube: control definition resolves");
        t19_ctx(st).store = nullptr;
    }
}

// ── TLSR82xx_2btn_remote ─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m (tuya.ts:28956-28979): fingerprint {modelID TLSR82xx, manufacturerName TELINK, applicationVersion 0, endpoint 1 {profile 260, device 0, in
// [0, 3, 1, 6], out [4, 5, 4096]}, endpoint 2 {profile 260, device 0, in [0, 3, 6], out []}}; vendor Telink; fz [TLSR82xxAction, battery]; binds genOnOff
// on 1 and 2. What the hub can match: the model id, the manufacturer name and the application version (find_definition passes it); NOT the endpoint
// list (zhac_adapter.cpp passes none): an EndpointLayout with endpoints would never match there, so the fingerprint is the version alone (the ZXB3-125
// pattern). A TELINK / TLSR82xx device that is not application version 0 (or whose version the host does not know) is no longer this remote.
// scripts/t40_z2m_vectors.js ("TLSR82xx match" lines) is z2m's own isFingerprintMatch over every TLSR82xx definition.
void t40_tlsr82xx() {
    static const std::uint16_t kIn1[] = {0, 3, 1, 6}, kOut1[] = {4, 5, 4096}, kIn2[] = {0, 3, 6};
    const DeviceEndpoint kEps[] = {{1, 260, 0, std::span<const std::uint16_t>(kIn1), std::span<const std::uint16_t>(kOut1)},
                                   {2, 260, 0, std::span<const std::uint16_t>(kIn2), {}}};
    const PreparedDefinition* hub = find_definition("TLSR82xx", "TELINK", all(), {}, 0);   // what the hub passes: no endpoints, application version 0
    if (!is(hub, "TLSR82xx_2btn_remote")) { check(false, "t40_tlsr: TLSR82xx / TELINK at application version 0 is the 2 button remote"); return; }
    const PreparedDefinition* d = hub;
    check(d->vendor && std::strcmp(d->vendor, "Telink") == 0, "t40_tlsr: vendor Telink (tuya.ts:28969)");
    check(find_definition("TLSR82xx", "TELINK", all(), kEps, 0) == d, "t40_tlsr: with z2m's two endpoints known and application version 0 it is the same definition");
    // Not the remote: the version unknown, another version, another manufacturer spelling. (z2m: none of these matches any TLSR82xx definition but the
    // other layouts' own; a device without the version is unsupported there. The hub's other passes may give it another definition: not this one.)
    check(find_definition("TLSR82xx", "TELINK", all(), {}, -1) != d && resolve("TLSR82xx", "TELINK") != d,
          "t40_tlsr: a TELINK device whose application version the host does not know is not the 2 button remote (z2m: undefined !== 0)");
    check(find_definition("TLSR82xx", "TELINK", all(), {}, 1) != d && find_definition("TLSR82xx", "TELINK", all(), kEps, 1) != d,
          "t40_tlsr: application version 1 is not the 2 button remote (even with z2m's endpoints)");
    check(find_definition("TLSR82xx", "TELINK2", all(), {}, 0) != d && find_definition("TLSR82xx", nullptr, all(), {}, 0) != d, "t40_tlsr: another manufacturer name / none is not the 2 button remote");
    check(d->zigbee_models_count == 0 && d->manufacturer_names_count == 0 && d->fingerprints_count == 1, "t40_tlsr: matched by the fingerprint alone: no plain model id and no manufacturer list a later pass could use");
    // Definitions that share the model id keep their devices.
    check(is(find_definition("TLSR82xx", "Aubor", all(), {}, 0), "allesin_cover") && is(find_definition("TLSR82xx", "AwoX", all(), {}, 0), "AwoX-light") &&
              !is(find_definition("TLSR82xx", "AwoX", all(), {}, 0), "TLSR82xx_2btn_remote"), "t40_tlsr: Aubor and AwoX devices keep their definitions");

    t40_exposes_of(*d, "TLSR82xx_2btn_remote", "TLSR82xx_2btn_remote");
    // fzLocal.TLSR82xxAction: an attribute report or a read response carrying onOff -> on_<endpoint> / off_<endpoint> (vectors); nothing without onOff.
    for (const auto& [ep, v, want] : std::initializer_list<std::tuple<int, int, const char*>>{{1, 1, "on_1"}, {1, 0, "off_1"}, {2, 1, "on_2"}, {2, 0, "off_2"}}) {
        char what[200];
        std::snprintf(what, sizeof what, "t40_tlsr: attribute report onOff %d on endpoint %d -> %s", v, ep, want);
        check(t40_action(t40_send(*d, 0x0006, static_cast<std::uint8_t>(ep), {0x18, 0x60, 0x0A, 0x00, 0x00, 0x10, static_cast<std::uint8_t>(v)}, test_ctx()), want), what);
        std::snprintf(what, sizeof what, "t40_tlsr: read response onOff %d on endpoint %d -> %s", v, ep, want);
        check(t40_action(t40_send(*d, 0x0006, static_cast<std::uint8_t>(ep), {0x18, 0x61, 0x01, 0x00, 0x00, 0x00, 0x10, static_cast<std::uint8_t>(v)}, test_ctx()), want), what);
    }
    check(!has(t40_send(*d, 0x0006, 1, {0x18, 0x62, 0x0A, 0x01, 0x40, 0x21, 0x05, 0x00}, test_ctx()), "action"), "t40_tlsr: a report without onOff (onTime only) publishes no action");
    {
        const DispatchResult b = t40_send(*d, 0x0001, 1, {0x18, 0x63, 0x0A, 0x21, 0x00, 0x20, 200, 0x20, 0x00, 0x20, 30}, test_ctx());
        check(approx(f_of(b, "battery"), 100.0) && approx(f_of(b, "voltage"), 3000.0), "t40_tlsr: battery report 200 -> battery 100, voltage 3000 (z2m fz.battery)");
    }
    Rec r;
    bool resolved = false;
    // The two genOnOff binds: pinned by the SLS suite on the model name; here also reached through the fingerprint.
    RuntimeContext& ctx = rec_ctx(r);
    run_configure(*d, ctx);
    g_rec = nullptr;
    (void)resolved;
    check(r.binds.size() == 2 && r.binds[0].ep == 1 && r.binds[0].cluster == 0x0006 && r.binds[1].ep == 2 && r.binds[1].cluster == 0x0006 && t11_magic_reads(r) == 0,
          "t40_tlsr: configure binds genOnOff on endpoints 1 and 2 and sends no magic packet (z2m has no tuyaBase here)");
}

// ── ZS06: IR blaster (TS1201) ────────────────────────────────────────────────────────────────────────────────────────────────────────────────
// z2m (tuya.ts:17537-17570): fingerprint TS1201 + nine _TZ3290_ ids (and zigbeeModel TS1201); the Zosung IR codec (lib/zosung.ts) with no battery.
// `_TZ3290_gnl5a6a5xvql7c2a` (white label Tuya UFO-R4Z) is ZS06's, not the Moes UFO-R11's (moes.ts:1873: six ids without it).
// The definition runs the library's Zosung codec (definitions/zosung/_shared.cpp), which both ZS06 and UFO-R11 use: the learn sequence and the send
// sequence below are z2m's own bytes (vectors: lib/zosung.ts fz 00 / 03 / 05, tz zosung_ir_code_to_send + fz 01 / 02 / 04).
// DEFERRED (Zosung timings codec, shared by every Zosung definition): learned_ir_timings and ir_emitter.
Bytes t40_ir_frame(std::uint8_t cmd, std::initializer_list<std::uint8_t> body) {
    Bytes f = {0x19, 0x70, cmd};   // cluster-specific, server -> client, default response disabled
    f.insert(f.end(), body.begin(), body.end());
    return f;
}
void t40_zs06_match() {
    const PreparedDefinition* g = resolve("TS1201", "_TZ3290_gnl5a6a5xvql7c2a");
    if (!is(g, "ZS06")) { check(false, "t40_zs06: _TZ3290_gnl5a6a5xvql7c2a is ZS06"); return; }
    check(g->vendor && std::strcmp(g->vendor, "Tuya") == 0 && !find_expose(*g, "battery") && !find_expose(*g, "voltage") && !bound_to(*g, 0x0001),
          "t40_zs06: it has no battery / voltage expose and no genPowerCfg bind (z2m's ZS06 has none; the Moes UFO-R11 had)");
    bool wl = false;
    for (std::size_t i = 0; i < g->white_labels_count; ++i) wl = wl || (!std::strcmp(g->white_labels[i].vendor, "Tuya") && !std::strcmp(g->white_labels[i].model, "UFO-R4Z"));
    check(wl, "t40_zs06: Tuya UFO-R4Z is one of its white labels (tuya.ts:17566)");
    // The other ZS06 ids (z2m's list) keep it; the white label ZXZIR-02 keeps the Aubess definition.
    for (const char* m : {"_TZ3290_rlkmy85q4pzoxobl", "_TZ3290_jxvzqatwgsaqzx1u", "_TZ3290_lypnqvlem5eq1ree", "_TZ3290_yac64inudpovoaba", "_TZ3290_uc8lwbi2", "_TZ3290_8xzb2ghn", "_TZ3290_s6ezpa3j"}) {
        char what[160];
        std::snprintf(what, sizeof what, "t40_zs06: %s is still ZS06", m);
        check(is(resolve("TS1201", m), "ZS06"), what);
    }
    check(is(resolve("TS1201", "_TZ3290_acv1iuslxi3shaaj"), "ZXZIR-02"), "t40_zs06: _TZ3290_acv1iuslxi3shaaj is still the Aubess ZXZIR-02 (z2m: ZS06's white label)");
    // The UFO-R11's six ids (moes.ts:1873-1880) are untouched: UFO-R11 with battery + voltage and the genPowerCfg bind.
    for (const char* m : {"_TZ3290_j37rooaxrcdcqo5n", "_TZ3290_ot6ewjvmejq5ekhl", "_TZ3290_xjpbcxn92aaxvmlz", "_TZ3290_yyax9ajf", "_TZ3290_nkpxapoz", "_TZ3290_785fbxik"}) {
        const PreparedDefinition* u = resolve("TS1201", m);
        char what[200];
        std::snprintf(what, sizeof what, "t40_zs06: %s is still the Moes UFO-R11 with battery, voltage and the genPowerCfg bind", m);
        check(is(u, "UFO-R11") && u->vendor && !std::strcmp(u->vendor, "Moes") && find_expose(*u, "battery") && find_expose(*u, "voltage") && bound_to(*u, 0x0001), what);
    }
    check(is(resolve("TS1201", "_TZ3290_u9xac5rv"), "ZS05") && is(resolve("TS1201", "_TZ3290_lidgqyzu"), "ZS05") && is(resolve("TS1201", "x"), "ZS06"),
          "t40_zs06: the WMUN ZS05 ids keep their definition; a TS1201 with another manufacturer is ZS06 (zigbeeModel TS1201)");
    t40_exposes_of(*g, "ZS06", "ZS06", {"learned_ir_timings", "ir_emitter"});
}
std::string t40_hex(const Bytes& b) {
    std::string s;
    char h[4];
    for (std::uint8_t x : b) { std::snprintf(h, sizeof h, "%02x", x); s += h; }
    return s;
}
bool t40_cmd_is(const Sent& s, std::uint16_t cluster, std::uint8_t cmd, const Bytes& payload) { return s.cluster == cluster && s.cmd == cmd && s.payload == payload; }
void t40_zs06_codec() {
    const PreparedDefinition* d = resolve("TS1201", "_TZ3290_gnl5a6a5xvql7c2a");
    if (!is(d, "ZS06")) { check(false, "t40_zs06_codec: resolves"); return; }
    // Learn (vectors, z2m fz 00 / 03 / 05): the device announces 70 bytes (cmd 00, seq 0x1234), delivers 56 + 14 (cmd 03, byte sum 196 / 23), says done (cmd 05).
    const Bytes learned = {0x03, 0x0a, 0x11, 0x18, 0x1f, 0x26, 0x2d, 0x34, 0x3b, 0x42, 0x49, 0x50, 0x57, 0x5e, 0x65, 0x6c, 0x73, 0x7a, 0x81, 0x88, 0x8f, 0x96, 0x9d, 0xa4, 0xab, 0xb2,
                           0xb9, 0xc0, 0xc7, 0xce, 0xd5, 0xdc, 0xe3, 0xea, 0xf1, 0xf8, 0xff, 0x06, 0x0d, 0x14, 0x1b, 0x22, 0x29, 0x30, 0x37, 0x3e, 0x45, 0x4c, 0x53, 0x5a, 0x61, 0x68,
                           0x6f, 0x76, 0x7d, 0x84, 0x8b, 0x92, 0x99, 0xa0, 0xa7, 0xae, 0xb5, 0xbc, 0xc3, 0xca, 0xd1, 0xd8, 0xdf, 0xe6};
    check(t40_hex(learned) == "030a11181f262d343b424950575e656c737a81888f969da4abb2b9c0c7ced5dce3eaf1f8ff060d141b222930373e454c535a61686f767d848b9299a0a7aeb5bcc3cad1d8dfe6",
          "t40_zs06_codec: the learned bytes are the vector's");
    const Bytes ann = {0x34, 0x12, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xE0, 0x01, 0x02, 0x00, 0x00};
    Rec r;
    RuntimeContext& ctx = rec_ctx(r);
    DispatchResult res = t40_send(*d, 0xED00, 1, t40_ir_frame(0x00, {0x34, 0x12, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0xE0, 0x01, 0x02, 0x00, 0x00}), ctx);
    // z2m: cmd 01 {zero 0, the announcement verbatim}, then cmd 02 {seq, position 0, maxlen 56}.
    Bytes want01 = {0x00};
    want01.insert(want01.end(), ann.begin(), ann.end());
    check(r.cmds.size() == 2 && t40_cmd_is(r.cmds[0], 0xED00, 0x01, want01) && t40_cmd_is(r.cmds[1], 0xED00, 0x02, {0x34, 0x12, 0x00, 0x00, 0x00, 0x00, 0x38}),
          "t40_zs06_codec: cmd 00 -> cmd 01 echo + cmd 02 request {seq 0x1234, position 0, maxlen 56} (z2m zosung_send_ir_code_00)");
    auto chunk = [&](std::uint32_t pos, std::size_t n, std::uint8_t crc) {
        Bytes body = {0x00, 0x34, 0x12, static_cast<std::uint8_t>(pos), static_cast<std::uint8_t>(pos >> 8), 0x00, 0x00, static_cast<std::uint8_t>(n)};
        body.insert(body.end(), learned.begin() + pos, learned.begin() + pos + n);
        body.push_back(crc);
        Bytes f = {0x19, 0x71, 0x03};
        f.insert(f.end(), body.begin(), body.end());
        return f;
    };
    r.cmds.clear();
    t40_send(*d, 0xED00, 1, chunk(0, 56, 196), ctx);
    check(r.cmds.size() == 1 && t40_cmd_is(r.cmds[0], 0xED00, 0x02, {0x34, 0x12, 0x38, 0x00, 0x00, 0x00, 0x38}),
          "t40_zs06_codec: chunk 1 (56 bytes, sum 196) -> cmd 02 {seq, position 56, maxlen 56} (z2m zosung_send_ir_code_03)");
    r.cmds.clear();
    t40_send(*d, 0xED00, 1, chunk(56, 14, 23), ctx);
    check(r.cmds.size() == 1 && t40_cmd_is(r.cmds[0], 0xED00, 0x04, {0x00, 0x34, 0x12, 0x00, 0x00}), "t40_zs06_codec: chunk 2 (14 bytes, sum 23) -> cmd 04 {0, seq, 0}");
    r.cmds.clear();
    res = t40_send(*d, 0xED00, 1, t40_ir_frame(0x05, {0x34, 0x12, 0x00, 0x00}), ctx);
    const Value* lc = res.merged.find("learned_ir_code");
    check(lc && lc->type == ValueType::StringRef && lc->str &&
              std::strcmp(lc->str, "AwoRGB8mLTQ7QklQV15lbHN6gYiPlp2kq7K5wMfO1dzj6vH4/wYNFBsiKTA3PkVMU1phaG92fYSLkpmgp661vMPK0djf5g==") == 0,
          "t40_zs06_codec: cmd 05 -> learned_ir_code = the base64 of the 70 bytes (z2m zosung_send_ir_code_05)");
    check(r.cmds.size() == 1 && r.cmds[0].cluster == 0xE004 && r.cmds[0].cmd == 0x00, "t40_zs06_codec: and the study ack on the IR control cluster (cluster 0xE004, cmd 0)");
    check(!has(res, "learned_ir_timings"), "t40_zs06_codec: learned_ir_timings is not published yet (deferred: the Zosung timings codec)");

    // Send (vectors, z2m tz zosung_ir_code_to_send): the key code is wrapped {"key_num":1,"delay":300,"key1":{...,"key_code":"<code>"}} (190 bytes for this
    // code); cmd 00 {seq, length 190, 0, 0xE004, 1, 2, 0}; the device asks for 50-byte parts (cmd 02) which come back as cmd 03 with their byte sums; cmd 04 -> cmd 05.
    const std::string code = "JgBQAAABKZIUEBQRExIUEBQRExIUEBQQFBEUEBQRExEUEBQQFBEUEBQRExIUEBQQFBEUEBQQFBEUEBQRExEUEBQQFBEUEBQQFBAUEBQQFBEUEBQ=";
    r.cmds.clear();
    const Enc e = encode(*d, "ir_code_to_send", str(code.c_str()), ctx);
    // FC 0x11, TSN (patched by the hub), cmd 0x00, seq u16, length u32, unk1 u32, unk2 u16, unk3 u8, cmd u8, unk4 u16
    const bool frame_ok = e.ok && e.frame.size() == 19 && e.frame[0] == 0x11 && e.frame[2] == 0x00 && e.cluster == 0xED00 && e.frame[5] == 190 && e.frame[6] == 0 && e.frame[7] == 0 && e.frame[8] == 0 &&
                          e.frame[9] == 0 && e.frame[10] == 0 && e.frame[11] == 0 && e.frame[12] == 0 && e.frame[13] == 0x04 && e.frame[14] == 0xE0 && e.frame[15] == 0x01 &&
                          e.frame[16] == 0x02 && e.frame[17] == 0 && e.frame[18] == 0;
    if (!frame_ok) { std::printf("  t40_zs06_codec: send frame:"); print_frame(e.frame); }
    check(frame_ok, "t40_zs06_codec: ir_code_to_send -> cmd 00 {length 190, unk1 0, unk2 0xE004, unk3 1, cmd 2, unk4 0} (z2m)");
    if (!frame_ok) { g_rec = nullptr; return; }
    const std::uint8_t sl = e.frame[3], sh = e.frame[4];
    check(((sh << 8) | sl) == 0x1235, "t40_zs06_codec: the sequence number follows the last transfer (+1)");
    const struct { std::uint32_t pos; std::size_t n; std::uint8_t crc; } kParts[] = {{0, 50, 207}, {50, 50, 188}, {100, 50, 243}};
    for (const auto& p : kParts) {
        r.cmds.clear();
        t40_send(*d, 0xED00, 1, t40_ir_frame(0x02, {sl, sh, static_cast<std::uint8_t>(p.pos), 0x00, 0x00, 0x00, 0x38}), ctx);
        char what[200];
        std::snprintf(what, sizeof what, "t40_zs06_codec: the device asks for position %u -> cmd 03 with %zu bytes of the envelope, byte sum %u (z2m zosung_send_ir_code_02)", p.pos, p.n, p.crc);
        const std::string env = "{\"key_num\":1,\"delay\":300,\"key1\":{\"num\":1,\"freq\":38000,\"type\":1,\"key_code\":\"" + code + "\"}}";
        Bytes want = {0x00, sl, sh, static_cast<std::uint8_t>(p.pos), 0x00, 0x00, 0x00, static_cast<std::uint8_t>(p.n)};
        want.insert(want.end(), env.begin() + p.pos, env.begin() + p.pos + p.n);
        want.push_back(p.crc);
        check(r.cmds.size() == 1 && t40_cmd_is(r.cmds[0], 0xED00, 0x03, want), what);
    }
    r.cmds.clear();
    t40_send(*d, 0xED00, 1, t40_ir_frame(0x04, {0x00, sl, sh, 0x00, 0x00}), ctx);
    check(r.cmds.size() == 1 && t40_cmd_is(r.cmds[0], 0xED00, 0x05, {sl, sh, 0x00, 0x00}), "t40_zs06_codec: cmd 04 -> cmd 05 {seq, 0} (z2m zosung_send_ir_code_04)");
    // learn_ir_code: the library's frame on the IR control cluster (0xE004, cmd 0).
    const Enc on = encode(*d, "learn_ir_code", bval(true), ctx), off = encode(*d, "learn_ir_code", bval(false), ctx);
    check(on.ok && off.ok && on.cluster == 0xE004 && off.cluster == 0xE004 && on.frame[2] == 0x00 && on.frame != off.frame, "t40_zs06_codec: learn_ir_code ON / OFF are two frames on the IR control cluster");
    g_rec = nullptr;
}

void t40_scene_remotes() {
    t40_ts0026();
    t40_f00xn00();
    t40_scene_cube();
    t40_tlsr82xx();
    t40_zs06_match();
    t40_zs06_codec();
}

}  // namespace

int main() {
    t1_ae720k_state();
    t2_pa44z_match();
    t2_sa12izl();
    t3_smoke_rows();
    t4_gas_rows();
    t5_ias_safety();
    t6_water_contact();
    t7_garage();
    t8_helper();
    t8_announce_query();
    t9_ts0216();
    t10_sirens_emergency();
    t11_magic_packet();
    t12_bool_typing();
    t13_brightness_scale();
    t14_cover_state();
    t15_calibration_error();
    t16_enum_label_twins();
    t17_announce_poll();
    t18_ias_rest();
    t19_remotes();
    t20_scene_labels();
    t20_y1_in();
    t20_to6_action();
    t20_data_request();
    t21_raw_thresholds();
    t22_raw_meters();
    t23_schedule_codec();
    t24_schedule_variants();
    t25_phases();
    t25_energy_keys();
    t25_zxb3();
    t26_power_faults();
    t26_sdm01_v1_v2();
    t27_plugs();
    t27_meter_rule();
    t27_magic();
    t28_tuya_lights();
    t29_dimmer_modules();
    t30_battery();
    t31_all();
    t32_all();
    t33_all();
    t34_all();
    t35_all();
    t36_all();
    t37_th_aq();
    t38_sensor_graduations();
    t39_switch_repoints();
    t40_scene_remotes();
    if (g_failures) { std::printf("%d check(s) failed\n", g_failures); return 1; }
    std::printf("zhc_parity_tuya_tests: all checks passed\n");
    return 0;
}
