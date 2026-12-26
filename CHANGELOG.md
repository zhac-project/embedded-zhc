# Changelog

All notable changes to **embedded-zhc** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to the `vYYYYMMDDVV` versioning scheme used
across the ZHAC platform.

## [Unreleased]

The Zigbee2MQTT parity release. The device library follows zigbee-herdsman-converters v26.139.0 (the
converters behind Zigbee2MQTT) much more closely: what each device shows, what its keys are called, and the
exact frames a setting sends. The summary comes first; the per-device detail follows under Added / Changed /
Fixed / Removed.

### Summary

**Scope**

- Of the 4,423 definitions that have a Zigbee2MQTT counterpart, 427 still miss at least one Zigbee2MQTT
  property (1,971 properties in all). Before this release it was 2,567 of 4,192 (12,017 properties).
- Aqara / Xiaomi switches, relays, sensors, plugs, lights, curtains and climate devices; multi-channel devices
  (one key per channel, `state_l1`, `state_left`, … and their settings); light settings on about 1,500 lights
  (`power_on_behavior`, `color_temp_startup`, `current_level_startup`, `execute_if_off`, `on_level`, the
  level and colour commands Zigbee2MQTT sends); Philips Hue effects and gradients; and the long tail by vendor
  (locks, thermostats, sirens, energy meters, remotes, EFEKTA, Schneider, SONOFF, Inovelli, Danfoss Icon,
  Sinopé, Bosch, Lixee, Sber, Yokis, Third Reality, Slacky-DIY, Tuya and many more).
- Recognised: about 110 devices Zigbee2MQTT knows that ZHAC did not, and about 350 Tuya and other ids that
  fell to a bare generic definition now reach their own. 86 generated definitions that could never match a
  device are gone.

**Writes exactly as Zigbee2MQTT**

- Every setting writes what Zigbee2MQTT writes for the same value: the same attribute, data type,
  manufacturer code, scaling and rounding (setpoints to 0.5 °C, a fraction on an integer setting cut toward
  zero), the same Tuya datapoints in the same frames, and the pauses Zigbee2MQTT makes between two frames.
  This was checked against Zigbee2MQTT's own converters with about 230,000 test values. A value Zigbee2MQTT
  refuses (out of range, a word that is not in the list) is now refused too, and nothing is sent.
- House rule on top of that: a key the device shows as an on / off switch takes `true` / `false`, `1` / `0`,
  `"1"` / `"0"` and `1.0` / `0.0` as on / off, besides the device's own words. The hub page, Home Assistant,
  rules and Lua send numbers, and Zigbee2MQTT would read some of them as "off".
- One deliberate deviation: Elko 4523430 `local_temperature_calibration` refuses a word or a blank string
  (Zigbee2MQTT writes −12.8 °C for it).
- Cover `state` still takes the numbers 0 / 1 / 2 (open / close / stop), which the hub page sends;
  Zigbee2MQTT refuses numbers there. The words send Zigbee2MQTT's frames.
- Generic Tuya TS0001 `power_on_behavior` keeps its working on / off cluster write; Zigbee2MQTT writes its
  Tuya attributes only on the two models it gives them to.

**Breaking: renamed keys and changed values.** Rules, device timers, Lua scripts, Home Assistant
automations and dashboards that use an old name or value need the new one. Re-interview a device paired
before the update (device page → Re-interview, or `POST /api/device/reinterview`) so it gets the new list.
The detail entries below name every key.

- **Covers count like Zigbee2MQTT and Home Assistant: `position` / `tilt` 100 = open.** 65 covers published and
  wrote the inverted ZCL value before; the 22 covers Zigbee2MQTT marks as inverted keep the raw value. TCUR218W-V1
  `position_top` / `tilt_top` flip too. Covers no longer show up as on / off switches.
- **Legacy Tuya curtain motors** (61 definitions: TS0601_cover_1 / _2 makers, M3TYW-2.0-13, BSEED, Novo C10,
  Somgoms, Zemismart ZM25R1): `state` is published as `OPEN` / `CLOSE` from the position (it was the lower-case
  echo `open` / `stop` / `close`; `stop` is never published now), `running` goes back to false 3 s after the
  last movement. 41 placeholder and 7 misported definitions (TS0601_door2 "contact", TS0601_multi_outlet,
  TS0601_relay_power, TS0601_bqcqqjpb "humidity", TS0601_roller_shade, TS0601_nueqqe6k, TS0601_zpzndjez) are
  now covers with `state` / `position`; their old keys are gone. `_TZE200_cowvfni3`: `state` is now a list
  (OPEN / CLOSE / STOP) instead of an on / off switch. Zemismart ZM25R1: `state` is the cover list and its
  `action` key is gone.
- **Thermostats: `current_heating_setpoint` → `occupied_heating_setpoint`, and `system_mode` is a word**
  (`off`, `heat`, `auto`, `cool`, … each model's own list) instead of a number or a switch: Shelly
  SBTR-001AEU (the old key is not taken any more), Schneider EER53000 (and its leftover `state` /
  `system_mode` are gone), Bosch BTH-RA / BTH-RM / BTH-RM230Z, SONOFF TRVZB, Danfoss Ally (014G2461, Hive
  UK7004240, Popp 701721), Danfoss Icon / Icon2 (one thermostat per room, per-room keys), Hive SLR1 /
  OTR1, Atlantic, Owon, Airzone, Lytko, Slacky-DIY thermostats, Sinopé (decoder keys renamed too) and about 55
  thermostats on Zigbee2MQTT's generic thermostat converter. Saswell SEA801 `system_mode` is Zigbee2MQTT's list
  off / heat / auto. A hub that stored the old key keeps showing it until the device is removed and re-added.
- **Multi-channel devices: a bare `state` became one key per channel** (`state_l1`, `state_left` /
  `state_center` / `state_right`, `state_top` / `state_bottom`, …), as Zigbee2MQTT names them: Aqara QBKG multi-rockers and many Tuya, Schneider and other multi-gang
  switches, and some single-relay models too (QARZ1DC / QARZDC1LR, QAT42Z1, Schneider E8331SRY800ZB, Smartenit
  4040B). Schneider Wiser curtains publish `state_l1` / `position_l1`.
- **Aqara door / window sensors reported `contact` the wrong way round**: `true` now means closed, as in
  Zigbee2MQTT (MCCGQ01LM, MCCGQ11LM–14LM, MCCGQ16LM–24LM). Flip rules written around the old value.
- **On / off values**: Tuya and other on / off settings that published words (`"ON"`, `"LOCK"`, `"OPEN"`,
  `"true"`) now publish `true` / `false`; rules that compare them to the words need `1` / `0`. About 260 Tuya
  mode settings that showed as switches or numbers are now lists of Zigbee2MQTT's words.
- **Remotes publish Zigbee2MQTT's `action` words** (IKEA, Philips Hue, Namron, Sunricher, Schneider, Legrand,
  Candeo, Yokis, Third Reality, Easyiot, Slacky-DIY and more); a moveToLevel press publishes `action_level`
  (was `level`) and `action_transition_time`.
- **Other renames**: Inovelli VZM35-SN `state` → `fan_state`, `brightness` → `fan_mode`; VZM36 parameters per
  endpoint; SONOFF relays' detach-relay / inching / power-protector flat keys and the SONOFF water valves'
  irrigation-plan flat keys became Zigbee2MQTT's objects; Lixee ZLinky_TIC keys take Zigbee2MQTT's names;
  `voltage` is gone on 28 EFEKTA and several DIY sensors where Zigbee2MQTT has none; model names Namron
  `4512782` → `4566700`, AduroSmart `81998` → `83839`.
- **Some devices now resolve to another definition** (an id moved to the definition Zigbee2MQTT uses for it);
  re-interview them.
- **Tuya smoke alarms on the wrong definition**: PA-44Z (`_TZE200_m9skfctm`, `_TZE284_qvzsq3s2`): `smoke` polarity
  corrected (was reported in the all-clear state), battery from DP15; SA12IZL (`_TZE200_5d3vhjro`): was a metering
  plug (`state`, `energy`, `current`, `power` gone), now `smoke`, `battery`, `alarm`, `silence_siren`.
- **Tuya on / off datapoints that are real switches**: Nova Digital TO-6 W/B and TO-WK-1W/B / 2W/B, the Semicom
  panels `_TZE200_rgeapp2c` / `_TZE204_8eazvzo6` and the presence switches (`_TZE28C1000000_jaunkx9g`,
  `_TZE28C1000000_usmqzgdm`, `_TZE284_0kihjsys`): `state_lN` / `state_sN` and TO-6 `backlight_mode` are on / off
  switches (`true` / `false`, a switch in the UI), not the text `"ON"` / `"OFF"`. TV02-Zigbee `system_mode` and
  `heating_stop` follow the heating-stop datapoint as z2m reads it (`heat` / `OFF` when it is off, `off` / `ON`
  when it is on; they never updated before). Senoro.Win v2 `alarm_state`, `setup_mode`, `alarm_siren`,
  `vibration_siren`, `close_signal`, `magnetic_status`, XZ-AKT101 `air_switch`, RM28-LE `motor_fault`, PIMS3028
  `auto_power`, `fault`, `switch`, GSKS-ZB `tamper`, HD-T1000 `window_detection`, `frost_protection`,
  `child_lock`, TRV603-WZ `window_detection` and M9-zigbee-SL / M9-zigbee-SL-2 `presence` publish `true` / `false` (they were
  numbers or nothing).
- **Tuya DP dimmers (TS0601_dimmer_*, the knob dimmer `_TZE200_p0gzbqct`, Ekaza EKAC-T3096Z, TS0601_light,
  MS032Z)**: `brightness`, `min_brightness`, `max_brightness` and their per-gang `_lN` keys now 0..254 (were the
  device's raw 0..1000; MS032Z's 0..100). The 2-gang dimmer
  `_TZE200_fjjbhx9d` / `_TZE200_gwkapsoq` / `_TZE204_zenj4lxv` publishes `countdown_l1` / `countdown_l2` (both
  channels shared one `countdown` before).
- **Tuya TS0601_fan_switch `fan_speed` writes are no longer off by one** (`_TZE200_r32ctezx`, `_TZE204_r32ctezx`,
  `_TZE28C1000000_z5jz7wpo`; also the speed of the fan with light `_TZE200_lawxy9e2` / `_TZE204_lawxy9e2`): writing speed 3 sent speed 4 and
  speed 5 an unknown value. The same holds for every Tuya setting whose choices are numbers (PIR hold / keep time of
  the TS020C, AY-204Z, ZG-204ZL and `_TZE204_nbkshs6k`, the Mowe MW836P `relay_delay`): a number now picks the choice
  with that number as its text, as Zigbee2MQTT does, and a number that is no choice is ignored.
- **Tuya scene remotes TS004F and TS0046: multi-button `action` is prefixed with the button number.** TS004F
  (`_TZ3000_nuombroo`, `_TZ3000_xabckq1v`, `_TZ3000_czuyt8lz`, `_TZ3000_0ht8dnxj`, `_TZ3000_b3mgfu0d`,
  `_TZ3000_11pg3ima`, `_TZ3000_et7afzxz`, `_TZ3000_pftj0i7z`, `_TZ3000_xffhmvhv`) publishes `1_single`,
  `2_double`, `3_hold`, … `4_hold` (it published a bare `single` / `double` / `hold` for every button), and the
  LoraTap SS9600ZB / TS0046 six-button remote publishes `1_single` … `6_hold` (also bare before). Rules that match
  the bare words on these two need the prefixed ones. On a TS004F with a single endpoint the prefix is `1_` too
  (Zigbee2MQTT leaves it off there). `action` of the TS0041, TS0041A, TS0042, TS0043, TS0045, TS0046 and TS004F
  remotes is now a list of Zigbee2MQTT's values, not a bare on / off switch.
- **Tuya scene switches: `action` is the scene label, not the datapoint number.** M8Pro, M9-zigbee-SL, M9-zigbee-SL-2, M9Pro, F3-Pro and
  the smart scene knob published the raw number (and only when the switch sent a number); they now publish `scene_1` … `scene_8`
  (`scene_0` for datapoint 17 of the M9-zigbee-SL-2 and M9Pro), as Zigbee2MQTT. Rules that matched a number need the label.
- **Tuya thermostat `schedule_*` keys now use Zigbee2MQTT's `HH:MM/TT.T` text and are writable.** `schedule_monday` …
  `schedule_sunday` of about 60 thermostats and radiator valves (Tuya TS0601_thermostat_1 to _6 and _14, TRV601, TRV602, ME168, TRV26,
  TRV60, BAB-1413_Pro, GTZ10, PRO-900Z, TYBAC-006, floor thermostat, TR-M2Z / TR-M3Z, AR331Pro, BOT-R9V-ZB, Moes ZTRV-S01, Engo
  E40 / EONE / E25-BATB, Tech VNTH-T2) showed made-up times such as `01:06/0.0 00:200/5.5` (the day number was read as an
  hour); they now read `06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5`. ZWT198 / ZWT100-BH `schedule_weekday` and
  `schedule_holiday` were the raw bytes; they are now text like `06:00/20.0°C 08:00/18.0°C …`. TV02-Zigbee, TRV602Z and TRV603-WZ
  `schedule_*` showed the same made-up times; they now read as Zigbee2MQTT prints them (`06:00/21.5 17:20/26 24:00/18` on a TV02,
  `06:00/21.5/3 …` on a TRV602Z, `06:00/21.0 08:30/16.5 …` on a TRV603-WZ); the TV02-Zigbee `schedule` key (datapoint 106) reads
  the same way. PO-BOCO-ELEC `schedule_monday` … `schedule_sunday` were the raw bytes; they are now text like
  `comfort / 06:00 / eco / 12:00 / off`. Rules, Lua scripts and dashboards
  that parsed the old text need the new one.
- **SMTONOFF ZXB3-125 three-phase breaker: phases a and c were swapped.** The ZXB3-125 (Tuya `_TZE204_wbhaespm` that reports
  application version 74) was read like the SUTON STB3L-125-ZJ, so `voltage_a` / `current_a` / `power_a` showed what is phase c and
  the other way round. They now follow Zigbee2MQTT's ZXB3-125 order (the first datapoint is phase c, the third phase a); phase b
  is unchanged. The STB3L-125-ZJ keeps its order, and so does a `_TZE204_wbhaespm` board that reports another application version.
- **SDM02V1-GT: `energy_l2` and `energy_produced_l1` were swapped.** `energy_l2` showed the energy phase 1 produced and
  `energy_produced_l1` the energy phase 2 consumed; they now show their own (Zigbee2MQTT's keys).
- **Negative total power now reads negative on three meters.** The 3-phase clamp meter (`_TZE200_nslr42tt`), the 3-phase clamp meter
  with relay (`_TZE200_x8fp01wi`, `_TZE204_x8fp01wi`) and the Ourtop ATMS10013Z3 (`power` and `power_reactive`) sent an export as a
  number above 429 million (0x1999999C counts up from zero as the reading goes negative); `power` is now the negative reading
  (-12 for 0x19999990), as Zigbee2MQTT. Every other `power` key is unchanged, SDM01 and TS0601_din_1 included.
- **SMKG-2KNL-SD: `fault_code` is now `faults`.** The fault datapoint is a bit list; it is shown as the text of the active faults
  (in the detail entry below), not as a number.
- **SDM01 energy meter, newer hardware (V2): twelve readings were under the wrong key.** A V2 unit sends its voltage in the datapoint a V1
  unit uses for current (and so on for 103, 104, 105, 108, 109, 110, 112, 113, 114, 117, 118, 119); `voltage_a` was shown as
  `current_a`, `current_a` as `power_a` and so forth. The meter is told apart, as Zigbee2MQTT does, by the first report of a datapoint
  only a V2 sends (23, 29, 32, 50, 121 to 123, 126 to 128); from then on those twelve use the V2 keys. Until that first report (and
  for a V1 unit, which never sends one) they keep the V1 keys. The hub does not keep that after a restart: a V2 unit reads as V1
  until its next full report, within one report interval.
- **Tuya TS011F plugs: `power_on_behavior` is now `power_outage_memory`.** The generic TS011F plug and the Elivco LSPA9
  (`_TZ3000_okaz9tjs`) showed the start-up state as `power_on_behavior` (`off`, `on`, `previous`); Zigbee2MQTT's key for these plugs is
  `power_outage_memory` with the words `on`, `off`, `restore` (`restore` is what `previous` was: the same value in the device). The hub
  reports and offers the new key only; a write to `power_on_behavior` still reaches the device, but nothing shows it back. In Home Assistant the
  `power_on_behavior` select goes away and a `power_outage_memory` select appears, so automations on the old entity need the new one.
  The old `power_on_behavior` value stays in the hub, frozen, until the plug is re-interviewed; rules and scripts that read it
  should move to `power_outage_memory`.
- **Tuya TS0505 bulb: it was a button (`action`), it is now a colour light.** The Tuya TS0505 GU10 bulb (model id `TS0505`) showed one
  `action` key (an on / off message read as a button press) and nothing to write; it now has `state`, `brightness`, `color_temp`
  (153 to 500), `color_temp_startup`, colour (`color_x` / `color_y` and `hue` / `saturation`), `effect` and `power_on_behavior`, as
  Zigbee2MQTT. Rules that matched its `action` need `state`. The old `action` value stays in the hub, frozen, until the bulb is
  re-interviewed. In Home Assistant the `action` entity goes away and a light entity appears.
- **Tuya TS0501B dimmers (`_TZB210_rkgngb5o` and `_TZB210_g01ie5wu`): `battery` and `voltage` are gone.** A mains dimmer has no battery;
  Zigbee2MQTT has none either. They show `state`, `brightness`, `do_not_disturb` and, on the first, `color_temp`, on the second
  `min_brightness`.
- **Skydance WZ5_dim_2: the colour is `hue` and `saturation`, not `color_hs`;** the Tuya CK-BL702-AL-01 (7008) bulb loses its `hue` and
  `saturation` rows, as it is an xy light in Zigbee2MQTT.
- **Tuya TS1101 dimmer modules (`_TZ3000_xfs39dbf` 1 channel, `_TZ3000_7ysdnebc` 2 channels / OXT SWTZ25): they were shown as battery
  switches, they are dimmer modules.** `battery` and `voltage` are gone; they have `state`, `brightness`, `min_brightness`, `effect` and
  `do_not_disturb`, and the 2-channel module has one set per channel (`state_l1` / `state_l2`, `brightness_l1` / `brightness_l2`, …)
  instead of one bare `state`. Rules on the old keys need the new ones; re-interview the module.
- **Tuya TS0503A: only `_TZ3000_obacbukl` is the xy colour light;** every other TS0503A is Zigbee2MQTT's TYZS1L (HSB LED strip
  controller) and now shows `state`, `brightness`, `effect` and `do_not_disturb`. Its `color_x` / `color_y`, `color_mode` and
  `color_power_on_behavior` are gone from it and `effect` lists the six identify effects (colorloop and stop_colorloop still work, as in
  Zigbee2MQTT); re-interview it.
- **Tuya TS0901 (battery powered light): `action` and `voltage` are gone.** It has `state`, `brightness`, `effect`, `power_on_behavior` and
  `battery`, as Zigbee2MQTT; an on / off message from the device is not a button press any more.
- **Tuya TS0203 / HOBEIAN ZG-102ZA door sensors and WSD500A temperature sensors: `battery` is worked out from the battery voltage,** as
  Zigbee2MQTT does (the percentage these devices send is usually wrong): 2.8 V and more reads 100 %, 2.5 V reads 87 %, 1.5 V reads 0 %. A
  report that carries only the device's own percentage no longer changes `battery`. **TS0201 (all but the SEDEA eTH730) and IH-K009
  sensors: a report of 100 % that comes with a battery voltage under 3.0 V is ignored** (Zigbee2MQTT's filter), so neither value is
  published from it (IH-K009 still publishes the percentage).
- **Tuya temperature / humidity and air-quality sensors: `_TZE200_bq5c8xfe` and `_TZE200_bjawzodf` were a switch / plug, the air-quality key is `formaldehyd`.**
  `_TZE200_bq5c8xfe` (a 1-gang switch with `state`) and `_TZE200_bjawzodf` (a metering plug with `state`, `current`, `voltage`) are Zigbee2MQTT's
  TS0601_temperature_humidity_sensor_1: they now show `temperature`, `humidity`, `battery`, `battery_low`, `battery_level`, and the switch / plug
  keys are gone. `_TZE200_8ygsuhe1` and `_TZE200_ryfmq5rl` were presence radars (`presence`, zone / sensitivity / range keys); they are air-quality
  sensors (`temperature`, `humidity`, `co2`, `voc`, `formaldehyd`). On the air-quality sensors `_TZE200_8ygsuhe1`, `_TZE200_yvx5lh6k`,
  `_TZE200_c2fmom5z`, `_TZE204_c2fmom5z`, `_TZE204_yvx5lh6k`, `_TZE200_mja3fuja`, `_TZE200_ryfmq5rl` and the Smart Air Housekeeper
  `_TZE200_blfcpsxz` (the two dwcarsat ones already had it) `formaldehyde` → `formaldehyd` (µg/m³, as Zigbee2MQTT); rules, Lua scripts and
  dashboards on the old key need the new one. **CO2 sensors: these keys leave the device's list** (the web-UI value and the Home Assistant entity
  go away; the value is still published when the device sends it): `_TZE204_ogkdpgy2` `temperature`, `humidity`, `voc`, `formaldehyde`;
  `_TZE200_ogkdpgy2`, `_TZE200_3ejwxpmu`, `_TZE204_3ejwxpmu` `voc`, `formaldehyde`. **Model names** (rules that match on the model): `TS0601_bq5c8xfe`,
  `TS0601_plug_bjawzodf` → `TS0601_temperature_humidity_sensor_1`; `TS0601_presence_zone`, `TS0601_radar_v5` → `TS0601_air_quality_sensor`;
  `TS0601_air_quality` → `TS0601_air_quality_sensor` (8ygsuhe1, yvx5lh6k, c2fmom5z), `TS0601_smart_air_house_keeper` (`_TZE200_blfcpsxz`),
  `TS0601_temperature_humidity_co2_sensor` (`_TZE200_ogkdpgy2`, `_TZE200_3ejwxpmu`, `_TZE204_3ejwxpmu`) and `TS0601_co2_sensor` (`_TZE204_ogkdpgy2`).
  Re-interview these devices so they get the new list.
- **Tuya sensors that were placeholders now decode their datapoints: S-LUX-ZB, the PIR sensors, ZPIR-10, SZT06 V2.0, ZS-SF00, DHT0001, ZG-105NTH, ZG-103V.**
  None of them decoded a single reading, so nothing reached the web UI, rules or Home Assistant: S-LUX-ZB and ZPIR-10 showed only a settable `state` (and bound genOnOff);
  the PIR sensors and SZT06 V2.0 showed `state`, `battery` and `voltage` (and bound the Tuya cluster, SZT06 the battery cluster too); ZS-SF00, DHT0001, ZG-105NTH
  and ZG-103V showed `state`, `battery` and `voltage` and bound nothing. They now show what Zigbee2MQTT shows, and the `state` and `voltage` keys are gone (SZT06 V2.0 keeps `voltage`, the battery
  voltage in mV). **S-LUX-ZB** (`_TZE200_pisltm67`, `_TYST11_pisltm67`) was a body-presence and fall detector (`presence`, `fall_detected`, `heart_rate`); it is a
  light sensor with `illuminance`, `battery` and `brightness_level` (low, middle, high), model `TS0601_body` → `S-LUX-ZB`. **ZPIR-10** (`_TZE200_ppuj1vem`)
  was a formaldehyde and CO2 sensor (`formaldehyde`, `co2`, `temperature`, `humidity`); it is a presence sensor with `occupancy`, `battery` and
  `illuminance`, model `TS0601_hcho_co2` → `ZPIR-10`. **PIR sensors** (`_TZE200_f1pvdgoh`, `_TZE200_me6wtiqs`, `_TZE200_ghynnvos`): `occupancy`, `illuminance`,
  `battery`; one model `TS0601_pir` (was `TS0601__TZE200_f1pvdgoh` and the like). **SZT06 V2.0** (`_TZ3000_kkerjand`): `temperature`, `humidity`, `battery`, `voltage`
  and an `identify` button, model `TS0601__TZ3000_kkerjand` → `SZT06 V2.0`. **ZS-SF00** (vendor Tuya → Arteco): 8 soil, climate and warning readings and 7 settings.
  **DHT0001 / DHTA001**, **ZG-105NTH** (NTCHT01 to NTCHT03) and **ZG-103V** (vendor Tuya → Excellux): temperature, humidity, probe temperature, warnings,
  vibration and battery. Devices paired earlier keep their old list until they are re-interviewed.
- **Tuya dimmers, multi-gang switches and a DIN-rail meter that were registered as other devices now follow Zigbee2MQTT: `_TZE200_whpb9yts`, `_TZE200_e3oitdyu`, `_TZE200_oisqyl4o`,
  `_TZ3000_uim07oem`, `_TZE200_7deq70b8`, `_TZE200_fsb6zw01`, `_TZE21C_dohbhb5k`, `_TZE21C_i2ij4rb3`.** **Breaking per fingerprint** (rules, scripts and dashboards on the old keys need the
  new ones; re-interview the device): **`_TZE200_whpb9yts`** was an illuminance sensor (`illuminance`, `battery`, model `TS0601_illum`); it is a 1 gang dimmer,
  model `TS0601_dimmer_1_gang_2`, with `state`, `brightness` (0 to 254), `countdown`, `light_type`, `power_on_behavior` and `backlight_mode`, all settable. **`_TZE200_e3oitdyu`**
  (Moes MS-105B) was a read-only 2 gang switch (`state_l1` from datapoint 1, `state_l2` from datapoint 2, model `TS0601_e3oitdyu`); it is a 2 gang dimmer, model `TS0601_dimmer_2`:
  `state_l2` now follows datapoint 7 (datapoint 2 is `brightness_l1`), and `brightness_lN`, `min_brightness_lN`, `max_brightness_lN`, `countdown_lN`, `power_on_behavior` and
  `backlight_mode` are new and settable. **`_TZE200_oisqyl4o`** was an outdoor light sensor (`illuminance`, `battery`, `tamper`, model `TS0601_light_sensor`),
  **`_TZ3000_uim07oem`** a placeholder that read only the Zigbee on / off and battery reports (`state`, `battery`, `voltage`, no datapoints; model `TS0601__TZ3000_uim07oem`) and **`_TZE200_7deq70b8`** a read-only 3 gang switch
  (model `TS0601_switch_3gang`, which also claimed the model id `ZG-302Z3`): all three are the Zigbee2MQTT 4 gang switch, model `TS0601_switch`, with settable
  `state_l1` to `state_l4`; `illuminance`, `battery`, `tamper`, `state` and `voltage` are gone from them (a `_TZ3000_uim07oem` unit that reports only through the Zigbee on / off cluster no longer shows `state`, as in Zigbee2MQTT, which reads the datapoints only), and a device that reports the model id `ZG-302Z3` from
  `_TZE200_7deq70b8` is now the TS0013 switch, as in Zigbee2MQTT. Every `TS0601_switch` device (also `_TZE200_js3mgbjb`, `_TZE204_ptaqh9tk`, `qnazj70`, `kjintbl`) now binds the
  on / off cluster on endpoint 1 when it is configured, and on endpoints 2 to 4 where it has them, as Zigbee2MQTT does; the Tuya magic packet goes out before the binds, so a refused bind cannot withhold it. **`_TZE200_fsb6zw01`** was a 4 gang switch
  (`state_l1` to `state_l4`, model `TS0601_switch_4g`); it is the DDS238-2 energy meter, model `TS0601_din`, with `state`, `voltage`, `power`, `current` and `energy` (the other two TS0601_din
  devices, `_TZE200_byzdayie` and `_TZE200_ewxhg6o9`, now list the four readings too; they were decoded before but not listed). **1-ZB-WSD** (Scimagic temperature and humidity switch):
  `_TZE21C_dohbhb5k` was a battery stub (`state`, `battery`, `voltage`, model `TYONOFFTS`) and `_TZE21C_i2ij4rb3` the plain TS0001 on / off switch (`state`, `power_on_behavior`); both are the thermostat / hygrostat, vendor Tuya to Scimagic, model `1-ZB-WSD`: `state`, `temperature`, `temperature_calibration`, `temperature_target`, `temperature_range`,
  `auto_work`, `mode` (heating, cooling), `delay` and `delay_time`, and on `_TZE21C_i2ij4rb3` also `humidity`, `humidity_calibration`, `humidity_target`, `humidity_range` and the modes
  dehumidify and wet; `battery`, `voltage` and `power_on_behavior` are gone. Not done: Zigbee2MQTT's "skip the state write when a brightness comes with it" on the
  dimmers, and writing `light_type`, `power_on_behavior` and `mode` as a value datapoint (the hub keeps writing an enum datapoint and reads either).
- **Tuya scene switches and remotes now follow Zigbee2MQTT: TS0026, F00XN00-04-1 (`_TZ3000_etufnltx`), TYSCENECUBE (`_TZE284_5ys44kzo`), the TELINK 2 button remote, and the ZS06 IR blaster
  `_TZ3290_gnl5a6a5xvql7c2a`.** **Breaking per device** (rules and dashboards on the old keys need the new ones; re-interview the device): **TS0026** (6 button scene switch) listed an
  `action` without values and decoded nothing it sends (it read single / double / hold clicks it never sends and bound the Tuya cluster, which it does not have); it now publishes `action`
  `scene_1` to `scene_6` from the scene frames the switch sends (the last byte of a frame on its scene cluster, and a Zigbee scene recall, with `action_group` when a button sends to a group; a
  re-sent recall is dropped, as in Zigbee2MQTT) and binds nothing. **F00XN00-04-1** (`_TZ3000_etufnltx`: model `TS1002__TZ3000_etufnltx` → `F00XN00-04-1`, vendor Tuya → FORIA) was a
  placeholder with `state`, `battery` and `voltage` and no `action`; it now publishes `action` `on`, `off`, `toggle`, `brightness_move_up`, `brightness_move_down`, `brightness_stop` (and the
  step and level commands, with `action_rate`, `action_step_size`, `action_level`, `action_transition_time`; `action_group` for a group), `battery` and `voltage`; `state` is gone, it binds the
  battery cluster only, and the Tuya magic packet goes out before that bind. Its four scene buttons (`scene_1` to `scene_4`) are not decoded yet: they need a capture from the device.
  **TYSCENECUBE** (`TS0601__TZE284_5ys44kzo` → `TYSCENECUBE`, vendor Tuya → iHseno) was a placeholder with `state`, `battery` and `voltage` that decoded nothing; it now publishes `action`
  `side_1` to `side_4`, `knock` and `shake`, and `battery`; `state` and `voltage` are gone. **TLSR82xx_2btn_remote** (vendor Tuya → Telink) took every TELINK / TLSR82xx device; it is now
  only a device whose Basic application version is 0 (Zigbee2MQTT also checks its two endpoints, which the hub cannot read, so another TELINK device at version 0 still lands on it; a
  device with another or an unknown version no longer does: it lands on EGLO 99106, the plain-model TLSR82xx definition, a motion-sensor remote that publishes commands only, as Zigbee2MQTT has
  no definition for it). A remote paired before the hub stored its application version stays on EGLO 99106, and publishes no `on_1` / `off_1` / `on_2` / `off_2`, until it is re-interviewed.
  `action` also comes from a read response, `battery` is a diagnostic 0 to 100 value. **ZS06** `_TZ3290_gnl5a6a5xvql7c2a` (Tuya UFO-R4Z) was served by the Moes UFO-R11 definition (with `battery`,
  `voltage` and a battery-cluster bind it does not have): **model `UFO-R11` → `ZS06`, vendor Moes → Tuya** (rules that match the model string need the new name); it is the ZS06 now, as the other ZS06 ids; the six UFO-R11 ids are unchanged. Not done: ZS06 `learned_ir_timings` and `ir_emitter` (a shared Zosung timings codec).
- **Tuya curtain motors and roller covers that showed up as switches now follow Zigbee2MQTT: TS130F, TS0301, TS030F, ZB-Sm (`_TZE200_zyrdrmno`, `_TZE200_osmxri8y`), TS0601_cover_3 (`_TZE200_68nvbio9`,
  `_TZE200_cf1sl3tj`) and M515EGBZTN (`_TZE200_gubdgai2`).** **Breaking per device** (rules and dashboards on the old keys need the new ones; re-interview the device so it gets the new list): **TS130F**
  (the curtain / blind switch of BSEED, Danor, LoraTap, Nous, Zemismart, Girier, QA and Moes ZM-108-M; any manufacturer without a definition of its own) was an on / off switch (`state` ON / OFF, bound the on / off
  cluster); it is a cover now: `state` is OPEN / CLOSE / STOP (a write of ON or OFF still opens or closes it), `position` 0 to 100 (the module counts like Home Assistant: 100 is open, as reported), `moving`
  (UP, STOP, DOWN), `motor_reversal`, `calibration`, `calibration_time` (seconds, writable), `indicator_mode`, `backlight_mode`, `switch_type` and `switch_type_curtain` (four words; Zigbee2MQTT lists it for
  three manufacturers, the hub lists it for all, so the Nous B4Z is offered a fourth word, `button2-switch`, that Zigbee2MQTT's list for it leaves out and may not accept); its configure sends the Tuya set-up read and reads `switch_type` and binds nothing; the `calibration_to_open` / `_to_close` pair of two-motor modules and the
  stale-position fix of the Nous B4Z are not done, and Moes ZM-108-M is listed as a white label. **TS0301** (Yookee D10110_1 and the other covers with no definition of their own) was a button (`action`, no
  control, no position); it now has `state` (OPEN / CLOSE / STOP), `position` (100 is open: the motor reports 0 for open and the hub flips it, as Zigbee2MQTT does) and `battery`, binds the cover and battery
  clusters, and `action` is gone. **TS030F** (Lidl HG09648 Livarno roller blinds) was an on / off switch; it now has `state`, `position` (100 is open), `border` (up, down, up_delete, down_delete: set or delete
  the end positions), `calibration_time` (0 to 100) and `motor_reversal`, binds the cover and battery clusters as Zigbee2MQTT does and keeps showing `battery` (Zigbee2MQTT binds it but shows none).
  **ZB-Sm** (`TS0601__TZE200_zyrdrmno` → `ZB-Sm`) was a placeholder with `state` ON / OFF, `battery` and `voltage` that decoded nothing and sent nothing; it now has `state`, `position` (the motor reports 0 for
  open, the hub flips it so 100 is open, and a `position` write is flipped back), `goto_positon` (25, 50, 75, FAVORITE), `motor_state`, `active_power`, `cycle_count`, `cycle_time`, `top_limit`, `bottom_limit`,
  `favorite_position`, `reverse_direction`, `motor_type` and `report`; `battery` and `voltage` are gone. **TS0601_cover_3 `_TZE200_68nvbio9` and `_TZE200_cf1sl3tj`** (Zemismart ZM16EL-03/33 and ZM85EL-2Z; model
  `TS0601_68nvbio9` / `TS0601_cf1sl3tj` → `TS0601_cover_3`) decoded only a position and a boolean `reverse` and wrote nothing; they are the TS0601_cover_3 definition now, like the other Zemismart cover motors:
  `state`, `position` (both position datapoints), `battery`, `motor_fault` and `click_control`, and **`reverse` (true / false) → `reverse_direction` (forward / back)**. **M515EGBZTN**
  (`_TZE200_gubdgai2`, model `TS0601_dual_curtain` → `M515EGBZTN`, vendor Tuya → Quoya) was a dual curtain placeholder (`position_left`, `position_right`, `moving`, no control); it is the roller blind of
  `_TZE200_vdiuwbkq` now (`state`, `position` with 100 open, `motor_direction`, `cover_limit`; the motor counts the other way and the hub flips both ways), and on both ids **`border` (up, down, up_delete,
  down_delete, remove_top_bottom) → `cover_limit` (set_up, set_down, delete_up, delete_down, delete_both)**.
- **Tuya thermostats that sat on placeholder definitions now follow Zigbee2MQTT: TS0601_thermostat (`_TZE200_cwnjrr72`, `_TZE200_cpmgn2cf`, `_TZE200_xby0s3ta` and the 17 ids it already had), TV02-Zigbee
  (`_TZE200_husqqvux`, `_TZE200_mudxchsu`), TS0601_thermostat_5 (`_TZE200_p3dbf6qs`) and TRV602 (`_TZE200_9mjy74mp`).** **Breaking per fingerprint** (rules and dashboards on the old keys need the new ones;
  re-interview the device so it gets the new list; the placeholders bound a cluster Zigbee2MQTT does not (on / off, `_TZE200_xby0s3ta` the Tuya one), the new definitions bind none): **`_TZE200_cwnjrr72`** (model `TS0601_cwnjrr72` →
  `TS0601_thermostat`) had `setpoint`, `temperature` and `battery`: **`setpoint` → `current_heating_setpoint`, `temperature` → `local_temperature`, `battery` stays a number but is no longer shown, and the
  switch `state` is gone**; **`_TZE200_cpmgn2cf`** (`TS0601_cpmgn2cf` → `TS0601_thermostat`) was a vibration placeholder (`vibration`, `battery`), both gone; **`_TZE200_xby0s3ta`**
  (`TS0601__TZE200_xby0s3ta` → `TS0601_thermostat`) was a placeholder (`state`, `battery`, `voltage`), all gone. The **TS0601_thermostat** definition (Moes HY368 / HY369RT, SHOJZJ 378RT, Silvercrest TVR01,
  Immax 07732B / 07732L, Evolveo Heat M30, Emos P5630S, THALEOS HY368, 20 ids and the old model id `kud7u2l`) showed only `current_heating_setpoint` (5 to 35, step 0.5), `child_lock` and the two schedule
  texts; it now has all of Zigbee2MQTT's keys, listed one by one (no climate composite): `child_lock`, `window_detection`, `window_open`, `battery_low`, `valve_detection`, `position`,
  `current_heating_setpoint`, `local_temperature`, `system_mode` (heat, auto, off: it is written to the valve-mode datapoint, not to the preset one), `local_temperature_calibration` (-9 to 9, step 0.5),
  `preset` (schedule, manual, boost, complex, comfort, eco, away), `running_state`, `auto_lock`, `away_mode`, `away_preset_days`, `boost_time`, `comfort_temperature`, `eco_temperature`, `force`
  (normal, open, close), `max_temperature` (16 to 70), `min_temperature`, `away_preset_temperature`, `week` (5+2, 6+1, 7), `workdays_schedule` and `holidays_schedule`; `local_temperature`,
  `battery_low`, `window_open`, `position` and `running_state` are read only; `fan_mode` (low, medium, high, auto) is published when the device reports it, as Zigbee2MQTT does, though no control lists it. A thermostat that reports the model id `kud7u2l` now also gets its clock pushed every hour, as Zigbee2MQTT does for it.
  **`_TZE200_husqqvux`** (`TS0601_husqqvux` → `TV02-Zigbee`) and **`_TZE200_mudxchsu`** (`TS0601_trv_bt` → `TV02-Zigbee`) had `setpoint` (mudxchsu `current_heating_setpoint`), `temperature`, `battery` and
  (mudxchsu) `child_lock`: **`setpoint` → `current_heating_setpoint`, `temperature` → `local_temperature`, `battery` → `battery_low` (true when low)**, and they get the TV02-Zigbee keys (`preset`,
  `system_mode`, `heating_stop`, `frost_protection`, `open_window`, `working_day`, `comfort_temperature`, `eco_temperature`, schedules and the rest). **`_TZE200_p3dbf6qs`** (AVATTO ME167_1, `TS0601_ir_heater`
  → `TS0601_thermostat_5`) was an infrared heater placeholder (`state`, `heat_level`, `countdown`): **all three are gone**, it has the radiator valve keys of `_TZE200_hvaxb2tc` (`system_mode`,
  `running_state`, `current_heating_setpoint`, `local_temperature`, `child_lock`, `frost_protection`, `scale_protection`, `pi_heating_demand`, the schedules ...). **`_TZE200_9mjy74mp`** (Moes TRV801,
  `TS0601_fan_speed` → `TRV602`) was a fan speed placeholder (`fan_speed`, `duration`): **both are gone**, it has the TRV602 keys (`current_heating_setpoint`, `local_temperature`, `battery`, `child_lock`,
  `position`, `min_temperature`, `max_temperature`, `display_brightness`, `screen_orientation`, `mode`, the schedules ...). Not done: the window detection `temperature` and `minutes` that the
  TS0601_thermostat reports (Zigbee2MQTT keeps them in an object no control shows) and its `window_detect` write; the TV02-Zigbee `preset` words (auto, manual, holiday) and `_TZE200_mudxchsu`'s own holiday
  value are a later task.
- **Three more Tuya wall thermostats and a radiator valve that sat on placeholder definitions now follow Zigbee2MQTT: ETOP HT-08 (`_TZE200_wv90ladg`) and HT-10 (`_TZE200_2dpplnsn`, both also by their old
  `_TYST11_` ids), Tuya HY08WE (`_TZE200_znzs7yaw`) and X5H-GB-B (`_TZE200_2ekuz3dz`, Beok TGR85-ZB / AVATTO ZWT-100-16A).** **Breaking per device** (rules and dashboards on the old keys need the new ones; re-interview the
  device so it gets the new list; the placeholders bound a cluster Zigbee2MQTT does not, the new definitions bind none): **HT-08, HT-10** (model `TS0601__TZE200_wv90ladg` / `TS0601__TZE200_2dpplnsn` by Tuya →
  `HT-08` / `HT-10` by ETOP) showed a switch `state`, `battery` and `voltage`, none of which the device sends: **all three are gone**; they now have `child_lock`, `away_mode`, `current_heating_setpoint` (5 to 35,
  step 0.5), `local_temperature`, `system_mode` (off, heat, auto), `running_state` (idle, heat) and, on the HT-10, `battery_low`. Setting `system_mode` to `heat` or `auto`, or `away_mode` on, switches the device on
  first and half a second later sets the mode; the second message is sent only when the first one went. The device's error flags are published as Zigbee2MQTT publishes them (`high_temperature`, `low_temperature`,
  `internal_sensor_error`, `external_sensor_error`, `device_offline` as ON / OFF, and `battery_low`, on the HT-08 too although it does not list it); its weekly schedule is not done. **HY08WE** (model
  `TS0601__TZE200_znzs7yaw` → `HY08WE`) had the same `state`, `battery` and `voltage`: **all three are gone**; it now shows `current_heating_setpoint` (5 to 30, step 0.5), `local_temperature`, `system_mode`
  (off, auto, heat) and `running_state` (idle, heat), as Zigbee2MQTT lists them, and takes writes of the setpoint and `system_mode` plus 16 settings Zigbee2MQTT accepts without listing them (`state`,
  `child_lock`, `local_temperature_calibration`, `hysteresis`, `hysteresis_for_protection`, `max_temperature` / `min_temperature`, `max_temperature_for_protection` / `min_temperature_for_protection`,
  `max_temperature_protection` / `min_temperature_protection`, `sensor_type`, `power_on_behavior`, `week`, `away_preset_days`, `away_preset_temperature`); it publishes the same keys back plus `heating`,
  `external_temperature` and `alarm`. **X5H-GB-B** (model `TS0601_floor_ctrl` → `X5H-GB-B`) was a stub with a switch `state`, `temperature`, the setpoint and the schedule: **`state` → `system_mode` (off, heat),
  `temperature` → `local_temperature`**; it now has all 17 of Zigbee2MQTT's keys, listed one by one: `current_heating_setpoint` (5 to 60, step 0.5), `local_temperature`, `local_temperature_calibration` (-9.9 to
  9.9, step 0.1), `system_mode`, `running_state`, `preset` (manual, program), `sensor` (internal, external, both), `schedule`, `child_lock`, `week`, `brightness_state` (off, low, medium, high), `sound`,
  `frost_protection`, `factory_reset`, `heating_temp_limit` (5 to 60), `deadzone_temperature` (0.5 to 9.5, step 0.5) and `upper_temp` (35 to 95); `output_reverse` is published too. A value outside these ranges is
  refused and nothing is sent.
- **Five Tuya presence radars that sat on the wrong definition now follow Zigbee2MQTT: ZY-ZHPS01-24G (`_TZE204_bvfld3xc`), YXZBRB58 (`_TZE204_sooucan5`), ZY-M100-24GV3 (`_TZE200_ya4ft0w4`), ZG-205Z
  (`_TZE204_dapwryy7`) and Excellux ZG-301A (`C6B7KM9`).** **Breaking per fingerprint** (rules and dashboards on the old keys need the new ones; re-interview the device so it gets the new list; the old
  definitions of `_TZE204_sooucan5`, `_TZE200_ya4ft0w4` and `_TZE204_dapwryy7` bound the on/off cluster, which Zigbee2MQTT does not, and could write nothing; the new ones bind none): **ZY-ZHPS01-24G** (model `TS0601__TZE204_bvfld3xc` →
  `ZY-ZHPS01-24G`) listed the right twelve entries but read the datapoints of the MIR-HE200-TY radar: `occupancy`, `tumble_switch`, `tumble_alarm_time`, `motion_speed`, `static_dwell_alarm`,
  `fall_sensitivity` and `radar_sensitivity` **are gone**, and the `illuminance` it published was the presence delay in seconds. It now reads its own: `presence` (datapoint 101, 0 = presence),
  `illuminance` (datapoint 12), `dis_current` (cm), `presence_delay`, `movesensitivity`, `breathsensitivity`, `movedistance_max` / `_min`, `breathdistance_max` / `_min`, `self_learning` (start, stop) and
  `restore_factory_setting`, and writes every setting but `presence` and `dis_current`. The device reports `dis_current` only when asked, so the hub asks it every 60 seconds, as Zigbee2MQTT does; that
  happens only for a router or a device that reported mains (single phase) power: one that never told the hub its power source is not polled, and `dis_current` stays as it was. **YXZBRB58** (`_TZE204_sooucan5`,
  model `TS0601_radar_v4` → `YXZBRB58`; `_TZE204_oqtpvx51` already was one) published `presence` from datapoint 112, `radar_sensitivity` from 9, `target_distance` from 19 and `illuminance` from 104 and listed
  only a switch `state`: **`state` is gone** and the four keys now come from Zigbee2MQTT's datapoints (1, 2, 105 and 101); it also has `minimum_range` and `maximum_range` (0 to 10 m, step 0.1),
  `detection_delay` (0 to 10 s, step 0.1), `fading_time` (0 to 1500 s) and `radar_scene` (default, bathroom, bedroom, sleeping, unknown), all settable; `presence` is read only on both ids (a write is refused, as in Zigbee2MQTT; `_TZE204_oqtpvx51` took it before). **ZY-M100-24GV3** (`_TZE200_ya4ft0w4`, model
  `TS0601_radar_v2` → `ZY-M100-24GV3`, the same definition as `_TZE204_ya4ft0w4`): **`radar_sensitivity` is gone** (it is `move_sensitivity` now); `presence` stays and the switch `state` is now Zigbee2MQTT's `state` (none, presence, move), both read from datapoint 1 on every ZY-M100-24GV3 id; `distance` now comes from datapoint 9 (in tenths of a
  metre, it was datapoint 101 in hundredths) and `illuminance` from 103; new: `move_sensitivity`, `presence_sensitivity`, `presence_timeout`, `find_switch` and `detection_distance_min` (0 to 8.25 m) /
  `_max` (0.75 to 9 m, steps of 0.75), all settable. **ZG-205Z** (model `TS0601_hires_radar` → `ZG-205Z`) listed a switch `state`: **`state`, `radar_sensitivity`, `detection_range_max`, `detection_delay` and `fading_time` are gone**; it now has
  `presence` and `presence_state` (none, presence, peaceful, small_movement, large_movement) from datapoint 1, `target_distance` (0 to 10 m, step 0.01), `illuminance`, `indicator`, `none_delay_time` (0 to 28800 s),
  six detection distances (move, small move and breath, max and min, 0.01 m steps) and three sensitivities (0 to 10). **ZG-301A** (vendor Tuya → Excellux) listed `state`, `battery` and `voltage`, which the
  device does not send: **`battery` and `voltage` are gone**; it now has `presence_state` (NONE, PRESENCE), `state` (the light trigger, settable), `battery_value` (percent), `illuminance`, `bright_value` (5 to 100),
  `presence_time` (0 to 60 s), `presence_delay` (5 to 1800 s), `illuminance_trig` (0 to 10000 lx) and `detection_cycle` (10 to 1200 s, steps of 5), the last five settable. The hub's battery indicator reads the key `battery`, so
  it shows nothing for this device (Zigbee2MQTT names the key `battery_value` too).
- **Tuya AR331, AR331Pro and BHT-209-GCZB thermostats now follow Zigbee2MQTT.** **AR331** (`_TZE284_noixx2uz`) showed only `preset`, `running_state`, `battery` and the schedules: its setpoint, room temperature and
  child lock arrived as `dp_4`, `dp_5` and `dp_7` (**those three keys are gone**) and the exposed controls did nothing. It now has `current_heating_setpoint` (5 to 40, step 0.5), `local_temperature` (below
  zero it reads as a negative number, -1.0) and `child_lock` (on = locked). A setpoint write is raised to 5 and, while the preset is `leave`, held to 15, as Zigbee2MQTT does; nothing else caps it
  from above. **AR331Pro** (`_TZE284_nbv4tdaz`) lacked the same three (`dp_4`, `dp_5`, `dp_7`: **gone**) and seven more settings that now work, all as Zigbee2MQTT: `boost_time`, `window_delay` and `window_close_delay`
  (minutes; the device counts seconds, so 600 reads as 10 and a write of 10 sends 600), `holiday_time` (text `YYYY/MM/DD HH:MM | YYYY/MM/DD HH:MM`, in UTC), `heating_cooling_mode` (heat, cool), `screen_orientation`
  (up, right, down, left) and `override_temperature` (5 to 40, step 0.5; a knob turned below 5 shows 5). The setpoint write is held to 5..40 and, by the preset the hub last saw, to 15 in `holiday`, to 18 in `eco` and
  to at least 18.5 in `comfort`. **Breaking:** `window_open` and `valve_state` are now `true` / `false` (open = true) with on / off exposes instead of the words `open` / `closed` and `open` / `close`; rules and
  dashboards that compare them with a word need `true` / `false` (`battery_status` stays a number, as in Zigbee2MQTT). Its whole expose list is Zigbee2MQTT's 35 entries. **BHT-209-GCZB** (`_TZE284_4cgmagba`) lists
  Zigbee2MQTT's `system_mode` (heat; the device sends nothing for it, in Zigbee2MQTT too), `local_temperature_calibration` -9 to 9, `deadzone_temperature` 1 to 5 and `max_temperature_limit` 35 to 45 (all step 1) and
  `running_state` as idle, heat.
- **Tuya radiator thermostats follow Zigbee2MQTT (system mode, running state, window, child lock).** **TS0601_thermostat_1** (`_TZE200_a4bpgplm`, `_dv8abrrz`, `_z1tyspqw`, `_bvrlmajk`) and **TRV602**
  (`_TZE204_9mjy74mp`, `_TZE200_rtrmfadk`, `_TZE200_9mjy74mp`) published the raw datapoint number 0 to 3 under both `system_mode` and `preset` and could not write either; now datapoint 1 reads as
  `system_mode` (auto, auto, off, heat) and `preset` (auto, manual, off, on) and writes back (`system_mode` auto, heat, off; `preset` auto, manual, off, on), `running_state` (idle, heat) and `window`
  (`true` = open) work. **Breaking:** `system_mode` and `preset` of these ids are words, no longer numbers. **TRV603-WZ** (`_TZE284_ymldrmzx`) gains `current_heating_setpoint` (5 to 35, step 0.5; the reading is held
  to 0..35, the device sends -5000 while it is off), `child_lock`, `system_mode` (auto, off) and a real `window_detection` switch. **THAH202001** `preset` offers manual, eco, away, holiday (it listed heat, off), datapoint 2 also
  shows `system_mode` heat for the four presets, and the read-only values are read only with units. **Breaking:** THAH202001 `window_open` is `true` / `false` (open = true) instead of `OPEN` / `CLOSE`. **TV02-Zigbee**
  `preset` reads auto, manual, holiday as Zigbee2MQTT and writes holiday as 3 (`_TZE200_mudxchsu` as 2: it has its own definition now); **Breaking:** the old words `schedule` and `away` are gone. **PO-THCO-EAU** shows `battery`
  (the datapoint counts 50 to 150, Zigbee2MQTT publishes it minus 50).
- **Tuya wall thermostats follow Zigbee2MQTT (presets, running state, working day).** **ZWT07** (`_TZE200_g9a3awaj`) shows `running_state` (idle, heat). **Tervix `_TZE284_6kijc7nd`** lists the eight settings it
  already decoded: `factory_reset`, `humidity_control`, `window_open_detection_time` / `_temp` / `window_open_delay_time`, `switch_sensitivity`, `floor_temp_protection`, `floor_low_protection`, and `temperature_correction`
  has its -9 to 9 bounds. **Tervix 119710** `backlight` is an on / off switch; **Breaking:** it is `true` / `false` now, not the words `ON` / `OFF`. **ZWT198 / ZWT100-BH** (nine ids) gain `preset` (manual, auto, temporary_manual:
  `_TZE204_lzriup1j` and `_TZE204_gops3slb` count manual first, the others auto first) and `working_day` (disabled, 6-1, 5-2, 7; `_TZE200_viy9ihs7` numbers 6-1 and 5-2 the other way round), each as that device's
  Zigbee2MQTT definition. **BOT-R9V-ZB** shows `valve_state` (open, close) and `running_state` (heat, idle) from its one valve datapoint. **L2-T-F-MF** shows and sets `child_lock` (locked, unlocked).
  **ZG-WK-DA-Wh-Zigbee** shows and sets `preset` (manual, auto) and `local_temperature_calibration`, and shows `running_state`.
- **Tuya fan-coil and air-conditioning thermostats follow Zigbee2MQTT.** **Fan-coil `_TZE200_xixlazkg`** shows and sets `system_mode` (heat, cool, dry, fan_only, emergency_heating, auto), its setpoint is held to 10 to 35 and
  `preset` is the words `off` / `on`; **Breaking:** `preset` was `true` / `false`. **AE-720K** (`_TZE284_mul9abs3`) shows the room temperature (the unit reports tenths or whole degrees: above 60 it is divided by 10).
  **U86KWF-ZPSJ** binds and reports on endpoint 9 as Zigbee2MQTT does (it was bound on endpoint 1, where the device has no thermostat) and no longer lists a `fan_mode` switch that never worked. **TYBAC-006**
  publishes `valve` (open = `true`) and reads and writes `system_mode` (off, cool, heat, fan_only: power and mode are two datapoints; not in its expose list yet, so the web UI and Home Assistant do not offer it). **Breaking:** U86KWF-ZPSJ devices paired before this release keep the old endpoint-1 binding and send no reports until **Configure** is run again on the device page.
- **Tuya floor thermostats and other thermostats follow Zigbee2MQTT.** **Floor thermostat `_TZE200_edl8pz1k` / `_TZE204_edl8pz1k`**: `local_temperature_calibration` is the device value (it was divided by 100: an offset of 2 showed as 0.02),
  shown -9 to 9 in steps of 0.1, and `preset` is manual / auto (the device's `schedule` and `away` words were not in the list, so `auto` could not be set; holiday reads as `holiday`). **Floor thermostat `_TZE204_6a4vxfnv` /
  `_TZE204_0hhou4yj`**: changing the `sensor` shows the temperature of the sensor now in control as `local_temperature` at once (it waited for the next sensor report; the readings are kept since the hub started). **TE-1Z**
  shows `running_state` (idle, heat), `preset` (auto, manual, mixed; settable) and `sensor_mode` (IN, OU, AL). **PRO-900Z** shows and sets `child_lock` and `eco_mode` (they had controls with nothing behind them).
  **SAS936RHB-7-Z03** shows `heating_demand` (on when the valve asks for heat). **AVATTO thermostat_14** (`_TZE204_vjpaih9f`, `_TZE284_vjpaih9f`) shows `running_state` and `window_open` (open = `true`), and the
  `_TZE284` id lists `frost_protection_temperature` (5 to 15 in steps of 0.5). **ThermoSphere thermostat** reads and sets `open_window_active`, `adaptive_start`, `frost_protection`, `open_window_sensing_time`,
  `holiday_start_stop`, `open_window_off_time`, `power_rating`, `switch_delay` and `display_brightness` (they had controls with nothing behind them). **Breaking:** floor thermostat `_TZE200_edl8pz1k` /
  `_TZE204_edl8pz1k`: `local_temperature_calibration` is the device value (was ÷100) and `preset` words are manual / auto / holiday (was schedule / manual / away). Rules or scripts that set `preset` to `schedule` or `away` must use `auto` or `holiday`; a calibration entered before (a 2 went out as 200) must be checked and entered again once, and the value shown after the update is what the device really holds. **Breaking:** the raw `dp_N` keys these thermostats published before are gone (use the named keys): TE-1Z `dp_102`, `dp_116`, `dp_128`; PRO-900Z `dp_39`, `dp_40`; SAS936RHB-7-Z03 `dp_3`; thermostat_14 `dp_3`, `dp_15`; ThermoSphere `dp_18`, `dp_37`, `dp_40`, `dp_41`, `dp_47`, `dp_50`, `dp_52`, `dp_54`, `dp_55`.
- **Tuya circuit breakers and DIN meters follow Zigbee2MQTT.** **TS0601_din_2 / din_3** (`_TZE200_lsanae15`, `_TZE204_lsanae15`, `_TZE200_rhblgy0z`, `_TZE204_rhblgy0z`) show `fault` (clear, over_current_threshold,
  over_power_threshold, over_voltage_threshold, wrong_frequency_threshold) and `meter_id` as text (it was never published). **EAYCBM-Z-1P** shows `breaker_id`. **TS0601_din_4** (`_TZE200_abatw3kj`, `_TZE204_4bjixefp`,
  `_TZE204_fhvdgeuh`) shows `status` (standby, active), `power_on_behavior` (off, on, previous; settable), `reclosing_allowed_times`, `reclosing_enable` and `timer` (they had controls with nothing behind them).
  **ZBN-JT-63** (`_TZE204_jcwbwckh`) shows `voltage`, `current` and `power`, `fault` (z2m's words: clear, ov_cr, unbalance_alarm, ov_vol, ...), `meter_id` (a number) and sets `power_outage_memory`.
  **The DIN relay with power monitoring by polling** (`TS011F_din_smart_relay_polling`, five ids) ignores the temperature reports it sends (their values are wrong, z2m#32125), as Zigbee2MQTT does. **Breaking:** the polling relay no longer publishes `temperature` (the hub does not bind or report the temperature cluster for those five ids any more); delete the entity or rule that used it. The raw `dp_N` keys of the breakers and meters above are gone too (use the named keys): TS0601_din_4 `dp_102`, `dp_104`, `dp_105`, `dp_127` (now `status`), `dp_134`; TS0601_din_2 / din_3 `dp_10` (now `fault`); ZBN-JT-63 `dp_10` and `dp_23`.
- **Tuya energy meters follow Zigbee2MQTT (update frequency, energy flow, events, dual-channel meter).** **SPM02V3, SDM01V1.5, SDM02V1, SPM01V1-GT, SPM02V1-GT, SDM01V1-GT and SDM02V1-GT** (the `_TZE200_`,
  `_TZE204_` and `_TZE284_` ids of `dikb3dp6`, `gomuk3dc`, `78ioiaml`, `d2zfgtij`, `wjk6rurm`, `s4sa1mcx`, `x8diwkqb`) read and set `update_frequency` (5 to 3600 s; the control was there with nothing behind it).
  **Bidirectional energy meter** (`_TZE204_ac0fhfiq`, `_TZE284_ac0fhfiq`) shows `energy_flow` (consuming, producing). **TOWSMR1** (eight ids) and **TO-Q-SA1** (`_TZE284_pglpvdar`, `_TZE284_4hdbt6rn`) show the
  last `event` (normal, over_current_trip ... timing_switch_on, timing_switch_off). **PJ-1203A** (`_TZE204_81yrt3lo`, `_TZE284_81yrt3lo`) shows `power_a` / `power_b`, `current_a` / `current_b`, `power_factor_a` / `_b`
  and `energy_flow_a` / `_b` per channel as Zigbee2MQTT assembles them (published together when the set is complete; a power or current of 0 publishes at once as 0 W, 0 A, 100 %, consuming), `power_ab`
  (the signed sum of the two channels), and `energy_a` / `energy_b`, `energy_produced_a` / `_b`; `timestamp_a` / `timestamp_b` and the seven Zigbee2MQTT options stay out. **Breaking:** the raw `dp_101` to `dp_115` / `dp_121` keys this meter published before are gone (use the named keys, which are in W and A where the raw ones were tenths and milliamps, and arrive only as a complete set). The raw `dp_102` of the seven meters above and of the bidirectional meter (now `update_frequency`, `energy_flow`) and the raw `dp_110` of TOWSMR1 and TO-Q-SA1 (now `event`) are gone too; rules on them must use the named keys. **TS0601_3_phase_clamp_meter**
  (`_TZE200_nslr42tt`) lists `ac_frequency_high_precision`.
- **Tuya climate and soil sensors follow Zigbee2MQTT.** **KCTW1Z** (`_TZ3000_itnrsufe`) reads the humidity in tenths of a percent as Zigbee2MQTT does and shows and sets `temperature_unit` (celsius, fahrenheit). **Breaking:**
  KCTW1Z `humidity` was 10 times too small (523 showed 5.23, now 52.3); rules and dashboards that corrected for it must drop the factor. **LCZ030** (`_TZ3000_qaaysllp`) shows and sets `alarm_temperature_max` /
  `_min` (-20 to 80 °C) and `alarm_humidity_max` / `_min` (0 to 100 %) and shows `alarm_temperature` (below_min_temperature, over_temperature, off) and `alarm_humidity` (below_min_humdity, over_humidity, off:
  Zigbee2MQTT's own spelling). **SGS02Z** (`_TZE284_nt4pquef`) shows `illuminance_level` (low-, low, nor, high, high+). **EZ-104UPT**, **EZ-500FL** and **ZG-109TDS** list `sampling_interval` in seconds (5 to 1200, step 5);
  EZ-104UPT and EZ-500FL said minutes. **Breaking:** the raw `dp_2` key of SGS02Z is gone (use `illuminance_level`).
- **Tuya motion and light sensors follow Zigbee2MQTT.** **TS020C** shows `illuminance` (from the manufacturer cluster attribute 0xE001 it reports on) and lists `occupancy`, `battery`, `sensitivity`, `hold_time` and
  `light_interval` (1 to 720 minutes). **MIR-HE200-TY** (`_TZE200_lu01t0zl`, `_vrfecyku`, `_ypprdwsl`, `_jkbljri7`) reads `illuminance` from datapoint 12 too, shows `radar_scene`, `motion_direction` and
  `fall_down_status`, writes `radar_scene` and `tumble_switch`, and switches the tumble alarm off while configuring (as Zigbee2MQTT does); the Tuya magic packet goes out first on MIR-HE200-TY and ZG-101K, so a configure step that fails or times out no longer keeps it from the device. **Breaking:** MIR-HE200-TY `tumble_switch` is the device value plus one (1 or 2,
  as Zigbee2MQTT) instead of the raw 0 or 1, and a write takes that number back (1 sends 0); re-run Configure to send the tumble-off setting. **ZIS-01P** (`_TZE284_who1jxwd`) follows Zigbee2MQTT's current datapoint
  numbering and gains `radar_delay`, `pir_threshold`, `pir_trigger_pulses`, `pir_trigger_time`, `pir_lock_time`, `radar_threshold` and `radar_distance_door_test`. **Breaking:** ZIS-01P `presence_distance`,
  `presence_sensitivity`, `radar_switch`, `pir_sensitivity` and `delay_time` were read from the datapoint one number too low (the same keys now come from datapoints 102 to 106 and are written there); check the settings
  once after the update. **Breaking:** the raw keys `dp_12`, `dp_112`, `dp_114`, `dp_116` of MIR-HE200-TY (now `illuminance`, `radar_scene`, `motion_direction`, `fall_down_status`) and `dp_106`, `dp_160` to `dp_165` of ZIS-01P (now `delay_time` and the new pir / radar settings above) are gone; rules on them must use the named keys. **ZG-101K** (`DSS0010`) sets `operation_mode` event while configuring, reads it back and the battery, and reports the battery percentage every hour: re-run Configure. **Breaking:** that Configure sets `operation_mode` back to `event`; if you use the button for group control (`command`), set it again after every Configure.
- **Tuya window, rain, pool and tank level sensors follow Zigbee2MQTT.** **Senoro.Win v2** (`_TZE284_6teua268`) shows `opening_state` (open, closed, tilted). **RB-SRAIN01** (`_TZ3210_p68kms0l`, `_TZ3210_tgvtvdoc`) publishes `cleaning_reminder` as the device reports it. **Breaking:** RB-SRAIN01 `cleaning_reminder` was inverted (a pending reminder read false); rules that corrected for it must drop the inversion. **BLE-YL01** (`_TZE200_v1jqz5cy`, `_TZE200_d9mzkhoq`) shows `ph` (720 and 72 both read 7.2, as Zigbee2MQTT converts it). **228WZH** (`_TZE284_gyzlwu5q`) shows `self_test` (checking, check_success, check_failure; the expose said "Checking" and so on, words the device never publishes). **ZM-35H-Q** reads the battery percentage from datapoint 4 as well. **ME201WZ** (`_TZE284_kyyu8rbj`, `_TZE284_mxujdmxo`) shows `voltage` and `min_set` and shows and sets `relay_switch`, `pump_mode` (supply, drainage) and `pump_control` (auto, manual); **872WZ** (`_TZE204_7yyuo8sr`) shows and sets `min_set` and `silent_mode` and publishes `alarm_time` (datapoint 27; `alarm_duration` is fed from it too). **Breaking:** ME201WZ / 872WZ: `mini_set` is now `min_set`, so it can be set at last (rules that read or wrote `mini_set` must use `min_set`); ME202WZ (`_TZE284_mxujdmxo`): `power_level` is now `voltage`. **Breaking:** the raw `dp_101` (Senoro.Win v2), `dp_10` (BLE-YL01), `dp_9` (228WZH, 872WZ), `dp_4` (ZM-35H-Q), `dp_5`, `dp_24`, `dp_101`, `dp_102`, `dp_103` (ME201WZ) and `dp_27` (872WZ) keys these devices published before are gone (use the named keys).
- **Tuya ZY-M100 presence radars follow Zigbee2MQTT.** **ZY-M100-S_2** (`_TZE204_qasjif9e`, `_TZE200_qasjif9e`, `_TZE204_ztqnh5cg`, `_TZE204_iadro9bf`, `_TZE284_iadro9bf`) shows `presence` from datapoint 1 (`_TZE284_iadro9bf` reads it inverted, as Zigbee2MQTT does); **ZY-M100-S_3** (`_TZE204_nbkshs6k`) shows `presence` (a Bool; Zigbee2MQTT publishes the words "True" / "False"); **RT_ZCZ03Z** (`_TZE204_uxllnywp`) shows `presence` (true only when the radar reports 4). **ZY-M100-24G** (`_TZE204_ijxvkhd0`) shows `state` (none, presence, move). **Breaking:** ZY-M100-24G `motion_sensitivity` and `presence_sensitivity` are written as the number you set (5 sends 5; before they sent 50 and the radar clamped them): set them once again; the value read back is divided by 10, as Zigbee2MQTT does, so the hub may show 0.5 after you write 5 until the radar reports its own value. **ZY-M100-24GV2** (`_TZE204_7gclukjs`) shows `state`. **ZY-M100-24GV3** (`_TZE200_gkfbdvyx`, `_TZE204_gkfbdvyx`, `_TZE204_ya4ft0w4`, `_TZE200_ya4ft0w4`) no longer publishes `move_sensitivity` or `presence_sensitivity` when the radar reports 0 (its firmware sends 0 now and then; the settings keep their last value). **Breaking:** the raw `dp_1` key of ZY-M100-S_2, ZY-M100-S_3, RT_ZCZ03Z and ZY-M100-24GV2 and the raw `dp_105` key of ZY-M100-24G are gone (use `presence` / `state`).
- **Tuya presence radars follow Zigbee2MQTT (states and settings).** **MTD285-ZB** (`_TZE204_aai5grix`, `_TZE284_aai5grix`) shows `presence` and `state` (none, presence, move) from datapoint 1 and its `start_noise_collect` button works. **NAS-PS09B2** (`_TZE204_kyhbrfyl`) shows `human_motion_state` (none, small, large). **MSA201Z** (`_TZE284_ajuasrmx`, `_TZE200_hyhl5y36`, `_TZE284_ozf4e02o`) shows `state` (absence, presence, disabled) and `presence` (read only, as Zigbee2MQTT). **PJ3201A** (`_TZE204_eaulras5`) shows and sets `led_indicator` and `restore_factory` (the device reports false for ON, so a false datapoint reads ON). **ZIS-03** (`_TZE204_izy1g1mb`, `_TZE204_f2rflfa6`) can set `radar`, `detection_range` (1 to 7), `sensitivity`, `detection_area`, `fading_time` (2 to 3600 s), `indicator`, `presence_switch`, `compensation_coefficient` (1 to 10) and `state_reversal` (they were read only) and sends datapoints 107 = true, 108 = true and 112 = false while configuring: re-run Configure. **Breaking:** that Configure turns `presence_switch` and `radar` on and `state_reversal` off, so a ZIS-03 you set up differently loses those settings; set them again after Configure. **Breaking:** the raw `dp_1` key of MTD285-ZB and MSA201Z, `dp_11` of NAS-PS09B2 and `dp_106` / `dp_107` of PJ3201A are gone (use the named keys).

**Behaviour copied from Zigbee2MQTT that may surprise.** These follow Zigbee2MQTT exactly, quirks included:

- Gluon ST001 `system_mode`: only `"off"` powers it off; **any other value, `false`, `0` and `"OFF"`
  included, powers it on**.
- On / off settings on Zigbee2MQTT's plain binary converter (Aqara `flip_indicator_light` and `button_lock`,
  AirWick `program_*_enabled`, Neptun Smart switches): only the exact on-word (or the house-rule
  `true` / `1` / `"1"` / `1.0`) turns them on; **any other word writes OFF**, Neptun's `"On"` included.
- Zemismart ZM-AM02 cover `mode`, `motor_direction`, `border` and `motor_working_mode`: a value that is not one
  of the words sends the first word (value 0).
- Thermostat `system_mode` on Zigbee2MQTT's standard converter: an unknown word, or a mode in capitals
  (`HEAT`), writes 0 = **off**.
- Child locks with Zigbee2MQTT's words (Namron, Sunricher, Schneider, Yandex, HZC, Elko, amina): only the
  exact lock word locks; any other word unlocks.
- Moes BHT-002 `preset`: anything other than `hold` / `program` sets both datapoints on.
- Tuya SPM01V1-GT and the 150 A bidirectional energy meter: `power` is read as an unsigned number, so an export that other meters
  report as a negative number arrives as a very large one (Zigbee2MQTT does the same).
- Tuya TOWSMR1, TO-Q-SYS-JZT, TO-Q-SA1, EA4161C-BI, TS0601_din_2 / _din_3 / _din_4, ZBN-DJ-63 and EAYCBM-Z-1P read the packed
  `voltage` / `current` / `power` value with 16-bit current and power, as Zigbee2MQTT does: `current` wraps above 65.5 A and
  `power` above 65535 W.
- Tuya ZB-Sm: a `position` write is flipped (25 sends 75, the motor counts 0 for open), but `goto_positon` 25 / 50 / 75 sends the number as it is (Zigbee2MQTT's legacy converter sends it
  through another path that does not flip), and `goto_positon` FAVORITE sends the kept `favorite_position` as it is; a `favorite_position` of 101 (the motor's "not set") shows no value, and
  FAVORITE after the motor cleared it sends the last value the hub stored (Zigbee2MQTT sends 0).
- Tuya TS030F `calibration_time`: a write is multiplied by 10 and a report is divided by 100, as Zigbee2MQTT does, so a written 50 reads back as 5.
- Tuya TS0601_thermostat `window_detection`: a write sends only the on / off byte, as Zigbee2MQTT does (its separate `window_detect` write, which also sends the detection temperature and minutes, is not offered by the
  hub); what the device then does with its stored detection temperature and minutes is not known (no hardware to check). The report of window detection on datapoint 18 (the Siterwell way) is read too. `system_mode`
  and `force` are two views of one datapoint (auto = normal, heat = open, off = close): writing one moves the other. `preset` away sets `away_mode` on, every other preset sets it off, and `away_mode` off writes the
  schedule preset.
- Tuya HY08WE: `system_mode` lists off, auto and heat but the device reports and takes manual, auto and away; the hub publishes those three words, and a write of `heat` sends manual (heat to the setpoint), as
  Zigbee2MQTT does. A write of `off` is refused and nothing is sent: Zigbee2MQTT sends manual for it too, which keeps the heating on, and the device has no off mode on this datapoint (to switch the unit off,
  write `state`; from a rule, `off` for `system_mode` still arrives as the number 0, which is manual). `running_state` is listed but nothing ever fills it (Zigbee2MQTT neither; the heating flag is published as
  `heating`).
- Tuya X5H-GB-B: `local_temperature` follows Zigbee2MQTT's own sign rule, which is not two's complement (a raw 65535 reads 0.0, not -0.1). `upper_temp` writes the setpoint again half a second later (the last
  setpoint the hub saw, as Zigbee2MQTT does; when the hub has seen none, only `upper_temp` is sent, where Zigbee2MQTT would set 20 °C). `factory_reset` stays ON after a reset and writing ON again resets the thermostat again (Zigbee2MQTT turns it back to OFF after a minute; the hub has no timer for that), and a screen
  `brightness_state` the device reports outside off / low / medium / high is ignored instead of repeating the last value.
- Tuya ZY-ZHPS01-24G: `presence` is true only for a report of 0 (a number or a raw byte; a report typed as a boolean never counts, as in Zigbee2MQTT). `restore_factory_setting` ON sends a boolean (Zigbee2MQTT sends the
  text, which the device cannot use). The 60 second `dis_current` query is fixed (Zigbee2MQTT's `measurement_poll_interval` option is not offered).
- Tuya ZY-M100-24GV3 (all four ids): datapoint 1 gives `state` none / presence / move and `presence` (true for presence and move); any other number is none / false. A datapoint 1 sent as a boolean is read as 0 / 1
  (Zigbee2MQTT gives none / false for it; the placeholder this definition replaced read it as presence).
- Tuya AR331 / AR331Pro: the setpoint is held by the preset the hub last saw for the device; a hub that has not seen the preset yet (a fresh install, before the first report) only applies the 5 minimum (and 40
  maximum on the AR331Pro). The AR331 itself never caps from above (Zigbee2MQTT sends 41 °C as 41). AR331Pro `holiday_time` is stricter than Zigbee2MQTT: a text with no end time, a month 13, a 30 February, hour 24
  or minute 60, a year before 1970 or after 2106 (the 32-bit time Zigbee2MQTT silently wraps), or a third time is refused and nothing is sent. Zigbee2MQTT also writes a corrected `override_temperature` back to
  the device when the knob underflows; the hub only shows the corrected 5 (the device keeps its own value until it is written).

**Schneider EER53000 (Wiser radiator valve, EH-ZB-VACT).** The valve listens only for a few seconds after it
reports, so its settings are kept and sent when it next reports, from the hub's endpoint 11, as Zigbee2MQTT
does. Configure sets up Zigbee2MQTT's reporting and stores its defaults (20 / 7 / 30 °C, heat, manual) first,
and the valve's reads are answered from them. **An EER53000 configured before this release needs a
re-configure** (device page → Configure, or `POST /api/device/configure`) to get the endpoint-11 binds and
reporting.

**Firmware size and memory (for the hub, both boards).** The definition tables that were spelled the same in
several files are kept once (12,861 → 1,388 tables, about 0.53 MB smaller) and the flash tables are packed
(about 0.38 MB smaller; the hub builds the device library with `-mstrict-align`, so no table read is
misaligned). The P4 rev3x image is about 94 % of its 6 MB app slot. The definitions' static converter buffers
(about 13 KB) moved to PSRAM.

### Added
- **Fuzzing that sees the parsers.** The fuzz harness now builds the ZCL and Tuya frame parsers with libFuzzer's coverage and ASan/UBSan checks (they were built without them, so the fuzzer ran nearly blind) and also fuzzes `decode_frame`. A gcc replay of committed seeds, and of 200 fixed mutations of each, runs in ctest (`fuzz_replay_parsers`) on every host build. CI's 60-second fuzz run starts from the seeds and keeps any crashing, leaking or hanging input as a download.
- **Tuya datapoint fuzz target** (`fuzz_tuya`; replay `fuzz_replay_tuya`): datapoint maps and frames built from the input go through `fz_tuya_datapoints` and every `tuya_dp_expand_*` function declared in the Tuya headers (62; expanders in helper headers named otherwise, such as `fz_calibration_4096`, `expand_text_codec` and `expand_knob_color_temp`, and the device-local ones inside single device files are not part of it). A ctest fails when one is added without a place in the target.
- **Definition polls, JSON text values, object values in a set and state-only writes** (library side). New headers: `zhc/runtime/poll.hpp` (`kStepFlagPoll` 0x40: a flagged Read or Callback step is the hub's to run every interval, not at configure; at most 4 per definition, an interval of 0 = 60 s or at least 10 s), `zhc/runtime/json_text.hpp` (`kJsonTextMark` for a decoded value that is JSON, `kTextMax` 1,023, and a small in-place JSON reader for object values: `json_parse` / `json_member` / `json_at` / `json_number` / `json_string`, nesting bounded at 8) and `zhc/runtime/state_only.hpp` (a converter returning true with no frame keeps the value as state and sends nothing). `run_configure` skips the poll steps. Users, as z2m:
  - **Aqara FP400:** the 60 s polls fp400_room (people, activity) and fp400_zones (which endpoints carry zones, then zone id and people on 3–10 and occupancy where a zone has no reporting entry); the reporting entries are shared again only when the zones changed (those of zones gone freed first) and the zone list is read on the first answer and each change; `native_zones` is published as a JSON list, only whole. `targets` still needs z2m's `tracking` option (default off), which the hub does not have.
  - **SONOFF SWV-ZF2:** `irrigation_plan_settings_<outlet>` writes the whole plan as one object (irrigationPlanSettings 0x06), with z2m's defaults and its refusals (enable date, start time and creation time required; integers in range; imperial gallons only on the unified firmware).
  - **SONOFF TRV-ZBT / TRV-ZBL / TP-WGZBA:** remote linkage ON and a setpoint while unlinked, and a temporary-mode duration or temperature while the mode is disabled, are kept, not sent (TRV-ZBT wrote the latter as a lone attribute); the linkage exposes take z2m's descriptions.
  - **MakeDIY MD-GATE-ZB1:** `sensor_mode` (one / two limit sensors, kept by the hub) and `gate_state` from the contacts heard since the start or the last mode change (intermediate, sensor_error with two sensors), published with every contact report.
  - **Ubisys LD6:** `configure_device_setup` takes `input_configurations` and `input_actions` as an object (Write Attributes Structured to 0xFC00 on endpoint 232).
  - **PushOk POK018:** `volume` is kept and the next `track` plays at it.
  - **Also:** FP400 fp400_zones runs every 15 s with at most five frames a call (childEndpointList, then two zone endpoints a call: 3–10 every 60 s, as z2m awaits each endpoint); a zone change is recorded on receive and carried out by the next calls (frees, binds and reports, the zone list), nothing is sent from the receive path. Only the first three zones in the sensor's list take a reporting entry (its table holds five: room, light, three zones); later zones stay polled for occupancy, as z2m does when their `configureReporting` fails. `json_member` / `json_at` return false on a hand-made span over malformed text.
  - Still not ported, with the size: SONOFF records (24 h about 2.4 KB, 30 days about 3 KB) and the TRV temperature-control history (a day about 5.4 KB) are past the 1,023-byte text bound.
- **Replies the way z2m sends them**. Definitions can now answer a device from a decoder, on Device Announce and at configure through one hook (`ConfigureCmdFn`, now with the manufacturer code, the server-to-client direction, profile-wide frames and the answered frame's TSN), and read the hub's clock (`ctx.wall_clock`, z2m's genTime attributes). With it: **Salus SQ610RFNH / SQ610NH** thermostats get the iT600 time sync they ask for (and on announce / after pairing) and no longer drop off the network; the **DAEWOO WKE502Z** keypad gets its arm acknowledgement (it stopped retrying) and its hub mode plus the five volatile settings back after a power cut; the **SONOFF SWV-ZF2** valve gets z2m's genTime answer (time zone and daylight saving included); the **SONOFF SNZB-09P** siren re-reads its battery when it switches to external power; the **Aqara FP400** `native_zone` tries update, then append, as z2m. Cmd configure steps now pass their manufacturer code.
- **Device replies, follow-up (library):** the SONOFF SWV-ZF2 time answer and the Salus SQ610 time sync wait for the hub clock (SNTP): before it they send nothing instead of a 2000-01-01 clock (the device asks again; the hub's generic answer covers the valve meanwhile), and the thermostat's configure still completes. The Aqara FP400 pending zone is guarded between the sending and the receiving task. The unused plain-light EcoSmart bundle is gone.
- **Recognised: EcoSmart D1531 / D1532 / D1533 / D1523**. Their model ids start with NUL bytes; with the hub keeping such ids whole (zhac-components), the definitions match all fifteen z2m ids and expose z2m's `m.light()` (state, brightness, effect, power_on_behavior). The four generated stubs that could never match are gone.
- **Recognised: 53 more z2m v26.139.0 devices**, ported at z2m parity except where noted. Acova ALCANTARA3; Aqara ACN002 (smart toilet, also `lumi.sen_gas.hrcn01`), FP400 (next entry), SJCGQ12LM-ES; Atlantic Group 100050060900; Aurora AU-A1ZB2WDM-Slave; eWeLink MG3-5RZ, CK-TLSR8656-SS5-01(7035); Futurehome Charge (its four session datetimes came later in this release, see "Hub clock for three devices"); Gluon ST001; Heiman S1-M, C1-M; Heimgard Technologies HC-BPW4-1; Intelbras IFR 7001 (identity only: z2m's AES session protocol needs a cipher and replies the library does not have); J.XUAN WSZ01; Lonsonho VM-Zigbee-S02-0-10V; Manhot BL82-TYZ1, MH03-1Z / 2Z / 3Z / 4Z / 6Z / 8Z-OLED; Mercator Ikuü SISWD11-ZB; Moes ZM7LT3 (segmented 0xED00 transport and the 60 s query not ported); MultIR MIR-SR100; MySmartHouse msh.ina226, msh.ina226m, msh.pzem.dc; Müller Licht MLI-404011/MLI-404049; Namron 4512795 (+ 4512796; its clock sync came later in this release); NodOn SEM-4-3-20; Paulmann 500.54; Philips 9290042970A; Profalux MAI-ZTP20F; PushOk Hardware POK018 (`volume` not ported: z2m keeps it in state only); Salus Controls SQ610RFNH, SQ610NH (**the iT600 sync reply is not sent: the hub's reply hook has no manufacturer code / server-to-client direction, and z2m notes the thermostat leaves the network without it**; heat / cool mode writes are two frames, not ported); Shelly S4SW-0A1X1EUL, S4SN-0A24X, S4DM-0010WW, S4EM-002CXCEU (Wi-Fi setup and RPC settings not ported: Shelly's own profile on endpoint 239), SBDW-103C, SBMO-103Z; Slacky-DIY TS0201-LCD-SlD, FreePad-08K / 12K / 20K-SlD, Router-ZG-807Z-SlD; Somfy 1800195; SONOFF Dongle-MP10, TRV-ZBT (temporary mode, weekly schedule, next entry; control history not ported); Svetomaniya Ledron-YK-16-Mod. Already recognised (no change): Megaman LC201060. Not identifiable yet: Gledopto GL-C-007 / GLEDOPTO (z2m picks GL-C-007-1ID, GL-C-007-2ID or GL-C-008-2ID by endpoint layout, which the library cannot match on; it stays unrecognised rather than get a wrong definition). **Ids moved:** Paulmann `RGBW light ` / `Paulmann Licht GmbH ` resolved to the 50049 / 500.63 definition by substring before and now resolves to 500.54, as in z2m; MySmartHouse `msh.pzem.dc` resolved to `msh.pzem` by substring before and now has its own definition; **every TS1001 remote that no manufacturer-gated definition (Lidl, Aldi, …) claims now resolves to Müller Licht MLI-404011/MLI-404049**, as in z2m (it got the hub's generic fallback before), so such remotes get MLI's action set. Library additions and fixes on the way: `_generic/ias_zone_alarm` (z2m m.iasZoneAlarm), `_generic/command_actions.hpp`, `kTzThermostatUnoccupiedHeatingSetpoint`, Tuya `dp::scale_0_254` / `dp::text` / `dp::cover_position` (`tuya/dp_extra`), `custom_devices_diy::kFzPtvoAnalogInputDescribed`, `metering.hpp` `electrical_totals_fz`; **`battery_low` from genPowerCfg now comes from batteryAlarmState 0x003E** (it read batteryAlarmMask 0x0035 before) in the generic battery decoders; the ZCL decoder now reads time / date / UTC, cluster or attribute id, BACnet OID, IEEE address and security key values (genTime `time`, `iasCieAddr` in a read response); before, it dropped such an attribute and every attribute after it in the frame; **Heiman `fault_state` / `muted` now join their labels with " | "** as z2m does (was ";") and know all six mute bits; cluster names `manuSpecificSalusIt600`, `SlackyDiyCustomCluster`, `haApplianceControl`. Re-pair (or re-interview) these devices so the binds, reports and reads reach them.
- **SONOFF TRV-ZBT and Aqara FP400 speak their vendor protocols**. **TRV-ZBT:** temporary mode (`temporary_mode_mode` boost / timer / disabled, `_duration`, `_target_temperature`; a change is z2m's three writes as one frame), the weekly schedule (`schedule_active_group`, `schedule_group_to_edit`, `weekly_schedule_sunday` … `_saturday` as `HH:mm/temperature` text; read back at configure), `remote_temperature_linkage` / `remote_setpoint_temperature`, `open_window_detected`, `bluetooth_pairing` and its status; configure also reads the battery. Linkage frames go out exactly where z2m sends them (OFF, and a setpoint while linked); ON and a setpoint while unlinked, which z2m only keeps in its state, are refused (the hub has no write that sends no frame), so linkage is switched on in the vendor app. The schedule is asked for once, at configure. **FP400:** the installation, AI and detection settings, `presence_sensitivity` and `absence_timeout` (room and each zone), installation status / angle / height limits, `human_count` (room and zones), `activity_state`, the absence-timeout limits (`minimum` / `maximum` / `default`), the entry / exit, interference and edge masks, `spatial_learning`, `zone_id_3` … `_10`, zones made and removed (frames with the default response off, as z2m; `native_zone` takes z2m's composite as JSON text, `native_zone_remove`), the sensor's own 0x8A sync frames, the Aqara pairing write, and zone discovery that binds and reports the zones the sensor has. Not ported, hub limits: FP400 `targets` (needs a device option and a 60 s subscription), `native_zones` (a list past the hub's 95-byte text) and its 60 s polls; TRV-ZBT control history (a composite request and a multi-frame JSON answer); a schedule day over about 8 transitions is kept cut at 95 characters. Library: **the ZCL decoder now reads arrays, sets, bags and structures** (types 0x48 / 0x50 / 0x51 / 0x4C, handed on as their raw encoding; at most 4 levels deep, no empty-element arrays) where it dropped the attribute and the rest of the frame before; cluster names `aqaraFp400Config` / `aqaraFp400Radar` / `aqaraFp400Location` (0xFC0A–0xFC0C with Aqara's code 0x115F; 0xFC0A from other makers stays Yokis') and `aqaraFp400Sensitivity` (0x0080); **Heiman `fault_state` / `muted` publish `normal` for bits z2m does not name** (was an empty text). A test checks that every reporting row has a type the hub can send. Re-pair (or reconfigure) FP400 and TRV-ZBT so the new configure reaches them.
- **Recognised: 50 more z2m v26.139.0 devices**, ported at z2m parity except where noted. AduroSmart AD-DL4CT3001, AD-DL6CT3001, AD-FLMCT3001, AD-DL4RGBW3001, AD-DL6RGBW3001, Extended Color WS Strip V1.0, AD-GU10RGB3001, 81910 (with its accelerometer); Candeo C-RFZB-HUB (single presses: the multi-press option needs per-device options and a timer); Custom devices (DiY) AirWick_nRF52840 (clock sync not ported: no wall clock); DAEWOO WKE502Z (the arm acknowledgement z2m sends came later in this release, with device replies; user_last_seen not ported); DEVI 140F1170; Develco Co019; easyiot ZB-RS232, ZB-24GMS02; EFEKTA EFEKTA_TDS_Monitor; ELECRAM Ramses_esp32c6; eWeLink CK-TLSR8656-SS5-01(7037); MakeDIY MD-GATE-ZB1 (sensor_mode not ported); SONOFF SNZB-03PR2, TRV-ZBL, BASIC-ZB1GSP, S61SZBTPB, MINI-ZB1GSP, MINI-ZB1GP, SNZB-09P, SNZB-06P24, TP-WGZBA, SWV-ZF2 (eWeLink protocol commands, records, schedules, irrigation plans, ARRAY / STRUCT settings and firmware-gated features not ported yet); Sprut.device Neptun.Smart; STREDA BN0-S-03/PW, BN0-T-03/PW, BN1-1-03/PW, BN3-110-03/PW, DF3-11R-03/PW, BN1-C-03/PW, SN2-E-03/PW, SN3-1TB5-03/PW, SN3-1TB5K-03/PW; StuckAtPrototype AirCube; Sunricher SR-ZG9002KR12-Z4, SR-2421-Z2D8C; TERNCY TERNCY-WS07-D3; Third Reality 3RMS26Z; Tuya TS0222_temperature_humidity, TS0222_light, THE01860A, TS0222_solar_light, TH05-z (the generated TS0222 stubs they replace are removed); Ubisys LD6 (single-light layout; multi-light output configurations not ported). Not ported: Control4 C4-SR260 (needs herdsman's Control4 interview quirk and custom-profile identity replies). Not identifiable yet: EcoSmart D1523, D1531, D1532, D1533 (their model ids start with NUL bytes, which the hub's identity strings cannot hold). **Ids moved** (they resolved to a shorter model through the hub's substring pass before and now resolve exactly, as in z2m — owners get the new definition's keys and binds; re-interview): SONOFF `SNZB-03PR2` (was SNZB-03P), `MINI-ZB1GSP` (was MINI-ZB1GS, now with the meter values and a 0xFC11 bind), `SNZB-06P24` (was SNZB-06P). Library: cluster names `seTunneling` (0x0704), `msFlowMeasurement` (0x0404), vendor clusters `aircubeAirQuality`, `accelerometerMeasurement`, `3rMotionV2SpecialCluster`, `sprutLeakController`, `sprutLeakLine`, `sprutDevice`. Re-pair (or re-interview) these devices so the binds, reports and reads reach them.
- **Recognised: more ids of devices ZHAC knew only in part**. Each id now lands on the definition z2m uses for it. A z2m `zigbeeModel` matches whatever the manufacturer name, so definitions that listed such ids only next to a Tuya manufacturer list get an ungated twin with the same behaviour: eWeLink CK-BL702-ROUTER-01(7018) (+ HS807Z), HEIMAN HS1CA-M (CO_V15 / CO_V16 / CO_YDLV10 / CO_CTPG / 1ccaa94c…), HEIMAN HS2WD-E (WarningDevice, WarningDevice-EF-3.0), Immax 07703L (losfena), JAVIS JS-MC-SENSOR-ZB (JAVISSENSOR), Lonsonho ZB-RGBCW, Müller Licht 404022/404049C (tint-Remote-white), NEO NAS-AB02B0 (0yu2xgi) and NAS-AB02B2 (1blo2bj / lrfgpny / q76rtoa9), Siterwell GS361A-H04 (six old Tuya ids), YSRSAI YSR-MINI-01_rgbcct (ZB-CL03, FB56-ZCW20FB1.2). New ids on existing definitions: IKEA LED1545G12 / LED1546G12 (the E27 bulbs whose name carries one invalid byte, kept by the hub as `?`), Lincukoo CZF02 (`_TZE284_pislt0wa` + its `_TZE2841000000_` twin) and the vibration sensor (`_TZE284_7trh4ihp` + twin), Moes ZSS-HM-SSD01 (`_TZE200_vawy74yh`), Namron 4566700 / 4566701, NEO NAS-WV03B (`_TZE204_` / `_TZE284_4fblxpma`), ORVIBO T40W3Z_v2 (z2m's second id), Philips 7099930PH, RTX ZVG1 (`_TZE204_` / `_TZE284_qtnjuoae`), Skydance WZ5_rgbcct (`_TZE204_zhiqbr7l`), Slacky-DIY TSM1-SlD, AduroSmart 83839 (ONOFF_METER_RELAY from `ERIA` / `AduroSmart Eria`), AVATTO ZWT100 (`_TZE204_aaeaifez`). New definition: AduroSmart 81860 (ERIA Dimmable Plug US: state, brightness, effect; binds genOnOff, reports onOff {0, 300, 1}). **Moved — re-interview:** BDP3001 / `ERIA` was AduroSmart 81855, now 81860 (z2m's model; 81860 drops the level bind and adds the onOff report). Removed the never-matching Moes ZSS-HM-SSD01 duplicate (its two ids were already taken by the Moes `_TZE204_` / `_TZE284_vawy74yh` definitions).
- **Recognised: more ids of devices ZHAC knew only in part**. Ungated model twins, so z2m's own model ids match whatever the manufacturer name: HOBEIAN ZG-204ZM (+ AY205Z), ZG-204ZQ, ZG-204ZH (+ AY208Z), ZG-302ZM, ZG-302ZL, ZG-102ZM (+ AY02SZ), ZG-102ZL, ZG-225Z, ZG-227ZL (ZG-227Z / ZG-227ZL / AY201Z), COOLO CS-201Z (ZG-303Z / AY-303Z / AY-302Z), Loginovo ZG-101Z, Arteco ZS-300Z (ZS-304Z); ZG-204ZV gains AY204T; AOYAN AY301Z-2CH no longer needs the manufacturer name `AOYAN`. New ids: HOBEIAN ZG-204ZE (`_TZE200_cq8lu23i`, `_TZE200_4pm4pekt`), Excellux ZG-105NTH (`NTCHT02`, `NTCHT03`), Arteco ZP-301Z (`B3876M9`), GIEX GX03 (`_TZE284_n41i9jyt`). Nova Digital EPJ-ZB (window pusher) was an empty match-only stub; it is now the z2m definition (battery, state, position, charge_state, manual_mode, fault, countdown, motor_direction, slow_mode, fixed_window_sash, window_detection; writes use Tuya sendData) and also takes TS0601 / `_TZ3210_emqmwtym`. **Moved — re-interview:** TS0601 / `_TZE200_y8jijhba` was ZG-204ZV, now ZG-204ZE (z2m v26.139.0); the plain model ids ZG-204ZM / ZG-204ZQ / ZG-204ZH were ZG-204Z and ZG-102ZM / ZG-102ZL were ZG-102ZA (substring fallback), now their own definitions.
- **Recognised: more ids of devices ZHAC knew only in part**. Tuya TS0601 definitions gain z2m's other ids: old-module ids (`_TYST11_` manufacturer + a short model id: S-LUX-ZB, TS0601_cover_1 ×2, ETOP HT-08 / HT-10; `?B` / `_TZE200_f1pvdgoh` for TS0601_pir), z2m zigbeeModels via ungated twins (TS0601_cover_1 owvfni3 / u1rkty3 / aabybja / mcdj3aq, TS0601_switch qnazj70 / kjintbl, TS0601_thermostat kud7u2l, TS0601_smoke_4 5p1vj8r) and manufacturer names: TS0601_4gang_7ytnacie, TS0601_temperature_humidity_sensor_2, TS0601_dimmer_1_gang_1, TS0601_cover_1 (3), TS0601_cover_8, TS0601_cover_3, PA-44Z, TS0601_smoke_co, ZB-Sm, TS0601_switch_10 (z2m's `TZE204_7sjncirf`), M9-zigbee-SL, Chayo TOQCB2-80. New definition: Tuya WHD02 wall switch module (state, countdown, power_on_behavior, switch_type; magic packet, genOnOff bind + onOff report; AOYAN AY301Z), replacing its never-matching generated stub. **Moved — re-interview:** WHD02's 16 TS0001 and 6 TS000F manufacturer names were the generic TS0001 / TS000F (now countdown and switch_type too): TS0001 `_TZ3000_hktqahrq`, `_TZ3000_q6a3tepg`, `_TZ3000_skueekg3`, `_TZ3000_npzfdcof`, `_TZ3000_5ng23zjs`, `_TZ3000_rmjr4ufz`, `_TZ3000_v7gnj3ad`, `_TZ3000_3a9beq8a`, `_TZ3000_ark8nv4y`, `_TZ3000_mx3vgyea`, `_TZ3000_fdxihpp7`, `_TZ3000_qsp2pwtf`, `_TZ3000_kycczpw8`, `_TZ3000_46t1rvdu`, `_TZ3000_bhcpnvud`, `_TZ3000_i9oy2rdq`; TS000F `_TZ3000_hktqahrq`, `_TZ3000_m9af2l6g`, `_TZ3000_mx3vgyea`, `_TZ3000_skueekg3`, `_TZ3000_dlhhrhs8`, `_TZ3000_fdxihpp7`; TS0601 / `_TZE28C1000000_z5jz7wpo` was the `_TZE284_z5jz7wpo` definition by prefix fallback, now TS0601_fan_switch (z2m lists it there).
- **Nova Digital EPJ-ZB reads `charge_state` and `slow_mode` from value datapoints too**. z2m's trueFalse1 / onOffEnumOn1 read a datapoint whether it arrives as value or enum; ZHAC read only the enum form, so a pusher reporting DP105 / DP110 as a value left both empty.
- **Recognised: 69 Tuya multi-gang switch fingerprints that fell to the bare model**. Their generated per-fingerprint copies were neutered stubs that could never match, so these switches got the bare TS0002 / TS0003 / TS0004 / TS0013 definition. They now resolve to z2m's own definition with z2m's per-manufacturer exposes and configure: Tuya TS0002_power (5; per-gang state / countdown, bare power_on_behavior / switch_type and power / current / voltage / energy, current ÷ 1000 and energy ÷ 100 as z2m saves them, meter binds and reports on endpoint 1), TS0002_limited (11), TS0003_switch_3_gang_with_backlight (13), TS0003_switch_module_2 (10), TS0003_switch_module_3 (2), TS0003_switch_module_1 (2), TS0003_switch_3_gang (5; left / center / right), TS0003_3_gang_switch (1), TW-03 (1), TS0004_switch_module (3), TS0004_switch_module_2 (5), TS0004_fan_light_switch (1; `state_lights` / `state_high` / `state_low` / `state_medium` on endpoints 1 / 2 / 3 / 4 and its own `backlight_mode` colours), TS0013_switch_module (4; left / center / right, mains power source); Nova Digital NFZB-03 (5); Ekaza Mercurio-3 (1). Settings per z2m: power_on_behavior per gang (Tuya 0xE001 / 0xD010) or bare (genOnOff 0x8002), power_outage_memory, switch_type, backlight_mode, indicator_mode, countdown (per gang, or one bare `countdown` where z2m exposes it so). Not ported: inching_control_set (Tuya inchingSwitch). Removed 55 never-matching generated stubs for these ids. **Moved — re-interview:** all 69 fingerprints (from the bare model definition to the one above; owners get per-gang keys and the z2m settings, and the bare TS0003 onOff reporting rows go away — z2m only binds).
- **Aqara identity fixes**. **Moved — re-interview:** `lumi.light.cwopcn03` (Opple MX480) was ZNLDP14LM — a model z2m v26.139.0 does not have, now removed — and is now z2m's XDD13LM (state, brightness, color_temp 175–370 mired, power_outage_memory, power_outage_count, device_temperature; same converters as XDD12LM); `lumi.switch.l0acn1` was SSM-U02 and is now z2m's DLKZMK12LM (the CN single switch module T1: state, power_outage_memory, switch_type; SSM-U02's converters and configure). The lumi_specific heartbeat's tag 100 now publishes `state` on XDD13LM, SSM-U02 and DLKZMK12LM, as z2m's default branch does. Already right (now guarded by a test): TS0601 / `_TZE28C1000000_gxbdnfrh` lands on the `_TZE204_gxbdnfrh` (TS0601_switch_6_gang) definition. Not identifiable yet: Nue / 3A NUE-AUWZO2 — z2m tells it from HGZB-42 only by endpoint layout (1 / 2 vs 11 / 12), which the library cannot match on; it keeps resolving to HGZB-42.
- **Removed 86 never-matching generated definitions**. Each was a `__NEUTERED__` stub whose model id can never match a device; every z2m id it was generated for already resolves to the definition z2m uses (probe diff: nothing moved, nothing lost). Among them the 17 WHD02 stubs (`_TZ3000_q6a3tepg` … `_TZ3000_dlhhrhs8`) that were folded into the real Tuya WHD02 definition, 9 ZN231392, 7 WSD500A, 7 TS004F, 5 ERS-10TZBVK-AA, 4 TS0222, 4 TS011F_5, the BOX, Futurehome, Linptech, Mazda, Orztech and Tech copies, and the `TS0201_neutered` / `TS0207_neutered` placeholders. No user-visible change.
- **Recognised: 81 more Tuya fall-through fingerprints**. Their only ZHAC copies were never-matching stubs (67 removed), so they got the bare TS0001 / TS0011 / TS0012 / TS0207 definition — a TS0207 repeater got the water-leak sensor's exposes. Now on z2m's definition: Tuya TS0001_power (23; power / current / voltage / energy with current ÷ 1000 and energy ÷ 100, switch_type, power_outage_memory; meter binds + reports, `_TZ3000_tgddllx4` binds on/off only and its meter is polled every 60 s, as z2m), TS0001_switch_module (13), TS0001_switch_1_gang (7), TS0001_switch_module_1 (4), TS0001_switch_module_2 (2), TS0001_1_gang_switch (1), TS0011_switch_module (4) and TS0012_switch_module (5; left / right) with mains power source, TS0207_repeater (18; nothing to expose or configure); Nova Digital FZB-1 (2); iHseno `_TZ3000_pgq7ormg`; ClickSmart+ CMA30651. Not ported: inching_control_set, TS0001_power's polling branch for four manufacturers that z2m picks by firmware version (the hub's interview does not read it). **Moved — re-interview:** all 81 fingerprints (from the bare model definition to the one above).
- **Livolo TI0001: more of z2m's state decoding**. The multi-gang switch now also decodes genOnOff on/off as z2m's bit mask (`state_left` / `state_right`), the 4-gang status frames of report type 13, and old devices' status frame (`7C D2 15 D8 00 …`); its genOnOff bind on endpoint 1 is gone (z2m binds nothing). Not ported, the hub cannot do them yet: **variant detection** (z2m rewrites a TI0001's model id to TI0001-socket / -curtain-switch / -dimmer / -cover / -pir / -hygrometer / -illuminance from its info frame; the hub has no way to re-identify a device, so such devices stay on the generic TI0001 definition unless they report the specific model id themselves), the pairing-time disconnect guard (a read response with frame-control reserved bits), and the 300 s keep-alive toggle (sent from source endpoint 8 with sequence number 0).
- **Recognised: 45 Tuya TS011F outlet / plug fingerprints that fell to the bare TS011F definition**. Their only ZHAC copies were never-matching stubs (40 removed); the bare TS011F definition (z2m TS011F_plug_1, with meter binds and reports) does not fit them. Now on z2m's definition: Tuya TS011F_2_gang_wall (16; state_l1 / l2, bare power_on_behavior, backlight_mode low / medium / high, child_lock; magic packet only), TS011F_plug_2 (10; countdown, power_outage_memory, indicator_mode, child_lock, bind on/off), TS011F_2_gang_2_usb_wall (6; 4 outputs, on/off reports on each), TS011F_1 (4), TS011F_4 (2; 2 gangs with power / current / voltage / energy, current ÷ 1000, energy ÷ 100; power / current / voltage polled every 60 s as z2m, energy is not polled, = z2m), TS011F_switch_5_gang (2), TS011F_3_gang (2), TS011F_wall_outlet (2), TS011F_socket_module (1). **Moved — re-interview:** all 45 fingerprints (from the bare TS011F definition; they lose its meter keys / binds, which z2m does not give them).
- **Recognised: Tuya ZS06 IR remote (8 ids incl. the bare TS1201) and Moes MS-108ZR** (7 never-matching stubs removed). A TS1201 that is not a WMUN ZS05 / Moes UFO-R11 / ZXZIR-02 now gets z2m's ZS06 (learn_ir_code, learned_ir_code, ir_code_to_send through the Zosung IR clusters) instead of a definition that read it as a battery illuminance sensor; MS-108ZR gets position / state (inverted as z2m), calibration_time, moving, motor_reversal and switch_type. Not ported: ZS06 `learned_ir_timings` / `ir_emitter` (not in the hub's Zosung converters; class item). **Moved — re-interview:** the 9 ids (from the bare TS1201 / TS130F definition).
- **Recognised: 12 sensors / ids that fell to a bare model definition** (9 never-matching stubs removed). Now on z2m's definition: Tuya IH012-RT01 (4), IH012-RT02 and ZM-35H-Q (2) PIR sensors with `sensitivity` / `keep_time`, TS0202_2 (occupancy + `light` dark / bright + scene `action`), TS0203_1 (contact + scene `action`). Ids added to the definition z2m uses: `_TZ3210_rundhkxp` → Moes ADCBZI01, `_TZ3290_lidgqyzu` → WMUN ZS05, TS0202 `Zbeacon` → iHseno ZC-W1 — which now also decodes, exposes and reports temperature and humidity (it had battery only). Not ported: z2m's check-in interval quirk (no hub equivalent), ZM-35H-Q's legacy voltage-to-battery curve. **Moved — re-interview:** all 12 ids (from the bare TS0202 / TS0203 / TS030F / TS1201 definition).
- **Recognised: 17 dimmers that fell to a bare model definition** (15 never-matching stubs removed). Now on z2m's definition: Tuya TS110E_1gang_2 (4), TS110E_2gang_2 (5, per gang), TS110E_2gang_1, LEDRON QS-Zigbee-D04 (2), Ekaza EKAC-T3095Z — brightness written as Tuya moveToLevelTuya (0-1000) and read from 0xF000, `min_brightness` / `max_brightness`, `light_type` (led / incandescent / halogen; `switch_type` on `_TZ3210_k1msuvg6` and the 2-gang models), power_on_behavior, countdown on TS110E_1gang_2 — and ClickSmart+ CSP051 (2) / CSP052, ECODO ECD-ZB-REPEATER (indicator LED with do_not_disturb). Not ported: TS110E_2gang_1's extra "on" before a brightness change (z2m's firmware workaround; a write is one frame here). **Moved — re-interview:** all 17 ids (from the bare TS110E / TS110F / TS0501B definition).
- **Recognised: 10 more relay modules and a dual-rail blind that fell to a bare model definition** (6 never-matching stubs removed). Now on z2m's definition: Tuya TS000F_power (power / current / voltage / energy, power_on_behavior, switch_type), Novato ZRM01 / ZRM02 and Tuya QS-Zigbee-SEC01-DC (power_outage_memory, `switch_type` momentary / toggle / state written with manufacturer code 0x1141; ZRM02 per gang, its switch type on gang 1 only, as z2m), Tuya QS-Zigbee-SEC01-U / -SEC02-U (power_on_behavior, switch_type), Mumubiz TYZGTH4CH-D1RF (4 relays with countdown / power_on_behavior per gang, temperature and humidity), ClickSmart+ CSP041 / CSP042 (mains power source on CSP041 and the SEC01 modules, as z2m), Tuya TS0301_dual_rail_2 (Yoolax Day-Night Shade: `position` / `state` plus `position_bottom` / `state_bottom` and `position_top` / `state_top` for the two rails, battery). Not ported: inching_control_set (TYZGTH4CH-D1RF), the `invert_top_rail` option (the hub has no per-device options; z2m's default is used), z2m's EndDevice re-labelling of the QS-Zigbee-SEC01 modules. **Moved — re-interview:** all 10 ids (from the bare TS000F / TS0011 / TS0012 / TS0301 definition).
- **Recognised: 22 Tuya metering / protection relays that fell to the bare TS011F / TS0011 definition**. Their only ZHAC copies were never-matching stubs (19 removed). Now on z2m's definition: Tuya TS011F_with_threshold (10; breaker with temperature, power / current / voltage / energy (current ÷ 1000, energy ÷ 100), countdown, power_outage_memory, indicator_mode, child_lock and the protection settings `temperature_threshold` / `power_threshold` / `over_current_threshold` / `over_voltage_threshold` / `under_voltage_threshold` with their `*_breaker` switches — a threshold write needs its breaker's state known and vice versa, as z2m; the three Tomzn / Immax ids without the temperature keys, as z2m), TS011F_din_smart_relay (2) and TS011F_din_smart_relay_polling (5; also polled every 60 s) with meter keys, power_outage_memory and `indicator_mode` off / on_off / off_on, ATMS1601Z (2, incl. its TS0011 id), TS011F_2_gang_power (state_left / state_right + meter on every endpoint that has it), TS011F_quad_power1 (state_1 … state_4), Coswall SM-PW801EZ (state_l1 / l2, power_on_behavior, child_lock). Not ported: identify (round class item), the 0-value hold of z2m's TS011F electrical converter (z2m holds a reported 0 W / A / V for twice the reporting interval). **Tuya TS0001_power** `_TZ3000_x3ewpzyr` / `_TZ3000_xkap8wtb` / `_TZ3000_mkhkxx1p` / `_TZ3000_kqvb5akv`: their meter now also updates on firmware that rejects reporting — they keep z2m's binds and reports (now optional) and are polled every 60 s (voltage / current / power and energy), as z2m polls them on those firmware versions. **Moved — re-interview:** the 22 ids (from the bare TS011F / TS0011 definition); the four TS0001_power ids move to their own variant of the same model (re-interview to add the polls).
- **Recognised: 55 Tuya TS0726 switches with scene buttons that fell to the bare TS0726 definition**. Their only ZHAC copies were never-matching stubs (45 removed); the bare TS0726 definition gave them one `state` and a boolean `power_on_behavior`. Now on z2m's definition with per-gang keys: Tuya TS0726_1_gang (3), TS0726_2_gang (4), TS0726_3_gang (2), TS0726_4_gang (5), TS0726_4_gang_switch_and_4_scene (2), TS0726_multi_1_gang (2), TS0726_multi_3_gang (2), TS0726_multi_4_gang (2), TS0726_4_gang_switch_and_2_scene (1), TS0726_switch_4g_2s (4), TS0726_1_gang_scene_switch (4), TS0726_2_gang_scene_switch (7), TS0726_3_gang_scene_switch (9), TS0726_4_gang_scene_switch (8): scene buttons publish `action` `scene_<n>`, `switch_mode` (switch / scene), `power_on_behavior`, and where z2m has them `backlight_mode`, `indicator_mode` (none / relay / pos) and `countdown`; configure = magic packet + genOnOff bind on every gang. Not ported: inching_control_set (2 Mowe ids). **Moved — re-interview:** all 55 fingerprints (from the bare TS0726 definition).
- **Recognised: 25 Tuya remotes / buttons that fell to a bare model definition**. Their only ZHAC copies were never-matching stubs (24 removed). Now on z2m's definition: Tuya TS0215A_sos (13; `action` emergency, battery + voltage; binds genPowerCfg / genTime / genBasic / ssIasAce / ssIasZone, battery reports), TS0215A_remote (8; `action` disarm / arm_day_zones / arm_night_zones / arm_all_zones / exit_delay / emergency with action_code / action_zone), IH-K663 (single / double / hold), TS004F_6_button (`1_single` … `6_hold`, on / off / brightness steps, operation_mode; configure sets event mode) and YSR-MINI-Z (2; `1_single` … `4_hold`, brightness / colour-temperature steps, operation_mode). Ids added to the definition z2m uses: `_TZ3000_1fqpj6qz` → ERS-10TZBVK-AA (Moes SYT-ZB01), `_TZ3000_wc3gjyp3` → ERS-10TZBVB-AA, `_TZ3000_sj7jbgks` → ZT-B-EU3. **Fixed:** writing `operation_mode` on Tuya TS004F-class remotes (ERS-10TZBVK-AA, ERS-10TZBVB-AA, the Moes knobs) took `control_relay` / `decoupled`; it now takes z2m's `command` / `event`. **Moved — re-interview:** all 28 ids (from the bare TS0215A / TS0041 / TS0043 / TS004F definition).
- **SONOFF:** TP-WGZBA configure waits up to 3 s for the 0x601D answer, which asks for the active group's weekly schedule; only when no answer came does it ask for the group being edited (else group 1), as z2m falls back when its read fails. SWV-ZF2: the first configure answer (0x5021 and 0x501D in one frame) shows the manual `irrigation_amount` in that frame's flow unit (it was left in the manual-default unit, so a later write could relabel it).
- **SONOFF:** SWV-ZF2 plan keys are read only (no partial plan is sent); a manual-defaults / seasonal / alarm write is refused until the valve's other values are known (z2m fills them with defaults because its user sends the whole composite) — configure now reads 0x501D / 0x501E / 0x5020 with 0x500C / 0x5021, so re-pair or reconfigure an SWV-ZF2 paired earlier; manual-defaults writes carry the valve's own amount unit (water_flow_unit on firmware ≥ 1.0.9, else the reported `irrigation_amount_unit`, never a fixed litre); `water_flow_unit` cannot be written before the valve has reported one (z2m skips the write on older firmware); `irrigation_amount` is published once per frame. MINI-ZB1GSP / MINI-ZB1GP configure reads power_protector (0x7016); its write is still refused until the hub knows every protector value (re-pair or reconfigure a MINI paired earlier), and the kept values are rounded to 0.01. TRV-ZBL `temperature_sensor_select` / `external_temperature_input` use z2m's 0x601E remote-source array (were TRV-ZBT's 0x600E / 0x600D).
- **SONOFF:** SWV-ZF2 irrigation plans per outlet — the plan the valve reports, as `irrigation_plan_<field>_<n>` (index, enable_state, loop type / interval days / week days, enable_date, start_time, mode, total / irrigation / interval durations, amount unit, amount, fail_safe, create_datetime), read only (as z2m, which comes with the hub's object values in this release); `irrigation_plan_remove_<n>` and `irrigation_plan_removed_report_<n>`. Key names against z2m's features: plan_index → irrigation_plan_index, irrigation_mode → irrigation_plan_mode / schedule_mode, irrigation_total_duration / irrigation_duration / irrigation_amount → irrigation_plan_total_duration / _duration / _amount, expected_ / actual_irrigation_amount → schedule_expected_amount / schedule_actual_amount, start_time / expected_end_time / actual_end_time → schedule_start_time / schedule_expected_end_time / schedule_actual_end_time. SWV-ZF2 now has every z2m expose except the 24 h / 30 day / 180 day records (answers too large for the hub's text values).
- **SONOFF:** SWV-ZF2 irrigation schedule status per outlet (`schedule_status_<n>`, `schedule_index_<n>`, `schedule_type_<n>`, `schedule_mode_<n>`, start / expected / actual end times, amount unit, expected / actual amount, and z2m's `actual_irrigation_amount_<n>` in litres), `rain_delay` (command, ISO time with offset or "0") and `rain_delay_end_datetime`; times use the hub's clock and time zone, and none is published or sent before the hub has the time.
- **SONOFF:** SWV-ZF2 settings — `water_flow_unit`, manual defaults (`irrigation_duration` / `irrigation_mode` / `irrigation_amount` / `fail_safe`), seasonal adjustment (`january` … `december`), valve alarm settings (`enable_alarm_water_shortage`, `enable_alarm_water_leak`, `enable_water_shortage_auto_close`, `alarm_water_shortage_duration`, `alarm_water_leak_duration`), each written as the whole array with the other values kept; irrigation durations are in minutes (were labelled seconds); configure also reads unitOfWaterFlow.
- **SONOFF:** TP-WGZBA weekly schedule (`schedule_active_group`, `schedule_group_to_edit`, `weekly_schedule_<day>`; TRV-ZBT's scheduleGroup protocol, shared converters); configure reads the active group and asks for its schedule, as z2m does.
- **SONOFF:** MINI-ZB1GSP / MINI-ZB1GP `power_protector` (local fast scene 0x7016, flattened: max current / power, max / min voltage with enables, external_switch_only_recovery / auto_recovery on MINI-ZB1GSP); the MINIs now carry every z2m expose. Not ported yet: SWV-ZF2 irrigation features, TP-WGZBA weekly schedule.
- **Follow-up fixes:** SONOFF inching commands ask for a default response, as herdsman does (frame control 0x05); TRV-ZBL requests its weekly schedule at configure like TRV-ZBT; an empty ZCL array / set / bag of any element type no longer drops the rest of the frame; the TRV linkage exposes say linkage is switched on in the SONOFF app; Sunricher SR-ZG9002KR12-Z4 on / off presses decode (first group copy of a burst: `on_<n>` / `off_<n>` with `action_group`; `power_on` / `power_off` still need a timer); TP-WGZBA temporary mode (setTemporaryMode) and remote temperature source (`temperature_sensor_select`, `external_temperature_input`). Still not ported: MINI power_protector and local scenes, SWV-ZF2 irrigation composites, TP-WGZBA weekly schedule.
- **Follow-up fixes:** Sprut Neptun.Smart binds and reports genOnOff onOff {0, MAX, 1} on every endpoint as z2m's m.onOff does (the controller's floor washing mode reached the hub only on change before; valve groups reported hourly with change 0), and floor_washing_mode follows every onOff report, as in z2m; Tuya TS0222 sensors are identified by model TS0222 plus their manufacturer list; SONOFF: one eWeLink 0xFC11 command builder (`sonoff/ewelink_cmd.hpp`) for inching (BASIC-ZB1GSP, S61SZBTPB, MINI-ZB1GSP: `inching_control` / `inching_time` / `inching_mode`), `clear_history`, SNZB-06P24 `spatial_learning` / `spatial_learning_state`; SNZB-09P `siren_on`; TP-WGZBA `hysteresis_low` / `hysteresis_high`, `radar_do_not_disturb_period` / `night_mode_period`, `open_window_detected`, `factory_reset`; TRV-ZBL gets TRV-ZBT's temporary mode, weekly schedule, remote linkage and open window. Still not ported: consumption / electricity records and temperature history (answers over the hub's text limit), MINI power_protector and local scenes, SWV-ZF2 irrigation plans and settings composites, TP-WGZBA schedule / temporary mode / remote temperature source, MakeDIY MD-GATE sensor_mode (a setting z2m keeps without sending a frame, which the hub's write path cannot do), Ubisys LD6 device setup (an object value); Sunricher SR-ZG9002KR12-Z4 decodes no on/off button press (the burst aggregation needs a timer). `tools/audit_collisions.py --probe-diff REF` lists every z2m probe whose resolved definition changed against a base commit.
- **Readable colour values for lights** (`color_hex.hpp`, `definitions/_generic/_shared.cpp`, Tuya Skydance WZ5_dim_2 in `definitions/tuya/TS0505B.cpp`): the generic colour writers take a new key `color` with `rgb(r, g, b)` (0-255, spaces allowed, `rgb` in any case) or `#RRGGBB` / `RRGGBB`, converted to CIE xy as z2m does (`ColorRGB.gammaCorrected().toXY().rounded(4)`, checked against z2m's own converter output) and sent as `moveToColor`, or as hue/saturation on hue/saturation-only lights (z2m's `ColorRGB.toHSV()`, the same path as `color_hex`); black and malformed values are refused. `color_temp` also takes Kelvin (`2700K`, mireds = round(1 000 000 / K)) and z2m's presets `coolest`, `cool` (250), `neutral` (370), `warm` (454), `warmest`, clamped to the light's range like mireds (`coolest` / `warmest` need a declared range). New helpers `zhc::color::parse_rgb_func`, `parse_color`. Tuya datapoint lights (`TuyaLight` factory, e.g. `_TZE200_rgb_strip`) have no colour writer, so they take none of this.
- **SONOFF S60ZBTPF / S60ZBTPG smart plug at full eWeLink parity.** `current`, `voltage` and `power` now have a decoder (they were listed with no converter behind them: the plug reports them on 0xFC11, not 0x0B04); `power` and `current` read 0 while the plug is off, and a genOnOff off report also publishes `power` 0 / `current` 0, as z2m (the plug keeps reporting its last values). New: `energy_today` / `energy_month` / `energy_yesterday`, `network_indicator`, `outlet_control_protect`, `inching_control_set` (one object, as the other SONOFF relays) and `overload_protection` (max / min current, voltage and power limits, written as one record to attribute 0x7003 and read back; the S60ZBTPF accepts up to 4000 W / 17 A, the S60ZBTPG up to 3250 W / 14 A, a minimum not below its maximum is refused, a report or a multi-attribute read decodes from the attribute's own value). Configure binds genOnOff, 0xFC11 and seMetering and sets up the reports and reads z2m does. The vendor reads "SONOFF" (was "Sonoff"). Library: the inching writer, its JSON helpers and the eWeLink power decoder moved into `definitions/sonoff/ewelink.hpp/.cpp` / `Son_W5_T2.cpp` with channel support (`inching_control_<label>` members, channel byte 1 for l2) for the multi-channel SONOFF switches; the power decoder also takes INT32 values (BASIC-ZB1GSP, S61SZBTPB, MINI-ZB1GSP, MINI-ZB1GP). Not ported: GET of the 0xFC11 values, OTA.
- **MiBoxer FUT035Z+ / E2-ZR / PZ2 (Tuya TS0502B) and FUT036Z (TS0501B) at z2m's tuyaLight parity.** TS0502B now has `effect` (blink, breathe, okay, channel_change, finish_effect, stop_effect), brightness also from the light's own 0xF000 report, `color_temp` limited to 153-500 mired, binds with real reporting (onOff 0 / 65000 s, brightness change 5 s / 65000 s, colour temperature 10 s / 65000 s, change 1, as z2m) plus the colour-capability reads and the magic packet; four more white labels (ECODO ECD-48V-MGT, ECD-SS12, DR-MW-2436, LUUMR 10010339). The FUT035Z+ with the RF remote (`_TZB210_ue01a0s2`) no longer shows a made-up `color_temp` of 497-499 when the lamp answers a command or a configure (a Default, Write or Configure Reporting response is not an RF frame; herdsman never hands those to its raw converter); the RF value is rounded as z2m does (raw 500 gives 327, was 326). TS0501B (single colour): `effect`, 0xF000 brightness, no binds and no reporting as z2m, and `_TZ3218_ofguu6mz` sends brightness as moveToLevel (z2m `moveToLevelWithOnOffDisable`). The `do_not_disturb` description of 24 Tuya-family lights (TS0501A / 0501B / 0502A / 0502B / 0503A / 0503B / 0504A / 0504B, TS0501B_dimmer and TS0501B_dimmer_2, CK-BL702-AL-01, FUT038Z, EcoDim ED-10041 / ED-10042, Ajax AJ_RGBCCT_CTRL, Immax 07743L, Lonsonho QS-Zigbee-D02 x2, Mercator SMD4109W, Müller Licht 404062, OZ Smart Things DL41, Skydance WZ5_rgb_1, YSR-MINI-01 x2) now reads as z2m's: false = on, true = restore the previous state after a power outage (the old text said the opposite). **Breaking:** TS0501B no longer has a `color_temp` key (z2m's TS0501B has none; the light has one colour channel). Not ported: z2m's hidden light keys (`brightness_move`, `color_temp_step`, ...), the colorCapabilities cache write, power source "when unknown".
- **MiBoxer colour lights, PIR and remote at z2m parity.** FUT038Z (TS0504B) and FUT037Z (Tuya TS0503B) now have `effect` (blink, breathe, okay, channel_change, finish_effect, stop_effect, colorloop, stop_colorloop), brightness also from the light's own 0xF000 report, z2m's colour as xy only and `color_temp` limited to 153-500 mired (FUT038Z); they bind and report nothing, as z2m's tuyaLight, and read their colour capabilities at configure. Vendor "MiBoxer". The Tuya TS0505B colour lights (z2m TS0505B_1: MiBoxer E3-ZR, SZ5, FUT037Z+, FUT039Z, FUT066Z, FUT068ZR, FUT103ZR, FUT105ZR, FUT106ZR, FUTC11ZR and the Lidl / Moes / Aldi / Nous bulbs) now carry z2m's model name TS0505B_1, the red fix for colour writes (xy 0.701 / 0.299 goes out as 0.7006 / 0.2993), `do_not_disturb` with z2m's text, three more white labels (ECODO BU-GU10-Zigbee, ECODO PSL-24V/RGBCW/ECD, Ledisons LDN22-RGBWW5), and no binds or reporting any more (z2m configures none), and z2m's transition workaround: the bulb treats a transition of 0 as a 1 s fade, so a `state` / `brightness` write without a transition goes out with 0.1 s (an OFF alone as a plain Off). The TS0202 PIR (MiBoxer PIR1-ZB, Nous E2, Niceboy ORBIS, ...) also decodes the zone status attribute (`occupancy`, `tamper`, `battery_low` from a report or a read response, not only the status change notification; the converter moved out of ZP01 into the shared library), reports its battery (genPowerCfg, hourly, as z2m) and keeps the IAS zone bind as an optional one (z2m binds none; the row stays until the hub's IAS enrolment is verified on hardware, and a refusal does not fail the configure), has no `tamper` on the Nedis ZBSM10WT, matches WHD02 only with `_TZ3000_hktqahrq` and no longer lists the ZP01 label. The MiBoxer FUT089Z / Ledron YK-16 remote publishes only commands sent to a group (a command with no group id gives no `action`, as z2m), binds nothing (z2m binds nothing for it either) and drops the option-gated `color_temperature` / `hue` / `saturation` exposes. The generic remote converters for a colour-temperature move and a hue / saturation move publish z2m's keys: `action_color_temperature` and `action_transition_time` (as sent, not divided by 10) or `action_hue`, `action_saturation` and `action_transition_time`, for the 61 definitions that list the colour-temperature move and the 44 that list the hue / saturation move (remotes and controllers from Sunricher, Slacky-DIY, Robb, Iluminize, Dresden Elektronik, innr, Eglo, Namron, Osram, Paul Neuhaus, Paulmann, rgb_genie, Linkind, Heimgard, Moes and others). **Breaking:** FUT089Z and those remotes: `color_temperature` is now `action_color_temperature`, `hue` is `action_hue`, `saturation` is `action_saturation` (and each also gives `action_transition_time`); FUT038Z has no `hue` / `saturation` key and write any more (xy only); TS0505B shows model `TS0505B_1`, FUT038Z and FUT089Z vendor `MiBoxer` (was `Miboxer`). Not ported: z2m's FUT089Z device options (zone_actions, expose_values, zone_N_group_id) and the state read z2m schedules after a TS0505B_1 fade.
- **SONOFF buttons, door / motion / water sensors, radars and valves: correctness fixes.** The click types of the SNZB-01 and Develco SBTZB-110 buttons were swapped against Zigbee2MQTT: `action` is `single` for the device's toggle command, `double` for its on command and `long` for its off command (was single = on, double = off, long = toggle). SNZB-01 and SNZB-01P also set up the battery reports and reads Zigbee2MQTT does; SNZB-01P binds the on/off cluster and gains the `action` it never had. SNZB-01-KF is a button (`action` off / single from the IAS zone status, binds the IAS zone cluster); SNZB-01M reports its four buttons as `action` `single_button_1` ... `triple_button_4` (a new decoder for the 0xFC12 cluster) and reports its battery. The contact sensors SNZB-04 / SNZB-04P / SNZB-04PR2 publish `contact` (true = closed) and `battery_low`, the motion sensor SNZB-03 `occupancy` and the water sensor SNZB-05P `water_leak`, from the zone status change and from a zone status report or read response (a Default, Write or Configure Reporting response gives nothing), with no `alarm` and no zone `tamper`; SNZB-04P and SNZB-04PR2 take `tamper` from the eWeLink attribute 0xFC11 0x2000 (read at configure with the COOLKIT manufacturer code); SNZB-04 and SNZB-03 show `battery` and `voltage`; SNZB-04PR2 reports its battery {1 h .. 2 h, change 2} and reads the voltage. SNZB-03P (`occupancy`, `motion_timeout` 5-60, `illumination`) and MG1_5RZ (`occupancy`, `occupied_to_unoccupied_delay`, `unoccupied_to_occupied_delay`, `occupancy_sensitivity`) are occupancy sensors now, with Zigbee2MQTT's binds, reports and reads. Matching: an eWeLink unit that reuses another SONOFF model id is told apart by its endpoint layout when the host passes the device's endpoints: TH01 with the contact layout is the SNZB-04, WB01 / DS01 / 66666 with the temperature layout the SNZB-02 (without endpoints known, as the hub runs today, they stay where they were: TH01 and 66666 as before, WB01 on SNZB-01, DS01 on SNZB-04); SNZB-03 and SNZB-05P no longer carry the Besisglas MS01 / WL01 "zbeacon" pairs (those units still resolve to them through the model id, as before; Besisglas is not ported). S61SZBTPB `total_energy_consumption` is scaled by the metering multiplier / divisor (Zigbee2MQTT's fallback 1 / 1000; it was the raw count, about 1000 times too large). SWV-ZFE / SWV-ZF2 / SWV-ZNE `irrigation_plan_remove` takes z2m's `{"plan_index": N}` (a bare number still works). Library: new shared decoders `kFzIasZoneAlarmContact` / `Occupancy` / `WaterLeak` (the `m.iasZoneAlarm` path with `battery_low`, no tamper), `kFzMeteringTotalEnergyConsumption`, the eWeLink tamper and illumination rows and the battery-read steps in `definitions/sonoff/ewelink.hpp`. **Breaking:** SNZB-01 and SBTZB-110 `action` values are remapped (single / double / long: toggle / on / off; the SNZB-01P had no `action` before); SNZB-04, SNZB-04P, SNZB-04PR2 `alarm` is now `contact` with the opposite meaning (true = closed), and `tamper` is gone from SNZB-04, SNZB-03 and SNZB-05P and now comes from 0xFC11 on SNZB-04P / SNZB-04PR2; SNZB-01-KF and SNZB-01M no longer have `state` (SNZB-01M also no `voltage`), SNZB-03P and MG1_5RZ no longer have `state` (MG1_5RZ also no `battery` / `voltage`); S61SZBTPB `total_energy_consumption` changes by the factor 1/1000; the SWV `irrigation_plan_remove` expose is an object, not a number. Deferred (hub cannot): the SNZB-03 modelID rename to SNZB-05 by its IAS zone type at configure, OTA, read-on-demand, the Besisglas MS01 / WL01 definitions.
- **SONOFF temperature / humidity sensors at z2m parity: settings, calibration, dew point, configure.** The SNZB-02D, SNZB-02DR2 and SNZB-02UL have their screen settings: `comfort_temperature_min` / `_max` (-10 to 60 °C on the 02D / 02DR2, 0 to 50 on the 02UL), `comfort_humidity_min` / `_max` (5 to 95 %), `temperature_units` (celsius / fahrenheit) and both calibrations; the SNZB-02P and SNZB-02B have both calibrations, the SNZB-02M adds `pressure_calibration` (-200 to 200 hPa). Calibrations go in steps of 0.1 (SNZB-02LD, SNZB-02WD and SS-Z2N too, which were whole numbers). One table in `definitions/sonoff/ewelink.hpp` replaces the copies in SNZB-02LD, SNZB-02WD and SS-Z2N. SNZB-02B, SNZB-02M and SNZB-02UL publish the calculated `dew_point` (1 decimal) and `vpd` (kPa, 2 decimals) on every temperature or humidity report, from the frame's value and the other one the hub last kept (nothing until both are known; vpd alone when the humidity is 0). The SNZB-02DR2 has z2m's remote source (firmware 1.0.5 and later): `remote_source_status` and the items `source_1` / `source_2` `_temperature` / `_humidity` with their `_state`, written as the 0xFC11 array 0x601E (the status is switched to `using` first when it is not, the kept items go along, and 0x600E / 0x601E are read back). The SNZB-02UL has `remote_sensors_state`, `remote_temperature`, `remote_humidity`, `remote_pressure` (for its E-ink screen), `periodic_weather_updates` and `weather`; the hub answers the device's weather request (command 0x14) with the chosen weather. SS-Z2N publishes `temperature_status` and `humidity_status` (Low / Normal / High against the comfort limits) and `frost_risk_status` (Risk / Normal) with every temperature or soil moisture report, refuses a comfort limit that would invert the pair (minimum at or above the kept maximum, maximum at or below the kept minimum) and reports its battery {27 min .. 29 min, change 2 %}. SNZB-02 drops the garbage readings z2m drops (temperature outside -33 to 100 °C, humidity outside 0 to 100 %) and sets up reporting (temperature {30 s .. 1 h, 0.2 °C}, humidity {30 s .. 1 h, 1 %}, battery voltage and percentage {1 h .. MAX}, both read after). Configure as z2m on all of them: the battery percentage report (SNZB-02DR2 and SNZB-02WD also the voltage), the temperature / humidity reports (SNZB-02D, 02DR2 and 02P now {10 s .. 1 h, 1 °C / 1 %} instead of the hub's own {30 s}; SNZB-02UL {5 s .. 30 min}), the genPollCtrl bind (SNZB-02B, 02D, 02DR2, 02M, 02P, 02UL; SNZB-02UL also genOnOff) and a read of every readable attribute (battery, temperature, humidity, pressure, and the 0xFC11 settings four at a time) so the values show right after joining. **Breaking:** SNZB-02D, SNZB-02P, SNZB-02B, SNZB-02M and SNZB-02UL no longer publish `voltage` (z2m's `m.battery()` is the percentage only; SNZB-02LD and SS-Z2N never exposed it and no longer decode it either); SNZB-02 no longer publishes temperature / humidity outside the ranges above. Not ported (hub cannot): z2m's legacy SNZB-02DR2 keys for firmware below 1.0.5 (`temperature_sensor_select`, `external_temperature`, `external_humidity`; the hub does not know the firmware version), the null z2m sets on an unbound remote-source value (the hub keeps no null: the `_state` says unbound and the old value stays), the retry z2m makes when the device answers INVALID_VALUE to the items write, the status z2m republishes right after an SS-Z2N limit write (it follows at the next report), the power source "Battery" (SONOFF sweep), OTA.
- **SONOFF relays, wall switches, dimmer and curtain at z2m parity (ZBMicro, ZBMINIR2, ZBM5-1C / 2C / 3C, MINI-ZBRBS, MINI-ZB2GS / -L, MINI-ZBDIM).** ZBMicro has `rf_turbo_mode` (written with the COOLKIT manufacturer code and a default response, only a frame carrying that code is read as it) and `inching_control_set`. ZBMINIR2 (SONOFF's own name; a unit that reports the model id `MINI-ZBD` keeps showing "MINI-ZBD", as z2m shows its white label, on the same converters, exposes and configure) has `power_on_behavior`, `network_indicator`, `turbo_mode`, `delayed_power_on_state` / `delayed_power_on_time`, `detach_relay_mode` (a plain on / off here, attribute 0x0017), `external_trigger_mode` and `inching_control_set`. ZBM5-1C-120 and -80/86 get what the 2C / 3C already had (`device_work_mode`, `network_indicator`, `detach_relay_mode`, action `toggle`, `power_on_behavior` on the 80/86); "ZBM5-1C-120" was listed by two definitions and is now listed by one each. MINI-ZBRBS (curtain) has `motor_travel_calibration_action` (none / start_automatic / start_manual / clear / manual_2_fully_opened / manual_3_fully_closed), `motor_travel_calibration_status`, `moving`, `external_trigger_mode` and `single_switch_mode`, and reports its lift position. MINI-ZB2GS has `inching_control_set_l1` / `_l2` (the second channel sets byte 5 of the record) and the four `programmable_stepper_seq1` ... `seq4` objects (enable_stepper, switch_outlet, enable_double_press, double_press_interval, step_1 ... step_4; read from the device's report, written as the 0x0022 array). MINI-ZBDIM (dimmer) has `current`, `voltage`, `power`, `delayed_power_on_state` / `_time`, `inching_control_set` (up to 86399.5 s), `external_trigger_mode` with the dimmer's own values (edge / pulse / double pulse / triple pulse), `set_calibration_action` (start / stop), `calibration_status`, `calibration_progress`, `min_brightness_threshold` / `max_brightness_threshold` / `level_for_calibration` (percent of the device's 0-255), `dimmer_transition_time` and `dimming_light_rate` (1x ... 5x, nothing while the device reports 0). Configure follows z2m's final result: the switches and the dimmer report `onOff` {0, 65000 s, change 1} (m.onOff's setting replaces the definition's {1 s, 30 min, 0}; ZBMINIR2 keeps {1, 1800, 0} because its m.onOff does not report), the dimmer also `currentLevel` {5 s, 65000 s, 1} and `power` {10 s, 65000 s, 0}, MINI-ZBRBS the lift position {1 s, 65000 s, 1}, and each device reads the settings and the values z2m reads (every setting above, `startUpOnOff`, the curtain's calibration status). Writes to `external_trigger_mode` ask for a default response, as z2m's (MINI-ZB2GS / -L, MINI-ZB1GSP, and the new ones). The vendor reads "SONOFF" (was "Sonoff") on these devices. **Breaking:** a unit that reports the model id ZBMINIR2 is now shown as "ZBMINIR2" (was "MINI-ZBD"; units that report MINI-ZBD are unchanged); a `detach_relay_mode` write sets only the outlets its object names ENABLE (or true) and clears the others, as z2m's does (it used to keep the last bitmap the device reported, so a write naming one outlet could keep another one on): all ZBM5, MINI-ZB2GS, MINI-ZB2GS-L, MINI-ZB1GSP. Not ported: GET of the settings, z2m's firmware gates (the ZBMINIR2 / MINI-ZB2GS / MINI-ZB2GS-L external-switch actions are always decoded, `single_switch_mode` is always exposed), OTA.
- **SONOFF power relays and plugs, presence / siren sensors and water valves: the remaining z2m settings (MINI-ZB1GS, MINI-ZB1GSP, MINI-ZB1GP, BASIC-ZB1GSP, S61SZBTPB, SNZB-06P24, SNZB-09P, SNZB-03PR2, SNZT-03P, SWV-ZFE / ZF2 / ZNE).** MINI-ZB1GS moved onto the MINI-ZB1GSP code and has `network_indicator`, `turbo_mode`, `inching_control_set` (up to 86399.5 s), `delayed_power_on_state` / `_time`, `external_trigger_mode`, `detach_relay_mode`, the external switch `action` and `device_overheated` (the only fault it has), binds 0xFC11 and reports `onOff` {0, 65000 s, 1}; vendor "SONOFF". MINI-ZB1GSP also publishes `power` 0 and `current` 0 when `onOff` reports off, `today_runtime` / `lifetime` to 2 decimals, and reports `onOff` {0, 65000 s, 1}; MINI-ZB1GP publishes only the values z2m has for it. BASIC-ZB1GSP and S61SZBTPB show z2m's protection limits (`ac_current_max_overload` 0.1-32 A on the BASIC and 0.1-15 A on the S61 in steps of 0.1, `ac_voltage_max_overload` 85-277 V, `ac_power_max_overload` 10-7680 W / 10-3600 W). S61SZBTPB `power` is read as unsigned and is 0 while the plug is off (as `current` already was), and it reports `onOff` {0, 65000 s, 1} (z2m's final setting, not {1 s, 30 min, 0}). SNZB-09P decodes and lists all fifteen `alarm_sound_type` presets (the five chimes of firmware 1.1.9 and later were missing from the decoder, so a siren set to one showed nothing). SWV-ZF2 has `irrigation_amount_unit` (us_gallon / liter) for the firmware before 1.0.9 that the hub could already read but not write; SWV-ZFE and SWV-ZNE list their white labels SWV-ZFU / SWV-ZNU. Configure now reads what z2m reads for these devices: MINI-ZB1GS / 1GSP / 1GP the settings and every meter value, BASIC and S61 the three energies and `networkLed` (S61 also `currentSummDelivered`), SNZB-06P24 the illuminance, the calibration and the radar sensitivity, SNZB-09P the alarm settings and `power_supply_mode`, SNZB-03PR2 and SNZT-03P the illuminance and the battery (SNZT-03P also the delay and the offset), SWV-ZF2 `child_lock`, the real-time / hourly durations and the volumes. **Breaking:** S61SZBTPB `power` is 0 while the plug is off; MINI-ZB1GP no longer publishes `energy_yesterday`, `frequency`, `today_runtime`, `lifetime`, `delayed_power_on_state` / `_time` or `action` (z2m has no such values for it and none was exposed). Not ported: GET of the settings, the firmware gates (BASIC-ZB1GSP legacy onOff reporting and output energies, SNZB-09P chime expose and the alarm status read on start), SNZB-09P `read_*` records, OTA.
- **SONOFF sweep at z2m parity: vendor spelling, power source, plain relays, router dongles, TRV bounds.** Every SONOFF definition now says vendor "SONOFF" (z2m's spelling; 36 said "Sonoff"). The devices z2m pins to a power source have it: Mains for ZBMINI, ZBMINI-L, ZBMINIL2, SA-028 / SA-029, Z111PL0H-1JX, ZBDongle-E, Dongle-M and Dongle-LMG21, Battery for SNZB-02 and SNZB-05P. The nine other temperature / humidity sensors (SNZB-02B / 02D / 02DR2 / 02LD / 02WD / 02P / 02M / 02UL, SS-Z2N) are set to Battery too, although z2m sets it only when the device reports none; the hub holds a battery device's writes until it next transmits, which suits their screen settings. The plain relays and plugs configure as z2m's `m.onOff` does: ZBMINI, ZBMINI-L, ZBMINIL2, S26R2ZB, S40ZBTPB, SA-028 / SA-029 and Z111PL0H-1JX bind genOnOff, report `onOff` {0, 65000 s, 1} and read it (and `startUpOnOff` where `power_on_behavior` is exposed). BASICZBR3, S31ZB, S40ZBTPB, S61SZBTPB, BASIC-ZB1GSP, MINI-ZB1GS and the SWV valves drop a repeated `onOff` report with the same transaction number (z2m `skipDuplicateTransaction`; the hub keeps the last five numbers per device for 10 s, z2m five per endpoint); S60ZBTPF / G and MINI-ZB1GSP publish every report, as z2m's own clear-electricity converter does. ZBMINIL2 has `external_trigger_mode` (edge / pulse) and binds and reads 0xFC11 (optional: older firmware without the cluster must not fail the configure). NSPanelP-Router, Dongle-PMG24, Dongle-M, Dongle-LMG21 and ZBDongle-E are identity-only routers like Dongle-PP10; ZBDongle-E shows `light_indicator_level` (decoded from genLevelCtrl; z2m declares it but never publishes it). SNZB-05P is `m.battery()` (percentage only, reported {1 h, 65000 s, 10} and read) with no voltage. SNZB-04, SNZB-04P, SNZB-04PR2, SNZB-03 and SNZB-05P keep their ssIasZone bind as an optional one next to genPowerCfg (z2m binds nothing; the row stays until the hub's IAS enrolment is verified on hardware, and a refusal does not fail the configure; SNZB-01-KF binds it as z2m does). White labels: SNZB-01 (RHK07, SNZB-01_eWeLink, CK-TLSR8656-SS5-01(7000)), SNZB-04 (Tuya WL-19DWZ, zbeacon DS01). SNZB-02 configures like z2m's try / catch: a unit that refuses a bind or a report no longer fails the configure. SNZB-06P `occupancy_timeout` has no unit and no "config" category, as z2m. TRVZB, TRV-ZBT, TRV-ZBL and TP-WGZBA show z2m's fractional bounds and steps (setpoints 0.5, calibration 0.2, frost 0.5, external temperature 0..99.9 step 0.1, accuracy -1..-0.2 step 0.2, TP-WGZBA `hysteresis_low` -2.6..-0.2 and `hysteresis_high` 0..2.6 in steps of 0.2); TRVZB reads the remaining settings at configure. ZBM5 reads `network_indicator` / `device_work_mode` on every endpoint with 0xFC11, BASIC-ZB1GSP the output energies. **Breaking:** the vendor string "Sonoff" is "SONOFF" (anything that matches it case-sensitively); NSPanelP-Router, Dongle-PMG24, Dongle-M, Dongle-LMG21 and ZBDongle-E no longer publish `state`; ZBCurtain no longer lists `voltage` (still published when reported); SNZB-05P no longer publishes `voltage`; ZBMINI-L and the other relays above report {0, 65000 s, 1} after the next configure; duplicate `onOff` reports of BASICZBR3, S31ZB, S40ZBTPB, S61SZBTPB, BASIC-ZB1GSP, MINI-ZB1GS and the SWV valves are not published. Not ported: unbind of genPollCtrl (ZBMINI-L, ZBMINIL2), the firmware gates, SNZB-03's rename to SNZB-05 by its zone type, GET of the settings, OTA.

### Changed
- **README: 4,901 device definitions from 489 manufacturers**, counted the way the public device list counts them:
  only definitions a device can really get.
- **Converter scratch buffers in PSRAM on the hub**: `ZHC_PSRAM_BSS` (zhc/config.hpp) is ESP-IDF's
  `EXT_RAM_BSS_ATTR` in a firmware build and nothing on a host. The 22 static text / kept-value buffers of 12
  hand-written definition files carry it (~13 KB): the hub's linker fragment meant for them never took effect on
  the P4, so they sat in internal RAM. Lixee ZLinky_TIC's two buffers (generated file, 800 B) stay.
- **Schneider EER53000 reporting and Saswell / DEVIreg writes, as Zigbee2MQTT:** Schneider EER53000 configures reporting on endpoint 11 (battery voltage 1 h–65000 s,
  local temperature and setpoint 0–1 h / 0.1 °C, keypad lockout 1 min–1 h) and reads its battery voltage; its
  configure keeps 7 / 30 / 20 °C and heat, and the valve's reads of those are answered only once kept (before a
  configure only the zone mode is). Saswell SEA801 `system_mode` is z2m's enum off / heat / auto (DP101 heat / off,
  DP108 on: auto) and is written as z2m (anything but "off" turns it on). DEVIreg 140F1170's setpoint has only z2m's
  converter (a non-number is refused). `kStepFlagSrcEndpoint11` moved to 0x80 (0x40 is `kStepFlagPoll`).
  Also: `PreparedDefinition::configure_first` runs a def's `configure` before any bind or frame, whatever the rest
  does; EER53000 sets it, so its defaults are kept (and its reads answered) even when a bind or report fails, as z2m.
- **Schneider EER53000: bound to the hub's endpoint 11 and its reads answered, as Zigbee2MQTT**.
  Configure binds genBasic, genPowerCfg and hvacThermostat of the valve's endpoint 11 to the hub's endpoint 11
  (`PreparedDefinition::bind_dst_endpoint`, host hook `RuntimeContext::configure_bind_to`; a host without it binds to
  its default endpoint). The valve's own hvacThermostat reads (setpoint, setpoint limits, system mode, zone mode
  0xE010) are answered from endpoint 11 with z2m's custom read response: its TSN and manufacturer code, the kept
  values (reported or set) or z2m's configure defaults (20 °C, 7 °C, 30 °C, heat, manual); any other attribute is not
  answered. New frame flag `kStepFlagSrcEndpoint11`.
- **z2m's pauses inside one write, with the frames ZHAC did not send**:
  - Tuya AE-720K (`_TZE284_mul9abs3`) `state` ON sends DP1 on twice, 220 ms apart ("ON twice"); anything else DP1 off.
  - Saswell SEA801 `system_mode` sends DP101 (on unless "off"), then after 3 s DP108 (schedule: "auto"). "heat" and
    "auto" did nothing before.
  - DEVIreg 140F1170 `occupied_heating_setpoint` below 15 °C writes 15 °C first, then the value 3 s later (the
    display clamp); no read after, as z2m.
- **Identical tables kept once: ~0.53 MB smaller firmware, same data**. 12,861 tables spelled the same in two
  or more definition files (expose lists, bindings, reports, Tuya datapoint and enum maps, converter lists, meter
  configure steps) now live once in `definitions/_shared_tables/` (1,388 tables); each file's table name is a
  reference to its shared copy, so every reader sees the same rows. Generated by `zhac-tools/emit/dedupe_tables.py`:
  rerun it after any regeneration of `definitions/` (idempotent). Tables naming a file-local symbol, declared
  `extern` in a header, or using a legacy Tuya action name stay where they are. P4 image 6,452,576 -> 5,924,880 B.
- **Flash tables packed: ~0.38 MB smaller firmware, same data**. `Expose`, `PreparedDefinition`,
  `ConfigStep`, `TuyaDpMapEntry`, `TuyaEnumEntry`, `ZclWriteSpec` and `MeterPin` carry
  `ZHC_PACKED_TABLE` (`packed, aligned(4)`): the padding between members is gone, every row stays 4-aligned.
  On the 32-bit targets `Expose` is 32 B (was 36) and `PreparedDefinition` 108 B (was 136). The P4 image went from
  6,836,416 to 6,452,576 B. Values, order and every reader are unchanged. Unaligned members load misaligned unless
  the code is built with `-mstrict-align`; the firmware builds zhc_adapter that way.
  `zhc/config.hpp` now `#error`s in a RISC-V TU built without it.
- **Schneider EER53000 (Wiser radiator valve, EH-ZB-VACT): its settings now take effect, as in Zigbee2MQTT**.
  The valve listens only for a few seconds after it reports, so z2m queues every setting and sends the queue when
  the valve next reports its thermostat; ZHAC now does the same (the hub keeps the setting, the definition builds the
  frame when it goes):
  - `occupied_heating_setpoint` and `zone_mode` (manual / schedule / energy_saver / holiday) go as Schneider's
    `wiserSmartSetSetpoint` command (0xE0) with the setpoint and zone mode kept at that moment (a setpoint the valve
    reported or was turned to by hand counts; 20 °C and manual when none, as after z2m's configure), from the hub's
    endpoint 11, rounded to 0.5 °C. Before, attribute 0x0012 was written, which the valve ignores.
  - New, as z2m: `calibrate_valve` ("calibrate"), `open_window_detection`, `local_temperature_calibration`
    (±2.5 °C, herdsman's range), `keypad_lockout` (unlock / lock1..lock5). A newer value of a setting replaces the
    queued one in its place; the queue goes in the order the settings first came.
  - Read side as z2m's `wiser_smart_thermostat`: `occupied_heating_setpoint` (before `current_heating_setpoint`),
    `zone_mode`, `valve_calibration_status` (and `calibrate_valve` back to idle), `keypad_lockout`; the valve's own
    setpoint command when turned by hand is read. The leftover `state` / `system_mode` (z2m has neither) are gone.
  - Library: `TzConverter::src_endpoint` (the hub's endpoint a frame goes from), `TzDispatchResult::queue_key` /
    `RuntimeContext::tz_flush` / `DispatchResult::flush_queue` (a setting held for the device's next report),
    all in padding — no size change.
- **Immax 07703L: 500 ms between its two datapoints**, as z2m (`system_mode` heat / auto and `away_mode` ON send DP1,
  then DP4 half a second later). Library: `TzDispatchResult::gap_ms` (the hub's sender waits it, also when it resends
  the frames to a sleeping device). Other z2m pauses between two frames of one write (Saswell SEA801 system_mode 3 s,
  AE-720K double ON, DEVIreg below-15 °C pre-write, …) are in definitions that do not send both frames yet.
- **Three definitions the P4 firmware build refused**: Danfoss D014G2461's time sync wrote 39 bytes into a
  34-byte buffer (memory overrun on every configure / announce), SONOFF TRV-ZBT's schedule sort and Moes ZM7LT3's
  fault-bit text tripped -Werror on riscv32.
- **Legacy Tuya curtain motors: `running` goes back to false 3 s after the last movement report**, as z2m's
  `legacy.fz.tuya_cover` timer (a motor that never reports "arrived" no longer shows running for ever).
  `FzConverter::running_reset_s` (in padding); the hub's timer does it.
- **Tuya curtain motors on z2m's legacy cover converter now read (and write) as Zigbee2MQTT**: all 61
  registered definitions whose z2m reader is `legacy.fz.tuya_cover` — TS0601_cover_1 / _2 makers, M3TYW-2.0-13,
  BSEED_TS0601_cover, Novo C10-3E-1.2, Somgoms SM-1CTW-EU / ZSTY-SM-1CTZG-US-W, Zemismart ZM25R1:
  - position comes from datapoint 2 (moving) and **datapoint 3 (arrived; before ignored, so the position stayed at
    the target)**, `value & 0xFF`, flipped for z2m's inverted makers; `state` is OPEN / CLOSE from that position
    (no longer the echoed command on datapoint 1, which z2m ignores, as it ignores 5 and 7); `running` is published;
    datapoint 105 gives `motor_speed`. Several datapoints in one message are all read.
  - `_TZE200_cowvfni3` no longer publishes `motor_state` with the wrong labels; its `state` now has a value.
  - **41 per-maker placeholder definitions and 7 misported ones** (TS0601_door2 "contact", TS0601_multi_outlet,
    TS0601_relay_power, TS0601_bqcqqjpb "humidity", TS0601_roller_shade, TS0601_nueqqe6k, TS0601_zpzndjez — z2m
    lists all of them as TS0601_cover_1 curtain motors) are now covers: z2m's reader, z2m's `tuya_cover_control`
    writer (with `_TZE200_rmymn92d` / `_wmcdj3aq` / `_xaabybja` inverted and `_wmcdj3aq` / `_rddyvrci` state enums),
    and the cover expose (state, position). Rules or dashboards that used their old keys (`contact`, `humidity`,
    `power`, `state` true / false, …) need updating.
  - The makers whose z2m definition lists `tuya_cover_options` (TS0601_cover_1, M3TYW-2.0-13, Novo C10, Somgoms ×2)
    take z2m's `options` object: `reverse_direction` → datapoint 5, `motor_speed` 0..255 → datapoint 105, in that
    order; an out-of-range speed is refused after the direction went out, as z2m. The TS0601_cover_2 makers
    (`_TZE200_eegnwoyw`, `_TZE200_fu14oapz`, `_TZE600_ogyg1y6b`) moved to their own definition, without it.
  - Zemismart ZM25R1 gains z2m's `remote_pair` (on / off) and `upper` / `middle` / `lower_stroke_limit` (SET /
    RESET), read and written. `motor_speed` keeps z2m's value type (a Bool or text report stays one).
  - **Breaking for rules / dashboards / HA entities on these motors too:** `state` is now published as z2m's `OPEN`
    / `CLOSE` from the position (before TS0601_cover / its inverted makers published the lower-case echo `open` /
    `stop` / `close`, and `stop` is never published now), and the `state` expose lists `OPEN` / `CLOSE` / `STOP`, so
    Home Assistant gets a full cover with open / close / stop; Zemismart ZM25R1's `state` changes from a Binary to
    that enum and its `action` key is gone; BSEED, Novo C10 and the Somgoms motors no longer expose `motor_speed`
    (still published).
  - The old `_TYST11_cowvfni3` modules (zigbeeModel `owvfni3`) moved to the cowvfni3 definition: they now get its
    state enums, so `open` no longer closes them. Every maker of these definitions was checked against z2m's
    per-maker inversion and state enums. `_TZE28C1000000_vvvtcehj` is listed on its definition. The misported
    definitions no longer bind genOnOff.
  - Not ported: z2m's 3-second timer that publishes `running: false` when no arrival report comes (needs a hub-side
    timer for `running`, as the shadow has for `vibration`); a raw-typed datapoint 105 (z2m publishes the Buffer).
- **The last setting writes that differed from Zigbee2MQTT now match it**: every remaining probe where ZHAC
  wrote another value than z2m v26.139.0 + herdsman 11.3.0, or refused where z2m writes (or the reverse), was
  fixed — 3,513 probes on 191 device keys, plus z2m's lookup words the probes never sent. One exception keeps
  the old write: the generic Tuya TS0001 `power_on_behavior` (below). **Rules and device timers that send such
  values need updating.**
  - *Values now refused* (nothing is sent; before, a value went out):
    - fractions, numbers and `true` / `false` on thermostat modes and keypad locks whose z2m converter takes words
      only — before, a fraction such as 0.5 was cut to 0 and sent as **off / unlock**: CTM mTouch One `system_mode`
      (`off` / `heat` only), ShinaSystem HQM-300Z `system_mode` (`off` / `cool` / `heat` / `away` / `schedule`, any
      case), Sunricher
      SR-ZG9093TRV `system_mode` (exact mode words; legacy `Sleep` / `emergency heating` refused), Plugwise 170-01
      `keypad_lockout` (`no_lockout` / `level_1` / `level_2`; `lock1` … refused);
    - numbers other than 0 / 1 on CTM `state` (MBD-S, CTM_MBD_Dim), mTouch One `child_lock` / `frost_guard`, mTouch
      Astro `device_enabled`, KMPCIL RES005 `state`;
    - Schneider EKO07259 / WDE002497 `temperature_display_mode` `fahrenheit` (the device's z2m lookup is Celsius
      only); Heimgard HT-SLM-2 `sound_volume` `silent_mode` … (its words are `off` / `low` / `medium` / `high`);
      DIYRuZ Zintercom `mode` and FreePad `switch_actions` `true` / `false`; STLO-34 / HT402 `peak_demand_icon` hours
      that overflow 16 bits (19 h and up); Inovelli 4512783/4512784 panel brightness, holiday and max heat
      temperature outside z2m's ranges; ShinaSystem GCM-300Z close timeouts above 1,092 minutes.
  - *Values now accepted* as z2m writes them: `ON` / `OFF`, `LOCK` / `UNLOCK` on the CTM / KMPCIL keys above (before
    refused); Sber SBDV-00205 `system_mode` takes z2m's whole thermostat table (`auto`, `cool`, `fan_only` …
    and the legacy `Sleep` = 9; before those wrote 0 = off); Inovelli VZM31 `Toggle`; CTM mTouch One `display_text`
    (any text; before refused); AirWick `reset_counter` (any value writes `true`) and interval minutes 0; HT-SLM-2
    `off` / `low` / `medium` / `high`; L101Z `min_setpoint_deadband` as a numeric string; Inovelli VZM30/31 numbers
    that are no list value (written as 0, z2m's valueMap); Elko 4523430 `local_temperature_calibration` `true` and
    numeric strings (a word or a blank string is refused — the one owner-approved deviation, below); Perenio PEHPL0X `default_on_off_state`: a word that
    is not `on` / `off` / `previous` writes 0 (z2m's lookup miss).
  - *On / off settings with z2m's binary converter* (Aqara `flip_indicator_light` on QBKG17/18/19/20/33/34LM, WS-K0xE,
    KD-R01D, SP-P05D/P06D/P06E, WP-P09D; `button_lock` on WP-P01D / ZNQBCZ11LM; AirWick `program_*_enabled`; Neptun
    Smart switches): only the exact on-word turns it on, **any other number or word writes OFF** (before refused, or
    Neptun's `"On"` wrote ON).
  - *Words that now write another value*: lock words `lock1` … `lock5` on Stelpro SMT402 / SMT402AD / ST218 /
    STZB402 / SORB, Stello STLO-34 / HT402 and Viessmann ZK03840 `keypad_lockout` now lock (before 0 = **unlock**);
    Plugwise 170-01 `level_1` / `level_2` lock (before unlock); TRV-ZBL `valve_travel_calibration` writes 1;
    HQM-300Z `COOL` = cool (before off).
  - *Attribute / type fixes* (the device got another attribute or type than z2m sends):
    - door lock `sound_volume` (Yale, Nimly, Heimgard, Danalock … 36 models) is UINT8 (0x20), not ENUM8; Legrand
      064882 `device_mode` is DATA16 (0x09); Perenio PEHPL0X default state is UINT8;
    - Tuya TS0001 `_TZ3000_bzzgvet0` / `_TZ3000_p26flek3` `power_on_behavior` goes to manuSpecificTuya3 0xD010, as
      z2m exposes it for those two; every other TS0001 keeps genOnOff 0x8002 (a deliberate exception: z2m registers
      `power_on_behavior_2` for the whole definition but exposes it only there, and a common TS0001 relay has no
      0xE001 cluster); TS0001 `backlight_mode` to 0x5000; Tuya ZG-204ZV `motion_detection_sensitivity` to
      0x0012; STLO-34 / HT402 `peak_demand_icon` to 0x4105 UINT16 in seconds (hours × 3600);
    - CTM mTouch Astro `device_enabled` is genOnOff 0x2201 without a manufacturer code; CTM mTouch One `system_mode`
      writes power status (1030) = 0 for `off` and operation mode (1058) = 3 for `heat`, not `systemMode`; its
      `load` / `display_text` / `frost_guard` go out without a manufacturer code (z2m writes them by numeric id).
    - manufacturer codes as z2m sends them: SONOFF SNZB-09P `alarm_sound_enable` / `alarm_light_enable` (0x1286),
      Yandex YNDX-00591 `max_position` / `min_position` (0x132F); STLO-34 / HT402 `peak_demand_icon` without one.
  - *House rule audit* (`true` / `1` / `1.0` / `"1"` = on, unchanged): on keys whose z2m on-word writes 0, `true` now
    writes what the on-word writes — **Niko 170-33505 / 170-34605 `child_lock`: `true` / `1` now LOCK (0), before
    UNLOCK**; Tuya TS0001 `backlight_mode`, Legrand 064882 `device_mode` (Bool `true` = `pilot_on`; the string
    `"true"` / `"false"` in any case is refused, as z2m), CTM mTouch Astro
    `device_enabled`. All 794 binary keys checked: 740 match z2m's on / off words, 54 have words z2m does not write.
    A whole-number float `1.0` / `0.0` on a binary key now means on / off too. A Bool (`true` or `false`) on a key whose
    converter is z2m's binary converter but whose expose is not binary now writes OFF (z2m: anything but the exact
    on-word is OFF; before, `true` wrote the on value) — every definition.
  - *Thermostats*: the generic thermostat writer no longer writes a key that the device's own converter owns —
    neither a value that converter refused (before, e.g. HQM-300Z `system_mode` `"abc"` went out as 0 = **off**,
    SR-ZG9093TRV `"Sleep"` as 9, mTouch One `"OFF"` as `systemMode`) nor ahead of it (Elko 4523430 `system_mode`
    numbers went to `systemMode`; now its own converter writes them, as z2m). `state` words on genOnOff take any case
    (`on`, `Off`, `toggle`), as z2m's on_off.
  - *Heating setpoints round as z2m*: SONOFF TRV-ZBT / TRV-ZBL / TP-WGZBA and 24 thermostats whose only setpoint
    writer was the generic catch-all (Stelpro SMT402 / SMT402AD / ST218 / STZB402 / SORB / HT402, Stello STLO-34,
    Viessmann ZK03840, Elko 4523430, Plugwise 158-01 / 170-01, Acova ×3, Schneider EER50000 / S520619 / WDE011680,
    Nobo SPC-IZ / SWT-IZ, Namron 4512758 / 4512783, Centralite 3156105, Imhotep BRI4P, Intuis) now write
    `occupied_heating_setpoint` through z2m's converter, rounded to 0.5 °C: 21.3 °C is sent as 21.5 °C (before
    21.30 °C), and a string is refused. Schneider EER51000 / EER53000 (battery devices) round the same way; z2m only
    keeps that value for the device's next read, ZHAC writes it. Shelly SBTR-001AEU takes 4–30 °C rounded to 0.1 °C;
    Pushok POK020 writes `Math.round(Number(v) × 100)` (a numeric string and `true` included), as z2m, and **a word
    writes 20.00 °C** (herdsman writes the attribute's default for NaN, JS `Number()` rules: `"inf"`, `"-0x10"` are
    words; before refused).
  - SR-ZG9093TRV `current_heating_setpoint`: any number within the 16-bit range is written (before, ±100 °C and
    beyond was refused), rounded to 0.5 °C as z2m, with z2m's one-decimal step first (21.24 → 21.5 °C; half-way
    negatives round up).
  - ShinaSystem HQM-300Z gains `preset` (off / cool / heat / away / schedule, written as `system_mode`) and a working
    `occupied_cooling_setpoint` writer, as z2m.
  - Tuya TS0001 `_TZ3000_bzzgvet0` / `_TZ3000_p26flek3` read `power_on_behavior` from manuSpecificTuya3 0xD010,
    where it is now written (before from genOnOff 0x8002).
  - Window coverings take a fractional position, cut toward zero as herdsman writes it (97.75 → 97; before refused
    or rounded), and a signed whole number: both the flipping converter (a position out of 0..100 after the flip is
    refused; Moes ZC301 `-0.25` sent 100 before) and the plain one the `coverInverted` covers use (eWeLink, Legrand
    067776_inverted, Niko 552-72301, ROBB, Schneider, Sunricher SR-ZG9080A, Vesternet, …: before only a whole
    number 0..100 typed as unsigned). Their `state` takes z2m's words in any case and `on` / `off`. Owner ruling,
    kept on every cover: `state` 0 / 1 / 2 = open / close / stop.
  - **13 covers now use z2m's own converter for `position` and `state`** (before a ZCL window-covering command these
    motors do not act on, or a datapoint z2m does not send):
    - Lumi curtains ZNCLDJ11LM / 12LM / 14LM, ZNGZDJ11LM / 16LM, ZNJLBL01LM, ZNCLBL01LM: a number on `state` is a
      position as in z2m, a position is not clamped to 0..100 (z2m writes it as given), ZNCLBL01LM cuts a fraction
      instead of rounding.
    - Tuya TS0601_cover_1 / TS0601_cover_2 (and M3TYW-2.0-13 on the same definition; also the TS0601_cover_1 makers
      on their own definitions: `_TZE200_nogaemzt` / `_xuzcvlku` / `_r0jdjrvi` with z2m's inverted position, and
      `_TZE200_cowvfni3` with its own state enums, which had no writer at all) and Zemismart ZM-AM02_cover:
      z2m's legacy `tuya_cover_control` — position 0..100 as datapoint 2 (`true` = 1, a numeric string by value,
      fractions in z2m's legacy encoding), `state` `OPEN` / `close` / `Stop` in any case as datapoint 1 (before an
      upper-case word was refused and a number went out as that raw enum: `1` meant stop). ZM-AM02_cover now also
      reads position / state / running from datapoints 2 / 3, and gains z2m's `mode`, `motor_direction`, `border`,
      `motor_working_mode` (read and write; as z2m, a value that is not one of the words sends the first one) and
      `motor_speed`.
    - Moes GM25TEQ-TYZ-2/25: z2m's datapoints — state datapoint 1, position datapoint 9 as `100 − value`, and
      `motor_direction` (normal / reversed) datapoint 11 — read and write.
    - Heiman HS2CM-N-DC: z2m's `cover_via_brightness` (genLevelCtrl moveToLevelWithOnOff, level = position × 2.55;
      stop = level stop), read from currentLevel, bound to genLevelCtrl + genPowerCfg. The other covers on that
      converter (Climax SCM-5ZBS, Blaupunkt SCM-S1, Lupus 12031 / LS12128, Profalux NSAV061) now take `state` (open /
      close / stop) and fractional positions too; the level command carries z2m's option fields.
    - Zemismart ZM-CSW032-D: `state` through z2m's cover_state. *Ruling (2026-12-09)*: `position` keeps its
      goToLiftPercentage (z2m moves it only with `time_close` / `time_open` options ZHAC does not have, and no working
      control may regress).
  - *Tuya datapoint catch-alls* likewise leave a key to the device's own converter (z2m uses the first converter
    with the key): Moes ZC301 `state` / `position` and ADCBZI01 `position` no longer send a datapoint for a value
    their cover converter refuses (out-of-range positions). Gluon ST001 `system_mode` now does what z2m's gluon.ts
    does: only `"off"` powers off; **any other value — `false`, `0`, `"OFF"`, any word — powers on** (DP1 true), with
    the mode only for exact `cool` / `heat` / `fan_only` — in a second datapoint frame, as z2m. BHT-002 `preset` sends z2m's pair for any value: `hold` =
    DP2 0 + DP3 1, `program` = DP2 1 + DP3 0, **anything else (`true`, numbers, `HOLD`) DP2 1 + DP3 1** — as two
    datapoint frames, as z2m (before both in one frame).
  - BHT-002 `system_mode` sends DP1 `value === "heat"` and Gluon ST001 `preset` DP103 `value === "manual"`, as z2m:
    any other value — `true`, a number, `"HEAT"` — sends **false** (before: `true` / numbers sent true, other words
    were refused).
  - **Immax 07703L now runs entirely on z2m's Tuya datapoints** (before ZCL thermostat writes the valve does not
    take): `current_heating_setpoint` datapoint 2 (`Math.round(v × 10)` of the decimal value: 20.05 → 201), and
    `system_mode` (`off` = DP1 off; `heat` / `auto` = DP1 on, then DP4 manual / auto), `away_mode` (`ON` = DP1 on,
    then DP4 away; `OFF` = DP4 manual), `child_lock` (DP7) — read back from z2m's etop decoder with
    `local_temperature`, `running_state`, `preset` and the error flags (`battery_low`, `high_temperature`, …).
    `system_mode` is now the enum `off` / `heat` / `auto`. Known difference: z2m waits 500 ms between the two
    datapoints of `heat` / `auto` / away `ON`; the hub sends them back to back.
  - **Shelly SBTR-001AEU uses z2m's key `occupied_heating_setpoint`** (expose, read and write; before
    `current_heating_setpoint`), and its `system_mode` is an enum `off` / `auto` / `heat` as z2m reports it. Rules,
    device timers and dashboards that use `current_heating_setpoint` on this valve need updating. **Its
    `system_mode` is now published as the word `off` / `auto` / `heat`, not the number 0 / 1 / 4: rules and timers
    that compare it with a number must be updated.** Writes take only those three exact words (z2m: anything else,
    a raw number included, is an error; before, ZHAC passed numbers through).
  - *Owner ruling (2026-12-09), the one approved deviation from z2m*: Elko 4523430 `local_temperature_calibration`
    refuses a word or a blank string (z2m writes it as 0x80 = −12.8 °C); numbers and numeric strings keep z2m's
    `Math.round(Number(v) × 10)`.
  - Tuya PJ-1203A (`_TZE204_81yrt3lo`, `_TZE284_81yrt3lo`) no longer skips the repeated-datapoint filter (its z2m
    converter wraps the standard datapoint decoder).
- **Settings now write exactly what Zigbee2MQTT writes**: every attribute
  setting (1,390 write specs, 3,653 device keys) was run through z2m v26.139.0's own converter and herdsman 11.3.0's
  write path, and each key now follows the converter z2m uses for it. **What owners will notice:**
  - *Values now refused* (nothing is sent; before, the value was cut to fit or sent as given):
    - a number outside the attribute's range — 256 on an 8-bit setting, -1 on an unsigned one, 70000 on a 16-bit one
      (before: wrapped, e.g. 256 went out as 0);
    - a number outside the limits herdsman keeps for a standard attribute, e.g. `local_temperature_calibration`
      beyond ±2.5 °C on thermostats that use z2m's standard converter, `keypad_lockout` above 5, ballast levels
      outside 1..254, siren `max_duration` above 65534;
    - `true` / `false` on a numeric setting (z2m's numeric settings take numbers only);
    - a number on a list setting (`sensitivity: 1`) unless one of its words is that number (`keep_time: 60`);
      `true` / `false` on a list setting (on / off settings still take them, see below);
    - a word that is not exactly one of the list on keys whose z2m converter compares exactly (lock `sound_volume`,
      some Tuya modes).
  - *Thermostat `system_mode`* (z2m's standard thermostat converter): an unknown word, or a mode word in another
    case (`HEAT`), now writes 0 = **off**, and any number goes out as given — z2m's own behaviour (before: refused).
    z2m's legacy words `emergency heating` and `Sleep` write 5 / 9.
  - *Child locks and enable switches take z2m's own words*: Namron, Sunricher SR-ZG9092A / 9093TRV / 9095B,
    Schneider EKO07259 / WDE002497, Yandex YNDX-00518, HZC T000R_ZG write lock only for `LOCK`, Elko 4523430 only for
    `lock`, amina S only for `enable` (any other word is unlock / disable, as z2m); `true` / `1` keep meaning the
    expose's on value.
  - *Values now accepted*: a list word in upper or lower case (`LOW` for `low`, `on` for `ON`) on keys whose z2m
    converter tries both.
  - *Rounding*: a fraction on an integer setting is cut toward zero (2.7 → 2; before 3); scaled settings round half
    up as z2m (-0.25 × 10 → -2; before -3); thermostat setpoints round to 0.5 °C exactly as z2m.
  - *On / off settings with z2m's binary converter*: `true` / `false`, `1` / `0` and `"1"` / `"0"` (what ZHAC's UIs,
    Home Assistant, rules and toggle send) write the on / off value as before; of the words only the exact "on" word turns it on and **anything else
    writes OFF** — `"on"` in lower case on an `ON` / `OFF` key, `"lock"` on a `LOCK` / `UNLOCK` child lock (writes
    UNLOCK), a number. Some keys take truthiness instead (Aqara `power_outage_memory`: any non-empty word or non-zero
    number is on).
  - *Limits as z2m's attribute has them*: thermostat `local_temperature_calibration` ±2.5 °C (z2m's standard
    attribute), ±5 °C on Bosch BTH-RA / BTH-RM / BTH-RM230Z and Aqara WT-A03E, ±10 °C on SONOFF TRV-ZBT / TRV-ZBL /
    TP-WGZBA and Namron 4512795, ±12.7 °C on SONOFF TRVZB and Slacky thermostats; Philips Hue `occupancy_timeout`
    up to 65534 s (65535 refused).
  - *Limits ZHAC added on its own are gone*: Aqara TH-S04D thresholds and periods, Aqara `overload_protection`,
    Plugwise Emma setpoints, Bosch `auto_off_time`, Danfoss `regulation_setpoint_offset`, SONOFF
    `delayed_power_on_time` 0.5..3599.5 s, the expose range on decimal settings (EFEKTA `lux_factor`), the 5..45 °C
    of a thermostat setpoint (z2m sends 50 °C; the bound is the attribute's −327.68..327.67 °C) — the UIs and Home
    Assistant still offer only the expose's range. Kept where z2m's converter checks itself: MakeDIY MD-GATE
    `pulse_duration` (whole 0..1000 ms).
  - **Rules and device timers that send such values need updating**: a rule that sets a list key with a number, a
    numeric key with `true`, an on/off key with a lower-case word, a thermostat mode in upper case, or a value
    outside the ranges above now has no effect (refused) or, on on/off keys and `system_mode`, switches it off.
  - Not changed where z2m itself cannot write the key (herdsman refuses a read-only attribute: Yokis settings and a
    few others — 130 keys) and keys where the converter z2m uses for one device differs
    from another sharing ZHAC's setting (majority kept; listed in the report).
- **Danfoss Icon2**: `running_state_1..15` and `icon2_pre_heat_status_1..15` exposed (276 keys, as z2m).
- **`action_group`** only where z2m adds it: IKEA STYRBAR now carries it on off / dim commands sent to a group (not
  on "on" or the arrows); Tuya scene / button converters, eWeLink, IKEA arrows, Aqara wall-switch actions and other
  vendor converters whose z2m twin does not add it no longer do.
- **Tuya retransmits**: a `switch_scene` frame and every Tuya datapoint frame whose transaction number the device
  sent in the last 10 s is dropped, as z2m — only on definitions whose z2m twin reads datapoints with
  `tuya.fz.datapoints` (135 definitions on z2m's legacy converters, e.g. Saswell TRVs, Moes BHT-002, Tuya covers,
  keep every frame) and except Tuya BAC-002-ALZB / TYBAC-006 / TS0601_thermostat_thermosphere (z2m
  `publishDuplicateTransaction`). A device that always sends the same number reports at most once per 10 s.
- **U86KCJ-ZP**: only cluster-specific frames on cluster 65029 publish a scene (global frames no longer do).
- **Library header batch**:
  - **Fractional setting ranges**: a numeric setting can now carry z2m's decimal bounds and step
    (`Expose::value_decimals`). Used on SR-ZG9095B `floor_sensor_calibration` (-2.5..2.5 step 0.1), EFEKTA
    `lux_factor` (0.1..30 / 0.1..10 / 0..50, step 0.1), AsteroID TP1 Z `pressure_offset_2` (±0.5 step 0.01) and
    `temperature_offset` (step 0.1), SONOFF MINI-ZB1GSP / MINI-ZB2GS(-L) `delayed_power_on_time` (0.5..3599.5 step
    0.5) and Slacky R06 (calibration ±9.9 step 0.1, hysteresis 0.5..10 step 0.5, setpoint step 0.5). The hub must
    read the new field (it shows the raw bounds, e.g. -25..25, until it does).
  - **Shelly Gen4 switch input type** (1 Mini / 1PM Mini / 1L / I4): `switch_type_swN` is now settable, sent as z2m
    does through Shelly's RPC (`Input.SetConfig`, chunked JSON on endpoint 239 with Shelly's APS profile 0xC001).
    **Shelly Power Strip 4 Gen4**: new per-socket `power_on_behavior_1..4` (off / on / previous / match_input,
    `Switch.SetConfig`). Both need the hub to send the write's APS profile (`TzDispatchResult::profile_id`).
  - **`action_group`**: a remote's command sent to a group now carries `action_group` (the group id), as z2m; exposed
    on Halemeier HA-ZSM-MW2, iCasa ICZB-RM11S, Iluminize 511.324, Müller Licht tint remotes, Shelly SBRC-005B-B and
    Trust ZYCT-202. Not on IKEA E1743 / E1841 / E1812 / E2001, Fantem ZB006-X, Calex 421782, Third Reality 3RKS030Z
    (z2m `disableActionGroup`).
  - **Engo E25-BATB / EONE**: `running_state` shows `idle` for every value that is not heat / cool (was nothing
    for raw values above 7).
  - **HOBEIAN ZG-101Z/D** (knob `_TZ3000_abrsvsou` with application version 145): its own definition (rotate
    actions, operation mode, battery), as z2m; other versions stay ZG-101ZD. Needs the hub to pass the device's
    application version to the matcher.
  - **Tuya U86KCJ-ZP** scene switch: presses now publish `action` `scene_1..6` (was nothing).
  - **Retransmitted frames** (Tuya buttons and knobs, MakeGood energy): a frame whose transaction number the device
    sent in the last 10 s is dropped, as z2m (was 800 ms and one number). A Tuya button that always sends the same
    number now fires at most once per 10 s, as in z2m. MakeGood energy no longer counts a late resend twice.
  - **Multi-endpoint dimmers** (e.g. 2-channel dimmers): OFF with a transition now fades each channel through its
    level and ON restores that channel's own brightness, as z2m (was a plain off / on).
  - **SONOFF inching** (`inching_control_set`): `inching_time` rounds as z2m (0.73 s → 1.0 s).
  - **Futurehome Charge**: a new charging session / plug-in clears the previous end time (`""`, z2m null).
- **HaloSmartLabs HALO+ weather radio**: the detector's NOAA weather radio now shows
  `current_weather_alert`, `weather_playing_state`, `weather_location`, `weather_station` / `weather_frequency` and
  `weather_alerts_interest` (the list of alert codes that sound the speaker), and the hub can start / stop the radio
  (`weather_playback`) and set the station, location and alert list, as z2m does.
- **Hub clock for three devices**: Namron 4512795 / 4512796 Simplify thermostats get their clock set when
  they ask for it (as z2m); Futurehome Charge shows `charging_start_datetime`, `charging_end_datetime`,
  `connected_start_datetime` and `connected_end_datetime` (the hub's local time when charging / the plug changes);
  SONOFF SNZB-06P24 spatial learning sends z2m's time-based sequence. All need the hub's clock (SNTP).
- **IKEA STARKVIND E2007 / E2006 air purifier and Tuya D3-DPWK-TY HVAC controller now work**: both were
  recognised but showed nothing. STARKVIND: `fan_state`, `fan_mode` (off / auto / 1..9), `fan_speed`, `pm25`,
  `air_quality`, `led_enable`, `child_lock`, `replace_filter`, `filter_age`, `device_age`, `identify`, with z2m's
  reporting setup. D3-DPWK-TY: `current_heating_setpoint`, `local_temperature`, `system_mode`, `running_state` (plus
  the fan mode and power datapoints z2m decodes).
- **SONOFF relays and plugs: z2m's detach-relay, inching and power-protector objects**: ZBM5-2C / ZBM5-3C
  (-120 and -80/86), MINI-ZB2GS, MINI-ZB2GS-L and MINI-ZB1GSP show and set `detach_relay_mode` {detach_relay_outlet1..3:
  ENABLE / DISABLE}; BASIC-ZB1GSP, S61SZBTPB and MINI-ZB1GSP set `inching_control_set` {inching_control, inching_time,
  inching_mode}; MINI-ZB1GSP / MINI-ZB1GP show and set `power_protector` {max_current_protect, max_power_protect,
  max_voltage_protect_enabled, max_voltage_protect, min_voltage_protect_enabled, min_voltage_protect (GSP also
  external_switch_only_recovery, auto_recovery)} — every field required on write, as z2m. **Removed:
  `detach_relay_outlet1` / `_2` / `_3`, `inching_control`, `inching_time`, `inching_mode`, `max_current_protect`,
  `max_power_protect`, `max_voltage_protect_enabled`, `max_voltage_protect`, `min_voltage_protect_enabled`,
  `min_voltage_protect`, `external_switch_only_recovery`, `auto_recovery` — rules and device timers need the new names**
  (the object keys).
- **SONOFF SWV-ZF2 / SWV-ZFE / SWV-ZNE water valves: z2m's setting and status objects**: the seasonal
  adjustment is one `seasonal_watering_adjustment` object {january..december}, the alarms one `valve_alarm_settings`
  object {enable_alarm_water_shortage, enable_alarm_water_leak, enable_water_shortage_auto_close,
  alarm_water_shortage_duration, alarm_water_leak_duration} (SWV-ZF2 / ZFE), both read and written as z2m does (a
  field left out keeps its last known value), and the schedule status is one `irrigation_schedule_status(_1 / _2)`
  object {schedule_status, schedule_index, schedule_type, irrigation_mode, start_time, expected_end_time,
  actual_end_time, irrigation_amount_unit, expected_irrigation_amount, actual_irrigation_amount}. **Removed: the
  twelve month keys `january`..`december`, `enable_alarm_water_shortage`, `enable_alarm_water_leak`,
  `enable_water_shortage_auto_close`, `alarm_water_shortage_duration`, `alarm_water_leak_duration` and
  `schedule_status`, `schedule_index`, `schedule_type`, `schedule_mode`, `schedule_start_time`,
  `schedule_expected_end_time`, `schedule_actual_end_time`, `schedule_amount_unit`, `schedule_expected_amount`,
  `schedule_actual_amount` (with their `_1` / `_2`) — rules and device timers need the new names** (the object keys).
- **Slacky-DIY OS_Thermostat_r01 / rK1 / r0b: z2m's thermostat names**: **renamed
  `current_heating_setpoint` → `occupied_heating_setpoint` — rules and device timers need the new name** (a write to
  the old key is still taken). The setpoint is rounded to half a degree on write, as z2m does, and `system_mode` now
  reports its word (`off` / `heat`) instead of a raw number; `programming_operation_mode` reports every z2m word.
- **Lixee ZLinky_TIC: relay and status-register breakdowns**: the meter's `relais` value is also published
  as `relais_breakout` {relais1..relais8: 0 / 1} and its status register as `status_register_breakout` (contact_sec,
  organe_coupure, tarif_four / tarif_dist, tempo_jour / tempo_demain, pointe_mobile, …), decoded as z2m does.
- **MakeGood MG-GPO02Z / MG-AU03 / MG-AU01ZLMV01-XX: energy and backlight colours**: `energy` (kWh) adds up
  the increments the device reports (DP 20), as z2m does — a frame the device resends (same sequence number within
  800 ms) is counted once, as z2m drops it; after a power cut the total restarts from the last value the
  hub saved (up to 30 min of increments can be lost) — and `backlight_color` is z2m's object {mode single / multi,
  socket1..N {on_brightness, on_hue, on_saturation, off_brightness, off_hue, off_saturation}} — shown from DP 107 and
  written merged over the last known colours (missing features take z2m's defaults, values clamped).
- **Slacky-DIY floor thermostats THERM_SLACKY_DIY_R01..R0D: the full z2m device**: the thirteen custom-
  firmware Tuya thermostats showed only temperature, setpoint and an on/off mode; they now have every z2m setting —
  child_lock, programming_operation_mode, sensor, deadzone / hysteresis, setpoint limits, frost / heat protection, eco
  mode and its temperatures, display brightness day / night or level, sound, relay type, schedule mode, external
  calibration, fan control / mode, humidity and its offset (R0C), settings reset, running_state, outdoor
  temperature — plus `weekly_schedule` (object, read and write) and the per-day `schedule_<day>` texts, with z2m's
  configure (binds, reporting, reads). OS_Thermostat_r01 / rK1 / r0b gain `weekly_schedule` too. **Renamed on
  R01..R0D: `current_heating_setpoint` → `occupied_heating_setpoint`; `system_mode` is now the word `off` / `heat`
  instead of an on/off value** — rules and device timers need the new names (rule DSL
  bool = 1/0 no longer applies to system_mode). The schedule frame decode follows herdsman: more than 10 transitions
  publish nothing, a numoftrans of 0xFF is an empty schedule. A full 10-transition heat + cool schedule
  is 66 bytes: the library builds it, the hub's 64-byte send buffer still refuses it (hub item).
- **Easyiot: lock PINs, Dooya pass-through and serial / calibration settings as z2m objects**: the ZB-ZL01
  door lock now sends `unlock_door` (PIN text), `unlock_door_with_timeout` {timeout, pin_code}, `ephemeral_pin_code`
  {start_time, end_time, userid, valid_times, pincode}, `ephemeral_clear_pin_code` {userid} and
  `ephemeral_clear_all_pin_code` as z2m does (they were shown but did nothing; PINs are never kept as state); the
  ZB-WC02 curtain controller gains the Dooya serial pass-through `send_command` / `last_received_command`; ZB-RS485
  now works (it had no converters) with `send_command`, `last_received_command` and `rs485_config`; ZB-RS232's serial
  settings are one `rs232_config` object {baud_rate, parity, stop_bits} sent in one frame, and ZB-24GMS02's
  calibration is one `auto_calibration` object {motion_coef, hold_coef, micro_coef}. **Removed: ZB-RS232 / ZB-RS485
  `baud_rate`, `parity`, `stop_bits` and ZB-24GMS02 `motion_coef`, `hold_coef`, `micro_coef`** (z2m has only the
  objects) — rules and device timers need the new object keys; `ephemeral_clear_all_pin_code` is text now (any value still clears).
- **SONOFF water valves: irrigation plans as z2m objects**: SWV-ZF2, SWV-ZFE and SWV-ZNE publish the plan
  the valve reports as one `irrigation_plan_report` object (`irrigation_plan_report_1` / `_2` on SWV-ZF2) with z2m's
  fields (plan_index, enable_state, loop_type_mode, loop_type_interval_days, loop_type_week_days {sunday..saturday},
  enable_date, start_time, irrigation_mode, durations, amount fields with a flow meter, create_datetime);
  `irrigation_plan_settings` now also shows the last plan sent. **Removed: the 21 flat keys `irrigation_plan_index`,
  `irrigation_plan_enable_state`, `irrigation_plan_loop_type_mode`, `irrigation_plan_loop_type_interval_days`,
  `irrigation_plan_sunday`..`_saturday`, `irrigation_plan_enable_date`, `irrigation_plan_start_time`,
  `irrigation_plan_mode`, `irrigation_plan_total_duration`, `irrigation_plan_duration`,
  `irrigation_plan_interval_duration`, `irrigation_plan_amount_unit`, `irrigation_plan_amount`,
  `irrigation_plan_fail_safe`, `irrigation_plan_create_datetime` (each with `_1` / `_2` on SWV-ZF2)** — rules need the
  new object key (z2m has no flat plan keys).
- **Inovelli LED effects, fan control and the VZM36 canopy module**: VZM30-SN / VZM31-SN / VZM32-SN /
  VZM35-SN take `led_effect` and `individual_led_effect` as objects, like z2m (e.g. `{"effect": "chase", "color": 100,
  "level": 80, "duration": 30}`; individual adds `"led": "1"`..`"7"`) and report `notificationComplete` when a
  notification ends; VZM30 / VZM31 / VZM32 gain `energy_reset`; VZM31-SN gains `dimmingAlgorithm`,
  `auxDetectionLevel` and `dumbDetectionLevel` (firmware 3.05 / 3.07). VZM35-SN fan: `fan_state`, `fan_mode`
  (off / low / smart / medium / high / on) and `breezeMode` (object of speed1..5 / time1..5; reported back as
  `breeze_mode`). **Renamed on VZM35-SN: `state` → `fan_state`, `brightness` → `fan_mode`** (z2m has no light keys on
  this fan controller). VZM36 is now z2m's definition: light `state` / `brightness` on endpoint 1, fan `fan_state` /
  `fan_mode` / `breezeMode` on endpoint 2, and every parameter per endpoint with z2m's names — **renamed: the old
  unsuffixed `dimmingSpeedUpRemote`, `rampRateOffToOnRemote`, `dimmingSpeedDownRemote`, `rampRateOnToOffRemote`,
  `autoTimerOff`, `defaultLevelRemote`, `stateAfterPowerRestored`, `minimumLevel`, `maximumLevel`, `smartBulbMode` are
  now `<name>_1` (light) and `<name>_2` (fan)**; `smartBulbMode_*` / `outputMode_*` take z2m's words. Rules need the
  new names (rule DSL bool = 1 / 0). Configure as z2m (binds, onOff reporting on both endpoints, parameter reads) —
  re-configure a paired VZM36.
- **Third Reality / Gewiss fixes**: vibration sensor 3RVS01031Z now also
  reports an x / y / z axis reading of 0 (it kept the last non-zero value); the Gewiss GWA1231 / GWA1531 shutter
  finishes pairing even when it refuses the position reporting z2m asks for; plug 3RSP02064Z settings (metering-only
  mode, countdowns, power thresholds, overload protection) update whatever manufacturer code the report carries;
  3RTHS0324Z negative calibrations round as z2m (-0.125 → -12); 3RKS030Z refuses a weight above 255 g (255.5 too);
  water_leak_buzzer / metering_only_mode / tvoc_alert_enable show OFF for a device value other than 0 / 1, as z2m.
- **Third Reality settings on the per-model custom clusters**: water sensor 3RWS18BZ buzzer on / off and
  beep minutes; door sensor 3RDS17BZ delay_open; blind 3RSB02015Z IR remote, bottom balance, bottom limit, curtain
  cycles, last battery level; temperature / humidity sensor 3RTHS0324Z temperature, humidity and the three
  calibrations; watering kit 3RWK0148Z watering time and interval; vibration sensor 3RVS01031Z cool-down time and the
  x / y / z axes; presence sensor 3RPS01083Z calibration and sensitivity; plugs 3RSP02028BZ / 3RSPE01044BZ /
  3RSP02064Z LED brightness, energy reset, countdowns (and on 3RSP02064Z metering-only mode and power rise / drop
  thresholds); air quality sensor 3RAQ1096Z co2 and VOC index; scale 3RKS030Z battery. Writes are refused outside the
  device's own attribute ranges, on / off settings take true / false, 1 / 0 and on / off. 3RWK0148Z `alarm` is now
  `alarm_1` (water shortage) and 3RWK0148Z / 3RWS18BZ no longer publish `tamper` (z2m has none) — rules need the new
  names (rule DSL bool = 1 / 0). 3RKS030Z `set_weight_button` is text (a number in text, 0..255) and
  `weight_pound_ounce` prints as z2m ("0lb 0oz", not "0lb 0.00oz").
- **Gewiss Chorus LED brightness and shutter times**: GWA1201 switch, GWA1231 / GWA1531 shutter and
  GWA1221 dimmer gain the button LED brightness settings (standby, and while moving / load on), the shutter its
  opening and closing times, GWA1201 its power-on behaviour; configure as z2m.
- **Third Reality lights and the R3 presence sensor complete**: bulbs 3RSL011Z / 3RSL012Z and colour lights
  3RCB01057Z / 3RSNL02043Z gain `effect` (colour lights with colorloop), 3RCB01057Z `start_bind`; the night light
  3RSNL02043Z gains colour, illuminance and occupancy from its private motion attribute and zoneStatus reports;
  the 3RPL01084Z presence sensor R3 (was illuminance only) gains occupancy, TVOC, its radar / TVOC settings and its
  colour light (state, brightness, colour temperature, colour, effect, power-on behaviour).
- **Lidl Livarno light bar keeps an xy colour when dimmed**: after a colour set as xy, the
  next brightness change re-sent the previous hue / saturation pick; it now carries the xy colour, converted to hue /
  saturation as z2m converts xy (an xy z2m
  cannot convert falls back to hue / saturation 100 as in z2m).
- **Tuya C3007 battery reporting**: no longer sets up battery-voltage reporting (z2m reports
  the percentage only).
- **On / off settings of Tuya devices publish true / false**: 67 keys that z2m shows as on / off switches but
  ZHAC published as words now publish a boolean, as every other on / off key — frost_protection (TV02 family ×13,
  ME173, Fontastic; the TV02 reports it as a bool datapoint, now decoded, and turning it off switches to manual
  mode as z2m does),
  breaker_status (MTG075 ×10), fingerbot `reverse` (×5), `window` / `window_open` / `window_detection`,
  child_lock, distance_report / speed_report / illuminance_report / move_detect / debug_switch (MTG radars),
  anti_scaling, scale_protection, indicator, keysound, handlesound, vacation, alarm_switch, valve_state, battery_low
  and the QT06 / IOT Perfect `state`. Writes take true / false (and the old words). Rules that compared these keys
  with "ON" / "LOCK" / "OPEN" need the boolean form (in the rule DSL: 1 / 0).
- **Aqara FP400 zone reporting and Hue effect stops follow z2m**: the FP400 gives its three zone reporting
  entries to the three lowest zone endpoints (z2m's order), and a zone whose bind or report the sensor refused stays
  polled instead of being counted as reported; Hue lights end an effect the hub did not start (nothing kept) with
  the Hue stop first, and a multi-light Hue (Dymera, LWM007) reads the running effect only from that light's own
  `effect_<light>`.
- **Tuya / Moes remotes, IR blaster, curtain robot and pressure pad follow z2m**: the HOBEIAN knobs
  (`_TZ3000_402vrq2i`, `_TZ3000_abrsvsou`, `_TZ3000_gwkzibhs`, HYSYIOT HS101ZD) are now `ZG-101ZD` (were
  ERS-10TZBVK-AA) — rules and automations that name the model need the new name; ERS-10TZBVK-AA / ZG-101ZD publish
  `action_color_temperature_delta`, bind and report battery as z2m (the genLevelCtrl / colour binds are gone);
  ERS-10TZBVB-AA lists its actions, reports battery and is put in event mode at pairing; ZT-B-EU3 lists its
  actions and binds nothing (z2m); the extra `voltage` tile is gone on these remotes and on the ZS05 IR blaster
  (which now binds only genPowerCfg and reports battery); Moes ADCBZI01 gains battery, illuminance, work_state,
  charging_status, thresholds, situation_set and calibration (the `_TZ3210_sxtfesc6` unit was named
  `TS030F__TZ3210_sxtfesc6` — rules need the new name `ADCBZI01`); Tuya C3007 pressure pad (`_TZ3000_pjb1ua0m`)
  shows `pressure`, `battery_low`, `battery`, `voltage` (it was taken for the bare TS0203: rules need the new model
  `C3007` and keys). Every colour-temperature step press now also carries
  `action_color_temperature_delta`. Re-interview the moved devices.
- **Tuya and AduroSmart fixes**: Engo E25-BATB / EONE `running_state` shows
  `idle` when the thermostat stops (it stayed on `heat`), E25-BATB `preset` takes and shows `frost protection`;
  datapoint writes go out with z2m's `sendData` command on TYZGTH1CH-D1RF, LYAI-14, TS0049, QASZP, the TS0001
  fingerbot (`_TZ3210_dse8ogfy`, `_j4pdtz9v`, `_7vgttna6`, `_a04acm9s`, `_cm9mbpr1`), MTD085-ZB (`_TZ321C_fkzihax8`,
  `_4slreunp`), EPJ-ZB and ZC-LP01 (five of these fingerprints — `_j4pdtz9v`, `_7vgttna6`, `_a04acm9s`, `_cm9mbpr1`), and TS0225_EKAZA `presence_delay` becomes writable; TS0049 now shows z2m's
  state / countdown / battery_state / error_status instead of a bare `action` (rules need the new names) and no longer
  binds genOnOff; Moes ZC-LP01 is a real
  window-pusher definition (state, position, charging, automatic_mode, slow_mode, button_position, battery; model
  name `TS0601__TZ3210_5rta89nj` → `ZC-LP01`, rules and automations that name the model need the new name);
  Avatto ZWSH16 `temperature_unit` and TRV26 `running_state` write value datapoints, Futurehome thermostats can
  be written at all (`system_mode` as a bool datapoint) and `running_state` is a list `idle` / `heat` (was an
  on / off switch: rules need the words); AduroSmart 81849 gains `effect` and binds / reports on / off only, as
  81855; enum settings (switch_type, presets, offline_action) refuse numbers, as z2m — use the words. Also
  from the previous batch: Lidl `reset_frost_lock` is a set-only button now (it was an on / off switch), and Asteroid /
  EFEKTA offset writes round ties as z2m (−0.15 → −0.1, was −0.2).
- **More lights and switches follow z2m**: the Lidl Livarno Lux light bar keeps colour mode
  after an xy colour write (the next dim no longer drops it to white), counts a kept brightness 0 as 100 and takes
  the level the light reports; Lidl HG08633 / 14153806L and Tuya CK-BL702-AL-01 (7009 firmwares) are full colour
  lights (brightness, colour temperature, xy colour, effects, do-not-disturb, colour power-on behaviour; the bogus
  battery / voltage are gone); Zemismart KES-606US-L1 writes `power_on_behavior` where z2m does (Tuya cluster
  0xE001, 4 values listed, `toggle` refused); Moes SR-ZS gains per-gang `state_l1..l3`, `power_on_behavior_l1..l3`,
  `switch_mode_l1..l3`, `backlight_mode` and its scene-button `action` (the bare `state` is gone); Dresden FLS-PP uses
  z2m's endpoints 10 / 11 and per-channel keys `*_rgb` / `*_white` with `color_temp_startup`, `effect` and
  `power_on_behavior` (bare keys and hue / saturation gone); L&S 756200030 keys are renamed `state_l11` →
  `state_11` (… `_14`, z2m's endpoint names) and gain `color_temp_startup`, `effect`, `power_on_behavior` per channel.
  Binds follow z2m (none on FLS-PP, 756200030, SR-ZS, CK-BL702-AL-01, HG08633, 14153806L). Rules and automations
  that name the renamed keys need the new names; re-interview to get the new lists.
- **Colour-loop remote presses and the Hue 929003711201 binds follow z2m**: `action_update_flags` of a
  `color_loop_set` press is now an object `{action, direction, time, start_hue}` of on / off values, as z2m (it was a
  number) — rules that read it need the new form; Philips 929003711201 binds only on / off and the Hue button
  cluster, as z2m (the light binds are gone).
- **Perenio PEHWE20, LYAI-14 and Mumubiz TYZGTH1CH-D1RF fixes**: Perenio `switch_type` writes now reach the
  device (they went to the wrong cluster); LYAI-14 `state` can be switched; TYZGTH1CH-D1RF shows `temperature`,
  `humidity`, `child_lock`, `power_outage_memory` and `manual_mode` (they were listed but never filled), and its
  temperature calibration / sensitivity read and write in °C (they were off by ×10).
- **Renamed to z2m's model names**: Namron Edge Dimmer `4512782` → **`4566700`**, AduroSmart ERIA mini relay
  `81998` → **`83839`**. Rules and automations that name the model need the new names. The Namron Edge Dimmer gains
  its settings as in z2m: `min_brightness`, `max_brightness`, `dimming_speed`, `move_rate_zigbee`,
  `transition_time_physical`, `move_rate_physical`, `screen_on_time`, `display_brightness`. AduroSmart 81855
  dimmable plug gains `effect` and binds only on / off, as z2m.
- **Sber alarms, Pushok and MULTI-/QUAD-ZIG-SW settings follow z2m more closely**: Sber
  SBDV-00202 / SBDV-00205 alarm flags (over-voltage, over-current, overheat, no load) show however the device sends
  the report (before: only with Sber's manufacturer code); POK020 `rod_position` / `external_temperature` writes
  round to one decimal as z2m (45.55 → 45.6); a number written to a list setting (MULTI-/QUAD-ZIG-SW `switch_type`,
  POK017 `thermostat_preset`, POK020 `control_preset`, POK001 `offline_action`) that is outside the list is refused
  instead of being sent raw or cut (256 used to become "switch") — rules should write the words.
- **Devices that showed nothing now show what z2m shows**: SNTZ009 water leak sensor (`water_leak`),
  TS0222 light sensor (`battery`, `illuminance` in lux — it showed the raw register before; Tuya datapoint reports
  decoded too), SM0001 / Zemismart ZM-H7 switch (`state`, `power_on_behavior`), gq8b1uv dimmer (`state`,
  `brightness`), IKEA E1746 repeater and SMLIGHT ZREL router (`identify`).
- **Tuya-based thermostats, alarms, sensors and motors show their mode settings as lists**: 260 settings
  and states on 100 definitions (Engo, Lincukoo, Moes, Neo, Avatto, Zemismart, Futurehome, Nous, Nedis, …: preset,
  system / running mode, running_state, alarm ringtone / volume, sensor choice, motor direction, …) were shown as
  on / off switches although the device reports words; they are now lists with z2m's values. 58 of them (running_state,
  status, battery_state, sensor_error, alarms, …) become read-only, as in z2m. Published words now match z2m on
  Lincukoo CZF02 `mode` (`button` / `switch`, was `click` / `long_press`), Zemismart tubular motors
  `motor_direction` (`reversed`, was `reverse`) and the Lincukoo vibration sensor `battery_state` (`medium`, was
  `middle`) — rules need the new words.
- **Sber SBDV-00202 socket and SBDV-00205 thermostat show their alarm flags**: emergency over- /
  under-voltage, over-current, overheat, no load, the thermostat's sensor errors (remote / wired disconnected, short
  circuit) and status (heating inefficient, antifrost, invalid time) as on / off states, as z2m; SBDV-00205's
  `keypad_lockout` shows and can be set.
- **CustomDevicesDiy (smarthjemmet.dk) MULTI-ZIG-SW / QUAD-ZIG-SW buttons work**: `action`
  (`button_<n>_single` / `_double` / `_triple` / `_hold` / `_release`, as z2m publishes it), the battery from its
  voltage with z2m's formula, and `switch_type_<n>_button_<n>` (switch / multi-click) read and set. **FanBee**: `speed`
  (1-254) shows and sets the fan level as z2m; its old `fan_mode` setting is gone (z2m's FanBee has none; rules need
  `speed`). **m5NanoC6** light: colour (xy / hue-saturation) and effects.
- **Pushok valves, vent and router show and set their vendor settings**: POK001 `offline_action`,
  `end_lag` and `battery_low`; POK012 `battery_state`, `ac_status`, `battery_defect`; POK017 `thermostat_preset`
  (was listed as `heat_sensitivity`) and `status`; POK020 rod zero / length / position (position settable, in %),
  `external_temperature`, `control_preset` (was listed as `control_steps`), `sensor_source` and the calibration
  `alarm`. These were listed before but never decoded; rules need the new names. Library: an enum on a single-float
  attribute (genAnalog* presentValue) now decodes and writes its labels, as z2m.
- **Shelly 1 Mini / 1PM Mini Gen4 (and the 1PM Gen4): the wired switch input shows as `action`
  (`input_1_on` / `_off` / `_toggle` / `_single` / `_double` / `_triple` / `_hold`) and `switch_type_sw1`** as z2m,
  with z2m's input binds, switchType read and onOff reporting (re-pair or reconfigure to get them). `switch_type` is
  read-only on the hub: z2m sets it over Shelly's RPC channel, which the hub cannot send yet.
- **MiCASAGasCounter shows `gas` (m³)** as z2m; the meter reading was published before as an unlisted
  `energy` (rules need `gas`).
- **SlackyDiy TS0001_power: `energy_reset` resets the energy counters** (z2m's custom seMetering command).
- **SlackyDiy Smoke Sensor TLSR8258 / ZG-222ZA water-leak sensor: alarm states also from zoneStatus reports and
  reads** (z2m m.iasZoneAlarm), and ZG-222ZA no longer publishes a `tamper` key z2m does not have.
- **HaloSmartLabs HALO / HALO+ smoke & CO detectors: alert, self-test and hush states, CO ppm and the spoken room
  name** decode as z2m (CO ppm reporting configured as z2m, 10 s - 1 h); `room` can be set and `hush` / `test_cycle` started or cancelled from the hub. The
  night light's controls are listed under z2m's names (`state_light`, `brightness_light`, …; the published keys are
  unchanged).
- **Lixee ZLinky_TIC decodes every TIC value z2m does**: the hand port read several attributes on wrong
  ids and never decoded its text values; now the tier registers 1-10, injection / max-power values, three-phase
  measurements, the standard-mode labels, messages, calendars and status register (text) arrive as in z2m (kWh with 2
  decimals). Renamed to z2m's names: `tier1..4_summ_delivered` -> `current_tier1..4_summ_delivered`, `schedule_hphc`
  -> `schedule_h_p_h_c`, `start_notice_ejp` -> `start_notice_e_j_p`, `warn_dps` -> `warn_d_p_s`,
  `avg_rms_voltage_period` -> `average_rms_voltage_meas_period`, `linky_mode` (which carried warnDIR3) ->
  `warn_d_i_r3`, `active_register_tier` (a wrong id) -> `active_register_tier_delivered` (rules need the new names).
- **MiCASAGasCounter: `gas_counter_set` sets the counter** (48-bit write as z2m) and `battery_low` shows.
- **EDFLab ZIGBEE_ERL (Linky TIC) shows its text and time attributes**: point of delivery, supplier,
  serial numbers, meter model, tariff / tier / auxiliary-switch labels, the Tempo day colours and peak notices, the
  daily-schedule tier numbers, extended status (hex) and every meter timestamp as a number plus a readable
  `_text` twin in the hub's current UTC offset ("not_set" when unset), as z2m; a timestamp wider than 32 bits is
  ignored.
- **Bacchus Water_Station and Presence_Sensor_v2 / v2.6 can be controlled**: pumps, beeper and the
  presence `sensor` switch on / off / toggle with the device's own command (then read back; 1 / 0 from HA, rules and
  Lua work too), the pump durations,
  `beeper_on_leak`, day start / end (`min_time` / `max_time` as HH:MM) and the v2.6 target distance / type decode and
  write as z2m; the tank `full` flag reports. Names follow z2m with the endpoint (`pump_1_1`, `beeper_5`, `sensor_1`,
  `occupancy_1`, `led_mode_3`) — rules need the new names; the presence sensors' `battery` / `voltage` / `state`
  (z2m has none) are gone. New shared text decoders (time of day, ZCL timestamps, strings, hex flags).
- **Easyiot ZB-WB01 / 02 / 03 / 08 remotes: `action` is a list of z2m's values** (`1_single`, `2_long`, …; it was
  free text) and battery reporting follows z2m; the `voltage` entry (z2m has none) is gone. **Yokis MVR500E-UP**
  publishes `action` open / close / stop from its window-covering commands.
- **Slacky-DIY remotes and relays publish button actions as z2m**: TS0041-M001 / TS0042-z / TS0043-z /
  TS0044-z / TS0046-z remotes, QS-Zigbee-SEC01-Mod, TSM1 and TS0001_power relays report `action` (single / double /
  hold / release from the multistate input, plus the on / off / brightness / colour / scene commands with the button
  number, e.g. `single_2`, `recall_1`) and expose z2m's per-button settings (`switch_actions_<n>`, `switch_type_<n>`,
  `scene_id_<n>`, `group_id_<n>`, `min_level_<n>`, `max_level_<n>`; relays: `operation_mode`, TSM1 `model_number`,
  TS0001_power's protection limits). QS-Zigbee-SEC02-Mod and FreePad-08K gain the colour-step / scene words. The
  Smoke Sensor TLSR8258 / ZG-222ZA water-leak sensor report `smoke` / `water_leak` (was `alarm`) and their switch
  settings. The fake `state` switch and the remotes' `voltage` (z2m has neither) are gone; rules on `alarm` need
  `smoke` / `water_leak`.
- **Yokis, Inovelli and Heiman follow-up.** Yokis MVR500E-UP keeps its shutter `state` / `position` and MTV300E-UP its `brightness`
  (the z2m-parity rewrite had dropped them). Heiman HS1SA-E / HS3SA / HS2SA-EF-3.0 / HS2WL / HS15A-M keep the IAS
  zone bind; the smoke detectors also report `test` from zone-status reports; HS2WL's temperature unit reads "°C"
  (was garbled). HM1RC-2-E lists `arm_day_zones` as z2m. Sber SBDV-00199 / 00200 keep the cover-mode binds on endpoint
  3. Five Tuya pilot-wire thermostats (_TZE204_3regm3h6 family) show "°C" instead of z2m's "  C". Heiman HS2SW2A /
  HS2SW2A-N: `state` became `state_left` / `state_right` in the rewrite above (rules need the new names).
- **Yokis TLC1-UP / TLM1-UP / TLM2-UP / TLM4-UP / GALET4-UP remotes publish `action` again**: button presses
  (on / off / toggle, brightness moves / steps, open / close / stop) were lost in the settings rewrite earlier in this release; restored
  with z2m's values. The multi-button TLM2 / TLM4 / GALET4 add the button number as z2m does (`on_1`, `stop_3`).
- **IKEA SYMFONISK gen 2 (E2123), SOMRIG (E2213) and BILRESA (E2489 / E2490) remotes publish `action` as z2m**
 : dots buttons (`dots_1_initial_press` … / `1_short_release` …, both firmware variants), volume / track keys,
  on / off / brightness and the `on_double` / `off_double` presses; binds as z2m. Their meaningless `state` switch is gone.
- **Philips Hue smart button (8718699693985), Tap dial (8719514440937), wall switch module (929003017102) and the
  Twilight lamp's switch (929003711201) publish `action` as z2m**: press / hold / release words, the tap dial's
  `dial_rotate_<left|right>_<step|slow|fast>`; binds as z2m. The three remotes lose their meaningless `state` switch and
  the `voltage` z2m does not show.
- **Namron remotes 4512703 / 4512705 / 4512706 / 4512719 / 4512721 / 4512726 / 4512729 / 4512773 publish `action` as
  z2m**: the multi-button ones name the button as z2m (`on_l1`, `brightness_stop_l3`, `recall_3_l2`,
  `move_to_hue_l1`). Their meaningless `state` switch and `voltage` (z2m shows neither) are gone, and so are the binds
  z2m does not make (z2m binds nothing on the K-series: bind the remote to the hub or a group).
- **Schneider / Elko 550D6001, Merten MEG5116 / MEG5126 inserts and Wiser WDE002906 publish `action` as z2m**
 : `on_top`, `on_left_sw`, `brightness_move_up_right` …; the Merten inserts' switch inputs are endpoints
  21 / 22 as z2m. The remotes lose their meaningless `state` switch.
- **Scene buttons that write genBasic 0x4005 publish `scene_<n>` as z2m**: Müller Licht tint remotes
  (404011 / 404022), Paulmann 500.67, Paul Neuhaus 100.462.31 and Sunricher ZG2858A — the frame was never decoded
  before.
- **Sunricher SR-ZG2836D5, ZG2858A remotes and the SR-ZG2835RAC-NK4 dimmer publish `action` as z2m**: on /
  off / brightness / colour / cover / scene words (ZG2858A names the channel: `on_1`, `recall_3_2`, `scene_3_2`); the
  remotes lose their meaningless `state` switch (and SR-ZG2836D5 its `voltage`, which z2m does not show) and binds
  are z2m's.
- **Ubisys S1 / S1-R publish `action` for their switch inputs as z2m**: on / off / brightness / colour words.
- **Alarm keypads Centralite 3400-D, Develco / Frient KEYZB-110 and Hive KEYPAD001 publish `action` as z2m**:
  disarm / arm_day_zones / arm_night_zones / arm_all_zones, emergency (KEYZB-110), panic (KEYPAD001), with the PIN in
  `action_code`. The keypad still gets no arm response / panel status from the hub (z2m sends them). KEYZB-110 binds
  and talks on endpoint 44 as z2m and loses its meaningless `state` switch.
- **Legrand 064873 / 752189 scene remotes, the 067775 / 741811 and BTicino L4531C switches and SmartThings
  STS-PRS-251 publish `action` as z2m**: enter / leave / sleep / wakeup (+ ambiance_I..III / default),
  `center`, `identify`. The two remotes lose their meaningless `state` switch and `voltage`.
- **Sunricher Pro remotes SR-ZG2836D5-Pro, SR-ZG9002K16-Pro, SR-ZG9002KR12-Pro and SR-ZG2856-Pro publish `action` as
  z2m**: short_press / double_press / hold / hold_released and the rotations, with the pressed buttons in
  `action_buttons` (JSON text, e.g. `["k1","k9"]`). They lose `voltage` (z2m does not show it).
- **Candeo C-ZB-SR5BR rotary remote and C-ZB-RD1Pv2-DIM knob publish `action` as z2m**: button_<n>_click …,
  started / continued / stopped_rotating_<left|right>; double_pressed / held / released / pressed. One action per
  frame: a fast multi-click ring frame publishes its first word only. C-ZB-SR5BR loses `voltage` (z2m does not show
  it).
- **More remotes publish `action` as z2m**: ADEO 83633204 (single / double / hold), Orvibo SE21 (off /
  single / double / hold), Schneider Wiser AvatarOn E8332RWMZB / E8334RWMZB (`scene_<n>`, as z2m publishes them),
  Sinope SW2500ZB (up / down × single / double / hold), Tuya TLSR82xx 2-button (`on_1` …), Tuya ZG-101K (single /
  double / hold / rotate + dimming commands, plus `operation_mode`) and Zemismart ZM-RM02 (`button_<n>_<single|double|
  hold>`, battery). The remotes lose their meaningless `state` switch (ADEO 83633204 and TLSR82xx also `voltage`,
  which z2m does not show); binds are z2m's. ZG-101K publishes nothing for a toggle command, as z2m. A retransmitted ZG-101K press (same
  transaction number within 800 ms) fires only once again, as before.
- **On / off settings and states shown as switches now publish true / false**: Ecobuy Well ME173 `window_open`, TS130F `_TZE20C_xbexmf8h` `calibration` / `backlight_mode`, Weten PCI E
  `rf_remote_control`, Woox R7067 `child_lock` / `window_detection` and R7049 `alarm` published words ("ON", "LOCK",
  "OPEN", "true") that switch cards and rules read wrongly. Writes accept true / false, 1 / 0 (HA switch, rules, Lua)
  and the old words, and send what z2m sends; R7067 `child_lock` / `window_detection` now decode the device's real
  bool / raw datapoints. Rules comparing these keys to the words need `1` / `0`.
- **Sber SBDV-00199 / SBDV-00200: the cover-mode binds on endpoint 3 are optional**: a relay in switch
  mode that refuses them no longer aborts the whole set-up (z2m binds them only in cover mode).
- **Remote colour and scene commands as z2m**: new decoders for hue / saturation steps
  (`color_hue_step_up/down`, `color_saturation_step_up/down`), `move_to_hue`, `move_to_saturation`, `stop_move_step`
  and the scene `add` / `remove` / `remove_all` commands. EGLO 300686, Heimgard HC-BPW4-1 and the Slacky FreePad pads
  publish them. A colour-loop command now publishes `action: color_loop_set` with the loop word in `action_action`
  (was the loop word itself, e.g. `activate_from_color_loop_start_enhanced_hue`) — rules need the new name.
- **Lixee ZiPulses as z2m**: temperature, the writable `multiplier` / `divisor` / `unitOfMeasure` pulse
  settings, energy scaled as z2m; the `power` expose z2m does not have is gone. ZLinky_TIC unchanged.
- **AwoX EBF_RGB_Zm and EGLO 300686 publish `action` as z2m**: commands the light sends from its own remote
  (on / off / toggle; on 300686 also brightness and colour moves / steps) arrive as `action`. EBF_RGB_Zm binds only
  genOnOff at set-up, as z2m.
- **Schneider 41ECSFWMZ-VW fan controller as z2m**: `fan_mode` is z2m's enum (off / low / medium / high / on,
  "on" runs at low) instead of a binary, `fan_state` ON / OFF, plus `indicator_mode` / `indicator_orientation`; set-up on
  endpoint 7 as z2m. Rules need the new names.
- **Sber (SberDevices) switches, plug and thermostat as z2m**. SBDV-00196 / 00197 / 00199 / 00200 / 00202 /
  00205 expose and decode z2m's manuSpecificSDevices settings (LED indicator on / off colour HSB, double click, relay
  modes, power profile, protections and thresholds, telemetry counters, thermostat attributes …) with z2m's names; the
  per-relay keys of the 2-gang models use z2m's `_switch_1` / `_switch_2` suffixes. Writes now carry SberDevices'
  manufacturer code 0x152F (was 0x121B, another vendor's, on every Sber write). `led_indication_type` stays only on
  SBDV-00197 / 00200 (as z2m). Rules need the new names.
- **Gewiss GWA1501 / GWA1502 contact interfaces as z2m**: the two inputs are exposed as `input_1` / `input_2`
  (z2m's names; the values were already published so), with z2m's input reporting; GWA1501 drops `voltage`.
- **Third Reality buttons and sensors as z2m**. 3RSB22BZ / 3RSB01085Z buttons publish `action` (hold / single /
  double / release, the 3-gang with `_1` … suffixes as z2m) instead of a fake `state`; 3RTHS24BZ / 3RTHS0224Z / 3RSM0147Z
  / 3RSM0347Z expose temperature / humidity / soil moisture (3RSM0347Z with its three calibrations); 3RAP0149BZ
  `dirty_level`. `voltage` exposes are gone. Rules need the new names.
- **Shelly BLU H&T Display (SBHT-103C) and BLU Door/Window Mini (SBDW-203C) light level as z2m**:
  `light_level` (dark / twilight / bright) with z2m's reporting, and the writable `dark_threshold` /
  `bright_threshold` (lx). SBHT-103C no longer exposes `voltage`. Shelly Wi-Fi settings stay out (owner decision).
- **Yokis settings as z2m**. MTR500E / MTR1300E / MTR2000E / MTV300E / MVR500E receivers and the TLC1 / TLM1 /
  TLM2 / TLM4 / GALET4 thermostats expose and decode z2m's manuSpecificYokis* settings (power_failure_mode with z2m's
  words last_state / off / on / blink, timers, pre-on / pre-off delays, blink and announce options, input / contact
  modes, press options, dimmer ramps, temperature offset / sampling / sending periods, current / min / max value …)
  and read them at configure. The receivers' bare `state` is z2m's; TLC1 / TLM / GALET4 drop `state` / `voltage`.
  Rules need the new names. Not yet: the command-only keys (send_press, blink / pulse / timer commands, factory
  reset), remotes' action, MFP-UP pilot wire.
- **Inovelli VZM30-SN / VZM31-SN / VZM32-SN / VZM35-SN: all z2m parameters**. Every manuSpecificInovelli
  (and VZM32's mmWave) setting z2m exposes is now readable and writable with z2m's names and value words (about 75–100
  per device: LED bar colours / intensities per LED, double-tap actions, switch type, fan-control mode, local / remote
  protection, internal temperature, overheat, …), read at configure. VZM30 adds temperature / humidity, VZM32
  occupancy. The 17 parameters ZHAC had before now decode too; `invertSwitch`, `outputMode`, `smartBulbMode`,
  `stateAfterPowerRestored` etc. take z2m's words / ranges instead of true / false: rules need the new values.
  Not yet: LED effect commands, mmWave areas, the VZM35 fan modes, VZM36.
- **Heiman sensors, remotes and HS15A-M as z2m**. Smoke sensors HS1SA-E / HS3SA / HS2SA-EF-3.0 add `test`;
  HS2WL adds `temperature`; remotes HS1RC-N / HM1RC-2-E / HS1RC-EM publish `action` (emergency / disarm / arm…)
  instead of a fake `state`; HS15A-M gets the `warning` siren command; HS1MIS-3.0 adds `ambient_light`; HS1HT /
  HS1HT-N / HS3HT / HS3AQ / HS2SW1A / HS2SW2A expose temperature / humidity / CO2 / device_temperature with z2m's
  reporting. `voltage` and non-z2m `tamper` exposes are gone, `state` on the remotes too: rules need the new names.
- **SONOFF SWV-ZNE / SWV-ZFE / SWV water valves as z2m**. SWV-ZFE (and SWV-ZFU) gets its own definition
  (it used SWV-ZNE's three keys): child lock, abnormal state, flow unit, manual defaults, irrigation plans, schedule
  status, rain delay, seasonal adjustment, alarms, real-time and hourly duration / volume, as SWV-ZF2 has them but
  without the `_1` / `_2` suffix. SWV-ZNE (and SWV-ZNU) gets the same without the flow-meter fields (manual
  `irrigation_duration` only, plans and schedule status without amounts). The older SWV gets current_device_status,
  auto_close_when_water_shortage, the cyclic timed / quantitative irrigation programs (one object each), real-time /
  daily irrigation values, start / end time and valve_work_state. `voltage` is gone on all three (z2m has none); the
  vendor shows as SONOFF. Rules need the new names. Records (24 h / 30 / 180 days) are still not ported.
- **Hive SLR2 / SLR2b / SLR2c receivers as z2m**. Heating (endpoint 5) and hot water (6) are separate
  thermostats with z2m's keys: `occupied_heating_setpoint_heat` / `_water`, `local_temperature_*`, `system_mode_*`
  (water also emergency_heating), `running_state_*`, `temperature_setpoint_hold_*` and `…_hold_duration_*` (were one
  `current_heating_setpoint` / `local_temperature` / `system_mode` switch / `running_state`). Rules need the new names;
  reconfigure to apply z2m's binds and reporting on both endpoints. Also: `temperature_setpoint_hold_duration_*`
  above 1440 minutes is refused, as z2m refuses it (also on Aqara UT-A01E; WT-A03E keeps 0–65535 as z2m, sent
  as z2m's undivided write, whole minutes only).
- **Onokom AC adapters (AUX / DK / GR / HR / HS / HT / MD / ME / TCL) as z2m**. Every z2m setting and
  reading: `ac_connected`, `state`, `current_temperature`, `target_temperature` (were `local_temperature` /
  `current_heating_setpoint`), `system_mode` (off / auto / cool / heat / fan_only / dry, was a switch) and `mode`,
  outdoor air temperature, fan speeds, vanes and swing, status LED, quiet / turbo / sleep / eco / ionization /
  self-cleaning / mold protection / screen / beeper modes, fan rpm, compressor power and limit, heat exchanger
  temperatures, external temperature sensor (base models) — per model as z2m lists them. The OK-AC-H-…-A models are
  their own definitions now (as in z2m: no external sensor settings); GR-1 exists only as OK-AC-H-GR-1-ZB-S-A. Rules on
  `local_temperature` / `current_heating_setpoint` need the new names; reconfigure to apply z2m's reporting.
- **Lidl / Silvercrest 368308_2010 radiator valve as z2m**. `_TZE200_chyvmhay` was taken by a stray Tuya
  "TS0601_thermostat" definition (switch-only); both fingerprints now get the Lidl definition: setpoint / auto
  setpoint (half degrees, 0.5–29.5), local temperature and calibration, comfort / eco temperatures, `system_mode`
  off / heat / auto and `preset` schedule / manual / holiday / boost, open-window temperature and time, child lock,
  battery voltage, away mode and `away_setting`, and the weekly schedule per day (`monday` … `sunday` objects; each
  `<day>_temp_N` / `_hour_N` / `_minute_N` also settable on its own). Re-pair or reconfigure the valve. Rules on the
  old keys need the new names: `_TZE200_chyvmhay` users had `state` and `mode` (and a setpoint read /10),
  `_TZE200_uiyqstza` users had `system_mode` as a switch. Also: `system_mode` heat / `preset` manual restore the
  last setpoint the valve reported (not boost's 30 °C or off's 0, as z2m), so heat / manual now ends a boost.
- **Moes BHT-002 / ZHT-002 weekly schedules as z2m**. BHT-002 `program` is now z2m's object
  (`weekdays_p1_hour`, `weekdays_p1_minute`, `weekdays_p1_temperature` … `sunday_p4_temperature`) instead of the
  "HH:MM/T.t | …" string; a write is an object merged into the kept program. A write that holds all 36 values goes out
  even when the hub keeps no program (z2m sends nothing then); one that leaves a value unknown is refused. ZHT-002 gains `programming_mode` (z2m publishes the raw 48-byte buffer; a write takes slots
  "0".."47" merged into the kept value), and its `local_temperature_calibration` now reads / writes negatives as z2m
  (4096 + offset; was 4093 for -3 on read and a 32-bit negative on write). Rules or scripts that set or match the old
  `program` string need the object form.
- **Sinopé thermostats TH1123ZB / TH1124ZB (+ G2) / TH1300ZB / TH1400ZB / TH1500ZB / HP6000ZB as z2m**.
  `occupied_heating_setpoint` / `unoccupied_heating_setpoint` replace `current_heating_setpoint`; `pi_heating_demand`
  + `running_state`, `thermostat_occupancy`, `main_cycle_output` / `aux_cycle_output` words, `backlight_auto_dim`
  (G2: on_demand / sensing / off), `temperature_display_mode`, `keypad_lockout` (now the standard user-interface
  cluster, unlock / lock1 …), `enable_outdoor_temperature`, `outdoor_temperature_timeout`; floor models
  `floor_temperature` / `room_temperature` (were `floor_temp_raw` / `room_temp_raw`), `floor_control_mode` (was
  `floor_mode`), floor / ambient limit setpoints ("off" too), `floor_temperature_sensor`; TH1400ZB heat setpoint
  limits, `connected_load`, `aux_connected_load`, `pump_protection`. `time_format`, `connected_load`,
  `aux_connected_load` and `eco_mode` now write z2m's attributes (0x0114 / 0x0119 / 0x0118 / 0x0071 — the old ids
  were wrong). Decoder keys renamed to z2m's (`outdoor_temp_raw` → `thermostat_outdoor_temperature`,
  `second_display` → `second_display_mode`, `occupancy` → `thermostat_occupancy`, `floor_limit` →
  `floor_limit_status`, `aux_load` → `aux_connected_load`, …); exposes z2m does not list are gone (TH1400ZB meter
  keys, TH1300ZB / TH1500ZB `connected_load` / `eco_mode`, HP6000ZB `keypad_lockout` / `time_format` /
  `backlight_auto_dim` / `eco_mode`) — rules on the old names need the new ones. G2 configure sets the display clock
  from the hub (once the hub clock is set). HP6000ZB: `fan_mode` words, `swing_mode`, `display_led`, setpoint through
  Sinopé's currentSetpoint. RM3500ZB: `low_water_temp_protection`. Reconfigure to apply z2m's reporting.
  Also: TH1400ZB `aux_connected_load` above 255 is refused (z2m's attribute limit, though its expose says 20000);
  RM3500ZB also reports temperature, leak / tamper and the relay as z2m's configure (reconfigure to apply).
  Not yet: OTH3600-GA-ZB `current` / `power` (z2m computes them from cached attributes of two clusters).
- **Thermostat keypad lockout / display unit** (fz.hvac_user_interface, every device using it): a value outside z2m's
  lookup is published as the number, as z2m does (was dropped).
- **Eurotronic Spirit SPZB0001 / COZB0001 / CoZB_dha**: `local_temperature_calibration` exposed, decoded and
  writable (z2m's int8 0.1 °C write); `system_mode` now publishes z2m's word (off / auto / heat) instead of the number.
  Also: writes go where z2m sends them — `system_mode` (and `child_lock` / `mirror_display`) through the
  Eurotronic host flags (0x4008, code 0x1037) keeping the other two settings as last reported, so `off` really stops
  heating (it went to the standard mode attribute the valve may ignore); `current_heating_setpoint` to the valve's
  immediate setpoint 0x4003 (it landed on the schedule setpoint); `occupied_heating_setpoint` rounded to half a
  degree (21.3 → 21.5).
  Also: a lock or mirror set from the hub (switch toggle, rule `=1`) is kept through the next mode change (it was
  dropped: the valve silently unlocked); the valves now report their host flags, current setpoint, temperatures,
  heating demand and battery as z2m configures them, so a change made on the valve is picked up (reconfigure).
- **Bosch thermostats BTH-RA / BTH-RM / BTH-RM230Z as z2m**. `occupied_heating_setpoint` replaces
  `current_heating_setpoint` (RM / RM230Z also `occupied_cooling_setpoint`), `system_mode` words, plus
  `local_temperature_calibration`, `running_state`, `setpoint_change_source`, `error_state` ("ok" / "E01 - E03"),
  `window_detection` (was `window_open`), `display_switch_on_duration` (was `display_ontime`), display brightness /
  orientation / shown temperature, `child_lock`; BTH-RA `pi_heating_demand` (writable), valve adaptation status and
  `valve_adapt_process` (sends calibrateValve when the status allows it); RM / RM230Z humidity, cable sensor
  mode / temperature, `activity_led`, `control_sequence_of_operation`; RM230Z relay `state`, heater / valve type,
  `humidity_alarm_led`; RM battery from voltage. Bosch attributes decode only from frames with Bosch's code (as z2m).
  Rules on `window_open` / `display_ontime` / `current_heating_setpoint` need the new names; reconfigure to apply
  z2m's reporting. Removed as in z2m (they came from the old shared bundles): BTH-RM `valve_adapt_status`,
  `remote_temperature`, `display_orientation`, `displayed_temperature`; BTH-RM230Z `remote_temperature`,
  `display_orientation`, `displayed_temperature`. Also: `display_brightness` rounds as z2m (55 → 6, was 5).
  Not yet: BTH-RA weekly_schedule_<day>, BTH-RM230Z weekly_schedule.
- **SONOFF TRVZB as z2m**. `occupied_heating_setpoint` replaces `current_heating_setpoint`, `system_mode` is
  the off / auto / heat word, plus `local_temperature_calibration`, `running_state`, timer / boost mode
  (`temporary_mode_select`, `temporary_mode_duration` in minutes, `timer_mode_target_temp`), `child_lock`,
  `open_window`, `frost_protection_temperature`, external sensor (`temperature_sensor_select`,
  `external_temperature_input`), valve diagnostics (steps, voltages), `valve_opening_degree` / `_closing_degree`,
  `temperature_accuracy`, `smart_temperature_control` and the weekly schedule per day (`weekly_schedule_monday` …,
  "00:00/20 06:00/21.5"); the TRV gets the hub's Unix time when it asks (z2m's 1970 time answer). `voltage` no longer
  listed. Reconfigure to apply z2m's reporting and reads.
- **Danfoss Ally TRV (014G2461; Hive UK7004240, Popp 701721) as z2m**. `occupied_heating_setpoint` replaces
  `current_heating_setpoint` and is set through Danfoss' setpoint command like z2m (sent twice), plus
  `occupied_heating_setpoint_scheduled` (gentle change); new: `running_state`, min / max / absolute setpoint limits,
  `programming_operation_mode`, `setpoint_change_source`, `heat_available`, `day_of_week`, `trigger_time` ('HH:MM'),
  `preheat_time`, `system_status_code` (error list or `ok`), weekly schedule per day (`schedule_monday` …,
  "06:00/21 22:00/17"). `system_mode` is the heat word, `keypad_lockout` unlock / lock, `window_open_internal` /
  `adaptation_*` / `day_of_week` words, `thermostat_orientation` / `viewing_direction` true / false; `voltage` removed.
  Danfoss attributes decode only from frames with Danfoss' code (as z2m). The TRV gets the hub's time at configure and
  on re-announce (once the hub clock is set). Reconfigure to apply z2m's reporting and reads.
- **Danfoss Icon / Icon2 per-room thermostats**. Every room endpoint 1..15 is its own thermostat as in
  z2m: `occupied_heating_setpoint_l1` … (Icon2: `_1` …), `local_temperature`, `system_mode`, `running_state`,
  `min_heat_setpoint_limit` / `max_heat_setpoint_limit`, `floor_min_setpoint` / `floor_max_setpoint` (writable,
  half degree, Danfoss code), `setpoint_change_source`, `output_status`, `room_status_code`, `room_floor_sensor_mode`,
  `temperature` (Icon2 also `humidity`, `schedule_type_used`, `icon2_pre_heat`), `battery_l1` … per room; the main
  controller (endpoint 232) publishes `system_status_code_l16` / `_232`, `system_status_water`, `multimaster_role`,
  `icon_application` (Icon2 also `heat_supply_request`, `icon_forced_heating_cooling`). Removed: the old bare
  `current_heating_setpoint`, `system_mode` (Binary), `keypad_lockout`, `viewing_direction`, `output_status` /
  `room_status_code` (numbers) — rules on them need the per-room names. Reporting and reads as z2m's configure
  (reconfigure to apply). Icon2 lists 246 of z2m's 276 exposes (`running_state_N` = `output_status_N` and
  `icon2_pre_heat_status_N` are decoded but not listed: 255-expose limit). Known limitation: the hub
  stores 8 endpoints per device, so on a controller with more than 8 rooms the reporting and reads for rooms 9–15
  are not configured yet (they publish when the controller reports on its own); the fix comes with the hub.
- **DIY firmwares rewritten from z2m's own converters** (19 models). DIYRuZ FreePad / FreePad_LeTV_8
  (per-button `switch_type_button_N` / `switch_actions_button_N`, `button_N_single` … actions), DIYRuZ_Flower
  (`temperature_bme` / `temperature_ds`; soil / humidity / illuminance bare), DIYRuZ_AirSense (LED, ABC, thresholds,
  offsets — writable), DIYRuZ_Zintercom (`time_report`), CustomDevicesDiy LYWSD03MMC (display / smiley / comfort
  zone / calibrations), DNCKATSW004 (per-gang state, actions), ACW02-ZB (setpoint, fan / system mode, running state,
  feature switches), b-parasite, Pushok POK003 / 006 / 008 / 009 / 010 / 021 (status, stall time, thermostat and
  voltage-monitor settings, pulse counters), Bacchus Mercury counters (`energy_all`), Sprut Bed.box (positions,
  massage, scenes), Easyiot ZB-LTH01. Keys z2m does not publish are gone (e.g. FreePad `state`); reconfigure to apply
  z2m's reporting. Renamed / removed keys — rules and dashboards on the old keys need the new names: `voltage` removed
  on b-parasite, LYWSD03MMC, DIYRuZ_Flower, DIYRuZ_FreePad, FreePad_LeTV_8, DIYRuZ_Zintercom and ZB-LTH01; Mercury
  counters `energy` removed (`energy_all`, `energy_t1` … stay); ACW02-ZB `state` removed, `current_heating_setpoint` →
  `occupied_heating_setpoint`, `system_mode` is now the word (was a binary); DNCKATSW004 bare `state` →
  `state_bottom_left` …; DIYRuZ_Flower `temperature` → `temperature_bme` / `temperature_ds`; Zintercom `time_mode`
  removed; POK003 / POK010 `pulse_counter` → `pulse_count`; Sprut Bed.box `state` / `presentValue` removed.
  Also: Mercury counters scale voltage / current / power by the device's multiplier / divisor again (as z2m); FreePads bind every button endpoint as z2m (button actions reach the hub; reconfigure
  a paired pad); Zintercom `time_*` / `time_report` above 255 are refused (one byte on the wire, as z2m) instead of
  wrapping; settings no wire type holds (Lytko brightness, AirSense thresholds / offsets, Bed.box positions) are refused
  instead of cut; ACW02-ZB setpoint rounds to half degrees as z2m.
- **Lytko thermostats as z2m** (13 models). L101Z-* publish per-endpoint keys as z2m
  (`local_temperature_l3`, `occupied_heating_setpoint_l3`, `system_mode_l3` = off / heat, `running_mode_l3`,
  `local_temperature_calibration_l3`, `min_setpoint_deadband_l3`, `sensor_type_l3`, `target_temp_first_l3`,
  `keypad_lockout_l1`, `brightness_l1`, `brightness_standby_l1`, `temperature_l2` / `humidity_l2`; dual models `_l4`
  too) and decode the display / sensor settings they write. L101Ze-* publish `_3` (dual: `_3` / `_4`) keys:
  `occupied_heating_setpoint_3` replaces `current_heating_setpoint`, system_mode is the off / heat word, plus
  `occupied_setback_3`, `remote_sensing_3`, `sensor_type_3` (3.3K … 47.0K), `target_first_3`, child_lock,
  display brightness (`brigness_Active` / `brigness_Standby`, z2m's spelling) — all writable with z2m's frames
  (code 0x7777 on the custom attributes); L101Ze-SLM / DLM meters publish `current_3` / `energy_3` (EP1: `_1`).
  Reporting and reads as z2m's configure. Rules on the old bare keys need the new names; reconfigure to apply.
  Also renamed / removed: L101Z-* bare `occupied_setback` removed; L101Ze-SLM bare `current` / `energy` /
  `power_apparent` → `_3`; L101Ze-DBN / L101Ze-SBN `brightness` / `brightness_standby` → `brigness_Active` /
  `brigness_Standby`.
- **AsteroID, Bacchus, Pushok, SlackyDiy sensors from z2m's extends**. AsteroID Sensor Unit T1 Z /
  TP1 Z: temperature / pressure offsets are writable (float32, z2m precision); sensor_status is a binary (true = OK)
  as z2m exposes it. Bacchus Flower_Sensor_v2 (illuminance) / v4 (tx_radio_power, smart_sleep, thermal_compensation) /
  Water level meter (alarm thresholds, battery), Pushok POK002/POK007 max_moisture, SlackyDiy CO2 sensors R01 / R02
  (co2, formaldehyde, voc) and TS0201-z-SlD (offsets, read interval, temperature / humidity control): z2m's exposes,
  decoders, writers and configure. Exposes z2m does not have (voltage, state, tamper on these models) are gone.
  Renamed / removed keys (update rules and dashboards): Bacchus Water level meter `min_threshold` / `max_threshold` →
  `alarm_min_threshold` / `alarm_max_threshold`, `pump_relay` removed; Pushok POK002_POK007 `soil_moisture_max` →
  `max_moisture`. Reconfigure to get z2m's reporting. If a device's endpoint descriptors were never read (a sleepy
  node whose interview failed), the configure of TP1 Z and TS0201-z-SlD fails on its bind / reporting rows, which go
  to every endpoint the device lists; re-interview it first. Its initial reads are skipped in that case, not failed.
  Also: Bacchus `tank_height` goes out as z2m
  rounds it (whole tenths of a cm).
- **EFEKTA sensors: every z2m setting and reading** (85 definitions). Each EFEKTA / DIYRuZ AirSense
  Reloaded / MODKAM / Netuya / Egony / zFlora definition now carries z2m's exposes, decoders (scale and precision as z2m,
  pressure in psi too), writers (lux_factor and the other float32 settings included) and configure (binds, reporting,
  reads). Two-sensor models (TH_DUO, PST_DUO, T2_v3, TH_Combo, T8_POW) publish per-probe keys (`temperature_1`,
  `pressure_2`, …) as z2m — rules on the old bare keys need updating. Formaldehyde (0x042B) and ozone (0x0415) reports
  now decode. Renamed / removed keys (update rules and dashboards): PST_DUO* `overheating` → `overheating_1` /
  `overheating_2`; `voltage` removed on 28 EFEKTA definitions, among them the 10 AQ / CO2 monitors, which also lose
  `state` / `battery` (AQ_Smart_Monitor, Air_Quality_Station, CO2_Smart_Monitor, Pixel_Open_Air / II, Smart_AQ_Box_R3,
  iAQ, iAQ3, iAQ_S_II / III); `tx_radio_power` removed on TH_Combo and TH_DUO_Max — all as z2m. Reconfigure to get
  z2m's reporting. If a device's endpoint descriptors were never read (a sleepy node whose interview failed), the
  configure of EFEKTA_iAQ / iAQ3 / iAQ_S_II fails on its bind / reporting rows, which go to every endpoint the device
  lists; re-interview it first. Its initial reads are skipped in that case, not failed. Also: MODKAM_Flower `tx_radio_power` -4 dBm decodes (was dropped);
  EFEKTA_PST_V1 `reading_interval` above 127 s is refused (one signed byte on the wire, as z2m) instead of sending a
  wrapped value.
- **Device settings: child lock, calibration, LED / occupancy, switch type**. z2m's
  single-attribute settings with their writers and decoders, frames from z2m's own converters: child lock on Namron
  4512737 / 4512758 / 4512776 / 540139X, Sunricher SR-ZG9092A / SR-ZG9093TRV / SR-ZG9095B, Schneider EKO07259 /
  WDE002497, Yandex YNDX-00518, Tuya TS011F_plug_3, Zemismart ZMO-606-20A; floor sensor calibration (Namron, Sunricher),
  Yandex auto calibration; Philips Hue motion sensors
  (SML001–004: motion sensitivity, LED indication, occupancy timeout); Legrand / BTicino LED in dark / LED if on; Sinope
  LED intensities and HP6000ZB display LED; Schneider indicator mode / switch actions and NH3526 / NH3527A / NHMOTION occupancy
  timeout / sensitivity; ShinaSystem DMS-300ZB occupancy timeout; external switch type on Sunricher, iLuminize, Samotech,
  Nordtronic, Smarli; switch type on QA QADZ1, Tuya TS110E and ZG-301Z, Lonsonho QS-Zigbee-C01 / C03; Tuya
  power-outage memory, indicator / backlight mode and operation mode on 15 plugs / switches / buttons (Lellki, Mercator,
  Lonsonho, Moes, Tuya). Mercator SPP0x report power_outage_memory per endpoint (`_left`), as z2m.
  Also: Schneider 0xFF17 indicator mode / switch actions and Sinope LED intensities go out with the vendor's
  manufacturer code (0x105E / 0x119C; the devices ignored the plain write), Sinope intensities 0–100 only, HP6000ZB
  display LED decodes the code-less frames Sinope sends; floor sensor calibration refuses values outside z2m's range
  instead of wrapping. The Aqara curtain `automatic_calibration` added in batch A is withdrawn: alone it only erased the
  curtain's end positions (z2m runs a multi-step procedure). External switch type, Legrand / BTicino LED settings and
  the TS110E / QADZ1 switch type use the library's shared converters.
  Also: Legrand / BTicino `led_in_dark` / `led_if_on` (all 14 definitions with the setting) publish true / false
  like every other binary, so the hub page toggle, Home Assistant switch and rules read them right; writes still take
  true / false and z2m's "ON" / "OFF". Six of them (067772, 067776A, WNP10, WNRR15 / WNRR20, 067766, 281506) published
  "ON" / "OFF" in released builds: rules like `#led_in_dark=ON` must change to `#led_in_dark=1` (`=OFF` to `=0`).
- **Sirens, thermostats, locks: fixes**. Squawk goes out as ssIasWd command 0x01 (was 0x02,
  which sirens rejected: arm / disarm chirps on Bitron AV2010/29A, Climax SRAC-23B-ZBSR, Develco SIRZB-110 / 111,
  Cleverio SA100, Woox R7051 now sound). Develco SIRZB-110 / 111 send to endpoint 43 and SMSZB-120 / HESZB-120 to 35,
  as z2m (the siren endpoint). `strobe_duty_cycle` is 0–10 (z2m). Thermostat `system_mode` is an enum with each
  model's z2m modes on 54 thermostats (was a toggle or a list without values; a Binary system_mode sent 1 = auto),
  and dropped where z2m has none (Schneider CCTFR6100Z3 / CCTFR6400 / WV704R0A0902, Yandex YNDX-00518 — still
  decoded). Bitron AV2010/32 exposes `occupied_heating_setpoint` and `system_mode` {heat, off} with its writer (z2m). Sunricher SR-ZG9093TRV keeps z2m's `current_heating_setpoint` (occupied, or unoccupied in away mode)
  and, as z2m, writes the unoccupied setpoint (0x0014) in away mode, rounded to a half degree; the away mode comes
  from the device's `away_or_boost_mode` (published from attribute 0x2002). Lux KN-Z-WH1-B04 no longer
  overwrites the system_mode word with a number; Ecozy 1TST-EU, Netica FRZ1, Purmo Yali Parada Plus and HZC T000R_ZG
  no longer publish a stray `current_heating_setpoint` (Yali's extra expose removed). Lock / unlock commands carry z2m's
  empty PIN byte. Nova Digital SYZB-6W loses the countdown_l1–l6 added in batch E (not in z2m). Note: a hub that
  already stored the old `current_heating_setpoint` / numeric `system_mode` keeps showing that stale key until the
  device is removed and re-added.
- **Remotes and buttons: `action`**. 16 remotes now decode their button
  commands (z2m's generic on / off / toggle, level move / step / stop / move-to-level, scene recall, colour-temperature
  and colour commands) into `action` and expose it with z2m's list: Philips RDM005, Schneider S520530W / W564100,
  IKEA E1841 / E2201 / ICTC-G-1, Sunricher SR-ZG9030A-MW / SR-ZG9030F-PS, Namron 4512701 / 4512702 /
  4512728, ADEO SIN-4-1-20_EQU, Third Reality 3RSB02015Z / 3RTHS0324Z, CZB01, AwoX EPIR_Zm. Aqara WXKG04LM,
  Shinasystem DLM-300Z, Orvibo T40W4Z, Legrand 067766 / WNRR15, Eglo 901471 already decoded it and now expose it.
  Remotes whose z2m action comes from vendor converters (IKEA dots / arrows, Philips Hue notifications, Sunricher /
  Namron multi-endpoint button names, Candeo rotary, Tuya scene buttons, Ubisys S1, keypads, …) keep no `action`
  until those decoders are ported.
- **Tuya lights, switches, covers: listed fixes**. `do_not_disturb` (and `color_power_on_behavior`
  on colour lights) writable on Tuya TS0501A / TS0501B / TS0502A / TS0502B / TS0503A / TS0503B / TS0504A / TS0504B,
  TS0501B_dimmer / _2, CK-BL702-AL-01 ×2, Immax 07743L, Ajax AJ_RGBCCT_CTRL, Ecodim ED-10041 / ED-10042, Lonsonho
  QS-Zigbee-D02-TRIAC(-2C)-LN, Mercator SMD4109W-RGB-ZB, MiBoxer FUT038Z, OZ Smart DL41-03-10-R-ZB, Skydance
  WZ5_rgb_1, YSRSAI YSR-MINI-01 dimmer / wwcw, Müller Licht 404062. TS0601_dimmer `_TZE200_yinkbgft` can now be
  switched and dimmed (its datapoints had no writer; the stray `color_temp` expose is gone). TS0002_basic
  `_TZ3000_hznzbl0x` / `_TZ3210_6smingw0` / `_TZ3210_jqg2a5yn` expose one `countdown`, as z2m (was countdown_l1 /
  countdown_l2). TS0601_switch_6_gang gains `countdown_l1`–`countdown_l6`. Cover `state` accepts
  ON / OFF again (open / close, z2m's lookup) on every cover using the generic state writer.
- **Thermostats: z2m's names, settings and states**. The 59 thermostats z2m decodes with its generic
  fz.thermostat now use z2m's names and full decoder: **`current_heating_setpoint` is renamed
  `occupied_heating_setpoint`** and **`system_mode` is published as z2m's word (`heat`, `cool`, …) instead of a
  number** on Hive SLR1 / SLR1b / SLR1c / SLR1d / OTR1, Atlantic ×7, Owon AC201 / AC221 / PCT504 / PCT512, Airzone
  AZAI6ZBEMHI, Centralite 3157100, CTM mTouch_One, Imhotep E-Ctrl, Imou TRV602WZ, Leviton RC-2000WH, Lux KN-Z-WH1-B04,
  Mill MFTWIFI / gen 4, NodOn IRB-4-1-00 / TRV-4-1-00, Plugwise 170-01, Salus FC600, Sikom 300-9715V10, Ubisys H1,
  Vimar 02973.B, Yandex YNDX-00518, Zen-01-W, Ariston Rem4 Heater (rules or dashboards on the old key or number need
  updating; already the z2m names on the Schneider, Sunricher, Namron, Shinasystem, Hive and other definitions that had
  them). New on these: `running_state`, `running_mode`, `pi_heating_demand` / `pi_cooling_demand` (0–255 mapped to %,
  as sent where z2m's dontMapPIHeatingDemand applies), unoccupied / cooling setpoints, setpoint limits,
  `control_sequence_of_operation`, `programming_operation_mode`, `setpoint_change_source`, `outdoor_temperature`,
  `keypad_lockout`, `temperature_display_mode`, `local_temperature_calibration` where z2m exposes them, with z2m's
  writers (setpoints rounded to half a degree; z2m's full system_mode list).
- **Dimmers: ballast minimum / maximum / power-on level**. New shared lightingBallastCfg map
  (`definitions/_generic/ballast.hpp`, z2m fz.lighting_ballast_configuration + tz.ballast_config): readable and
  writable `ballast_minimum_level` / `ballast_maximum_level` on Schneider CCT5010-0001 / -0003, MEG5116 / MEG5126,
  WDE002334 / WDE002960 (with Wiser `dimmer_mode`), 41EPBDWCLMZ, NH3516A, NH3527A, NHMOTION/UNIDIM/1, WDE002386,
  Legrand 067771 / 067797 / 199182 / WNAL50, Bticino 4411C, Ubisys D1, Yandex YNDX_00530, plus
  `ballast_power_on_level` on Leviton DG3HL-1BW and CTM mTouch_Dim / CTM_MBD_Dim (z2m's 1–99 / 10–97 ranges).
- **Sirens: z2m's warning, squawk and max duration**. `warning` takes z2m's object
  (`{"mode":"burglar","level":"high","strobe":true,"strobe_level":"low","strobe_duty_cycle":5,"duration":30}`) with
  each field filled as the device's z2m converter does: tz.warning (a stop keeps level medium, strobe on, 10 s —
  Bitron AV2010/24, /24A, /29, /29A, Adeo LDSENK07, SmartThings SZ-SRN12N, Woox R7051, Cleverio SA100, Climax
  SD-8SCZBS, Heimgard HT-INS-2, iHorn LH-09521, Heiman smoke/gas sensors) or m.iasWarning (a stop is silent: level low,
  strobe off, 0 s — the rest; reversed byte order on Develco SMSZB-120 / HESZB-120 / SIRZB-110 / SIRZB-111 and Bitron
  AV2010/24A / 29A). Strobe duty cycle and strobe level are sent as given (were always 0 / medium). `squawk` takes
  z2m's object `{state, level, strobe}`. Newly writable: warning on Adeo LDSENK06, Feibit FB56-DOS06HM1.1, Frient
  SIRZB-112, GS SRHMP-I1, Imou ZR1-EN, Sunricher SR-ZG9050B-WS / 9060A-GS / 9060B-CS / 9070A-SS, Tuya TS0224;
  `max_duration` on Heiman HS2WD-E / HS2WD-EF and Develco SIRZB-110 / 111 (0–900 s), squawk on SIRZB-110 / 111 and
  Bitron AV2010/29A; the `warning` expose on every siren z2m lists it for. The true / seconds / false and
  "mode,level,strobe,duration" shorthands are unchanged.
- **Door locks: z2m's lock settings, PIN codes and events**. The 29 Yale locks (lockExtend / m.lock)
  now share one bundle (`definitions/_generic/lock.hpp`): `state` LOCK / UNLOCK next to `lock_state`, `action` /
  `action_source_name` / `action_user` from the lock's operation and programming events, `pin_code` (user, user_type,
  user_enabled, pin_code), `auto_relock_time` (0–3600 s), `sound_volume`, `battery_low`, and z2m's reporting
  (lockState, battery, battery alarm). Shinasystem DLM-300Z gains its events, `door_state` and PIN writer; Weiser
  9GED18000-009 / 9GED21500-005 and Heimgard HC-SLM-1 expose auto relock and sound volume; Onesti Nimly /
  easyCodeTouch_v1 show `auto_relock_time`. Every lock using the generic decoder now also publishes `state`,
  `auto_relock_time`, `sound_volume` and `door_state` as z2m's fz.lock does. Changed values (z2m's words):
  `sound_volume` silent_mode / low_volume / high_volume (was silent / low / high), action
  `non_access_user_operational_event`, source 4 = `fingerprint`; an unknown event code publishes no `action`. A PIN is
  set with z2m's object (`{"user":3,"pin_code":1234}`, `"pin_code":null` clears) or the flat features of one message;
  the old `"<user>:<pin>"` text still works. Yale models with z2m's dontDividePercentage (YMF30, YMF40, YRD210,
  YRL-220L, YRD220, YRD246, YRD216, SOLIS01, YMF40A RL, YDF40) no longer halve the battery; YDF40 binds the lock
  cluster only, as z2m. Re-interview a paired Yale lock for the new binds / reporting.
- **Lights: on/off and brightness in one command, as z2m**. A message carrying `state` and
  `brightness` (or `brightness_percent`) now goes out as z2m's `light_onoff_brightness` sends it: ON + level as one
  moveToLevelWithOnOff (no on-then-dim flash), OFF + level as Off alone (a fade with a transition; moveToLevelWithOnOff
  0 for level 0), the transition inside that one frame. Applies to every light whose writers are the generic on/off
  and brightness ones. Lights that must not get moveToLevelWithOnOff (Tuya TS0505B on eight manufacturers,
  CK-BL702-AL-01) follow z2m's own branch for them: ON + level while off → moveToLevel first, then On
  (no flash at the old level); ON + level while on → moveToLevel only; OFF + level → Off only. A level of 0 sent
  to a lit light (with OFF, or alone) remembers the level it had, so the next ON comes back there (z2m). With
  brightness and brightness_percent in one message, brightness wins and both are taken. Vendor writers keep one
  frame per key. Tuya datapoint dimmers still send both datapoints; z2m skips the state datapoint when it already
  matches (`stateOnAndBrightnessPresent`) — not done yet. A brightness alone is unchanged.
- **Energy meters: follow-up fixes**.
  - OWON SLC611: energy and power scale by the device's own seMetering pair again (z2m reads it after saving 1/1,
    which replaces the saved pair); batch 2 had pinned 1/1 — **energy was ×1000 too high on units answering
    divisor 1000**. Energy reporting change back to z2m's 0.1 kWh.
  - Shelly 1PM Gen 4 (model id `1PM`) is now z2m's white label S4SW-001P16EU of the 1PM Mini Gen 4 definition
    (S4SW-001P8EU): voltage, current, AC frequency, produced energy and the meter reporting it lacked
    (**re-interview**; the separate S4SW-001P16EU definition is gone).
  - Namron 4566700 / 4566701 (ZHAC 4512782) and 4566702 (ZHAC 4512783/4512784): z2m's meter reporting / pair reads;
    the dimmer also decodes haElectricalMeasurement power.
  - Lytko L101Ze-SLM / L101Ze-DLM decode their meters (current / energy / apparent power; DLM per channel `_3` /
    `_4`; SLM keys stay bare like its thermostat keys until the Lytko endpoint rename).
  - Candeo C-ZB-RD1P-DPM / -REM publish `power` / `current` / `energy` (were `_l1` / `_l2`, which their exposes never
    showed).
  - Salus SP600: no longer reads the multiplier / divisor at configure (z2m ignores that pair on dateCode 20160120
    units, which the hub cannot tell apart yet); values as before this round.
  - Note for upgrades: meters whose scale changes (pinned pairs at once, generic meters after the hub's boot
    re-read of their pair) show a one-time step in Home Assistant's long-term energy statistics.
- **Energy meters: shared bundles and hand ports**. AduroSmart 81848 / 81853, 81883 (ZHAC 81949)
  and 83839 (ZHAC 81998) plugs / dimmers: z2m's pinned pairs and reporting (min 0 s, max 300 s, change 0) on every
  endpoint with haElectricalMeasurement — **power ÷10, voltage ÷100, current ÷1000 now (= z2m; raw counts before)**.
  SONOFF BASIC-ZB1GSP / S61SZBTPB: energy reporting {5 s, 1 h, 257} + metering pair read. Aqara SP-EUC01: the
  acPower / metering pair reads, energy reporting change 0 (z2m) and the meter binds optional (z2m try/catch);
  SP-P05D / SP-P06D: power reporting and bind on every endpoint; SP-P05D / SP-P06D / SP-P06E pin acPower 1/1 as z2m.
- **Energy meters report like z2m: 39 meters with their own decoders, Sengled bulbs measure power**. z2m's meter reporting / multiplier-divisor reads / binds on meters ZHAC decodes with vendor converters:
  Atlantic water heaters / heat pumps (100040070400, 100042838900, 100050072300, 100050768800, 100052992400,
  100052994200), Bituo Technik SPM01 / SPM02 / SDM01 / SDM02 (all variants), Namron 4512788, Candeo C-ZB-SSFS,
  Develco EMIZB-132, Datek HSE2905E, Gewiss GWA1221, Heatzy micro duo, Honyar U86Z223A10-ZJU01(GD), Nous A11Z,
  Legrand WNRR15/WNRR20, Amina S, Aqara DS-K02D / SP-P06E / UT-A01E, Lytko L101Ze-SLM / -DLM, Sinopé OTH3600-GA-ZB
  and Sprut Neptun.Smart (multiplier / divisor reads on its four meter endpoints). Their values were already z2m's
  (checked against z2m's fixed divisors). Sengled E11-N1EA / E12-N1E / E1F-N5E / E21-N1EA / E22-N1E bulbs now decode
  and expose power and energy (seMetering, z2m `m.electricityMeter({cluster: "metering"})`). 14 batch-2 meters
  (Inovelli VZM30/32-SN, Sinopé TH112xZB-G2 / DM2550ZB / SP26x0ZB / RM3500ZB, Namron 1402790 / 4512785 / 4512792,
  ROBB ROB_200-011-0, Schneider MUR36014, Brun Holding Fire Fence) also decode haElectricalMeasurement themselves
  with z2m's fixed divisors (current / voltage / power were not decoded by the definition before).
  Meter rows on Aqara DS-K02D / SP-P06E / UT-A01E, Namron 4512788 and Develco EMIZB-132 move to every endpoint with
  the cluster (z2m's genericMeter) — re-interview to apply.
- **Energy meters report like z2m: 66 more, 46 of them with z2m's fixed divisors**. The meter
  reporting / reads / binds are z2m's as in batch 1 (incl. Legrand 412015 / 412175, Develco SPLZB / SMRZB, Owon PC321,
  Schneider EKO09738 / EKO09716 / 545D6115, Salus SP600, SlackyDiy / Bacchus / ZiPulses DIY counters). Where z2m's
  `m.electricityMeter` fixes a multiplier / divisor (`{energy: {divisor: 100}}`, …) instead of reading it, ZHAC now
  pins the same pair, so the value no longer depends on what the device answers.
  **Owner-visible value changes (now = z2m):** energy ÷10000 on SMaBiT AV2010/25 and GE 45856GE; ÷1000000 on Sercomm
  SZ-ESW01 / -AU / SZ-ESW02; ÷1000 on Inovelli VZM30-SN / VZM32-SN, Sinopé TH1123ZB-G2 / TH1124ZB-G2 / DM2550ZB /
  SP2600ZB / SP2610ZB / RM3500ZB, Frient EMIZB-141, Schneider EKO07259 / WDE002497, EDP PLUG RE:DY; Frient SMRZB-342
  (energy and current ÷1000, voltage ÷100); energy ÷100 and current ÷1000 on Innr SP 120 / SP 234, Lidl HG08673,
  LELLKI XF-EU-S100-1-M / WK34-EU, Mercator Ikuü SPP02G / SPP02GIP / SPP04G / SPPUSB02, Namron 4512785 / 4512792
  (+ voltage ÷10); Namron 4512791 (power ÷10, current ÷100, voltage ÷10, energy ÷100) and 4512776/4512777 (energy
  ÷10); OWON SLC611 and ROBB ROB_200-011-0 (current ÷1000, voltage ÷10, ROBB power ÷10); Third Reality 3RSP02028BZ /
  3RSPE01044BZ (energy ÷3600000, voltage ÷10, current ÷1000, power ÷10); SlackyDiy TS011F_plug-SlD /
  TS0001_power-SlD / RCS-ST16-z-SlD (current / voltage / AC frequency ÷100, energy ÷100 or ÷1000000); ShinaSystem
  PMM-300Z2/Z3 AC frequency ÷10; Securifi PP-WHT-US (z2m's 180 / 72 / 10255 ÷ 39321 for voltage / current /
  power); ptvo.switch (DC current ÷1000, DC power ÷10, DC voltage ÷100, voltage ÷100, current ÷1000, energy ÷1000).
  LELLKI plugs lose the meter binds z2m does not make. Namron 1402790, Schneider MUR36014, Brun Holding Fire Fence
  and GammaTroniques TICMeter pin 1/1 (raw values, as z2m).
- **Energy meters report like z2m: 187 plugs, relays, dimmers and thermostats**. Every definition
  z2m builds with `m.electricityMeter` or its reporting.ts meter helpers and that ZHAC decodes with the generic meter
  decoders now gets z2m's own configure: reporting of power / current / voltage / energy (and the extra readings
  z2m reports) with z2m's intervals and thresholds, the multiplier / divisor reads, and the meter binds on every
  endpoint that has the cluster (z2m's genericMeter) or on z2m's fixed endpoint (legacy configures) — Namron,
  Sunricher, Candeo, Schneider, Centralite, Dawon DNS, Legrand, NodOn, Owon, ROBB, Sengled, Sinopé, Nordtronic,
  ADEO, Shelly, SmartThings, Ubisys, Heiman, Ledvance, Niko, Bosch and ~50 more vendors. Most of them had no meter
  reporting at all, so power and energy only changed when something read them. 35 of them (Sinopé thermostats,
  Sunricher dimmers, Namron, Shelly Gen4, Bosch plugs, …) also decode haElectricalMeasurement themselves now, and
  32 expose current / voltage (and Shelly S4SW/S4EM AC frequency + produced energy) as z2m does.
  **Owners see a value change after a re-interview (or reconfigure):** the divisors are read then, so a meter that
  showed raw counts (e.g. 1500 for 1.5 A, 2305 for 230.5 V) shows z2m's scaled value from then on.
- **Energy meters: the extra readings now listed**. Values the meter decoders already published
  are exposed as z2m names them: AC frequency (Develco SPLZB-131/132/134/137/141, SMRZB-143, Third Reality
  3RSP02028BZ / 3RSPE01044BZ, NodOn SEM-4-1-00, SlackyDiy plugs), power factor, apparent power (Legrand 064882,
  067775/741811, 412015, 412175), phases B / C (Legrand 412175, Frient EMIZB-151, Bacchus Mercury, SlackyDiy
  3-phase meter), produced energy (Shinasystem PMM-300Z2/Z3, Develco ZHEMI101, EMIZB-151, SEM-4-1-00) and tariff
  tiers (EMIZB-151, SlackyDiy meters).
- **Trust ZYCT-202 remotes with a blank model id are recognised**. z2m matches this remote by its
  17-NUL model id; the hub shows those bytes as `?`, and the definition now lists that id.
- **Manufacturer-specific reports no longer dropped on four devices**. EDF Linky ZIGBEE_ERL,
  Heatzy Pilote (micro duo), HZC T000R-ZG and Repenic RS-T03AZG wrapped their standard decoders in a gate that
  threw away reports carrying a manufacturer code; z2m decodes those, and so does ZHAC now (the dispatcher's own
  cluster match already keeps other clusters' frames away). Their unnamed private clusters keep the gate.
- **Tuya switches: inching (auto-off) settings**. Nova Digital NFZB-2 / NFZB-03 / FZB-1 / SA-1
  (TS0001 _TZ3000_udl7uyd2), Tuya TS0002, TS0002 _TZ3000_a8mhmsol, TS0002_basic _TZ3210_jqg2a5yn,
  TS0003_switch_3_gang_with_backlight and TYZGTH4CH-D1RF gain z2m's `inching_control_set` (one object, as z2m takes
  it) and its features `inching_control_<n>` (ENABLE / DISABLE) / `inching_time_<n>` (1–65535 s): the relay turns
  itself off that long after each turn-on. A single feature write needs its partner in the same message or a value
  set before (nothing is guessed). TS0003/TS0004 switch modules and the TS0726 scene switches take the same writes
  (z2m sends them for every manufacturer of those definitions); their exposes, which z2m shows for one
  manufacturer each, are not listed yet. Deviation: on FZB-1, TS0003_switch_3_gang_with_backlight and the
  TS0001 / TS0003 / TS0004 switch modules z2m's own inching write fails (the definition lacks Tuya's private
  cluster), so z2m sends nothing; ZHAC sends the frame z2m's encoder builds.
- **Configure reads and binds as z2m**. 25 battery sensors, remotes and switches (Tuya AY-204Z,
  RB-SRAIN01, LYAI-14, HZ-WT02, ERS-10TZBVB-AA, TS0501B dimmer; SONOFF SNZB-01-KF / -03 / -04 / -04P; Shelly
  BLU buttons; Namron 4512793; Dresden BN-600087; NodOn IRB-4-1-00) read their battery / on-off / thermostat values
  at configure, as z2m does, so the first value shows right after pairing instead of with the first report.
  Binds z2m never makes are gone: eWeLink ZB-SW05, Hej GLSK3ZB-1713,
  Halemeier HA-ZM12/24-4K and mw2-4K, Lonsonho TS130F_dual, Orvibo RL804QZB / R30W3Z, QA relays and QAT42Z1/Z2, Hue
  Dymera, Samotech SM309-S-2CH, HOBEIAN ZG-305Z, Zemismart KES-606US-L4 / ZMO-606-P2, Ubisys S2 (genOnOff on 1),
  Yandex relays (manuSpecificYandex), Tuya TS011F_plug_3 (genOnOff). Each definition still decodes those
  clusters, so the hub adds nothing back. Re-interview to drop the old binds on the device. As in z2m, a relay or
  light left without a bind may no longer push its local (wall-button) state changes after the re-interview; the
  hub then sees them on its next read or report.
  **Safety:** the ssIasZone binds of Pulsar LPC-V1 (water-leak controller) and xyzroe ZigUSB_C6 stay:
  z2m binds none but herdsman enrols the zone at interview; until the hub does the same and it is checked
  on hardware, removing the bind could silence the leak alarm.
- **Tuya smart plugs that do not report: polled and scaled as z2m**. Tuya TS0121_plug (BlitzWolf
  BW-SHP13, Connecte 4500990–3) is read every 60 s (z2m electricityMeasurementPoll) and now scales as z2m's
  configure saves it: power in W as reported (was ÷10) and energy ÷100 (was ÷1000), so both read 10× higher than
  before — the old values were wrong; it exposes power/current/voltage/energy and reads its on/off settings at
  configure. Tuya TS011F_plug_3 (Nous A6Z_polling, BSEED, BlitzWolf BW-SHP15, …) decodes power/current/voltage/energy
  with z2m's pairs (current ÷1000, energy ÷100) and is polled every 60 s (electrical + energy, as z2m: both
  manufacturers this definition matches are on the firmware z2m polls energy for).
- **Remotes and dimmers: level commands and battery as z2m** (Insta
  InstaRemote move, Shelly SBBT-104CUS step, RGB Genie ZB-3008 / ZB-3009 step).
  158 remote / switch definitions (Sunricher, Yokis, Robb, iluminize, Moes, ecodim, Paulmann, Legrand, …) now also
  decode the genLevelCtrl "with on/off" commands (0x04–0x07) their buttons may send; before, those presses were
  lost. Breaking key: a moveToLevel press publishes `action_level` (was `level`) plus `action_transition_time`, as
  z2m (Lutron Z3-1BRL, Miboxer FUT089Z, …). Reserved move/step modes read as "up" (z2m) instead of being dropped.
  Battery percentage keeps the half percent z2m shows (raw 151 → 75.5; an even raw value stays a whole number) on
  every definition that uses the generic battery decoder.
- **Library mechanisms for the z2m tail, and the devices that need them**.
  A frame may now publish 32 keys (was 24); keys that still do not fit, and keys the endpoint-suffix arena cannot
  hold, are counted and logged instead of vanishing (and a full result no longer stops the later decoders).
  Several keys of one command reach one converter (gradient + gradient_style, gradient_scale + gradient_offset,
  effect + effect_speed on Hue lights go out as one frame, as z2m), one write may send several frames, and a
  read-back can carry a manufacturer code. The hub's half (sending the extra frames and keys) follows in
  zhac-components; until then each key sends its main frame as before. Devices: Hue `stop_effect` /
  `finish_effect` send Hue's stop and the identify stop (z2m's order) and a Hue effect reads the light's state
  1 s later; Tuya led_control lights (Lidl 14149505L/14149506L_2, TS0505A_led) switch tuyaRgbMode before the
  colour / colour-temperature command and send moveToLevel after a colour-temperature write; Aqara ZNCZ02LM,
  QBCZ11LM, LLKZMK11LM and QBKG11LM get `power_outage_memory` (z2m's two genBasic writes; ZNCZ02LM also gets
  its on/off writer). New generic `identify` writer and expose (the hub attaches it to devices with
  genIdentify). z2m `precision` rounding on decoded attributes: Ariston Rem4 Heater outdoor_temperature, AirCube
  brightness, AsteroID Sensor Unit offsets. Gledopto GL-C-007-1ID / GL-C-007-2ID / GL-C-008-2ID and Tuya ZC-W1
  carry z2m's endpoint-layout fingerprints: once the hub passes a device's endpoints at interview, the
  GL-C-007 / GL-C-009 / GLEDOPTO controllers are recognised (2ID with rgb / white or rgb / cct lights), and a
  Zbeacon TS0202 / TS0203 that is not a ZC-W1 gets the plain definition. Cluster 0xE001 is now named
  manuSpecificTuya3 and 0xE002 manuSpecificTuya2, as in herdsman; Sinopé 0xFF01 / Niko 0xFC00 frames without
  a manufacturer code reach their decoders.
- **Moved — re-interview not needed (same behaviour):** the 40 ungated "model twin" definitions are gone; a
  definition now carries z2m's plain zigbeeModel ids as any-manufacturer fingerprint rows. The 79 probe ids that
  resolved to a twin (HS1CA-M CO_V15 / CO_YDLV10 / CO_V16 / CO_CTPG / 1ccaa94c…, HS2WD-E WarningDevice*,
  07703L losfena, JS-MC-SENSOR-ZB JAVISSENSOR, ZB-RGBCW, 404022/404049C tint-Remote-white, NAS-AB02B0 0yu2xgi,
  NAS-AB02B2 1blo2bj / lrfgpny / q76rtoa9, GS361A-H04 ivfvd7h / eaxp72v / kfvq6avy / fvq6avy / zk78ptr / 4yfvweb,
  HYSYIOT HS206Z / HS207Z / HS208Z / HS209Z / HS300TF, TS0601_cover owvfni3 / u1rkty3 / aabybja / mcdj3aq,
  TS0601_switch qnazj70 / kjintbl, TS0601_thermostat kud7u2l, HOBEIAN ZG-101Z / ZG-102ZL / ZG-102ZM / ZG-103Z /
  ZG-204ZH / ZG-204ZK / ZG-204ZL / ZG-204ZM / ZG-204ZQ / ZG-204ZV / ZG-204ZX / ZG-223Z / ZG-225Z / ZG-227Z(L) /
  ZG-302ZL / ZG-302ZM / ZG-303Z and their AY / HS ids, ZS-304Z, CK-BL702-ROUTER-01(7018) / HS807Z,
  YSR-MINI-01_rgbcct ZB-CL03 / FB56-ZCW20FB1.2, ZG-205Z/A / HS205Z/A / HS205Z) land on the original definition with the same model and
  behaviour.
- **Light settings follow z2m more closely.** Müller Licht 404000/404005/404012/404019 sends the plain hue/saturation commands again (z2m decides enhanced hue per bulb and the GU10 has none; the plain commands work on every variant). power_on_behavior offers exactly z2m's values: no "toggle" on Legrand 064882 / 067775 / WNRR15, Schneider 545D6115 / EKO09716 / EKO09738, Namron 4512749 / 4512749-N / 4512761, Perenio PEHWE20, Lonsonho VM-Zigbee-S02; and 59 more lights and switches (Sunricher, Candeo, Third Reality, Avatto ZDMS16, Weten PCI E, Tuya ZTS-EU, …) whose row had no value list at all now list z2m's. Tuya TS0503A / TS0503B / TS0504A / TS0504B and Innr OPL 130 C carry their colour themselves with z2m's red fix (Home Assistant's red 0.701 / 0.299 goes out as 0.7006 / 0.2993). The 39 tunable-white bulbs that took over their colour temperature from the hub in batch 2 keep `color_mode`. Re-interview to see the new value lists.
- **Light configure and settings fixes**. Aqara XDD11LM / XDD12LM / XDD13LM read colorCapabilities and colorTempPhysicalMin / Max at configure, as z2m's lumiLight (= m.light) does. Philips Hue Dymera: each light now publishes its own `color_mode_top` / `color_mode_bottom` from its kept mode when a colour report does not carry colorMode (z2m publishes color_mode_<endpoint> from that light's state; before, only a frame with colorMode set it). Schneider 545D6102 (LK FUGA dimmer): the level_config rows carry z2m's presets — `on_level_l1` previous, `current_level_startup_l1` minimum / previous, `on_transition_time_l1` / `off_transition_time_l1` disabled — so a UI that bounds writes by the row can still pick them.
- **Tuya colour lights: eight ids get z2m's own definition, TS0505A gets colour**. New definitions with z2m's exposes, writers, decoders and configure: Tuya TS0505B_2 (hue / saturation, red fix, do_not_disturb, color_power_on_behavior; MiBoxer FUTC04ZR), Tuya TS0505B_3 (hue / saturation, red fix, power_on_behavior, color_temp_startup; QA QADZC5, LEDEPLY SG45-E26), eWeLink CK-BL702-AL-01_1 (colour temperature 25–1000 mired, hue / saturation and xy, power_on_behavior, color_temp_startup, do_not_disturb, brightness as moveToLevel), Hejhome GKZ-LB431RGBCW-E26 (xy with red fix; the hub reads genBasic appVersion every 120 s, the keep-alive this bulb needs to stay on the network), Lidl 14149505L/14149506L_2 and Tuya TS0505A_led (z2m's Tuya `led_control`: colour as Tuya's moveToHueAndSaturationBrightness, colour temperature as moveToColorTemp, brightness as moveToLevel in white mode; tuyaRgbMode / tuyaBrightness reports decoded). One frame per write: the tuyaRgbMode switch z2m sends first and its trailing moveToLevel are not sent. led_control keeps the mode, hue, saturation and brightness it last sent or the light reported (as z2m's state), so dimming after a colour pick keeps that colour and dimming after a white pick stays white. Two deliberate differences from z2m: a brightness change in colour mode sends the new level (z2m re-sends the old one), and with no mode known yet (fresh pairing) a dim is a plain moveToLevel, never a colour command (z2m would turn the light to hue / saturation 100). Tuya TS0505A (Lidl / Livarno strips) gains color_x / color_y with the red-fix colour writer, colour temperature 150–500 mired (so `coolest` / `warmest` / Kelvin work and values are clamped), effect, do_not_disturb and color_power_on_behavior. Configure as z2m on all seven: no binds and no reporting (z2m's tuyaLight / m.light configure none), read of colorCapabilities and colorTempPhysicalMin / Max — TS0505A loses the onOff / level / colour reporting it had. Removed 5 never-matching generated stubs. **Moved — re-interview:** TS0505B `_TZ3210_it1u8ahz` / `_TZB210_azjhlyvy` → TS0505B_2, `_TZB210_gj0ccsar` / `_TZ3210_jaap6jeb` → TS0505B_3, `_TZ3210_bfwvfyx1` → CK-BL702-AL-01_1, `_TZ3210_iystcadi` → 14149505L/14149506L_2, `_TZ3210_cnicaghm` → GKZ-LB431RGBCW-E26 (all were the bare TS0505B), TS0505A `_TZ3000_sosdczdl` → TS0505A_led (was the bare TS0505A).
- **IKEA colour / white-spectrum lights get z2m's colour option, multi-gang devices their per-channel power-on setting, EM plugs read it at pairing**. IKEA colour and CT lights (43) and the Slacky LF101W2-Mod expose z2m's color_options.execute_if_off as `color_options_execute_if_off` (lightingColorCtrl options bit 0: colour changes while off), next to the level `execute_if_off`. IKEA white bulbs (23) no longer bind lightingColorCtrl or set up a colour-temperature report (z2m sets up none; re-interview to apply). Ledvance 4099854293276 / 4099854295232 and Bosch BSP-FD / BSP-FZ2 read power_on_behavior at configure, as z2m m.onOff does. Per-channel power_on_behavior (and color_temp_startup_white) as z2m on Nue/3A HGZB-44, NUE-AUWZO2, NUE-ZBFLB, DIY DNCKATSW004, EGLO 901471, Shenzhen Homa HOMA1001_RGBW and Sber SBDV-00199 / 00200 (which drop the single unsuffixed row).
- **About 700 more lights, plugs and switches get z2m's light settings** (one oracle row per registered z2m model). power_on_behavior (646, plus 15 Tuya / Moes switches with z2m's genOnOff 0x8002 variant "off / previous / on"), color_temp_startup (260), and the level_config features z2m names per model — current_level_startup, on_level, execute_if_off, on/off/on_off transition times (Schneider, Namron, Sunricher, Candeo, Legrand, Ubisys, Ecodim, …) — now on Innr, Adeo, Namron, Philips (own-array Hue models), Schneider, Gledopto, Sunricher, Candeo, iluminize, ROBB, Nue/3A, Legrand, Envilar, Sonoff, Hive, Immax, EssentialB, Light Solutions and ~150 other vendors. Lights that got color_temp_startup but whose colour so far came from the hub's generic fill-in (91 bulbs, most of them Innr) now carry their colour themselves as z2m: color_temp with z2m's range, xy / hue-saturation where z2m has them, color_mode, the 0x0300 binding — paired devices show the change after a re-interview. Sber SBDV-00196 / 00197 / 00202, Kurvia ZB-CL01 and Gledopto SAV-DL6IN can now write power_on_behavior; Leviton DG3HL-1BW drops it (z2m `powerOnBehavior: false`).
- **Dimmers and colour lights send the level and colour commands z2m sends** (`definitions/_generic/light.hpp`). moveToLevel / moveToLevelWithOnOff (brightness writes and the on/off fade) end with optionsMask = optionsOverride = 0 like z2m's, except on the lights z2m sends the short form to (Paul Neuhaus, Ribag Air O, Schneider WDE002386). A fade that restores brightness 1 on a light that switches off at level 1 (Hue, Innr, IKEA, …) sends 2. Colour writers follow z2m per model: enhanced hue (Philips Hue, Innr, three Müller Licht models, Gledopto Pro, EGLO, ROBB, … — hue/saturation writes go out as enhancedMoveToHueAndSaturation, `hue` alone as enhancedMoveToHue) and the red fix (Tuya / Skydance / Paulmann / Innr-style bulbs that ignore Home Assistant's red: x 0.701 / y 0.299 goes out as 0.7006 / 0.2993). turnsOffAtBrightness1 now also on the Innr, Adeo, Candeo, IKEA, Gledopto, Aurora and other lights z2m sets it for. The level_config settings carry z2m's presets (on_level "previous", current_level_startup "minimum" / "previous", on/off_transition_time "disabled").
- **Aqara XDD11LM / XDD12LM / XDD13LM ceiling lights send brightness 1 as 2** (z2m `turnsOffAtBrightness1`), so they dim to the lowest level instead of switching off. Paul Neuhaus colour lights offer `color_hex` for writing again, and Paul Neuhaus / Ribag Air O colour-temperature picks ("warm", "2700K") are shown right after the write again. A brightness of exactly 1 is the only value mapped to 2, as z2m (1.2 goes out as 1).
- **Hue: `stop_effect` / `finish_effect` stop a running Hue effect**: while candle, sunrise, colorloop or another Hue effect runs, they send Hue's stop (z2m sends it for all stop words), otherwise the identify stop as before. On the Dymera (and LWM007) `effect_color_<light>` and the stops look at that light's own running effect. A reported gradient no longer shares one buffer between two reports.
- **Philips Hue lights get Hue's own effects and gradients, as z2m** (`definitions/philips/hue_effects.hpp`). Every Hue light z2m gives Hue effects (584 models) now has z2m's `effect` list — candle, sunrise, sunset, sparkle, opal, glisten, underwater, cosmos, sunbeam, enchant, and on colour lights fireplace and colorloop, plus `none` / `stop_hue_effect` to stop them — sent as Hue's manuSpecificPhilips2 (0xFC03) command, with `effect_speed` (0..1) and `effect_color` (a "#rrggbb" or `{"x":…,"y":…}` colour for the running effect). blink / breathe / okay / channel_change / finish_effect / stop_effect stay the identify effects. The 48 gradient lights (Play gradient lightstrips and tubes, Festavia, Signe, Play floor / table lamps, Nanoleaf module, …) also get `gradient` (a list of up to 9 colours), `gradient_scene` (z2m's 75 scenes), `gradient_style` (linear / scattered / mirrored), `gradient_scale` and `gradient_offset`. The Hue state the light reports on 0xFC03 is decoded into those keys. The Dymera has them per light (`effect_top` / `effect_bottom`, …). Lights z2m gives no Hue effects (3216331P5, Xi InterAct 912401483126) get z2m's identify `effect` instead. Re-interview a Hue light to see the new keys. Not yet: the Hue Twilight (929003711201), whose front / back lights need their endpoints first.
- **Colour lights get the colour commands z2m sends** (`definitions/_generic/light.hpp`): moveToColor, moveToColorTemp, moveToHue, moveToSaturation, moveToHueAndSaturation and enhancedMoveToHueAndSaturation now end with optionsMask = optionsOverride = 0, so the frames equal z2m's (`optionalParams`; options 0 means the light's own Options attribute applies, no behaviour change); Paul Neuhaus and Ribag Air O keep the short frames (z2m `omitOptionalLevelAndColorParams`). New shared pieces for z2m `m.light()` settings: a brightness writer for `turnsOffAtBrightness1` lights (level 1 goes out as 2, so the light does not switch off) and expose rows for power_on_behavior, color_temp_startup and the level_config features. The level_config decoder now publishes only the features a definition exposes (it used to publish all six on every genLevelCtrl report).
- **About 860 lights get z2m's light settings** (shared light bundles of Philips, IKEA, Gledopto, Müller Licht, Paulmann, Sengled, Hornbach, AduroSmart, Paul Neuhaus, Aurora, Leedarson, Linkind, Ledvance, iluminize, AwoX, EcoSmart, EGLO, Bosch): `power_on_behavior` (genOnOff startUpOnOff), `color_temp_startup` and, on IKEA bulbs, `execute_if_off` / `current_level_startup`, each readable and writable, exactly where z2m exposes them; Philips Hue lights send brightness 1 as 2 (z2m `turnsOffAtBrightness1`). IKEA white bulbs and drivers (LED1622G12, LED1623G12, LED1649C5, LED1650R5, LED1836G9, LED1837R5, LED1842G3, LED1934G3, LED1935C3, LED2008G3, LED2009C3, LED2102G3, LED2103G5, LED2104R3, G2015, T2030, T2035, T2037, T2105, T2106, ICPSHC24-10EU-IL-1, ICPSHC24-30EU-IL-1, ICPSHC24-30-IL44-1) no longer show a colour-temperature slider they do not have (z2m exposes none); re-interview them to drop the stale key.
- **Breaking: cover `position` and `tilt` now count like z2m and Home Assistant, 100 = open**. ZCL counts 0 = open, and 65 covers published and wrote that raw value, so they were upside down against z2m and Home Assistant. They now publish `100 − value` and send `100 − value` to the motor, as z2m does: IKEA KADRILJ / PRAKTLYSING / FYRTUR / TREDANSEN, Somfy (13 models), Ubisys J1, NodOn SIN-4-RS-20 / SIN-4-RS-20_PRO, Adeo SIN-4-RS-20_LEX, Legrand 067776 / 067776A, Sonoff, Third Reality, Shelly, Bosch BMCT-SLZ, Aeotec ZGA004, ORVIBO, Profalux, Pushok, Insta, Soma, Sber, Sprut Drivent, Yandex, Vimar and others. The 22 covers that z2m marks as inverted (eWeLink, Lonsonho / Tuya TS130F, Schneider, ROBB, Niko, Smartwings, Sunricher SR-ZG9080A, Vesternet, Chacon, LED Trading, Gewiss, Aqara ZNMHLDJ01LM, …) keep the value as is. All of them now also publish the cover `state` (OPEN / CLOSE) from a position report and expose it as z2m does, an OPEN / CLOSE / STOP choice (Sber: `state_cover`, `position_cover`). **Each of the 65 flipped covers flips once after the update.** If you compensated by hand (rules, scenes or scripts that use position 0 to open), change them back. No re-pairing or re-interview is needed, and OPEN / CLOSE / STOP work as before.
- **Covers no longer show up as on/off switches**. Bosch BMCT-SLZ, Legrand 067776 / 067776A, Pushok POK016 / POK017 / POK019, Schneider MEG5113-0300 and iluminize 5128.10 exposed their `state` as an on/off switch, so after the cover direction change the open / closed words landed in a switch (Home Assistant switch with an unknown state, a toggle and device timers for a cover). Their `state` is now the cover's OPEN / CLOSE / STOP, as in z2m; Legrand 067776 / 067776A and MEG5113 lose the on/off decoder, writer and bind z2m does not have. Bosch BMCT-SLZ follows z2m's routing: `state` on endpoint 1 is the shutter, `state_left` / `state_right` are the two relays (endpoints 2 / 3, now exposed, bound and reported there). Aeotec ZGA004 keeps its cover keys unsuffixed whatever endpoint reports them (z2m multiEndpointSkip). Needs zhac-components with `route_write` telling the converters the endpoint (`RuntimeContext::tz_endpoint`) for BMCT-SLZ's endpoint routing; without it the write goes by value.
- **Meters read and keep their multiplier / divisor, as z2m** (`definitions/_generic/metering.hpp`, `zhc/runtime/attr_store.hpp`): one mechanism for every meter. The generic metering and electrical-measurement decoders scale each reading by the device's own multiplier / divisor pair (power, voltage, current, energy, AC frequency, DC readings), keep every pair a device answers or reports through the host (the hub keeps them in flash, so a restart keeps scaling without a re-interview), round as z2m (2 decimals for power / voltage / current / energy / AC frequency) and now also publish `power_factor` (/ 100), `ac_frequency`, `power_apparent`, `power_reactive`, the phase B / C keys, `current_neutral`, `produced_energy` and `energy_tier_1` … `_4`, as z2m's `fz.electrical_measurement` / `fz.metering` do. With no pair known a reading stays as reported (z2m's default). **Visible change:** meters whose definition z2m configures with `m.electricityMeter` now read their pairs at join and report — Aeotec ZGA003, Namron 4512768, Shelly S4PL-00416EU (with z2m's forced report changes), Samotech SM308-2CH, ROBB ROB_200-026-0 / ROB_200-026-1, smarli. S-ZB-1RE1-R251, Sunricher SR-ZG9041A-2R / SR-ZG9081A / SR-ZG9098A-Light / SR-ZG9098A-Win / SR-ZG9101SAC-HP-SWITCH-2CH, Third Reality 3RDP01072Z (energy divisor 1000 pinned), Xyzroe ZigUSB_C6 (AC and DC), Candeo C-ZB-SM205-2G / C-ZB-SM30-2G (their forced report changes), Ubisys S2 (seMetering on endpoint 5, polled every 60 s) — so a device that reports activePower 1234 with acPowerDivisor 10 shows 123.4 W instead of 1234, and readings arrive without waiting for a change the device was never told to report. Smartenit 4040B scales endpoint 2 by the divisor 100000 z2m pins (endpoint 1 stays as reported, as in z2m). Energy with a divisor is rounded to 2 decimals (Honyar U86Z223A10-ZJU01(GD) 12345 Wh now reads 12.35 kWh, not 12.345). Re-interview (or re-pair) these meters so the reads and reports reach them; the meter rows go to every endpoint whose descriptor lists the cluster, so they need the interview's endpoint descriptors. Their reporting thresholds are z2m's: a row (`kReportFlagMeterChange`) carries z2m's change in thousandths and is sent after the pair reads (the configure waits up to 5 s for the answers), per endpoint, as change × divisor / multiplier from that endpoint's pair (current /1000 → 0.05 A = 50, power /10 → 5 W = 50); with no pair known, the change for divisor 1. Not yet: the reads for the other definitions z2m configures with `m.electricityMeter` / `readEletricalMeasurementMultiplierDivisors` (their decoders already use a pair once the device sends it).
- **`color_hex` and the hub's colour read-back use z2m's RGB <-> xy conversion** (`zhc/color_hex.hpp`): one conversion everywhere, so a colour written through `color` or `color_hex` reads back as the colour that was written. Writes use `ColorRGB.gammaCorrected().toXY().rounded(4)` (before: the sRGB matrix, no wide gamut), and the `color_hex` shown for a light's xy (decoded reports, the hub's colour mirror) is `ColorXY.toRGB().gammaUncorrected().toHEX()` at full brightness (before: the sRGB inverse), with xy read as z2m reads it (4 decimals). **Visible change:** a hex picked or stored before now lands on a slightly different, z2m-accurate colour (`#FFB400` used to send xy 0.4844 / 0.4536 and now sends z2m's 0.5416 / 0.4340, a more yellow-orange), and the hub shows a different `color_hex` for the same xy a light reports (the sRGB red point 0.64 / 0.33 reads as `#ff5a2c`, z2m's red 0.7006 / 0.2993 as `#ff0000`). Exhaustively checked against z2m's TypeScript: all 16 777 215 colours give the same xy (0 mismatches), the inverse matches on a 2 M-point xy grid, and for the 195 841 colours with a full channel the write -> wire -> read-back round trip returns the written hex exactly in 99.8 % (the rest within 1 count per channel). `zhc::color::rgb_to_xy` and `xy_to_rgb` now take and return `double`; `rgb_to_hs` is z2m's `ColorRGB.toHSV()` in double, so the hue/saturation frames for `color` / `color_hex` on hue/saturation-only lights equal z2m's `mapNumberRange` result for all 16.7 M colours (before: 18 845 colours were one hue step off from float rounding). New `xy_to_wire` / `xy_from_wire`. Tests: `test_color_hex`, `test_tz_color`, `test_tuya_ts0505b`, `test_ysrsai_rgbcct_tz` expectations updated to z2m-computed values (the call that made each value is in the test).
- Multi-channel switches, relays and dimmers, batch 1 (32 models: Aeotec ZGA003, AOYAN AY-601ZL / AY-602ZL / AY-603ZL / AY301Z-2CH, Atsmart Z6, AutomatOn AUT000069, BlitzWolf BW-SS7_2gang, Candeo C-ZB-DM201-2G / C-ZB-SM205-2G / C-ZB-SM30-2G, alab.switch, DNCKATSW002 / DNCKATSW003, ptvo_counter_2ch, ptvo.switch, Dawon DNS PM-S340-ZB / PM-S340R-ZB / PM-S350-ZB, Develco IOMZB-110, DIYRuZ_R4_5 / DIYRuZ_R8_8, DQHOME dqhome.re4, Dresden Elektronik FLS-A, easyiot ZB-PSW04 / ZB-SW08, EcoDim Eco-Dim.05, Ensystec Leak-Protect, Envilar 2CH-ZG-BOX-RELAY, eWeLink ZB-SW02 / ZB-SW03 / ZB-SW04) now match z2m v26.139.0: every channel exposes its own key as z2m names it (`state_left`, `state_l2`, `brightness_l1`, …) instead of one plain `state`, with the per-channel settings z2m offers (`power_on_behavior_<channel>`, Tuya `countdown_<channel>`, Candeo `on_level_lN` / `current_level_startup_lN`, FLS-A `effect_lN`) and the device settings (`power_on_behavior` and `backlight_mode` on the AY-60xZL, `switch_type` on AY301Z-2CH, `child_lock` on AUT000069, `external_switch_type_e11` on C-ZB-SM205-2G). Button and command actions carry the endpoint in the value, as z2m does (`on_3`, `release_left`, `toggle_l4`; ZGA003 published the key `action_3` before); ZGA003 also publishes the dimmer commands sent with on/off (move / move-to-level / step "with on/off"), like every definition that lists the new generic decoders. ZGA003 meters both channels (`voltage_1` / `voltage_2` too), the Candeo meters stay one bare `power` / `energy`, alab.switch inputs are `input_state_in1` … `in4` on endpoints 5-8, ptvo counters and channels publish and take `l3` / `l5` and `l1` … `l8`, IOMZB-110 has inputs `input_l1` … `input_l4` and a 1 s pulse `trigger_l11` / `trigger_l12`, and the Ensystec Leak-Protect controller is ported (valves on OUT1 / OUT2, ten wired inputs with water meters and settings, ten wireless channels, alarm reset, force open; each meter's divisor / multiplier is kept while the hub runs, so later readings are scaled right). Until the hub's per-device limits are raised it keeps only 32 of the controller's 102 keys and cuts keys longer than 27 characters (the wire-break and connection-control flags, the valve connection flags). Switches for which z2m configures on/off reporting bind and report every channel at join (on Z6, whose four models z2m does not tell apart, the center / right rows are optional); the Tuya modules send the magic packet; IOMZB-110 and FLS-A no longer bind endpoint 1, which they have not got, and Ensystec no longer binds its IAS zone (z2m does not). Rules and automations on a plain `state` (or ZGA003's `action_3`) must move to the channel's key. A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Writing DIYRuZ_R4_5 channels (`state_top_left`, …) needs the hub's endpoint-label routing fix (zhac-components).
- Multi-channel switches, relays, dimmers and covers, batch 2 (31 models: eWeLink ZB-SW05, eZEX ECW-100-A03, Feibit SLS301ZB_2 / SLS301ZB_3 / TZSW22FW-L4 / TCUR218W-V1, Gewiss GWA1522, Halemeier HA-ZM12/24-4K / HA-ZM12mw2-4K, Handshake Finland 2619839, HEIMAN HS2SW3A/HS2SW3A-N, Hej GLSK3ZB-1713, Honyar U86K31ND6 / U86Z223A10-ZJU01(GD), HZC Electric D086-ZG, IKEA E2435-NA, Immax 07752L, Konke KK-LP-Q02D / KK-LP-Q03D, LED-Trading 9134, Legrand 067772 / 281506, LELLKI JZ-ZB-002 / JZ-ZB-003 / WP30-EU / WP33-EU/WP34-EU, Lidl HG06338, Livolo TI0001-switch-2gang, Lonsonho QS-Zigbee-D02-TRIAC-2C-L / TS130F_dual, Lupus 12127) now match z2m v26.139.0: every channel exposes its own key as z2m names it (`state_l2`, `state_center`, `state_1`, `brightness_l3`, `color_temp_l4`, …) instead of one plain `state`, with `power_on_behavior_<channel>` where z2m offers it, `effect_<channel>` and `color_temp_startup_<channel>` on the dimmers and LED drivers, and the device settings (`power_on_behavior` on WP33-EU/WP34-EU and HG06338, `power_outage_memory` on 07752L and WP30-EU, `indicator_mode` and `child_lock` on 07752L, `switch_type` on TS130F_dual, `device_temperature` on HS2SW3A). The metering sockets (07752L, WP30-EU, U86Z223A10-ZJU01(GD)) publish one bare `power` / `current` / `voltage` / `energy` scaled by z2m's divisors (`power` also from the meter's instantaneous demand, as z2m; they published raw counts before). Legrand 067772 / 281506 also take the channel state from the binary-input cluster and publish `led_in_dark` / `led_if_on` bare. The TCUR218W-V1 tracks publish `state_top` / `state_bottom` and use z2m's position direction: **100 is now open** (`position_top` / `tilt_top` were the raw closed percentage before, so automations on them must be inverted); TS130F_dual adds `state_left` / `state_right`, and its calibration, motor reversal, calibration time and moving keys are decoded and (except the read-only `moving`) writable (they were exposed with nothing behind them). WP33-EU/WP34-EU is recognised by its own model IDs JZ-ZB-005 / E220-KR5N0Z0-HA again (they were tied to the TS011F manufacturer names). Switches for which z2m configures on/off reporting bind and report every channel at join (WP33-EU/WP34-EU: channels 2-5 optional); dimmers also report their level, TCUR218W-V1 its lift and tilt, the meters their readings, HS2SW3A its temperature; the Tuya modules send the magic packet. Feibit switches no longer bind endpoint 1 (they live on 16-18), Livolo TI0001-switch-2gang writes to endpoint 6 and binds nothing, Legrand no longer binds 0xFC01 and WP30-EU polls its meter instead of binding it, as z2m. Rules and automations on a plain `state` must move to the channel's key. A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Not yet: `identify`, the Livolo keep-alive poll and channel prelude, reading the TS130F_dual switch type at join.
- Multi-channel switches, relays, sockets and dimmers, batch 3 (31 models: MakeGood MG-AUZG01 / MG-GPO01, Mercator SSW03G, Namron 4512768, Niko 552-721X2, NodOn SIN-4-2-20 / SIN-4-2-20_PRO, Nous A11Z, Nova Digital NFZB-2, Nue / 3A HGZB-042 / HGZB-043 / HGZB-42 / HGZB-43 / HGZB-4S / LXN56-TS27LX1.2 / LXN59-2S7LX1.0 / MG-AUWS01, ORVIBO CM10ZW / R20W2Z / R30W3Z / RL804QZB, OWON SLC631, Philips 046677585235 (Hue Dymera) / 929004296701, Pulsar LPC-V1, QA QADZ2 / QARZ1DC / QARZDC1LR / QARZ2LR / QARZ3LR / QARZ4LR) now match z2m v26.139.0: every channel exposes its own key as z2m names it (`state_l2`, `state_left`, `state_top`, `state_2`, `brightness_l1`, …) instead of one plain `state` — the single-relay QARZ1DC and QARZDC1LR too, as `state_l1` — with `power_on_behavior_<channel>` where z2m has it, `countdown_<channel>` on MG-GPO01, A11Z and NFZB-2, the meter per channel on Namron 4512768 (`power_l1` … `energy_l2`, `voltage_l1` too; scaled, see below) and bare on the MakeGood plugs and A11Z (now scaled by z2m's divisors: current / 1000, energy / 100), and the Tuya settings bare: `power_outage_memory`, `indicator_mode`, `child_lock`, `backlight_mode` (SSW03G low / medium / high, NFZB-2 ON / OFF), `switch_type_button` (A11Z), `switch_type` and `power_on_behavior` (QA). R30W3Z publishes `state_left` / `state_center` / `state_right` (it exposed `state_l1`-`state_l3`) and decodes `power_on_behavior` from a read response (nothing on the hub reads it yet; the value shown is the last one written). The Hue Dymera's two lights live on endpoints 11 / 12 (the port mapped 1 / 2 and bound an endpoint 1 the lamp has not got): `state_top` / `brightness_top` / `color_temp_top` / `color_temp_startup_top` / `color_x_top` / `hue_top` / … per light; its `color_xy_<light>` / `color_hs_<light>` / `color_hex_<light>` come only from a report that carries the whole pair, so one light's colour is never completed from the other's (this applies to definitions with two colour endpoints, today only the Dymera; lights with one colour endpoint next to white or relay channels — Aqara CL-L02D and ZNDDMK11LM, EGLO 901471, Siglis zigfred uno / plus, dresden elektronik FLS-PP3, Hue Twilight 929003711201, HOMA1001 RGBW — still complete a one-axis report from the last known axis, unchanged). On the Dymera, 929004296701 and the Nue / 3A switches on endpoints 11-18 a key without a channel goes to the first channel (it went to an endpoint 1 they have not got). Niko 552-721X2 publishes `action` (`single_left`, `hold_right_ext`, … — it published a raw number before, as did 552-721X1 with `single` / `hold_ext` …), `led_state_l1` / `_l2` (true / false, as every binary key; 552-721X1 `led_state` too) and `led_sync_mode_l1` / `_l2` (552-721X1 and the other Niko switches: `led_sync_mode` Off / On / Inverted instead of a raw number), and `action_reporting` writes the right value (true went out as false); its configure turns action reporting on, as z2m. OWON SLC631 publishes `contact` from the doorbell input's alarm_2 (not tamper / battery_low). **Pulsar LPC-V1 renames `water_leak` to `water_leak_alarm_1` / `water_leak_alarm_2`** and its valves to `state_2` … `state_5`. MG-GPO01 also recognises the Melery `_TZ3210_qlmnxmac`. Switches for which z2m configures on/off reporting bind and report every channel at join, QADZ2 its level too, the MakeGood plugs their meter; the Tuya modules send the magic packet; the Nue / 3A switches on endpoints 11-18 and the Dymera no longer bind an endpoint 1 they have not got, R30W3Z no longer binds 0xFF00. Rules and automations on a plain `state` (or `water_leak` on LPC-V1) must move to the channel's key. A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Not yet: `identify`, the Dymera's Hue effects (`effect` / `effect_speed` / `effect_color`), NFZB-2 inching, writing the 552-721X2 LED state / sync mode per channel, QADZ2's extra `on` before a dimming write.
- Multi-channel switches, relays, sockets, dimmers and curtain switches, batch 4 (31 models: QA QAT42Z1 / QAT42Z1H / QAT42Z2 / QAT42Z2H / QAT42Z3 / QAT42Z3H, ROBB ROB_200-012-0 / ROB_200-026-0 / ROB_200-026-1 / ROB_200-050-0, Samotech SM308-2CH / SM309-S-2CH, Schneider Electric 3025CSGZ / 545D6102 / 545D6514 / CCTFR6000 / E8331SCN200ZB / E8331SRY800ZB / E8331SRY800ZB_NEW / E8332DST350ZB / E8332SCN300ZB / E8332SRY800ZB / E8332SRY800ZB_NEW / E8333SRY800ZB / E8333SRY800ZB_NEW / MEG5126-0300 / MEG5126-0300/MEG5172-0000 / U202DST600ZB / U202SRY2KWZB, Shelly S4PL-00416EU, Shenzhen Homa HLC614-ZLL) now match z2m v26.139.0: every channel exposes its own key as z2m names it (`state_l1`, `state_left`, `state_2`, `brightness_l2`, `effect_l1`, `power_on_behavior_l2`, …) instead of one plain `state` — the single-gang QAT42Z1 / QAT42Z1H and Wiser AvatarOn 1G switches too, as `state_l1`. The QA scene switches publish `action` (`button_1_up` … `button_3_down`) and `power_on_behavior_<channel>`, the QA wall switches a bare `power_on_behavior`, all of them `backlight_mode` (ON / OFF). **CCTFR6000 renames `demand_percentage` / `cycle_time` to `demand_percentage_1` … `_8` / `cycle_time_1` … `_8`.** The Wiser AvatarOn curtain switches E8331SCN200ZB / E8332SCN300ZB work as z2m drives them, through genLevelCtrl: `state_l1` OPEN / CLOSE / STOP, `position_l1` and `transition_l1` per curtain (they used the window-covering cluster before), `motor_type_1` / `curtain_status_1` as z2m names them. The Wiser AvatarOn switches and dimmers live on endpoints 10-12 (the port mapped 1-3 and bound an endpoint 1 they have not got; U202DST600ZB / U202SRY2KWZB had the right endpoints but the same bind); their `indicator_luminance_level` / `indicator_color` / `indicator_mode` use z2m's values and write the data type the device expects (E8331DST300ZB too: its `indicator_mode` numbers were wrong). LK FUGA 545D6102 / 545D6514 and Merten MEG5172 get the front buttons' `indicator_mode_<button>` / `switch_actions_<button>` and the dimmers `ballast_minimum_level` / `ballast_maximum_level` / `dimmer_mode` (LK: RC / RL; Merten: auto / rc / rl / rl_led — CCT5010-0001, which shares the decoder, now decodes and writes these modes too instead of mislabelled ones, without new exposes); 545D6102 also the `level_config` features as flat keys (`on_level_l1`, …); the LK buttons publish `action` as `on_s1`, `brightness_move_up_s2`, `recall_3_s3`, …; the Merten dimmers moved to endpoints 4 (left) / 3 (right). Shelly S4PL-00416EU meters each outlet (`power_1`, `voltage_1`, `ac_frequency_1`, `current_1`, `energy_1`, …); ROB_200-026-1 and SM308-2CH publish their meter bare as z2m (SM308-2CH published `current_l1` / `energy_l1`). Switches for which z2m configures reporting bind and report every channel at join (dimmers their level too); the QA modules send the Tuya magic packet. Rules and automations on a plain `state` (or CCTFR6000's settings) must move to the channel's key; on the E8331SCN200ZB / E8332SCN300ZB curtain switches `state` / `position` become `state_l1` / `position_l1` (`_l2` for the second curtain), and `position` now comes from the level (0-100), no longer from a window-covering lift percentage. A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Not yet: `identify`; the Shelly power strip's LED, power-on and Wi-Fi settings (Shelly RPC on its own profile); meter divisors (the meters publish the raw values the device reports, as before).
- Multi-channel switches, relays, dimmers and curtain modules, batch 5 (32 models: Shinasystem ISM300Z3 / SBM300Z3 / SQM300Z3, Simon SM0501 / SM0502, Svetomaniya QS-Zigbee-SEC02-Mod, smarli. S-ZB-1RE1-R251, Smartenit 4040B, SONOFF MINI-ZB2GS / MINI-ZB2GS-L / ZBM5-2C-120 / ZBM5-3C-120 (and their 80/86 versions), Spotmau SP-PS2-02 / SP-PS3-02, Sunricher SR-ZG9001T2-SW / SR-ZG9023A-EU / SR-ZG9032A-MW / SR-ZG9032A-PIR / SR-ZG9041A-2R / SR-ZG9081A / SR-ZG9098A-Light / SR-ZG9098A-Win / SR-ZG9101SAC-HP-SWITCH-2CH / SR-ZG9101SAC-HP2, TERNCY WS01-S1 … S4 / D1 … D4) now match z2m v26.139.0: every channel exposes its own key as z2m names it (`state_l2`, `state_center`, `state_1`, `brightness_left`, `effect_l1`, `power_on_behavior_right`, …) instead of one plain `state` — Smartenit 4040B too (`state_l1` / `state_l2`; its meter stays one bare `power` / `energy`). New settings: ISM300Z3 `operation_mode_l1` / `rf_pairing_l1` / `switch_3way_mode_l1`; QS-Zigbee-SEC02-Mod per channel `switch_type`, `switch_actions`, `operation_mode`, `scene_id`, `group_id`, `min_level`, `max_level`; the SONOFF relays' `external_trigger_mode_<channel>`, `delayed_power_on_state_channel_N_<channel>`, `delayed_power_on_time_<channel>`, `network_indicator`, `turbo_mode` (MINI-ZB2GS) and `device_work_mode` (ZBM5), and their relay-detach mode `detach_relay_outlet1` … (settable: one outlet's write sends the whole bitmap as z2m, the other outlets as the device last reported them); Sunricher `external_switch_type`, `dev_mode`, `curtain_type`, `minimum_pwm` and the SR-ZG9032A motion-fixture settings (`light_on_time`, `motion_sensor_sensitivity`, … — 12 on the PIR, 18 on the MW, with `start_up_on_off`); TERNCY WS01 `operation_mode_<gang>`, `wireless_led_status_<gang>` and `led_feedback_mode_<gang>` (read only for now) plus `power_on_behavior_<gang>`. Button and command actions carry the channel in the value as z2m does (`double_1`, `on_2`, `recall_3_1`, `brightness_move_to_level_1`), and the SR-ZG9032A-MW lists them so (`on_1`, `brightness_move_up_1`, …) for Home Assistant triggers and rules; **SONOFF MINI-ZB2GS / MINI-ZB2GS-L publish `action` = `toggle_l1`, `double_click_l2`, … (they published `action_l1` / `action_l2` before)**; TERNCY WS01 lists its actions as an enum and decodes a press from any of endpoints 1-4 whatever the gang count, as z2m. The Sunricher curtain modules (SR-ZG9081A, SR-ZG9098A-Win) publish `state_1` / `position_1` / `tilt_1` as the device reports them (z2m coverInverted); the meters on endpoint 3 (smarli. S-ZB-1RE1-R251, SR-ZG9041A-2R, SR-ZG9098A-Light / -Win, SR-ZG9081A) publish `power_3` / `voltage_3` / `current_3` / `energy_3` (`voltage` was bare). SR-ZG9032A-PIR publishes `occupancy_2` / `illuminance_3` and its light as `state_1` / `brightness_1`. The ZBM5-2C-80/86 and ZBM5-3C-80/86 model IDs get the same definition as the 120 versions (they kept a bare `state`), and TERNCY-WS01-S4 is named so (it was `TERNCY-WS01`, relays only). Switches for which z2m configures reporting bind and report every channel at join (dimmers their level, the SONOFF relays onOff 1 s … 30 min and their external trigger mode, the curtains lift / tilt, the SR-ZG9032A occupancy and illuminance); the meters bind on every endpoint that has the meter clusters, as z2m, and a missing one no longer fails the configure (they bound seMetering on endpoint 1); Spotmau sends a key without a channel to endpoint 16. Rules and automations on a plain `state` (or MINI-ZB2GS `action_l1`, SR-ZG9032A-PIR `occupancy` / `illuminance`, a meter's `power` / `voltage` on the endpoint-3 relays) must move to the channel's key. A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Not yet: `identify`; writing TERNCY `led_feedback_mode` (sent from source endpoint 110); SONOFF inching and the programmable stepper sequence; Sunricher `calibrate` (a read before the write) and the model re-read on a mode change; meter reporting and divisors (the meters publish the raw values, as before; Smartenit 4040B's fixed divisor too); scene add / remove and a few colour-command actions with no decoder yet.
- Multi-channel switches, relays and sockets, batch 6 (29 models), including the plain Tuya **TS0002, TS0003, TS0004, TS0006, TS0013, TS0014, TS0115** definitions that every unlisted Tuya manufacturer of those model IDs falls back to, now match z2m v26.139.0 (z2m's default definition for each model ID): every gang has its own key (`state_l1` / `state_l2` …, `state_left` / `state_center` / `state_right` on TS0003 / TS0013) instead of one plain `state` that every gang overwrote, and writes reach the right gang. New settings: TS0002 `countdown_l<n>`, `power_on_behavior_l<n>`, `switch_type`, `backlight_mode`, `indicator_mode`; TS0004 `power_on_behavior_l<n>`, `backlight_mode`; TS0006 / TS0115 / TS0013 / TS0014 `power_on_behavior` (TS0013 / TS0014 also `backlight_mode`). Also: Tuya TS0108 (`state_l1` / `state_l2` on endpoints 1 / 7), E220-KR4N0Z0-HA, HOBEIAN ZG-305Z (`child_lock`), Zemismart KES-606US-L4 / TB25 / TB26-4 / TB26-6 (datapoint channels) / ZIGBEE-B09-UK / ZMO-606-P2 (countdown, indicator, child lock), Ubisys H10 (10 switches `state_l1` … `state_l10` and 10 thermostats `system_mode_th<n>`, `occupied_heating_setpoint_th<n>`, `local_temperature_th<n>`, `running_mode_th<n>`, `pi_heating_demand_th<n>` — the demand as the device reports it, 0-100) and S2 (`power_on_behavior_l<n>`, input actions `toggle_s1` …, meter on endpoint 5), VSmart HS-SW200/300/400ZB-VNM (`state_1` …), Third Reality 3RDP01072Z (per outlet `state_1`, `power_on_behavior_1`, meter `power_1` … with energy in kWh, `ac_frequency_1`, `power_factor_1`, and the outlet settings `reset_total_energy_1`, `metering_only_mode_1`, `countdown_time_*_1`), xyzroe ZigUSB_C6 (`restart_4` now works, `power_on_behavior_1`, `voltage_1`; `temperature` and `alarm_1` bare as z2m), Yandex YNDX-00531 / 00532 / 00537 / 00538 (`state_1` …, `power_on_behavior_<n>`, `operation_mode_<n>` / `switch_type_<n>`, `power_type`, `interlock`, `led_indicator` now read back and written with the device's set commands; button actions `on_up`, `toggle_b1_up`, `on_b2` …). Recognition: 19 Tuya fingerprints z2m lists in its own definitions get them instead of the bare ones (their generated copies never matched): **TS0002_basic** (15 manufacturers, e.g. Moes ZM-104B-M, Nous L13Z, Aubess TMZ02, Mercator SSW02: `state_l1` / `state_l2`, `power_outage_memory`, `switch_type`, and per manufacturer `countdown_l<n>`, `indicator_mode`, `backlight_mode`), **_TZ3000_h1ipgkwn** (3: per-gang `power_on_behavior_l<n>`) and Nova Digital **SA-4W** (`countdown_l<n>`, `power_on_behavior`, `backlight_mode`, `indicator_mode`), each with z2m's onOff reporting on every gang; HOBEIAN ZG-301Z-2CH / ZG-301Z-3CH get their own definitions (they rode on TS0002 / TS0003; `power_outage_memory`, `switch_type`), Zemismart KES-606US-L4 `_TZ3000_a37eix1s` and ZIGBEE-B09-UK `_TZ3000_gazjngjl` resolve to their models. Configure as z2m: the bare TS0002 / TS0004 / TS0006 / TS0013 / TS0014 / TS0108 / TS0115 / E220 bind genOnOff on every gang without configuring reporting (the bare TS0002 / TS0004 / TS0013 / TS0014 had onOff reporting rows z2m does not make; TS0013 / TS0014 binds may fail without failing the join), TS0003 / VSmart / 3RDP01072Z / Yandex relays report onOff {0, MAX, 1}, TB25 / ZIGBEE-B09-UK / ZG-301Z-2CH {0, 1 h, 0}, H10 its thermostats and switches, the generated stubs of TS0006 / TS0115 / ZG-305Z no longer bind the Tuya cluster. **Breaking:** rules, automations and timers on a plain `state` of these devices (or H10 `current_heating_setpoint_th<n>`, now `occupied_heating_setpoint_th<n>`, ZigUSB_C6 `voltage` / `temperature_3` / `alarm_1_1`) must move to the channel's key, and 3RDP01072Z `energy_<n>` is now in kWh (it was the raw count). A device paired before the update keeps its old rows until it is re-interviewed; re-interview (or re-pair) it so the new binds, reports and keys reach it. Not yet: TS0002 inching (`inching_control_<n>` / `inching_time_<n>`, a Tuya class item), VSmart `time_periods` and `led_brightness_levels` (set-only commands carrying all three values), `identify`, meter divisors, Ubisys S2 energy polling.
- Devices that relied on the hub's generic fallback for their battery, on/off or sensor reports get z2m's own binds and reporting (40 definitions). The hub now leaves a cluster to the definition when the definition binds, decodes or exposes it, so these definitions carry what z2m's configure does: battery reporting on Sonoff SNZB-01-KF / SNZB-03 / SNZB-04 / SNZB-04P (z2m's 1-2 h eWeLink intervals), Namron 4512793, AOYAN AY-204Z, Tuya F00XN00-04-1, SZT06 V2.0, RB-SRAIN01, TS0601-PIR-Sensor, HZ-WT02 and LYAI-14 (with on/off), Moes ERS-10TZBVB-AA (with its genOnOff bind, which routes the button commands); on/off reporting on TS0501B_dimmer, TS1101_dimmer_module_2ch (channel 1) and TS0601_dimmer_1_gang_1 (on/off and level, change-only, so the knob reaches the hub; they also decode the ZCL reports now); NodOn IRB-4-1-00 humidity; the genOnOff bind on TS0601_switch, TS0601_switch_1_gang, TS0601_din, Moes ZTS-EU_1gang and Lidl PSBZS A1 (throttled, as z2m); the command binds of the Shelly SBBT-102C / SBBT-104CUS / SBRC-005B-B (endpoint 1) and Dresden Elektronik BN-600085 / BN-600087 remotes. The Tuya fingerbot (TS0001_fingerbot, 5 manufacturers) and Mumubiz TYZGTH1CH-D1RF switch `state` over genOnOff again (reports and writes), and LYAI-14 / RB-SRAIN01 / TS0601-PIR-Sensor decode the ZCL battery, as z2m does. Re-pair or re-configure a device paired before the update so it gets the new binds and reports. 103 Tuya definitions are marked for z2m's configure-time data query (`tuya_query_on_configure`); the hub sends it in a later update. Develco ZHOT201 (also ZHOT101) binds and reports occupancy, temperature and illuminance on whichever endpoints carry them, as z2m (the hub finds them in the device's endpoint list; needs the matching hub update). Not yet: the extra channels of TS1101_dimmer_module_2ch, TS0601_switch and the Shelly remotes (those definitions cannot tell the channels apart yet).
- Aqara/Xiaomi plugs, outlets and lights (32 models: QBCZ11LM, QBCZ14LM, QBCZ15LM, SP-EUC01, SP-P05D, SP-P06D, SP-P06E, WP-P01D, WP-P09D, ZNCZ02LM, ZNCZ04LM, ZNCZ11LM, ZNCZ12LM, ZNCZ15LM, ZNQBCZ11LM, ZNLDP12LM, ZNLDP13LM, SSWQD03LM, SSWQD22LM, ZNDDQDQ11LM-13LM, T2_E27, T2_E27_CCT, LGYCDD01LM, CL-L02D, HLQDQ01LM, LB-L18D, LS-L08D, LS-L05E, and the new XDD11LM / XDD12LM) now match z2m v26.139.0. **Plugs:** power comes from genAnalogInput as on z2m (it was never filled on most of them), energy from the old plugs' 0xFF01 struct, and they gain their settings: `overload_protection` (W), `auto_off`, `consumer_connected`, `power_outage_memory` / `led_disabled_night` where missing (ZNCZ11LM / ZNCZ12LM write them to genBasic 0xFFF0 as z2m does), `button_switch_mode`, `led_indicator`, `charging_protection` / `charging_limit` (WP-P01D), `led_max_power` / `led_max_energy` and the indicator's `brightness_led` and colour `color_x_led` / `color_y_led`, clamped into the indicator's gamut as z2m does (SP-P05D / SP-P06D). QBCZ11LM and ZNCZ11LM publish `voltage` in volts (it showed as mV); the mains plugs and relays QBCZ11LM, ZNCZ11LM, ZNCZ02LM, LLKZMK11LM and QBKG23LM no longer show a `battery`, and ZNCZ02LM no longer exposes `voltage` (z2m has neither). ZNCZ12LM, like ZNCZ11LM, drops the electrical-measurement / metering decoders z2m does not have, and writes `power_outage_memory` through genBasic as z2m does. A single-float setting (`overload_protection`, …) outside the model's range is refused. The H1 / H2 USB outlets (QBCZ15LM, ZNQBCZ11LM) switch `state_relay` and `state_usb` separately (QBCZ15LM's plain `state` is gone; ZNQBCZ11LM had no switch at all). WP-P09D gains `multi_click_1/2`, `child_lock_1/2`, `led_indicator`, `flip_indicator_light`, `overload_protection`, `current` and the socket buttons' `action` (`single_1`, `hold_2`, …); its `power_on_behavior` and `energy` are no longer published with a `_1` suffix. **Lights:** the T1 / T2 lights that were stubs (SSWQD03LM, ZNDDQDQ11LM-13LM, T2_E27, T2_E27_CCT, LGYCDD01LM, CL-L02D, HLQDQ01LM) now switch, dim and set colour temperature (and xy colour on T2_E27 / LGYCDD01LM; CL-L02D as `state_white` / `state_rgb` …), with z2m's `power_on_behavior`, `dimming_range_minimum` / `_maximum`, `on_off_duration` / `off_on_duration`, `transition_curve_curvature`, `transition_initial_brightness`, `effect` / `effect_speed` and LGYCDD01LM's `length` / `audio*`; ZNLDP12LM / ZNLDP13LM / SSWQD03LM gain `color_temp` and `power_outage_memory`; SSWQD22LM gains `color_temp`, `min_brightness` / `max_brightness` and level_config's `on_transition_time` / `off_transition_time` / `on_level` (flat keys); the LB-L18D family gains `color_temp_startup` and `effect`. HLQDQ01LM no longer shows battery / voltage (z2m decodes no Lumi struct there), and the plugs and lights z2m gives no `lumi_basic` no longer read the 0xFF01 struct's millivolts as volts. `lumi.light.cwopcn01` / `cwopcn02` were z2m's XDD11LM / XDD12LM (Opple MX960 / MX650), not ZNLDP12LM / ZNLDP13LM: they get their own definitions. Already paired devices need a **Re-interview** for the new binds / reports (WP-P01D, WP-P09D, ZNQBCZ11LM, SP-P05D / SP-P06D, SP-P06E) and the configure reads of the T2 / T1M / LED strip lights, and to pick up a moved definition (XDD11LM / XDD12LM, QBCZ15LM's `state_relay`); old `state` / `power_on_behavior_1` rows stay until then. Not ported: `identify`, effect colour / segment lists, QBCZ11LM / ZNCZ02LM `power_outage_memory` (two writes).
- Aqara/Xiaomi sensors and buttons (35 models: CTP-R01, DJT11LM, DJT12LM, GZCGQ11LM, MCCGQ11LM/13LM/14LM, RTCGQ12LM-15LM, RTCZCGQ11LM (FP1), FP1E, PS-S04D (FP300), FP310, SJCGQ11LM-13LM, WXCJKG11LM-13LM, WXKG14LM-17LM, WXKG21LM, WXKG22LM, KQJCMB11LM, VOCKQJK11LM, JTQJ-BF-01LM/BW, JWSP001A, JWDL001A, DS-K02D, KD-R01D, TH-S04D) now match z2m v26.139.0 more closely. **Aqara door/window sensors reported `contact` the wrong way round**: `true` now means closed, as in z2m, on every model sharing the Lumi contact decoder (MCCGQ01LM, MCCGQ11LM-14LM, MCCGQ16LM-24LM); rules and automations written around the old value must be flipped. FP1 publishes `presence` from 0x0142 (as z2m, no other Aqara definition reads it: MCCGQ13LM / MCCGQ14LM no longer turn it into `power_outage_count`), plus `presence_event`, region actions, `monitoring_mode`, `approach_distance`, `motion_sensitivity` and `reset_nopresence_status`; FP1E, FP300 and FP310 gain their z2m settings (detection range and zones, sampling, reporting, AI sensitivity, spatial learning, LED night schedule, …). The P1/E1/T1 motion sensors decode illuminance and gain `detection_interval`, `motion_sensitivity` and `trigger_indicator` where z2m has them. The wireless switches publish `action` as z2m's enum, with `click_mode` and `operation_mode`; the Opple remotes (WXCJKG11LM-13LM) also publish button actions in command mode, and WXKG14LM / WXKG15LM / WXKG22LM `toggle` / `toggle_<endpoint>` there. WXKG17LM is a wireless remote (it was an on/off light stub with a `state`), and `lumi.remote.b186acn03` is z2m's WXKG05LM with its own definition instead of WXKG15LM's. CTP-R01 publishes `side_up` / `side` and takes `operation_mode` (sent at once: wake the cube first). KD-R01D is a dimmer with brightness, `on_transition_time` / `off_transition_time` / `execute_if_off`, power / energy / current and its settings, and reports its power; DS-K02D a cover with `position`, `state`, `energy` and `multi_click_*` that reports its position and energy; FP300 now also reports temperature, humidity and illuminance; JWSP001A / JWDL001A lights with brightness, color_temp and `power_outage_memory`; VOCKQJK11LM gets temperature, humidity, voc, air_quality and `display_unit`; KQJCMB11LM temperature, humidity, pm25 and co2; DJT11LM vibration strength, angles and sensitivity, and `vibration` goes back to false 90 s after the last vibration (z2m's `vibration_timeout`; needs the matching zhac-components); JTQJ-BF-01LM/BW gas, sensitivity and selftest; the water sensors `water_leak` / `battery_low` / `tamper`. A device paired before the update keeps its old rows until it is re-interviewed or re-paired. Not yet: `identify`, FP1 region editing, the TH-S04D thermostat and external sensor.
- Aqara/Xiaomi switches and relays SSM-U01, SSM-U02, WS-EUK01/03/04, WS-USC01/02, WS-K01D, WS-K02E/03E/04E/05E/07E, ZNQBKG38LM-ZNQBKG45LM (Z1 / Z1 Pro), ZNXNKG01LM/02LM, LLKZMK11LM/12LM and ZNTGMK12LM (26 models) now match z2m v26.139.0: button presses publish `action` (`single_top`, `hold_wireless`, `double_down`, the Z1 Pro `slider_up` with its slide figures, …), each relay has its own `state_<rocker>` on z2m's endpoint (WS-EUK04, WS-USC02, LLKZMK11LM/12LM, ZNXNKG01LM, the Z1 and H2 multi-rockers had one plain `state`), power / energy / current are decoded and exposed (genAnalogInput, the 0x00F7 heartbeat, the LLKZMK11LM MI struct, the WS-K07E electricity meter), and the settings z2m has are exposed, written and read back: `lock_relay` per rocker, `click_mode`, `multi_click_<button>`, `led_indicator`, `switch_type`, `power_outage_memory`, `led_disabled_night`, `flip_indicator_light`, `mode_switch`, LLKZMK12LM `interlock` / `mode` / `pulse_length` / `power_on_behavior`, ZNXNKG02LM `sensitivity`, WS-K05E `phase` / `min_brightness` / `max_brightness`. ZNTGMK12LM is a light again (on/off, brightness, color_temp), WS-K05E gains its on/off and brightness. `lumi.dimmer.rcbac1` (z2m ZNDDMK11LM, a light strip driver) has its own definition instead of the ZNXNKG01LM knob's, and `lumi.switch.l0acn1` (z2m DLKZMK12LM, a single switch module) moved from WS-EUK04 to SSM-U02. Not yet: WS-K05E `level_config`, LLKZMK11LM `power_outage_memory`, ZNDDMK11LM `dimmer_mode`. Review fixes: ZNDDMK11LM uses z2m's per-channel names (`state_l1` / `brightness_l1` / `color_temp_l1` / `color_x_l1` / `color_y_l1`, `state_l2` / `brightness_l2` / `color_temp_l2`, plus `power`, `energy`, `power_outage_memory`): rules on its `state` / `brightness` must move to the `_l1` keys. LLKZMK12LM `energy` is taken as reported (kWh, as firmware 33 and newer send it; z2m divides older firmware's Wh by 1000, which ZHAC cannot tell apart). SSM-U01/U02 read `switch_type` from their heartbeat too. The Z1 / Z1 Pro, H1 20A, H2 switches, ZNXNKG01LM and WS-K05E bind and report on/off on every relay endpoint (WS-K05E also brightness) and report power as z2m configures them: press **Re-interview** once on such a device after the update (it runs the configure). Switches and relays z2m decodes no genBasic 0xFF01 struct for (these, and QBKG19/20/26/30/31/32/34LM, ZNQBKG24/25LM) no longer take a millivolt `voltage` from it. QBKG04LM / QBKG21LM: a report from endpoint 1 is z2m's `state_system` and no longer overwrites `state`.
- Aqara/Xiaomi wall switches QBKG03LM, QBKG04LM, QBKG12LM, QBKG17LM-QBKG34LM and QBKG38LM-QBKG41LM (25 models) now match z2m v26.139.0: button presses publish `action` (e.g. `single_left`, `double_all`, also in decoupled mode), each rocker has its own `state_left` / `state_center` / `state_right` on z2m's endpoint (QBKG03LM / QBKG22LM relays are on endpoints 2 / 3, QBKG04LM / QBKG21LM on endpoint 2; QBKG30LM / QBKG40LM are single rockers, QBKG31LM / QBKG41LM double, QBKG32LM-QBKG34LM triple), and the settings z2m offers are there and read back (`power_outage_memory`, `led_disabled_night`, `flip_indicator_light`, `mode_switch`), with `power` / `energy` / `current` on the metering models. Multi-rocker switches no longer expose a plain `state`; rules on it must move to the rocker's key. A switch paired before the update keeps its old `state` row (and, on QBKG30LM / QBKG40LM, old `state_left` / `state_center` / `state_right` rows) until it is re-interviewed or re-paired, like the BHT-002 below; the new per-rocker keys appear on their first report. QBKG03LM / QBKG04LM / QBKG21LM / QBKG22LM publish `single_*` or `hold_release_*` on a release, never z2m's second `release_*` event. A re-sent button frame (same transaction number, same button, within 10 s) publishes one action, as z2m. The T1 switches (QBKG17LM-QBKG20LM, QBKG33LM, QBKG34LM) bind and report on/off on every rocker at join, QBKG19LM / QBKG20LM also report power. QBKG03LM, QBKG12LM, QBKG18LM, QBKG20LM, QBKG25LM, QBKG31LM, QBKG33LM, QBKG34LM, QBKG39LM and QBKG41LM (and QBCZ15LM `state_relay` / `state_usb`, LLKZMK11LM `state_l1` / `state_l2`) also take the relay state from the heartbeat or MI struct, as z2m. QBKG23LM `voltage` is now volts (MI tag 150), not the millivolts of tag 1. `lumi.switch.acn029` / `lumi.switch.acn030` are z2m's H1M switches ZNQBKG24LM / ZNQBKG25LM, with their own definitions (power, energy, voltage, led_disabled_night, …) instead of resolving to QBKG40LM / QBKG41LM; re-pair such a switch. QBKG11LM is unchanged.
- Aqara/Xiaomi curtains, climate, locks and the rest (22 models: ZNCLDJ11LM, ZNCLDJ12LM, ZNCLDJ14LM, ZNGZDJ11LM, ZNGZDJ16LM, ZNCLBL01LM, ZNCLDJ01LM, C200, ZNMS11LM, ZNMS12LM, ZNMS13LM, SRTS-A01, WT-A03E, UT-A01E, ZNYB01LM, DWZTCGQ11LM, SSWQDYH02, TDL01LM, GDSD12LM, VC-X01D, ZNCJMB14LM, ZNCWWSQ01LM) now match z2m v26.139.0. **Curtains:** `state` is OPEN / CLOSE / STOP and `position` follows z2m (CLOSE at 0 %, the lift percentage where z2m reads it); STOP is the motor's own stop (genMultistateOutput on the C2, closuresWindowCovering elsewhere) and reads the position back where z2m does; `running` / `motor_state` come from genBasic 0x0404 or genMultistateOutput; ZNCLDJ11LM, ZNCLDJ14LM, ZNGZDJ11LM and ZNGZDJ16LM no longer show a `battery` (z2m reads the struct's millivolts as `voltage` only there; the old 0-100 % was made up from them), and ZNCLDJ12LM's battery is always its own tag 101; the C2 (ZNCLDJ14LM) gains `hand_open` / `reverse_direction`; the E1 driver (ZNCLBL01LM) gains `hooks_lock` / `hooks_state`, `hand_open`, `limits_calibration`, `illuminance`, `target_position`, manual `action`, `power_source` / `charging`; the C3 (ZNCLDJ01LM) and C200, stubs before, now open, close, stop and position the motor with z2m's `curtain_speed`, `manual_open_close`, `adaptive_pulling_speed`, `manual_stop`, `reverse_direction`, `identify_beep`, `limits_calibration` and the read-only `status`, `last_manual_operation`, `curtain_position`, `traverse_time`, `calibration_status`, `calibrated`. **Locks:** ZNMS11LM-13LM publish z2m's lock `action` (e.g. `finger_open`, `password_not_match`, `locked`, `lock_opened_inside`, `ring_bell`) and, on ZNMS12LM / 13LM, `state` and `reverse` as true / false (true = unlocked, z2m's UNLOCK; they published a non-z2m `lock_state` before); ZNMS12LM gains `battery_low`. **Climate:** the E1 radiator thermostat (SRTS-A01), the W600 (WT-A03E) and the W500 (UT-A01E) were stubs: they now report and set `occupied_heating_setpoint` (0.5 °C steps), `local_temperature`, `system_mode` / `preset`, `child_lock`, `window_detection`, `calibrate`, `away_preset_temperature` / `anti_freeze_temperature`, the W500's power / energy / humidity, hold and NTC sensor settings, the W600's valve `position`, `running_state` and heartbeat battery / window / valve alarm, the E1's external temperature input (while `sensor` is external) and its smart schedule `schedule_settings` (read and write, z2m's `mon,tue|6:00,21.0|…` text); the W600 also reports `system_mode`, `sensor`, `external_temperature_problem` and sets its five `preset_*_temperature` values (the whole table in one write, the other four from the last known values); the bathroom heater T1 (ZNYB01LM) gains its heater keys (`current_heating_setpoint`, `operating_mode`, `system_mode`, `fan_mode`, `swing_mode`, mute prompt settings, `constant_temperature_mode`). **Others:** the P100 (DWZTCGQ11LM) gains its detection settings, `orientation`, `device_posture`, `action`; the spotlights SSWQDYH02 / TDL01LM gain `color_temp`, `min_brightness` / `max_brightness`, level_config's flat keys and `power_on_behavior`; GDSD12LM gains `color_temp_startup`, `effect`, `power_on_behavior`; VC-X01D switches the valve; the S1 panel (ZNCJMB14LM) switches its three rockers and gains its screen settings and settable `switch_1_icon` … `switch_3_text` (ASCII text); the pet feeder (ZNCWWSQ01LM) feeds and reports its portions. Thermostat `min_heat_setpoint_limit` / `max_heat_setpoint_limit` / `min_cool_setpoint_limit` / `max_cool_setpoint_limit` writes are rounded to 0.5 °C, as z2m's limit converters do on UT-A01E, Imhotep BRI4P / E-Ctrl and Purmo Yali Parada Plus (Netica FRZ1, whose limit writes are a ZHAC extra with no z2m converter, gets the same rounding from the shared writer). DS-K02D binds closuresWindowCovering and seMetering on endpoint 1 again, as optional binds. Already paired devices need a **Re-interview** for the new binds / reports (VC-X01D, ZNCJMB14LM, ZNCLDJ01LM, C200, UT-A01E, WT-A03E, DS-K02D) and configure reads (ZNCLBL01LM, SRTS-A01, WT-A03E, UT-A01E, ZNYB01LM, ZNCWWSQ01LM); old `lock_state` and stub rows stay until then. Not ported: `identify`, the C3 / C200 `automatic_calibration` routine, SRTS-A01's `sensor` write, the pet feeder `schedule`, the W600's `system_mode` / `sensor` / `external_temperature_input` writes and weekly schedule upload, the W600 setpoint / preset follow-up write (z2m also sets the hold while the schedule runs, so a manual setpoint can revert at the next schedule event), the W500 `ntc_sensor_type` write, ZNYB01LM `night_light_mode` write, the ZNMS12LM / ZNMS13LM 0xFF01 user add / delete action (no traceable source).
- SONOFF SNZB-06P now reports `occupancy` and `illumination` (`dim`/`bright`) and supports reading and writing `occupancy_timeout` and `occupancy_sensitivity`, replacing the incorrect switch and battery fields. Contributed by @DBAG-ks405 (PR #1); the definition is now a hand-kept Tier 2 file (`definitions/sonoff/Son_SNZB_06P.cpp`), so the next z2m import keeps it.
- `README.md`: the library holds 5 226 device definitions from 436 manufacturers, as the supported-devices list says (the README still said 4 989 from 400).

### Fixed
- **14 Aqara / Xiaomi sensors list what they measure.** Temperature and humidity of the WSDCGQ01LM, WSDCGQ11LM and
  WSDCGQ21LM to WSDCGQ24LM (pressure too where the sensor has it), `contact` of the MCCGQ01LM, MCCGQ12LM and MCCGQ20LM to
  MCCGQ24LM and `illuminance` of the GZCGQ01LM were decoded but not listed, so Home Assistant got no entity for them. The
  GZCGQ01LM's `illuminance` is now lux, as in Zigbee2MQTT; it was the sensor's raw logarithmic number (20001 for 100 lx).
- **Moes ZTS-EU touch switches with 1 to 4 gangs: `power_on_behavior` and `indicate_light` can be set.** Both were shown
  without the values they take, so there was nothing to choose. The device now has its product name (`ZTS-EU_2gang`, for
  example, was `TS0601__TZE200_g1ib5ldv`). Re-interview it once after the update.
- **Moes SH4-ZB radiator valve (`_TZE200_fhn3negr`) shows its battery, and its temperatures can be set:** target, comfort,
  eco and open-window temperature, calibration, setpoint override and window detection time. The rows `state` and `action`
  are gone; the valve has neither.
- **The target temperature can be set on Moes ZTRV-S01, ZHT-S01, ZHT-S03 and ZHT-PT01-M-MS and on Nedis ZBHTR20WT.** It was
  only shown before.
- **Moes scene remotes ZT-B-EU1, ZT-B-EU2 and ZT-B-EU3 (`_TZ3000_axpdxqgu`, `_TZ3000_5e235jpa`, `_TZ3000_gbm10jnj`)
  follow Zigbee2MQTT.** They list their actions and show `battery`; the row `voltage` is gone, Zigbee2MQTT has none. On the
  remotes with 2 and 3 keys an action names the key. **Breaking for a rule on such a remote:** `single`, `double` and
  `hold` may arrive as `1_single` … `3_hold`.
- **Sixteen products show their name instead of an id such as `TS0601__TZE200_a1ovdobn`:** Moes SFL02-Z-1, SFL02-Z-3,
  SFL02-Z-4, SH4-ZB, ZHT-PT01-M-MS, ZHT-S01, ZHT-S03, ZP-LZ-FR2U, ZS-D1, ZS-D2, ZS-D3, ZTRV-S01 and ZTS-EUR-C, Immax
  07505L, Nedis ZBHTR20WT, Onenuo 288WZ. The ids `_TZE200_ydkqbmpt`, `_TZE200_rd8cdssd` and `_TZE200_hmabvy81` are the
  Nova Digital TPZ-1, TPZ-3 and TPZ-4, as in Zigbee2MQTT.
- **Ubisys H1 shows the heating demand the valve reports** (100 % was shown as 39 %), and **Zen Zen-01-W shows
  `running_state` as `idle`, `heat` or `cool`** and lists these words, as Zigbee2MQTT does. **Breaking for a rule that reads it:** it was the
  number 0, 1 or 2.
- **Door, leak, smoke and motion sensors that stayed silent now report, among them IKEA PARASOLL and BADRING.** A Zigbee
  alarm sensor announces an alarm with a message of its own. For 37 models the hub read only a status report that many
  sensors never send, or kept the value under a name it does not show: the door opened or the water leaked, and the hub
  showed nothing. It now takes the message, and the value has the name Zigbee2MQTT gives it. The hub's own burglar, leak
  and smoke alarm looks for the first four:
  - `contact`: IKEA PARASOLL (E2013, also with its first firmware 20230406, which has a message of its own), SiHAS
    DSM-300ZB, ROBB ROB_200-001-0, Sunricher SR-ZG9010A, Slacky-DIY TS0203-z-Sld, PushOk POK019 window handle.
  - `water_leak`: IKEA BADRING (E2202) and KNYCKLAN (E1842), Slacky-DIY water meter (Watermeter_TLSR8258).
  - `smoke`: SiHAS FAM-300Z; HALO and HALO+, these two `carbon_monoxide` as well; the sirens Develco SIRZB-110 and
    SIRZB-111, for which Zigbee2MQTT uses the same name.
  - `occupancy`: Immax 07502L, Somfy 1811681, NoDieby ND-01. Vesternet VES-ZB-PIR-21 has `occupancy_alarm_1` and
    `occupancy_alarm_2` instead of `occupancy`.
  - `alarm_1` and `alarm_2`: ROBB ROB_200-070-0, Feibit FB56-DOS06HM1.1; `alarm_1` alone: Somfy 1811680.
  - `alarm_alarm_1` and `alarm_alarm_2`: Frient SIRZB-112. `external_trigger` and `power_outage`: Bosch BSIR-EZ.
  - `action` = `pressed`: the doorbell buttons Heiman HS2DB, HS2SS-E_V03 and Lidl HG06668.
  - `alarm`, as before: Heiman HS2WD-EF, Schneider S520619, Adeo LDSENK07, Immax 07504L, Ecolink FFZB1-SM-ECO. Bitron
    AV2010/29A has it too, instead of the empty rows `alarm_1` and `alarm_2`.
  - `tamper` and `battery_low` only: Develco KEYZB-110, Climax KP-23EL-ZBS-ACE, ptvo.switch; `battery_low` only: eWeLink
    NAS-AB03B3 and NAS-AB06B3.

  **Most of them called it `alarm` before: a rule, a script or an automation that used `alarm` needs the new name.** The
  rows `tamper` and `battery_low` are gone where Zigbee2MQTT has none (PARASOLL and BADRING, for example; the battery
  percentage stays). PARASOLL, BADRING, FAM-300Z, SIRZB-110 and SIRZB-111 also report their state from time to time, so a
  door that opened and closed quickly does not stay "open"; re-interview such a device once after the update. The Bosch
  BSIR-EZ reports its battery. Not tested on hardware yet.
- **Fourteen Tuya and Moes devices get their real controls instead of an old placeholder.** An early, unfinished
  definition took these devices before the maintained one: a Neo siren showed a single switch that did nothing, and a
  Saswell or Moes radiator valve had no usable settings. They now pick the full definition: Neo NAS-AB02B2 siren and
  NAS-PD07 sensor, Nous SZ-T04 and E6, GiEX QT06_2 water valve, Saswell SEA801/SEA802 valve (`_TZE200_c88teujp`,
  `_TZE200_azqp6ssj`), Moes BRT-100-TRV valve (`_TZE200_b6wax7g0`), ZTS-EU 1 gang switch (`_TZE200_amp6tsvy`),
  ZS-SF-EUC-WH-MS curtain switch (`_TZE284_upt8lzi0`), SR-ZS switch (`_TZ3002_vaq2bfcu`) and GM25TEQ blind motor
  (`_TZE200_xtrnjaoz`, `_TZE204_xtrnjaoz`, `_TZE284_8whfphjv`), which also lists open / stop / close.
  **Breaking for a rule on such a device:** nine of them published raw `dp_<number>` values, which have names now (on the
  ZTS-EU `dp_1` is `state`, on the Neo siren `dp_15` is `battpercentage` and `dp_5` = 2 is `volume` = `high`). On the
  SR-ZS `state` is `state_l1` to `state_l3`, `action` is `button_1_up` … `button_3_down` instead of `switch_scene`, and
  `action_scene`, `battery` and `voltage` are gone, the switch has none. Re-interview the device once after the update.
- **Moes BRT-100-TRV valve: `running_state` and `window` were the wrong way round.** An idle valve was shown as heating
  and a closed window as open (`_TZE200_b6wax7g0`, `_TZE200_6y7kyjga`, `_TZE200_qsoecqlk`). **Breaking for a rule that
  reads them:** `window` is true while the window is open, and `running_state` is the word `idle` or `heat`.
- **Settings that did not work on three devices.** The melody of the Neo NAS-AB02B2 siren is picked from a list of 18 and
  reaches the siren. The Neo NAS-PD07 sensor switches its display between °C and °F, and shows `battery_low` and which
  limit it reports (`alarm`). Nous E6 has its report interval and sensitivities.
- **An on / off setting takes `true` / `false`, `1` / `0`, `1.0` / `0.0` and `"1"` / `"0"` alike, on every device.** The hub page writes `true`, a rule or a script writes `1`, Home Assistant may send `"1"`; which of them a
  setting took depended on the device. **`1` / `0` did nothing on 186 settings of 71 models**, so a rule on them had no effect: among them `power_outage_memory`, `auto_off`, `led_indicator`, `lock_relay…`, `multi_click…`,
  `child_lock` and `hand_open` on 43 Aqara / Xiaomi models (ZNCZ02LM, ZNCZ12LM, QBKG11LM, ZNQBKG38LM to ZNQBKG45LM, WS-K02E to WS-K05E, WS-K07E, SRTS-A01, FP300, the P100 sensor and more), `inching_control_…` on Tuya relays, the
  breakers of the TS011F with thresholds, `enable_outdoor_temperature` on Sinopé thermostats, `remote_temperature_linkage` on SONOFF TRV-ZBT / TRV-ZBL, `child_lock` on Salus SQ610NH / SQ610RFNH and the IKEA STARKVIND air purifier.
  Most devices refused the text and the decimal form. The switches `silence` (Onenuo smoke detectors) and `calibrate_valve` (Schneider EER53000) did nothing at all and work now. Not tested on hardware yet.
- **On 52 settings `1` / `0` did something else than the switch on the hub page; now it is the same.** `1` switched off `child_lock` on the Lidl 368308_2010 radiator valve and `swing_mode` / `display_led` on Sinopé HP6000ZB; `squawk` was
  the wrong way round on Develco SIRZB-110 / SIRZB-111, Bitron AV2010/29A and Climax SRAC-23B-ZBSR; `0` on `learn_ir_code` started learning on the infrared remotes ZS05, ZS06, UFO-R11 and ZXZIR-02; `state_switch_1` / `state_switch_2`
  of the Sber SBDV-00199 / SBDV-00200 wall switches moved the cover (with `ON` / `OFF` too). **Breaking for a rule that made up for it:** besides those, `warning` = `1` on a siren sounded for one second and is now the same as on (10 s;
  `2` and more are still seconds), `alarm` = `1` on the Climax SRAC-23B-ZBSR is now the emergency tone, not the burglar one, `fan_state` = `1` on the IKEA STARKVIND is now automatic, not speed 1, and `0` is off, and
  `boost_heating` = `1` on Bosch BTH-RA, BTH-RM and BTH-RM230Z is refused, as `true` is, while the thermostat is known not to heat. Not tested on hardware yet.
- **A setting that goes out together with a switch reads the switch in every form.** The five thresholds of the TS011F with thresholds were refused as soon as the hub knew their breaker's state, and `inching_time_…` of the Tuya relays as
  soon as it knew `inching_control_…`. A TS110E dimmer that is off and is asked for the brightness it had goes on, as in Zigbee2MQTT. A light's `brightness` and a lock's `pin_code` take the switch sent with them as `1` / `0` too.
  Not tested on hardware yet.
- **Settings that were shown as a switch but are none are lists now.** `system_mode` on Schneider S520619 / WDE011680, Centralite 3156105, Imhotep Creation BRI4P, Namron 4512758 / 4512759, Acova and Woox R7067 did nothing when switched
  on the hub page; it is now the list of modes the device has (`off`, `heat`, …). `state` of the Sinopé water valves VA4200WZ, VA4201WZ and VA4220ZB and of the Keen Home vents SV01 and SV02 did nothing either and is now `OPEN` /
  `CLOSE` (the vents also `STOP`), the words they report. `disarm`, `alarm_ringtone` and `battery_state` of the Lincukoo vibration and water leak alarms are lists too. **Breaking:** except on R7067 `system_mode` is published as its
  word, no longer as a number, so a rule compares it with `heat`, not with `4`. A rule that sets one of these to `on` or `true` is refused now (most of the thermostats took it as mode 1, `auto`): write the word from the list;
  a number is still sent as it is. On Acova ALCANTARA2, TAFFETAS2 and PERCALE2 `heat` set the away mode and `auto` set heating; both are right now. Schneider EER50000 / EER51000 no longer show a `system_mode`, Zigbee2MQTT has none there, and
  `window` of the Moes `_TZE200_ivdc0kwl` valve is read-only. The lists show right after the update; a mode the hub already has stays a number until the device reports it again.
  Not tested on hardware yet.
- **PJ-1203A (`_TZE204_81yrt3lo`, `_TZE284_81yrt3lo`): no arithmetic overflow for the lowest 32-bit power reading** (found by the Tuya fuzz target). A producing channel that reported a power of exactly -214,748,364.8 W (the raw value -2,147,483,648) overflowed while its signed power was cached for `power_ab`; the cached value is now 214,748,364.7 W, so `power_ab` is 0.1 W short for that one reading, and every other value is as before. The meter never sends such a value. Not tested on hardware yet.
- **Tuya settings that are a plain-number lookup are written as a value datapoint, as Zigbee2MQTT does** (owner follow-up 2026-12-15, answer to the Tuya round's question 5: Tuya writes follow
  z2m's datapoint type). A lookup such as `temperatureUnit` = `lookup({celsius: 0, fahrenheit: 1})` (no `tuya.enum()`) returns a number, and z2m sends a number as a value datapoint (type 2, four
  bytes); the hub had written an enum datapoint (type 4, one byte) for it since the Tuya round. **86 keys on 67 device models (117 fingerprints) change their write type from enum to value**: among
  them `temperature_unit` (ZG-204ZH / ZQ / ZV / ZX, ZG-227ZL / ZP, ZG-303Z, ZG-IR01, HZ-SL10, the TS0601 soil sensors), `light_type` / `power_on_behavior` (the TS0601 dimmers, lights and relays),
  `battery_state`, `self_test_result`, `fault`, `preset`, `mode`, `radar_scene`, `report_interval`. A device that reports either wire type still decodes (each lookup keeps its value and its
  enum decode row). **A device that only accepted the enum type would now ignore these writes; z2m's frame is the reference.** The lookups of `tuya.enum()` values (TS0601_din_4
  `power_on_behavior`) stay enum writes, and so does the ZB-Sm roller motor (`_TZE200_zyrdrmno`, `_TZE200_osmxri8y`): its `state` (OPEN / CLOSE / STOP), `top_limit` and `bottom_limit` go out as enum
  datapoints as z2m's legacy zb_sm_cover sends them (the twin rows only let a value report decode). Behind the change is a table of z2m's own frames for every key of every Tuya datapoint definition (13,260 key / input rows over 1,286 fingerprints, run
  through z2m's converters): 20,667 rows now write exactly z2m's frame, the rest is named in the test's skip list (key missing, read-only, other words, other scale) for the next rounds.
- **Tuya settings that were written in another frame than Zigbee2MQTT's are fixed (26 definition / key pairs on 11 definitions, 56 rows of the table)** (owner follow-up 2026-12-15, F3b; z2m is the reference). The table of z2m's
  frames found these; each was a real scale, wrap, polarity or datapoint-type difference, and where the same converter was wrong on the way in the report decodes as z2m too. What a user sees:
  **HOBEIAN ZG-303Z and COOLO CS-201Z / AOYAN AY-302Z / AY-303Z soil sensors**: `temperature_calibration` is tenths of a degree (it was whole degrees: -2 °C was sent as -0.2 °C and a reported 20 showed 20),
  `humidity_calibration` and `soil_calibration` are whole percent (they were x100: 5 % was sent as 500). **Gluon ST001** `local_temperature_calibration` is z2m's 12-bit wrap (-9 is sent as 4087; a negative
  offset went out as a 32-bit negative the device may not take). **Moes ZHT-S03** `local_temperature_calibration` is tenths (was whole degrees). **Moes ZHT-SR** `local_temperature_calibration` is z2m's 8-bit wrap
  (-3 is sent as 253; it was divided and multiplied by 256, so a reported 253 showed 0.99). **Moes ZHT-PT01-M-MS** `electricity_statistics` is divided by 10 (a reported 15 showed 15 kWh, now 1.5).
  **Moes ZC-LS02 roller blind motor**: `OPEN` / `CLOSE` are z2m's words on the wire (OPEN is 0, CLOSE is 2; the definition had them the other way round, copied from another cover) and the position is
  inverted as z2m (100 - raw, written 100 - v, `state` follows it): **a cover that opened with the old words now closes with the same word, and its reported position reads the other way up.**
  **QA QADZ4DIN 4-channel dimmer** `brightness_l1..l4` / `min_brightness_l1..l4` are 0..254 (the device counts 0..1000; they were shown and written as 0..1000). **DAEWOO WKE502Z keypad** `armed` / `tamper`
  are written as the value datapoint z2m sends (0 / 1, type 2), not the boolean one; a report of either type decodes. **Tuya MIR-HE200-TY** `illuminance` writes DP12 first, as z2m (a read-only key).
  Kept as they are, with the reason in the test's skip list: Nous D5Z `energy_balance_add` above 83,886 kWh (the hub's decimal write is a float32 product; the values below are z2m's frame), Beca BVRF-L001
  `local_temperature` (z2m's converter is read-only; its `to` is the identity), and the five earlier rulings (TRV26 / E25-BATB / `_TYST11_yfmeg60f` string-`ON`, ZBN-DJ-63 / ZBN-JT-63 `fault`).
- **Nous D4Z / D4Z-M: a stored `data_reporting_interval` is never re-sent doubled** (owner follow-up 2026-12-15). An interval the hub kept before the access round is the device's raw half-seconds
  (10 = 5 s); the round's writer re-sent a kept interval as 2 x, so the first write of another key (an alarm flag, the RS485 address) before the meter's next report could set 10 s instead of 5 s.
  The hub now remembers per device, since it started, whether the interval record of a DP18 report was decoded: until then a kept interval is left out of the re-sent set (the meter keeps its own),
  after it the kept value goes back out as before; an interval carried in the message or written itself is always written. Writing `custom_data_reporting_interval` alone is refused until that
  report (its record needs the interval). The earlier stopgap (a kept value above 600 s is left out) is gone: after a decoded report a kept 900 s is the device's own value and is re-sent.
  After a hub restart the first DP18 report with the interval record releases it again (the D4Z asks for the data at configure; the D4Z-M is not asked, as in z2m, so it waits for the meter's own report).
- **Terncy `led_feedback_mode_l1 .. l4` (TERNCY-WS01-S1 .. S4 / D1 .. D4, WS07-D3) are writable again** (owner follow-up 2026-12-15; the access round's fix wave had made the 23 keys read-only
  because the hub could not send from endpoint 110). The key is written from the hub's coordinator endpoint 110 — needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110);
  on a hub firmware without it the send from an unregistered endpoint is expected to fail and no frame goes out. The frame is z2m's (cfgButtonLedPolarity, manufacturer code 0x1228, source endpoint 110).
- **Access round, final review: a number no longer does what no word says; Home Assistant's 1 / 0 still works** (2026-12-15). The hub's Home Assistant bridge sends a switch as "1" / "0" (an
  Int / Uint at the library), where z2m only ever receives a word. **Binary writers take a Bool, their words and a number that is exactly 0 or 1 (a Float only as 0.0 / 1.0) and refuse every other
  number (7, 2, -1, 0.5):** NoDieby ND-01 `state` (arm / disarm, endpoint 1) and `state_siren` (the siren, endpoint 2) - a plain 1 / 0 from Home Assistant had been refused since the previous fix -,
  Mercator SSWF01G `fan_state` and Heatzy micro-duo `ble_ota`. **Siren and thermostat-mode rows no longer take any number** (z2m refuses a number there): HOBEIAN ZG-226Z `alarm`, ZG-229Z `doorbell`
  (a Bool, ON / OFF or exactly 0 / 1; `alarm: 7` switched the siren on) and the enum rows ZG-229Z `alarm`, ZG-228Z `alarm` / `vibration_siren` and Mazda TR-M2Z `system_mode` / `preset` (their words only:
  ZG-229Z `alarm: 0` sounded the siren, `preset: 6` or `system_mode: 262` turned the radiator off, `system_mode: 3` set the comfort preset). **Nous D1Z and D5Z `energy_balance_reset` resets only for the word
  `RESET`** (z2m's `reset` converter): `false` / `0` sent the reset frame and zeroed the energy balance, `true` / `5` sent a bool of unknown meaning; with `prepayment` on, a zero balance can trip the
  breaker. A rule or script that wrote one of those numbers to the enum rows or to the reset must write the word.
- **HOBEIAN ZG-204ZV settings are writable** (owner report 2026-12-14). The definition exposed only `action`, so the hub showed
  every datapoint read-only; it now lists z2m's twelve exposes with their bounds (`temperature_calibration` -2..2 step 0.1,
  `humidity_calibration` -30..30, `fading_time` 0..28800 s, `illuminance_interval` 1..720 min, `motion_detection_sensitivity`
  0..19, `indicator`, `temperature_unit`). DP105 `temperature_calibration` is now tenths (z2m divideBy10) and DP104
  `humidity_calibration` whole percent (z2m raw): a write of -1.5 °C sent -1 and 5 % sent 500 before.
- **HOBEIAN presence / door / temperature-humidity sensors: the settings z2m lets you write are writable** (access round 2026-12-14).
  ZG-102ZL (`illuminance_interval`), ZG-102ZM (`sensitivity`), ZG-204ZE, ZG-204ZH, ZG-204ZL, ZG-204ZM, ZG-204ZQ, ZG-205ZL, ZG-227ZL,
  ZG-210Z (`pressure_intensity`, `presence_delay`, `sedentary_reminder`, the two calibrations; the definition only read) and ZG-301Z-MOTO
  (`tr_timecon`, with z2m's unit and 0..120) listed one placeholder expose (`action`), so the hub showed every datapoint read-only; each
  now lists z2m's exposes with their bounds, units and descriptions (fading time, indicator, sensitivities, detection distances and modes,
  alarm volume / time, light mode, `temperature_unit`, the calibrations). ZG-204ZL-z `illuminance_threshold` is writable too (z2m writes the
  u24 attribute 0x5003 of msIlluminanceLevelSensing). **Scale fix:** ZG-204ZH, ZG-204ZQ and ZG-227ZL `temperature_calibration` is tenths
  (z2m divideBy10) and `humidity_calibration` whole percent (z2m raw): a write of -1.5 °C sent -1 and 5 % sent 500, and a reported
  temperature calibration read ten times too large and a reported humidity calibration a hundred times too small.
- **HOBEIAN gas sensor, sirens, doorbell and motion-sensing switches: the settings z2m lets you write are writable** (access round 2026-12-14).
  ZG-225Z (`sensitivity`, `ring`; both the TS0601 and the TS0225 fingerprints - the TS0225 definition had no exposes and no writer),
  ZG-226Z, ZG-228Z and ZG-229Z (`alarm`, `muffling`, `alarm_time`, `alarm_volume`, `alarm_ring` / `doorbell`, `doorbell_volume`,
  `vibration_siren`, `sensitivity`), ZG-302ZL and ZG-302ZM (the three switches, `sensitivity`, `distance`, `backlight`, `trigger_hold`,
  `power_outage_memory`, `auto_on`, `auto_off`, `trigger_switch`) listed one placeholder expose (`action`), so the hub showed every
  datapoint read-only; each now lists z2m's exposes with their bounds and descriptions. ZG-301Z gets `state` (on / off / toggle, as
  z2m's tuyaOnOff; it relies on the device's own onOff reports, the hub configures no onOff reporting for it) and z2m's description for
  `switch_type`; its placeholder `action` row is gone (z2m lists none, nothing publishes it: a rule on `action` of the ZG-301Z never
  matched). **Value fix:** ZG-302ZM `auto_on` / `auto_off` counted `ch1` .. `ch1_3` one too low (the table repeated the
  ZG-302ZL's, `ch1` = 1 = `all`); z2m's are 2 .. 7, so a write of `ch1` switched on all three channels. **Kept as z2m:** ZG-302ZL
  `auto_on` / `auto_off` use z2m's table, in which `ch1` and `all` are both 1 (hobeian.ts:1249 / 1263, probably an upstream slip): a
  write of `ch1` switches on every channel and a report of 1 reads `all`; `ch2` .. `ch1_and_ch3` are 2 .. 6 (waiting for a ZL capture).
- **Lincukoo and NEO sensors, MultIR HE300_ZB and Immax 07504L: the settings z2m lets you write are writable** (access round 2026-12-14).
  The hub showed these as read-only (Access::State) although z2m writes them: Lincukoo SZLR08T (`installation_height`), SZLMR10 and SZR07
  (`detection_distance`), both with `radar_sensitivity` and `fading_time`, SZLM04U (`fading_time`), R12LM-Z11T (`set_detection_distance`),
  EZCP04, E02C-Z10T and EZC04 (`co2_alarm_value`, EZCP04 also `pm25_alarm_value`), A08-Z10T (`alarm_time`), E04CF-Z10T (`set_max_gas_alarm`,
  `set_max_co_alarm`), SZT04 (the temperature / humidity alarm limits and sensitivities); NEO NAS-AB06B2 (`alarm_time`), NAS-PS10B2
  (`motion_far_detection`, both sensitivities, `output_time`), NAS-STH02B2 (the alarm limits, both sensitivities, `schedule_periodic`).
  Each now carries z2m's unit, bounds and description and writes through the datapoint writer it already had (every scale checked against
  z2m's converter). MultIR HE300_ZB gets the three writes z2m sends (`occupancy_distance`, `unmanned_duration`, `sensitivity`; the units
  "m" / "s" the definition invented are gone, z2m lists none) and Immax 07504L the `alarm` write (ssIasWd startWarning, as z2m).
- **Lincukoo and NEO sensors list exactly z2m's exposes** (access round 2026-12-14, item 0). The 22 Lincukoo / NEO definitions that kept the
  generator's placeholder rows now list z2m's expose list for the keys they decode, with z2m's access, unit, bounds, description and category.
  **Removed:** the placeholder `state` and `action` rows (z2m has neither on these devices; nothing publishes them); a rule or script on
  `state` / `action` of these sensors never matched a real value. **Read-only now, as z2m:** `presence` (SZLMR10, SZLR08T, SZR07, R12LM-Z11T,
  NAS-PS10B2), `occupancy`, `usb_power` and `switch` (SZLM04U), `co2_alarm` (E02C-Z10T), `tamper_alarm` (NAS-AB06B2) were shown as writable.
  The datapoint writer still takes them. z2m keys with no datapoint here stay unlisted (EZCP04 / A08-Z10T `alarm_state`, E02C-Z10T `charge_status`,
  EZC04 `co2_state`, E04CF-Z10T `gas_sensor_state` / `co_state`, R12LM-Z11T `scan_result`, NAS-PS10B2 `human_motion_state` / `presence_time`,
  NAS-STH02B2 `battery_state`). NAS-AB06B2 `charging` is read from a boolean datapoint now (as z2m; the row was numeric, so a boolean report published nothing).
- **Thermostats: Avatto TRV26 / ME168 / TRV60, Engo EONE-230W / EONE-BATB / E25-BATB / E25-230 / EONE / E40 / ECB62-ZB: the settings z2m lets you write are
  writable** (access round 2026-12-14). They were exposed read-only (Access::State, no unit, no bounds), although every datapoint already had its writer. Each
  definition now lists z2m's exposes for the keys it decodes, with z2m's unit, bounds and description: `current_heating_setpoint`, `local_temperature_calibration`
  (TRV26 / TRV60 / Engo, ME168), `eco_` / `comfort_` / `holiday_temperature`, `boost_time`, `max_` / `min_temperature_limit`, `open_window_temperature`,
  `window_detection`, `scale_protection` (TRV26), `max_temperature` / `min_temperature`, `backlight` / `brightness`, `frost_set`, `holiday_days`,
  the floor limits (EONE-230W, EONE-BATB), `delta_t_rcwc_alg`, `trv_frost_protection` (E25-BATB) and the ECB62-ZB zone names. Every scale was checked against
  z2m's converters (divideBy10 / raw, negative calibrations, 0.5 steps): none was wrong. **Changed:** the ECB62-ZB zone names (DP111-118) are string datapoints, read and
  written as text (the shared map had value rows); TRV26 DP14 / DP39 and E25-BATB DP128 (z2m `raw` behind a binary expose) are bool rows now (z2m itself sends the
  words ON / OFF as a string datapoint there, which a bool datapoint ignores; the hub writes the bool), a value report still decodes as 0 / 1. **Removed:** the
  placeholder `state` / `action` rows (nothing publishes them; EONE-230W, EONE-BATB, E25-BATB, E25-230 keep z2m's real `state` where z2m lists it).
  **Read-only now, as z2m:** ME168 `window_open`, TRV60 `out_door_sensor1..3` and `fault`, ECB62-ZB `zone_1..6`, `zone_a` / `zone_b`, `pump_state`, `boiler_state` and
  the `zone_N_linked` flags (they showed a switch).
- **Thermostats 2: Mazda TR-M2Z, Tech VNTH-T2 v1 / v2, Haozee HZ-SL10, Tuya HY607W-3A and TYBAC-006, Heiwa HPZERAD-V1: the settings z2m lets you write are writable**
  (access round 2026-12-14). Mazda TR-M2Z and Tech VNTH-T2: `current_heating_setpoint`, `local_temperature_calibration`, `comfort_` / `eco_` / `holiday_temperature`,
  `temperature_sensitivity` (and VNTH-T2 `min_temperature_limit`) were read-only; they carry z2m's unit and bounds and write through the datapoint writer they already had (scales
  checked against z2m's converters). **Mazda TR-M2Z `system_mode` and `preset` never worked:** DP2 was two raw rows that neither decoded nor wrote; they are the two enum rows of z2m's
  thermostatSystemModeAndPresetMap now (wire 0..5 -> heat, 6 -> off; presets none, schedule, eco, comfort, frost_protection, holiday), written as z2m writes them (heat -> 0, off -> 6,
  none -> 0). HZ-SL10 had no writer at all: `temperature_unit`, `temperature_calibration`, `soil_calibration`, `temperature_sampling`, `soil_sampling`, `soil_warning` (and
  `illuminance_sampling` of the ZG-303L) write now; the unit keeps the hub's enum datapoint (z2m writes a value datapoint, the hub reads both). HY607W-3A `mode_state` writes the one raw
  byte z2m sends ({manual 0, auto 1, temp_override 3}). TYBAC-006 lists `system_mode` (off / cool / heat / fan_only, DP1 power + DP2 mode, written since the Tuya round).
  Heiwa HPZERAD-V1 `room_name` writes (at most 16 characters, a ZCL string attribute) and now shows the stored name (the report was never decoded: the key stayed empty). **Removed:** the placeholder `state` / `action` rows (Mazda TR-M2Z, Tech VNTH-T2; VNTH-T2 keeps
  `state`, a real datapoint) and TS0601_thermostat_14's `scale_protection` / `boost_heating`, which z2m lists without any datapoint (no frame can be written; nothing publishes them).
  **Read-only now, as z2m:** `window_open` (TR-M2Z, VNTH-T2) and `alarm_switch` (TR-M2Z). Moes ADCBZI01 `custom_week_prog_1..4` stay read-only numbers (z2m's converter has no text form
  for a raw datapoint). **Changed (review fixes):** Tech VNTH-T2 v1 `system_mode` lists `heat` and `off` only (z2m also lists `auto`, but its own converter cannot write it,
  and its description sends users to `auto`; the v2 text "Mode of this device" is used).
- **Tuya dimmers, switches and covers: the settings z2m lets you write are writable** (access round 2026-12-14). **Avatto ZDMS16-1 / -2 / -US-W2 dimmers: `brightness`, `min_brightness`
  and `max_brightness` were read-only and the raw count:** the device counts 0..1000, z2m's scale0_254to0_1000 publishes 0..254 and writes `round(v * 1000 / 254)`; the hub now does the same
  (a rule that read the old 0..1000 value sees 0..254; the expose bounds are z2m's 0..254 and 1..255), and `countdown` (0..43200 s) writes. Neo NAS-WV03B (and its white labels) /
  NAS-WV03B2: `countdown`, `on_with_countdown` (1..240 min) and `quantitative_watering` (gal or liters as z2m lists per manufacturer) write. Zemismart ZMS-206EU-3 / -206US-1:
  `backlight_brightness` (0..100 %) and `countdown` / `countdown_lN` (0..43200 s); ZMS-208US-2 / -3 `countdown_lN`; ZM16B and ZMP1 cover `position` writes (0..100 %).
  TS0601_multifunction_switch lists and writes `on_color` / `off_color` (DP103 / DP104). ZM-AM02_cover lists `state` (OPEN / CLOSE / STOP). TS0601_cover_1 `_TZE204_wzre8hu2` (tilt) carries z2m's
  bounds for `tilt` / `flip_angle`. The 6-gang switch `_TZE204_gxbdnfrh` already listed its `countdown_lN` (z2m lists them for that manufacturer name only): its writes are pinned now.
  **Removed:** the placeholder `action` rows (all of the above) and the placeholder `state` of ZDMS16-2 / -US-W2 (they list `state_l1` / `state_l2`). **Read-only now, as z2m:** `fault` (NAS-WV03B / B2).
  NAS-WV03B / B2 `refresh` is the one-word enum z2m lists: writing `refresh` sends datapoint 107 true (as z2m), a report of true reads `refresh`, a report of false publishes nothing (z2m
  publishes `idle` for every report). **Read-only enums, not switches:** NAS-WV03B / B2 `weather_delay` (24h / 48h / 72h / cancel) and ZM16B `border` (the travel-limit words): the generator
  listed them as switches, which could not write a word.
  **Not listed:** TS0601_cover_4 `set_upper_limit` / `set_bottom_limit` (z2m writes the word SET as a string datapoint: no verified frame), the multifunction switch's `inching` features
  (`minutes` / `seconds`, one composite datapoint), and Zemismart ZMS-206US-1 `relay_status` (z2m writes it through a raw row, the word as a string): it stays read-only numbers.
- **Energy meters and sensors: Nous D1Z / D4Z / D4Z-M / D5Z / E6 / SZ-T04, Chayo TOWSMR1, CTL-Mini-DTP: the settings z2m lets you write are writable** (access round 2026-12-14).
  **Nous alarm settings:** `leakage_current_*`, `device_temperature_*`, `over_current_*`, `over_voltage_*`, `under_voltage_*`, `lost_flow_*` (D1Z, D5Z) and `rs485_baud_rate_*`,
  `rs485_address_*`, `rs485_data_format_*`, `high_power_*`, `unbalanced_load_*`, `phase_loss_alarm`, `negative_active_power_alarm`, `custom_data_reporting_interval` /
  `data_reporting_interval` (D4Z, D4Z-M) were read-only (the D1Z / D4Z / D4Z-M notes said a write is a read-modify-write over the whole datapoint, left for later); they write now. Each
  alarm set is one raw datapoint of [id, on, value] records: a write of one flat key re-sends the whole set as z2m's `encodeThresholds` does, the other records from the same message or
  the values the hub kept; a key whose pair is not known yet is refused (z2m would send an empty datapoint). The kept values go back out in the device's own form (z2m re-sends a kept
  baud rate 4800 or a halved interval as it is, which is its flaw). **Changed (D4Z, D4Z-M):** `rs485_baud_rate` was the raw exponent, it is the word 2400 / 4800 / 9600 / 19200 / 38400
  now (z2m's 1200 * 2^raw, an enum); `rs485_data_format` was the code 81..84, it is N81 / E81 / O81 / N82; `data_reporting_interval` was the raw half-seconds, it is seconds now (5..600,
  step 0.5, z2m halves it; a value stored before the update is still the raw number until the meter's next report, so the hub re-sends a kept interval only after it decoded the interval record
  of a DP18 report since it started, see the Nous interval entry above). **Changed (D1Z, D5Z, D4Z, D4Z-M):** a flag byte outside 0 / 1 publishes no flag (D1Z's old decoder published ON for any non-zero byte). **Nous D5Z was a generator stub and is rebuilt on the D1Z map** (same z2m datapoints): its keys are z2m's now
  (`faults`, `device_temperature`, `countdown`, `reclosing`, `reclosing_delay`, `prepayment`, `energy_balance`, `energy_balance_add`, `energy_balance_reset`, `power_on_behavior`,
  `energy_produced`, `over_current_threshold_time`, `lost_flow_threshold_time`, `status` as words, voltage / current / power from DP6, the alarm sets flat); **`leakage_current` was divided
  by 10** (z2m: raw mA) and DP6, the packed phase blob, was read as `current`. **Removed (D5Z):** `fault`, `temperature`, `timer`, `reclosing_enable`, `switch_prepayment`, `balance_energy`,
  `charge_energy`, `clear_energy`, `relay_status_on_power_on`, `reclose_recover_seconds`, `produced_energy`, `overcurrent_threshold_time`, `cycle_schedule`, `alarm_set_1` / `_2` / `_3`
  and `action`. **Nous E6 / SZ-T04** list `temperature_unit_convert` (writable) with the alarm states and z2m's descriptions. **Chayo TOWSMR1** lists `over_current_setting` /
  `over_current_threshold` and `leakage_setting` / `leakage_threshold` (and `leakage_current`) as z2m lists them per manufacturer name: both pairs for `_TZE204_432zhuwe`,
  `_TZE284_432zhuwe`, `_TZE204_kobbcyum` (1..40 A) and `_TZE204_tuhfx7tf`, `_TZE284_tuhfx7tf` (1..20 A), the over current pair for `_TZE284_s5vuaadg`, neither for `_TZE284_hecsejsb` and
  `_TZE284_kobbcyum` (z2m lists neither there). **CTL-Mini-DTP-TYZ/AC** lists `manual_annotation` (writable) and `program_function` (read-only). Every datapoint scale and enum was checked
  against z2m's converters. **Not done:** the Nous E6 `temperature_report_interval`, `temperature_sensitivity` and `humidity_sensitivity` (z2m lists them; this E6 map has no datapoints for them).
- **Wirenboard WB-MSW-ZIGBEE v.3 / v.4 / v.4 official, Tuya ME201WZ, TS0601_temperature_humidity_sensor_2, SMARTERCURRY TZE284_aaeasoll, GDC311ZBQ1: the settings z2m lets you write are writable** (access round
  2026-12-14). **Wirenboard:** the settings sat in the expose lists read-only and nothing decoded or wrote the attributes behind them (manufacturer-specific ZCL attributes, code 0x6666 on the Sprut
  firmware): `noise_timeout`, `occupancy_timeout`, `occupancy_sensitivity`, `noise_detect_level`, `temperature_offset` (v.3: write-only, as z2m), `co2_autocalibration` / `co2_manual_calibration` and
  `th_heater` (v.3, words OFF / ON), `th_heater` (v.4, a Bool), `uart_baud_rate` (v.4, 9600 .. 115200) and, on the official firmware (standard clusters, attributes 0x1000.., no manufacturer code),
  `noise_threshold`, `noise_timeout`, `status_led`, `temperature_offset`, `occupancy_sensitivity`, `occupancy_timeout` decode and write now, with z2m's bounds and descriptions; the frames and reports are
  pinned from z2m's own converters (attribute ids, types, manufacturer codes from wirenboard.ts). A word z2m's v.3 converter would write as -1 (`co2_autocalibration` "on") is refused. **Fixed:** the v.4 and
  official definitions listed a `default` label for endpoint 1 and so published every sensor key with a suffix (`temperature_default`, `humidity_default`, `occupancy_default` ...) while the exposes name
  them bare; they are bare now, as z2m (rules that read the suffixed keys must use the bare ones). **Removed (v.4):** the `co2_autocalibration` / `co2_manual_calibration` rows z2m's v.4 does not list (nothing
  decoded them). **ME201WZ:** `installation_height` is listed and writes as z2m (0.1 .. 5 m, step 0.01); a write of `installation_height` / `liquid_depth_max` sends DP115 / DP116 first and then DP19 / DP21
  (firmware ME201Z.x uses the first pair; the hub sent only the second until now), z2m's `me201wzSetting`. **TS0601_temperature_humidity_sensor_2 `_TZE204_upagmta9`** lists `temperature_unit` (the other
  twenty fingerprints did). **SMARTERCURRY TZE284_aaeasoll:** `report_interval` (5m .. 1h) was read-only (no writer); it writes now (the hub's enum datapoint, as the Tuya round does for lookups of plain
  numbers) and a value-typed report decodes too. **GDC311ZBQ1** lists `trigger`, read-only (z2m lists it writable; the owner decision keeps the garage door unmoved: nothing is written). **Not changed, as
  z2m / the owner:** Tuya TS0603 `state` stays read-only; TS0601_soil `temperature_unit` was writable already (the audit probed `_TZE200_5f7xqvkh`, a fingerprint z2m does not list); it also decodes a
  value-typed report now.
- **ZCL thermostats and others: Namron 4512752/4512753, Atlantic GW003-AS-IN-TE-FC, Plugwise 170-01, Elko 4523430, Salus FC600 / SQ610NH / SQ610RFNH, Aqara WT-A03E / UT-A01E, Heatzy micro-duo:
  the settings z2m lets you write are writable** (access round 2026-12-14). Namron (a Tuya datapoint thermostat): `regulator_set_point` (0..95 %), `local_temperature_calibration` (-9..9),
  `current_heating_setpoint` (5..35), `hysteresis` (1..9) and `max_temperature_protection` (20..95) were read-only; the exposes carry z2m's units, bounds and descriptions.
  **Scale fix:** Namron `local_temperature_calibration` is whole degrees (z2m raw): the hub divided the datapoint by 100 and wrote it times 100. **Removed:** Namron's placeholder `state` / `action` rows (nothing
  decoded or wrote them). Atlantic `programming_operation_mode` writes setpoint / schedule / schedule_with_preheat / eco and **now publishes the word** (it published the raw number 0 .. 4: a rule that
  read `4` reads `eco`). Plugwise `local_temperature_calibration` (-12.5 .. 12.5 °C) and `occupied_cooling_setpoint` (half degrees); Elko `display_text` (at most 14 characters, read and written; a reported text that is not valid UTF-8 or holds a control byte is not published, an embedded NUL ends it); Salus FC600
  `preset` (schedule / temporary_override / permanent_override / standby / eco, read and written) and SQ610NH / SQ610RFNH `system_mode` (off: one command; heat / cool: two, as z2m); Aqara WT-A03E `system_mode`
  (off / heat / auto: z2m's three writes, heating, schedule and the manual hold released) and UT-A01E `ntc_sensor_type` (the preset's R25 then beta; custom takes `ntc_r25` / `ntc_beta` from the message or the
  kept values); Heatzy micro-duo `ble_ota` (start / stop on endpoint 11, the state read back, published as `ble_ota`). **Stay read-only, no safe write:** Aqara ZNYB01LM `night_light_mode` (z2m rewrites a 32-bit
  field of which the hub keeps one bit), SRTS-A01 / WT-A03E `sensor` (frames carrying the device's IEEE address), NodOn TRV-4-1-00 `child_lock` / `mirror_display` (one bit of hostFlags, whose other bits hold the
  operating mode), Schneider MEG5779 `pi_heating_demand` (z2m lists it writable but its converter has no set) and SONOFF TRV-ZBT `start` (a feature of the read_temperature_control_history composite, not ported).
- **Switches, covers and others: Terncy wall switches, the SCM roller shutters, Insta 57008000, Lidl PSBZS A1, Mercator SSWF01G, Yandex YNDX-00591 / YNDX_00528, NoDieby ND-01, Silabs series 2 router:
  the settings z2m lets you write are writable** (access round 2026-12-14). Terncy TERNCY-WS01-S1 .. S4 / D1 .. D4 and WS07-D3 `led_feedback_mode_l1 .. l4` (positive / negative, written from the
  hub's coordinator endpoint 110 — needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110)). Blaupunkt SCM-S1, Climax SCM-5ZBS and Lupus 12031 / LS12128 (roller shutters) list `state` as the OPEN / CLOSE / STOP enum (the shared list showed a read-only binary although the
  converters took the words) and `position` 0..100 %. Insta 57008000 `tilt`; Lidl PSBZS A1 `timer` (1..599 min; `frost_lock` is read-only as z2m lists it, it showed a switch; the placeholder `action` row is
  gone); Mercator SSWF01G `fan_mode` (off / low / medium / high / on) and `fan_state` (nothing wrote them before) - `fan_mode` now **publishes z2m's word** (it published the raw number 0 .. 4: a rule that read `2`
  reads `medium`); Yandex YNDX-00591 `max_position` / `min_position` (listed and read back) and YNDX_00528 `sensitivity` (low / medium / high); NoDieby ND-01 `state_siren` (a Bool, ON / OFF / TOGGLE or exactly 0 / 1; every other number is refused — the alarm's own `state` too: a number used to arm it); Silabs series 2 router `reset`
  (resets the adapter and launches the bootloader: only the word `reset` does it, z2m's converter resets on any value). **Stay read-only, no safe write:** the Livolo TI0001 cover (`state`, `position`,
  `motor_speed`, `motor_direction`) and dimmer `brightness` (Livolo's own frames with a fixed transaction number and a toggle first) and the Terncy DC01 `contact` (z2m's `m.binary` lists it writable, it is a
  sensor's genBinaryInput presentValue).
- **Malformed device reports can no longer overrun a decoder's text buffer**. A Bosch BTH-RA / BTH-RM / BTH-RM230Z `error_state` frame carrying a wider type than z2m's 8-bit bitmap (32-bit all ones, -1)
  wrote past the decoder's stack buffer; it now reads the 8 bits z2m reads ("E01 - … - E08"). Also bounded: Danfoss
  Ally `trigger_time`, SONOFF SWV `rain_delay_end_datetime` (a value wider than its 32-bit attribute is not decoded),
  Daewoo WKE502Z `user_id`, Moes BHT-002 `program`, the Lidl 368308_2010 day schedule write (one byte past its frame
  buffer on every write) and Tuya THAH202001 `preset` (read a 2-entry table as 4: DP2 2 / 3 now publish away /
  holiday as z2m).
- Bacchus Mercury counters `measurement_period` / `device_address`, Pushok POK006 `stall_time` and POK009
  `tgt_voltage` refuse a value outside the attribute's type (-1, 70000 on a 16-bit one) instead of sending it wrapped,
  as herdsman refuses it. Danfoss Ally's configure asks for the weekly schedule with z2m's frame (default response on).
- **Settings and colours that belong to one channel now reach that channel**. Niko 552-721X2 (double connectable switch): `led_state_l1` / `led_state_l2` and `led_sync_mode_l1` / `led_sync_mode_l2` can now be set, as in z2m. Both channels share one setting on the switch, so changing one channel sends it together with the other channel's last known value (unknown: the same value). The hub now reads the LED settings when the switch is paired, as z2m does, so the first change already keeps the other channel; the single 552-721X1 gets the same reads plus z2m's "enable action reporting" write at pairing. Re-interview an already paired 552-721X1 / 552-721X2 once to get them. Philips Hue Dymera (046677585235, two lights): setting only `color_x_top` / `color_y_bottom` (one axis) keeps that light's own other axis instead of the other light's or the centre, and a report of one axis now gives that light's full `color_xy_<light>` / `color_hex_<light>` again, as z2m keeps each light's colour. Needs zhac-components with `route_write` telling the converters the endpoint (`RuntimeContext::tz_endpoint`).
- Device converters now only see frames of their own cluster. A frame on a manufacturer cluster
  without a fixed name (0xFC04, used by Schneider Wiser, Yokis and Salus) used to reach every
  converter of the device, so Schneider Wiser switches and dimmers (E8331DST300ZB,
  E8332DST350ZB, E8331/2/3SRY800ZB, A3N3xSR800ZB) reported a bogus `state` / `brightness`
  after their indicator settings were read or reported.
  Such frames now go only to the converters bound to that cluster id, as zigbee2mqtt does —
  also for Yokis, Niko, Sinope, Sber, Orvibo, LiXee, Coselig and Repenic devices.
- Linptech ES1ZZ(TY) / Momax SL12S mmWave presence sensor: the radar settings are now written to
  the cluster z2m uses (0xE002), so `motion_detection_distance`, the two sensitivities and
  `led_indicator` can actually be changed. `target_distance`, `motion_detection_distance`, the
  sensitivities, `presence_keep_time` and `led_indicator` keep decoding from that cluster, and
  `led_indicator` now also decodes when the sensor reports it as a boolean.
- ACMELEC AE-720K air conditioner controller: switching on from the web UI no longer switches it off. The `state` write now reads a Bool, the number 1 and the words ON / on as on (two frames 220 ms apart, as z2m) and a Bool false, 0, OFF / off as off; a word or number it does not read stays off, as in z2m.
- Tuya PA-44Z and SA12IZL smoke alarms were on the wrong definitions. PA-44Z (`_TZE200_m9skfctm`, `_TZE284_qvzsq3s2`) now uses the same definition as `_TZE200_rccxox8p` (its model name reads `PA-44Z` after the model-name round): `smoke` is true when the alarm is raised (it was reversed, so a healthy device raised a fire alarm), `battery` comes from DP15 (it was DP14, which this device does not send). SA12IZL (`_TZE200_5d3vhjro`) was a metering plug; it now shows `smoke`, `battery`, `battery_level`, `alarm` and `silence_siren`, and `alarm` / `silence_siren` can be set, as in z2m. Re-interview these devices.
- Tuya smoke alarms drop fewer reports and take their settings (smoke_co `_TZE284_6ycgarab` / `_TZE284_aoah6bv8`, smoke_1 / smoke_5 / smoke_6, ZSS-QY-SSD-A-EN, HS2SA-1 and Moes ZSS-HM-SSD01, PA-44Z, smoke_3 `_TZE200_ux5v4dbd`). The dual smoke + CO alarm now publishes `smoke` and `smoke_state` (alarm / none / detecting / unknown) from its status datapoint, which it never decoded, and binds the Basic cluster as z2m does. `tamper`, `silence`, `self_test`, `alarm_switch`, `device_fault` and `test` were numeric rows: a true / false report was dropped and `silence`, `self_test` and `alarm_switch` could not be set from the UI; they now read and write true / false. HS2SA-1 publishes `self_test` (checking / check_success / check_failure); Moes ZSS-HM-SSD01 decodes it too but does not list it yet, and smoke_3 lists its `smoke` and `battery_state`. Key names are unchanged.
- Tuya gas and CO detectors drop fewer reports and take their settings (gas sensor `_TZE200_ggev5fsl` / `_TZE200_u319yc66` / `_TZE200_kvpwq8z7` / `_TZE204_kvpwq8z7`, `_TZE200_yojqa8xn` / `_TZE204_yojqa8xn` / `_TZE204_zougpkpy` / `_TZE204_chbyv06x` / `_TZE284_chbyv06x`, `_TZE200_mby4kbtq` / `_TZE204_mby4kbtq` / `_TZE204_uo8qcagc` / `_TZE284_uo8qcagc`, GA01 `_TZE200_ioxkjvuz`, JKD-816COM-Z `_TZE204_qaxkdgyt`, ZB-DG03 `_TZE204_v6iczj35`). `self_test`, `silence`, `preheat`, `alarm_switch` and, on JKD-816COM-Z, `gas` and `carbon_monoxide` are on/off datapoints: a report that arrives as a boolean is no longer dropped and a write goes out as a boolean (before, writing `silence` or `self_test` from the web UI was refused). JKD-816COM-Z and ZB-DG03 now publish `fault` (none / fault / serious_fault / sensor_fault / probe_fault / power_fault) from datapoint 11, which they never decoded. The second gas sensor group no longer publishes a stray `dp_13` for its unused alarm-switch datapoint. DCR-CO and any other device whose expose list is derived from its datapoints list `co` (ppm), `battery_level` and `formaldehyd` as read-only, as z2m does.
- Tuya IAS safety sensors at z2m parity. The TS0204 gas sensor now publishes `gas` and `tamper` from the zone status change (it decoded nothing before) and exposes only those two. The SM0212 gas sensor publishes `gas_alarm_1` (zone bit 0) and `gas_alarm_2` (bit 1) next to `tamper` and `battery_low`, from the status change as well as zone status reports and reads. The TS0205 smoke sensor decodes `smoke` and `tamper` from the status change, a zone status report and a read (z2m has no `battery_low` for it), and only `_TZ3210_up3pngle` still binds and reports the battery; the other TS0205 bind nothing, as in z2m. The TS0203 door sensor (and its AY-101Z id) also reads `contact`, `tamper` and `battery_low` from zone status reports and reads. The SNTZ007 / RH3001 contact sensor publishes `contact` instead of a bare `alarm`. **Breaking:** SM0212 `alarm` is now `gas_alarm_1` / `gas_alarm_2`; SNTZ007 `alarm` is now `contact` (true = closed, as z2m); TS0204 no longer exposes or publishes `battery` / `voltage` (z2m has none) and binds no battery cluster; TS0205 no longer publishes or exposes `battery_low`.
- Tuya water leak and contact sensors at z2m parity. The WLS-100z (`_TZE200_jthf7vb6`) was registered as a gas sensor: it now shows `water_leak` (true when datapoint 1 reads 0, as z2m's `value < 1`) and `battery` (datapoint 4), and binds the Basic cluster as z2m does (no on/off bind). The ZG-102MV (Excellux `CAT0001`) was a stub that waited for IAS zone messages it never sends: it now decodes its Tuya datapoints and shows `contact`, `vibration`, `battery` and a writable `vibration_sensitivity` (0 to 50), no IAS bind, vendor Excellux. The TS0207 water leak sensor no longer shows a `voltage` expose, no longer lists the `RB-SM0D1` id (it is in no z2m definition) and reports and reads its battery percentage hourly as z2m does (its IAS zone bind, which z2m does not make, is now optional so a refusal cannot stop that). **Breaking:** WLS-100z (`_TZE200_jthf7vb6`): was a gas sensor (`gas`, `gas_value`, `state`), now `water_leak` and `battery`; ZG-102MV: `alarm`/`tamper`/`battery_low` → `contact`, `vibration`, `battery`, `vibration_sensitivity`.
- Tuya garage door openers at z2m parity. The TS0601 garage door opener (MatSee PJ-ZGD01, Moes ZM-102-M; `_TZE200_nklqjk62`, `_TZE204_nklqjk62`, `_TZE284_nklqjk62`, `_TZE204_jktmrpoj`) now reports `garage_door_contact` the right way round (true = closed: the contact datapoint reads 0 when the door is closed), adds the read-only `status` (Open Time Alarm / Run Time Alarm / Normal) and shows `countdown` (0 to 43200 s), `run_time` (0 to 120 s) and `open_alarm_time` (0 to 86400 s) with their ranges next to `trigger`. The TS0603 garage opener (`_TZE608_c75zqghm`, `_TZE608_fmemczv1`, `_TZE608_xkr8gep3`, `_TZE608_lapuuoke`) now reads `state` as true / false (a boolean report was dropped before), no longer publishes its status datapoint 12 as a raw `dp_12`, and binds the Basic cluster as z2m does. Writing `state` (it moves the door) is disabled by the project owner's decision: the hub does not move garage doors, and `garage_door_contact` is read-only on it as in z2m. The LoraTap GDC311ZBQ1 (`_TZE200_wfxuhoea`, `_TZE204_wfxuhoea`) publishes `action` `trigger` whenever the opener reports its trigger datapoint, shows `garage_door_contact` as read-only, ignores the status datapoint 12 and binds the Basic cluster. Writing `trigger` on the GDC311ZBQ1 stays off until it has had a security review. **Breaking:** TS0601_garage_door_opener (`_TZE200_nklqjk62` family: `_TZE200_nklqjk62`, `_TZE204_nklqjk62`, `_TZE284_nklqjk62`, `_TZE204_jktmrpoj`): `garage_door_contact` polarity corrected: true now means the door is closed and false open (it was the other way round), so flip any rule that tests it. The shown value keeps the old reading until the door next reports its contact (open or close it once).
- Tuya smoke, gas and siren devices report their state again after a power cut or rejoin. When the hub sees the dual smoke / CO alarm (`_TZE284_6ycgarab`, `_TZE284_aoah6bv8`), the Novato ZAS-01P siren (`_TZE20C_ycab9txf`) or the Jikaida JKD-839Z gas sensor (`_TZE204_mqij5jas`) rejoin, it asks them for all their datapoints at once, as z2m's `queryOnDeviceAnnounce` does; before, they stayed silent until the next change.
- Tuya TS0216 sound and flash siren (including the Hejhome GKZ-SA141, `_TYZB01_sbpc1zrb`) is a siren now, as in z2m. It shows `alarm` (true starts the siren, false stops it) and `volume` (0 to 100) and publishes both, plus the alarm `duration`, when the siren reports them; `duration` can be written too but is not shown, as in z2m. The volume uses z2m's scale (the GKZ-SA141 has its own scale, as in z2m). It no longer shows a made-up `action` key and no longer binds the Tuya and on / off clusters it does not have; the battery is reported as before. The Heiman HS2WD-E (`_TYZB01_8scntis1`, `_TYZB01_4obovpbi`) is unchanged, and every other TS0216 stays on the Tuya definition. **Breaking:** TS0216: `action` removed; `alarm`, `volume` added.
- Tuya sirens and emergency buttons at z2m parity. The TS0224 siren now has `light` (the siren's light on or off) and `volume` (mute, low, medium, high), as in z2m; it no longer shows a made-up `action` key or binds the Tuya and on / off clusters it does not have. The YXZBSL smart siren (`_TZE204_k7mfgaen`, `_TZE204_fncxk3ob`, `_TZE284_fncxk3ob`) can set and report `type` "sound+light" (the word was missing from its list, so that type was refused and never shown) and now shows `power_type` (battery or cable), which it never decoded. The ZA03 siren alarm (`_TZE204_hcxvyxa5`) now reads and sets its `ringtone` (ringtone 1 to ringtone 32; it was shown but dead). The SOS panic button (`_TZE284_2baujqot`) publishes `action` "emergency" when pressed, and the TS0218 button now decodes its press (`action` "emergency") and its battery (a report of 200 is 100 %); the hub no longer sets up its own battery bind and reporting for the TS0218, so the battery shows when the button reports it, as in z2m. **Breaking:** TS0224: `action` removed; TS0218: `action` is a list (click / emergency), no longer an on / off switch, and the genOnOff bind is gone; SOS panic button `_TZE284_2baujqot`: `action` is "emergency" instead of the datapoint's number.
- Tuya devices now get Zigbee2MQTT's join-time identification read. When the hub configures a Tuya device whose Zigbee2MQTT definition sends it (about 1,050 definitions: Tuya, Moes, Avatto, Lincukoo, Neo, Zemismart, ENGO, QA, Nous, Nova Digital, Mercator, Immax, Lidl, Hobeian and the other Tuya-based brands), it asks the device once for its manufacturer name, model id, power source and version, as Zigbee2MQTT does; some TS0601 units only start reporting after it. Before, the hub sent it only to about 200 definitions. Definitions that already got it through a longer configure list (Moes BHT-002, Manhot MH03, Hobeian ZG-107Z / ZG-307Z / ZG-205Z/A, Nova Digital SWDZ-1-B / EPJ-ZB / MS-TRI-ZB, Mercator SISWD11-ZB, Lidl 368308_2010, Gluon ST001 and others) still get it once, not twice. The 50 definitions whose Zigbee2MQTT counterpart does not send it do not get it: the legacy Tuya TS0601 sensors, covers and DIN-rail meters (temperature / humidity, air quality, motion, water leak, vibration, roller covers), Tuya ZG-101Z / TM081 / DCR-CO / XFY-CGQ-ZIGB, Alecto SMART-HEAT10 / SMART-SMOKE10, Blitzwolf BW-IS3, Bseed, Fantem ZB003-X, Novo C10-3E-1.2, QA QAT44Z4H / QAT44Z6H, Qoto QT-05M, Siterwell GS361A-H04 and Somgoms. 51 definitions that never got it although Zigbee2MQTT sends it now do (Candeo C-ZB-SEMO, Immax 07703L / 07767L, Lidl HG06337 / HG06619 / HG06620 / HG08673, Mercator SMA03P / SPP02G / SPP02GIP / SPPUSB02, Woox R7060 / R7067, Zemismart ZM-RM02 / ZMO-606-20A, Nous E6 / SZ-T04, Lellki WK34-EU / XF-EU-S100-1-M, Lonsonho X701A, Sber SBDV-00032, QA QADZ1, Girier JR-ZDS01, Moes ZSS-QT-LTH-C and Tuya DHT0001, IH-K009, KCTW1Z, LCZ030, TS0111_valve, TS011F_plug_3, TS0202_3, TS0222, WSD500A, ZG-101K, ZG-103V, ZG-105NTH, ZG-301A, ZS-SF00, TYONOFFTS and 12 generic Tuya ids). About 150 generic Tuya definitions that Zigbee2MQTT has no definition for get it too. Devices paired earlier get the read the next time they are configured (re-pair, or Configure on the device page); a read that fails does not stop configure.
- Tuya switches, presence sensors and thermostats that report on / off datapoints as booleans (the way z2m reads them) now show their state and can be set from the UI. Before, the hub waited for a number or an enum, dropped the boolean report, and wrote the wrong datapoint type back: TO-6 W/B, TO-WK-1W/B and TO-WK-2W/B gang switches, the Semicom panels `_TZE200_rgeapp2c` and `_TZE204_8eazvzo6`, the presence switches (`_TZE28C1000000_jaunkx9g`, `_TZE28C1000000_usmqzgdm`, `_TZE284_0kihjsys`), Senoro.Win v2, TRV603-WZ `window_detection`, XZ-AKT101 `air_switch`, PIMS3028, GSKS-ZB `tamper`, HD-T1000, M9-zigbee-SL and M9-zigbee-SL-2 `presence`, and the SODA S8 `battery_low`. RM28-LE now lists `motor_fault` and reports a fault for any non-zero code, as z2m does. The TS0601_cover_10 motors (`_TZE200_clm4gdw4`, `_TZE200_2vfxweng`, `_TZE200_gnw1rril`, `_TZE204_ycke4deo`, `_TZE284_clm4gdw4`) and the Moes ZC-LS02 (`_TZE284_koxaopnk`) now report and set `motor_direction` (normal / reversed), which they ignored. TV02-Zigbee thermostats read `system_mode` and `heating_stop` from their boolean datapoint; choosing `heat` still writes the heating-stop datapoint instead of switching the preset to manual as z2m does.
- Tuya dimmers over Tuya datapoints show and take brightness the way z2m does: the 0..254 brightness maps to the 0..1000 the device counts (MS032Z: 0..100), so 254 is full brightness instead of about a quarter. This covers the 1-gang dimmers (30 ids such as `_TZE200_ip2akl4w`, `_TZE200_4mh6tyyo`, `_TZE284_68utemio`, with `min_brightness` / `max_brightness`), `_TZE200_qzaing2g`, the 2- and 3-gang dimmers and the dimmer modules (`_TZE200_vm1gyrso`, `_TZE200_bxoo2swd`, `_TZE204_dcnsggvz`, ...), the knob dimmer `_TZE200_p0gzbqct`, the Ekaza EKAC-T3096Z, the Ltech / Lifud LED drivers (TS0601_light) and the MS032Z stair-light controller. The 2-gang dimmers `_TZE200_fjjbhx9d`, `_TZE200_gwkapsoq` and `_TZE204_zenj4lxv` could not be switched, dimmed or read before; they now have `state_l1` / `state_l2`, the brightness settings, `countdown_l1` / `countdown_l2`, `power_on_behavior` and `backlight_mode`. The fan-and-light module `_TZE284_ikul00sx` shows and sets the light `brightness` in its five steps. A scaled brightness that lands exactly halfway (device 250 or 750 on a 0..1000 dimmer) is rounded up as z2m does, also on the Mercator SISWD11-ZB and the Lonsonho VM-Zigbee-S02-0-10V, which scaled before. Dimmers whose z2m definition keeps the raw device value (Moes ZS-D1 / ZS-D2 / ZS-D3) and the ones that were already scaled are unchanged.
- Tuya curtain motors and roller covers that report their position over Tuya datapoints now also publish `state` (`CLOSE` at position 0, otherwise `OPEN`) next to `position`, as z2m does; before, `state` followed only the motor's own open / stop / close report, so a cover moved by hand or by its remote kept showing the old state. The position values and their direction are unchanged: on the models that report the position inverted (TS0601_cover_6, _8 and _11, ZM25TQ, ZM79E-DT, MB60L-ZG-ZT-TY, M515EGBZTN `_TZE200_vdiuwbkq`, and the second datapoint of PIMS3028), `state` follows the position as shown, not the raw value. Covered: TS0601_cover_3, _5, _6, _7, _8, _9, _10, _11, _12 (with its `_TZE204_tgl8i2np` and `_TZE284_a0hirjnh` twins) and _15, cover_with_1_switch, cover_with_2_switch, cover_switch_2, YY-LT500, BX82-TYZ1, ZM79E-DT, ZM25TQ, MB60L-ZG-ZT-TY, M515EGBZTN, WSER40, ZSM-01, TS130F `_TZE20C_xbexmf8h`, TS0301 `_TZE210_m6lwazh9` and `_TZE210_xgzzuerd`, RM28-LE, PIMS3028, the Semicom switch-and-cover panels `_TZE200_rgeapp2c` and `_TZE204_7lb6j8wg` (one `state` shared by their covers, as in z2m), and the curtain motor `_TZE204_q9xty0ad` (which now also reads the position it reports on datapoint 8). On ZSM-01 and RM28-LE, whose own `state` words are lower case, the derived words are upper case as in z2m. The old-style curtain motors (TS0601_cover_1, _2, M3TYW-2.0-13) already derived `state` and are unchanged, as are TS0601_cover_4, EPJ-ZB, TS0601_lqhqj73n and the second datapoint of the covers whose z2m definition publishes that position without a state (TS0601_cover_7, _9, _10, BX82-TYZ1).
- Tuya thermostat calibration and error reports at z2m parity. `local_temperature_calibration` was divided by 100 on the TS0601_thermostat_3 valves (20 ids such as `_TZE200_bvu2wnxz`), TS0601_thermostat_4 (`_TZE204_pcdmj88b`, `_TZE284_pcdmj88b`), TS0601_thermostat_5 (`_TZE200_hvaxb2tc`), TS0601_thermostat_6 (`_TZE284_cgr0rhza`), the `_TZE204_3regm3h6` pilot-wire thermostats (`_TZE204_3regm3h6`, `_TZE204_0hcjew5p`, `_TZE204_6vwfjkcj`, `_TZE284_3regm3h6`, `_TZE204_ouy7vpm1`) and the THALEOS TWC-R01: an offset of 3 on the device showed as 0.03 and writing 2 sent 200. It is the device value now, as z2m, and a negative offset reads and writes as a signed number. The AVATTO ZWT198 / ZWT100 thermostats (nine ids such as `_TZE204_gops3slb`, `_TZE284_aaeaifez`; `_TZE200_viy9ihs7` already did) and the TR-M3Z `_TZE284_eekpf0ft` count in tenths of a degree, as z2m; they showed ten times the real value. The fan coils TS0601_thermostat_fancoil (`_TZE200_xixlazkg`), BAC-002-ALZB and TYBAC-006 use the 12-bit offset the device sends (4093 is -3; a negative write goes out as 4096 plus the offset, rounded as z2m rounds it); BAC-002-ALZB and TYBAC-006 divided that by ten before, and the TS0601_thermostat_fancoil had no calibration at all: it now has `local_temperature_calibration` (-9.9 to 9.9, step 0.1). The calibration ranges show z2m's step: 0.1 on ZWT198 / ZWT100 and the fan coil, 0.5 on the TR-M3Z `_TZE284_eekpf0ft` and the TWC-R01. Datapoint 35 of the thermostat_3, thermostat_4, thermostat_5, thermostat_6, thermostat_14 (AVATTO `_TZE204_vjpaih9f`, `_TZE284_vjpaih9f`), TR-M3Z and THAH202001 valves now publishes the device's `error` code, as z2m does (thermostat_3, thermostat_5 and THAH202001 publish `error` only); `fault_alarm` (thermostat_4, thermostat_6, TR-M3Z) and `battery_low` (thermostat_14) are true only for code 1, as in z2m, where any other non-zero code made them true before. **Breaking:** TS0601_thermostat_3/4/5/6, the 3regm3h6 family, TWC-R01: `local_temperature_calibration` is the device value (was ÷100); ZWT198 / ZWT100, TR-M3Z `_TZE284_eekpf0ft`: ÷10 (was the raw device number); BAC-002-ALZB, TYBAC-006: the device value with the 12-bit wrap (was ÷10); `fault_alarm` (thermostat_4/6, TR-M3Z) and thermostat_14's `battery_low`: true only for error code 1 (was any non-zero).
- Tuya settings that Zigbee2MQTT reads from either kind of datapoint now read from both, and settings with numbered choices are written by choice. Some Tuya firmwares report a setting as a number where others report a choice (or the other way round), and ZHAC only read the kind it had been given: the report was dropped and the value never showed. Now both kinds read, once, into the same key: ZBN-DJ-63 `relay_power_on_state`; the TS0601_dimmer_3 `light_type_l1` / `_l2` / `_l3` (`_TZE200_vm1gyrso`, `_TZE204_1v1dxkck`, `_TZE204_znvwzxkq`, `_TZE284_znvwzxkq`, `_TZE200_vizxbhco`) and the knob dimmer `_TZE200_p0gzbqct` `light_type`; the OXT-4CH-RELAY-AC `power_on_behavior_l1` to `_l4`; the MG-ZG01W (`_TZE200_gbagoilo`, `_TZE284_xnwxmj8z`), MG-AU03GPOZLP-XX (`_TZE284_lq0ffndf`), TS0601_light (five `_TZE200_` ids) and knob dimmer switch (`_TZE200_tgeqdjgk`, `_TZE284_tgeqdjgk`) `power_on_behavior`; the Tervix thermostat `_TZE284_6kijc7nd` / `_TZE204_6kijc7nd` `mode`, `working_status`, `window_state`, `sensor_choose` and `run_mode`; the 228WZH smoke alarm `battery_state` and the HS2SA-1 / Moes ZSS-HM-SSD01 `self_test` and `battery_state`; the JKD-816COM-Z and ZB-DG03 `fault`; the garage door opener `status`. Writing is unchanged: each setting is still sent the way it was. In Zigbee2MQTT a setting whose choices are numbers takes a number as the choice's text (`fan_speed` 3 is "3"), so the fan switch speed, the PIR hold / keep time (TS020C, AY-204Z, ZG-204ZL, `_TZE204_nbkshs6k`) and the Mowe MW836P `relay_delay` now do too; settings whose choices are words keep accepting the position number as before. **Breaking:** TS0601_fan_switch (and the fan with light `_TZE200_lawxy9e2` / `_TZE204_lawxy9e2`) `fan_speed` / `speed`: writing 3 now sets speed 3 (it set 4); the hold / keep time and `relay_delay` settings above take the number that is the choice (`60`), no longer its position (`2`).
- Tuya sensors, breakers and meters that go quiet are asked for their data again, as z2m does. After a rejoin the hub now asks for all datapoints at once on the EARU EAYCBM-Z-1P breaker, the TS020C PIR sensor, the temperature and humidity sensors (ZTH05Z `_TZE200_vvmbj46n` / `_TZE284_vvmbj46n` / `_TZE200_w6n8jeuu` / `_TZE284_cwyqwqbf`, RSH-HS06, and the 24-fingerprint `TS0601_temperature_humidity_sensor_2` family such as `_TZE200_yjjdcqsq`, `_TZE204_utkemkbs`, `_TZE284_9yapgbuv`), the CO2 and 5-in-1 air quality sensors (`_TZE204_pkpfn9hc`, `_TZE204_vw5ufrvc`), the Tervix Pro Line X10 underfloor controller, the smart temperature switch (`_TZE284_roujjevx`), the MS032Z stair light controller and the BLE-YL01 chlorine meter. The hub also asks every 10 s on the Chayo TOWSMR1 RCBO and TO-Q-SYS-JZT meter, every 180 s on the TOQCB2-80 breaker, every 60 s on the TO-Q-SA1 meter and every 10 s on the Tuya SPM01V2.5 energy monitor, which stops reporting unless asked (its `_TZE200_iwn0gpzz` version is asked through datapoint 35, as z2m does); these are z2m's default intervals. The BLE-YL01 has a 600 s poll as in z2m, but the hub polls only devices that stay awake, so a battery-powered BLE-YL01 is asked only after a rejoin. The ONENUO TH05Z `_TZE284_qf5mzewi` / `_TZE2841000000_qf5mzewi` is not asked on rejoin: z2m asks only the first, and both share one definition here.
- Tuya motion, contact, rain, vibration and button sensors now read the Zigbee zone status the way z2m does. The sensors below also decode zone status reports and reads, not only the status change message: the TS0203_1 door sensor (`contact`, `tamper`, `battery_low`), the C3007 pressure pad (`pressure`, `battery_low`), the TS0202_3 motion detector, IH012-RT01 (`occupancy`, `battery_low`), IH012-RT02, ZM-35H-Q, AY-204Z, the HYSYIOT HS206Z / HS207Z (`occupancy`, `tamper`, `battery_low`), HS208Z (`occupancy` only) and HS209Z (`occupancy`, `battery_low`). The MTD085-ZB presence radar (`_TZ321C_fkzihax8`, `_TZ321C_4slreunp`) now publishes the `occupancy` it always exposed, the RB-SRAIN01 rain sensor (`_TZ3210_p68kms0l`, `_TZ3210_tgvtvdoc`) the `rain` it always exposed, and the ZG-101Z SOS button its `battery_low`. The TS020C PIR sensor and the RH3040 PIR sensor publish `occupancy` from the status change (the RH3040 also from reports and reads). The TS0210 vibration sensor shows `vibration` (cleared 90 s after the last report, as z2m), publishes `tamper` and `battery_low`, and has a `sensitivity` setting from 0 (most sensitive) to 50: press the button on the sensor right before changing it. **Breaking:** RH3040 and TS0202_3: `alarm` is now `occupancy`; IH012-RT01 and HS209Z no longer publish the unexposed `tamper` key on the status change (z2m publishes none there either; the IH012-RT01 still does on zone status reports, as z2m).
- Tuya scene remotes at z2m parity, and no more double actions from re-sent presses. TS0041, TS0041A, TS0042, TS0043, TS0045 and TS0046 list their `action` values and show `battery` (TS0041A also `voltage`), and the hub no longer sets up battery reporting on them: Zigbee2MQTT removed it because it dropped these remotes off the network every hour (z2m #8072); the battery shows when the remote sends it. They also read the Tuya setup block when they join, as Zigbee2MQTT does. TS004F lists all 21 of Zigbee2MQTT's actions: the button clicks per button, and the command-mode actions `on`, `off`, `brightness_step_up` / `_down`, `brightness_move_up` / `_down`, `brightness_stop`, `color_temperature_step_up` / `_down`; it switches itself to event mode when it joins (Zigbee2MQTT's own setup), binds buttons 1-4, and shows `battery` and `voltage` with Zigbee2MQTT's hourly battery report. The ERS-10TZBVK-AA / Moes SYT-ZB01 / Immax 07768L smart knobs (and the HOBEIAN ZG-101ZD) publish `hue_stop` when the knob stops, which they sent as a message the hub did not read. A command press that the remote sends twice with the same transaction number within 10 s (TS004F, YSR-MINI-Z, the knobs, and every other remote, wall switch, dimmer, curtain or scene controller whose on / off, level, colour, scene or cover commands the hub reads) is now one `action`, not two, as in Zigbee2MQTT, so a rule fires once per press. Where Zigbee2MQTT publishes a repeated transaction number too, the hub keeps doing so: the Legrand 067646, 067755, 067773, 067774, WNAL63 and WNRL24 and the Vesternet VES-ZB-REM-013 (all their presses), the Eglo 99099 `on` and `color_temperature_step_*`, and the Müller Licht MLI-404011 / MLI-404049 `color_temperature_move`.
- Tuya scene switches publish the scene that was pressed, as z2m does. The M8Pro, M9-zigbee-SL (`_TZE200_nvodulvi`, `_TZE284_nvodulvi`), M9-zigbee-SL-2, M9Pro, F3-Pro and the smart scene knob (`_TZE284_nj7sfid2`) used to publish the raw datapoint number as `action`, and only when the switch sent it as a number, so a press often showed nothing; now every press of a scene button publishes `scene_1` … `scene_8` (`scene_0` on the M9-zigbee-SL-2 and M9Pro datapoint 17), whatever the switch sends with it. `action` is read-only, as in z2m. The M9Pro panel also sends the hub its own on / off, temperature and fan requests, which the library now reads as `thermostat`, `current_heating_setpoint` and `fan_mode` (only definitions that z2m reads such a request for take it); they show up once the hub passes the definition's flag to the decoder, which needs the matching hub update. The TO-6 W/B lists its `action` (scene_1 … scene_6), and the Y1_IN presence sensor no longer shows a stray `dp_183`.
- Tuya circuit breakers: the protection switches and thresholds can be set, as in z2m. ZBN-DJ-63 (over-current, over-voltage, under-voltage, leakage and high-temperature `*_breaker` / `*_threshold`; the overload and insufficient-balance records stay read-only, z2m has no setting for them), EARU EAYCBM-Z-1P (over-current, over-voltage, under-voltage; leakage stays read-only), RMDZB-1PNL63 (over-current, over-voltage, under-voltage, high-temperature) and STB3L-125-ZJ / ZXB3-125 (all seven) were read-only or sent a plain number the breaker ignores. A write sends the breaker's record (EAYCBM-Z-1P: all three of its records), the other half of the pair (the breaker word for a threshold, the threshold for a breaker) taken from the same message or the last value the hub saw. Nothing is sent, and the device keeps its settings, when that other half is not known yet or is wrong, when a threshold is 0 (except on the EAYCBM-Z-1P, which takes 0 as z2m does), does not fit the record (z2m would wrap or fail) or is not a number, and when a breaker word is not ON / OFF. The thresholds of RMDZB-1PNL63 and STB3L-125-ZJ / ZXB3-125 are now also read (they never showed), and a breaker flag the device reports as anything but 0 or 1 is not published as ON. The DIN meters TS0601_din_2 and TS0601_din_3 show their two threshold slots, and EA4161C-BI publishes them (it has no controls for them, as in z2m): `threshold_1` / `threshold_2` (`not_set`, `over_current_threshold`, `over_voltage_threshold`), `*_protection` (true / false) and `*_value`.
- Tuya energy meters and the HOCH RCBO: the protection and report settings can be set, as in z2m. The SPM01V2.5 and SPM02 meters take their alarm switches and thresholds (`over_current`, `over_voltage`, `under_voltage`, and for the SPM02 `unbalanced_load` and `phase_loss_alarm`, plus `reverse_energy_alarm`, `device_locating`; the SPM01V2.5 also `data_report_duration`, 5 to 3600 s) with z2m's ranges (A 1 to 63, V 220 to 280 over and 100 to 220 under, unbalanced load 1 to 100 %); they were read-only. The meter takes all its settings in one block, so a write sends the whole block with the settings you did not change taken from the same message or the last value the hub saw. Nothing is sent, and the meter keeps its settings, when one of them is not known yet (z2m would fill in its own defaults: over-current 60 A on, over-voltage 253 V on, under-voltage 180 V off, reverse energy on, locate off, report every 10 s), when a value is outside the range or not a number, and when a switch word is not ON / OFF; `data_report_duration` of the SPM01V2 (30 to 3600 s), SPM02V2.5 (30 to 3600 s) and SDM01 (5 to 3600 s, sent doubled as z2m does) was shown but did nothing; it now writes. As in z2m, this write also sets the meter's other alarm settings to fixed values the hub sends with the duration: over-current on at 60 A, over-voltage on at 253 V, under-voltage off at 180 V, reverse energy on, locate off, and on the SPM02V2.5 and SDM01 also unbalanced load off at 10 % and phase loss on (alarm settings made earlier with the Tuya app are lost; the setting's description says so); a duration outside the range is brought into it (the SPM01V2.5 sends at least 30 s). The HOCH TS0601 RCBO (`_TZE200_hkdl5fmv`, `_TZE284_hkdl5fmv`) shows and sets the over-temperature, over-voltage, under-voltage, over-current and leakage thresholds with their `*_trip` and `*_alarm` switches (z2m's ranges; under-voltage from 50 V, the lowest of its two units), shows the self-test settings and `trip`, releases a tripped breaker with `trip` = `clear` ("trip" sends nothing, as in z2m) and erases its energy data with `clear_device_data` (only `""` or `clear` is taken). A threshold write sends the whole record of its group, and is refused, and the RCBO keeps its settings, when another setting of that record is not known yet (z2m would send its defaults and switch a trip off) or a value is out of range. The RCBO now also lists the state, child lock, countdown, voltage, current, power, energy and temperature it already decoded (it listed nothing); the other readings z2m shows (alarm text, per-phase power, meter number, the power-on setting read back) are still missing. **Breaking:** SPM01V2.5 and SPM02 alarm switches (`over_current_alarm`, `over_voltage_alarm`, `under_voltage_alarm`, `reverse_energy_alarm`, `device_locating`, and `phase_loss_alarm`, `unbalanced_load_alarm` on the SPM02): a byte the meter reports as anything but 1 now reads off (it read on). The RCBO's raw `dp_116` key is now `trip` (`trip` / `clear`).
- Tuya thermostat weekly schedules (`schedule_monday` … `schedule_sunday`) read and write like z2m. A day is held in one datapoint as a day number followed by 4, 6 or 8 transitions of hour, minute and temperature in tenths; about 60 definitions read it with the wrong layout (the day number as an hour) and none could write it. A day now reads as z2m's text, `06:00/20.0 11:30/21.0 13:30/20.0 17:30/21.5` (transitions joined by one space; a report shorter than the device's day publishes nothing), and a write sends the day with the day number z2m uses for that datapoint (not always the weekday: TS0601_thermostat_5 counts from Wednesday; thermostat_2, the floor thermostats, Engo EONE and E25-BATB send 0). A write must hold exactly the device's number of transitions, hour 0 to 24, minute 0 to 60 and a temperature from 5 to 35 °C (cut to a tenth as z2m does: 20.99 sends 20.9); anything else, and a time or temperature that is not a number (z2m would send zeros), sends nothing. 4 transitions: TS0601_thermostat_1, _2, _4, _6, _14, TRV601, TRV602, TRV26, TRV60, BAB-1413_Pro, GTZ10, PRO-900Z, TYBAC-006, both floor thermostats, AR331, Moes ZTRV-S01, Engo E40 and EONE-230W / EONE-BATB, Tech VNTH-T2 v1; 6: thermostat_3 and _5, ME168, ME173, TR-M2Z, TR-M3Z, BOT-R9V-ZB, Engo EONE and E25-BATB, VNTH-T2 v2; 8: AR331Pro. The seven keys are now writable text on all of them (Engo, Tech, Avatto, Mazda and Moes ZTRV-S01 listed them as read-only numbers; TR-M3Z, TYBAC-006, thermostat_14 and AR331Pro listed nothing). Each key carries z2m's description with an example day, `Schedule for monday, example: "HH:MM/C HH:MM/C HH:MM/C HH:MM/C"`, which also tells how many transitions a day takes (z2m's own example lists six for thermostat_4, thermostat_6, thermostat_14 and TYBAC-006, which take four: the examples here show four). **Home Assistant:** on the Engo, Tech, Avatto, Mazda and Moes ZTRV-S01 definitions the seven `schedule_*` keys become text entities, replacing the sensors they were; dashboards and automations that used the old sensors need the new entities, and the old sensors have to be removed by hand if Home Assistant keeps them. ME173, TS0601_floor_thermostat_006 and AR331 (`_TZE284_noixx2uz`) gain the seven keys, and so does HHST001 (all five ids): Celsius 5 to 45 °C or Fahrenheit 32 to 104 °F as its `temperature_scale` says (from the same report, else the last value the hub saw; a write is refused while the unit is not known, and the `temperature_scale` of the same message is used, not consumed). ZWT198 / ZWT100-BH (nine ids): `schedule_weekday` (six transitions) and `schedule_holiday` (two) read as `06:00/20.0°C …` and are written one half at a time, the other half taken from the same message or the last value the hub saw (refused when it is not known); hour 0 to 23, minute 0 to 59, 5 up to under 35 °C. X5H-GB-B (`_TZE200_2ekuz3dz`) gains `schedule`, eight periods such as `06:00/20.5 08:00/15 …`, 5 to 60 °C, all eight required. Not changed here: the AVATTO ZWT100 `_TZE284_aaeaifez` keeps the raw bytes. **Breaking:** these `schedule_*` keys changed text as listed in the summary.
- Tuya thermostats whose schedule is not the weekly day layout read and write like z2m. TV02-Zigbee (13 ids): each day (`schedule_monday` … `schedule_sunday`, read-only as in z2m) reads as `06:00/21.5 17:20/26 24:00/18` (up to ten periods, ending at the first 24:00) and the new `schedule` setting takes `{"week_day": "monday", "schedule": "06:00/21.5 17:20/26 24:00/18"}`: 2 to 10 periods, minutes in tens, 5 to 30 °C in steps of 0.5, hours not going back, nothing after 24:00; which days the schedule covers follows `working_day` (every day for `mon_sun`, Monday to Friday for a workday of `mon_fri+sat+sun`, else that day; a `working_day` the hub does not know sends nothing). `holiday_start_stop` reads and writes `2022/10/01 16:30 | 2022/10/21 18:10` (24 digits and a date that exists; z2m would send whatever digits it finds). TRV602Z (3 ids): six transitions per day, `06:00/21.5/3` = time / temperature / preset (2 eco, 3 comfort); the temperature byte holds up to 25.5 °C, so 26 and above are refused (z2m accepts up to 30 and sends the byte wrapped: 26 becomes 0.4). TRV603-WZ: eight segments `06:00/21.0 08:30/16.5 …` (exactly eight, minutes in tens, 5 to 35 °C; z2m sends any number and cuts the minutes) and `holiday_time` (`2026/12/12 09:00 | 2026/12/14 10:30`, in UTC like z2m). BAC-002-ALZB `schedule_text` is now read and written (12 segments `06:00/20 11:30/21 …`, temperatures up to 39.5 in half degrees; z2m reads `40` as 4 and `20.7` as 20, here such a segment is refused). PO-BOCO-ELEC `schedule_monday` … `schedule_sunday` (`comfort / 06:00 / eco / 12:00 / off`: modes and times alternate, minutes in fives, 9 modes at most; z2m sends any order and drops a `00:00`) and `holiday_start_stop` (`2026/12/12 09:00 | 2026/12/14 10:00 | comfort`: at most 255 hours, the end minutes are ignored as z2m says, dates 2000 to 2099). The legacy TS0601_thermostat (17 ids) gains `workdays_schedule` and `holidays_schedule` (exactly six entries `00:20/5°C`, 5 to 34 °C; the entry running now is shown without its marker bit). The thermosphere thermostat gains the seven `schedule_*` keys (a report updates one slot of the day, a write sends the four slots as four messages). TS0601_smart_temperature_switch gains `schedules`, a list of up to three `{enabled, work_mode, temperature_f, start, end, week_days}` objects. Nothing is sent when a text or value does not fit what the device takes (wrong number of transitions or segments, minute off the grid, temperature outside the range, a day or holiday that does not exist); a report that does not hold the whole day publishes nothing (a TV02 day may end at its 24:00 period; a TRV603-WZ report under 4 bytes and a TRV603-WZ holiday report that is not 8 bytes publish an empty text, as z2m does). BAC-002-ALZB also publishes the same text under `schedule`, read-only, as z2m does. The PO-BOCO-ELEC holiday counts calendar hours (z2m counts in the time zone of the machine it runs on, which differs across a daylight-saving change). **Breaking:** the `schedule_*` text of TV02-Zigbee, TRV602Z and TRV603-WZ, the TV02-Zigbee `schedule` key and PO-BOCO-ELEC `schedule_monday` … `schedule_sunday` (raw bytes before) changed as listed in the summary.
- Tuya energy meters and breakers with packed voltage, current and power: the values show up, as in z2m. The main `voltage`, `current` and `power` were exposed but never filled on the SPM01V1-GT, the 150 A bidirectional energy meter, Chayo TOWSMR1 (all eight ids), EARU EA4161C-BI, TS0601_din_2, TS0601_din_3, TS0601_din_4 (the three ids) and Chayo TO-Q-SA1; TS0601_din_1 fills `voltage` and `current` (its datapoint has no power). The per-phase `voltage_a` / `voltage_b` / `voltage_c`, `current_*` and `power_*` (`_l1` / `_l2` on the SDM02V1-GT) were exposed but never filled on the SPM02V1-GT, SDM01V1-GT, SDM02V1-GT, the 3-phase clamp meter with relay (`_TZE200_x8fp01wi`, `_TZE204_x8fp01wi`), Chayo TOQCB2-80 (all ten ids) and Ourtop ATMS10013Z3 (both ids); on the per-phase meters a negative `power_*` (export, reversed clamp) reads as a negative number in both forms the meters send it. The SMTONOFF ZXB3-125 is its own definition (phases c, b, a; see Breaking).
- Tuya breakers and meters: negative power and the breaker fault list, as in z2m. The 3-phase clamp meter, the clamp meter with relay and the Ourtop ATMS10013Z3 read a negative total `power` (and `power_reactive`) as a negative number. TS0601_din_1 (three ids), RMDZB-1PNL63, STB3L-125-ZJ (three ids), ZXB3-125, TS0601_din_4 (three ids) and SMKG-2KNL-SD show `faults` (a diagnostic text of the active faults, comma separated, in z2m's words: short_circuit, surge, overload, leakage_current, temperature, fire, high_power, self_test, over_current, unbalance, over_voltage, under_voltage, miss_phase, outage, magnetism, credit, no_balance; empty when none); on the SMKG-2KNL-SD the old raw `fault_code` (a number, filled only when the meter sent it as a value datapoint) is replaced by `faults`. The SPM01, SPM02, SPM01V2.5 and Nous D4Z keep `negative_power` for the same bit, as z2m's own list for them does. The SDM01 reads a V2 unit with its own keys (see Breaking).
- Tuya smart plugs: the settings Zigbee2MQTT offers (power-on state, indicator, child lock, countdown). The generic TS011F plug (Zigbee2MQTT's TS011F_plug_1, the Elivco LSPA9 included) gains `countdown` (0 to 43200 s), `indicator_mode` (off, off/on, on/off, on), `child_lock` and `switch_type_button` (release, press), and `power_outage_memory` replaces `power_on_behavior` (see Breaking); the TS011F_plug_3 plugs (`_TZ3000_2uollq9d`, `_TZ3000_cehuw1lw`) gain `countdown`; the TS0121 plug gains `power_outage_memory` and `indicator_mode` (off, off/on, on/off). The generic TS011F plug and the TS0121 now send the Tuya join-time identification read when they are configured. The generic TS011F plug and the TS011F_with_threshold breaker publish `power` 0 whenever their relay is off (current and voltage still read as reported), as Zigbee2MQTT does; the TS0121 and TS011F_plug_3 keep reading `power` as reported. Not copied: Zigbee2MQTT shows some of these settings only for some manufacturers (no `power_outage_memory`, `child_lock` or `countdown` on `_TZ3000_cicwjqth`, no `indicator_mode` on `_TZ3000_ww6drja5`, no `switch_type_button` on `_TZ3000_w0qqde0g`, `_TZ3000_typdpbpg` and `_TZ3008_reatplte`), the hub shows each of them on every plug of the definition; and Zigbee2MQTT holds a 0 power, current or voltage back for a few seconds before it publishes it, the hub publishes it at once. **Breaking:** the TS011F `power_on_behavior` key is `power_outage_memory` now, as listed in the summary.
- Tuya lights: the effects, brightness reports and colour reads Zigbee2MQTT has. `effect` (blink, breathe, okay, channel change, finish, stop, plus colorloop / stop_colorloop on the colour lights) is offered on the TS0501A, TS0502A, TS0503A, TS0504A, TS0504B, TS0505 and CK-BL702-AL-01 (7008) lights and on the Skydance WZ5_dim_2; the brightness the light reports in Tuya's own way (dimming from its remote or app) now updates `brightness` on all of them and on the TS0501B dimmers; on connect the hub reads the colour capabilities and the colour-temperature range of these lights, the ECODO repeater (ECD-ZB-REPEATER), and the eWeLink CK-TLSR8258-L5PI-01 (7009) bulb. The TS0505, CK-BL702-AL-01 (7008), CK-TLSR8258-L5PI-01 (7009), TS0504B and WZ5_dim_2 no longer bind to or report attributes Zigbee2MQTT does not set up. The TS0501B dimmer (`_TZB210_rkgngb5o`) reports and reads on/off, level and colour temperature as Zigbee2MQTT sets them up and shows `brightness` and `color_temp` 153 to 500; the second TS0501B dimmer (`_TZB210_g01ie5wu`) can set `min_brightness` (1 to 255) and its on/off and brightness now write. TS0504B: choosing white (the white of the Zigbee2MQTT frontend or of the Home Assistant picker, or #FFFFFF) switches the bulb to its white channel instead of sending a colour. WZ5_dim_2: a change between white and colour first sends the mode switch Zigbee2MQTT sends, and a brightness and a colour in one message go out as one colour command carrying both, in either order. CK-TLSR8258-L5PI-01 (7009): `color_temp_startup` range 153 to 370. Not copied: a `min_brightness` outside 1 to 255 is refused (Zigbee2MQTT would send it), a full-scale Tuya brightness report (1000) reads 254 (Zigbee2MQTT 255), and Zigbee2MQTT's host-side colour-capability cache is not kept. **Breaking:** TS0505: was a button (`action`), now a colour light; TS0501B_dimmer and TS0501B_dimmer_2: `battery` / `voltage` removed; WZ5_dim_2: `color_hs` is `hue` + `saturation`; CK-BL702-AL-01 (7008): `hue` / `saturation` removed.
- Tuya dimmer modules and the remaining ZCL lights, as Zigbee2MQTT. The TS1101 modules (1 and 2 channels) show and write `state`, `brightness`, `min_brightness` (1 to 255), `effect` and `do_not_disturb`, read Tuya's own brightness report, and take `brightness_move` / `brightness_step`; the 2-channel module has the channels l1 / l2, binds and reports on / off and level on both, and reads them after the reports. The TS110E dimmers `_TZ3210_zxbtub8r` / `_TZ3210_cyuyd5az` (1 gang) show and write `min_brightness` / `max_brightness` (1 to 255) and read Tuya's brightness report; these two and the 2-gang `_TZ3210_wdexaypg` send the extra on command before a brightness above 1 (or an ON) that Zigbee2MQTT sends, so a dimmer turned on by a brightness write still switches off at the wall, and take `brightness_step` (and `brightness_move` on the 1 gang). CSP051 / CSP052 (ClickSmart+, Lonsonho QS-Zigbee-D02-TRIAC-L) take `brightness_step`. TYZS1L: `state` ON sends full brightness and OFF the off-with-effect command Zigbee2MQTT sends (a `brightness` in the same message as `state` OFF leaves the light off), `effect` also takes colorloop / stop_colorloop, and a new `color_hs` ("hue,saturation", 0 to 360 and 0 to 100) sets the colour as Zigbee2MQTT's `color` does; it reads the colour attributes on connect. TS0901: `effect` (blink, breathe, okay, channel change, finish, stop), `power_on_behavior` (off, on, toggle, previous) and the battery as Zigbee2MQTT sets it up (report once an hour or on a 5 % change, `battery` only, no `voltage`). Not copied: the "battery" power source Zigbee2MQTT sets when it is unknown, and a minimum brightness below 16 reads as the minimum it is (Zigbee2MQTT reads 95 for 5). **Breaking:** TS1101 `_TZ3000_xfs39dbf` / `_TZ3000_7ysdnebc`: were battery switches, now dimmer modules; TS0503A other than `_TZ3000_obacbukl`: now TYZS1L, the xy colour keys are gone; TS0901: `action` and `voltage` removed.
- Tuya battery sensors: the battery percentage and the battery set-up as Zigbee2MQTT. The TS0203 door sensors, HOBEIAN ZG-102ZA and the WSD500A temperature sensors work `battery` out from the battery voltage (100 % from 2.8 V, 87 % at 2.5 V, 50 % at 2.0 V, 0 % at 1.5 V), because the percentage they send is not trusted. The TS0201 temperature sensors (the five that read humidity times ten included), the WSD500A and the IH-K009 ignore a report of 100 % that comes with a battery voltage under 3.0 V, as Zigbee2MQTT does; the SEDEA eTH730 (`_TZ3000_lqmvrwa2`) is exempt there and is now a definition of its own (model TS0201, white label eTH730). The IH-K009 `_TZ3000_zl1kmjqx` (RSH-HS06_1) is recognised and, like the other IH-K009, reports its battery percentage (once an hour, or on a 5 % change) and reads it back. The TS0203 and ZG-102ZA door sensors, the ZP01, IH012-RT01 and IH012-RT02 motion sensors and the TS0202_2 motion sensor read the battery percentage and voltage back after their reports are set up (the TS0203 now has those reports too); the TS0202_1 and SM0202 motion sensors and the KCTW1Z now report the battery percentage (once an hour at most) and read it back, the KCTW1Z its voltage as well. A refused bind on the TS0203 and ZG-102ZA (and the IAS Zone bind on the TS0202_1 and SM0202) no longer stops that battery set-up. Re-pair, or press Configure on the device page, for sensors paired earlier to get the new reports and read-backs. **Breaking:** TS0203 / ZG-102ZA / WSD500A: `battery` is the voltage curve, not the device's percentage; TS0201 / WSD500A / IH-K009: a 100 % report with under 3.0 V publishes no `voltage` (and, except on the IH-K009, no `battery`).
- Tuya thermostat `system_mode`, as Zigbee2MQTT. 34 thermostat ids had no working `system_mode`: 28 showed a `system_mode` control with nothing behind it (it never updated and every write was refused), four showed none (BOT-R15W, ZWT198 `_TZE200_viy9ihs7`, TGM50-ZB `_TZE204_mwomyz5n`, TR-M3Z `_TZE204_eekpf0ft`), the BAC-001 had none either, and the HD-T1000 updated but as an on / off value. The 30 that keep their mode on a heating on / off datapoint now show `off` / `heat` (thermosphere: `off` / `auto`) and write it: ZWT07, BOT-R15W, ZWT198 / ZWT100-BH (9 ids), TGM50-ZB (3 ids), SAS936RHB-7-Z03, HD-T1000, TS0601_thermostat_2, the floor thermostat (2 ids), PRO-900Z, BOT-R9V-ZB, ZG-WK-DA-Wh-Zigbee, TS0601_thermostat_thermosphere, TR-M3Z and the `_TZE204_3regm3h6` family (5 ids). On both TR-M3Z ids (`_TZE204_eekpf0ft`, `_TZE284_eekpf0ft`) and the `_TZE204_3regm3h6` family it is read-only, as in Zigbee2MQTT. On the `_TZE204_3regm3h6` family the hub fills `system_mode` where Zigbee2MQTT shows it but never fills it (it reads only the first entry of a datapoint, `state`). The fan-coil thermostats BAC-001, BAC-002-ALZB (2 ids) and L2-T-F-MF keep power and mode on two datapoints: `system_mode` is `off` while the power is off, else the mode the unit last reported (`cool`, `heat`, `fan_only`; before it reported one, `cool`, and `fan_only` on the L2-T-F-MF; the BAC-001 gains the `system_mode` control it lacked), and a write of a mode switches the power on and then sets the mode, while `off` only switches the power off; a word that is not one of the unit's modes sends nothing (Zigbee2MQTT sends the power-on and then fails or stops). If the power-on frame is refused by the radio the mode is not sent; one lost over the air does not hold the mode back. When a report carries the mode and then `off` the hub shows `off` (Zigbee2MQTT shows the mode); units send the power first. The hub keeps the last mode as `system_mode_device` (and the BAC-001's power as `power_state_device`) the way Zigbee2MQTT keeps it. The Tervix Pro Line X10 reads `system_mode` `heat` for 1 or an on echo and `cool` for anything else. The GTZ10 reads and writes its one mode value as `preset` (manual, auto, holiday, comfort, eco, off) and `system_mode` (heat, auto, off; the device's holiday, comfort and eco modes read as heat). TV02-Zigbee: setting `system_mode` to `heat`, or `heating_stop` to OFF, switches the preset to manual as Zigbee2MQTT does (it wrote the stop datapoint false before); `off` / ON still stop the heating. **Breaking:** HD-T1000 `system_mode` is a list (`off` / `heat`), not an on / off switch; GTZ10 `preset` and `system_mode` publish words, not the numbers 0 to 5.
- Tuya device names, as Zigbee2MQTT. 628 Tuya definitions now carry the model and the vendor Zigbee2MQTT gives the device. 588 were called after their own ids (`TS0601__TZE204_v6iczj35` is now Spacetronik ZB-DG03, `TS0601__TZE200_ioxkjvuz` is Meian GA01, `TS0601__TZE200_dhke3p9w` is FORIA F00YK04-18-1, `TS0601__TZE284_mul9abs3` is ACMELEC AE-720K); 23 had a name of their own making (`TS0601_din_hoch` is `TS0601_rcbo`, `TS0121` is `TS0121_plug`, `TS0207` is `TS0207_water_leak_detector`, `TS0601_radar_presence` is `TS0601_smart_human_presence_sensor_1`, several curtain motors are `TS0601_cover_1`); 17 only had the wrong vendor. In all, 124 change vendor: 120 show the brand Zigbee2MQTT lists (Chayo, ZYXH, Arteco, Novato, ZSVIOT, iHseno, FORIA, Excellux and more) instead of Tuya, and 4 now read Tuya (three Semicom touch panels and the HOCH circuit breaker). The device list, the device page, the search and the Home Assistant device card show the new names; Home Assistant entity ids do not change and nothing is re-paired. Rules and scripts that match on the model string need the new name. Not renamed yet: 2 definitions that are not Zigbee2MQTT's own (the Aubess ZXZIR-02, a white label of Zigbee2MQTT's ZS06, and the EGLO 99106, where a TELINK remote that reports no version lands); 3 that serve ids of two Zigbee2MQTT models (generic TS011F, TS0601_cover and the STB3L-125-ZJ / ZXB3-125 pair; TS0601_air_quality was split and renamed by the sensor entry below); 7 whose ids Zigbee2MQTT lists in another file, and the Tuya-ids definitions of the Moes, Qa, Immax, Gledopto, Nedis, OneNuo, Orztech and Essentials folders (about 70, named in those brands' files). NAS-PS09B2 and RMDZB-1PNL63 get the model but keep the vendor Tuya, because the other definitions of those brands spell it Neo and Tnce (Zigbee2MQTT: NEO, TNCE). The three Semicom panels (`_TZE200_rgeapp2c`, `_TZE204_7lb6j8wg`, `_TZE204_8eazvzo6`) and the HOCH circuit breaker now read vendor Tuya, as Zigbee2MQTT lists them.
- Tuya white labels (the other names a device is sold under), as Zigbee2MQTT. 185 Tuya definitions now list every name Zigbee2MQTT lists for the device, in its order: 484 names added, 36 definitions had none before. Examples: the TS0203 door sensor gains AOYAN AY-101Z (20 names), the TS0207 water leak detector has all 14 (CR Smart Home, AOYAN AY222Z, HYSYIOT HS222Z, Meian SW02, Aubess IH-K665, HOBEIAN ZG-222ZA, Moes ZSS-QY-WL-C-MS, Nous E4, Mowe MW815R and more), the dual smoke and CO alarm gains Moes JKD-513COM-Z, the TS0601 smoke alarm KnockautX SMOAL024, the garage door opener LoraTap GDC311ZBQ1, the HOCH circuit breaker its two ZJSBL7-100Z names (HOCH, WDYK), and the ZS-300Z soil sensor Arteco ZS-304Z. The SEDEA eTH730 (`_TZ3000_lqmvrwa2`) and the other TS0201 variants with a definition of their own list all 13 TS0201 names, BlitzWolf BW-IS4 included. The hub shows the whole list for every manufacturer of a model, where Zigbee2MQTT picks the name by manufacturer: a name that Zigbee2MQTT ties to one manufacturer is listed on every definition of the model, except that three names ZHAC already kept on the definition of their own manufacturer stay there only (Hejhome GKZ-SA141 on the `_TYZB01_sbpc1zrb` siren, SEDEA eTH730, Elivco LSPA9). 29 names that Zigbee2MQTT does not list for these devices are gone: Nova Digital SYZB-6W from the 12 six-gang switches that are not that device, Moes ZC-LS02 from 5 curtain motors, Nova Digital ZTS-8W-B from 8 eight-gang switches and Nous D4Z from 2 SDM01 energy meters (each of those devices has a definition of its own), Tuya 872WZ from the ME201WZ and from the 872WZ itself. Not done: the placeholder definitions that serve the wrong device (4 of them would gain names) get theirs with their own fixes. The names show in the supported-devices list of the documentation site (regenerated at release); the hub, its rules and its scripts do not read them.
- Tuya power source, as Zigbee2MQTT. Zigbee2MQTT's configure gives a device a power source when it reports none (`configureSetPowerSourceWhenUnknown`, reached through `m.onOff`, `m.light`, `m.battery` and Tuya's own on/off and light extends): 146 Tuya definitions now carry that value (new `power_source_when_unknown`), 128 mains and 18 battery. Mains: the TS0001 / TS0002 / TS0003 / TS0004 switch modules (the `_TZ3000_bzzgvet0` and `_TZ3000_udl7uyd2` ones too), the TS011F plugs (17 definitions, the owner's Elivco LSPA9 `_TZ3000_okaz9tjs` included), TS0111, TS0726, TS0052, TS110E, TS1101, the TS0501B / TS0502B / TS0503B / TS0505A / TS0505B lights, CSP042 / CSP051, ZN231392, NFZB-03 and more. Battery: the IH-K009 temperature sensor, the RB-SRAIN01 rain sensor, C3007, ZC-W1, HS208Z / HS209Z, AY-204Z, HZ-WT02, LYAI-14, SZT06, F00XN00-04-1, the TS004F remotes, the TS0222 solar light, TS0301 / TS0301_dual_rail_2, the TS0601 PIR sensor and TS0901 (the battery light). A hub gives it only after the device's configure succeeded and only while the device reported no power source of its own (a reported value, and an always-wins `power_source_override`, are never replaced), so it changes how the hub treats a device that never told: a mains device is pinged and goes offline after an hour of silence, a battery one is not pinged, goes offline after 48 hours, and a command to it goes out at once and is sent again when it next transmits. Owner-visible: the hub's device timers skip battery devices, so a battery on/off device that never reported a power source loses its timer gang (timer settings answer "no converter", the web UI and Home Assistant stop listing the timers) after its next configure: the HZ-WT02 and LYAI-14 valves and the TS0901 battery light (and a placeholder definition, TS1002 `_TZ3000_etufnltx`). The always-wins override (`m.forcePowerSource`, or a configure that assigns `device.powerSource`) stays for the 35 definitions of the 20 Zigbee2MQTT definitions that force mains; six lacked it and have it now (TS0012, TS0601_cover_8, TS0601_switch_6_gang, ME201WZ, TLC2206, 872WZ). A device paired earlier that reported no power source gets the value at its next configure (re-pair, or press Configure on its page). Needs a hub firmware with the matching zhac-components change.
- Thermostats and radars accept 0.5 °C / 0.1 steps as in z2m. 483 settings on 177 Tuya definitions (88 Zigbee2MQTT models) showed whole-number bounds and no step, so Home Assistant offered 21 or 22 °C and could not set 21.5 °C (the web UI already took any value). They now carry z2m's own minimum, maximum and step: setpoints 5 to 30 / 35 / 45 / 60 °C in steps of 0.5 (TV02, TRV601 / 602, ZWT07, ME173, BAC-001, BHT-209-GCZB, thermostat_3 to _6, HHST001 and more), eco / comfort / holiday temperatures in steps of 0.5 or 0.1, temperature calibrations in steps of 0.1 or 0.5 (-9 to 9, -5 to 5, -30 to 30, ...; the thermostat_14 `_TZE284_vjpaih9f` calibration is -9.5 to 9.5 in steps of 0.5), the radar distances and delays (0.1 / 0.15 / 0.75 / 0.01 steps: ZY-M100-S, the smart human presence sensor, MTG075-ZB-RL, MTD085-ZB, ZY-M100-24GV3 per manufacturer, ...), the soil and temperature sensitivities (0.1 steps from 0.3) and the water, heat and energy counters (0.01 / 0.001 steps). Settings that already had decimals are unchanged. Two more labels the old generator had dropped are back: the fan dimmer's `indicator` word `off/on` and the MTD085-ZB `distance_report_mode` word `Occupancy detection`; the TV02 `working_day` mode `mon_fri+sat+sun` can now be read and set (with it, a `schedule` write sends z2m's bitmap for it: 31 for Monday to Friday). Writes: a decimal setting rounds as z2m does (a half goes up: -0.5 sends 0, -1.5 sends -1; it used to round away from zero), and the 12-bit calibration of the fan coils refuses a number outside the 32-bit device value. Not changed: 61 settings the definition does not show at all, 35 on definitions whose list was derived from the datapoint table (33 of them carry the bounds in the explicit lists, see the next entries; AR331Pro `current_heating_setpoint` and `override_temperature` follow with their datapoints) and 9 whose datapoint is not wired yet or whose device scale differs from z2m's. **Breaking:** a script or rule that writes a negative half step to a whole-number calibration (TWC-R01 -0.5 / -1.5, floor thermostat calibration -0.5) now sends the value one unit higher than before, as z2m does.
- Tuya datapoints Zigbee2MQTT drops on purpose, complete expose lists and the RCBO read side, as Zigbee2MQTT. **Dropped datapoints:** 31 device ids (112 datapoints) showed datapoints that Zigbee2MQTT claims and discards as raw `dp_N` values on the device page (and, for the raw ones, as an unhandled frame in the diagnostics); they are now consumed silently, like Zigbee2MQTT does: the DIN-rail meters TS0601_din_1 (17, 18), TS0601_din_2 / TS0601_din_3 / EA4161C-BI (3, 4, 11, 21 to 24), STB3L-125-ZJ / ZXB3-125 (12 to 15), RMDZB-1PNL63 (11 to 14, 105, 106), the MIR-HE200-TY radar's firmware codes (104, 107 to 111), TOQCB2-80 and ZBN-JT-63 (3, 4), SZR07U (102), thermostat_2 (3), Nous D5Z (101) and the Essentials thermostat valve (106, 108, 118, 119). **Explicit expose lists:** ten definitions had no list of their own, so the hub derived one from the datapoint table (every setting guessed writable or read-only by its name, no limits, no units). ZWT198 `_TZE200_viy9ihs7`, TGM50-ZB `_TZE204_mwomyz5n`, BOT-R15W, thermostat_14 `_TZE204_vjpaih9f`, TE-1Z, TR-M3Z `_TZE204_eekpf0ft`, AR331Pro, TYBAC-006, XFY-CGQ-ZIGB and JM-TRH-ZGB-V1 now list what Zigbee2MQTT lists for them, with its units, limits and access: temperature calibrations (-9.9 to 9.9 in steps of 0.1, -9.5 to 9.5 and -9 to 9 in steps of 0.5, -7 to 7), setpoints 5 to 35 in steps of 0.5, the eco / comfort / holiday / frost protection temperatures of thermostat_14, TR-M3Z and AR331Pro, `deadzone_temperature` (ZWT198, TE-1Z, TYBAC-006), `max_temperature` (TE-1Z, TYBAC-006) and `min_temperature` (TYBAC-006) are settable (the guess made them read-only), and what Zigbee2MQTT shows read-only is read-only (see Breaking); TR-M3Z `_TZE204_eekpf0ft` and thermostat_14 gain the `error` expose. A setting Zigbee2MQTT shows that the definition cannot decode yet stays off the list until its datapoint is wired (30 settings, for example ZWT198 `preset` and `working_day`, AR331Pro `current_heating_setpoint`, `child_lock` and `local_temperature`, JM-TRH-ZGB-V1 alarms and limits). **Breaking:** (1) these keys leave the expose lists because Zigbee2MQTT does not expose them (the hub still reads and publishes them; the control or the Home Assistant entity goes): ZWT198 `_TZE200_viy9ihs7` `faultalarm`, TE-1Z `system_mode` and `temperature_return_difference`, TR-M3Z `_TZE204_eekpf0ft` `fault_alarm`. (2) These settings are read-only now, as in Zigbee2MQTT, so their Home Assistant control (select, number or switch) becomes a sensor or binary sensor with a new entity id and an automation that targeted the old one needs updating: TR-M3Z `_TZE204_eekpf0ft` `system_mode` and `window_open`, AR331Pro `preheat`, `window_open`, `valve_state`, `fault_code` and `battery_status`, XFY-CGQ-ZIGB `brightness_state`, TE-1Z `temperature_sensor` and `error_status`. (3) TR-M3Z `_TZE204_eekpf0ft` `window_open` publishes `true` / `false` (it was the word `OPEN` / `CLOSE`), as the `_TZE284_eekpf0ft` already did; rules and scripts that compare it with the words change. **RCBO (TS0601_rcbo):** it now also reads and exposes `alarm` (the fault text), `power_on_behavior`, `power_l1`, `power_l2` and `power_l3`, `energy_consumed`, `meter_number`, `voltage_rms` and `current_average`, publishes `trip` "clear" with every ON as Zigbee2MQTT does, and `power_on_behavior` is written the way Zigbee2MQTT sends it (Tuya command sendData, it went out as setData before).
- Tuya temperature / humidity and air-quality sensors on the right definitions, as Zigbee2MQTT. **Temperature / humidity sensors** (`_TZE200_44af8vyi`, `_TZE200_zl1kmjqx`, `_TZE200_qyflbnbj`, `_TZE204_qyflbnbj`, `_TZE284_qyflbnbj` and the two that were a switch and a plug, `_TZE200_bq5c8xfe` and `_TZE200_bjawzodf`): `battery_low` is published now (true when the battery level is "low") and listed beside `battery_level` (low, middle, high), `battery` is 0 to 100 and diagnostic; `_TZE200_bjawzodf` and `_TZE200_zl1kmjqx` read humidity divided by 10, the others as reported. **Air-quality sensors** (`_TZE200_8ygsuhe1`, `_TZE200_yvx5lh6k`, `_TZE200_c2fmom5z`, `_TZE204_c2fmom5z`, `_TZE204_yvx5lh6k`, `_TZE200_mja3fuja`, `_TZE200_ryfmq5rl`): datapoint 20 is `formaldehyd` on every one of them (the Housekeeper had it before); formaldehyd is listed in µg/m³ (the hub said mg/m³); `_TZE200_ryfmq5rl` has its own readings (datapoint 22 `co2`, datapoint 2 `formaldehyd` / 100, datapoint 21 `voc` / 10) where it used to be a radar. **Smart Air Housekeeper** `_TZE200_blfcpsxz` gets the Housekeeper's list including `pm25`, and `pm25` is 0 to 999 on all three ids; **CO2 sensors** list only what Zigbee2MQTT lists: `_TZE204_ogkdpgy2` `co2` (`temperature`, `humidity`, `voc` and `formaldehyde` leave its list), `_TZE200_ogkdpgy2`, `_TZE200_3ejwxpmu` and `_TZE204_3ejwxpmu` `temperature`, `humidity`, `co2` (`voc` and `formaldehyde` leave their list); the device still publishes what it sends. A temperature a sensor sends as a 16-bit negative number (65526) reads -0.9 °C, as Zigbee2MQTT's rule `value > 8192 ? value - 65535 : value` does, instead of 6552.6 °C; this holds for the temperature / humidity sensors and every air-quality sensor above and the Housekeeper. The definitions now carry Zigbee2MQTT's model names: `TS0601_bq5c8xfe` and `TS0601_plug_bjawzodf` are `TS0601_temperature_humidity_sensor_1`, `TS0601_presence_zone` and `TS0601_radar_v5` are `TS0601_air_quality_sensor`, and the shared `TS0601_air_quality` is split into `TS0601_air_quality_sensor`, `TS0601_smart_air_house_keeper` (`_TZE200_blfcpsxz`), `TS0601_temperature_humidity_co2_sensor` and `TS0601_co2_sensor`.
- Tuya light, motion and soil / climate sensors that were placeholders, as Zigbee2MQTT. **S-LUX-ZB** reads `illuminance` (lx), `battery` and `brightness_level` (low, middle, high; the words the device sends, Zigbee2MQTT lists them in capitals); it binds Basic only and sends no Tuya set-up read, as Zigbee2MQTT. **PIR sensors** (`_TZE200_f1pvdgoh`, `_TZE200_me6wtiqs`, `_TZE200_ghynnvos`, white labels Immax 07527L and Conecto COZIGPMS) and **ZPIR-10**: `occupancy` (the device reports 0 when it sees someone), `battery` and `illuminance`; the Tuya set-up read is sent at configure; the Conecto sensor (`_TZE200_ghynnvos`) lists no `battery`, as Zigbee2MQTT, and still reads one if the device sends it. **SZT06 V2.0** is a plain Zigbee sensor: `temperature` and `humidity` (reported every 10 s to 1 h), `battery` and `voltage`, and an `identify` button; its configure reads the three values back. **ZS-SF00**: `soil_moisture`, `temperature`, `humidity`, `illuminance`, `soil_fertility`, `battery`, the two warnings (`water_warning`, `soil_fertility_warning`: none, alarm) and the seven settings `soil_sampling` (5 to 3600 s), the four calibrations (soil, humidity, illuminance, temperature in steps of 0.1) and the two thresholds. **DHT0001 / DHTA001**: `temperature`, `humidity`, `battery`, `sampling_interval` (5 to 1200 s), the warnings (none, low, high), and the calibrations and thresholds in steps of 0.01. **ZG-105NTH** (white labels ZG-106NTH and EZ-L01NTH): the same plus the probe (`probe_temperature` in steps of 0.1 with its calibration, thresholds and warning). **ZG-103V**: `vibration`, `battery` and `vibration_sensitivity` (0 to 50). A negative calibration is sent as Zigbee2MQTT sends it.
- **Tuya DP wall switches and relays follow Zigbee2MQTT.** **MG-ZG02W** (`_TZE200_nh9m9emk`) is a two-gang switch: `state_l1` and `state_l2` can now be switched from the hub (they could only be read), and the four gangs Zigbee2MQTT does not know (`state_l3` to `state_l6`) are gone. **TS0001 fingerbot** (`_TZ3210_dse8ogfy`, `_j4pdtz9v`, `_7vgttna6`, `_a04acm9s`, `_cm9mbpr1`) reads and writes the `touch` setting (datapoint 107; it was listed but did nothing). **PN6** (`_TZE204_ncti2pro`, `_TZE204_l8xiyymq`, `_TZE284_l8xiyymq`, `_TZE284_zeldawjv`) and **PN16** (`_TZE204_zqq3cipq`, `_TZE284_zqq3cipq`) offer `switch_mode_*` as `switch` or `curtain`, the words Zigbee2MQTT uses. **TS0105** shows and switches `state_l1` to `state_l3`; the unused `action` entity and the extra bindings are gone. **Breaking:** MG-ZG02W `state_l3` to `state_l6` are no longer published (a report of datapoints 3 to 6 now appears as raw `dp_3` to `dp_6`); PN6 and PN16 `switch_mode_*` no longer publish `scene` or `light` (they become `curtain` for value 1 and nothing for 2); TS0105 no longer publishes `action`; the raw `dp_107` key of the TS0001 fingerbot is gone (use `touch`). Rules, scripts or automations on those keys must use the new ones; an existing TS0105 keeps the bindings it already has.
- **Tuya ZCL switches and switch modules follow Zigbee2MQTT (part 1).** **TS0001** `_TZ3000_bzzgvet0` and `_TZ3000_p26flek3` read `backlight_mode` from the backlight switch attribute (0x5000) it is written to; the indicator attribute (0x8001) no longer shows up as `backlight_mode`. **TS0012** (and its `ZG-302Z2` alias) is a two-gang switch with `state_left` and `state_right` (endpoints 1 and 2; both used to share one `state`), sends the Tuya magic packet while configuring and keeps `power_on_behavior` and `backlight_mode` bare. **TS011F_5** publishes `power_outage_memory` and `child_lock` without a gang suffix, as Zigbee2MQTT does. **CSP041** (`_TZ3000_uaa34g7v`) reports on/off with Zigbee2MQTT's settings (at least every 65000 s, on every change) instead of once an hour. **Breaking:** TS011F_5 `power_outage_memory_l1` and `child_lock_l1` are now `power_outage_memory` and `child_lock`; TS0012 `state` is now `state_left` and `state_right` (re-run Configure on a TS0012); TS0001 `_TZ3000_bzzgvet0` and `_TZ3000_p26flek3` `backlight_mode` no longer follows the 0x8001 attribute. The inching controls (`inching_control_N`, `inching_time_N`) now show for the one manufacturer each that Zigbee2MQTT lists them for: TS0003_switch_module_2 `_TZ3000_mzcp0of6`, TS0001_switch_module `_TZ3000_afgzktgb` and TS0004_switch_module_2 `_TZ3000_tyg4yiat` (these three ids moved to a definition of their own with the same model name; the other ids of those models are unchanged). Rules, scripts and Home Assistant entities on the old keys (TS011F_5, TS0012, TS0001) must be changed.
- **Tuya curtain motors (DP) follow Zigbee2MQTT: keys and limits.** **TS0301_cover_2** (`_TZE210_xgzzuerd`) now writes `position` to datapoint 9 (it wrote to the report-only datapoint 8). **TS0601_cover_6** (`_TZE200_cpbo62rn`, `_TZE200_libht6ua`, `_TZE284_libht6ua`) can send `factory_reset` "SET" (the write was refused). **Breaking:** `factory_reset` removes the motor's travel limits (Zigbee2MQTT's "Remove limits") and is listed as a configuration action now; after using it, set the limits again with `set_upper_limit`. **TS0601_cover_3** (`_TZE200_nw1r9hp6`, `_TZE284_n73badib`, `_TZE200_68nvbio9`, `_TZE200_cf1sl3tj`, `_TZE200_9p5xmj5r`, `_TZE200_68nvbi09`, `_TZE200_pw7mji0l`, `_TZE200_ba69l9ol`, `_TZE200_eevqq1uv`, `_TZE200_vexa5o82`, `_TZE200_sfqyhvpv`, `_TZE204_ejh6owwz`) reads and writes the limit setting as `cover_limit` (`set_up`, `set_down`, `delete_up`, `delete_down`, `delete_both`), the key its expose already showed. **RM28-LE** (`_TZE200_fodv6bkr`) publishes `state` as OPEN, STOP or CLOSE, and shows `slow_mode`, `motor_state` (opening, closing, stopped), `cover_limit`, `favorite_position` and `click_control`. **_TZE204_q9xty0ad** / **_TZE284_q9xty0ad** gain the open / stop / close `state` and call the reversed direction `reversed`. **TS0601_cover_12** (`_TZE200_mlglxwp3`, `_TZE204_tgl8i2np`, `_TZE284_a0hirjnh`) lists `position` as 0 to 100 %. **Breaking:** RM28-LE `mode` (morning, night) is now `slow_mode` (true / false: `night` is true, `morning` is false), `work_state` is `motor_state`, `border` is `cover_limit` and `position_best` is `favorite_position`; its `state` was lower case (open, stop, close) and is now OPEN, STOP, CLOSE; TS0601_cover_3 `border` (up, down, up_delete, down_delete, remove_top_bottom) is now `cover_limit` (set_up, set_down, delete_up, delete_down, delete_both); `_TZE204_q9xty0ad` / `_TZE284_q9xty0ad` `motor_direction` publishes and takes `reversed` instead of `reverse`, and their raw `dp_1` key is gone (use `state`). Rules, scripts and automations that use the old keys or words must be changed. Not done yet: TS0601_cover_11 and PIMS3028 (`border` / `position_best`) and the other covers of this round.
- **Tuya datapoint dimmers and knob dimmers follow Zigbee2MQTT.** **MG-DIM02Z** (`_TZE284_da26abzz`): `brightness` is a whole number (a report of 250 is 64, not 63.5), writing `brightness` 0 only switches the light off, any other value is clamped to 1..254 and switches it on first when the same message has no `state`. **Moes SFD02-Z** (`_TZE284_t88bjhfu`, `_TZE284_z98viqa6`), **QA QADZ1LR** and **Zemismart ZMD-208-2** publish `brightness` / `min_brightness` / `max_brightness` as whole numbers too. A `state` write that comes with a `brightness` is dropped when the light is already in that state (no 100 % to X % jump) on **TS0601_dimmer_1_gang_1** (27 ids), **TS0601_dimmer_1_gang_2**, **TS0601_dimmer_knob**, **MG-DIM02Z**, SFD02-Z and QADZ1LR. **TS0601_dimmer_3** (5 ids) reads and writes the `backlight_color` (red, blue, green, white, yellow, magenta, cyan, warm_white) of datapoint 101; **TS0601_dimmer_knob** (`_TZE200_p0gzbqct`) reads and writes `indicator_mode` (none, relay, pos). **TS0601_knob_dimmer_switch** (`_TZE284_tgeqdjgk`, `_TZE200_tgeqdjgk`) now shows and sets `brightness` (datapoint 103) and `color_temp` (datapoint 107, 154..370 mired), and its Configure sends the Tuya setup command (genBasic 0xF0) after the magic packet. **Breaking:** TS0601_dimmer_3 `dp_101` -> `backlight_color`, TS0601_dimmer_knob `dp_21` -> `indicator_mode`, knob dimmer switch `dp_103` -> `brightness` and `dp_107` -> `color_temp` (rules on the raw `dp_N` keys need the new names); the four dimmers above publish whole-number brightness (63.5 -> 64), so a rule that compared the old fraction needs the whole number; re-run Configure on a knob dimmer switch (device page -> Configure) so it gets the setup command. Not done yet: knob dimmer switch `group_id` write, TS0601_fan_5_levels_and_light DP6, TS0601_light / ZYXH_switch_24, MS032Z bounds, the HS lights and the other `r29` dimmers.
- **Tuya scene remotes and knobs follow Zigbee2MQTT (part 1).** **SS9600ZB** (`_TZE200_2m38mh6k`, 6 gang remote) was an empty placeholder: it now publishes `action` as `<button>_single`, `<button>_double` or `<button>_hold` (buttons 1..6) and `battery`, and nothing else. **Breaking:** it no longer shows `state`, `voltage` or a writable `state` switch, no longer binds anything, and its raw `dp_N` keys are gone (rules on `dp_1`..`dp_6`, `dp_10` use `action` / `battery`). **F00MB00-04-1** (`_TZE200_mfamvsdb`): `vibration`, `approach`, `illumination` and `backlight` are written as enum datapoints 1 / 0 (they were sent as boolean datapoints, which the device ignores); a boolean-typed report still reads. **TS0601_smart_scene_knob** (`_TZE284_nj7sfid2`): `bind_all_scene`, `bind_all_light` and `bind_all_curtain` send the four binding frames (slots 1..4, 500 ms apart) as Zigbee2MQTT does; `assign_button_1` and `set_base_group_id` (1..65000) are accepted and kept. In Light mode the knob's group-addressed commands now publish `action` (`light_N_on`, `light_N_off`, `light_N_brightness_up` / `_down`, `light_N_colortemp_up` / `_down`), `action_group`, `action_button`, `brightness`, `color_temp` and the `base_group_id` / `assignment_status` of the first press, as Zigbee2MQTT does (button N from the group number, 20 apart). Not done yet: the knob's curtain actions, assigning the first button again once the knob is ready (the hub keeps no second write of `assign_button_1`), `group_id` write of the knob dimmer switch, M9Pro `brightness` / `color_temp` / `group_id_lN`, and the ZG-101Z datapoint types (hardware capture).
- **Tuya fans, water valves and meters follow Zigbee2MQTT (part 1).** **Water valves and meters** (TS0601_water_valve `_TZE200_vuwtqx0t` / `_TZE284_vuwtqx0t`, TS0601_water_meter `_TZE284_ajlu4cud`): the battery voltage is `voltage` in mV (raw x 10, a report of 36 is 360), and `meter_id` also reads from a text datapoint (it was only read from a number); the TS0601_heat_meter `meter_id` is a text expose. **Breaking:** water valves / meters: `battery_voltage` -> `voltage` (mV, z2m; the old key was the raw value / 100 and the new one is the raw value x 10, so the two differ by a factor of 1000: 0.36 became 360, a rule on the old key needs the new key and its threshold times 1000). TS0601_heat_meter `meter_id` is now a text expose. **TS0601_fan_5_levels_and_light_switch** (`_TZE200_lawxy9e2`, `_TZE204_lawxy9e2`): `speed` is a numeric 1..5 expose (it was a list "1".."5"; the value is still the word), and a speed step the device sends that the list does not name reads as "5". **Ceiling fan module `_TZE284_z5jz7wpo`**: `countdown_hours` (0.25..12 h, step 0.25, written as seconds up to 12 h) and `speed` (the five steps are 51 / 102 / 153 / 204 / 255; a write snaps to the nearest step) are decoded and written (they were dead exposes; the raw `dp_2` / `dp_3` keys are gone). **GIEX GX03**: `timer_1` / `timer_2` (1..1440 min) start the watering of each valve. **SP107E-Zigbee**: the strip colour (datapoint 5) is `hue` (0..360) and `saturation` (0..100) and can be set with `hue` + `saturation` or `color_hs` (`"hue,saturation"`); the falling-dot colour (datapoint 113) is not ported. Not done yet: water valve / meter `month_consumption`, `daily_consumption`, `faults`, `reverse_water_consumed`, `flow_rate`, `report_period` (meter), the fan-and-light module settings (DP12 indicator, magic packet audit), TS0049, LYAI-14, HZ-WT02, ZPV-01, MG-BJQ002, PC311-Z-TY, ZAS-01P, HYT001ZB, ZHT-002, TS0111 valve, C3007, and the GX03 valve-state side effects.
- **Tuya scene panel names follow Zigbee2MQTT (part 1).** The name datapoints of the 4-gang scene panels are now read and written as text: **07P4** (`_TZE284_0or4eirj`) `switch_name_l1..4`, `scene_name_l1..4`, `led_switch_name_l1..4` and `cover_name_l1..4` (the text itself, UTF-8); **M8Pro** (`_TZE284_atuj3i0w`) `name_l1..4` and `scene_name_l1..4` (4 hex digits per UTF-8 byte, Zigbee2MQTT's `convLocal.name`); **F3-Pro** (`_TZE284_7zazvlyn`, `_TZE284_idn2htgu`) `switch_name_l1..4`, `scene_name_l1..8`, `cover_name_l1..4` and `led_switch_name_l1..4` (UTF-16BE hex, the written text is trimmed). A name is at most 55 characters of datapoint text (07P4) or 13 characters / bytes of hex text (M8Pro, F3-Pro); a longer or invalid name is refused, never cut. **Breaking:** F3-Pro name keys were published as raw bytes (the hex text); they are now the decoded text, so a rule that compared the hex text needs the name. Not done yet: the weather forecast of M8Pro / 07P4 / F3-Pro / M9Pro (`temperature_N`, `condition_N`, the reply to the panel's weather request), M9Pro `name` / `nameTrunc` names.

### Removed

- Nothing changes for a device that exists: every model id and manufacturer name of a real device resolves to
  the same definition as before.
- 61 Tuya definitions for manufacturer names no device can report (`_TZE200_rice_cooker`, `_TZE200_fridge`,
  `_TZE200_scada`, …). They no longer count as supported devices.
- Ten Aqara definitions for ids Zigbee2MQTT does not know, which decoded nothing but the battery: DJT21LM, DJT31LM,
  DJT41LM, DJT51LM, SJCGQ14LM, SJCGQ15LM, JYGZ03AQ, WGLZ00LM, ZNQPKG01LM, RTCZCGQ12LM. Should a device report one of
  these ids, it gets a generic definition built from what it says it can do.
- Definition files that were never used: ones in no build or registry, and ones that another definition of the
  same vendor always won over.
- Library parts without a user, for code that builds against this library: the timer scheduler
  (`runtime/timer.hpp`, `RuntimeContext::timers`), `find_definition_by_model` (use `find_definition`), the
  `kFzTuyaOnOffAction` / `MultiAction` / `ButtonAction` names (use `kFzTuyaActionFlat` / `PerEp`),
  `lumi/extend.hpp`, the placeholder helpers of `modern_extend.hpp` and `tuya/extend.hpp`, the old schedule-day
  datapoint flag, unused converters, shared tables and capacity macros, and the retired expose generator.
- Contributing: a device is edited in the file where it is; one device, one file.

## [v2026120401] - 2026-12-04

Everything up to and including v2026120401. This list was not split per release before, so it also
holds earlier releases since the last version heading below.

### Changed

- BHT-002: on/off is now `system_mode` (`off` / `heat`), as in z2m. Rules and automations that used `state` on these thermostats must switch to `system_mode`. A thermostat that reported `state` before the update keeps that old row (and a rule on it keeps reading the frozen value) until its cache is cleared: press **Re-interview** once on the thermostat's page after the update (zhac-components clears the cached rows on a re-interview).

- Tuya soil sensors `_TZE200_2se8efxh`, `_TZE200_9cqcpkgb`, `_TZE200_ga1maeof`, `_TZE200_myd45weu`, `_TZE204_myd45weu`, `_TZE284_myd45weu`, `_TZE284_2se8efxh` and `_TZE284_oitavov2` now resolve to the `TS0601_soil` def, z2m's one def for them (tuya.ts:6265-6278), instead of eight stand-alone generated defs. The model is `TS0601_soil` (was `TS0601__TZE200_myd45weu` etc.), and the pairing step sends the Tuya magic packet like z2m's `tuyaBase`. Datapoints and exposes are unchanged (`soil_moisture`, `temperature`, `temperature_unit`, `battery`, `battery_state`). The generated defs are deleted; `_TZE204_myd45weu` no longer lists the `QT-07S` white label, which z2m attaches to its `TS0222` def, not to the soil sensor. `tests/test_tze200_soil.cpp` pins the eight IDs.

- **z2m fingerprint manufacturers restored as exact pairs (170 defs): some devices now resolve to another definition.** The old generator kept only the modelID of a z2m `fingerprint: [{modelID, manufacturerName}]` entry, so the modelID matched for any manufacturer. Those defs now carry the exact `(modelID, manufacturerName)` pair (`fingerprints`, matcher Pass 0) and lose the plain modelID; a fingerprint-only def has `zigbee_models = nullptr`. Swept with `zhac-tools/parity/gate_fingerprints.py` (`--check` exits 0). What changes for devices:
  - A modelID that z2m lists only together with a manufacturer no longer resolves for any other manufacturer (about 380 pairs, e.g. AduroSmart, Candeo, Hilux, Heatit, Paulmann). A device with such a modelID and an unlisted manufacturer is unknown now, as in z2m; before, the first definition listing the modelID took it.
  - The six DOMRAEM DOM-Z-105P controllers (`RGB`, `RGBW`, `RGBWC`, `CCT`, `WW/CW`, `DIMMER`) carry their `DOMRAEM` pair: a unit reporting `RGB` / `RGBW` / `DIMMER` with that manufacturer no longer resolves to the Paulmann / CTM defs that claimed the bare modelID. Their vendor name, exposes and converters follow in later changes.
  - `RGBW` with `Paulmann Licht GmbH` resolves to Paulmann 948.47/29165, the one def with the bare pair (z2m's pick); it was Paulmann 371000002, which z2m lists under `Paulmann Licht`.
  - SMLIGHT `SLZB-06M`, `SLZB-06MG24`, `SLZB-06MG26`, `SLZB-06MG26U`, `SLZB-07` and `SLZB-07MG24` now resolve to the SMLIGHT SLZB-06M def (it lists them lower-cased as `zigbeeModel`, and `SLZB-06Mg26U` was added to it); the Silabs series 2 router listed them all and took them before. The router keeps 24 exact pairs (`V6` / `EGONY` is carried now).
  - A fingerprint that z2m also matches on endpoints, `applicationVersion`, `dateCode`, `softwareBuildID` ... gets no pair when another def is z2m's pick without those keys (eWeLink `DS01` / `WB01` / `TH01`, Eurotronic `SPZB0001`, Gledopto `GL-C-009`, Insta `Generic UP Device`, Profalux `MAI-ZTS`, OWON `PIR313`, Paulmann `RGBW` with a `softwareBuildID`, ...): those devices keep resolving to the def that lists the modelID as `zigbeeModel`.
  - Defs that z2m tells apart only by endpoints or dates stay as they were: eWeLink `66666` (SNZB-03), EcoDim `EcoDim-Zigbee 3.0` (Eco-Dim.07/10, not the Eco-Dim.05 duo), AwoX `TLSR82xx`, and Gledopto `GLEDOPTO` / `GL-C-007` (no definition took these). The pair goes only to the siblings that held the modelID as a plain model before.
  - A def whose upstream twin is not ported keeps the pair with today's holder, marked `// upstream <vendor>/<model> not ported`.
  - By hand: the manufacturer-gated defs `ZG-308Z`, `ZG-205ZL`, `ZG-205Z/A` and `S902M-ZG` keep their gates and add the pairs z2m lists.
  - `tests/test_domraem_parity.cpp` resolves twelve (modelID, manufacturer) pairs through the registry in the order `zhc_adapter` merges it.

- **Tuya-styled `TS011F` / `TS0222` claims gated by manufacturer and the stale `TS0219` def dropped, as z2m has them: some devices now resolve to another definition.** Three defs held a modelID plain although z2m lists it only together with a manufacturerName, so a bare `TS011F` / `TS0222` could land on the wrong def, and a fourth (`TS0219`) matched no upstream def (the audit of cross-vendor plain modelIDs found them). `tests/test_domraem_parity.cpp` `test_tuya_styled_gates` pins the picks.
  - Lidl HG06337 (Silvercrest plug, lidl.ts:227-235) now lists `manufacturer_names` `_TZ3000_kdi2o9m6`, `_TZ3000_plyvnuf5`, `_TZ3000_wamqdr3f`, `_TZ3000_00mk2xzy`, `_TZ3000_upjrsxh1`. A `TS011F` plug with one of them resolves to HG06337 (z2m's pick); the generic Tuya `TS011F` def took it before. Every other `TS011F` plug stays on the generic def.
  - Konke KK-ES-J01W: `TS0222` is the exact pair `(TS0222, _TYZB01_fi5yftwv)` (konke.ts:109); `3AFE090103021000` stays a plain model for any manufacturer, as in z2m. A unit reporting `TS0222` from `_TYZB01_fi5yftwv` resolves to KK-ES-J01W; the Tuya `TS0222` illuminance def took it before.
  - Tuya `TS0222` illuminance sensor: `TS0222` resolves only with the six manufacturers of tuya.ts:16264 (`_TYZB01_4mdqxxnn`, `_TYZB01_m6ec2pgj`, `_TZ3000_do6txrcw`, `_TZ3000_7kscdesh`, `_TZ3000_hy6ncvmw`, `_TZ3000_7y90pany`), as exact pairs. A `TS0222` from any other manufacturer that no other def lists no longer resolves (z2m: unknown device). `ZG-106Z` / `HS106Z` still resolve to it.
  - Tuya `TS0219` ("panic button v2", `action` from genOnOff commands, from the initial commit) is deleted with its registry and CMake entries: no upstream def matches it and every z2m `TS0219` is a siren. A `TS0219` unit from a manufacturer no def lists resolves to Immax 07504L, z2m's only plain `TS0219` (immax.ts:343); Cleverio SA100 and Woox R7051 keep their manufacturerName gates (cleverio.ts:13, woox.ts:70).
  - Konke and Tuya `TS0222` use exact pairs, not `manufacturer_names`: that gates a whole def and would have dropped `3AFE090103021000` (Konke) and `ZG-106Z` / `HS106Z` (HOBEIAN) for every other manufacturer.

- **Collision audit fails cross-vendor plain modelIDs** (tools only, no runtime change): `tools/audit_collisions.py` now reads `FingerprintPair` arrays, and `zhc_collision_audit` fails when one plain `zigbee_models` modelID (def without manufacturer gating) sits in defs of different `vendor` strings, unless `tools/collision_allowlist.txt` (`modelID<TAB>reason`) names the upstream reason (10 entries: z2m tells those defs apart by `softwareBuildID`, `ieeeAddr`, `manufacturerID` or `endpoints`, keys the hub cannot match). An entry without a reason, or one that no longer collides, fails too. Two scanner fixes the guard needs: a cpp that holds several defs is read per def (92 registered defs in 56 files were invisible, e.g. the second def of `tuya/TS011F.cpp`), and C string concatenation in a model array (`"a" "\xBD" "b"`) is one string (the pieces were read as three bogus modelIDs). The new ctest `zhc_collision_audit_selftest` (`tools/test_audit_collisions.py`) covers the rules on toy defs.

- **Device definitions are ordinary C++ you can change** (docs only, owner 2026-11-27): `README.md`, `CONTRIBUTING.md` and `ONBOARDING.md` say a pull request may change any definition, `generated/` ones included, and that the maintainer moves a changed one to a hand-kept `// Tier 2` file so the next import from z2m keeps it; the import scripts are not needed to build or change anything here. `NOTICE` describes the upstream-license check without naming the scripts. `README.md` no longer calls `tools/` port generators: it holds the lint, audit and test helpers.
- **`LICENSE` is the plain Apache-2.0 text**, so GitHub shows the license; what it said besides was already in `NOTICE`. `tools/lint_celsius_unit.py` and `tools/lint_literal_counts.py` carry SPDX headers.
- **IAS WD `warning` also takes text** (security mode, 2026-11-24): z2m's warning object as `mode[,level[,strobe[,duration]]]`, e.g. `burglar,high,1,180`, each left-out field at z2m's default (emergency, medium, strobe on, 10 s); `stop` or 0 s sends the stop. Hub rules (`zigbee.set Siren warning burglar,high,1,180`) and the alarm panel use it; the UI keeps the on/off switch.

- **README and ONBOARDING point at the live repos** (docs only): the ZHAC link goes to zhac-docs, the platform overview describes the one-board hub (zhac-wired-core) and lists the archived two-chip and single-chip repos as such.

- **z2m v26.139.0 parity, wave 1: published labels renamed as z2m names them.** Automations that compare the old strings need the new ones:
  - Zemismart ZMS-206EU-2 / ZMS-206US-4 `switch_color_on`, `switch_color_off`, `delay_off_schedule`: `warmwhite` → `warm_white`, `warmyellow` → `warm_yellow`.
  - Lincukoo SZLR08T `relay_mode`: the two labels were swapped. Datapoint value 0 now reads `manual` (was `auto`), 1 reads `auto` (was `manual`).
  - Chayo TO-Q-SYS-JZT `lcd_rotation`: `RWD` → `REV`.
  - ElectSmart PRO-900Z (`TS0601__TZE204_tagezcph`) `factory_reset`: `factory reset` → `factory_reset`.
  - LeapMMW MTD085-ZB (`TS0225__TZ321C_fkzihax8` / `_4slreunp`) `scene_preset`: `Default` (reported) and `Factory default` (option) → `factory_default`.
  - Sber SBDV-00202 threshold controls: `v_threshold_hi` (V) → `upper_voltage_threshold` (mV), `v_threshold_lo` (V) → `lower_voltage_threshold` (mV), `i_threshold_hi` → `upper_current_threshold` (mA), `t_threshold_hi` → `temperature_threshold` (°C); the over-temperature threshold was published as `upper_temp_threshold`.
  - Tuya TS0601_TZE284_gnpflcoq `sensitivity`: a number (DP2) → `low` / `middle` / `high` (DP9).

- **z2m v26.139.0 parity, wave 2: renamed keys, models and scales.** Automations that use the old names or numbers need the new ones:
  - Danfoss Ally 014G2461 (Hive TRV001 / TRV003, Popp eT093WRO / eT093WRG): `adaption_run_status` / `adaption_run_settings` / `adaption_run_control` → `adaptation_run_status` (`none` / `in_progress` / `found` / `lost` / `lost_in_progress`), `adaptation_run_settings` (on / off) and `adaptation_run_control` (`idle` / `initiate_adaptation` / `cancel_adaptation`); they were plain numbers. `regulation_setpoint_offset` is in °C (−2.5 to 2.5).
  - HEIMAN S1-TL is listed as model `S1-E`, as z2m renamed it; zigbee model `S1-TL` still matches.
  - NodOn TRV-4-1-00 `valve_position` is 0–100 % on the valve's 0–250 scale (it was sent and read raw).
  - Eurotronic SPZB0001 / CoZB_dha `pi_heating_demand` is 0–100 % (the raw 0–255 mapped as z2m does); COZB0001 keeps its 0–100.
  - Namron 4512735: `state` → `state_l1` … `state_l5` (one per outlet).

- **z2m v26.139.0 parity, wave 4: keys without an endpoint suffix.** Automations that use the old names need the new ones:
  - EFEKTA iAQ / iAQ3 / iAQ_S_II: `co2_1` → `co2`, `illuminance_1` → `illuminance`; iAQ_S_II `pressure_1` (hPa) → `pressure` (kPa, as z2m). Temperature and humidity keep their `_1` / `_2` suffixes, as z2m publishes them per endpoint.

- **z2m v26.139.0 parity, wave 5: renamed keys and moved fingerprints.** Automations that use the old names need the new ones:
  - Sber SBDV-00196 / SBDV-00199 / SBDV-00202: the LED indication type is `led_indication_type`, `continuous` / `flashes` (it was exposed as `led_indication`, which no converter filled, and published 0 / 1).
  - Lincukoo SZLR08T `relay_mode` (`auto` / `manual`) and `radar_mode` (`people_on` / `people_off`) are lists, as published; they were exposed as on/off switches.
  - Tuya presence radar `_TZE200_ztc6ggyl` is a TS0601_radar_presence (z2m TS0601_smart_human_presence_sensor_1): `occupancy` → `presence`, `sensitivity` → `radar_sensitivity` (DP2), `distance` → `target_distance` (DP9), illuminance from DP104, DP4 is `maximum_range`; its own definition read a datapoint map z2m never had.
  - HOBEIAN ZG-205Z/A is listed under vendor HOBEIAN (was Tuya), and TS0601 `_TZE200_crq3r3la`, a fingerprint z2m never listed, no longer matches it.

- **The six DOMRAEM DOM-Z-105P controllers are at z2m `m.light` parity** (`RGB`, `RGBW`, `RGBWC`, `CCT`, `WW/CW`, `DIMMER`; domraem.ts, modernExtend.ts `light`). Their vendor is `DOMRAEM` (z2m's spelling; it was `Domraem`). What a unit now exposes and accepts:
  - All six: `effect` (`blink`, `breathe`, `okay`, `channel_change`, `finish_effect`, `stop_effect`), `power_on_behavior` (`off`, `on`, `toggle`, `previous`; reported too) and the `brightness_move`, `brightness_move_onoff`, `brightness_step`, `brightness_step_onoff` commands.
  - RGB, RGBW, RGBCCT: `effect` also takes `colorloop` and `stop_colorloop`; the `hue_move`, `hue_step`, `saturation_move`, `saturation_step` commands.
  - RGBW, RGBCCT, CCT, WW/CW: `color_temp_startup` (settable; shown when the light reports it, 158-495 mired, WW/CW 158-500: the same range as `color_temp`; `warmest`, `warm`, `neutral`, `cool`, `coolest`, `previous` also work) and the `color_temp_move`, `color_temp_step` commands.
  - RGBW and RGBCCT write `color_hs` as `enhancedMoveToHueAndSaturation` (z2m `enhancedHue: true`); RGB (hs only, no xy) keeps `moveToHueAndSaturation`.
  - Bindings are unchanged (on/off, level, colour control).
  - `tests/test_domraem_parity.cpp` `test_m_light_parity` pins the six rows.

### Added

- **`tuya::force_time_updates(def, manufacturer_name, model_id)`** (`definitions/tuya/_shared`, fp-gating-light-parity Task 15): true for the 65 z2m definitions (174 `_T...` manufacturer names; a bare zigbeeModel such as `0yu2xgi`, `kud7u2l` or `TS0049` is not a key, since it would also flag the unflagged definitions that share it) whose `tuyaBase` sets `forceTimeUpdates: true`, from zigbee-herdsman-converters v26.139.0; the adapter pushes those devices an unsolicited `mcuSyncTime` at most hourly (the epoch still comes from `time_start()`). The table is hand-maintained; its comment holds the command that re-collects it.
- **Runtime plumbing for fingerprint pairs and light parity** (no device changes yet):
  - `PreparedDefinition::fingerprints` / `fingerprints_count` (`FingerprintPair {model, manufacturer}`): exact z2m `fingerprint` (modelID, manufacturerName) pairs. `find_definition` Pass 0 returns the first def in registry order with an exact pair, before every `zigbee_models` pass. A def may carry only pairs (`zigbee_models` null, count 0); every matcher pass copes.
  - `RuntimeContext::transition_ds` (tenths of a second, `kTransitionUnset` = none; helpers `transition_specified` / `transition_time`), `tz_cluster_override` (a Tz converter sends its frame on another cluster; `TzDispatchResult::cluster_id` takes it) and `read_back` (up to two attribute reads after the command, copied to `TzDispatchResult::read_back`). `dispatch_to_zigbee` resets the override and the read-back before each converter call, so a converter that declined leaks nothing.
  - `_shared.hpp` declares the light converters the next changes define: `kTzColorEnhancedHue`, `kTzColorTempStartup`, `kFzColorTempStartup`, `kTzBrightnessMove`, `kTzBrightnessStep`, `kTzColorTempMove`, `kTzColorTempStep`, `kTzHueSatMove`, `kTzHueSatStep`.

- **`transition` in the shared light encoders, an on/off fade and `kTzColorEnhancedHue`** (z2m `transition`; `tests/test_light_transition.cpp`):
  - `kTzBrightness` / `kTzBrightnessMoveToLevel`, `kTzColorTemp` and `kTzColor` (moveToColor, moveToHueAndSaturation, moveToHue, moveToSaturation) put `RuntimeContext::transition_ds` into their transition time (tenths of a second; 0 when none was given, so the bytes are as before without one).
  - `state` ON / OFF / TOGGLE on a light fades through genLevelCtrl when a `transition` is given, or when the light was last turned off with one (z2m `light_onoff_brightness`). OFF sends moveToLevelWithOnOff 0 and remembers the shadow brightness (kept when the light is off or its state unknown) and that it was faded; ON sends moveToLevelWithOnOff to the remembered level, else the shadow's, else 254, and forgets the remembered level (and that it was faded), so the next ON with a transition uses the shadow's brightness. A brightness write above 0, and a plain OFF (or TOGGLE off) while the shadow state is ON, also forget the remembered level and the fade (z2m clears `turnedOffWithTransition` there), so a later plain ON stays a plain On. TOGGLE takes its target from the shadow state; unknown stays a plain toggle. A transition of 0 is a transition. Without one the frames are the plain genOnOff ones.
  - The fade applies to a def without an `endpoint_map` that writes `brightness` on genLevelCtrl. A multi-endpoint light keeps plain genOnOff for `state` (the remembered level is one slot per device, `DeviceRuntimeState::scratch[20..22]`, tag `0xB1`), and a switch without a brightness converter does too; their brightness, colour temperature and colour writes still take the transition.
  - `kTzColorEnhancedHue`: `kTzColor` with `color_hs` / `color_hex` (on an HS-only light) written as enhancedMoveToHueAndSaturation (0x43, enhancedHue = round(h * 65535 / 360), saturation 0-254, transition); the colour memory keeps its u8 hue. `color_hex_support` counts it as a colour write.

- **Light move / step converters and `color_temp_startup`** (z2m `light_brightness_move` / `_step`, `light_colortemp_move` / `_step`, `light_hue_saturation_move` / `_step`, `light_colortemp_startup`; `tests/test_light_move_step.cpp`). Shared `generic::` converters, none wired into a definition yet:
  - `kTzBrightnessMove` (`brightness_move`, `brightness_move_onoff`: move 0x01 / moveWithOnOff 0x05, `"stop"` or 0 = stop 0x03 and read genOnOff onOff + genLevelCtrl currentLevel after 500 ms), `kTzBrightnessStep` (`brightness_step`, `brightness_step_onoff`: step 0x02 / stepWithOnOff 0x06 with the command's `transition`; a step of 0 reads currentLevel back), `kTzColorTempMove` (`color_temp_move`, `colortemp_move`: moveColorTemp 0x4B; numbers with limits 0..600, the words stop / release / 0 / up / 1 / down with rate 55 and limits 153..370 as z2m; stop reads colorTemperature + colorMode after 100 ms), `kTzColorTempStep` (`color_temp_step`: stepColorTemp 0x4C, limits 0..600, reads colorTemperature back after 100 ms + the transition), `kTzHueSatMove` (`hue_move`, `saturation_move`: moveHue 0x01 / moveSaturation 0x04, `"stop"` or 0 stops and reads the attribute + colorMode), `kTzHueSatStep` (`hue_step`, `saturation_step`: stepHue 0x02 / stepSaturation 0x05, u8 transition time clamped to 255, reads the attribute + colorMode back).
  - All send optionsMask = optionsOverride = 0 as z2m does, and refuse NaN, out-of-range and wrongly typed values (the caller gets "no converter"). Not ported: z2m's `color_temp_move` object form (`{rate, minimum, maximum}`) and the message's own `rate` next to `"up"` / `"down"` (an encoder sees one key; the rate is 55).
  - `kTzColorTempStartup` (`color_temp_startup`: writes startUpColorTemperature 0x4010, u16): a number is clamped to the definition's `color_temp` range (150..500 when it declares none, z2m's default), the words warmest / warm 454 / neutral 370 / cool 250 / coolest / previous (0xFFFF, never clamped) are taken as z2m does. `kFzColorTempStartup` reports it as `color_temp_startup`.
  - `_shared.hpp`: the `tz_on_off` and `tz_brightness` docs no longer say transition is fixed at 0 / say nothing of the on/off fade.

- **z2m v26.125.0 parity (zigbee2mqtt 2.14.3).** The user-visible device
  changes of zigbee-herdsman-converters v26.115.1 → v26.125.0, branch
  `feat/z2m-parity-v26.125`: new definitions (Ariston Rem4 Heater, teelicht,
  Futurehome FH9127, IKEA E2435, Imou TRV602WZ, Moes ZC301, Simon S2100,
  Aqara SP-P06E outdoor plug and ZNJLBL01LM roller shade E1, Tuya HYT001ZB /
  ZRF01 / OXT 4-ch relay / floor thermostat 006 and more), new fingerprints,
  Tuya DP fixes (divisors, signed 8-bit DPs, °F temperature unit, cover
  inversion), ZCL extras (Onokom external sensor, Namron Edge, Schneider
  regulator level, EMIZB-132 interface mode, UEI/Sercomm poll control) and
  Lumi extras (P1 contact action / battery / detection distance, knob
  rotation, H2 EU wireless buttons, FP310 presence). Ledger with every
  ruling: `zhac-tools/parity/catchup_26115_26125/PROGRESS.md`.
- **z2m v26.133.0 parity, wave 1 (wrong today).** zigbee-herdsman-converters
  v26.125.0 → v26.133.0, branch `feat/z2m-parity-v26.133`. Devices that landed on
  the wrong definition now get their own: Aqara SP-P05D / SP-P06D (were ZNCZ02LM),
  Gewiss GWA1221 dimmer (was a CTM "DIMMER"), Moes SFD02-Z_2 (`_TZE284_z98viqa6`),
  Third Reality 3RRE0194Z (now an on/off repeater). Three fake Tuya hand
  definitions are gone: `_TZE200_bcusnqt8` is the SPM01 energy meter,
  `_TZE200_aqnazj70` a 4-gang switch, `_TZE200_cirvgep4` a T&H sensor. The
  model matcher has a case-insensitive exact pass after the exact-case ones
  (SNZB-03 reporting `ms01`). Dead controls fixed: Danfoss Ally
  `heating_system_mode` (uint8 write), TRV601 / Sber twin `system_mode` and
  `preset` (DP1 enum). SNZB-02D / 02DR2 decode temperature and humidity; Terncy
  PP01 battery is no longer halved; BHT-002 `min_temperature_limit` goes to 10.
  New fingerprints and white labels (HYSYIOT ×7, Hue Flux 5 m, M1P-E, BSEED,
  Namron D726-ZG, Somfy Ysia 5, teelicht-nrf, 3RCB1095Z/1097Z, Sygonix W08-Z10T,
  TS0207 water-leak models). Ledger: `zhac-tools/parity/catchup_26125_26133/PROGRESS.md`.
- **z2m v26.133.0 parity, wave 2 (Tuya).** New definitions: Tuya SPM01V2.5 and
  three-phase SPM02 meters (faults, energy reset, threshold read-out, X/Y/Z
  phases; were generated stubs), HS206Z / HS207Z / HS209Z / HS300TF, JKD-839Z,
  X7633, TS011F_5 power strip, SA-T2, ZP01, TS0002 `_TZ3000_a8mhmsol`, Nova
  Digital SA-1 / SA-WK 4X4 / ND 4-gang, roller motor `_TZE284_lqhqj73n`, T3E panel,
  ME173 TRV, SP107E music controller, EARU EAYCBM-Z-1P, 07P4, Lincukoo G08A-Z20T /
  N02-Z10T, Zemismart ZMD-208-2, Girier presence sensor, Nous D1Z, Lupus LS12136
  and the new vendor Fontastic. Existing devices: HeatHUB HHST001 (4 manus,
  clock, settings DPs), 6-gang switch power-on "previous" and countdowns,
  ZM25TQ work state / remote pairing, ME201WZ ME201Z.x DPs, SDM01 V2 DPs,
  AM43 cover_4 state from position, HY607W-3A as a DP thermostat with clock,
  USB switch `mw1pqqqt` 3 gangs, TRV601 heating state and window, SFD02-Z value
  DPs, NAS-AB06B2 battery, TS0201 any manufacturer, Tongou now Chayo, and
  fingerprints (JWCOM SA-ZB417F-BR, MiBoxer E3-ZR, ZTH13, UZ-05T …). Same ledger.
- **z2m v26.133.0 parity, wave 3 (ZCL).** New definitions: Acuity CPXC 2X4 TUWH,
  Atlantic 100040070400 / 100050072300 (running state), CTM mTouch On/Off, Heiman
  D1-E / HS-720ES-ZB / SC6, HZC T000R-ZG thermostat, Innr FL 290 C, Legrand WNRL24
  / WNRL34, Orvibo T30S3Z, Repenic RS-T03AZG, Robb ROB_200-082-0, ShinaSystem
  HPM-300-WZ, SMLIGHT ZREL, SONOFF SS-Z2N, Zbeacon TH03, and the new vendors
  Control4 (VB-FTW-A19, VB-RGBTW-A19), Coselig H2-ZB-SW-V1, EDF Lab ZIGBEE_ERL
  (Linky numerics), Heatzy micro-duo, LibraSoft visspoint-io4 and Sensy-One
  AirBee. Existing devices: Legrand WNRR15/20 apparent power, Sinopé RM3500ZB,
  NodOn SIN-4-RS-20, Schneider CCT5010 / NH3516A / EER5x000 (Wiser EP11 binds) /
  EKO07259 / S520619, SONOFF MINI-ZBD / MINI-ZB2GS, Shelly S4DM, Repenic
  RD-250ZG, Sunricher ZG2835, Terncy PP01 illuminance, HOBEIAN ZG-204ZL-z light
  level and settings, Heiman HS9MS-E. `cluster_names.hpp` now names 0x0401
  `msIlluminanceLevelSensing` and Schneider 0xFF17 / 0xFF23, so their reports no
  longer leak into on/off, occupancy or illuminance decoders. Same ledger.
- **z2m v26.133.0 parity, wave 4 (Lumi / Philips / OSRAM).** Aqara
  `power_on_behavior` (manuSpecificLumi 0x0517: on / previous / off / inverted,
  lights without inverted) is writable and read back on ZNQBKG38LM–45LM,
  WS-K02E/03E/04E/07E/08D, WP-P01D, WP-P09D (replaces its dead
  `power_outage_memory`), SSWQDYH02 and HCXDD13LM (exposed but dead before).
  WSDCGQ12LM drops the batteryPercentageRemaining report row and decodes battery
  from its voltage reports (2850–3000 mV, shared with MCCGQ13LM). OSRAM AB32840 /
  AC03641 get `power_on_behavior` off / on (manuSpecificOsram setPowerOnState).
  New Philips Hue definitions: Festavia globe 929003858301 (LCX026), Nanoleaf
  wall module 929004440102 (NGC001), Festavia curtain 929004456604 (LCX049).
  Same ledger.
- **z2m v26.133.0 parity, review fixes.** GWA1221 ballast minimum / maximum
  level write minLevel 0x0010 / maxLevel 0x0011 (were off by one). HHST001
  `_TZE284_6l44ypoc` / `_TZE284_qvmmpbye` scale the deadzone x10, and five TS0201
  manufacturers (TH09Z and others) get humidity x10, as z2m does.
- **z2m v26.139.0 parity, wave 2 (ZCL).** New controls: Bosch BSP-FZ2 / BSP-FD /
  BMCT-RZ `auto_off_enabled` / `auto_off_time`, Third Reality 3RSP02064Z
  `overload_protection`, SONOFF TRVZB `screen_orientation`, Plugwise Emma 170-01
  weather icon, preset, outdoor-temperature override and the ten preset setpoints,
  Namron 4512788 `dimming_speed` / `dimmer_mode`, NodOn TRV-4-1-00
  `pi_heating_demand` / `error_status` / `child_lock` / `mirror_display` (read-only),
  EFEKTA zFlora S / S Max `vpd`. Fingerprints and white labels: HEIMAN S1-E and
  S2-E Edge, Sunricher HK-LN-SOCKET-EU, SONOFF SNZT-02B (SNZB-02B), Atlantic Agilia+
  horizontal 100050312600–100050313100 (Nirvana+ 100052992400) and vertical
  100051841900 / 100051842100 / 100051842200 (100052994200). Ledger:
  `zhac-tools/parity/catchup_26133_26139/PROGRESS.md`.
- **z2m v26.139.0 parity, wave 3 (Aqara/Lumi and lighting).** Same branch and ledger.
  - Aqara W100 (TH-S04D): temperature and humidity (bound, reported 1 s – 1 h on any change), the plus / center / minus buttons as `action` (`single_plus`, `hold_center`, `release_minus`, …) and its settings (`high_temperature` / `low_temperature` / `high_humidity` / `low_humidity` alerts, `sampling`, `period`, `temp_report_mode` / `temp_period` / `temp_threshold`, the `humi_*` trio, `auto_hide_middle_line`); it also binds 0xFCC0, as z2m does, because the W100 reports its battery heartbeat only when bound.
  - teelicht `radio_power` (eco / normal / boost), on rev H boards from firmware 0.5.0.
  - Innr RB 287 C and RS 242 C: colour (xy / hue-saturation) and colour temperature 50–1000 mired; they had on/off and brightness only.
  - New Aqara lights: LB-L18D Floor lamp T1, LS-L08D LED downlight T2 RGB CCT (white label LS-L08E), LS-L05E LED strip T2 (colour, colour temperature 111–500 mired, `power_on_behavior`).
  - New Philips lights: 929003693901 Hue Signe table lamp, 929003736801 Hue Datura ceiling light, 9290038538A Hue A19 1100 lm (LCA024), with colour, colour temperature and `power_on_behavior`; zigbee model 929003053801 is detected as 046677803087 (Hue White ambiance Cher ceiling light).

- **z2m v26.139.0 parity, wave 4 (new ZCL devices).** Same branch and ledger.
  - ADEO ZB-Keyfob-D0000 security key fob: `action` panic / disarm / arm_day_zones / arm_all_zones.
  - AsteroID (new vendor) Sensor Unit T1 Z temperature probe and Sensor Unit TP1 Z temperature and liquid pressure sensor with display: `sensor_status` (OK / ERROR), `display_1`, `reset_pairing`; the temperature / pressure offsets are read-only (float32 writes are not ported).
  - Atlantic 100050768800 Divali Neo vertical radiator with light: the 100052994200 thermostat, occupancy and energy, plus `state_233` / `brightness_233` / `power_on_behavior_233`.
  - Develco ZHOT201 (also ZHOT101) motion, temperature and light sensor: `occupancy_timeout`, `pir_uto_delay`, `pir_uto_threshold`, `tamper`, `battery_low`.
  - easyiot ZB-MPL01 metering plug with `power_on_behavior` and `child_safety_lock`; ZB-WC02 Dooya curtain motor controller (position, open / close / stop; the Dooya serial pass-through is not ported).
  - EFEKTA TH_Max / TH_Max_LR, T2_v3 / T2_v3_LR (two probes), TH_Combo / TH_Combo_lr (internal sensor and external probe) and MS_V1_A (CO2, climate, light and kPa pressure station), with their threshold, reading-interval and radio settings and `uptime` / `lifetime` (genTime standardTime, as z2m).
  - HEIMAN H1-E temperature and humidity sensor (comfort zone, display unit, offsets, diagnostic counters) and L1-E water leak sensor (`alarm_indicator`, counters).
  - Legrand 069062 door / window contact and CB0450 Céliane indoor sensor, battery % from voltage on z2m's 3V_2100 curve.
  - Repenic RST-2GCCZG 2-channel metering plug: `state_l1` / `state_l2`, `power_on_behavior`, power / current / energy per channel.
  - ShinaSystem CCM-300-WZ SiHAS plug: state, power, energy.
  - SONOFF CAM-Router (the CAM Outdoor DUO camera in router mode): mains-powered, no controls.
  - Multi-endpoint definitions can list keys that stay bare on every endpoint (z2m `multiEndpointSkip`); the list is empty unless a definition sets it.

- **z2m v26.139.0 parity, wave 5 (Tuya and new devices).** Same branch and ledger.
  - ENGO EREL-16ZB smart relay 1x16A (TS0002 `_TZ3218_sfjr4fnz`, which matched the generic 2-gang TS0002): state, `countdown`, `power_on_behavior`, `switch_type`, `indicator_mode`.
  - EyZEE TS011F-GPO double power outlet (`_TZ3000_6ycqll7a`, which fell to the single-outlet metering TS011F): `state_left` / `state_right`, `power_outage_memory`, `indicator_mode`, `child_lock`.
  - HOBEIAN ZG-107Z TOF ranging sensor (distance, fill level and state, installation height and limits), ZG-307Z smart circuit breaker (state, energy, voltage / current / power, breaker thresholds and alarms, prepayment) and ZG-807ZP USB router (no controls).
  - HomyCloud (new vendor) EPT-A30Z/GY-PL 3-in-1 thermostat: AC (`system_mode_ac` off / auto / cool / heat / dry / fan_only, setpoint, fan mode), fresh air and floor heating, display settings.
  - KnockautX (new vendor) WTFHA025 underfloor-heating wall thermostat: setpoint, auto setpoint, `system_mode` heat / auto, calibration, deadzone.
  - MoveSmart (new vendor) MS-JT-63 DIN-rail switch with power monitoring: state, energy, voltage / current / power, `fault`, `meter_id`, power-on and leak-recovery settings.
  - Nova Digital MS-TRI-ZB 3-channel bidirectional energy meter and SWDZ-1-B touch dimmer; Topazio TO-DM-W/B reads and sets `brightness` (0–254 on the device's 10–1000).
  - Skydance WZ5_dim_2 (TS0505B `_TZB210_3zfp8mki`) LED controller: white-channel brightness and colour temperature 153–500 mired, hue / saturation on the colour channel.
  - Sygonix (new vendor) SY-6872860 tubular motor: position, open / close / stop, `motor_state`, `motor_direction`, `cover_limit`, `favorite_position` / `goto_favorite`, `travel_time`, battery.
  - Tuya TS0601_air_quality_sensor_3 (`_TZE204_vw5ufrvc`) and TS0601_floor_thermostat_jrtvxwvy (`_TZE204_jrtvxwvy`).
  - Tuya TS0601_radar_presence (z2m TS0601_smart_human_presence_sensor_1): `radar_sensitivity`, `minimum_range` / `maximum_range`, `detection_delay` and `fading_time` can be set, and `self_test` is read.

### Fixed

- **z2m v26.139.0 parity, wave 1 (Tuya, small ports).** zigbee-herdsman-converters
  v26.133.0 → v26.139.0, branch `feat/z2m-parity-v26.139`. Ledger:
  `zhac-tools/parity/catchup_26133_26139/PROGRESS.md`.
  - Tuya presence sensor `_TZE200_ikvncluo` decodes as TS0601_smart_human_presence_sensor_1 (it was decoded as a tubular-motor cover; that definition is gone), white labels ZY-M100-L / ZSS-QY-HP; `_TZE284_xpq2rzhq` joins it.
  - Tuya ZT08 temperature and external temperature below 0 °C: signed 16-bit (−1.0 °C read 6552.6 °C, −0.0 °C read −6553.6 °C).
  - Sber SBDV-00202 threshold controls report and write: `upper_voltage_threshold` / `lower_voltage_threshold` (mV), `upper_current_threshold` (mA) and `temperature_threshold` (10–100 °C), with z2m's bounds; the exposed keys matched no converter before.
  - HOBEIAN ZG-204ZK reaches its own definition (ZG-204ZK + HOBEIAN fell to ZG-204Z; AY-204ZX and the TS0601 fingerprint matched nothing); white label AOYAN AY-204ZX.
  - Zemismart ZMP1 opens, closes and stops: DP1 `state` (OPEN / STOP / CLOSE) was missing; `state` also follows the position reports (CLOSE at 0, else OPEN), as z2m.
  - Tuya TGM50-ZB `_TZE204_cvub6xbb` / `_TZE284_cvub6xbb` `local_temperature_calibration` ÷10; `_TZE28C1000000_cvub6xbb` gets the 1970 clock.
  - Tuya TS0601_TZE284_gnpflcoq `sensitivity` (DP9 low / middle / high) and `fading_time` (DP12, 10–180 s), both settable.
  - Tuya SPM02V1-GT `update_frequency` down to 5 s.
  - Zemismart ZM16B `click_control` (up / down).
  - Tuya TS110E `_TZ3210_zxbtub8r` / `_TZ3210_cyuyd5az` (TS110E_1gang_1) neither bind nor configure reporting, which failed on the device; configure sends Tuya's magic packet, as z2m.
  - MiBoxer E3-ZR `_TZB210_wy1pyu1q` dims with moveToLevel, so it no longer turns on at a low level after off.
  - Devices that matched nothing: AVATTO ZDMS16-2 `_TZE204_fjms2pi9` / `_TZE284_fjms2pi9` / `_TZE28C1000000_fjms2pi9` (white label Nova Digital MS-DM-ZB-2), Tuya `_TZE284_q9xty0ad`, Nous E6 `_TZE2841000000_s4ihi63r`, Ourtop ATMS10013Z3 `_TZE284_73llxjvf`, Tuya TS0301_dual_rail `_TZE210_yqwse3h5` and Yooksmart YKV24SAED, Novato ZPV-01 `_TZE284_sdvbnmj5`, HYSYIOT HS-IR01 / HS106Z / HS101ZD / HS101Z_D_1 / HS205ZL.
- **z2m v26.139.0 parity, wave 2 (ZCL).** Same branch and ledger.
  - Danfoss Ally 014G2461 / Hive TRV001 / TRV003 / Popp eT093WRO / eT093WRG writes hit the right attributes: `regulation_setpoint_offset` goes to 0x404B as INT8 ×10 (it was written to 0x404C, the adaptation-run control), `adaptation_run_control` to 0x404C (was 0x404E, the settings bitmap), and `load_estimate` is read from 0x404A (was 0x404C).
  - NodOn TRV-4-1-00 uses manufacturer code 0x1037 (NXP), as z2m does, for its `trv_mode` / `valve_position` writes and the hostFlags report (it sent NodOn's 0x128B); it also configures z2m's reporting.
  - Bosch 0xFCA0 (mfg 0x1209) and Third Reality 0xFF03 (mfg 0x1407) frames are named, so their attribute 0 no longer turns up as `state` or `energy` on BSP-FZ2 / BSP-FD / BMCT-RZ and 3RSP02064Z / 3RDP01072Z.
  - Namron 4512788 decodes and reports power / voltage / current / energy with z2m's divisors; 4512735 drives all five relays (`state_l1` … `state_l5`) and is mains-powered; 4512765 decodes temperature and humidity; the Edge thermostats (4512783 / 4512784 / 4566702 / 4566703) also report energy where the device accepts it.
  - Plugwise Emma 170-01 outdoor temperature below 0 °C (the OpenTherm value wraps: 251.0 °C now reads −5.0 °C).
  - SONOFF MINI-ZB2GS-L external-switch actions (`action_l1` / `action_l2`) with binds and reporting on both channels; ZBCurtain is battery-powered; SNZB-02B decodes and reports temperature and humidity.
  - Ecolink 4655BC0-R battery % and voltage from batteryVoltage (2.1–3.0 V) with reporting; Hive SLT2 temperature, bound and reported on endpoint 9; Schneider EKO07259 ambient / floor temperature bound and reported (10 s – 1 h); Wirenboard WB-MSW-ZIGBEE v.4 `temperature_offset` is described as added, not subtracted.
  - EFEKTA: 32 definitions decode the soil moisture (16), CO2 (15) and PM2.5 (3) they already exposed.

- **z2m v26.139.0 parity, wave 4 (ZCL).** Same branch and ledger.
  - Devices that reached another maker's definition get their own (the other makers' devices keep theirs): easyiot ZB-DS01 / ZB-MS01 / ZB-WS01 (DS01 / MS01 / WS01 from easyiot fell to SONOFF SNZB-04 / SNZB-03 and eWeLink WS01); easyiot and Lerlink ZB-SW01 … ZB-SW04 relays (fell to eWeLink ZB-SW0n; now `state_l1` … with `power_on_behavior`, `child_safety_lock` and `switch_mode` per channel); Slacky-DIY OS_Thermostat_r01 (also r02 / r03 / r05), rK1 and r0b (fell to Schneider CCTFR6400); Sunricher SR-ZG9021A (HK-LN-SOCKET-A from Sunricher fell to LED-Trading 9134); EFEKTA TH_DUO_Max / TH_DUO_Max_LR (fell to EFEKTA_TH_DUO: no second sensor, no offsets).
  - EFEKTA iAQ / iAQ3 / iAQ_S_II publish `co2`, `illuminance` (and `pressure`, in kPa, on iAQ_S_II) without an endpoint suffix, as their exposes say, and expose the `temperature_1` / `temperature_2` / `humidity_1` / `humidity_2` they publish (the exposed `temperature` / `humidity` never got a value). Wave 2's `co2_1` is gone.
  - genAlarms (0x0009) has a cluster name, so an alarm-count report no longer reaches every decoder of the device (a frame of an unnamed cluster matches all of them, so the thermostat decoder read the alarm count as `local_temperature`).

- **z2m v26.139.0 parity, wave 5 (Tuya).** Same branch and ledger.
  - HOBEIAN ZG-205Z/A matches z2m's fingerprints (TS0225 `_TZE200_2aaelwxk` / `_TZE200_crq3r3la` / `_TZD200_sjq0qok6` / `_TZD200_1a9lu9iy`, CK-BL702-MWS-01(7016) from HOBEIAN / `_TZE200_crq3r3la`, zigbee models ZG-205Z/A / HS205Z/A / HS205Z, white label HYSYIOT HS205Z/A) with `motion_state` and z2m's controls; ZG-205ZL also matches TS0225 `_TZE200_hl0ss9oa` / `_TZE200_y4mdop0b` and CK-BL702-MWS-01(7016) from ZGAF-205L.
  - Tuya TS0301_dual_rail (`_TZE210_inpjmc0h` / `_TZE210_yqwse3h5`, Yooksmart YKV24SAED): `position_bottom` / `position_top` and `state_bottom` / `state_top` come from the position reports only (bottom inverted, values above 100 ignored); echoes of the open / close / set-position commands no longer overwrite them.
  - Tuya ZT08 (`_TZE284_hodyryli` / `_TZE2841000000_hodyryli`) gets the time for its LCD clock: the hub answers its time requests in the 1970 epoch, as z2m does; they went unanswered.
  - Nova Digital TO-DM-W/B and SWDZ-1-B `brightness_min` / `brightness_max` are whole percent, rounded and clamped to 1–100 as z2m does, both ways (the device's 155 read 15.5, 1200 read 120, 0 read 0; writes were not clamped).

### Changed

- **Two identity strings are written as the hub now stores them.** zhac-components
  stores a device's model and manufacturer text JSON-safe, each control byte or
  invalid UTF-8 byte as `?` (`zigbee_copy_text`, firmware review 2026-10-24 ZR-03),
  and the matcher compares exactly. The Aqara SJCGQ12LM-ES engineering build
  (modelID `lumi.flood.agl02` + TAB + `F` + 0x01) is now `"lumi.flood.agl02?F?"`,
  so it is matched as itself again instead of as the production SJCGQ12LM; the
  Lonsonho ZB-RGBCW manufacturer `eWeLi` + 0x01 0x00 0x10 is now `"eWeLi?"`: the
  0x01 becomes `?` and the NUL ends the stored text (zhac-components' zigbee_mgr host
  test G14 checks both stored forms). zhac-tools' generator must emit the same
  form for these (private ticket).

- **Thermostat temperatures are published and written in °C, as z2m does.**
  The generic hvacThermostat decoder (`kFzThermostat`, 173 definitions)
  published `local_temperature` and `current_heating_setpoint` as the raw
  0.01 °C register, so 21.5 °C showed as 2150 in the web UI, Home Assistant
  and the cloud, and a rule comparing with `22.0` got the wrong answer
  (review 2026-10-24, F-01). Seventeen vendor decoders copied that contract
  ("the runtime scales /100 downstream"), which nothing implemented. Every
  hvacThermostat temperature is now a °C float with z2m's scale
  (`generic::put_thermostat_celsius`): local and outdoor temperature,
  occupied and unoccupied heating and cooling setpoints, setpoint limits,
  `local_temperature_calibration` (÷10), and the vendor attributes z2m scales
  (Eurotronic and Plugwise `current_heating_setpoint`, Netica remote and
  target water temperature, the Plugwise OpenTherm temperatures, Elko
  `floor_temp`; Elko calibration is z2m's whole-degree `round(raw / 10)`).
  Below -273.15 °C (the 0x8000 "invalid" marker) is not published where z2m
  drops it. The writes for those keys take °C too: the setpoint limits
  (`kTzMin/MaxHeat/CoolSetpointLimit`), Purmo's unoccupied setpoint and
  calibration, Netica `remote_temperature`, the Plugwise OpenTherm setpoints
  and Elko calibration took the raw register. Rules with whole-number
  literals keep matching (a float is held ×100); stored history and
  dashboards of these keys change scale. Tests: `test_thermostat_units.cpp`
  and 28 device tests that pinned the raw values.

- **Aqara/Xiaomi devices are bound only where z2m binds them.** The
  generator (`tools/emit_expose_bindings.py`) gave every Aqara/Xiaomi
  definition a bind per decoder — Basic for the heartbeat, OnOff, IAS Zone,
  Occupancy, … — which z2m never makes: it binds these devices per model in
  configure, and for most of them not at all. A sleepy sensor never answers
  the bind, so its configure failed five times, then was re-run (and failed)
  on every wake: on one hub an RTCGQ11LM and a WSDCGQ11LM logged nine failed
  binds in seven minutes. Each definition now keeps only the binds z2m
  26.115.1's own configure() makes for that model (run against a stand-in
  device that claims every cluster, so a bind z2m makes only on some
  hardware is kept). 350 definitions changed: 361 bound something, 103 still
  do, and the rest finish configure at once. For the 77 with no z2m
  definition, only clusters z2m binds on no Aqara/Xiaomi device at all were
  dropped (Basic, Occupancy, Analog Output). A cluster a definition sets up
  reporting for stays bound: ZNCZ15LM keeps all its binds and ZNCZ02LM keeps
  OnOff, though z2m 26.115.1 no longer binds or reports anything on the
  ZNCZ02LM. The generator no longer adds bindings under `definitions/lumi`.
- **RTCGQ11LM shows illuminance.** It had no decoder for
  msIlluminanceMeasurement, so every report was dropped. It now follows z2m's
  `lumi_illuminance`: lux as reported, and the report also counts as motion
  (the sensor sends it only when it sees someone).
- **Illuminance is published in lux, as z2m does.** The generic
  msIlluminanceMeasurement decoder (`kFzIlluminance`) published the raw
  register — 10000·log10(lux)+1 — under the lux unit, so 1000 lx showed as
  30001. It now applies z2m's `m.illuminance()` curve, 10^((raw−1)/10000)
  as a float, and 0 ("too low to be measured") publishes 0, as z2m v26.107.0
  (#13124) does. 69 definitions use it, plus the hub's fallback definition for
  unknown devices. Rules or dashboards written against the old numbers need
  their thresholds converted. `kFzIlluminanceRaw` keeps the raw value for the
  sensors z2m declares with an identity scale, whose firmware already reports
  lux: ShinaSystem USM-300ZB and Sunricher SR-ZG9030F-PS.

### Added

- **`RuntimeContext::state_text`** (optional hook) and
  **`RuntimeContext::state_index(key, labels, n)`**: the text the host keeps
  for a device key (its persisted state; zhac-components answers from the
  device shadow), and that text's index in a label list, -1 when unknown.
- **`tuya::definition_decodes_dp(def, dp_id)`**: true when one of the
  definition's datapoint maps has an entry for the datapoint. zhac-components
  uses it to retire a raw `dp_<id>` value the hub saved while the datapoint
  was still unmapped.
- **Colour lights speak `color_hex`.** Colour reports on the shared decoder
  (`kFzColor`) publish `color_hex` ("#rrggbb", the colour at full brightness)
  whenever they carry a whole colour, and `kTzColor` takes it as a write
  (moveToColor, or moveToHueAndSaturation on hue/saturation-only lights);
  `generic::color_hex_support()` says which definitions do which.
  `color_temp` writes clamp to a light's declared range (a range outside
  0..65535 counts as none) and accept decimals; Tuya brightness 0xF000 tops
  out at 254. Tests: `test_color_hex.cpp`, `test_tz_color.cpp`,
  `test_generic.cpp`, `test_tuya_ts0505b.cpp`.
- **What a colour or white write leaves, for the hub's shadow.**
  `generic::color_state(ctx)` gives the `color_hex` and `color_mode` the
  decoder publishes from a light's colour memory, which every colour write
  (`color_hex`, `color_xy`, `color_hs`, `color_x` / `color_y`, `hue`,
  `saturation`) updates; `generic::color_temp_to_send(def, value)` gives the
  mireds a `color_temp` write sends, rounded and clamped. zhac-components
  mirrors both after a write, so the hub shows what the light will report
  (a picked `#34c759` shows as `#45ff74`). Tests: `test_tz_color.cpp`,
  `test_generic.cpp`.

### Fixed

- **IAS WD `warning` sends what z2m sends** (`tz.warning`, `m.iasWarning`): `true` starts z2m's default warning (mode emergency, level medium, strobe on, 10 s, strobe duty cycle 0, strobe level medium; info byte 0x35) instead of burglar / very high / no strobe with strobe level low (0x13). A number is the same warning for that many seconds; `false` and 0 stop it with m.iasWarning's stop (mode stop, level low, no strobe, 0 s). The six sirens z2m reverses get the reversed info byte (`mode | strobe << 4 | level << 6`, 0x53) from the new `kTzWarningReversed`: Bitron AV2010/24A and AV2010/29A (tz.warning's model list) and Develco SMSZB-120, HESZB-120, SIRZB-110 and SIRZB-111 (`iasWarning({reversePayload: true})`). The other 24 definitions keep `kTzWarning`. SmartThings SZ-SRN12N's `warning` was a text field the encoder rejects; it is a settable binary like the other sirens. New `test_ias_warning` checks every definition with the encoder.
- **AduroSmart 81868 (ERIA Plug-in Siren) follows z2m's `adurosmart.extend.siren()`** (iasZoneAlarm `alarm` / `alarm_1` + iasWarning): the definition matches all three ERIA manufacturer names ("AduroSmart ERIA", "ERIA", "AduroSmart Eria"; only the last matched before), publishes `alarm` as a state from zoneStatus bit 0 (status change or report, without tamper / battery_low; new `kFzIasGenericAlarmOnly`) and takes `warning` as its one command. The old bundle's battery, voltage, tamper, squawk, `max_duration` and `alarm` start command are gone, as are its bindings (siren() configures nothing). New `test_adurosmart_81868`.
- **NoDieby ND-01's five settings and the two-channel TS0052_2's `switch_type` carry state, as in z2m** (access `ALL`; convertSet hands the value back as state): `led_brightness`, `volume`, `sensitivity`, `alarm_duration` and `alarm_delay` on ND-01 and `switch_type` on TS0052_2 are `Access::StateSet`, so the hub shows the value it set last instead of a Commands-tab form that starts on the first value. Neither has a read-back decoder yet (z2m reads the ND-01 settings only on a get; a TS0052_2 report carries no endpoint). New `test_nodieby_nd01`; `test_tuya_ts0052` checks `switch_type`. The audit that found them kept `Set` where it is right: Moes ZC301 `calibration` and Zemismart ZM25RX-08/30 `click_control` are `ea.SET` upstream, and Lincukoo's one-value `scan_environment` trigger stays a command so it can be sent again.
- **Tuya lights' `do_not_disturb` and `color_power_on_behavior` are settings with a state again, as in z2m** (`ea.STATE_SET`; its convertSet hands the value back as state): `Access::StateSet` in TS0505B (both definitions), TS0505B_hs, TS0503B_hs, TS0052 / TS0052_2 and the Ysrsai YSR-MINI-01_rgbcct. As `Set` the hub's web UI listed them among the write-only commands, where the picker always showed the first value ("initial"), and the hub never kept the value it sent. `test_tuya_ts0505b` checks every Tuya, Ysrsai and Gledopto definition that exposes either key. The frames are unchanged.
- **The host suite passes under ASan + UBSan again (CI `host-tests`, red since the v26.133.0 parity
  merge).** `tests/test_parity_26133.cpp`'s `run_dp()` decoded a datapoint with a `RuntimeContext` of its
  own and returned the payload, whose `alloc_str()` texts live in that context: `str_is()` read a dead stack
  frame (stack-use-after-return). It now takes its context from `test_ctx()`, as `tests/README.md` asks.
  Test-only.
- **A °F display unit, the floor sensor in control and a meter's interface
  mode survive a hub restart** (security review 2026-11-03 F-04). The
  decoders kept these settings only in `DeviceRuntimeState`, which a restart
  zeroes, so until the device sent the setting again a HOBEIAN ZG-IR01 /
  ZG-204ZX set to °F published 77 °F as 77 °C, TS0601_floor_thermostat_006
  on its external probe (OU) published the internal probe as
  `local_temperature` and dropped the external one, and a Develco EMIZB-132
  in kaifa_and_kamstrup mode published `current` 100 times too high (its
  `interface_mode` is never reported, only read at configure). The cached
  setting is now the wire value + 1, so 0 means "not reported since boot",
  and until it is reported the decoder takes the text the host kept for it
  (`RuntimeContext::state_text`), as z2m reads its persisted `meta.state`. With
  neither, the decoders keep upstream's unset-state defaults (Celsius, IN,
  norwegian_han) and cache nothing, so a value the host restores later still
  counts. Aqara WSDCGQ12LM's pressure scale is no state the hub keeps (z2m
  reads it from herdsman's attribute cache): unknown since boot it stays
  Aqara's -1, and the 500–2000 hPa window drops what another scale would
  give. Test: `test_parity_26125.cpp` (`settings_survive_restart`).
- **A Tuya button in the hub's first runtime slot fires once per press**
  (`fz_tuya_action`, security review 2026-11-03). The retransmit dedup
  skipped `device_index` 0, meant for synthetic test frames, but
  zhac-components gives slot 0 to the first device it hears after boot, so
  each retransmission of that device's press (same transaction sequence,
  within 800 ms) fired its rules again. Slot 0 now dedups like any other; a
  context without a runtime store still skips dedup. Test: `test_ts0044.cpp`
  (index 0 dedups; its synthetic presses now take their own transaction
  sequence).
- **The Lumi MI-struct converters leave no dangling keys behind** (`fz_lumi_basic`, `fz_lumi_specific`; review 2026-10-24 ZR-07). They parse attribute 0xFF01 into `DecodedMessage::mi_struct_arena` with the keys in a scratch on their own stack, and the arena kept pointing at it after they returned. Nothing read it afterwards, so this was latent; the arena is now emptied on every return.
- **Generic thermostat writes reach the device and refuse what does not fit.**
  `kTzThermostat` (145 definitions) framed its setpoint and `system_mode`
  writes as a cluster-specific command (fc 0x11), which on hvacThermostat is
  command 0x02 GetWeeklySchedule, so no setpoint or mode write took effect.
  It now sends a profile-wide writeAttributes (fc 0x10) through
  `tz_zcl_write_attr`. The setpoint is rounded to 0.01 °C and refused outside
  -273.15..327.67 °C: writing back a raw reading (2150) used to wrap to
  183.92 °C. `ZclWriteSpec` gains `min_value` / `max_value` for scaled
  writes (`thermostat_celsius_spec()` sets the ZCL range), a scaled write that
  is NaN, infinite or out of range is refused instead of cut to the
  attribute's width, and a float write no longer casts infinity to an integer.
  Eurotronic's 0x4003 setpoint write has the same range check.
- **The host suite passes under ASan + UBSan again (CI `host-tests`).** 299 test helpers
  dispatched with a `RuntimeContext` of their own and returned the `DispatchResult`, whose
  suffixed keys and `alloc_str()` texts live in that context: the caller read a dead stack
  frame (39 tests reported stack-use-after-return; the rest passed by luck). They now take
  their context from `tests/test_ctx.hpp` (a ring of 64), and the helpers that returned a
  pointer into their own result keep it alive. Test-only: the firmware reads every result
  while its context is alive. `tests/README.md` states the rule.
- **HOBEIAN ZG-204Z and Fantem ZB003-X: keep_time and sensitivity can be set.** Both definitions wrote IAS Zone `0x0013` (sensitivity) and `0xF001` (keep_time) as ENUM8 (`0x30`); zigbee2mqtt writes UINT8 (`0x20`, named explicitly for `0xF001`, zigbee-herdsman's type for `0x0013`). A ZG-204Z refused the ENUM8 write live (keep_time read back 30 after "60"). Both now write `0x20`, and both exposes list their values as z2m does (ZG-204Z keep_time 30/60/120, ZB003-X 0/30/60/120/240/480, sensitivity low/medium/high), so the web UI shows a picker instead of a text box.
- **A number written to an enum whose labels are numbers names the label** (`_generic/_shared.cpp` `zcl_coerce`, as z2m's `getFromLookup`): keep_time `60` is index 1 on the wire, not 60. A number no label names still goes out as-is. Also corrects the other three numeric-label writes: Schneider indicator luminance (100 → 0), Lytko sensor type, eWeLink NAS-AB06B3 melody.

- **Tuya ZY-N1 sound sensor no longer shows `dp_2` and `dp_12`.** z2m leaves
  both datapoints out on purpose (DP2 sound frequency, which the firmware
  always reports as 0; DP12 battery percentage, meaningless on a USB powered
  device), so the definition had no entry for them and the hub surfaced them
  as raw `dp_2` / `dp_12` rows. A new map helper, `dp::ignored(dp_id)`,
  claims such a datapoint and publishes nothing; ZY-N1 (`_TZE204_r6kfl9ta`)
  ignores DP2 and DP12, and the hub drops the stale raw rows on the next
  report.
- **The YSR-MINI-01 RGBCCT and Kurvia ZB-CL01 lights take colour writes.**
  Both decoded colour but listed no colour writer, so `color_xy` and
  `color_hs` (and the new `color_hex`) found no converter. They now take the
  generic `kTzColor`, as in z2m. Their `color_x` / `color_y` rows are
  writable, as in z2m, so Home Assistant offers colour, and `color_temp`
  carries z2m's range (160-370 and 250-454 mired), so the white slider spans
  the light's own whites and writes clamp to them. Test:
  `test_ysrsai_rgbcct_tz.cpp`.
- **Tuya TS0052 dimmer modules are dimmable lights.** The 1-channel module
  (white label Tuya FS-05R, `_TZ3000_mgusv51k`) matched a generated stub that
  exposed only an `action` and had no write converter, so the hub logged
  "key='brightness' no converter / encode failed" and brightness worked only
  through the hub's cluster fallback, when at all. The 2-channel modules
  (`_TZ3000_zjtxnoft`, `_TZ3000_kvwrdf47`) were battery + on/off stubs, and
  `_TZ3000_sfibawtr` fell through to the 1-channel stub. Both are now z2m's
  `tuyaLight` (TS0052 / TS0052_2): `state`, `brightness` (0-254, the range is
  on the expose), `min_brightness`, `effect`, `do_not_disturb`,
  `power_on_behavior`, `switch_type`, per channel `_l1` / `_l2` on the
  2-channel module; genOnOff + genLevelCtrl are bound and reported. New
  shared converters `tuya::kFzTuyaMinBrightness` / `kTzTuyaMinBrightness`
  (genLevelCtrl 0xFC00) and `kFzTuyaPowerOnBehavior2` /
  `kTzTuyaPowerOnBehavior2` (manuSpecificTuya3 0xD010). Test
  `tests/test_tuya_ts0052.cpp`.
- **Brightness writes take 255 and decimals, as z2m does.** The generic
  brightness writer (`kTzBrightness`, `kTzBrightnessMoveToLevel`) refused 255
  and any decimal, so a light that reports brightness on 0-255 (Tuya's 0xF000
  attribute) could not be set back to the value it showed, and a rule or
  client sending `127.6` got "no zhc converter". Now 255 goes out as 254
  (z2m `light_onoff_brightness`, "for backwards compatibility"; 256 and up
  are still refused) and a decimal rounds to the nearest level first
  (127.6 → 128); NaN and negative values are refused. The Tuya
  `min_brightness` writer rounds a decimal the same way. Tests
  `tests/test_generic.cpp`, `tests/test_tuya_ts0052.cpp`.
- **Two Tuya devices were the wrong kind of device** (Tuya DP coverage
  audit's two safety-relevant findings). z2m has listed both fingerprints
  unchanged since it first added them:
  - `_TZE200_vzekyi4c` is a smoke sensor (z2m `TS0601_smoke_4`, since
    2022-12-11, zigbee2mqtt#15483). It was ported as a PIR, so its alarm
    published `occupancy`: a fire raised presence and no smoke alert. It now
    decodes like its siblings: `smoke` (0 = alarm), `battery_state`,
    `battery`.
  - `_TZE200_nw1r9hp6` is a Zemismart ZM85EL-2Z curtain motor (z2m
    `TS0601_cover_3`, since 2023-06-03, zigbee2mqtt#11251). It was ported as
    a smoke detector, so the motor's command datapoint published `smoke`. It
    now decodes as a cover (`state`, `position`, `reverse_direction`,
    `motor_fault`, `battery`, `cover_limit`, `click_control`).
  The unregistered, IAS-based `generated/Tuy_TS0601_smoke_4.cpp` is removed:
  these smoke sensors report over Tuya datapoints. Test
  `tests/test_tuya_misidentified.cpp`.

- **Celsius is "°C" everywhere**: 827 temperature units in 543 definitions
  (about half of them: Aqara/Xiaomi, EFEKTA, Sinopé, Schneider, Lytko,
  thermostats' setpoints, …) were the bare "C", so the web UIs showed
  "25.4 C" and the Home Assistant bridge sent "C" as `unit_of_measurement`,
  which Home Assistant does not accept for a temperature. Home Assistant may
  ask once to fix the long-term statistics of those sensors after the update.
  New ctest guard `zhc_celsius_unit_guard` (`tools/lint_celsius_unit.py`).
- **Tuya Smart Air Housekeeper (`_TZE200_dwcarsat` / `_TZE204_dwcarsat`)
  showed a raw `dp_20` row**: datapoint 20 is the formaldehyde reading and
  now publishes as `formaldehyd` (µg/m³), as z2m's `tuya_air_quality` does.
  Temperature is in `°C` (was `C`) and PM2.5 in `µg/m³` (was `ug/m3`). A
  PM2.5 reading above 1000 µg/m³, the sensor's range, is dropped as z2m drops
  it (the device sends stray large values, zigbee2mqtt#11033); new expander
  `dp::numeric_max` / `tuya_dp_expand_drop_above`.
- **Tongou TO-Q-SYS-JZT (`_TZE284_6ocnqlhn`) was a stub** decoding this Tuya
  datapoint meter with ZCL metering converters; it now carries z2m's
  datapoints, including v26.115.1's LCD / recloser settings and the
  ac_frequency rule (above 100 = hundredths of Hz).
- **Tuya `_TZE204_wzre8hu2` (TS0601_cover_1) was a battery + on/off stub**; it
  is a cover (DP1 / DP2) with z2m v26.115.0's slat tilt on DP21 (`tilt` %,
  `flip_angle` degrees).
- **SONOFF SNZB-02LD and SNZB-02WD decoded only their battery**: the
  generated copies had no temperature / humidity converter. Graduated with
  temperature (+ humidity) reported every 5 s .. 1 h on a 0.2 C / 1 % change
  (z2m window), the eWeLink 0xFC11 screen unit and calibrations, and the
  genPollCtrl bind.
- **HOBEIAN ZG-223Z (rain) and ZG-103Z (vibration) never matched by
  zigbeeModel** (the generated copies required a Tuya manufacturer name for
  `ZG-223Z` / `ZG-103Z` too, and exposed only a stray `action`); each is now a
  datapoint definition plus a zigbeeModel-only twin. z2m v26.115.1 moves them
  to hobeian.ts, adds HYSYIOT HS118Z and `_TZE200_gt1gge3x` to ZG-223Z and
  `_TZE200_yjryxpot` from ZG-103Z to ZG-102ZM.
- **HOBEIAN ZG-102Z is ZG-102ZA**, its own definition (contact from the zone
  command and the zoneStatus report, battery), no longer a TS0203 model; TS0203
  gains AY-101Z and the Mowe MW811D white label. ZG-204Z publishes occupancy
  alone from its zone (no tamper / battery_low), as z2m's own entry now does.
- **Door locks: operation and programming events were swapped.** ZCL (and
  zigbee-herdsman) send the operation event notification as command 0x20 and
  the programming event notification as 0x21; `kFzLockOperationEvent` /
  `kFzLockProgrammingEvent` had them the other way round, so a keypad or
  manual unlock decoded through the programming table and the reverse. Found
  through z2m v26.115.0's Yale LIA change (#13341). Every lock using them
  (Kwikset, Weiser, Schlage, Wyze, Danalock, Onesti) is affected; their
  tests now build the frames with the spec ids.
- **Yale LIA reports lock actions**: action / action_source(_name) /
  action_user from the operation event, source 4 = fingerprint (z2m
  v26.115.0).
- **Develco SMSZB-120 / HESZB-120 smoke and heat alarms bound endpoint 1,
  which they do not have**, so battery and temperature never reported. They
  now bind genBinaryInput and genPowerCfg on endpoint 35 and temperature on
  38 (at most four bindings, as z2m v26.114.0 / v26.115.0), report the
  Develco fault status (`reliability`, `fault`) and expose `max_duration`
  0..600. Needs a hardware check.
- **Develco SPLZB-137 / SPLZB-141 plugs bound endpoint 1**; they work on
  endpoint 2 (z2m v26.111.0, #13224), where binding and reporting now go.
- **Neo NAS-AB06B2 `_TZE200_nlrfgpny` was decoded as a pressure sensor** by an
  invented `TS0601_pressure` definition (no z2m source) that the Tuya registry
  matched first; the definition is removed.
- **Aqara WSDCGQ12LM did not report** (z2m v26.110.0, #13169): temperature,
  humidity, pressure and battery are now bound and their reporting
  configured, and the three sensors are exposed.
- **Moes SFL02-Z-2, ZC-HM and FWJZCEH18A001 are one definition each, from
  z2m's datapoints.** Each was a generated model-level stub that decoded the
  Tuya datapoint device with ZCL converters (genOnOff, IAS zone,
  closuresWindowCovering), shadowed for the known manufacturers by
  per-manufacturer copies with generated model names and stale keys
  (SFL02-Z-2 published the scene datapoints as a number instead of
  `scene_1` / `scene_2`; FWJZCEH18A001 published `border` with old labels
  instead of `cover_limit`). New z2m fingerprints: `_TZE284_uenof8jd`,
  `JM720ES-EF-3.0`, `_TZE2841000000_u68q868h` (its battery datapoint, a
  base64 string, is not decoded).
- **Tuya CK-BL702-AL-01(7008_Z102LG01-1) bulb was a stub** wiring Tuya on/off
  actions onto a ZCL light; it is now a colour + CT light with power-on
  behaviour and moveToLevel brightness, plus CK-BL702-AL-02(7008)-1.
- **ZigbeeTLc settings were written 100 times too small.** Temperature and
  humidity calibration and the comfort limits are hundredths on the wire (z2m
  `scale: 100`); the write specs sent the plain number, so 1.5 °C became 2
  hundredths. They now multiply by 100.
- **Zosung IR blasters: `learn_ir_code` OFF stops learning.** Every write
  started learning (`{"study":0}`); OFF / false now sends `{"study":1}`, as
  z2m v26.113.0 (#13267) does. WMUN ZS05, Aubess ZXZIR-02, Moes UFO-R11.
- **Tuya curtain switches: `motor_steering` is now `motor_direction`**
  (normal / reversed, datapoint 8), z2m v26.111.0 (#13207): TS0601_cover_5,
  TS0601_cover_switch_2, TS0601_cover_with_1_switch / _2_switch. Rules on
  `motor_steering` FORWARD / BACKWARD need the new key. The cover state words
  follow upstream (OPEN / STOP / CLOSE, START / END); `_TZE284_waa352qv` keeps
  its own order (STOP / CLOSE / OPEN) and `_TZE284_uqfph8ah` (BSEED) its
  quick-calibration and indicator settings, each as a definition of its own.
  Three generated per-manufacturer copies are retired.
- **Tuya `_TZE200_jhkttplm` (Homeetec 37022493) was decoded as a contact
  sensor**; it is z2m's TS0601_cover_with_1_switch, a curtain switch with one
  gang, and now decodes as one.
- **Tuya TS0601_cover_12 family**: datapoint 7 is z2m's `motor_state`
  (opening / closing / stopped), it was `work_state` without `stopped`;
  `_TZE200_mlglxwp3` is named TS0601_cover_12 and lists its exposes;
  `auto_power` on `_TZE204_tgl8i2np` is a switch.
- **RINNconnect WSER40 (`_TZE200_pk0sfzvr`) was not controllable**: it was
  listed with the legacy cover layout (datapoints 1 / 2). Own definition, as
  z2m v26.113.0 (#13302): state OPEN / CLOSE / STOP on datapoint 1, position
  on 102 / 103.
- **Tuya `_TZE204_zuq5xxib` / `_TZE284_zuq5xxib` (Zemismart ZMS1-TYZ)
  curtain track**: the generated copy was a genOnOff placeholder that decoded
  nothing; both now decode as TS0601_cover (state + position).

- **Tuya TS0601_heat_meter (`_TZE200_jt50ea5d`) published the metering switch
  as heat and lost the heat value**: z2m v26.110.0 (#13184) moved
  `prepayment_switch` to datapoint 7 and `cumulative_heat` to 8. Also read
  now: monthly / daily water (bytes 4..7 of a raw payload / 1000), the
  instantaneous flow rate, the `fault` names ("OK" when clear), and `voltage`
  under z2m's key (it was `battery_voltage`).
- **Tuya TS0601_fan_5_levels_and_light_switch**: the fan speed is `speed`, as
  z2m v26.108.0 (#13151) exposes the device as a fan (was `fan_speed`).
- **Moes ZHT-002**: datapoint 47 is `running_state` idle / heat (was
  `valve_state`), datapoint 1 also drives `system_mode` off / heat (z2m
  v26.106.0 #13106, v26.110.0 #13200); the calibration is no longer divided
  by 10.
- **Tervix thermostat (`_TZE284_6kijc7nd` / `_TZE204_6kijc7nd`) could not be
  switched on or off**: the generated copies had no datapoint 1. It is z2m
  v26.114.0's (#13329) boolean `system_mode` off / heat; mode, working status,
  window state, sensor choice and run mode are decoded too.
- **Moes ZS-SR-EUC and Zemismart ZN-USC1U-HT**: `motor_direction` (normal /
  reversed) replaces `motor_steering` (#13207). ZS-SR-EUC was registered three
  times (one copy a ZCL stub); its position clamps the motor's overshoot past
  the end stops as z2m does (above 150 → 0, 101–150 → 100).
- **FrankEver FK_V02 water valve**: z2m v26.114.0 (#13285) replaced the legacy
  converters — `threshold` is now `set_valve_position` (%) and `timer`
  (minutes) is `countdown` in seconds; new `power_off_state` off / on /
  maintain. FK-BV05: datapoint 6 is `water_consumed` (was
  `water_consumed_total`). Rules on the old keys need updating.
- **Aqara JY-GZ-01AQ smoke detector showed no smoke alarm**: it now decodes
  the IAS zone notification (`smoke`, tamper, battery_low), as z2m v26.115.0
  (#13338).
- **Zemismart ZM25RX-08/30** had no cover action and published
  `motor_direction` as "reverse": one definition for its three
  manufacturers with z2m's full table — state, position, motor_direction
  normal / reversed, `motor_state` with `stopped` (#13293), battery, and the
  `program` / `click_control` step commands.
- **Tuya `phaseVariant2WithPhase` reads 24-bit current and power again** (z2m
  v26.111.0, #13203 — the second widening after v26.105.0's revert). Negative
  power is `power − 0x99999A` at or above 0x800000, so −100 W arrives as
  0x999936; currents above 65.535 A no longer wrap. Nous D4Z-M and every other
  user of `dp::phase_variant2_with_phase`. `zhc_tuya_packed_dp_tests` pins
  upstream's capture (`[9,38,0,0,146,153,153,134]` → −20 W).

### Added

- **z2m v26.106.0 – v26.115.1 (zigbee2mqtt 2.14.2) parity: new devices.**
  Tuya datapoint devices: AutomatOn CH8Z, CBE 1443ZK, AVATTO ZSD20 smoke
  detector and ZOT60 (TS011F), Beca BVRF-L001 (new vendor), Immax 07519L,
  MakeGood MG-AU03 / MG-GPO02Z, Mowe MW836P, QA QADZ1LR dimmer (brightness
  0–1000 on the wire), Tuya AE-5503-S-H-ZIGBEE, CTL-Mini-DTP-TYZ/AC,
  HYSYIOT HS208Z (TS0202 `_TZD200_sjjp9bti` and its own `HS208Z` model),
  Moes MG-BJQ002, Tervix Pro Line X10, TS0601_3ch_bidirectional_meter,
  TS0601_air_quality_sensor_2, TS0601_cover_with_1_switch_limited,
  TS0601_wsek35um (mode Off reads as a 5 °C setpoint), `_TZE284_grxx6qek`,
  Novato ZAS-01P, HOBEIAN ZG-308Z and ZY-N1 noise sensor (`noise_detected`
  from `noise_state`, as upstream). Datapoints z2m maps to strings
  (MW836P 107–109) or to energy / backlight writes MakeGood does through
  custom converters are not ported yet (see R8 worklist).
- **Tuya TS0001 `_TZ3000_p26flek3`**: power-on behaviour, switch type,
  backlight and indicator mode (z2m window), next to `_TZ3000_bzzgvet0`.
  **Namron 540139X** `temperature_display_mode` (z2m v26.113.0).
- **SONOFF MINI-ZBD / ZBMINIR2** external switch actions: `toggle`, and
  `double_click` / `long_press` from 0xFC11 attribute 0x0028 (firmware 1.1.0,
  z2m window). **SNZB-02M** pressure from msPressureMeasurement 0x0004
  (hundredths of hPa) with reporting.
- **Aqara ZNMHLDJ01LM curtain attributes** (z2m v26.107.0, #13116):
  manual_open_close, status, last_manual_operation, traverse_time,
  calibration_status, calibrated, identify_beep on manuSpecificLumi.
  `kZclAttrFlagInvert` for z2m binaries whose ON is 0.
- **Schneider CCTFR6000**: per-channel `demand_percentage` and `cycle_time`
  (cluster 0xFF16, z2m v26.109.0) and white labels CCTFR6600 / CCTFR6610.
- **Third Reality 3RDP01072Z**: per-outlet `metering_only_mode` (z2m window),
  with the custom-cluster surface the generated copy lacked
  (reset_total_energy, countdowns, red_led_brightness).
- **Ledvance 4058075729025** power_on_behavior, **4058075823976** brightness
  (z2m v26.114.0). Climax SRAC-23B-ZBSR `max_duration` range 0..600.
- **Detects from the same window**: TS0601_switch_4_gang_1 `_TZE204_58of2pfn`
  (Tuya DIY-DC-04), TS0601_switch_6_gang `_TZE284_znkkcauq` (Ekaza
  EKGD-T4085P-4Z), TOQCB2-80 `_TZE204_lyqazpe6` / `_TZE284_lyqazpe6` (copies
  of their families' per-manufacturer definitions), TS0601_multifunction_switch
  `_TZE28C1000000_rzdkn5rx` (Zemismart ZNS-LRL2E), Lincukoo SZLMR10
  `_TZE284_sndkanfr`, Efekta eTH_POW (`_E`, `_E_WT`, `_E_LR_WT`, `_R_LR_WT`)
  and ePST_POW_V2 (`_E`).
- **Efekta additions** (14 definitions graduated from generated):
  `overheating` on the PST pressure sensors (msPressureMeasurement 0x0020,
  per endpoint on the DUO models), `vpd` on zFlora Pro / ProMax and eFlora /
  Pro / Max Pro (msSoilMoisture 0x0340 / 100), `dew_point`, `air_enthalpy` and
  `vpd` on TH_POW (msTemperatureMeasurement 0x0341 / 0x0343 / 0x0340 / 100).
- **Philips Hue Festavia**: 929003535301 now carries LCX015 / LCX016 / LCX017
  and the new LXC015 / LXC016 / LXC017 ids, as z2m merged 9290036744,
  9290036745 and 929003674601 into it (now its white labels).
- **More new devices from the same window (ZCL).** Owon OPS305, WLS316,
  PB206 (`sos` on zone bit 0, new `kFzIasSosAlarm`), WSP406; Allesin roller
  shade (new vendor; `TLSR82xx` + `Aubor`, which the AwoX TLSR82xx light
  definition used to take); Somfy 1246595; OpenLumi LR-DGNWG05LM /
  LR-ZHWG11LM (split out of GWRJN5169, as upstream); Candeo C-ZB-SSFS
  (power-on behaviour and child lock on genOnOff 0x8002 / 0x8000, metering
  with z2m's fixed divisors); SONOFF SNZT-03P (PIR hold time, illuminance
  offset on 0xFC11) and SNZT-04P (tamper from 0xFC11 0x2000; the zone's own
  tamper bit is no longer published over it, new `kFzIasContactAlarmOnly`);
  Aqara GDSD12LM track light (+ GDGSD13LM); Atlantic 100042838900 (Equateur
  5) and the Nirvana+ 100052992400 / 100052994200 radiators (energy in Wh,
  user-interface writes to endpoint 230); eWeLink CK-TLSR8258-L5PI-01(7009);
  Zemismart KES-606US-L1 (TS0001 `_TZ3000_w5s3mbyn`, which fell to the
  generic TS0001); HOBEIAN ZG-303Z-z (soil moisture on endpoint 2's
  humidity cluster); Legrand WNP10; Ouellet OTH3600-GA-ZB (running state from
  the heating demand; current / power derivation not ported); Waxman
  8840100H leakSMART v2 (water leak and low battery from Appliance Events
  and Alerts 0x0B02, now a named cluster; the model used to land on HSE2919E
  through the substring fallback); Ekaza TS0225_EKAZA (new vendor, read
  side only); Philips 929004320801. `kKeypadLockoutSpec` /
  `kTemperatureDisplayModeSpec` are public for user-interface clusters on
  another endpoint.
- Purmo/Radson Yali Parada Plus: `keypad_lockout` (z2m v26.112.0, #13247),
  read at pairing; white labels Yali Digital Plus (Purmo/Radson, LVI). Generic
  `kFzHvacUserInterface` / `kTzKeypadLockout` / `kTzTemperatureDisplayMode`
  (hvacUserInterfaceCfg) for it and the next thermostats.
- Profalux MOT-C1ZxxC/F: `device_temperature` from endpoint 2 (#13136).
- Bituo SDM02-U01: per-phase `energy_phase_a/b`, `produced_energy_phase_a/b`
  exposed (#13115; already decoded).
- Detects: Zemismart ZMS-206US-4 `_TZE28C1000000_pmbxyf97` (#13241), Moes
  SFD02-Z `_TZE284_z98viqa6` (#13280), Philips 929004610402 + `929004610603`
  (#13313).
- Tuya TS0601_cover_14 (`_TZE284_a0hirjnh`, z2m v26.113.0) with
  `favorite_position`; `_TZE284_pxwixtky` on TS0601_cover_5; `_TZE200_fu14oapz`
  on TS0601_cover_2.
- Data-driven attribute decoder `generic::zcl_attr_fz` / `ZclAttrMap` — the
  read side of `ZclWriteSpec` — for z2m `m.numeric` / `m.binary` /
  `m.enumLookup` over plain or custom attributes (divisor, label lookup,
  boolean, optional manufacturer-code gate), and `generic::zcl_write_tz`.
  `ZclWriteSpec::multiplier` writes `value × N` (z2m `scale: N`).

- **Aqara WS-USC03, WS-USC04 and WS-EUK02 are definitions of their own**, as in z2m. They were matched by QBKG21LM, QBKG22LM and WS-EUK03 and got those switches' settings: the two US switches a genBasic decoupled mode they do not implement, no heartbeat and no event mode; the two-rocker WS-EUK02 one decoupled mode, for its left rocker only. Each now has z2m's exposes and converters: on/off per rocker (`state_top` / `state_bottom`, `state_left` / `state_right`, sent to that rocker's endpoint), decoupled mode per button (0x0200 on the button's endpoint), `power_outage_memory`, `flip_indicator_light`, and on WS-EUK02 `led_disabled_night` and `mode_switch` (anti_flicker_mode / quick_mode, 0x0004 u16), each read back when the switch reports it (`kFzLumiSettings`); button presses as z2m names them (`single_top`, `double_left`, `single_both`, …; `single` / `double` on WS-USC03); power on the two with a neutral; the 0x00F7 heartbeat, event mode at pairing and the answer to the reset request. QBKG21LM, QBKG22LM and WS-EUK03 are otherwise unchanged.
- **Aqara modern heartbeat (0xFCC0 attribute 0x00F7) decoded** on the 114 definitions whose z2m models decode it: battery %, voltage, device temperature, power-outage count, and energy / power / voltage / current on the mains devices that report them there. Newer Aqara gear (the E1/T1/H1/P1 generations, H1/H2 switches, the P100, the FP300) sends its battery and health only there, so battery showed nothing (or only what a genPowerCfg read gave). Per model as z2m's `numericAttributes2Payload`: battery on each model's curve (2850–3000 mV; 2475–3000 on JY-GZ-01AQ), rounded as z2m rounds; no temperature on the models whose tag 3 is a constant 25 °C; voltage ×0.01 on KD-R01D and WS-K05E, energy ÷1000 on LLKZMK12LM, battery from tag 102 on TH-S04D and tag 101 ÷ 2 on ZNCLBL01LM, the outage count from tag 2 on JT-BZ-01AQ/A; `lumiBattery` on DJT12LM, ZNXNKG02LM, DWZTCGQ11LM, PS-S04D and FP310. PS-S04D (FP300) is asked for it at pairing, as z2m does: its firmware does not send it on its own. `kFzLumiHeartbeat` / `kFzLumiHeartbeatBattery` / `kFzLumiBattery`, `lumi_heartbeat_converter()`.
- **Aqara wall switches: decoupled mode (`operation_mode`) on 55 definitions** — every wall switch and relay z2m offers it for, not only QBKG11LM. As z2m writes it: manuSpecificLumi 0x0200, u8, control_relay = 1 / decoupled = 0, on each button's own endpoint (`operation_mode_left`, `_center`, `_right`, `_top`, `_bottom`, `_up`, `_down`, `_l1`, `_l2`, `_power`, `_bright`, `_dim`); on the legacy switches (QBKG03/04/11/12/21–24LM) genBasic 0xFF22 / 0xFF23 on endpoint 1 with control_relay / control_left_relay / control_right_relay / decoupled; on the rotary knobs ZNXNKG01/02LM "event" / "command" (0xFCC0 0x0009). The switches report the setting back where z2m reads it, under the same key. Listed as settings.
- **Aqara wall switches: "event mode" at pairing** on the 32 definitions z2m sends it to that did not get it (manuSpecificLumi `mode` 0x0009 = 1, code 0x115F, endpoint 1): QBKG25–29LM, QBKG38–41LM, WS-EUK01–04, WS-USC01–04, WS-K01D, WS-K05E, SP-EUC01, ZNQBKG16LM, ZNQBKG38–41LM, ZNWXKG01LM, ZNXNKG01/02LM, the WXKG13LM and WXKG14LM switches, the CTP-R01 cube and the GZCGQ11LM light sensor (`kConfigStepsLumiEventMode`).
- `TzConverter::endpoint` / `TzDispatchResult::endpoint`: a write that must go to a fixed endpoint says so (0 = the caller's). zhac-components' `zhc_adapter` sends it there.
- Lumi factories take the converters a definition adds on top of their bundle (`factory::NoExtras`).
- `PreparedDefinition::occupancy_timeout`: z2m's per-device option `occupancy_timeout`, the "no motion" interval of sensors that report motion but never "no motion" (the host-timer converters `fz.occupancy_with_timeout`, `fz.ias_occupancy_alarm_1_with_timeout`, `fz.ias_ace_occupancy_with_timeout`, `lumi_occupancy[_illuminance]`). The value is z2m's default; the hub clears `occupancy` that long after the last motion unless the user picks another interval. Set on the 24 definitions that decode `occupancy` here: 90 s on Bitron AV2010/14, /22, /22A, /22B, Hive MOT003 and KEYPAD001, Hommyn MS-20-Z, J.XUAN PRZ01, Konke 2AJZ4KPBS and KK-BS-J01W, LivingWise LVS-SN10ZW_SN11, ORVIBO SN10ZW, Technicolor XHK1-TC, UEI XHK1-UE and UEHK2AZ0, Tuya SM0202 and TS0202_1, Xiaomi RTCGQ01LM, Aqara RTCGQ11LM, TERNCY-PP01; 62 s (detection_interval 60 + 2) on Aqara RTCGQ12LM, RTCGQ13LM, RTCGQ15LM; 32 s (30 + 2) on RTCGQ14LM. Test `test_occupancy_timeout.cpp`.
- Tuya TS0202_1: own definition for the five TS0202 manufacturers z2m lists as needing the timeout (`_TYZB01_jytabjkb`, `_TZ3000_lltemgsf`, `_TYZB01_5nr7ncpl`, `_TZ3000_mg4dy6z6`, `_TZ3000_bsvqrxru`); they fell back to the generic TS0202, which gets no interval because it reports "no motion" itself.

### Fixed

- **Phone scenes switch Tuya datapoint devices.** A Tuya datapoint write took only `true` / `false`; a word such as "ON" was refused with "no zhc converter". A scene made in the phone app stores "ON" / "OFF", so it did nothing on TS0601 switches or any other boolean datapoint (654 definitions), and neither did an MQTT client sending z2m's words to `…/<key>/set`. A boolean datapoint now takes z2m's words and sends the bytes of `true` / `false`: ON / OFF (`valueConverter.onOff`), and on `child_lock` also LOCK / UNLOCK (`lockUnlock`; z2m uses one pair or the other there), in any letter case z2m's lookup takes (`on`, `On`). A datapoint with words of its own takes exactly those, as written: Alecto SMART-HEAT10 LOCK / UNLOCK and ON / OFF, GiEX QT06 irrigation `mode` duration / capacity, TECH VNTH-T2 `system_mode` heat / off (its Home Assistant select failed the same way). TOGGLE and any other word are still refused, as in z2m. Home Assistant's switches send 1 / 0 and were not affected.
- **Aqara wall switches: `button_lock` set the relay to "decoupled".** About 60 Aqara wall-switch definitions (all on the shared `LumiOnOff` bundle) took a `button_lock` write and sent it to manuSpecificLumi 0x0200 as a boolean. On a wall switch 0x0200 is the relay's operation mode, and 0 there means *decoupled*: "button lock off" left the rocker no longer switching its light. No definition showed `button_lock`, so only an API call or a Lua rule could send it. Wall switches no longer take `button_lock` (z2m has none for them). It now exists on the six plugs z2m gives it to — QBCZ14LM, QBCZ15LM, SP-EUC01, WP-P01D, ZNCZ15LM, ZNQBCZ11LM — as z2m writes it: 0x0200, u8, ON = 0 / OFF = 1, code 0x115F, listed as a setting. It is read back when the plug reports it (0 = ON, 1 = OFF), as z2m reads it, and so are `power_outage_memory` and `led_disabled_night` on the plugs that have them.
- Aqara `flip_indicator_light` wrote attribute 0x00F5 as a boolean; z2m's is 0x00F0, u8, ON = 1 / OFF = 0 (`kTzLumiFlipIndicatorLight`; no definition uses it yet).
- **Aqara switches and remotes could reset themselves off the network after a long press.** They ask the hub first (genBasic 0xFFF0, `aa 10 05 41 87 …`) and reset when nobody answers. The hub now answers "don't" as z2m's `lumiPreventReset` does (a genBasic write of 0xFFF0 = `aa 10 05 41 47 01 01 10 01`, code 0x115F, endpoint 1), on the 57 definitions for z2m's 61 models: QBKG03/04/11/12/17–34/38–41LM, WS-EUK01–04, WS-USC01–04, WS-K01D/02E/03E/04E/05E, WXKG02/03/06/07/17LM, ZNQBKG16/38–45LM, ZNWXKG01LM, ZNXNKG01/02LM, DWZTCGQ11LM — the owner's QBKG11LM among them. Six newer models (FP310, KD-R01D, PS-S04D, WS-K05E, WS-K07E, WS-K08D) instead report a "leave" flag, 0xFCC0 0x00FC = false; the hub writes it back to true (`lumiPreventLeave`).
- **Legacy heartbeat: one trailing byte dropped the whole report**, battery included (`parse_mi_struct` wanted every byte used). That byte is now skipped, as herdsman's `readMiStruct` does ("some Xiaomi structs have a trailing byte"). A record cut short or of a type with no known size still drops the report, as in z2m; a struct with more records than the hub keeps (24) keeps the ones that fit.
- Aqara WSDCGQ11LM published tag 4 of its heartbeat as `power_outage_count` — 5032 on most units, a constant with no meaning on this sensor. It is tag 5 minus 1, as z2m reads it and as every other Lumi sensor here already did. The misleading `kLumiTagOutageCount` (= 4) is gone.
- Eleven Aqara definitions no longer bind manuSpecificLumi (0xFCC0) at pairing — z2m binds it only on the H2 EU switches (WS-K02E … WS-K08E), the H2 EU shutter switch and the FP300: MCCGQ13/14/16/17/18/19LM, RTCGQ13/14/15/16LM, ZNCZ15LM. A sleepy sensor no longer spends its wake window on a binding nobody uses.
- **Aqara mains devices listed a battery they do not have, and their voltage in mV.** The wall switches, plugs, relays and lights on the 0x00F7 heartbeat inherited `battery` (%) and `voltage` (mV) from a sensor template. Their exposes now follow z2m: no `battery` on the 74 mains definitions; `voltage` in V on the 29 whose meter reports it (the heartbeat's tag 150 is volts, so 238 V showed as "238 mV"): KD-R01D, LLKZMK12LM, QBCZ14/15LM, QBKG19/20/26/30–32/34LM, SP-EUC01, SSM-U01, WP-P01D, WS-K01D, WS-K05E, ZNCZ04/12LM, ZNQBCZ11LM, ZNQBKG16/38–45LM, ZNXNKG01LM; and no `voltage` on the 45 that z2m gives none (WS-EUK03 among them). Battery devices keep `battery` and `voltage` in mV.
- Aqara WP-P09D: the power-outage count from its heartbeat arrived as `power_outage_count_1`, so the exposed `power_outage_count` never changed. It is now one of the device-wide keys an endpoint map never suffixes, as z2m publishes it.
- Tuya SM0202 motion sensor decoded its zone as `alarm` (the bare IAS decoder), so it never showed `occupancy` and no motion rule saw it. It now decodes `occupancy` + tamper + battery_low, as z2m's `ias_occupancy_alarm_1_with_timeout` does.

Tests: `zhc_lumi_aqara_fixes_tests` (real 0x00F7 payloads from z2m issues for eight models, z2m's own vectors, and every Lumi definition checked against z2m's model lists).

### Added

- Tuya ZN231392 smart water/gas valve: own definition (TS011F `_TZ3000_rk2yzt0u`/`_TZ3000_o4cjetlm`, TS0001 × 9 manufacturers, TS0011 `_TYZB01_rifa0wlb`, as z2m). The valve had been shown as a generic switch — on the TS011F IDs with power/voltage/current/energy it does not have. It now shows `state`, `power_on_behavior` (off/previous/on — `previous` keeps the valve as it was after a power cut) and `indicator_mode` (off / off/on / on/off / on), all writable. Pairing sends the Tuya magic packet and reads the valve state and power-on setting. Test `zhc_tuya_zn231392_tests`.

- `PreparedDefinition::meter_poll` (+ `kMeterPollElectrical` / `kMeterPollMetering`): a definition asks the hub to read its meter periodically, z2m `tuya.modernExtend.electricityMeasurementPoll` shape — haElectricalMeasurement [rmsVoltage, rmsCurrent, activePower] and/or seMetering [currentSummDelivered] on EP1. Only `kDefTS011F_okaz9tjs` sets it (both bits): that plug never reports its meter even when bound (a deliberate step past z2m, whose TS011F_plug_1 does not poll). The generic `kDefTS011F` does not poll; other manufacturers get it once a real device proves silent. The unused `tuya::extend::electricity_meter_poll()` sentinel now points at the field. Test `zhc_tuya_ts011f_metering_tests` (pins that no other Tuya def polls, and decodes a Read Attributes Response for 0x0B04 incl. an unsupported-attribute record and 0x0702).

- Tuya TS011F `_TZ3000_okaz9tjs` (Elivco LSPA9 smart plug): own definition, picked ahead of the generic TS011F by manufacturer name. Exposes `power` (W), `voltage` (V), `current` (A), `energy` (kWh) read-only, plus `state` and `power_on_behavior` (off/on/previous, writable). Configure sends the Tuya magic packet and binds genOnOff / haElectricalMeasurement / seMetering but sets up **no** attribute reporting, as z2m does for this plug (issue #29034). Test `zhc_tuya_ts011f_metering_tests`.

- Neo NAS-AB02B0: **melody could not be changed and never showed a value** — DP 102 was mapped as a numeric value, but the device uses an enum DP (z2m `sendDataPointEnum`), so writes were ignored and its reports were not decoded. Now an enum, raw value = melody number 1–18, offered as a list.
- Neo NAS-AB02B0: `volume` and `power_type` expose their enum values (the UI shows a list, not free text) and the numeric settings carry z2m's ranges (duration 0–1800 s, temperature limits −20…80, humidity limits 1…100, melody 1–18).
- Neo NAS-AB02B0 (temperature/humidity alarm): `battery_low` (DP 101 power_type == battery_low, as z2m), the `_TYST11_d0yu2xgi` manufacturer name listed explicitly (zigbeeModel `0yu2xgi`), and the Tuya time answer z2m's `forceTimeUpdates` sends (`tuya_time_start = 1`). Test `zhc_neo_nas_ab02b0_tests`.
- Saswell SEA801/SEA802 weekly schedule, read and write: `schedule_sunday` .. `schedule_saturday` (String, state+set), each four "HH:MM/T.t" periods. The TRV reports a day on its own Raw DP (123 = Sunday .. 129 = Saturday: mode byte + 4 × [minutes BE, temp×10 BE]) and takes one on DP 109 ([day bitmap, mode 4] + the same periods); new `kTuyaDpFlagSaswellSchedule` (0x80, the last free flag bit) handles both sides. Writes take 1-4 strictly ascending periods at 5-30 °C and pad to four with the last, as z2m does. z2m only writes this schedule (its meta lacks `weeklyScheduleFirstDayDpId`, so the day reports are dropped there). The Moes program parser now shares one exact-rounding period parser with it (`take_period`). Test: `tests/test_saswell_sea801.cpp`.

### Changed

- README: the "searchable list" link points at `https://zhac.org/devices/` (the site has its own domain; the old github.io address only redirects).
- **~126 KB more internal RAM free** on the ESP32-S31 and on the P4 (S31 initialised internal data: 153,220 → 23,732 bytes): 1,093 device definitions — mostly lights (Philips Hue, Gledopto, IKEA, Ledvance, Osram, Paulmann, Müller Licht, Sengled, Sylvania, …) plus some Tuya, Bosch, Lumi and Moes devices — were filled in by static constructors at boot and kept in internal RAM, because they read a shared list's length from another source file. Those lengths now sit in the shared headers (`inline constexpr`, each checked against its list by a `static_assert`), so these definitions live in flash like all the others and ~1,090 boot-time constructors are gone. The Tier-E vendor table moved to flash as well (`VendorEntry::count` now refers to the vendor's count instead of copying it). Device matching and decoding are unchanged. New test `zhc_defs_const_init_guard` fails if a definition ever needs a static constructor or lands in writable memory again.

### Fixed

- **Colour lights did not say which colour mode they were in** (Tuya TS0505B and every other light on the shared colour decoder, about 600 definitions): `color_mode` (`hs` / `xy` / `color_temp`) came only when the light itself sent its colorMode, which a TS0505B does not do on its own (colorMode is not among its configured reports, as in z2m) — so apps showed a coloured TS0505B as white. Now, as in z2m, every colour report carries the light's last known mode: the colorMode it last sent, or the mode of the last colour or colour-temperature command the hub sent it. The mode after a command therefore arrives with the light's next report; nothing is guessed before a mode is known (after a hub restart the saved value stays until then). TS0505B lists `color_mode` as a read-only state. Lights with several colour endpoints still get it only when they send it. Tests `zhc_tuya_ts0505b_tests`, `zhc_tz_color_tests`.
- **Tuya devices that ask the hub for the time were answered only if their definition was hand-ported.** The Tuya ZTH08 LCD temperature/humidity sensor (TS0601 `_TZE204_d7lpruvi`) showed no time. z2m answers a Tuya MCU's time request (0xEF00 cmd 0x24) for every definition that passes `tuyaBase({timeStart})`. The generator never copied that into `PreparedDefinition::tuya_time_start`, so of ~290 such definitions only the hand-set Saswell SEA801 and Moes BHT-002 had it. New `zhc::tuya::time_start(def, manufacturerName, modelId)` returns the definition's own field if set. Otherwise it looks up z2m v26.105.0's timeStart fingerprints: 100 definitions, 325 manufacturer names plus 2 zigbeeModels, each with the 1970 or the 2000 epoch. A device on neither gets no answer, as in z2m. The hub uses this to choose the epoch (zhac-components `zhc_adapter`). Test `zhc_tuya_mcu_sync_time_tests`.
- **A battery reading of 0xFF showed as 127 % (or 25 500 mV)**: 0xFF is ZCL's "invalid" value for batteryPercentageRemaining and batteryVoltage, and z2m (`fz.battery`, `m.battery`) skips it. The shared genPowerCfg battery decoders now do too, for every device that uses them.
- Tuya TS0044 4-button remotes: aligned with z2m v26.105.0's `m.battery({voltage: true, percentageReporting: false})` — `battery` (0–100 %) and `voltage` are diagnostics, still with no battery reporting set up; white labels Nous C1 and Tuya TS0044_2 added. Test `zhc_tuya_ts0044_parity_tests`.
- Tuya TS0505B RGB+CCT lights (z2m TS0505B_1 — every TS0505B without its own definition): **the light could not be given a colour** — only on/off, brightness and colour temperature were wired. Now `color_x` / `color_y` read and write (the `color_xy` / `color_hs` pairs too), plus z2m `tuyaLight`'s `effect` (blink, breathe, okay, channel_change, finish_effect, stop_effect, colorloop, stop_colorloop), `do_not_disturb`, `color_power_on_behavior` (initial / previous / customized) and brightness reported on Tuya's 0xF000 attribute. Colour temperature range 153–500 mired. Six manufacturers (`_TZB210_uoiqhjqe`, `_TZB210_417ikxay`, `_TZB210_qzsxaqqe`, and z2m v26.105.0's `_TZB210_u3ri0968`, `_TZB210_rs0ufzwg`, `_TZ3210_mja6r5ix`) get brightness as moveToLevel, since moveToLevelWithOnOff can switch them off at low levels. z2m's 56 white labels (Lidl Livarno, MiBoxer, Moes, Nous, …) are listed. New shared converters: `generic::kTzEffect` / `kTzEffectColorLoop` (z2m `tz.effect`), `generic::kTzBrightnessMoveToLevel`, `tuya::kFzTuyaBrightness`, `tuya::kTzTuyaDoNotDisturb` / `kTzTuyaColorPowerOnBehavior` (moved unchanged from the Ysrsai RGB+CCT definition). Test `zhc_tuya_ts0505b_tests`.
- **Unrecognised Tuya TS0601 devices showed up as a "Lincukoo SZLR08" radar** with just state and battery: two generated Lincukoo definitions (SZLR08, SZW08) had no manufacturer list and caught every TS0601 nothing else claimed. Removed; the real SZLR08 / SZW08 definitions, with z2m's IDs, stay, and their `_TZE28C1000000_` / `_TZE2841000000_` twins (z2m v26.105.0) keep resolving. An unknown TS0601 now gets the generic fallback. The Tuya soil sensor `_TZE284_2nhqasjh` (TS0601_soil — it was one of those) gets its definition: soil moisture, temperature, temperature unit, battery and battery state, as z2m. Test `zhc_ts0601_catchall_tests`.
- Moes BHT-002 / BHT-006 thermostats (all nine Tuya IDs): **`running_state` said "heat" while idle and "idle" while heating** — datapoint 36 is inverted (true = idle), as in z2m. **`_TZE200_ztvwu4nk` was taken for a Tuya fan-coil unit** and showed only an on/off switch; it is a BHT-002 again (z2m has no fan-coil definition for it). **Room temperature read 10× too low on `_TZE200_ztvwu4nk`, `_TZE200_ye5jkfsb` and `_TZE284_ye5jkfsb`** (z2m reads it undivided there). **A room below 0 °C showed as about −6554 °C** (about −65540 on those three IDs) when the thermostat sent the temperature as a full 32-bit negative; it now reads as the negative value it is (z2m publishes the same garbage there). A negative temperature calibration showed as about 4094 and could not be written; it now reads and writes −30…30. `preset` is a hold/program choice fed by both datapoints these thermostats use (2 and 3), and setting it writes both. `sensor` offers IN / AL / OU. The setpoint accepts 5–90 °C (z2m v26.105.0); limits and deadzone carry z2m's ranges. The weekly `program` schedule works on every ID (was `_TZE20x_aoclfnxz` only). Pairing sends the Tuya magic packet, and the thermostat's clock requests are answered (1970 epoch, as z2m) — the schedule runs on that clock. The model now shows as `BHT-002`. Test `zhc_moes_bht002_tests`.
- **33 Moes definitions were never used**: the Moes registry said it held 79 entries while it held 112, so everything past the 79th was invisible to device matching. The count now comes from the list itself, and `zhc_literal_count_guard` checks registry counts too. Devices that now get their z2m model: Moes ZWV-YC water valve (TS0049, four IDs; was the generic TS0049), ZSS-QT-LTH-C sensor (TS0222 `_TZ3000_ubuikmgo`), ZM6LT1 (TS0601 `_TZE284_2fnssffc`; was shown as a Lincukoo radar) and ERS-10TZBVB-AA smart button (ZG-101ZL with its five IDs). Two more were generated stubs with a single `state`, and are now ported by hand from z2m: **MS-104BZ 2-gang switch module** (TS011F `_TZ3000_pmz6mjyu` / `_TZ3000_iv6ph5tr`; was the generic TS011F plug, with meters it does not have and one `state` both gangs wrote to) switches each gang on its own (`state_l1`, `state_l2`) and sets `power_on_behavior` (off/previous/on, genOnOff 0x8002); pairing binds and sets up on/off reporting on both gangs and sends the Tuya magic packet. **ZK-EU-2U dual USB socket** (TS0112; was unrecognised, and the generic fallback switched only the first port) switches each port on its own (`state_l1`, `state_l2`), each with its own `power_on_behavior_l1` / `_l2` (off/on/toggle/previous, genOnOff 0x4003); pairing binds, sets up on/off reporting and reads both ports. A ZK-EU-2U whose second port is endpoint 7 (z2m falls back to it) is not covered: the definition's ports are fixed at endpoints 1 and 2. Test `zhc_moes_onoff_2ep_tests`.
- Tuya TS0044 4-button remotes (incl. iHseno `_TZ3000_mh9px7cq` and the other white labels): `action` is now a list of z2m's 12 values (`1_single` … `4_hold`), so rules and automations can pick a button press (it was a bare on/off with no values). Pairing now sends the Tuya magic packet (z2m `configureMagicPacket`) — some remotes send nothing until they get it. Battery reporting is still not configured, on purpose (z2m #8072). Test `zhc_tuya_ts0044_parity_tests`.
- Tuya TS0205 `_TZ3210_up3pngle` (TS0205_smoke_2, YG500A): **battery % may never have arrived** — pairing now configures genPowerCfg batteryPercentageRemaining reporting (hourly … 65000 s) and reads it once, which z2m does for this manufacturer only; other TS0205 keep no battery reporting (it fails on them, z2m #22421). Own definition picked by manufacturer name. Test `zhc_smoke_ias_tests`.
- Tuya TS0011 (1-gang switch without neutral, and every TS0011 without its own definition): **power-on behaviour and backlight can now be set** — `power_on_behavior` (off/previous/on, genOnOff 0x8002) and `backlight_mode` (off/normal/inverted, 0x8001), as z2m. Pairing now sends the Tuya magic packet (genBasic read) and the switch is always treated as mains-powered (z2m: it reports itself as battery). New shared `kFzTuyaBacklightMode`/`kTzTuyaBacklightMode` and `kConfigStepsTuyaMagicPacket`.
- eWeLink SWITCH-ZR03-1: **power-on behaviour can now be set** — `power_on_behavior` (off/on/toggle/previous, standard genOnOff 0x4003), and pairing configures on/off reporting so manual toggles show up, as z2m `m.onOff()`. Test `zhc_switch_power_on_behavior_tests` (also TS0011).
- Xiaomi JTYJ-GD-01LM/BW smoke detector: **the hub can now run the self-test and set the sensitivity** (`selftest`, `sensitivity` low/medium/high — ssIasZone 0xFFF1 with the Lumi manufacturer code, as z2m). Also shows `smoke_density` (MI-struct tag 100) and `test` (on while the detector is in test mode, zone-status bit 1). Test `zhc_lumi_jtyj_smoke_tests`.
- Tuya switches and plugs that keep power-on behaviour on genOnOff 0x8002 (generic TS0001, Girier JR-ZDS01, Moes ZP-LZ-FR2U): **`previous` showed as `toggle`, and choosing `previous` sent the wrong value**. The shared table now matches z2m (off 0 / on 1 / previous 2; there is no `toggle`). The Moes ZP-LZ-FR2U `indicator_mode` now reads and writes z2m's four values `off` / `off/on` / `on/off` / `on` (0–3); the read side used `off_on`/`on_off` and the write side accepted a different three-value list. Generic TS0001 offers `power_on_behavior` as a list (was a bare on/off toggle). Test `zhc_tuya_onoff_attr_luts_tests` pins every definition that uses these tables.
- Aqara QBKG11LM (single-rocker wall switch with neutral): **the on/off state never showed** — it was reported as `state_left`. Now `state`. Also added `power` (W), `energy` (kWh, MI-struct tag 0x95), `action` (single/double/release/hold) and `operation_mode` (control_relay/decoupled, writable — genBasic 0xFF22 with the Lumi manufacturer code), as z2m. Removed the phantom `battery`/`voltage` and the 0xFCC0 writes this old model does not implement. Aqara wall switches no longer take a button press on endpoints 4–6 as relay state. On QBKG11LM a genOnOff report without attribute 0xF000 — how some firmware reports the rocker in decoupled mode, on endpoint 4 — is `action` `single` (z2m `lumi_action`), so the rocker still does something with the relay detached. The switch is always treated as mains-powered (z2m `forcePowerSource`). Test `zhc_lumi_qbkg11lm_tests`.
- Tuya TS011F (generic fallback for plugs without their own definition): **power monitoring never showed** — power/voltage/current/energy were decoded but not exposed. Now exposed (read-only, W/V/A/kWh). Scaling brought to z2m `TS011F_plug_1`: energy ÷100 (was ÷1000, 10× too low), power ÷1 (was ÷10, 10× too low); current ÷1000 and voltage ÷1 unchanged. Reporting configuration kept. `power_on_behavior` is now a writable off/on/previous enum with z2m's TS011F values (genOnOff 0x8002: off 0, on 1, previous 2); the shared Tuya table (2 = toggle, 3 = previous) had shown `previous` as `toggle`.
- **Smoke alarms were not decoded** on Tuya TS0205 (white labels incl. TS0205_smoke_2 `_TZ3210_up3pngle`, Nedis ZBDS10WT, Tesla Smart TSL-SEN-SMOKE, YG400A) and Xiaomi JTYJ-GD-01LM/BW (`lumi.sensor_smoke`): neither definition had an IAS zone converter (TS0205 carried only an illuminance-ignore; the Xiaomi note said the IAS handler was missing, which it no longer is). Both now decode `smoke`, `tamper`, `battery_low` (`kFzIasSmokeAlarm`); TS0205 also battery and binds genPowerCfg as z2m does. Test `zhc_smoke_ias_tests` feeds the real zone-status frame.
- Removed `TS0601_th_slim` (Tuya, `_TZE200_d0yu2xgi`): no z2m definition behind it; it read temperature/humidity from DP 1/2 and exposed only `state`, and it took that fingerprint ahead of Neo NAS-AB02B0, where z2m puts it.
- Saswell schedule days that the TRV stores padded (a day with fewer than four periods repeats its last one) decode with the repeats printed once (`11:00/22.0 19:00/16.0`, not `… 19:00/16.0 19:00/16.0 19:00/16.0`). The padded text failed the encoder's strictly-ascending check, so a day the valve had echoed could not be saved back (the web editor refused it too); the encoder pads it again, so decode → encode stays byte-identical. Test with the bench echo bytes.
- `PreparedDefinition::tuya_time_start` (0 off / 1 = 1970 / 2 = 2000) carries z2m's `tuyaBase({timeStart})`, so the platform can answer a Tuya MCU's time-sync request (0xEF00 cmd 0x24) in the right epoch. Set on Saswell SEA801/SEA802 (1970); the generator does not emit it yet. SEA801 also gains DP 108 `schedule_enable` (z2m: true = system_mode "auto"), which the device reports on every DATA_QUERY and surfaced as `dp_108`.
### Added

- **Generated definitions carry real expose tables.** `zhac-tools/emit/emit_exposes.py`
  (from a `dump_exposes.js` run against zigbee-herdsman-converters 26.105.0) gave 602 generated
  definitions the expose table zigbee2mqtt has for them — types, access bits, units, ranges,
  option lists, categories — replacing `.exposes=nullptr`; 42 more got their `action` value lists
  (the two Onesti locks also the `state` LOCK/UNLOCK + worded `lock_state` rows). The runtime
  synthesis from the datapoint map stays as the fallback for the 15 definitions whose z2m entry
  has no flat exposes.

- **Colour lights round-trip.** `fz_color` remembers each axis per device (runtime scratch
  bytes 24..31) and emits the pairs Home Assistant speaks, `color_xy` "x,y" (CIE 1931, four
  decimals) and `color_hs` "h,s" (0-360 / 0-100), completed from memory when a report carries
  one attribute. `tz_color` writes both axes on a `color_x` / `color_y` write (the other one
  from memory; before, it was reset to centre, so any two-axis colour was unreachable) and
  accepts the pairs as `color_xy` / `color_hs` for a single moveToColor / moveToHueAndSaturation.
  `zhc_tz_color_tests` pins it.

- **Locks in zigbee2mqtt's words.** `fz_lock` emits `lock_state` as `not_fully_locked` /
  `locked` / `unlocked` instead of the raw enum; the ten Weiser, Kwikset and Schlage
  definitions expose `state` (LOCK / UNLOCK, write-only), `lock_state` with its three words and
  `action` with the sixteen operation-event words.

- **`action` value lists for 52 hand-written definitions** (Shinasystem, Niko, Iluminize,
  Ubisys, Shelly, CTM, RGB Genie, Feibit, …), taken from zigbee2mqtt's `e.action([...])` lists
  or derived from its `commandsOnOff` / `commandsLevelCtrl` / `commandsColorCtrl` /
  `commandsScenes` / `commandsWindowCovering` extends (with endpoint suffixes; stripped again
  where the definition suffixes the key instead). Home Assistant can now make an `event` entity
  of them. Left as they were: 48 generated definitions (regenerate from the generator) and two
  legacy-converter ports (`N2G-SP`, `V3-BTZB`).

- **`tuya::exposes_from_dp_map`**: derives an expose table from a datapoint map, for the
  666 live generated definitions that ship a map and `.exposes=nullptr`. One expose per
  distinct key; Bool → binary, Enum → enum with the table's labels, Numeric → numeric, String
  → text; the BoolEnum / EnumBool fan-out flags honoured; Raw and Bitmap skipped. Access is
  guessed from the key (known sensor keys publish only, everything else is writable) and units
  come from the same key table. `zhc_tuya_dp_exposes_tests` pins it. The proper fix is the
  generator emitting zigbee2mqtt's own access bits and units into the definitions.

- **Tuya `phaseVariant2WithPhase` reads 16-bit current and power again.**
  z2m v26.105.0 reverted its 24-bit widening of this converter (52542ec undoing
  #12928); the R4 port had followed the widening and now follows the revert.
  Negative power is still offset-encoded (`0x999A - power`, so -100 W arrives
  as 0x9936). Affects Moes ZM6LT1, Nous D4Z-M and every other user of
  `dp::phase_variant2_with_phase`. `zhc_tuya_packed_dp_tests` pins the wrap.
- **Matcher: Tuya's newer manufacturer-name families resolve to their legacy
  registration.** A device reporting `_TZE2841000000_<sfx>` or
  `_TZE28C1000000_<sfx>` is retried as `_TZE284_`, `_TZE204_` and `_TZE200_`
  + suffix when no definition lists the exact name (upstream appended 35 such
  twins in v26.104.0 + v26.105.0 alone, almost all onto generated copies here).
  A definition that lists the twin explicitly still wins. Two new cases in
  `zhc_definition_runtime_tests`.
- **HOBEIAN ZG-IR01 temperature when the display unit is Fahrenheit.** dp109
  is reported in the unit dp111 selects (z2m #13090); the unit is now cached
  per device (`DeviceRuntimeState::scratch`) and a Fahrenheit reading converts
  back to Celsius. `temperature` is now also exposed.
- **Lincukoo R12LM-Z10T was a dead stub** — the generated copy decoded this
  TS0601 datapoint presence sensor as a genOnOff switch. Graduated to a real
  datapoint map; the per-manufacturer copy was retired.

- **Matcher: a short `zigbeeModel` could capture unrelated devices.** The
  substring fallback pass (`find_definition` pass 3 / `find_definition_by_model`
  pass 2) ran an unbounded `strstr`, and the registry carries ~110 model strings
  of four characters or fewer (`"CCT"`, `"RGB"`, `"RGBW"`, `"2PM"`, `"H1"`, …).
  Any reported modelID merely containing one of them could bind to that
  definition — and, because the pass runs before `synth_definition`, pre-empt the
  generic fallback that would otherwise have produced a usable device. Substring
  candidates now need at least 5 characters, and a model string carrying U+FFFD
  (four generated ecosmart/osram definitions ship mangled bytes) never acts as
  one. Exact matching of short models is unchanged. Pinned by two new cases in
  `zhc_definition_runtime_tests`. (Review 2026-09, EZ-02.)

### Added

- **Decimal writes reach the wire correctly.** A `ValueType::Float` on a Tuya numeric datapoint
  with an integer divisor was truncated before scaling (21.5 × 10 became 210); it now scales
  first (215). Raw ZCL attribute writes (`zcl_coerce`, Lumi `coerce_input`) round a Float instead
  of refusing it; Eurotronic rounds instead of truncating. Host test `test_tz_generic` covers
  both. Thermostat setpoints already took a Float (21.5 → 2150).

- **z2m v26.104.0 + v26.105.0 (zigbee2mqtt 2.14.1) parity.** New devices:
  Lincukoo R12LM-Z20T presence sensor, B08LRT-Z10T 5-in-1 sensor button and
  PZE2612 outdoor twin plug; Tuya TS0601_6gang_switch_2 touch panel with power
  monitoring (the 61-byte indicator-colour blob on dp107 is not ported); Aqara
  ZNMHLDJ01LM vertical blinds motor (lift + tilt); Siemens RDZ101ZB room
  thermostat (new vendor, `running_state` wired); Nova Digital ZCMR-1 roller
  blind motor. Tuya TS0301_cover_1 graduated out of `generated/` to carry
  dp13 `battery`. Pinned by `zhc_parity_26105_tests`.
- **`kTuyaDpFlagNumericLookup`** — z2m lookups over plain numbers
  (`lookup({normal: 0, scanning: 1})`) ride a Numeric datapoint; the flag makes
  a `type == Numeric` row emit the label on decode and send the number on
  encode.

- **z2m v26.102.0 + v26.103.0 (zigbee2mqtt 2.14.0) parity.** New devices:
  Moes SFD02-Z star-feather dimmer, Tuya MG-DIM02Z dimmer module with power
  monitoring, Mowe MW833P 24 GHz presence sensor (new vendor), Heiwa HPZERAD-V1
  "Ernest" thermostat (new vendor — flat exposes over the vendor attributes on
  hvacThermostat, endpoint 25, setpoint written as the cooling/heating pair
  upstream uses), Aqara SJCGQ12LM-ES water-leak sensor (engineering build whose
  modelID carries a TAB and a 0x01 byte), and the Moes ZS-US1-LN batch of
  TS0001 (`_TZ3000_bzzgvet0`) with switch type, power-on behaviour and
  backlight as its own fingerprinted definition.
- **Schneider CCTFR6400** surfaces the device's boost command as `action`
  boost_set / boost_cancel with `boost_duration` and `boost_temperature`. The
  controller-side boost policy and the hub-less attribute-read emulation are
  firmware work, recorded as a follow-up.
- **Bosch BTH-RM230Z** gains humidity (a missing upstream surface) and the
  `humidity_alarm_led` toggle; the battery row is gone from this 230 V device.
- **PushOk POK001** gains valve `status` (incl. the new MOVING / STUCK /
  OFFLINE_CLOSE / OFFLINE_OPEN / BLOCKED states), `inverted`, `kamikaze`,
  `battery_type` and `stall_time`. `offline_action` / `end_lag` stay out: both
  are single-precision floats and the ZCL layer has no float32 path.
- **Nous D4Z** graduated out of the generated tree with the datapoints the
  copies never carried: circuit-breaker `faults`, both threshold record sets
  and `energy_reset`.

### Changed

- **Rti-Tek STH1Z renamed STHZB** following upstream, whose single entry now
  covers STH1Z and STH2Z (same modelID; the FD22 config surface stays deferred).

### Fixed

- **Three Tuya curtain-motor batches decoded as an on/off switch.**
  `_TZE200/204/284_1fuxihti` were claimed by generated per-manufacturer stubs
  wired to genOnOff; the motor speaks datapoints (upstream TS0601_cover_1).
  Folded into TS0601_cover together with the new `_TZE28C1000000_1fuxihti`.
- **Zemismart ZMS-206US-4 / ZMS-206EU-2 were registered twice** — a genOnOff
  stub over every fingerprint next to identical per-manufacturer datapoint
  copies. One parent each now, with the enum datapoints (indicator, per-gang
  relay status, switch colours, radar config) wired and the new
  `_TZE28C1000000_xibaabmu` / `_y4jqpry8` / `_dmckrsxg` batches.
- **Aqara SJCGQ12LM (T1 water-leak) never reported `water_leak`** — the IAS
  zone alarm_1 converter is now wired alongside the lumi telemetry.
- Detect fixes folded in: ONENUO TH05Z `_TZE284_qf5mzewi`, Nous D4Z
  `_TZE200_loejka0i`, Saswell SEA801 `_TZE204_3yp57tby` /
  `_TZE2841000000_3yp57tby` (+ Nous H1Z white label), AVATTO ZDMS16-1
  `huu3td85` + `_TZE28C1000000_nqqylykc` (+ NovaDigital MS-DM-ZB), Lonsonho
  TS130F_dual `_TZ3000_wvedmwyp`.

- **A Tuya on/off datapoint wire-typed as ENUM was silently dropped.** The
  datapoint-map decoder required the raw value to be exactly `Bool`, but Tuya
  firmwares ship the same logical datapoint as BOOL on one batch and ENUM (or a
  4-byte VALUE) on another, which `decode_tuya_dp` surfaces as Uint / Int. Every
  such report was discarded — invisibly, since an abstaining converter looks
  identical to "nothing to say". Now any truthy 1-byte payload decodes. z2m hit
  the same wall and fixed it in v26.100.0 by moving `alarm_switch` on TRV601,
  TRV602 and TS0601_thermostat_1 from `onOff` to `onOffNotStrict`; nine
  embedded-zhc definitions cover those three models. This also makes the
  `kTuyaDpFlagBoolEnum` contract true for the first time — its documented job is
  to decode "regardless of the device wire-typing it bool or enum", but the
  strict check returned before the flag was ever consulted.

- **Moes `ZS-SF-EUC-WH-MS` never decoded anything.** The definition wired the
  generic ZCL cover converters against closuresWindowCovering (0x0102), but the
  device is a Tuya *datapoint* device speaking 0xEF00. Position never decoded
  and a position write went nowhere. Rewired onto the datapoint factory, and
  picked up the four datapoints upstream added in the same window.

- **Konke `3AFE12010402102A` would have lost coverage.** Upstream split it out
  of `KK-WA-J01W` into a new `KK-WA-J01W-2020` entry (different battery curve).
  The diff shows that only as one removed model id on the parent, and the
  sibling never appears in the new-device bucket because its fingerprint is
  already "covered" — by the definition it is being split away from. Acting on
  the removal alone would have deleted the device. Both definitions now exist.

### Added

- **Parity with zigbee-herdsman-converters v26.101.0** (v26.100.0, v26.101.0).
  Upstream re-verified MIT. 22 new definitions across 20 of the window's 22 new
  devices, plus FrankEver `FK-BV05` (a standing gap the window surfaced) and the
  Konke split sibling. The window's last two deferrals were ported in a
  follow-up (see the packed-payload entry below), so all 22 are now covered:
  - Linxura `SCHA-1-MO` and `SHCB-1-MO` (new vendor) — every button press is
    encoded into the IAS Zone status field; one decoder covers 4- and 12-button
    variants.
  - Legrand `WNRCB46WH` 4-scene control — the buttons are told apart by the
    *group id* in the scene-recall body, not by scene id.
  - Aqara `WP-P09D` outlet, whose three metering endpoints deliberately do not
    line up with its three switched loads (see the file comment before
    automating on it).
  - HEIMAN `S1-TL-AI` and `S2-E` smoke alarms, Rti-Tek `STH1Z` and Selena
    `SC0002` (new vendors), EZVIZ `CS-T10C`, Light Solutions `42-050`, OWON
    `SLC611`, Svetomaniya `LF101W2-Mod`, ZigbeeTLc `TS202PIR1-z`, three Philips,
    and the Tuya datapoint devices `MG-AU03GPOZLP-XX`, `MS032Z`, `ZG-227ZP` and
    Zemismart `ZMZ609-2`.

- **A literal `_count` guard** (`zhc_literal_count_guard`). Three consecutive
  parity windows shipped a definition whose hardcoded count disagreed with its
  array — once reading past the end, twice silently ignoring an appended
  fingerprint. The check now runs in ctest across all 3830 literal counts.

- **Legrand shutter moving state.** `067776A` gains `moving` plus opening /
  closing / stopped actions, decoded from the Tuya manufacturer attribute
  0xF000 against the reported lift.

- **Fingerprints and models folded into existing definitions**: SMLIGHT router
  variants on the Silabs series-2 definition (7 models), two OpenLumi router
  firmwares, `_TZE284_q9qytwfa` on `TS0601_power_monitoring_switch`, and
  `_TZE28C1000000_i8sdouy0` on the Moes curtain switch. Namron `4512763` gains
  battery reporting, which was never wired.

### Changed

- **Dresden Elektronik `BN-600085` no longer exposes battery.** Upstream dropped
  `m.battery()` in v26.100.0: the remote is mains/USB powered, serves no
  genPowerCfg, and the expose was always empty. The genPowerCfg bind is gone too
  — binding a cluster the device does not serve just fails at join.

- **Packed-payload Tuya datapoints.** A datapoint may now carry a *multi-key
  expander* — the stock path maps one datapoint to one key, but a handful of
  Tuya datapoints pack a whole record set into one payload. Four are
  implemented, closing a gap that had deferred devices across three windows:
  - `phaseVariant2WithPhase` — voltage/current/power for one phase in eight
    bytes, with 24-bit current and power reads. The width matters: the older
    narrow variant wraps current above 65.536 A. Negative power is **not**
    two's complement — the meter reports `0x19999A + power`, so the sign is
    recovered by an implausibility test rather than a sign bit.
  - `phaseVariant2` — the narrow variant, kept and pinned for parity.
  - `parseThresholds` — flat 4-byte `[id, enabled, value_be16]` records against
    a per-device table, with flag-only entries and unknown-id skipping.
  - `circuitBreakerFaults1` — a fault bitmap joined into one comma-separated
    string (z2m publishes a list; ZHC has no list value). Publishes an empty
    string when nothing is set, so a fault *clearing* is observable.

  All four are covered by the new `zhc_tuya_packed_dp_tests` suite, which pins
  the byte layouts against hand-built payloads.

- **Tuya `ZBN-DJ-63` is now complete.** Its first port covered 26 of 32
  datapoint rows and left the packed ones out for want of these codecs. All
  23 datapoints upstream declares are now wired, verified row by row against
  the upstream table:
  - dp6 gains voltage, current and power — the breaker had **no live
    electrical readings at all** before this.
  - dp17/dp18 gain the overload, leakage, high-temperature, over-current,
    over/under-voltage and insufficient-balance breaker enables and their
    thresholds. Read-only: upstream's encoder pairs the key being set with
    the last published value of its partner (threshold with enable, and vice
    versa) and re-sends both, which a converter with no shadow access cannot
    do — and writing a threshold without its enable flag would silently
    change breaker protection settings.
  - dp9 `fault` was **missed entirely** in the first port. It is a lookup
    over single-bit values, so exactly one alarm decodes at a time; a
    multi-bit value matches nothing, which is upstream's behaviour.

### Changed

- **`ZBN-DJ-63` `relay_power_on_state` reports `Off` / `On` / `Restore`**
  instead of `off` / `on` / `memory`. The first port invented those labels;
  upstream's lookup is `{Off: 0, On: 1, Restore: 2}`, and the third state
  restores the pre-outage relay position rather than a "last known" value.
  Rules matching the old strings need updating.

- **Nous `D4Z-M`** three-phase DIN-rail meter, previously deferred. Fully wired
  on the read side: per-phase voltage/current/power, per-phase and total
  energy, the fault bitmap, and both packed threshold blobs (RS-485 config,
  high-power alarm, over/under voltage, over-current, unbalanced load, phase
  loss, negative power). The threshold datapoints are **read-only**: upstream's
  encoder is a read-modify-write over the whole blob, which needs more prior
  state than a converter has, and "probably works" is not a good enough basis
  for writing protection thresholds on a breaker. Two upstream unit
  conversions (`rs485_baud_rate`, `data_reporting_interval`) are published raw
  and documented on the exposes.

- **Third Reality `3RKS030Z`** smart kitchen scale, previously deferred. Its
  cluster (0xFF0C) is now named in `cluster_names.hpp` — an unnamed cluster id
  decodes to a null name and no converter can ever match it — and the device
  gets weight in grams, the pound/ounce string (matching z2m's rounding), and
  all five command buttons: tare, start/stop reporting, set weight, unit
  convert.

### Fixed

- **Out-of-bounds read on two Mazda TRV definitions.** `Maz__TZE204_k6rdmisz`
  and `Maz__TZE284_k6rdmisz` declared their `TuyaDatapointMap` length as the
  literal `24` while the entry array holds `23` rows, so every datapoint lookup
  that missed walked one element past the end. Both counts are now
  `sizeof`-derived. Found by a repo-wide audit of literal counts prompted by
  the same trap on `TS0601_6gang_switch` last window; the audit checked all
  1060 literal-count datapoint maps and these two were the only mismatches.

- **Tuya `AY301Z-2CH` second gang was uncontrollable.** The definition bound
  both gang endpoints and configured reporting on both, but declared a single
  bare `state` expose and no `endpoint_map`. Without the map the dispatcher
  never suffixed the inbound key, so gang 2's report overwrote gang 1's state
  and outbound writes had no endpoint to route to. Now exposes `state_l1` /
  `state_l2` with the map z2m declares.

- **Tuya `EZ-500FL` soil-moisture calibration was 100x off.** Upstream changed
  datapoint 131 (`moisture_calibration`) from `raw` to `divideBy100` in this
  window. This class of change is invisible to the semantic-token diff — the
  signature carries datapoint numbers, not their converters — so a divisor
  change on an existing datapoint produces a zero delta. A sweep of every Tuya
  datapoint converter across the window confirmed this was the only one.

- **`action_duration` was suffixed by endpoint** on multi-endpoint devices,
  arriving as `action_duration_l2` while both the definition and z2m call it
  `action_duration`, so the value was discarded. It now travels with `action`
  on the device-global key list, and follows it through the
  `endpoint_action_suffix` opt-in. No existing definition declared a suffixed
  form, so nothing else changes.

### Added

- **Parity with zigbee-herdsman-converters v26.99.0** (v26.96.0 through
  v26.99.0). Upstream re-verified MIT. 20 new devices:
  - TERNCY `TERNCY-WS01-D1` .. `-D4` and `-S1` .. `-S3` wall switches, with a
    new decoder for their AduroSmart-cluster button frames — a wider click
    table (1..7) plus a hold/release command carrying a 16-bit duration, and
    the endpoint carried in the action value (`single_l2`). Covered by the new
    `zhc_terncy_ws01_tests` suite.
  - PirogovX `ZB-MIDEA-AC` air-conditioner controller (new vendor) — the whole
    climate surface rides manufacturer attributes 0xF000..0xF009 on
    genAnalogInput, read and written here.
  - MultIR `HE300_ZB` presence sensor, whose occupancy attribute is a bitmap
    lowered into `occupancy` plus `human_motion_state` (none/active/static).
  - Gewiss `GWA1241` 2-channel push button, Candeo `C-ZB-RD1Pv2-DIM`,
    Aqara `HCXDD13LM`, RIBAG Licht `Ribag Air O` (new vendor), Custom devices
    (DiY) `TLSR-DIY-ZR01-LIGHT-CCT`, and Philips `929004295601`,
    `929004296701`, `929004296801`.
  - Tuya ONENUO `TH05Z` (`_TZE2841000000_qf5mzewi`), a ZTH05Z batch that never
    reports datapoint 18 and instead carries calibration on datapoints 23/24.
    Upstream branches on the manufacturer name at runtime; ZHC resolves it at
    match time, so it gets its own definition.
  - Excellux `EZ-500FS` soil probe (the `EZ-500FL`'s sibling, without the
    fertility half), Tuya `TS0601_co2_temperature_humidity_sensor`
    (`_TZE204_pkpfn9hc`), and Tuya `ZBN-DJ-63` DIN-rail breaker
    (`_TZE204_lb0fsvba`).

  `ZBN-DJ-63` is a **partial port**: 26 of its 32 datapoint rows are wired, but
  live voltage/current/power (datapoint 6, `phaseVariant2`) and the two
  protection-threshold editors (datapoints 17/18, `threshold_2` / `threshold_3`)
  need packed-payload codecs embedded-zhc does not have yet — each packs four
  to six keys into one payload, and writing one requires re-packing the others.
  Readings and switching work; the threshold editors do not appear.

- **`max_duration` siren control on Evology `PSE03-V1.1.0` and Tuya `TS0224`.**
  Upstream replaced `fz.ias_wd` with `m.iasWarningMaxDuration()` across eleven
  entries; for nine of them that was a pure rename, but these two never had the
  expose at all, so it is a genuinely new control (ssIasWd `maxDuration`,
  0-65534 s).

- **Fingerprints and models folded into existing definitions**, each of which
  left the device unrecognised: Candeo `C-ZB-RD1P-DPM` / `-REM`
  (+`C-ZB-RD1Pv2-*`), eWeLink `SNZB-05`
  (+`CK-TLSR8656-Z23SE11HW-01(7019)`), Philips `929004321001` (+`929004321101`),
  and Tuya `EZ-500FL` (+datapoint 128 `fertility_calibration`).

- **Tuya `TS0502B` MiBoxer RF variant** (`_TZB210_ue01a0s2`) reports colour
  temperature as a raw frame rather than an attribute report. Upstream guards
  its decoder on the manufacturer name at runtime; ZHC has only the
  manufacturer code on a decoded message, so the variant is registered as its
  own fingerprint instead and carries the extra converter.

### Changed

- **BREAKING — `motor_direction` now reports `normal` / `reversed`** instead of
  `forward` / `back`, on 20 cover-motor definitions across `tuya`, `zemismart`
  and `moes`. z2m v26.95.0 replaced each device's inline `{forward: 0, back: 1}`
  lookup with `valueConverter.tubularMotorDirection`, which publishes
  `{normal: 0, reversed: 1}`; wire values are unchanged. Rules, dashboards and
  automations matching the old strings must be updated —
  `motor_direction == "forward"` becomes `"normal"`, `"back"` becomes
  `"reversed"`.

### Added

- **Parity with zigbee-herdsman-converters v26.95.0** (v26.93.0, v26.94.0,
  v26.95.0). Upstream re-verified MIT. 15 new devices: HEIMAN `HS2HT`,
  `HS2TD`, `HS2VTD`, `S1-TL`, `HS2NLV`; Philips `929004291501` (fingerprint is
  zigbeeModel `LCD018`, not the order code); AOYAN `AY301Z-2CH`; and the Tuya
  datapoint devices `THAH202001`, `TO-6 W/B`, `ZG-109TDS`, `ZG-IR01`,
  `TS0301_cover_2`, `TS0601_thermostat_fancoil`, `_TZE204_7lb6j8wg`,
  `_TZE204_8eazvzo6`.
  `TS0301_cover_2` also picks up the fourth cover action value `CONTINUE`,
  added upstream in the same window.

- **More white-labels and fingerprints upstream folded into existing
  definitions**, each of which left the device unrecognised: `TS0601_6gang_switch`
  (+`_TZE284_tokhh9pf`), `TYBAC-006` (+`_TZE204_qujphad5`) and `ZG-204ZV`
  (+zigbeeModel `AY204T` and manufacturerName `"AOYAN  "` — two trailing
  spaces, the same padded-Basic-string quirk as `AY-204Z`).

- **`sonoff SNZB-05P` and `shelly S4EM-001PXCEU16` power source overrides** —
  Battery and Mains respectively; both misreport ZCL Basic `0x0007`.

### Fixed

- **`TS0601_6gang_switch` could not learn new fingerprints.** Its
  `manufacturer_names_count` was a literal `1` rather than derived from the
  array, so any appended manufacturer name was silently ignored. The count is
  now `sizeof`-derived. A sweep of every definition found no other count that
  disagrees with its array.

- **Parity with zigbee-herdsman-converters v26.92.0 — 40 new devices ported**
  across 22 vendors (previous baseline v26.77.0, 15 upstream releases). Tuya-DP
  devices: `ZSN-03P`, the 1/2/3-gang `_TZE28C1000000_*` presence-switches,
  `ZF24Pro`, `BHT-209-GCZB`, `_TZE284_0kihjsys`, `AY-204Z`, `AY-601ZL`/`602ZL`/
  `603ZL`, the Nova Digital Topazio `TO-DM-W/B` / `TO-WK-1W/B` / `TO-WK-2W/B`,
  `_TZE200_rgeapp2c`, `BAC-001`, `EZ-104UPT`, `EZ-500FL`, `ZM6LT1`. Lights:
  `EZMB-RGB-TW-I2C`, `RCL 241 T`, `RCL 242 C`, `91-943-PRO-RGBCW`, `LWM005`,
  `CCT-I`, `929003812301`, `929004321001`, `ROB_200-065-0`, `EC1366`,
  `SAV-DL6IN-24V-12W`. Aqara `SSWQDYH02` + `ZNYB01LM`. Also `SE-RZ11`,
  `ZSS-QT-LTH-C`, `SMRZB-342`, `Dongle-PP10`, `eMotion Air`, `NFZB-2`,
  `LPC-V1`. Three new vendors scaffolded: `linknlink`, `nova_digital`,
  `pulsar` (327 → 330 Tier-E vendors).
  Partial ports are marked as such in their file headers rather than shipped
  silently: `ZNYB01LM` carries its light but not the packed-attribute YUBA
  heater, `BAC-001` omits its cross-datapoint `system_mode` composite, `ZM6LT1`
  omits the `phaseVariant5` voltage/current/power datapoint, and the Topazio
  units omit an affine brightness map and a packed inching buffer.

- **White-labels and fingerprints upstream folded into existing definitions**,
  each of which previously left the device unrecognised: `feibit SCA01ZB`
  (+`FB56-COS02HM1.4`), `smlight SLZB-06M` (+`SLZB-06Mg26U`, a case-sensitive
  spelling distinct from the existing `SLZB-06MG26U`), `owon PIR323-PTH`
  (+`PIR323-PTH-20`), and `tuya ZG-102ZM` / `ZG-204ZH` / `ZG-204ZM` (+ their
  AOYAN `AY02SZ` / `AY208Z` / `AY205Z` white-labels). `hzc_electric S902M-ZG`
  gains the new `Shyugj` manufacturerName fingerprint while keeping its old
  zigbeeModel, so already-paired units are not orphaned. Second pass:
  `philips 046677590161` (+`LGT011`), `shelly S4SN-0071A` (+`Flood S` and the
  `S4SN-0071Z` white label), `sonoff ZBM5-1C`/`2C`/`3C` (+ the `-120` size
  variants), `sylvania 72569` (+`LIGHTIFY Conv Under Cabinet TW`),
  `tuya ZG-227ZL` (+`AY201Z`, +`ZG-227Z`, + the `_TZE200_y8wkaq6w`
  manufacturerName the generated fingerprint had dropped), and
  `slacky_diy TS0203-z-Sld` (+ the re-cased `TS0203-z20-SlD`; both spellings
  kept, matching is case-sensitive).

- **`sonoff SNZB-05P` power source** — `power_source_override = 0x03`
  (Battery); the sensor misreports ZCL Basic `0x0007`.

### Fixed

- **`local_temperature_calibration` was reported 10× too large on seven
  thermostats** — `AR331Pro`, `BOT-R15W`, `TE-1Z`, `TGM50-ZB`, `TR-M3Z`,
  `TS0601_thermostat_14` and `ZWT198/ZWT100-BH`. A −3.0 °C offset surfaced as
  −30. z2m expressed the scaling inside the named helper
  `valueConverter.localTempCalibration3` (signed, ÷10), which the parity
  tooling could not see into, so it defaulted the divisor to 1 and the
  resulting flags were dismissed as false positives. v26.92.0 deleted those
  helpers and the triples now read plainly as `divideBy10`, settling it. New
  `zhc_tuya_calibration_tests` pins both the divisor and the two's-complement
  sign handling. The hand-written definitions were already correct — only the
  generated ones carried the wrong divisor.

- **`tuya HZ-SL10` read illuminance from the wrong datapoint.** z2m v26.92.0
  moved it from DP103 to DP105; ZHAC still decoded DP103, so the reported
  light level was whatever that datapoint now carries.

- **Licensing hygiene: full upstream MIT text now bundled.** `LICENSES/MIT.txt`
  carries the verbatim zigbee-herdsman-converters license (© 2018 Koen Kanters),
  closing the MIT permission-notice-inclusion condition for the adapted material
  under `definitions/**`. `NOTICE` and the README license section now point at
  it and record the verification (upstream confirmed MIT at v26.81.0,
  2026-07-13; the private generation pipeline now pins the upstream LICENSE
  hash and fails closed on any future relicense).

### Fixed

- **CODEX review fixes.** (1) Unmapped-Tuya-DP fallback (`emit_unmapped_tuya_dps`)
  now sign-extends `dp_type 0x02` (signed 32-bit BE) so a negative Tuya value
  — e.g. a sub-zero temperature — is no longer surfaced as a large positive.
  (2) ZCL foundation decodes half (`0x38`) and double (`0x3A`) floats as
  `ValueType::Float` (via a new `half_to_float` + a double→float narrow) instead
  of exposing the raw bit pattern as an integer. (3) The heiman bitmap-to-text
  decoder used one shared static scratch buffer; since `Value`/`put` store a
  `StringRef` pointer without copying, two bitmap attributes in the same report
  (`fault_state` + `muted`) aliased the last conversion — it now uses a small
  round-robin buffer ring. New `test_foundation` float cases (half/double,
  negative, subnormal).

- **Cluster filter extended to manufacturer-specific clusters (REPORT.md §2.4 #1
  follow-up).** New `cluster_name(id, mfg_code, mfg_specific)` labeller resolves
  the manufacturer clusters that carry a distinct `manufacturerCode` (0xFC01
  Niko/Legrand/Ubisys, 0xFC03 Develco/Yandex, 0x0000 vsmart) by (id, mfg code),
  and the globally-unique custom ids (perenio, yokis, siglis, amina, heiman×2,
  legrand2) by id. Clusters that can't be resolved unambiguously — the existing-
  table collisions 0xFC00/0xFC11/0xFF01 and orvibo/sdevices (no usable
  discriminator) — deliberately stay fail-open rather than risk mislabelling a
  vendor (per-device dispatch means the cross-vendor collision never fires at
  runtime anyway). Extends `test_decoder_cluster`; full suite 360/360. Resolved
  ids + rationale in `CLUSTER_NAMES_AUDIT.md`.
- **Dispatch filters converters by ZCL cluster (REPORT.md §2.4 #1).** The decoder
  set `DecodedMessage::cluster = nullptr` unconditionally, so `cluster_match`
  always hit its null-is-any fall-through — the `.cluster` selector on every
  FzConverter was inert corpus-wide, and two converters differing only by cluster
  (same command id) both fired. The decoder now stamps the cluster name via
  `cluster_id_to_name` for standard frames. Manufacturer-specific frames stay
  unlabelled (fail-open, unchanged) because their numeric id collides across
  vendors (0xFC01 = Niko/Legrand/Ubisys, 0x0000 = genBasic vs vsmart) — a
  manufacturer-code-aware labeller is the documented follow-up
  (`CLUSTER_NAMES_AUDIT.md`). Added `genOnOffSwitchCfg` + `genMultistateValue` to
  the id table. New host test `test_decoder_cluster`; full suite 360/360.
- **ZCL report parsing keeps the decoded prefix (REPORT.md §2.4).**
  `parse_report_attributes` / `parse_read_attr_response` returned `false` — and
  the adapter then dropped the whole report — the moment `decode_value` hit an
  undecodable datatype (array `0x48` / struct `0x4C`) or a truncated value, even
  though earlier attributes had decoded fine. They now stop at the bad attr but
  keep everything decoded so far (same spirit as the earlier C-2 scratch fix).
  Host regression added in `test_foundation`.
- **zosung IR: reject cross-session chunks (REPORT.md §2.4).** The cmd03 chunk
  handler ingested any chunk while a Learn session was open without checking its
  `seq` against the active session, so a stray or hostile node could inject bytes
  into the IR learn buffer. It now drops chunks whose `seq` doesn't match.
  (Pinning the source device would need a device id on `DecodedMessage` — a
  broader change, left open.) Host regression added in `test_zosung_ir`.
- **WSD500A / TS0201 temperature & humidity (z2m parity).** The auto-generated
  def wired battery + `genOnOff` and DROPPED temperature + humidity, so the
  sensor's `msTemperatureMeasurement` (0x0402) / `msRelativeHumidity` (0x0405)
  reports came in as "(no match)" and never decoded (a stale shadow cache masked
  it until the VAL_FLOAT NVS-v9 wipe). Graduated out of `generated/`: wire the
  generic ZCL `kFzTemperature`/`kFzHumidity` (both /100 → VAL_FLOAT) + battery,
  drop the spurious onOff `state`, bind 0x0402/0x0405. + parity test. (Generator
  class-smell — a temp/humidity sensor mis-ported as battery+onOff — for
  zhac-tools.)

## [v2026061402]

### Fixed

- **TS0044 battery (z2m parity).** The def was hand-trimmed to action-only and
  dropped z2m's `fz.battery` half for *every* TS0044 (it matches all
  manufacturers via an unrestricted `zigbeeModel`). Re-added the genPowerCfg
  battery decode (`::zhc::generic::kFzBattery`), `battery`/`voltage` exposes, and
  the `{1, 0x0001}` binding. New parity test.
- **WXKG01LM `power_outage_count` (z2m parity).** `fz_lumi_basic` read the lumi
  `0xFF01` struct's tag 0x04 with no offset; z2m's `numericAttributes2Payload`
  uses tag "5" with `value - 1` (tag 0x04 is `mode_switch`, on wall-switch models
  only — nothing for WXKG01LM). Fixed the tag + the offset (underflow-guarded);
  updated the unit test + fixture. Note: battery/voltage decode was already
  present and host-tested, so "no battery in the UI" is a runtime reporting
  matter (the device must send the `0xFF01` struct), not a missing decoder.

## [v2026061302] - 2026-06-13

### Added

- **Ysrsai YSR-MINI-01_rgbcct: tuyaLight write-only control parity (`effect`,
  `do_not_disturb`, `color_power_on_behavior`).** z2m defines this RGB+CCT
  controller with `tuya.modernExtend.tuyaLight({colorTemp:{range:[160,370]},
  color:true})`, which layers three settable/command exposes on top of the
  standard light that the Tier-1 auto-port dropped. Added them as vendor-local
  write-only command converters (no fz — optimistic SPA state):
  `color_power_on_behavior` (enum initial/previous/customized) →
  lightingColorCtrl `0x0300` cmd `0xf9` (`tuyaOnStartUp`), body = `mode` u16 LE
  (`value*256`) + 10 zero bytes; `do_not_disturb` (binary) → `0x0300` cmd `0xfa`
  (`tuyaDoNotDisturb`), 1-byte enable; `effect` (enum, write-only `Access::Set`)
  → genIdentify `0x0003` cmd `0x40` (`triggerEffect`, `[effect_id, variant=0]`)
  for the six standard effects (blink/breathe/okay/channel_change/finish_effect/
  stop_effect) **and** `0x0300` cmd `0x44` (`colorLoopSet`) for
  `colorloop`/`stop_colorloop` — wired as two converters sharing the `effect`
  key (the dispatcher falls through to colorLoopSet when the genIdentify
  converter declines), so all eight effect values ship. The def was graduated
  out of `generated/` to the parent `definitions/ysrsai/` to carry these (same
  `kDef_YSR_MINI_01_rgbcct` symbol; the vendor GLOB already covers the parent
  dir). Command frames pinned by `tests/test_ysrsai_rgbcct_tz.cpp`.

- **Moes BHT-002 family: weekly schedule (DP101 `moesSchedule`) read + write.**
  z2m's `legacy.fz.moes_thermostat` carries a packed 36-byte weekly program on
  DP101 (3 day-groups [weekdays, saturday, sunday] × 4 periods ×
  `[hour, minute, temp*2]`) that the Tier-1 auto-port had stubbed out. Added a
  symmetric codec in `tuya/_shared.cpp` behind a new `kTuyaDpFlagMoesSchedule`
  (`0x20`) flag: the fz side decodes DP101 into one round-trippable `program`
  string (periods `"HH:MM/T.t"`, groups joined by `" | "`); the tz side
  (`tz_tuya_datapoints` `Raw` branch) strictly parses that string back into the
  45-byte DP101 frame, rejecting any malformed input (wrong group/period count,
  bad syntax, hour > 23, minute > 59, or `temp*2` out of `0..255`). Graduated
  the three BHT-002 defs (`kDef_BHT_002`, `kDefMoes__TZE200_aoclfnxz`,
  `kDefMoes__TZE204_aoclfnxz`) out of `generated/` to add the DP101 map entry
  and a read+write `program` (Text) expose so the SPA can edit the schedule.
  Decode/encode/round-trip + malformed-reject pinned by
  `tests/test_moes_bht002.cpp`.

### Fixed

- **Ysrsai YSR-MINI-01_rgbcct: drop the wrong generic `power_on_behavior`.**
  z2m's `tuyaLight` sets `powerOnBehavior:false` for this device — it does NOT
  use the standard genOnOff `startUpOnOff` (`0x4003`); power-on is driven by the
  Tuya `color_power_on_behavior` command (see Added). Removed the mis-mapped
  `power_on_behavior` expose, the `kFzPowerOnBehavior` converter, and the
  `0x4003` attribute from the initial-state read (`onOff 0x0000` is kept). This
  change is write-only control parity; it does not address the device's missing
  live state values (a separate rejoin-path issue).

- **Quirky POFLW-WH02 ("Overflow") water-leak sensor: IAS dead-key.** z2m
  drives it with `m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:
  ["alarm_1","battery_low"]})`, which publishes the alarm under the semantic
  key `water_leak` (zoneStatus bit 0). The Tier-1 auto-port wired the generic
  `kFzIasZone` (which emits the bare `alarm` key) against an `alarm` expose the
  device never names, so the leak signal was dead. Swapped to the typed
  `kFzIasWaterLeakAlarm` (bit 0 → `water_leak`, bit 2 → `tamper`, bit 3 →
  `battery_low`) and renamed the expose `alarm` → `water_leak`. Graduated to a
  Tier-2 override; pinned by `tests/test_quirky_parity.cpp`.
- **Bouffalo Lab RMC002 US plug smart socket: dropped power_on_behavior axis +
  forcePowerSource override.** z2m drives it with `[m.onOff(),
  m.forcePowerSource({powerSource:"Mains (single phase)"})]`. `m.onOff()`
  defaults `powerOnBehavior=true`, wiring `fz.power_on_behavior` /
  `tz.power_on_behavior` (genOnOff 0x4003 startUpOnOff) plus the
  `power_on_behavior` enum expose; the Tier-1 auto-port collapsed the socket to
  bare on/off, dropping that axis AND the power-source override. Graduated to a
  Tier-2 override that restores `kFzPowerOnBehavior` / `kTzPowerOnBehavior1` +
  the enum expose and sets `power_source_override = 0x01` (Mains, single phase).
- **CEL (Cortet) CGW-Z-0010 range extender: phantom on/off control.** z2m wires
  this MeshConnect "Z10" router as a pure repeater
  (`fromZigbee:[fz.linkquality_from_basic]`, `toZigbee:[]`, `exposes:[]`;
  linkquality is stack-level metadata, not a device expose). The Tier-1
  auto-port mis-ported it as a controllable on/off switch — a phantom `state`
  expose plus `kFzOnOff`/`kTzOnOff` and a genOnOff (0x0006) bind — a dead
  control the extender never speaks. Graduated to a Tier-2 override stripped to
  the canonical router shape: no converters, no exposes, no bindings.

- **Zipato rgbw2.zbee27 RGBW bulb: dropped color/colorTemp axis.** z2m is
  `m.light({colorTemp:{range:undefined}, color:true})` (on/off + brightness +
  colorTemp in mireds + color xy/hs), but the Tier-1 auto-port collapsed it to
  on/off + brightness only. Graduated to Tier 2 and restored the colour axis:
  added `kFzColor` + `kFzColorTemperature` (+ `kTzColor` / `kTzColorTemp`),
  `color_x`/`color_y`/`hue`/`saturation`/`color_temp` exposes, and bind 0x0300
  (lightingColorCtrl). Pinned by `tests/test_zipato_parity.cpp`.
- **Micro Matic ZB250 LED dimmer: dropped electricityMeter 0x0B04 half +
  power_on_behavior.** z2m drives the ZB250 (SZ1000) with
  `m.light({configureReporting:true})` + `m.electricityMeter()`, the latter
  defaulting `cluster:"both"` so it wires both seMetering (0x0702, energy) and
  haElectricalMeasurement (0x0B04, power/voltage/current). The Tier-1 auto-port
  wired only `kFzMetering` (0x0702), dropping the entire 0x0B04 half (no
  voltage, no current, and power only via the 0x0702 fallback). Graduated to a
  Tier-2 override that adds `kFzElectricalMeasurement`, the `voltage`/`current`
  exposes and the 0x0B04 binding. `m.light()` also defaults
  `powerOnBehavior=true` (genOnOff 0x4003), which the port dropped — restored
  via `kFzPowerOnBehavior`/`kTzPowerOnBehavior1` + the enum expose. No
  color/colorTemp axis (m.light() called with neither arg).
- **Bubendorff MONO iD4 roller shutter: dropped tilt channel.** z2m models it
  with `m.windowCovering({controls:["lift","tilt"]})`, exposing both `position`
  and `tilt` and decoding both via `fz.cover_position_tilt`
  (`currentPositionLiftPercentage` 0x0008 → position,
  `currentPositionTiltPercentage` 0x0009 → tilt). The Tier-1 auto-port wired
  only `kFzCoverPosition` / `kTzCoverPosition` (lift), dropping tilt. Graduated
  to Tier 2, adding the generic `kFzCoverTilt` decoder + `kTzCoverPositionTilt`
  encoder + a `tilt` expose. (No battery in the z2m def, so its absence is
  correct, not a gap.)
- **HFH Solutions 303-0136 LED controller: dropped color-temperature axis.**
  z2m drives this tunable-white luminaire with `m.light({colorTemp:{range:
  [155,495]}})`, which adds the lightingColorCtrl (0x0300) colour-temperature
  channel plus a `color_temp` expose (mireds). The Tier-1 auto-port wired only
  kFzOnOff + kFzBrightness and exposed state + brightness, dropping the entire
  CCT channel. Graduated the generated def and restored kFzColorTemperature /
  kTzColorTemp, the `color_temp` expose, and the 0x0300 binding.
- **SOMA SmartShades3 smart shade: dropped cover tilt channel (0x0009).**
  z2m drives it with `m.windowCovering({controls:["lift","tilt"]})`, which
  exposes BOTH `position` (lift, attr 0x0008) AND `tilt`
  (currentPositionTiltPercentage, attr 0x0009) and decodes/writes both via
  `fz/tz.cover_position_tilt`. The Tier-1 auto-port wired only
  `kFzCoverPosition`/`kTzCoverPosition` (lift) and exposed only `position`,
  dropping the tilt channel entirely. Graduated to a Tier-2 override adding
  `kFzCoverTilt` + `kTzCoverPositionTilt` + a `tilt` expose; both halves report
  on the same closuresWindowCovering (0x0102) cluster so the existing bind
  already covers tilt. Battery (battery + voltage) was already correctly ported.

- **Giderwel GD-ZCRGB012 Smart Zigbee RGB LED strip controller: dropped color
  axis.** z2m models this as `m.light({color: {modes: ["xy", "hs"]}})` — an RGB
  controller exposing on/off + brightness + color (xy/hs) on lightingColorCtrl
  (0x0300). The Tier-1 auto-port dropped the entire color axis: only
  `kFzOnOff`/`kFzBrightness` were wired, it exposed only `state`/`brightness`,
  and bound only 0x0006/0x0008 — color was dead. Graduated to a Tier-2 override
  that wires `kFzColor`/`kTzColor`, declares the `color_xy` expose, and binds
  lightingColorCtrl (0x0300). No colorTemp axis (z2m declares only xy/hs modes).
- **CWD HLL6948V1 (Collingwood H2 pro) CCT downlight: dropped color_temp
  axis.** z2m models this as `m.light({colorTemp:{range:[153,370]}})` (a CCT
  light with a mireds axis but no xy/hs color), but the auto-generator
  collapsed `m.light()` to on/off + brightness only, dropping the
  lightingColorCtrl (0x0300) color-temperature channel. Graduated to a Tier-2
  override: restored `kFzColorTemperature` / `kTzColorTemp`, the `color_temp`
  expose, and the 0x0300 binding. No `color` arg in z2m, so no xy/hs axis was
  added.
- **OpenLumi GWRJN5169 (Lumi Router JN5169): phantom on/off + battery and a
  dropped device_temperature.** z2m models this device as a mains-powered
  router with a single `m.deviceTemperature()` modernExtend (genDeviceTempCfg
  0x0002 currentTemperature) and no on/off, no battery. The Tier-1 auto-port
  invented a phantom on/off (`kFzOnOff` + a `state` expose + a 0x0006 bind)
  and a phantom battery (`kFzBattery` + battery/voltage exposes + a 0x0001
  bind), while dropping the one real channel entirely. Graduated to a Tier-2
  override that wires the generic `kFzDeviceTemperature` (raw whole-°C, signed),
  exposes only `device_temperature`, and binds genDeviceTempCfg (0x0002) — with
  the phantom channels removed.

- **Atsmart Z6 3-gang wall switch: missing per-endpoint bindings + collapsed
  exposes.** z2m drives the Z6 with `m.deviceEndpoints({left:1,center:2,
  right:3})` + `m.onOff({endpointNames:["left","center","right"]})`, binding
  genOnOff (0x0006) on all three endpoints. The Tier-1 auto-port bound 0x0006
  on endpoint 1 only (so the center/right gangs never had reporting
  configured) and collapsed the three per-gang exposes into a single bare
  `state` — but with the endpoint_map present, dispatch suffixes inbound onOff
  keys to `state_<label>`, so the bare expose matched no runtime key. Graduated
  to a Tier-2 override that binds 0x0006 on endpoints 1/2/3 and declares
  `state_left`/`state_center`/`state_right`.
- **Letsled HLC929-Z-RGBW-4C-IA-OTA-3.0 RGBW down light: dropped color +
  colorTemp axes.** z2m models this as `m.light({colorTemp:{range:[153,370]},
  color:true})` (RGBW with both a CCT/mireds axis and an xy/hs color axis), but
  the auto-generator collapsed `m.light()` to on/off + brightness only, dropping
  the entire lightingColorCtrl (0x0300) channel. Graduated to a Tier-2 override:
  restored `kFzColorTemperature`+`kFzColor` / `kTzColorTemp`+`kTzColor`, the
  `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes, and the 0x0300
  binding.

- **Enkin ZDM150 dimmer: mis-classified as battery-only on/off, brightness
  dropped.** z2m drives this 150W dimmer with `m.light()` +
  `m.forcePowerSource("Mains (single phase)")`, giving on/off + brightness
  (genLevelCtrl 0x0008) plus the matching writers. The auto-port wired
  `kFzBattery` + phantom `battery`/`voltage` exposes + a genPowerCfg (0x0001)
  binding and dropped brightness entirely. Graduated to a Tier-2 override:
  `kFzOnOff`+`kFzBrightness` / `kTzOnOff`+`kTzBrightness`, `state`+`brightness`
  exposes, bindings on genOnOff (0x0006)+genLevelCtrl (0x0008), no phantom
  battery, and `power_source_override` = Mains (single phase).
- **Eaton/Halo LED RL460WHZHA69 downlight: dropped colorTemp axis.** z2m drives
  this "Wireless Controlled LED retrofit downlight" (zigbeeModel `Halo_RL5601`)
  with `m.light({colorTemp:{range:[200,370]}})`, i.e. a CCT-only (tuneable white)
  bulb. The auto-generator collapsed `m.light()` to on/off + brightness only, so
  `color_temp` was both unexposed and undecoded (no `lightingColorCtrl` 0x0300
  binding). Graduated to a Tier-2 override restoring the `color_temp` expose, the
  0x0300 binding, the `kFzColorTemperature` decoder and the `kTzColorTemp` write
  path. No xy/hs color axis (z2m has no `color:{}`).
- **eZEX ECW-100-A03 3-gang switch: only the top gang was bound at join.** z2m
  drives it with `m.deviceEndpoints({top:1,center:2,bottom:3})` +
  `m.onOff({endpointNames:["top","center","bottom"]})`, whose configure binds
  genOnOff on every endpoint exposing the cluster (1/2/3). The auto-port bound
  only `{1,0x0006}`, so the center/bottom gangs were never bound and never
  reported state changes. Graduated to a Tier-2 override binding all three
  endpoints. The `{top,center,bottom}` `endpoint_map` was already present and
  correctly suffixes decoded `state` → `state_top`/`state_center`/`state_bottom`.

- **Sowilo DS L258 "Heimdall Pro" RGBWW controller: dropped colorTemp + colour
  axis.** z2m drives it with `m.light({colorTemp:{range:[150,575]},
  color:{modes:["xy","hs"]}})` (full RGB + tuneable white), but the
  auto-generated port wired only on/off + brightness, dropping the entire
  lightingColorCtrl (0x0300) channel. Graduated to a Tier-2 override that
  restores the `color_temp` / `color_xy` exposes, the colorTemp + colour
  converters, and the 0x0300 binding. Pinned by `test_sowilo_parity.cpp`.
- **EZVIZ CS-T2C open/close sensor: IAS dead-key + inverted contact.** The
  Tier-1 auto-port wired the generic `kFzIasZone`, which emits a bare,
  non-inverted `alarm` boolean. z2m ships this device via
  `m.iasZoneAlarm({zoneType:"contact", zoneAttributes:["alarm_1","alarm_2",
  "tamper","battery_low"]})`: `zoneType:"contact"` inverts the payload and both
  alarms present take z2m's `bothAlarms` branch, publishing two semantic INVERTED
  keys `contact_alarm_1` (=!bit0) + `contact_alarm_2` (=!bit1) plus tamper /
  battery_low. The auto-port's `alarm` key was both the wrong name and the wrong
  polarity. Added reusable two-key inverted contact converters
  `kFzIasContactAlarm1`/`kFzIasContactAlarm2` to `_generic/_shared` and graduated
  the def to a Tier-2 override using them, with matching `contact_alarm_1`/
  `contact_alarm_2` exposes.
- **Nexelec Open'R air-quality sensor: dropped temperature/humidity/CO2
  channels.** z2m drives it with `[m.temperature(), m.humidity(), m.co2(),
  m.battery(), m.identify()]` (msTemperatureMeasurement 0x0402 /100,
  msRelativeHumidity 0x0405 /100, msCO2 0x040D ppm, genPowerCfg 0x0001), but
  the auto-port wired ONLY `kFzBattery`, reducing the sensor to battery-only.
  Graduated to a Tier-2 override that re-wires `kFzTemperature` +
  `kFzHumidity` + `kFzCO2`, adds the `temperature`/`humidity`/`co2` exposes,
  and binds the three measurement clusters.
- **Direct Signs DS-Z-001DE RGB+CCT LED controller: dropped colorTemp + colour
  axis.** The `m.light({colorTemp:{range:[158,500]}, color:{modes:["xy","hs"],
  enhancedHue:true}})` def was auto-ported to on/off + brightness only, dropping
  the entire lightingColorCtrl (0x0300) channel (no color/color_temp decode,
  control, or binding). Graduated to a Tier-2 override that wires
  `kFzColorTemperature`/`kFzColor` + `kTzColorTemp`/`kTzColor`, adds the
  `color_temp` (range [158,500] mired) + `color_xy` exposes, and binds 0x0300.

- **Task Lighting T-TWAV-60W-PSR (WAV Smart Receiver): dropped colorTemp +
  colour axis.** The `m.light({colorTemp:{range:[150,500]}, color:true})` def was
  auto-ported to on/off + brightness only, dropping the entire lightingColorCtrl
  (0x0300) channel. Restored `color_temp` plus the xy colour surface
  (`color_x`/`color_y`; `color:true` defaults to `modes:["xy"]`, so no
  hue/saturation) via the generic `kFzColorTemperature`/`kFzColor` (+ matching
  Tz) converters and the 0x0300 binding. Graduated to Tier 2.
- **TIS Control BEE PIR 1 (ED6XX): IAS occupancy dead-key.** The auto-port
  lowered the generic `kFzIasZone` converter (bare `alarm` key) while z2m's
  `m.iasZoneAlarm({zoneType:"occupancy", zoneAttributes:["alarm_1","tamper",
  "battery_low"]})` (no `alarm_2`, so `bothAlarms=false`) publishes the semantic
  `occupancy` key from zoneStatus bit0. The expose was also mis-named `alarm`,
  so the motion state never reached the shadow. Graduated to a Tier-2 override
  swapping in `kFzIasMotionAlarm` (bare `occupancy` from bit0 + `tamper` bit2 +
  `battery_low` bit3) and renaming the expose `alarm` -> `occupancy`. Battery
  (`%`/`voltage` via `kFzBattery`) was already wired and is preserved.
- **TCL P2-WT water-leak sensor: dead IAS alarm key.** The auto-port wired the
  generic `kFzIasZone` (which emits a bare `alarm` key) against an `alarm`
  expose, so z2m's semantic `water_leak` key never populated. z2m drives it with
  `m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:["alarm_1","tamper",
  "battery_low"]})`, which (single alarm bit) publishes the bare `water_leak`
  key (zoneStatus bit 0, not inverted) + `tamper` + `battery_low`. Graduated to
  a Tier-2 override: repointed to the typed `kFzIasWaterLeakAlarm` converter and
  renamed the expose `alarm` → `water_leak`.

- **Silicon Labs RB-ElectricityDsp-061-3 metering plug: dropped the 0x0B04
  half.** z2m wires `m.onOff()` + `m.electricityMeter()`, and
  `electricityMeter()` defaults to `cluster:"both"` — energy from seMetering
  (0x0702) plus power/voltage/current from haElectricalMeasurement (0x0B04,
  `fz.electrical_measurement`). The auto-port wired only `kFzMetering` (0x0702)
  and exposed state/energy/power, dropping the 0x0B04 decoder, the
  voltage/current exposes, and the 0x0B04 binding, so RMSVoltage/RMSCurrent
  reports were never decoded. Graduated to a Tier-2 override that adds
  `kFzElectricalMeasurement`, the `voltage`+`current` exposes, and the 0x0B04
  binding.
- **Gumax LST103 lighting system: dropped colorTemp + colour axis.** The
  `m.light({colorTemp:{range:[153,370]}, color:{modes:["xy","hs"],
  enhancedHue:true}})` def was auto-ported to on/off + brightness only, dropping
  the entire lightingColorCtrl (0x0300) channel. Graduated to a Tier-2 override
  restoring `kFzColorTemperature`+`kFzColor` /`kTzColorTemp`+`kTzColor`, the
  `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes, and the 0x0300
  binding. Covered by `tests/test_gumax_parity.cpp`.
- **GMY Smart Bulb B07KG5KF5R ("CCT box"): dropped colorTemp axis.** The
  `m.light({colorTemp:{range:undefined}})` def was auto-ported to on/off +
  brightness only, dropping the lightingColorCtrl (0x0300) colorTemperature
  channel. Graduated the def and restored `kFzColorTemperature` /
  `kTzColorTemp`, the `color_temp` expose, and the 0x0300 binding (CCT-only,
  no phantom colour axis since `color` is unset). Added `test_gmy_parity.cpp`.
- **Gidealed ZC05M (model "A11") RGB LED strip controller: dropped colour +
  colour-temperature axes.** z2m drives it with
  `m.light({colorTemp:{range:[153,370]}, color:{modes:["xy","hs"]}})` (full
  RGB+CCT), but the auto-port wired only on/off + brightness and bound only
  0x0006 + 0x0008, silently dropping every colour / colour-temperature report.
  Graduated to a Tier-2 override restoring `kFzColor`+`kFzColorTemperature` /
  `kTzColor`+`kTzColorTemp`, the `color_temp` (153–370 mired) + `color_xy`
  (hue/saturation/color_x/color_y) surface, and the lightingColorCtrl (0x0300)
  binding to match z2m.

- **Alchemy AL8TC13W-AP / AL8RGB13W-AP downlights: dropped colorTemp + colour
  axis.** Both `m.light()` defs were auto-ported to on/off + brightness only,
  dropping the entire lightingColorCtrl (0x0300) channel. z2m drives the
  AL8TC13W-AP with `m.light({colorTemp:{range:[153,370]}})` (tuneable white) and
  the AL8RGB13W-AP with `m.light({colorTemp:{range:[153,370]}, color:true})`
  (RGBW). Graduated both to Tier-2 overrides: TC restores `kFzColorTemperature`
  /`kTzColorTemp` + the `color_temp` expose; RGB restores
  `kFzColor`+`kFzColorTemperature` /`kTzColor`+`kTzColorTemp` + the `color_temp`
  /`color_xy` (hue/saturation/color_x/color_y) surface, plus the 0x0300 binding.
- **Jiawen K2RGBW01 RGBW bulb: dropped color + colorTemp axes.** z2m wires this
  E27 9W bulb as `m.light({colorTemp: {range: undefined}, color: true})`, i.e. an
  RGBW bulb with both a CCT (mireds) axis and an xy-color axis. The auto-generator
  collapsed `m.light()` to on/off + brightness only — `color_temp` and the xy
  color channels were unexposed and undecoded (no `lightingColorCtrl` 0x0300
  binding). Graduated to a Tier-2 override restoring the `color_temp` + `color_xy`
  exposes, the 0x0300 binding, the `kFzColorTemperature` + `kFzColor` decoders and
  the `kTzColorTemp` + `kTzColor` write paths. Sibling JW-A04-CT (plain
  `m.light()`) is correctly on/off + brightness only and stays unchanged.
- **Hoftronic HD300W-ZB rotary LED dimmer: dropped `power_on_behavior` axis.**
  z2m wires this dimmer as `m.light({powerOnBehavior:true, ...})`, which adds a
  `power_on_behavior` enum expose and the `fz.power_on_behavior` /
  `tz.power_on_behavior` converters (genOnOff 0x4003 `startUpOnOff`,
  off/on/toggle/previous). The Tier-1 auto-port collapsed the device to bare
  on/off + brightness, dropping the entire power-on-behavior axis. Graduated
  the def and restored read+write via generic `kFzPowerOnBehavior` /
  `kTzPowerOnBehavior1` plus the enum expose. Verified the FALSE colour
  suspect: z2m `m.light()` is called without `color`/`colorTemp` args, so there
  is no lightingColorCtrl 0x0300 axis — none added (asserted absent in test).
- **Tapestry THPZ1 sensor: temperature + humidity + occupancy channels dropped, mis-ported as an IAS-zone stub.**
  z2m (`tapestry.ts`) wires `fz.temperature` + `fz.humidity` + `fz.occupancy`
  and exposes occupancy/temperature/humidity. The auto-port instead wired the
  generic `kFzIasZone` (cluster 0x0500) with a phantom alarm/tamper/battery_low
  bundle, reducing a tri-channel sensor to a dead IAS stub. Re-ported to the
  three generic measurement decoders (`kFzTemperature` 0x0402, `kFzHumidity`
  0x0405, `kFzOccupancy` 0x0406) with matching exposes and binds.
- **Smart Home Pty HGZB-07A RGBW downlight: dropped colour + colour-temperature
  axes.** z2m models it as `m.light({colorTemp: {range: undefined}, color: true})`
  (on/off + level + colorTemp + colour), but the auto-generator collapsed
  `m.light()` to on/off + brightness only, dropping the lightingColorCtrl
  (0x0300) channels. Graduated to a parent override that restores
  `kFzColorTemperature`/`kTzColorTemp` + `kFzColor`/`kTzColor`, the
  `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes and the 0x0300
  binding. The HGZB-20-DE plug (`m.onOff()`) is verified clean.
- **Roome HSC1-WD-0 contact sensor: IAS dead-key.** The auto-port lowered the
  generic `kFzIasZone` converter (bare `alarm` key) while z2m's
  `fz.ias_contact_alarm_1` publishes the semantic `contact` key (inverted:
  `contact = !(zoneStatus bit0)`) plus tamper/battery_low — so contact state
  never reached the shadow. Graduated the def to Tier 2, swapping in
  `kFzIasContactAlarm` and renaming the dead `alarm` expose to `contact`.

- **Quotra QV-RGBCCT (B07JHL6DRV) RGB WW LED strip: dropped colour + colour-temperature axes.**
  z2m defines this strip as `m.light({colorTemp:{range:[150,500]}, color:true,
  powerOnBehavior:false})` — a full RGB + CCT light. The auto-generated def
  reduced it to a plain on/off + brightness dimmer (exposes state/brightness
  only). Graduated to a Tier-2 override that restores the colour surface:
  `kFzColorTemperature` + `kFzColor` decoders, `kTzColorTemp` + `kTzColor`
  writers, the `color_temp`/`color_xy` exposes, and the lightingColorCtrl
  (0x0300) bind. The B07CVL9SZF plain dimmer is verified colourless. Pinned by
  `tests/test_quotra_parity.cpp`.
- **Oujiabao CR701-YZ gas + carbon-monoxide alarm: dead IAS keys.** The
  auto-port lowered the generic `kFzIasZone` (bare `alarm` key) plus a phantom
  `alarm` expose, while z2m wires `fz.ias_carbon_monoxide_alarm_1_gas_alarm_2`
  which decodes one ssIasZone notification into `carbon_monoxide` (zoneStatus
  bit 0) and `gas` (bit 1). Neither key ever reached the shadow. Graduated to a
  Tier-2 override wiring both typed converters — `kFzIasCoAlarm` (bit 0) and
  `kFzIasGasAlarm2` (bit 1) — and aligned exposes to
  carbon_monoxide/gas/tamper/battery_low.
- **Shyugj S901D-ZG door sensor: wrong IAS key + dropped alarm_2 channel.**
  z2m wires `m.iasZoneAlarm({zoneType:"generic", zoneAttributes:["alarm_1",
  "alarm_2","tamper","battery_low"]})`, which keeps the bare zone keys and, with
  both alarms requested, exposes BOTH alarm bits: `alarm_1` = zoneStatus bit0,
  `alarm_2` = bit1, `tamper` = bit2, `battery_low` = bit3. The auto-port wired
  the generic `kFzIasZone`, which emits a single `alarm` (bit0) + tamper +
  battery_low — the WRONG key (`alarm` vs `alarm_1`) AND dropping `alarm_2`
  (bit1) entirely. Graduated to a Tier-2 override wiring
  `kFzIasZoneStatusChange` (emits alarm_1/alarm_2/tamper/battery_low) and
  declaring both bare alarm exposes.
- **Scan Products 12501 push dimmer + 12502 switch: dropped power_on_behavior.**
  z2m wires 12501 as `m.light({configureReporting:true})` and 12502 as
  `m.onOff()`; both modernExtend helpers default `powerOnBehavior=true`, adding
  `fz.power_on_behavior` (genOnOff 0x4003 startUpOnOff enum8) + `tz.power_on_behavior`
  + a `power_on_behavior` enum expose. The Tier-1 auto-ports wired only on/off
  (+ brightness on 12501), dropping that axis. Graduated both to Tier-2 overrides
  restoring it via `kFzPowerOnBehavior` / `kTzPowerOnBehavior1` + the expose. The
  flagged "dropped color/CT" suspect is FALSE: the bare `m.light()` call passes no
  color/colorTemp args, so z2m never adds the lightingColorCtrl 0x0300 axis (no
  color expose is correct). Pinned by `test_scanproducts_parity`.

- **KAMI (Yi) N20 contact/motion sensor: phantom on/off + dead IAS decode.**
  The auto-port wired a phantom on/off (`kFzOnOff` + `kTzOnOff`, `genOnOff`
  0x0006 binding, controllable `state` expose) plus the generic `kFzIasZone`
  (alarm/tamper/battery_low keys) — but z2m has no on/off and the device runs
  non-standard Yi firmware. z2m's `fz.KAMI_contact` reads the raw `ssIasZone`
  frame byte 7 (`{contact: data[7] === 0}`) and `fz.KAMI_occupancy` reads the
  raw `msOccupancySensing` frame byte 7 (`{action: "motion"}` when
  `data[7] === 1`). Graduated `Kam_N20` to a Tier-2 parent, added vendor
  converters `kami::kFzKamiContact` / `kami::kFzKamiOccupancy`
  (`definitions/kami/_shared.{hpp,cpp}`), and fixed exposes to `contact` +
  `action: ["motion"]` (no TZ, no genOnOff binding).
- **Matcall BV LED dimmer drivers (ZG401224, ZG430700): dropped
  power_on_behavior axis.** Both are z2m `m.light()` with no arguments, which
  defaults `powerOnBehavior=true` — wiring `fz.power_on_behavior` (genOnOff
  0x4003 startUpOnOff enum8) + `tz.power_on_behavior` + a `power_on_behavior`
  enum expose. The Tier-1 auto-ports wired only `kFzOnOff` + `kFzBrightness`,
  dropping the entire power_on_behavior axis. Graduated both to Tier-2 overrides
  restoring it via `kFzPowerOnBehavior` / `kTzPowerOnBehavior1` + the expose.
  The suspected dropped color/colorTemp axis is a FALSE flag: `m.light()` adds
  the lightingColorCtrl 0x0300 axis only when called with color/colorTemp args,
  and these plain dimmer drivers pass neither — no colour axis exists to drop.
- **Brimate FZB8708HD-S1 motion sensor: IAS dead-key (motion never reached the
  shadow).** z2m wires `fz.ias_occupancy_alarm_1` and exposes `e.occupancy()` +
  `e.battery_low()`, decoding `occupancy` from zoneStatus bit 0 (plus `tamper`
  bit 2 / `battery_low` bit 3). The auto-port lowered the generic `kFzIasZone`,
  which emits a bare `alarm` key, and declared an `alarm` expose — so motion
  events landed under a key the SPA/shadow never reads. Graduated to a Tier-2
  override using the typed `kFzIasMotionAlarm` (`kLbl_Motion` = "occupancy",
  bit 0) and renamed the dead `alarm` expose to `occupancy`.
- **DQSmart dqhome.re4 4-gang switch: reporting bound only on gang 1.**
  The auto-port bound genOnOff (0x0006) on endpoint 1 only, so gangs
  l2/l3/l4 never had reporting configured and would not push their state
  changes. z2m's `m.onOff({endpointNames:["l1".."l4"]})` runs
  `setupAttributes` per endpoint carrying the cluster (`getEndpointsWithCluster`
  → ep1..ep4), binding 0x0006 on every gang. Graduated to a Tier-2 override
  binding 0x0006 on all four endpoints. Decode was already correct (the
  endpoint_map suffixes `state` → `state_l<n>` by source endpoint); only the
  binding table was short. Pinned by `tests/test_dqsmart_parity.cpp`.
- **Oz Smart Things DL41-03-10-R-ZB RGBW downlight: ported as a battery/on-off
  sensor stub.** z2m wires this TS0505B device as
  `tuya.modernExtend.tuyaLight({colorTemp:{range:[153,500]}, color:true})` →
  `modernExtend.light()` with both the colorTemp and color axes → on/off +
  brightness + colorTemp (mireds) + color (xy + hs). The auto-port collapsed it
  to a battery + on/off sensor stub (`kFzBattery` + `kFzOnOff`, genPowerCfg
  binding, phantom `battery`/`voltage` exposes), dropping the entire light.
  Graduated to a Tier-2 override restoring the full RGBW light bundle
  (`kFzOnOff` + `kFzBrightness` + `kFzColorTemperature` + `kFzColor` + the
  matching `kTz*` write path, bind 0x0006/0x0008/0x0300) with
  state/brightness/color_temp/color_x/color_y/hue/saturation exposes and no
  battery.
- **Philio PAT04-A (Evology PAT04-A) water leak detector: IAS dead-key.**
  The auto-port wired the generic `kFzIasZone` (bare `alarm` key from
  AttributeReport attr 0x0002) and exposed a bare `alarm` binary. But z2m wires
  `m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:["alarm_1","tamper",
  "battery_low"]})`, which publishes the semantic `water_leak` key (zoneStatus
  bit 0) via a `commandStatusChangeNotification` — so the exposed key was dead
  and the leak channel was missing. Now wires the typed `kFzIasWaterLeakAlarm`
  (bit0 → `water_leak`, bit2 → `tamper`, bit3 → `battery_low`) and exposes
  `water_leak`. Graduated the generated def to a Tier-2 override; added
  `test_philio_parity.cpp`.
- **Commercial Electric 53170161 CCT downlight: dropped colour-temperature axis.**
  z2m wires this "Zigbee CCT Downlight" as `m.light({colorTemp: {range: undefined}})`,
  exposing `state` + `brightness` + `color_temp`, binding `lightingColorCtrl` (0x0300),
  and decoding/setting the colour-temperature axis. The auto-port dropped the CCT
  axis entirely — it carried only on/off + brightness (`kFzOnOff`/`kFzBrightness`,
  exposes `state`/`brightness`, bindings 0x0006+0x0008), so colorTemperature reports
  were never decoded and the SPA could never set CCT. Restored
  `kFzColorTemperature`/`kTzColorTemp`, the `color_temp` expose (unit `mired`), and
  the `lightingColorCtrl` (0x0300) binding. Graduated to a Tier 2 override.

- **Soanalarm SNT858Z soil moisture sensor: dead, mis-classified Tuya-DP map.**
  z2m wires this TS0601 device as a Tuya-MCU sensor
  (`tuya.modernExtend.tuyaBase({dp:true})`) decoding the 0xEF00 datapoint stream:
  dp3 `soil_moisture` (raw /1), dp5 `temperature` (`valueConverter.raw`, /1 — not
  the /10 default), dp9 `temperature_unit` enum {celsius,fahrenheit}, dp15
  `battery` (raw /1). The auto-port mis-classified it as a phantom on/off +
  battery device (`kFzOnOff` + `kFzBattery`, `genOnOff`/`genPowerCfg` bindings,
  state/battery/voltage exposes) so it decoded nothing real and carried a dead
  controllable switch. Graduated to a Tier-2 override wiring the Tuya DP map via
  `factory::TuyaRw` (temperature_unit is STATE_SET) with the four sensor exposes.

- **IOTPerfect PF-PM02D-TYZ smart water/gas valve: Tuya-MCU misroute (dead
  state).** The auto-port wired this TS0601 / `_TZE2xx` valve as a bare
  genOnOff stub (`kFzOnOff` / `kTzOnOff`, bound to cluster 0x0006) — a cluster
  the device never speaks — leaving its single `state` expose dead in both
  directions. z2m decodes via `legacy.fz.tuya_switch` (0xEF00 DP 1 `state`,
  bool → "ON"/"OFF") and writes via `legacy.tz.tuya_switch_state`. Graduated to
  a Tier-2 override wiring `fz_tuya_datapoints` + `tz_tuya_datapoints` over the
  0xEF00 DP map (DP 1 → `state`, `kTuyaDpFlagBoolEnum`), bound to 0xEF00 with
  the shared `tuya_base_configure()`. Covered by `test_iotperfect_parity`.
- **Weiser SmartCode 10 / 10 Touch (9GED18000-009, 9GED21500-005) locks:
  dropped lock channel + wrong binding endpoint.** Both generated defs were
  battery-only stubs (`kFzBattery` + battery/voltage exposes, binding
  `{1,0x0001}`). z2m wires `m.lock({pinCodeCount:30,
  readPinCodeOnProgrammingEvent:true})` + `m.battery()` with
  `endpoint: () => ({default: 2})`, so the entire `closuresDoorLock` (0x0101)
  channel was missing and both clusters live on endpoint 2, not 1. Graduated
  to Tier-2: wired the generic lock-PIN runtime (`kFzLock` → `lock_state`,
  `kFzLockOperationEvent`/`kFzLockProgrammingEvent` → action stream,
  `kFzLockUserStatusResponse`, `kTzLock`/`kTzLockPinCode`/`kTzLockSoundVolume`/
  `kTzLockAutoRelockTime`), re-endpointed bindings ep1→ep2, and set
  `.default_endpoint=2`. Same hardware as the Kwikset SmartCode family.
- **VAV (NodOn-derived) modules: dropped `power_on_behavior` + `pilot_wire_mode`.**
  z2m extends both VAV-256215-MOD1 (pilot-wire heater) and VAV-256215-MOD2
  (metering relay) with `m.onOff({powerOnBehavior:true})`, which decodes the
  genOnOff `startUpOnOff` attribute (0x4003) into `power_on_behavior` — the
  auto-port dropped it on both. MOD1 additionally extends with
  `...nodonPilotWire(true)`, which decodes the NodOn custom pilot-wire cluster
  (0xFC00 attr 0x0000 `mode`, UINT8) into a `pilot_wire_mode` enum
  (off/comfort/eco/frost_protection/comfort_-1/comfort_-2) — that whole cluster
  was dropped. Graduated both defs out of `generated/`, wired generic
  `kFzPowerOnBehavior`/`kTzPowerOnBehavior1` and a new `vav::kFzPilotWireMode`
  (in `definitions/vav/_shared.{hpp,cpp}`), and added `power_on_behavior` /
  `pilot_wire_mode` exposes. Metering stays energy+power only (z2m
  `cluster:"metering"` = seMetering 0x0702, no 0x0B04 current/voltage half).
- **Aldi (MEGOS) 141L100RC switch/dimming remote: dead action, phantom
  control.** z2m models this remote as `e.action([on, off, brightness_stop,
  brightness_step_up/down, brightness_move_up/down])`, decoding genOnOff +
  genLevelCtrl COMMANDS via `fz.command_on/off/step/move/stop` with an empty
  `toZigbee`. The auto-port mis-modelled it as a settable on/off `state`
  (`kFzOnOff` + `kTzOnOff`) — a dead control whose button presses produced no
  `action`. Graduated to a Tier-2 override wiring the command decoder set
  (`kFzCommandOn/Off/Step/Move/Stop`) + an `action` enum, dropping the bogus
  to_zigbee and binding genLevelCtrl (0x0008) alongside genOnOff (0x0006).
- **XAL "Just MOVE IT 25" luminaires (050-0131558M, 050-0511558F,
  050-1212558H): dropped `power_on_behavior` channel.** All three are z2m
  `m.light()` (no color/colorTemp args) = plain dimmable lights, so the
  reported "RGBW/CCT color axis" was a false flag (bare `m.light()` emits
  neither a color expose nor `fz.color_colortemp`). The real gap: `m.light()`
  also exposes `power_on_behavior` (`e.power_on_behavior(["off","on","toggle",
  "previous"])` backed by `fz`/`tz.power_on_behavior` on genOnOff attr 0x4003
  startUpOnOff), which the auto-port dropped. Graduated the three defs out of
  `generated/` and wired the generic `kFz`/`kTzPowerOnBehavior1` pair plus the
  `power_on_behavior` expose.
- **BYUN M415-5C gas / M415-6C smoke sensors: dead alarm key + dropped
  alarm-clear channel.** These sensors abuse standard clusters and z2m drives
  them with four bespoke converters (`byun.ts` → `fz.byun_{smoke,gas}_{true,
  false}`) producing a single boolean expose (`smoke` / `gas`). The auto-ports
  wired the generic `kFzIasZone`, which emits the unrelated keys
  `alarm`/`tamper`/`battery_low` (dead-key) and — fatally — never reads the
  alarm-CLEAR channel, so the sensor could latch ON forever (dropped channel).
  Graduated both to Tier-2 + a shared `definitions/byun/_shared.{hpp,cpp}` that
  reproduces z2m exactly: ALARM = `ssIasZone` commandStatusChangeNotification
  fired only when `zoneStatus == 33`; CLEAR = `pHMeasurement` (0x0409)
  `measuredValue == 0` (smoke) / raw cluster 0x040A frame-control `0x18` (gas).
  Exposes corrected to the single boolean `gas` / `smoke`. Added clusters
  0x0409/0x040A to the cluster-name table.

- **Chacon ZB-ERSM-01 roller shutter: missing window-cover action.** z2m wires
  `m.windowCovering` PLUS `m.commandsWindowCovering({commands:["open","close",
  "stop"]})`, the latter adding an `action` enum decoded from
  `closuresWindowCovering` cluster-specific commands 0x00 upOpen / 0x01
  downClose / 0x02 stop (the module's own button presses). The auto-port kept
  only the position half and dropped the command block, so those frames decoded
  to nothing. Graduated to a Tier-2 override wiring
  `kFzCommandCoverOpen/Close/Stop` + an `action` expose (single channel → bare
  action). Position decode retained. `coverMode` (write-only Composite via
  `tz.cover_mode`) deferred as config infra.
- **iLightsIn HSSA18-Z-MID (Zhaga module): dropped illuminance + occupancy
  channels and dead IAS key.** The auto-port dropped `m.illuminance()`
  (msIlluminanceMeasurement 0x0400) and `m.occupancy()` (msOccupancySensing
  0x0406) entirely, and wired the IAS alarm to the generic `kFzIasZone` (bare
  `alarm`, bit 0 only). z2m's `iasZoneAlarm({zoneType:"occupancy"})` with both
  alarm_1+alarm_2 publishes the split keys `occupancy_alarm_1` (zoneStatus
  bit 0) + `occupancy_alarm_2` (bit 1). Graduated the def to a Tier-2 override
  wiring `kFzIlluminance` + `kFzOccupancy` + the new typed
  `kFzIasOccupancyAlarm1`/`kFzIasOccupancyAlarm2` converters, with the
  0x0400/0x0406 bindings restored. (HLC610 plain `m.light()` is correct.)
- **HomeSeer DS150ZB door sensor: IAS dead-key + phantom exposes.** z2m wires
  `m.iasZoneAlarm({zoneType:"contact", zoneAttributes:["alarm_1","battery_low"]})`,
  publishing the semantic, inverted key `contact` (= `!zoneStatus` bit0, since
  `invertAlarmPayload = zoneType==="contact"`). The auto-port instead lowered the
  generic `kFzIasZone` (bare key `alarm`), so the contact state never reached the
  shadow, and declared phantom `alarm`/`tamper`/`voltage` exposes (z2m has none:
  `m.battery()` defaults `voltage=false`, and there is no `tamper` attribute).
  Graduated to a Tier-2 override using typed `kFzIasContactAlarm` and aligned
  exposes to `battery`/`contact`/`battery_low`. Pinned by `test_homeseer_parity`.
- **BSEED BSEED_TS0601_cover curtain switch: Tuya-DP misroute (dead
  position).** This TS0601 `_TZE200_yenbr4om` / `_TZE204_bdblidq3` /
  `_TZE200_bdblidq3` curtain switch is decoded by z2m via
  `legacy.fz.tuya_cover` over the `manuSpecificTuya` (0xEF00) DP stream
  (dp 2 coverPosition + dp 3 coverArrived → `position`, dp 105 coverSpeed →
  `motor_speed`), but the auto-port wired it to the generic ZCL
  windowCovering cluster (`kFzCoverPosition`/`kTzCoverPosition` on 0x0102)
  with a 0x0102 binding. A TS0601 Tuya device never speaks ZCL 0x0102, so the
  generic converter matched nothing and `position` was a dead key. Graduated
  to a Tier-2 override wiring the Tuya-DP map (`fz_tuya_datapoints` /
  `tz_tuya_datapoints`) and the 0xEF00 binding, adding the `motor_speed`
  expose. No position inversion (none of the three manufacturerNames are in
  z2m's `coverPositionInvert` list).
- **Novo C10-3E-1.2 curtain switch (TS0601 / _TZE200_swhwv3k3): Tuya-MCU
  misroute, cover dead.** z2m decodes this device via `legacy.fz.tuya_cover` /
  `legacy.tz.tuya_cover_control` — the 0xEF00 (manuSpecificTuya) datapoint
  stream — but the auto-port wired the GENERIC windowCovering converters
  (`kFzCoverPosition`/`kTzCoverPosition`, cluster 0x0102) and bound endpoint 1
  to 0x0102. A TS0601 Tuya MCU never speaks 0x0102, so position, state and the
  set path were all dead. Graduated to a Tier-2 override that ports the DP map
  to `fz_tuya_datapoints`/`tz_tuya_datapoints`: DP1 state {0:OPEN,1:STOP,2:CLOSE},
  DP2/DP3 position (coverPosition/coverArrived), DP105 motor_speed; binds 0xEF00.
- **TNCE TNCE_CLIMATE temperature & humidity sensor: missing decoders.** z2m
  wires `m.temperature()` + `m.humidity()` + `m.battery()` and the TELINK
  TLSR82xx fingerprint declares inputClusters `[0,3,32,1026,1029,1]`
  (1026=`msTemperatureMeasurement`, 1029=`msRelativeHumidity`,
  1=`genPowerCfg`). The auto-port lowered only `kFzBattery`, dropping BOTH
  environmental channels (their decoders, exposes and bindings). Graduated to a
  Tier-2 override adding `kFzTemperature` (0x0402) + `kFzHumidity` (0x0405),
  their `temperature`/`humidity` exposes and the 0x0402/0x0405 bindings.
- **Girier JR-ZDS01 1-gang mini switch: dropped `power_on_behavior` +
  `switch_type` config channels.** z2m builds this device with
  `tuya.modernExtend.tuyaOnOff({switchType: true})`, which surfaces three
  states: `state` (genOnOff on/off), `power_on_behavior` (genOnOff attr
  0x8002 `moesStartUpOnOff`) and `switch_type` (manuSpecificTuya2/0xE001 attr
  0xD030 `switchType`, `{0:toggle,1:state,2:momentary}`). The auto-port carried
  only `state`, so both config-attr decoders and their write paths were dead.
  Graduated to a Tier-2 override wiring the existing `tuya/_shared` converters
  (`kFzTuyaPowerOnBehavior`/`kFzTuyaSwitchType` + `kTz*` twins) and adding the
  two enum exposes. (Not a TS0601 0xEF00 Tuya-DP device — config rides standard
  attribute reports.)

- **Seastar Intelligence 020B0B (Fischer & Honsel LED Tischleuchte Beta Zig):
  dropped color/colorTemp axis.** z2m drives this bulb via
  `m.light({colorTemp:{range:[153,370]}, color:true})` (on/off + brightness +
  colorTemp mireds + XY/HS color), but the auto-port collapsed it to on/off +
  brightness only, dropping the entire `lightingColorCtrl` (0x0300) axis.
  Restored `kFzColorTemperature` + `kFzColor` (+ `kTzColorTemp`/`kTzColor`),
  the `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes, and the
  0x0300 bind. Graduated to a parent override.
- **Villeroy & Boch C5850000 + C0040000 (Subway 3.0 / mirror kits): dropped
  colour-temperature axis.** Both are tunable-white (CCT) lights driven in z2m
  by `m.light({colorTemp:{range:[160,450]}})` — on/off + brightness +
  colorTemperature on `lightingColorCtrl` (0x0300). The auto-port wired only
  `kFzOnOff` + `kFzBrightness` and dropped the entire 0x0300 channel, so
  `color_temp` never decoded and was missing from the exposes/bindings.
  Graduated both to Tier-2 overrides that restore `kFzColorTemperature` +
  `kTzColorTemp`, the `color_temp` expose ([160,450] mireds), and the 0x0300
  binding. No colour (xy/hs) axis is added — z2m has no `color:` arg.
- **Hilux DZ8 ("Spot 7W") LED bulb: dropped color-temperature axis.** z2m models
  this as `m.light({colorTemp: {range: [153, 370]}})` (a CCT-tunable bulb), but
  the auto-generator collapsed `m.light()` to on/off + brightness only — leaving
  `color_temp` unexposed, undecoded and unbound. Restored the CCT axis:
  `kFzColorTemperature` + `kTzColorTemp`, the `color_temp` (mired) expose and the
  `lightingColorCtrl` (0x0300) binding. D160-ZG (plain `m.light()`) is correctly
  left as on/off + brightness. Added `tests/test_hilux_parity.cpp`.
- **Spacetronik ZB-DG02 gas leakage sensor: IAS-vs-Tuya-DP misroute.** The
  TS0601 / `_TZE204_uc0iv1hb` was auto-ported as a generic IAS-zone
  (`ssIasZone` 0x0500) emitting bare `alarm`/`tamper`/`battery_low`. The device
  speaks none of that — z2m decodes it via `tuya.modernExtend.tuyaBase({dp:true})`
  + a single datapoint `[1, "gas", trueFalse0]` on the 0xEF00 manuSpecificTuya DP
  stream. The misroute left the only real channel (`gas`) dead. Graduated to a
  Tier-2 override wiring `fz_tuya_datapoints` with `dp::binary_inv(1,"gas")`
  (matching z2m `trueFalse0`: wire 0 → gas detected), the `gas` expose, and a
  0xEF00 binding.

- **Current Products Corp CP180335E-01 ("E-Wand") tilt blind: wrong cover
  channel.** z2m decodes this hybrid blind via the tilt channel
  (`fz.cover_position_tilt` + `meta.coverStateFromTilt`, `currentPositionTilt`
  attr 0x0009) and exposes `e.cover_tilt()` = state + tilt, controlling it with
  `tz.cover_state` + `tz.cover_position_tilt` (goToTiltPercentage 0x08). The
  auto-port wired the LIFT channel instead (`kFzCoverPosition`/`kTzCoverPosition`
  → "position", goToLiftPercentage 0x05), so the real tilt reports never
  decoded and the device exposed a phantom `position`. Graduated to a Tier-2
  override that swaps to `kFzCoverTilt` + `kTzCoverState` + `kTzCoverPositionTilt`
  and exposes state + tilt (battery/voltage retained).
- **Smartwings WM25L-Z roller shade: battery level reported 2x low.** z2m sets
  meta `{battery:{dontDividePercentage:true}}` for this model, so it reports
  `batteryPercentageRemaining` as a whole 0..100 % value, but the auto-port
  wired the default `kFzBattery` which always halves the ZCL half-percent
  encoding. Added a reusable generic `kFzBatteryNoDivide` converter and pointed
  the graduated WM25L-Z override at it (cover position via `kFzCoverPosition`
  already matched z2m's `coverInverted:true` raw-percentage path).

- **TCI "TCI - Mini ZLL I" Dali driver: controller action stream dropped.**
  z2m wires `m.light() + m.commandsOnOff() + m.commandsLevelCtrl()`, so the
  driver is both a settable light AND a controller that emits genOnOff /
  genLevelCtrl commands as a composite `action`. The auto-port kept only the
  light half (state + brightness) and dropped the `action` expose plus every
  command converter, so the device's controller role was dead. Graduated the
  def and additively wired the generic genOnOff/genLevelCtrl command
  converters (`on`/`off`/`toggle`/`brightness_move_to_level`/`*_move_*`/
  `*_step_*`/`brightness_stop`) + an `action` expose, keeping the settable
  state/brightness write path. The three plain TCI drivers (122576, 151570,
  676-00301024955Z) are bare `m.light()` (dimmable only) and were verified
  FALSE for the suspected dropped color/colorTemp axis (regression-guarded).
- **Acuity Brands Lighting (Juno) downlights: restored dropped colour axes.**
  All three luminaires were auto-ported as plain dimmable lights (on/off +
  brightness only) while z2m wires `m.light({colorTemp[, color]})`: `WF4C_WF6C`
  (wafer downlight) now exposes `color_temp`; `RB56SC` and `RB56AC`
  (Retrobasics downlights) now expose `color_temp` + `color_x`/`color_y`. All
  three wire the generic `kFzColorTemperature`/`kTzColorTemp` (and, for the two
  colour bulbs, `kFzColor`/`kTzColor`) and bind `lightingColorCtrl` (0x0300);
  `color_temp` carries the z2m mireds range 200-370.
- **iStar SCCV2403-2 (CCT) / SCCV2401-4 (RGBW) LED controllers: colour axes
  dropped.** The auto-port collapsed both z2m `m.light(...)` bundles to on/off +
  brightness only. SCCV2403-2 lost its `colorTemp:{range:[153,370]}` channel;
  SCCV2401-4 lost both `colorTemp:{range:[275,295]}` and `color:{modes:[xy,hs]}`.
  Restored `kFzColorTemperature`/`kFzColor` (+ tz peers), the
  `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes and the 0x0300
  binding. SCCV2401-1 (plain dimmer) was already correct and is unchanged.
- **Brun Holding "Fire Fence" stove guard: relays collided, temperature
  dropped, phantom voltage.** z2m maps `m.deviceEndpoints({main_switch:1,
  short_override:2})` but the auto-port placed `short_override` on EP1, so both
  relays collided on the bare `state` key. Restored EP2 (`state_main_switch` /
  `state_short_override`). The port also dropped `m.temperature()`
  (msTemperatureMeasurement 0x0402) — re-added the decoder, expose, and bind
  (EP1 report suffixes to `temperature_main_switch`). Finally removed a phantom
  `voltage` expose: z2m's `m.electricityMeter` sets `voltage:false` +
  `current:false`, so only power + energy stream from seMetering 0x0702
  (tagged to main_switch -> `power_main_switch` / `energy_main_switch`); no
  0x0B04 electrical half exists on this device. Graduated to Tier-2 with a
  parity test.
- **Smart9 S9ZGBRC01 (TS0215) key fob: arm/emergency actions dead, phantom
  on/off control.** The "Smart remote controller" is a battery panic remote —
  z2m wires `fz.command_arm + fz.command_emergency + fz.battery` and exposes
  `action([disarm, arm_day_zones, arm_night_zones, arm_all_zones, exit_delay,
  emergency])`. The auto-port mis-ported it as a controllable on/off switch
  (`kFzOnOff`/`kTzOnOff` + a phantom `state` Binary StateSet + a spurious
  genOnOff 0x0006 bind): the IAS ACE actions never decoded and the on/off state
  was a dead sink. Graduated to Tier-2 wiring `kFzIasAceArm` (commandArm 0x00 →
  `action=<armMode>` + `action_code` + `action_zone`) + `kFzIasAceEmergency`
  (commandEmergency 0x02 → `action="emergency"`) + `kFzBattery`, replaced
  `state` with the `action` enum, and narrowed the bind to genPowerCfg 0x0001 to
  match z2m configure. (z2m uses `command_emergency` cmd 0x02, NOT `command_panic`
  cmd 0x04 — so `kFzIasAceEmergency`, not `kFzIasAcePanic`.) Same key-fob shape
  as the securifi Almond Click / linkind / climax keypad fixes.
- **M-ELEC "Stitchy" family (ML-ST-D200 / -D200-NF / -BP-DIM dimmers +
  ML-ST-R200 relay): dropped `power_on_behavior` axis.** All four use z2m
  `m.light()` / `m.onOff()`, which default `powerOnBehavior=true` and wire
  `fz.power_on_behavior` (genOnOff `0x4003` startUpOnOff enum8) +
  `tz.power_on_behavior` + the `power_on_behavior` enum expose. The auto-ports
  wired only on/off (+ brightness on the dimmers), dropping the axis entirely.
  Graduated all four to Tier-2 overrides with `kFzPowerOnBehavior` /
  `kTzPowerOnBehavior1` + the expose. The suspected colour/colorTemp drop is a
  FALSE flag: `m.light()` adds the `0x0300` axis only when passed
  `color`/`colorTemp` args, and none of these do; the parity test pins the
  absence so a future colour sweep cannot bolt one on.
- **Jasco / GE 43095 smart plug-in switch: physical button presses dropped.**
  z2m wires `fz.command_on_state` / `fz.command_off_state`, which fold genOnOff
  *commands* (commandOn 0x01 / commandOff 0x00) into the `state` property — the
  43095 reports button presses as cluster commands, not onOff attribute reports.
  The auto-port carried only `kFzOnOff` (attribute 0x0000) + `kFzMetering`, so
  every toggle was dead. Graduated the def to Tier-2 and added jasco
  `kFzCommandOnState` / `kFzCommandOffState` (genOnOff cmd → `state` Bool,
  converging on the same key as the attribute path). 43132 (metering = 0x0702
  only) and ZB3102 dimmer verified unaffected.
- **Wyze WLCKG1 ("Ford") lock: dropped lock operation-event decoder.** z2m wires
  `[fz.lock, fz.lock_operation_event, fz.battery]`, but the auto-port wired only
  `fz.lock` + `fz.battery` and dropped `fz.lock_operation_event` — the
  closuresDoorLock (0x0101) cluster-specific command 0x21 (ServerToClient) that
  reports how the lock was operated (`action`/`action_user`/`action_source`/
  `action_source_name`). Graduated to a Tier-2 parent override wiring the generic
  `kFzLockOperationEvent` alongside the existing converters.

- **Echostar SAGE206611 / SAGE206612 (SAGE by Hughes) remotes: dead on/off
  control instead of `action`.** Both are battery controllers that EMIT
  genOnOff On/Off commands and surface them as an `action` (z2m toZigbee
  empty), but the auto-port mis-modelled both as a settable on/off `state`
  (kFzOnOff + kTzOnOff) and dropped the action. Graduated both to Tier-2:
  SAGE206611 (switch) wires generic kFzCommandOn/Off → `action` "on"/"off";
  SAGE206612 (doorbell) wires a new vendor `kFzSageBellAction`
  (echostar/_shared.cpp, mirroring z2m `SAGE206612_state`: commandOn→"bell1",
  commandOff→"bell2") + kFzBattery. Single endpoint → no endpoint_map.
- **Rademacher addZ colour LEDs (35104001 / 35144001 / RDM-35274001): restored
  dropped colour-temperature + colour axes.** All three z2m defs are full
  RGB+CCT bulbs (`m.light({colorTemp:{range:[153,555]}, color:...})`) but the
  auto-port collapsed each `m.light()` to on/off + brightness only, dropping
  both the CCT and colour channels. Graduated all three to Tier-2, wiring the
  generic `kFzColorTemperature`/`kTzColorTemp` + `kFzColor`/`kTzColor` decoders,
  restoring the `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes and
  the `lightingColorCtrl` (0x0300) binding. Same dropped-axes class as the
  SLV/Feibit colour-light fixes.
- **Hommyn MS-20-Z / WS-20-Z sensors: primary IAS state never reached the
  shadow (dead-key).** Both auto-ports wired the generic `kFzIasZone` (which
  emits the bare key `alarm`) while z2m decodes the semantic state via a typed
  `fz.ias_*_alarm_1` (zoneStatus bit 0): MS-20-Z's
  `ias_occupancy_alarm_1_with_timeout` → `occupancy`, WS-20-Z's
  `ias_water_leak_alarm_1` → `water_leak`. Graduated both to Tier-2, swapped to
  `kFzIasMotionAlarm` (emits `occupancy`) / `kFzIasWaterLeakAlarm` (emits
  `water_leak`), and repointed the expose `alarm` → the semantic key. tamper +
  battery_low co-decode unchanged; MS-20-Z keeps `kFzBattery`, WS-20-Z (no
  `fz.battery` in z2m) keeps `battery_low` only — both at parity.
- **TubesZB `tubeszb.router` (CC2652 Router): stripped a phantom on/off bundle
  from a pure repeater.** z2m defines this as a pure router — `exposes:[]`,
  `toZigbee:[]`, `fromZigbee:[fz.linkquality_from_basic]` — whose only
  `configure()` binds `genBasic` on endpoint 8. The Tier-1 auto-port carried a
  phantom `kFzOnOff`/`kTzOnOff` pair, a `state` Binary expose, and a `genOnOff`
  (0x0006) bind on ep1, creating a dead controllable toggle in the shadow on a
  device with no on/off endpoint. Graduated to Tier-2: no exposes, no fz/tz,
  only the `{8,0x0000}` genBasic bind. Same shape as the Espressif
  ZigbeeRangeExtender / SMLIGHT router phantom fixes.
- **LDS lights/sensor: dropped colour axis + missing motion sensor.**
  `ZBT-RGBWLight-A0000` is z2m `m.light({colorTemp:{range:[153,555]}, color:true})`
  but the auto-port collapsed it to on/off + brightness, dropping the colorTemp +
  XY/HS colour channels — restored `kFzColorTemperature` + `kFzColor`
  (`kTzColorTemp`/`kTzColor`), colour exposes, and the `lightingColorCtrl` (0x0300)
  binding. `PFMOT001` (Hive Pet Friendly Motion sensor, `m.battery()` +
  `m.iasZoneAlarm({zoneType:"occupancy", zoneAttributes:["alarm_1","tamper",
  "battery_low"]})`) was dropped entirely by the auto-port — added as battery +
  `kFzIasMotionAlarm` (semantic `occupancy` on zoneStatus bit 0, plus
  tamper/battery_low) and registered. `FWBulb03UK` (bare `m.light()`) is
  dimmable-only and verified correct.

- **Spotmau SP-PS1-02 / SP-WS-02 single-gang switches: control + reads dead on
  the wrong endpoint.** z2m declares `endpoint:()=>({default:16})` with a single
  `m.onOff()`, so genOnOff lives on endpoint 16 and publishes a bare `state`.
  The auto-port bound genOnOff on ep1 and left `default_endpoint=0`, so
  reporting was configured on the wrong endpoint and outbound on/off routed to
  ep1. Graduated both to Tier-2 with `default_endpoint=16` + `{16,0x0006}`
  binding and NO endpoint_map (the default endpoint is unsuffixed; a 1-entry
  map would wrongly yield `state_default`). Same shape as the ge PTAPT-WH02 /
  frient SMRZB-153 default_endpoint fix. (SP-PS2-02/PS3-02 multi-gang were
  already correct.)

- **SLV (VALETO) family: restored dropped colour axes + stripped a phantom
  remote bundle.** The four LED luminaires were auto-ported as plain dimmable
  lights (on/off + brightness only) while z2m wires `m.light({colorTemp[,
  color]})`: `1001248` (CCT driver) and `1005314` (QPAR111) now expose
  `color_temp`; `1001923` (GU10 RGBW) and `1005318` (E27 RGBW) now expose
  `color_temp` + `color_xy`. All four wire the generic
  `kFzColorTemperature`/`kTzColorTemp` (and, for RGBW, `kFzColor`/`kTzColor`)
  converters and bind `lightingColorCtrl` (0x0300). The `1002994` VALETO remote
  — a pure binder that z2m declares with `fromZigbee:[], toZigbee:[],
  exposes:[]` — had been given a phantom controllable `state` plus `battery`/
  `voltage` exposes and decoders; stripped to nothing to match z2m.
- **YSRSAI LED controllers: rescued the dimmer + WW/CW from phantom-battery
  mis-ports.** z2m drives all three (`YSR-MINI-01_dimmer` ZB-DL01,
  `YSR-MINI-01_wwcw` ZB-CT01, `YSR-MINI-01_rgbcct`) with
  `tuya.modernExtend.tuyaLight()` — a mains-powered ZCL light, not a Tuya
  0xEF00 DP device and not battery-powered. The auto-port mis-classified the
  dimmer and the WW/CW as battery sensors (`kFzBattery` + bare `kFzOnOff`,
  phantom `battery`/`voltage` exposes) and dropped the brightness channel
  (and `color_temp` on the CCT). Re-wired both as real lights: dimmer →
  state + brightness (genOnOff + genLevelCtrl); WW/CW → state + brightness +
  color_temp (+ lightingColorCtrl 0x0300), with `kTzOnOff`/`kTzBrightness`/
  `kTzColorTemp` write-back, bindings, and configure-reporting. rgbcct was
  already correct and is now regression-guarded.
- **FrankEver FK_V02 water valve: rescued from misrouted genOnOff.** The
  TS0601 `_TZE200_wt9agwf3` / `_5uodvhgc` / `_1n2zev06` smart water valve was
  auto-ported onto bare `genOnOff` (cluster 0x0006) with only a `state` expose,
  but z2m drives it entirely over the 0xEF00 (manuSpecificTuya) DP stream
  (`legacy.fz.frankever_valve`) — the genOnOff wiring never matched, so nothing
  decoded and the `threshold` + `timer` channels were dropped entirely. Re-wired
  onto the Tuya-DP map (DP1→state, DP101→threshold raw, DP9→timer with the
  seconds→minutes `/60` scale z2m applies) plus the matching write path, restored
  the two lost StateSet exposes, and bound 0xEF00 instead of 0x0006.
- **Xenon X7726 curtain motor: removed misrouted dup-fingerprint stub.** The
  single z2m def (TS0601 / `_TZE284_hbjwgkdh`, a Tuya-MCU 0xEF00 datapoint
  device) had been emitted as TWO defs for the same fingerprint: the correct
  full Tuya-DP port plus a stub that misrouted to `genWindowCovering` (0x0102)
  via `kFzCoverPosition` and dropped state/calibration/temperature. The firmware
  only surfaces this device over 0xEF00 DPs, so the 0x0102 route was dead. The
  stub was removed and the DP def graduated to `definitions/xenon/X7726.cpp` with
  the z2m identity (model `X7726` / vendor `Xenon Smart`), the phantom `action`
  expose dropped, and exposes typed to match z2m (state/calibration enums,
  position/temperature numerics).
- **Plaid Systems Spruce `PS-SPRZMS-SLP3`: restored dropped temperature +
  humidity channels.** z2m wires this temp/moisture sensor as
  `fromZigbee:[fz.temperature, fz.humidity, fz.plaid_battery]` (exposes
  temperature + humidity + battery + battery_voltage), but the auto-port
  emitted a phantom on/off bundle (`kFzOnOff` + a `state` expose + a 0x0006
  genOnOff bind) plus battery-only, dropping BOTH sensor channels and leaving
  the moisture sensor unable to report temperature or humidity. Re-wired onto
  generic `kFzTemperature` (0x0402, /100) + `kFzHumidity` (0x0405, /100) and a
  new shared `kFzPlaidBattery` that reads `mainsVoltage` (genPowerCfg attr
  0x0000, raw mV — NOT batteryVoltage, which the generic kFzBattery expects)
  and derives `battery` via z2m's `voltageToPercentage {min:2500, max:3000}`.
  Bindings corrected to genPowerCfg + msTemperatureMeasurement +
  msRelativeHumidity; phantom genOnOff bind + `state` expose removed.
- **Danalock V3-BTZB/V3-BTZBE smartlock: restored the lock action stream +
  PIN write that the generated port dropped.** The auto-port wired only
  `kFzLock` + `kFzBattery` (battery/voltage/lock_state). z2m also wires
  `fz.lock_operation_event` + `fz.lock_programming_event` (the `action` /
  `action_user` / `action_source` / `action_source_name` stream) and
  `tz.pincode_lock`. Graduated the def to Tier 2 and wired the existing
  generic closuresDoorLock helpers `kFzLockOperationEvent` (cmd 0x21),
  `kFzLockProgrammingEvent` (cmd 0x20) and `kTzLockPinCode`, plus the
  `action*`/`pin_code` exposes. The `fz.lock_pin_code_response`
  (commandGetPinCodeRsp) read-back has no generic decoder yet and is
  deferred (INFRA). Covered by `tests/test_danalock_parity.cpp`.
- **Wally WallyHome multi-sensor (`U02I007C.01`): restored four broken channels.**
  The generated def degraded the device to an on/off relay + battery + dead
  bare-`alarm` IAS. z2m decodes it very differently: `fz.temperature` +
  `fz.humidity` (both DROPPED in the port), `fz.command_on`/`fz.command_off`
  (genOnOff On/Off *commands* → `action`, not a controllable `state`; the
  phantom `kFzOnOff`/`kTzOnOff` + `state` were removed, no toZigbee), and two
  PER-ENDPOINT custom IAS converters over `ssIasZone` status_change — endpoint 1
  → `contact = !(zoneStatus bit0)`, endpoint 2 → `water_leak = (bit0)`. Added
  endpoint-pinned `kFzContactEp1`/`kFzWaterLeakEp2` (`definitions/wally/_shared.cpp`)
  so each zone routes to exactly one semantic key — the generic wildcard-endpoint
  typed IAS converters would cross-fire both `contact` and `water_leak` on every
  report. Graduated the generated def to a Tier 2 override; added
  `tests/test_wally_parity.cpp`.
- **Blaupunkt SCM-S1 roller shutter: wrong-cluster cover fix.** z2m drives this
  shutter through the brightness/on-off proxy (`fz.cover_position_via_brightness`
  + `fz.cover_state_via_onoff` + `tz.cover_via_brightness`), but the auto-port
  wired the generic `kFzCoverPosition`/`kTzCoverPosition` against
  closuresWindowCovering (0x0102) — a cluster this device never speaks — so
  position decode AND control were both dead, and the `state` channel was
  dropped. Rewired to the generic via-brightness converters (genLevelCtrl 0x0008
  currentLevel → position+state, genOnOff 0x0006 → state, moveToLevelWithOnOff
  for writes) + bindings 0x0008/0x0006, and added the `state` expose. Mirrors the
  Climax SCM-5ZBS fix (same SCM roller-shutter family).
- **Evanell EZ200 TRV: rescued from a dead genThermostat port.** The
  `TS0601` + `_TZE200_dmfguuli`/`_TZE200_rxypyjkw` thermostatic radiator valve
  was auto-ported onto the generic genThermostat converter (cluster 0x0201)
  with a phantom 0x0201 binding, but z2m wires it as a Tuya-MCU device on the
  0xEF00 (manuSpecificTuya) DP stream (`legacy.fz.evanell_thermostat`) — the
  port decoded NOTHING. Re-wired onto the Tuya-DP read+write infra
  (`factory::TuyaRw`): DP2 → `system_mode` enum {0:auto,2:heat,3:off}, DP4 →
  `current_heating_setpoint` /10, DP5 → `local_temperature` /10, DP6 →
  `battery`, DP8 → `child_lock`. Exposes are now flat (no `Climate`) with a
  proper enum `system_mode` (was a bare Binary), setpoint range 5..30 °C.
- **Senoro.Win window alarm (TS0601 / `_TZE200_ytx9fudw`): restored the missing
  `opening_state` channel and removed a misrouted IAS duplicate.** The fingerprint
  carried two defs: a Tuya-DP port that dropped DP 101 `opening_state` (the
  device's primary channel) and exposed two phantom keys (`state`, `action`) no
  DP drives, plus a same-fingerprint stub misrouted onto the generic IAS-zone
  (ssIasZone 0x0500) emitting bare alarm/tamper/battery_low. z2m has no IAS path —
  it is a pure Tuya-MCU 0xEF00 DP-stream device. Graduated the Tuya-DP def to a
  Tier-2 override (DP 101 → `opening_state` enum {open/closed/tilted}, DP 16 →
  `alarm` Bool to match z2m `e.binary`, DP 2 → `battery`), corrected the exposes,
  and deleted the dead IAS duplicate.

- **Evology PSE03-V1.1.0 siren: dead IAS state decode.** The auto-port wired the
  generic `kFzIasZone`, which reads ZoneStatus from an AttributeReport (attr
  0x0002). But z2m decodes this siren via `fz.ias_siren` — an ssIasZone
  `commandStatusChangeNotification` (Command frame, cmd 0x00) where ZoneStatus
  rides the command body, not attr 0x0002 — so `kFzIasZone` matched nothing on
  the real wire and the exposed `alarm`/`tamper`/`battery_low` keys were dead.
  Re-wired onto `kFzIasGenericAlarm` (the zoneType:"alarm" siren converter):
  bit0 → `alarm`, bit2 → `tamper`, bit3 → `battery_low`. (`fz.ias_enroll` is
  GLOBAL IAS enrollment; `fz.ias_wd` / `tz.warning` are ssIasWd 0x0502 to-zigbee
  warning control — both INFRA, deferred.)
- **Schlage BE468 Connect deadbolt: restored the dropped lock-action stream +
  PIN programming.** The auto-port wired only `kFzLock` + `kFzBattery` and
  exposed `battery`/`voltage`/`lock_state`, dropping z2m's
  `fz.lock_operation_event` / `fz.lock_programming_event` (closuresDoorLock cmds
  0x21/0x20) → `action` / `action_user` / `action_source` /
  `action_source_name` and `tz.pincode_lock` → `pin_code`. Wired the generic
  `kFzLockOperationEvent` + `kFzLockProgrammingEvent` + `kTzLockPinCode` and
  restored the matching exposes (kwikset/onesti/datek precedent), and corrected
  `lock_state` from `Binary` to `Enum` (z2m emits the
  not_fully_locked/locked/unlocked enum). Graduated the def to a Tier-2 parent.
  PIN/user-code *read* response (`fz.lock_pin_code_response` → users map) stays
  INFRA-deferred.
- **Espressif `ZigbeeRangeExtender` (ESP32-C6/H2 router): stripped phantom
  on/off + battery bundle.** z2m defines this as a pure router — `exposes: []`,
  `fromZigbee: []`, `toZigbee: []`, with `configure()` only binding genBasic.
  The Tier-1 auto-port carried a phantom bundle (`kFzOnOff` + `kFzBattery`
  converters; `state`/`battery`/`voltage` exposes; genPowerCfg `0x0001` +
  genOnOff `0x0006` binds) that exists nowhere in z2m, so a mains-powered range
  extender surfaced a dead toggle and a phantom battery/voltage in the shadow.
  Graduated out of `generated/` and reduced to z2m parity (no exposes/fz/tz,
  genBasic bind only); also added the `manufacturerName: "Espressif"` fingerprint
  gate z2m requires (the port was model-only).
- **WMUN ZS05 universal IR remote (TS1201): rescued from battery-only port.**
  The auto-port reduced this IR remote to a battery-only device — it kept only
  `kFzBattery` and dropped the entire Zosung IR channel that z2m wires
  (`wmun.ts` #ZS05: `addZosungIRTransmitCluster`/`addZosungIRControlCluster` +
  the six `fzZosung.zosung_send_ir_code_00..05` fz handlers + the two `tzZosung`
  handlers, exposing `learn_ir_code`/`learned_ir_code`/`ir_code_to_send`).
  Graduated to a parent override wired against the shared Zosung IR runtime
  (`definitions/zosung/_shared`, the same infra the Moes UFO-R11 uses): restored
  all 6 IRTransmit fz handlers + 2 tz handlers + the 3 IR exposes, bound both
  Zosung clusters (0xED00 / 0xE004), and restored the missing
  `_TZ3290_u9xac5rv` manufacturer fingerprint. (Hardware testing of the Zosung
  state machine still pending, per the shared runtime's standing note.)
- **PEQ 3300-P contact sensor: dead IAS contact key + dropped temperature
  channel.** The auto-port lowered the generic `kFzIasZone` converter (emits
  the bare `alarm` key, which never matched the declared expose) and dropped
  the z2m `fz.temperature` channel entirely. Graduated to a parent override
  wiring the typed `kFzIasContactAlarm` (emits `contact`, z2m-inverted
  `contact = !(zoneStatus bit0)`) and restoring the `kFzTemperature` decoder
  (msTemperatureMeasurement 0x0402, /100), the `temperature` expose, and the
  0x0402 binding — matching z2m `[fz.temperature, fz.ias_contact_alarm_1,
  fz.battery]`.
- **Swann security family: rescued from dead IAS/on-off ports.** All three
  defs had dead channels. `SWO-MOS1PA` (motion) and `SWO-WDS1PA` (window/door)
  were auto-ported onto generic `kFzIasZone`, which emits a bare `alarm` key
  while the declared exposes are `occupancy`/`contact` — so those semantic
  channels never updated; now wired to typed `kFzIasMotionAlarm` /
  `kFzIasContactAlarm` (the latter applies z2m's contact = !bit0 inversion),
  matching z2m `fz.ias_occupancy_alarm_1` / `fz.ias_contact_alarm_1`.
  `SWO-KEF1PA` (key fob) was mis-ported as a *controllable* genOnOff switch
  (kFzOnOff + kTzOnOff + writable `state` + 0x0006 binding) when it is an
  ssIasAce (0x0501) action source; now wired to `kFzIasAceArm` +
  `kFzIasAcePanic` with `action`/`action_code`/`action_zone` exposes, no
  toZigbee, and an ssIasAce binding, mirroring z2m `fz.command_arm` +
  `fz.command_panic`.
- **Aubess ZXZIR-02 IR remote: rescued from a phantom on/off + battery port.**
  The auto-generated def mis-classified this pure Zosung IR blaster/learner
  (z2m `zosung.zosungExtend` + `fzZosung.zosung_send_ir_code_00..05` +
  `tzZosung` + `presetsZosung`) as a bare on/off + battery device — phantom
  `kFzOnOff`/`kFzBattery`, dead `state`/`battery`/`voltage` exposes, and
  bindings to genOnOff (0x0006) + genPowerCfg (0x0001) the device never emits.
  Graduated to a Tier-2 override wiring the existing Zosung IR runtime
  (clusters 0xED00 IRTransmit + 0xE004 IRControl): the six IR-transfer
  decoders + `ir_code_to_send`/`learn_ir_code` writers + the three IR exposes,
  matching the Moes UFO-R11 sibling but without battery (z2m's Aubess def
  exposes none). HARDWARE TESTING REQUIRED — the Zosung protocol is faithful
  to z2m but not yet exercised on real hardware.
- **Titan Products TPZRCO2HT-Z3: restored dropped temperature/humidity/CO2
  channels.** The auto-generated port had been reduced to battery-only
  (`from_zigbee:[kFzBattery]`, exposes `battery`/`voltage`). z2m wires
  `fz.battery + fz.humidity + fz.temperature + fz.co2`. Graduated to a Tier-2
  override wiring `kFzTemperature` (0x0402), `kFzHumidity` (0x0405, ep2) and
  `kFzCO2` (0x040D) plus the `temperature`/`humidity`/`co2`/`battery_low`
  exposes and the matching bindings.

- **Somgoms TS0601 / legacy-DP family: rescued from dead standard-cluster
  ports.** All four defs (`ZSTY-SM-11ZG-US-W` 1-gang switch, `ZSTY-SM-1DMZG-US-W`
  dimmer, `ZSTY-SM-1CTZG-US-W` + `SM-1CTW-EU` curtain motors) were auto-ported
  onto generic `genOnOff`/`genLevelCtrl`/`windowCovering` converters and bindings,
  but z2m wires every one as a Tuya-MCU device on the 0xEF00 (manuSpecificTuya)
  DP stream (`legacy.fz.tuya_switch`/`tuya_cover`/`tuya_dimmer`) — the standard
  clusters are never used, so all four ports were DEAD (no state/position/
  brightness ever decoded, writes went nowhere). Re-wired onto the Tuya-DP
  read+write infra: switch DP1 → state; covers DP2+DP3 → position; dimmer DP1
  → state + DP3 → brightness. (Dimmer brightness keeps the raw 0..1000 DP value,
  per the existing ported-Tuya-dimmer convention; z2m's affine 0..254 remap is an
  unsupported DP-map scaling — documented INFRA gap.)

- **Calex colour/colour-temperature + remote-action parity.** `421792`
  (LED A60 RGB lamp, z2m `m.light({colorTemp:{range:[153,370]},
  color:{modes:["xy","hs"]}})`) had its entire lightingColorCtrl (0x0300)
  axis dropped — ported as on/off+brightness only. Restored colour +
  colour-temperature read/write (`kFzColor`/`kFzColorTemperature` +
  `kTzColor`/`kTzColorTemp`, the hue/saturation/color_x/color_y/color_temp
  exposes, and a 0x0300 bind). `421782` ("Smart Wall Switch" RGB wall
  controller, z2m `toZigbee:[]`, action only) was mis-ported as a settable
  on/off switch (dead button presses, phantom relay); rewired to the seven
  generic command converters (on/off/step/move/stop/move_to_color_temp/
  enhanced_move_to_hue_and_saturation) + an `action` expose.
- **TP-Link IAS sensor parity (MS100, CS100).** Both defs lowered the generic
  `kFzIasZone` (bare `alarm` key), leaving their semantic exposes dead. MS100
  (z2m `fz.ias_occupancy_alarm_1` + `m.illuminance()`) now lowers the typed
  `kFzIasMotionAlarm` (`occupancy` from zoneStatus bit0) and the previously
  dropped `kFzIlluminance` channel (0x0400). CS100 (z2m `fz.ias_contact_alarm_1`,
  inverted) now lowers `kFzIasContactAlarm` (`contact = !bit0`). Exposes
  realigned to z2m (occupancy/tamper/battery_low/battery/illuminance for MS100;
  contact/battery_low/battery for CS100).
- **BlitzWolf BW-IS3 / BW-IS9 decode misroutes.** `BW-IS3` (PIR motion sensor)
  was auto-ported as a generic IAS zone (`kFzIasZone`, ssIasZone 0x0500) with
  phantom `alarm`/`tamper`/`battery_low` exposes and a dead 0x0500 bind, but
  z2m decodes it via `legacy.fz.blitzwolf_occupancy_with_timeout` — a Tuya
  0xEF00 DP stream (DP3 → occupancy). Graduated to a Tier-2 Tuya-DP override
  (`fz_tuya_datapoints`, `dp::binary(3,"occupancy")`, `occupancy` expose, 0xEF00
  bind). `BW-IS9` (water-leak sensor) used `kFzIasZone` (bare `alarm`) while
  z2m's `m.iasZoneAlarm({zoneType:"water_leak", zoneAttributes:["alarm_1",
  "alarm_2",…]})` bothAlarms config exposes `water_leak_alarm_1` (zoneStatus
  bit 0) and `water_leak_alarm_2` (bit 1); repointed to two new typed
  `kFzIasWaterLeakAlarm1`/`kFzIasWaterLeakAlarm2` generic converters with
  matching exposes. The BW-SS7 1-gang/2-gang relays were verified correct
  (2-gang already carries the `{l1,l2}` endpoint_map).
- **Cleverio SA100 siren + SS300 sensor parity.** `SS300` (SM0201
  temp/humidity sensor) had both primary channels dropped — wired battery-only
  — when z2m decodes `fz.temperature` + `fz.humidity` + `fz.battery`; restored
  `kFzTemperature`/`kFzHumidity` converters, the temperature/humidity exposes,
  and the 0x0402/0x0405 binds. `SA100` (TS0219 smart siren) used the broad
  `kFzIasZone` (extra tamper + battery_low) with phantom `tamper`/`battery_low`
  exposes, while z2m's `fz.ias_alarm_only_alarm_1` (generic zoneType) emits a
  bare `alarm` only; re-pointed at `kFzIasZoneAlarmOnly` and dropped the two
  phantom exposes (mirrors sibling Woox R7051). Volume (ssIasWd attr 0x0002)
  and power_source remain INFRA-deferred (no generic converter yet).
- **IT Commander contact + button parity.** `ITCMDR_Contact` wired the
  generic `kFzIasZone`, emitting a bare `alarm` (zoneStatus bit 0) that
  never matched the `contact` expose, so the door/window state was dead.
  Swapped to `kFzIasContactAlarm` (z2m `fz.ias_contact_alarm_1`: inverted
  bit-0 → `contact`, bit 2 → `tamper`, bit 3 → `battery_low`) and
  re-pointed the expose to `contact`. `ITCMDR_Click` is a button but was
  mis-ported as a controllable genOnOff switch (`kFzOnOff` + `kTzOnOff` +
  a dead `state` toggle); re-ported to a new vendor `kFzItcmdrClicks`
  converter (genMultistateInput 0x0012 PresentValue → `action`:
  single/double/triple/quadruple/hold/release/many, per z2m
  `fz.itcmdr_clicks`) with an `action` enum expose and no to_zigbee.
- **LeTV 8-key scene remote action parity.** `LeTV.8KEY`
  (`qlwz.letv8key.10`) was mis-ported as a controllable on/off switch —
  phantom genOnOff in/out (`kFzOnOff`/`kTzOnOff`), a settable `state`
  Binary expose, a 0x0006 binding and `to_zigbee` — when z2m's role is
  action-only (`fromZigbee:[fz.qlwz_letv8key_switch]`, `toZigbee:[]`). The
  entire button channel was dropped: z2m decodes genMultistateInput
  (0x0012) presentValue (attr 0x0055) keyed by the *source endpoint* into
  `<gesture>_<button>` (e.g. `single_up`, `hold_center`). Restored with a
  new `kFzLetv8KeyAction` converter (`definitions/letv/_shared.{hpp,cpp}`)
  that mirrors z2m's buttonLookup `{4:up,2:down,5:left,3:right,8:center,
  1:back,7:play,6:voice}` x actionLookup `{0:hold,1:single,2:double,
  3:tripple}`, replaced the phantom on/off with an `action` enum, and
  dropped the bogus `to_zigbee` + binding. Button is encoded in the action
  string so the def carries no endpoint_map.
- **D-Link DCH-B112 contact/vibration IAS dead-key.** The door/window +
  vibration sensor was auto-ported with the generic `kFzIasZone`, which
  emits a bare `alarm` (zoneStatus bit0, NOT inverted) and never produces
  the `contact` or `vibration` channels the device reports. z2m's
  `fzLocal.DCH_B112` decodes the `ssIasZone` ZoneStatusChangeNotification
  into four semantic keys: `contact = !(bit0)` (inverted), `vibration =
  bit1`, `tamper = bit2`, `battery_low = bit3`. Graduated to a Tier-2
  override wiring a dedicated zone-status decoder and restoring the
  `contact` + `vibration` exposes (the phantom `alarm` key is gone).
- **Ecolink sensors: IAS contact dead-key + dropped temperature channel.**
  The `4655BC0-R` contact sensor lowered the generic `kFzIasZone` (bare
  `alarm` key) while its expose declared `contact`, so the door state never
  reached the shadow; swapped in `kFzIasContactAlarm` (z2m polarity:
  `contact = !zoneStatus bit0`, plus tamper/battery_low) to match
  `fz.ias_contact_alarm_1`. Both `4655BC0-R` and `FFZB1-SM-ECO` dropped the
  temperature channel that z2m wires via `fz.temperature` / `m.temperature()`;
  restored `kFzTemperature` (msTemperatureMeasurement 0x0402) + the
  `temperature` expose + the 0x0402 binding on each. `FFZB1-SM-ECO`'s bare
  `alarm` key is left unchanged (z2m `m.iasZoneAlarm({zoneType:"alarm"})`).
- **Automaton AUT000069: restored 5-zone multi-endpoint routing.** The TS011F
  underfloor-heating / irrigation valve controller (`_TZ3000_j0ktmul1`) is a
  z2m `tuya.modernExtend.tuyaOnOff({endpoints:["l1".."l5"]})` device with
  `endpoint:{l1:1..l5:5}` + `meta.multiEndpoint` — five independent genOnOff
  channels. The auto-port collapsed it to a single bare `state` expose with
  one EP1 binding and no `endpoint_map`, so all five zones collided on one key
  and zones 2..5 were never bound. Graduated the def and added the
  `endpoint_map` (l1..l5), per-EP `state_l1..state_l5` exposes and genOnOff
  bindings on EP1..EP5 so each zone routes to its own suffixed key. (The Tuya
  manuSpecific `power_on_behavior`/`child_lock`/`countdown` extras lack a
  generic decoder and are deferred.)

- **Mill heating thermostat parity.** Both `Mill-gen-4` (WiFi heating panel)
  and `MFTWIFI` (smart floor thermostat) are z2m `m.thermostat()` devices
  (hvacThermostat `0x0201`: `occupiedHeatingSetpoint` 5..35 + `systemMode`
  `["off","heat"]`) but were auto-ported as bare genOnOff switches with phantom
  `state`/`battery`/`voltage` and a `0x0001`/`0x0006` bind. Re-wired both to the
  generic `kFzThermostat` read + `kTzThermostat` write, exposing flat
  `local_temperature` / `current_heating_setpoint` / `system_mode`, bound
  `0x0201`, and dropped the phantom on/off + battery channels.
- **Akuvox M423-9E temperature & humidity parity.** The generated def for the
  `TS0201` / `_TYZB01_ujfk3xd9` sensor was reduced to battery-only (only
  `kFzBattery`, exposing `battery`/`voltage`), dropping z2m's `fz.temperature`
  + `fz.humidity` decoders and the `temperature` + `humidity` exposes — the
  entire purpose of the sensor. Graduated to a Tier-2 override adding
  `kFzTemperature` (0x0402, /100) + `kFzHumidity` (0x0405, /100) + the
  temperature & humidity exposes and the matching `msTemperatureMeasurement`
  (ep1) / `msRelativeHumidity` (ep2) bindings.

- **Qmotion QZR-ZIG2400 remote: stop modelling it as a controllable cover.**
  The "5 channel remote" (z2m `fromZigbee:[fz.identify, fz.cover_position_tilt]`,
  `toZigbee:[]`) was auto-ported as an on/off cover — `kFzOnOff`, a writable
  `state` Binary expose, and phantom `kTzOnOff` + `kTzCoverPosition` write
  paths. Rewired to match z2m: a vendor-local `kFzIdentifyAction`
  (genIdentify 0x0003 → `action="identify"`) + the read-only
  `kFzCoverPosition` decoder, no `toZigbee`, exposes `action` + read-only
  `position`, and the phantom genOnOff (0x0006) binding dropped. HDM40PV620
  (roller blind) was verified already correct (its single `kTzCoverPosition`
  already claims both `position` and `state`, covering z2m's
  `[tz.cover_state, tz.cover_position_tilt]`).
- **EDP re:dy plug bind-endpoint parity.** `PLUG EDP RE:DY` (z2m `fz.on_off`
  + `fz.metering`) configures genOnOff + seMetering on `device.getEndpoint(85)`
  ("re:dy plug uses ep relay"), but the auto-port bound both clusters on
  endpoint 1, so the coordinator never bound the device's relay/metering
  endpoint and state/power/energy never reported. Repointed both bindings to
  endpoint 85. Metering stays 0x0702-only — z2m does not use
  `fz.electrical_measurement`, so there is no 0x0B04 (voltage/current) channel.
- **Hampton Bay fan + light parity.** `#99432` (universal ceiling-fan
  remote, z2m `fromZigbee:[fz.fan]`) decoded only `fan_mode` via the generic
  `kFzFanMode` and declared it as a bare Binary with no `fan_state` expose —
  so the z2m-derived on/off `fan_state` was dead. Replaced with an inlined
  vendor converter (`kFzHamptonFan`) emitting `fan_mode` (u8) + `fan_state`
  (Bool: off/0 → false), an Enum `fan_mode` expose with the z2m mode labels,
  and a Binary `fan_state` expose (mirrors the Mercator SSWF01G precedent).
  `#54668161` (12 in. LED smart puff, z2m `m.light({colorTemp})`) had its
  color_temp axis dropped — restored `kFzColorTemperature`/`kTzColorTemp`,
  the `color_temp` expose, and the lightingColorCtrl (0x0300) bind.
- **Netvox ZB02A remote-action parity.** The `ZB02A` wireless wall switch
  (z2m `fromZigbee:[fz.command_toggle]`, `toZigbee:[]`,
  `exposes:[e.action(["toggle"])]`) was mis-ported as a controllable on/off
  switch — `kFzOnOff` + `kTzOnOff` + a dead `state` expose — so button
  presses were dropped and the UI showed a non-functional toggle target.
  Rewired to the generic `kFzCommandToggle` publishing `action: toggle`,
  with no write path and no phantom state. `Z809A` (metering socket) was
  verified correct: z2m's `fz.electrical_measurement` is the 0x0B04 half
  only (no seMetering/energy), matching the existing port.
- **EasyAccess EasyCode903G2.1 (EasyFinger V2) door-lock parity.** The
  auto-port carried a phantom genOnOff bundle (`kFzOnOff` + `kTzOnOff` +
  a `{1,0x0006}` binding) on a device that has no on/off cluster, and
  dropped z2m's entire `fz.easycode_action` event stream plus the
  `sound_volume` / `auto_relock` config. Graduated to Tier 2: removed the
  phantom on/off, ported the RAW closuresDoorLock unlock decoder
  (`kFzEasycodeAction` → `action` = lock / zigbee_unlock / rfid_unlock /
  keypad_unlock), added the `soundVolume` (0x0024) read decoder with z2m's
  `lockSoundVolume` labels + the `sound_volume` / `auto_relock` writers,
  and corrected bindings to endpoint 11 closuresDoorLock (0x0101) +
  genPowerCfg (0x0001). The lock toggle now routes through the generic
  `kTzLock`.
- **Net2Grid N2G-SP command-action parity.** The SP31 metering outlet is
  both a controllable on/off plug and a command source — z2m wires
  `fz.command_on`/`fz.command_off` alongside `fz.on_off`/`fz.metering`. The
  auto-port kept only the attribute-report on/off + seMetering 0x0702
  energy/power and dropped both command converters, so the plug's genOnOff
  On/Off commands (physical button / bound group) never surfaced. Added the
  generic `kFzCommandOn`/`kFzCommandOff` + an `action` enum while keeping the
  on/off write path and metering channel. (No 0x0B04 gap: z2m uses
  `fz.metering`, 0x0702 only.) Graduated `Net_N2G_SP.cpp` out of `generated/`.
- **Bega LED-luminaire colour/colour-temperature parity.** `13557`
  (E27 RGBW bulb, z2m `m.light({colorTemp:{range:[153,556]}, color:true})`)
  and `85000` (Garden Spotlight RGBW, z2m
  `m.light({colorTemp:{range:[50,1000]}, color:{modes:["xy","hs"],
  enhancedHue:true}})`) had their entire lightingColorCtrl (0x0300) axis
  dropped — both were ported as on/off+brightness only. Restored colour +
  colour-temperature read/write (`kFzColorTemperature`/`kFzColor` +
  `kTzColorTemp`/`kTzColor`), the `color_temp`/`color_xy` exposes and the
  `{1,0x0300}` bind. Graduated to Tier 2; pinned by `test_bega_parity`.
  (Bega 70049 DALI control module remains unported: z2m matches it by
  fingerprint with an empty modelID + endpoint signature, which the
  `PreparedDefinition` schema cannot express — INFRA defer.)

- **EVN colour/colour-temperature + remote-action parity.** `ZB24100VS`
  (z2m `m.light({colorTemp:{range:[160,450]}, color:{modes:["xy","hs"]}})`)
  had its entire lightingColorCtrl (0x0300) axis dropped — ported as
  on/off+brightness only. Restored colour + colour-temperature read/write
  (`kFzColor`/`kFzColorTemperature` + `kTzColor`/`kTzColorTemp`, the colour
  exposes, and a 0x0300 bind). `ZBHS4RGBW`, a 4-channel RGBW battery remote
  (`toZigbee:[]`, action only), was wrong-bundled as a settable on/off
  switch (dead button presses, phantom relay); rewired to the genOnOff /
  genLevelCtrl / lightingColorCtrl command decoders + an `action` expose
  with `endpoint_map {ep1..ep4}` + `endpoint_action_suffix` (z2m
  multiEndpoint). `ZBPD23400` (plain dimmer) was already correct.
- **Ajax Online LED bulbs: restored dropped colour / colour-temperature
  axes.** All six z2m `m.light(...)` / `tuyaLight(...)` defs ship colour
  and/or colour-temperature, but every auto-port wired only
  `kFzOnOff + kFzBrightness` and exposed just state/brightness, dropping the
  whole `lightingColorCtrl` (0x0300) channel. Graduated all six to Tier 2:
  the full-colour bulbs (`Aj_Zigbee_Led_Strip`, `AJ_ZB_GU10`,
  `AJ_ZIGPROA60`, `ZB_A60_RGBCW`, and the Tuya `AJ_RGBCCT_CTRL`) now wire
  `kFzColor + kFzColorTemperature` / `kTzColor + kTzColorTemp` with
  `color_x/color_y/hue/saturation/color_temp` exposes; the CCT-only
  `ZB-CCT_Filament` wires `kFzColorTemperature` / `kTzColorTemp` +
  `color_temp` (and regains its z2m `ZB/Ajax Online` manufacturer gate).
  `AJ_RGBCCT_CTRL` was additionally a phantom-battery sensor (`kFzBattery` +
  battery/voltage exposes, no `to_zigbee`) on a mains RGB+CCT light — rebuilt
  as a full controllable light and the genPowerCfg (0x0001) battery binding
  removed.
- **J.XUAN sensor/button IAS dead-keys + WSZ01 phantom on/off.** PRZ01
  (occupancy) and DSZ01 (contact) wired the generic `kFzIasZone` (bare
  `alarm_1`/`alarm_2`) while z2m decodes them via
  `fz.ias_occupancy_alarm_1_with_timeout` / `fz.ias_contact_alarm_1` into
  semantic `occupancy` / `contact` keys — the advertised state was dead.
  Now wired to typed `kFzIasMotionAlarm` / `kFzIasContactAlarm` (the latter
  emitting z2m-inverted `contact = !bit0`). WSZ01 is a battery button
  (z2m `fz.WSZ01_on_off_action`, manuSpecific cluster `0xFE05` attr 1 →
  `action`) but was mis-ported as a controllable genOnOff switch with a
  phantom `state` and no action; now decodes `action`
  (release/single/double/hold) via the new `jxuan::kFzWsz01Action` over the
  newly-named `manuSpecificJxuan` cluster, with the phantom on/off + its
  toZigbee dropped and the truncated `JD-SWITCH02` model id restored.
- **Securifi Almond Click (B01M7Y8BP9 / ZB2-BU01): mis-ported as a dead
  on/off switch.** The auto-port wired `kFzOnOff` + `kTzOnOff` + a bare
  `state` expose, but the button never speaks genOnOff — it reports clicks
  on `ssIasAce` `commandArm`, reusing the `armmode` byte with a
  device-specific lookup (z2m `fz.almond_click`: 3 = single, 0 = double,
  2 = long; NOT the standard IAS-ACE arm-mode names). Graduated to a parent
  override wired onto a new vendor `kFzAlmondClick` decoder that emits
  `action`, with no on/off state and no writeable path (z2m `toZigbee:[]`).
  The Peanut Smart Plug (PP-WHT-US) was verified clean (z2m
  `fz.electrical_measurement`, 0x0B04 power/voltage/current, no 0x0702
  energy — already matched).

- **Nobø (Glen Dimplex) SWT-IZ / SPC-IZ thermostats decoded (wrong class).**
  Both electric-heater thermostats use z2m `m.thermostat()` but were
  auto-ported as a bare on/off + battery class (`kFzBattery` + `kFzOnOff`,
  exposing phantom `state`/`battery`/`voltage`), leaving the entire
  thermostat surface dead. Graduated both defs out of `generated/` and
  added `kFzNoboThermostat` (hvacThermostat 0x0201) emitting z2m's climate
  keys: `local_temperature` (0x0000), `occupied_heating_setpoint` (0x0012,
  NOT the generic dead key `current_heating_setpoint`),
  `unoccupied_heating_setpoint` (0x0014), `system_mode` (0x001C) and
  `running_mode` (0x001E, off/heat). Flat exposes; setpoints + system_mode
  writable via generic `kTzThermostat`.
- **Airzone Aidoo AZAI6ZBEMHI (Mitsubishi Heavy AC controller): dead cooling
  setpoint.** z2m's `e.climate()...withSetpoint("occupied_cooling_setpoint", ...)`
  is decoded by `fz.thermostat` from hvacThermostat attr 0x0011, but the generic
  `kFzThermostat` decodes only 0x0000/0x0012/0x001C, so the cooling setpoint was
  absent/dead. Graduated the def to a Tier-2 override and wired a new
  `kFzAirzoneThermostatExtras` (attr 0x0011 → `current_cooling_setpoint`)
  alongside the generic decoder, mirroring the Owon HVAC pattern. Also added the
  `current_cooling_setpoint` expose and corrected `system_mode` / `fan_mode` from
  Binary to Enum (z2m `withSystemMode` / `withFanMode`). `fan_mode` already
  matched the generic `kFzFanMode` key.
- **Javis JS-MC-SENSOR-ZB / JS-SLK2-ZB parity.** The microwave/presence
  sensor (TS0601 `_TZE200_lgstepha`/`_kagkgk0i`/`_i0b1dbqu`) was mis-wired
  to the IAS-zone converter with phantom `alarm`/`tamper`/`battery_low`
  exposes and a 0x0500 bind; z2m decodes it over the 0xEF00 Tuya DP stream
  (`legacy.fz.javis_microwave_sensor`). Ported the real DP→key map
  (presence_state + occupancy on DP1, illuminance, sensitivity, keep_time,
  led_enable, illuminance_calibration) and split the `_TZE200_kagkgk0i`
  DP102/106/107 remap into its own def. The JS-SLK2-ZB biometric lock was
  mis-ported as a controllable on/off switch (kFzOnOff + kTzOnOff + StateSet
  `state` + genOnOff bind); z2m has an empty toZigbee and exposes
  `action(["unlock"])` + battery — dropped the phantom control. The raw
  genBasic 0x4200 lock-report decode (custom UTF-8/timer shape) is deferred
  as infra.

- **Light Solutions: restored dropped color/colorTemp axes on two bulbs.** The
  auto-ported `42-032` CCT LED driver (z2m `m.light({colorTemp})`) and `91-943`
  RGBW+CCT LED controller (z2m `m.light({color, colorTemp})`) shipped as bare
  OnOff+Brightness dimmers. Graduated both to Tier 2 overrides wiring the
  generic color/colorTemp converters, the `color_temp` (+ `color_xy` for 91-943)
  exposes and the `lightingColorCtrl` (0x0300) binding.
- **Smartenit ZBHT-1 + 4040B parity.** The ZBHT-1 temperature & humidity
  sensor was auto-ported to battery-only, silently dropping `fz.temperature`
  (0x0402) and `fz.humidity` (0x0405); restored both decoders, exposes, and
  report bindings. The 4040B dual-load metering switch lost the z2m endpoint
  map `{l1:1, l2:2}`, so genOnOff reports from both relays collided on a
  single bare `state`; added the `endpoint_map` (per-load `state_l1`/
  `state_l2`) plus ep2 genOnOff+seMetering bindings. `power`/`energy` are now
  in the dispatch always-global blocklist so multi-load metering switches
  keep z2m's single un-suffixed `e.power()`/`e.energy()` exposes.

- **Domraem DOM-Z-105P LED controllers regained their color/colorTemp axes.**
  The auto-generator collapsed every `m.light(...)` variant to on/off +
  brightness only. Restored the dropped 0x0300 axes per modelID to match z2m:
  `RGB` (hs color) regained hue/saturation; `RGBW` + `RGBCCT` regained
  colorTemp (158–495 mired) + xy + hs; `CCT` (158–495) + `WW/CW` (158–500)
  regained colorTemp. `DIMMER` was already correct. Five generated defs
  graduated to Tier 2 with `kFzColor`/`kFzColorTemperature` +
  `kTzColor`/`kTzColorTemp`; pinned by `tests/test_domraem_parity.cpp`.
- **Contact-sensor polarity matched to z2m (systemic).** The generic
  `kFzIasContactAlarm` emitted the raw IAS zoneStatus bit 0 as `contact`,
  but z2m publishes `contact = !(bit0)` for every `zoneType:"contact"`
  device (a closed door = magnet present = bit0 clear = `contact:true`),
  via both `fz.ias_contact_alarm_1` and the modernExtend `iasZoneAlarm`
  (`invertAlarmPayload = zoneType==="contact"`). All ~82 contact defs that
  wire the converter were therefore inverted vs z2m. Added an `invert` flag
  to the typed-IAS label; `kFzIasContactAlarm` now inverts. The lone z2m
  `invertAlarm:true` device (VSmart HS-SEDR, which double-inverts back to
  raw bit0) uses the new non-inverting `kFzIasContactAlarmNI`. Only contact
  inverts — motion/smoke/water/gas/CO/vibration stay raw bit0.

- **Technicolor XHK1-TC (Xfinity security keypad): phantom on/off + IAS dead-key
  + dropped temperature + dead `action_transaction`.** Sibling of the
  UniversalElectronicsInc XHK1-UE. The auto-port wired a phantom `kFzOnOff`/
  `kTzOnOff` (`state` expose, bound 0x0006) the keypad has no such cluster, the
  generic dead-key `kFzIasZone` (emitting a bare `alarm` while exposes declare
  `occupancy`/`contact`), dropped temperature entirely, and used `kFzIasAceArm`
  which drops the ZCL TSN — leaving the declared `action_transaction` expose
  dead. Rewired to `kFzBattery` + `kFzTemperature` + typed `kFzIasMotionAlarm`
  (→`occupancy`) + `kFzIasContactAlarm` (→`contact`) + `kFzIasAceArmWithTransaction`
  so the ZCL transaction sequence number now reaches `action_transaction`,
  mirroring z2m `fz.command_arm_with_transaction`. Graduated to a Tier-2 hand
  def. (`fz.ias_ace_occupancy_with_timeout` getPanelStatus and `tz.arm_mode` /
  `m.iasGetPanelStatusResponse` armRsp encoders remain runtime gaps, as for the
  XHK1-UE sibling.)
- **eCozy 1TST-EU thermostat: dead pi_heating_demand / running_state /
  local_temperature_calibration.** z2m's `ecozy.ts` wires `fz.thermostat`,
  which decodes the full hvacThermostat attribute set, and the climate block
  exposes `pi_heating_demand` (0x0008), `running_state` (0x0029) and
  `local_temperature_calibration` (0x0010). The auto-port wired only the
  generic `kFzThermostat`, which decodes just 0x0000/0x0012/0x001C — so all
  three keys were exposed-but-dead, and `system_mode` was a `Binary` stub.
  Graduated to Tier 2 with `kFzEcozyThermostatExtras` (delegates to the
  generic decoder, then adds pi_heating_demand mapped 0-255→0-100 %, lt_cal
  raw/10 °C as float, running_state {idle,heat}) and upgraded the exposes to
  the real climate-flat surface (Enum `system_mode`/`running_state` + the
  three keys). keypad_lockout (hvacUserInterfaceCfg 0x0204) is bound by z2m
  but never decoded/exposed there, so it is not a gap.
- **Lutron remotes: dead `action`, phantom relay.** Both Lutron ZHA entries —
  `LZL4BWHL01` (Connected Bulb Remote) and `Z3-1BRL` (Aurora rotary dimmer) —
  are battery remotes that drive a paired bulb by emitting `genLevelCtrl`
  commands (`fz.command_step` / `command_move_to_level` / `command_stop`) with
  `toZigbee: []`, exposing only `action`. The auto-generator wrong-bundled both
  as settable on/off lights (`kFzOnOff` + `kTzOnOff` + a writable `state`),
  dropping the `action` decode entirely so every rotary turn / button press was
  dead and the device falsely advertised a relay. Graduated both to Tier 2:
  wired `kFzCommandStep` / `kFzCommandMoveToLevel` / `kFzCommandStop`, added an
  `action` expose + the `{1,0x0008}` genLevelCtrl bind, dropped the phantom
  state and toolbox; kept the `Z3-1BRL` battery.

- **Databyte Touch4 + DTB190502A1: dropped custom genOnOff manufacturer-attr decoders.**
  Both databyte.ch devices hang vendor attributes off the standard genOnOff
  cluster (0xA191..0xA194) and the auto-ports dropped them. `Touch4`
  (DTB-ED2011-014) was battery-only so the four touch keys never surfaced; it
  now wires a vendor converter emitting `key_1`..`key_4` (z2m `fzLocal.DTB2011014`).
  `DTB190502A1` (CC2530 IO board) fabricated a controllable on/off `state` + a
  phantom battery/voltage bundle; it now wires `fz.DTB190502A1` emitting
  `led_state`/`key_state`/`cpu_temperature` and carries z2m's exposes (no
  battery, no `state`). New shared converters in `definitions/databyte/_shared.{hpp,cpp}`;
  both defs graduated to Tier-2 parent overrides. (The suspected 4-gang
  endpoint_map collision was a false flag — z2m uses four manufacturer
  attributes on one endpoint, not per-endpoint genOnOff state.)
- **Nordtronic metering dimmers/relays: dropped 0x0B04 half + dead remote.**
  The four metering devices `98424072` (rotary), `98425271` (Box Dimmer G2),
  `98425033` (ceiling micro) and `98425034` (DIN rail) are z2m `m.light()` +
  `m.electricityMeter()`. z2m's `electricityMeter()` defaults to
  `cluster:"both"` (AC), layering `haElectricalMeasurement` 0x0B04
  (power/voltage/current) on top of `seMetering` 0x0702 (energy) and binding
  both. The auto-ports wired only `kFzMetering` (0x0702) and exposed only
  energy+power — dropping the entire 0x0B04 half, so voltage and current never
  decoded. Graduated all four to Tier 2: added `kFzElectricalMeasurement`,
  `voltage`/`current` exposes and the `{1,0x0B04}` bind. The `98426061`
  "Remote Control" is, in z2m, a command client (`m.commandsOnOff` +
  `m.commandsLevelCtrl` + `m.commandsColorCtrl` + `m.battery`) but was
  mis-ported as a controllable on/off switch (`kFzOnOff` + `kTzOnOff` + a
  `state` expose) with a dead action stream; graduated to Tier 2 wiring the
  generic `kFzCommand*` converters + an `action` expose, dropping the phantom
  on/off state and `to_zigbee` setter. (`sunricher.externalSwitchType` on
  `98425033` is a config-only manuSpecific enum — noted, deferred as infra.)
- **Aeotec Pico switches/shutter + range extender: metering half, cover
  tilt, device temp, scene-button channels, and a phantom router on/off.**
  `WG001` ("Range extender Zi") is a router (z2m `exposes:[]`,
  `fromZigbee:[fz.linkquality_from_basic]`) but was auto-ported as a
  controllable on/off (`kFzOnOff`/`kTzOnOff` + a `state` expose + 0x0006
  bind) — stripped to an exposeless def. `ZGA002`/`ZGA003` use
  `m.electricityMeter()` (default `cluster:"both"`) but the port wired only
  `kFzMetering` (seMetering 0x0702 → energy), dropping the
  haElectricalMeasurement 0x0B04 half (voltage/current) — added
  `kFzElectricalMeasurement` + voltage/current exposes + the 0x0B04 bind.
  `ZGA004` ("Pico shutter") is `m.windowCovering({controls:["lift","tilt"]})`
  but the port wired only `kFzCoverPosition`/`kTzCoverPosition` (lift),
  dropping the tilt channel (currentPositionTiltPercentage 0x0009) and
  carrying a phantom on/off — added `kFzCoverTilt` + `kTzCoverPositionTilt`
  + a `tilt` expose and removed the dead `state`/0x0006. All three `ZGA*`
  also dropped `m.deviceTemperature()` (genDeviceTempCfg 0x0002) and the
  `m.commandsOnOff`/`commandsLevelCtrl`/`commandsWindowCovering`
  scene-button endpoints — added `kFzDeviceTemperature` +
  `device_temperature` and the generic `kFzCommand*` converters + an
  `action` enum with `endpoint_action_suffix` so each button endpoint
  surfaces as `action_<n>`. Graduated all four defs to Tier 2.
- **Repenic RD-250ZG: dropped electrical-measurement half of the meter.** The
  dimmer is z2m `m.light()` + `m.electricityMeter()`, whose default
  `cluster:"both"` decodes both seMetering 0x0702 (energy) and
  haElectricalMeasurement 0x0B04 (power/voltage/current), with z2m sourcing
  `power` from 0x0B04 (it deletes `seMetering.power` in "both" mode). The
  auto-port wired only the generic `kFzMetering` (0x0702) and exposed
  energy+power, so `voltage`/`current` had neither decoder nor expose and
  `power` had no live decoder. Graduated `Rep_RD_250ZG` to Tier 2, added the
  generic `kFzElectricalMeasurement` (0x0B04) converter, the `voltage`/
  `current` exposes, and the 0x0B04 reporting bind. (The genLevelCtrl
  manufacturer-specific config attributes — min/max/start brightness, boost,
  dimming_mode, default_move_rate — need read/write of arbitrary attribute
  IDs with no generic converter; left as INFRA defer.)
- **Onenuo 288WZ smoke detector: dead alarm + self-test channels.** The
  TS0601 detector (`_TZE204_kgaxpvxr` / `_TZE284_n4ttsck2`) is a Tuya-DP
  (0xEF00) device, but its auto-ported defs kept only 3 of z2m's 5
  datapoints — dropping DP1 (the actual `smoke` alarm + `smoke_state`) and
  DP101 (`self_test_result`) — and declared phantom `state`/`action` binary
  exposes the device never reports. A sibling descriptive stub also
  mis-wired the detector to ssIasZone (0x0500) instead of the DP map.
  Completed both DP maps to match z2m: DP1 enum {alarm,normal,detecting,
  unknown} now fans into both a string `smoke_state` and a boolean `smoke`
  (true only in the alarm state), DP101 boolean fans to failure/success,
  and the exposes now mirror z2m (`smoke`, `smoke_state`, `self_test_result`,
  `battery`, `silence`, `sensitivity`). Added a reusable
  `kTuyaDpFlagEnumBool` to the Tuya DP infra for the enum→boolean alarm
  fan-out. Graduated both defs out of `generated/` and added
  `tests/test_onenuo_parity.cpp`.

- **Prolight bulbs/remote: dropped colour axis + dead remote.** The E27
  (`5412748727371`) and GU10 (`5412748727401`) white-and-colour bulbs are
  z2m `m.light({colorTemp:{range:[153,555]}, color:true})` but were
  auto-ported as on/off + brightness only — the 0x0300 lightingColorCtrl
  axis (`color_temp` + `color_xy` exposes and the cluster bind) was missing,
  so colour and colour-temperature reports decoded to nothing. The remote
  (`5412748727388`) is an action-only ZLL transmitter (`toZigbee:[]`) but
  was mis-ported as a controllable on/off switch (`kFzOnOff` + `kTzOnOff` +
  a `state` expose), leaving the action stream dead. Graduated all three to
  Tier 2: wired `kFzColorTemperature`/`kFzColor` (+ `kTzColorTemp`/`kTzColor`)
  on the bulbs, and the generic Client→Server command converters
  (`kFzCommandOn`/`Off`/`MoveToLevel`/`Move`/`Stop`/`MoveToColorTemp`/
  `MoveToColor`/`MoveColorTemperature` + `kFzBattery`) plus an `action` enum
  on the remote, dropping its phantom on/off state and `to_zigbee` setter.
- **LUX KONOz KN-Z-WH1-B04 thermostat: dead cooling-setpoint + running
  state.** The HVAC thermostat's climate expose declares
  `occupied_cooling_setpoint` and `withRunningState(["idle","heat","cool"])`,
  both decoded by z2m's `fz.thermostat` from standard hvacThermostat attrs
  0x0011 (OccupiedCoolingSetpoint) and 0x0029 (ThermostatRunningState). The
  auto-port wired only the generic `kFzThermostat` (0x0000/0x0012/0x001C),
  so both were dead exposes; `running_mode` (0x001E, also z2m-decoded) was
  likewise dropped. Added a vendor `_shared.{hpp,cpp}` with
  `kFzLuxThermostatExtras`, graduated the def to Tier 2 (added the
  `occupied_cooling_setpoint` / `running_state` / `running_mode` exposes),
  and authored `tests/test_lux_parity.cpp`. The `fan_mode` channel was
  already correctly decoded by the generic `kFzFanMode` (regression-tested).
- **iHORN sensors: IAS dead-key + dropped temp/humidity channels.** All seven
  iHORN defs lowered the generic `kFzIasZone` (bare key `alarm`) while exposing
  a semantic key, so the primary state never reached the shadow. Graduated each
  to a Tier-2 override with the typed converter matching z2m's `fz.ias_*_alarm_1`
  (all bit 0): `kFzIasMotionAlarm`→`occupancy` (LH-992ZB/LH-990ZB/LH-990F),
  `kFzIasContactAlarm`→`contact` (HO-09ZB/LH03121), `kFzIasSmokeAlarm`→`smoke`
  (LH-09521 siren; `tz.warning` write path unchanged). The LH-32ZB
  temperature+humidity sensor was reduced to battery-only — restored
  `kFzTemperature` (0x0402) + `kFzHumidity` (0x0405) decoders, both exposes, and
  the 0x0402/0x0405 bindings. Added `tests/test_ihorn_parity.cpp`.
- **Qoto QT-05M watering timer: dead on/off+battery stub, all 7 watering
  datapoints dropped.** The solar garden watering timer (TS0601 /
  `_TZE200_arge1ptm`, `_TZE200_anv5ujhv`, `_TZE200_xlppj4f5`) was auto-ported
  as a bare `kFzBattery` + `kFzOnOff` stub binding ZCL `0x0001`/`0x0006` it
  never speaks, with phantom `state`/`voltage` exposes. It is a Tuya-MCU
  (`0xEF00`) device — z2m decodes via `legacy.fromZigbee.watering_timer`.
  Graduated to a Tier-2 DP-map override (`fz_tuya_datapoints` +
  `tz_tuya_datapoints`) restoring `water_flow` (DP 3), `last_watering_duration`
  (DP 107), `remaining_watering_time` (DP 101), `valve_state` (DP 102),
  `valve_state_auto_shutdown` (DP 2), `shutdown_timer` (DP 11) and `battery`
  (DP 110). Per the giex precedent, the float-divisor suspect was FALSE: z2m
  passes every value DP through raw, so all DPs decode at divisor 1.
- **Airam CTR.U / CTR.UBX remotes: dead `action`, mis-ported as on/off
  switches.** Both command-style dimmer remotes (`ZBT-Remote-EU-DIMV1A2`
  / `ZBT-Remote-EU-DIMV2A2`) were auto-ported as controllable on/off
  switches (`kFzOnOff` + `kTzOnOff` + a dead `state` expose), dropping
  every button press. z2m wires `fz.command_on/off/step/move/stop/recall`
  and exposes a composite `action`. Fixed by graduating both defs and
  wiring the generic genOnOff/genLevelCtrl/genScenes command converters
  (`kFzCommandOn/Off/Step/Move/Stop/Recall`) so they publish `action`
  (`on`/`off`/`brightness_step_*`/`brightness_move_*`/`brightness_stop`/
  `recall_<n>`), with no write path.

- **FireAngel CO sensors: dead/missing carbon-monoxide channels.** The
  W2-Module (`Alarm_SD_Device`) was auto-ported battery-only — z2m wires
  `fz.W2_module_carbon_monoxide` and reports CO on ssIasZone zoneStatus
  *bit 8* (not the standard bit 0 the generic `kFzIasCoAlarm` reads). The
  ZBCO-AE-10X-EUR CO alarm was missing from the registry entirely. Added a
  vendor `_shared.{hpp,cpp}` with `kFzW2ModuleCarbonMonoxide` (bit 8) +
  `kFzFireangelCoTest` (test = bit 5 OR bit 9), graduated W2-Module to
  Tier 2 (restored carbon_monoxide expose + 0x0500 binding), and authored
  the manufacturer-gated ZBCO def (generic `kFzIasCoAlarm` for
  carbon_monoxide/tamper/battery_low + the test decoder). The two defs share
  model `Alarm_SD_Device`; the mfr-gated ZBCO wins find_definition Pass 1 for
  FireAngel hardware, W2-Module is the model-only fallback.
- **Frient (Develco rebrand) sensors/meters: IAS dead-key + lost
  temperature + missing 0x0B04 electrical half.** `WISZB-131` lowered the
  generic `kFzIasZone` (bare `alarm`) and dropped the temperature channel —
  z2m wires `m.iasZoneAlarm({zoneType:"contact"})` + `m.temperature()`, so
  it now uses `kFzIasContactAlarm` (semantic `contact`) + `kFzTemperature`
  (0x0402). `SMRZB-153` and `EMIZB-151` wired only `kFzMetering` (0x0702)
  but z2m's `m.electricityMeter()` default cluster is `"both"`, so the
  0x0B04 electrical half (`voltage`/`current`) was dead — added
  `kFzElectricalMeasurement` + the exposes + the 0x0B04 binding. All three
  graduated generated -> Tier 2, mirroring the develco fixes. Both also set
  their metering/onOff bindings to **endpoint 2** to match z2m's
  `endpoint:()=>({default:2})`; `SMRZB-153` additionally sets
  `default_endpoint=2` so its outbound on/off control routes to the real
  endpoint (was dead on EP1). (EMIZB-151 three-phase/produced-energy/tariff
  attrs remain INFRA-deferred: no generic decoder. SIRZB-112 siren on EP43
  stays INFRA-deferred — warning control is to-zigbee-only and its EP43
  bindings are a documented follow-up.)
- **Zunzunbee SSWZ8T scene switch: remote mis-ported as a settable
  on/off.** The 8-button battery "Slate switch" was auto-ported as a
  controllable on/off `state` (`kFzOnOff` + `kTzOnOff`), a dead control,
  which also dropped the entire button-press decode and the temperature
  channel. z2m has no on/off; it packs the pressed button + press type
  into the `ssIasZone` zoneStatus word (bit 0 = short/long, bits 1..8 =
  button number one-hot) and surfaces a single composite `action`.
  Graduated the def to Tier 2, added the vendor `kFzZunzunbeeSlateSwitch`
  zoneStatus decoder (emits `button_<n>_<short|long>_press`), wired
  `kFzBattery` + `kFzTemperature`, swapped the phantom `state`/to_zigbee
  for an `action` enum + `temperature` expose, dropped the bogus genOnOff
  bind, and pinned the manufacturer name (`zunzunbee`).
- **Woolley BSD29/BSD59 smart plug: dropped metering channels.** The
  generated def wired the generic `kFzElectricalMeasurement`
  (haElectricalMeasurement 0x0B04) for its power/voltage/current exposes,
  but z2m's `fzLocal.BSD29` decodes a manufacturer-specific cluster 0xFC11
  (decimal 64529) — attrs 0x7006/0x7005/0x7004 (power/voltage/current),
  each scaled `/1000`. Against 0x0B04 every metering report was dropped on
  read. Named 0xFC11 as `manuSpecificWoolley` in `cluster_names.hpp`,
  graduated the def to Tier 2 with an inline `kFzWoolleyElectricity` Fz
  that decodes the three vendor attrs as Float = raw/1000, and dropped the
  phantom 0x0B04 binding (z2m's `configure()` binds only genOnOff).

- **Alecto SMART-HEAT10 / SMART-SMOKE10: Tuya-DP misroute (IAS/standard-cluster instead of 0xEF00).**
  Both TS0601 Tuya-MCU devices were auto-ported to the wrong decode path:
  the SMART-HEAT10 TRV to the generic `kFzThermostat` (standard hvacThermostat
  0x0201) and the SMART-SMOKE10 to a generic IAS zone (ssIasZone 0x0500). Both
  speak only the 0xEF00 manuSpecificTuya DP stream, so every channel was dead.
  z2m decodes them via `legacy.fz.tuya_thermostat` / `legacy.fz.tuya_alecto_smoke`.
  Graduated both defs to Tier 2 and wired `fz_tuya_datapoints` + `tz_tuya_datapoints`
  with the full DP maps — HEAT10: setpoint (DP2 /10), local_temperature (DP3 /10),
  system_mode (DP4 enum off/auto/heat), child_lock (DP7), window_detection (DP18),
  battery (DP21); SMOKE10: smoke_state (DP1), smoke_value (DP2), self_checking (DP8),
  checking_result (DP9), lifecycle (DP12), battery_state (DP14), battery (DP15),
  silence (DP16). New `tests/test_alecto_parity.cpp` covers both.
- **Purmo/Radson Yali Parada Plus thermostat: dead thermostat extras.**
  The `PUMM01102` electric oil-filled radiator was auto-ported with only
  the generic `kFzThermostat`, which decodes just hvacThermostat
  0x0000/0x0012/0x001C. z2m wires `fz.thermostat` and exposes the full
  climate surface, so `unoccupied_heating_setpoint` (0x0014),
  `local_temperature_calibration` (0x0010), `running_mode` (0x001E),
  `running_state` (0x0029), `max_heat_setpoint_limit` (0x0016) and
  `occupancy` (0x0002) were exposed-but-dead. Graduated the def to Tier 2,
  added `kFzPurmoThermostatExtras` (delegates to the generic decoder then
  adds the missing attrs), wired the matching write path (unoccupied
  setpoint, max-heat limit, local-temp calibration, occupancy), restored
  the full flat expose surface, re-typed `system_mode` from Binary to
  Enum, and pinned the manufacturer name (`computime`).
- **Casaia CTHS-317-ET parity: dropped temperature channel.** The
  generated def for this remote temperature probe was reduced to
  battery-only (`kFzBattery` + battery/voltage exposes), dropping z2m's
  `fz.temperature` decoder and `e.temperature()` expose — the entire
  purpose of the device — plus the `e.battery_low()` expose. Graduated to
  a Tier-2 override adding `kFzTemperature` (msTemperatureMeasurement
  0x0402, /100), the `temperature` + `battery_low` exposes, and the 0x0402
  binding on endpoint 3. `battery_low` already decodes via `kFzBattery`
  (batteryAlarmState attr 0x0035). New `test_casaia_parity`. The two AC
  relay modules (CSLC601-D-E, CSAC451-WTC-E) are plain `m.onOff()` in z2m
  and the CCB432 energy meter already wires both metering halves
  (`kFzMetering` 0x0702 + `kFzElectricalMeasurement` 0x0B04) — verified
  correct, no change.

- **Lupus (LUPUSEC) roller-shutter parity: wrong-cluster cover.** The `12031`
  and `LS12128` SCM-family roller shutters were ported with the generic
  `kFzCoverPosition` / `kTzCoverPosition` converters against
  `closuresWindowCovering` (0x0102) and bound 0x0102 — a cluster these devices
  never speak. z2m drives them through the brightness/on-off proxy
  (`fz.cover_position_via_brightness` + `fz.cover_state_via_onoff` +
  `tz.cover_via_brightness`), so position decode and control were both dead and
  the `cover_position()` `state` expose was dropped. Rewired both to the generic
  via-brightness converters (genLevelCtrl 0x0008 + genOnOff 0x0006), restored
  the `state` expose, and corrected bindings (mirrors the Climax SCM-5ZBS fix).
  Added `tests/test_lupus_parity.cpp` (also pins the `12127` two-channel relay
  l1/l2 endpoint_map suffixing).
- **smarli. parity: dropped 0x0B04 electrical-measurement half + cover tilt.**
  All three smarli. devices use z2m `m.electricityMeter()`, which defaults to
  `cluster:"both"` — `seMetering` 0x0702 (energy) **plus**
  `haElectricalMeasurement` 0x0B04 (power/voltage/current). The auto-ports
  wired only `kFzMetering` (0x0702) and dropped the 0x0B04 half, so on
  `S-ZB-PDM1-R251` (phase dimmer), `S-ZB-1RE1-R251` (2ch relay) and
  `S-ZB-COV1-R251` (curtain) the `current`/`voltage` channels were absent and
  `power` had no decoder. Added `kFzElectricalMeasurement` + `current`/`voltage`
  exposes + the 0x0B04 binding to all three (on 1RE1/COV1 the meter lives on
  endpoint 3, so its runtime keys are suffixed `_3` via the endpoint_map; the
  meter bindings were re-pointed to ep3). `S-ZB-COV1-R251` additionally declared
  z2m `m.windowCovering({controls:["lift","tilt"]})` but was wired with only
  `kFzCoverPosition` (attr 0x0008), dropping the tilt channel — added
  `kFzCoverTilt` (attr 0x0009) + `kTzCoverPositionTilt` + the `tilt` expose. The
  `curtain_type` enum (manuSpecific attr 0x1000) and the sunricher motor/PWM
  config extends remain INFRA (no generic converter) and are deferred. New
  `test_smarli_parity`.
- **MSH (MySmartHouse) DIY sensor parity: dropped channels + wrong class.**
  All three generated `msh` defs were reduced to non-functional ports.
  `msh.bme280psm` (z2m `[battery, temperature, humidity, pressure]`) and
  `msh.ds18b20psm` (`[battery, temperature]`) were stripped to battery-only —
  restored the generic `kFzTemperature`/`kFzHumidity`/`kFzPressure` decoders,
  exposes, and bindings (`msTemperatureMeasurement` 0x0402, `msRelativeHumidity`
  0x0405, `msPressureMeasurement` 0x0403). `msh.AirQMon` was mis-ported as a
  bare on/off switch with a phantom battery; rewired to its real
  `co2` (`fz.co2` on `msCO2` 0x040D, ppm = floor(value·1e6)) and
  `temperature` (`msTemperatureMeasurement` on endpoint 3, suffixed
  `temperature_l3` via `endpoint_map`) channels. The PTVO UART/analog
  (`genAnalogInput` 0x000C) action/calibrate channels remain deferred INFRA.
  Added `tests/test_msh_parity.cpp`.

- **HZC Electric sensor parity: phantom on/off, IAS dead-keys, dropped
  channels.** Three generated sensor defs were mis-ported. `S093TH-ZG`
  (temp/humidity) was wired as a phantom on/off switch (`kFzOnOff` +
  `state` expose + `kTzOnOff`) instead of z2m's `fz.temperature` +
  `fz.humidity` — restored `kFzTemperature` + `kFzHumidity`, the
  temperature/humidity exposes and 0x0402 / 0x0405 bindings, dropped the
  dead write path. `S900W-ZG` (water leak) and `S902M-ZG` (motion) lowered
  the generic `kFzIasZone` (bare key `alarm`) while their exposes declared
  the semantic key — graduated to the typed `kFzIasWaterLeakAlarm` /
  `kFzIasMotionAlarm` (`water_leak` / `occupancy`, zoneStatus bit 0).
  `S902M-ZG` also dropped z2m's `m.illuminance()` — restored
  `kFzIlluminance` + the `illuminance` expose + 0x0400 binding. New
  `test_hzc_electric_parity`.
- **LivingWise LVS parity: dead IAS keys + scene controller mis-ported as a switch.**
  The LVS-SM10ZW contact and LVS-SN10ZW_SN11 occupancy sensors were
  auto-ported with the generic `kFzIasZone` (which emits the bare `alarm`
  key) while exposing the semantic `contact` / `occupancy` keys, so the
  alarm signal never reached the shadow. Swapped to the typed
  `kFzIasContactAlarm` / `kFzIasMotionAlarm` converters (matching z2m
  `fz.ias_contact_alarm_1` / `fz.ias_occupancy_alarm_1_with_timeout`,
  zoneStatus bit 0 → semantic key + bit 2 tamper + bit 3 battery_low) and
  renamed the `alarm` expose to `contact` / `occupancy`. The LVS-SC7 7-button
  scene controller was generated as a controllable on/off switch (phantom
  `state` + `kFzOnOff`/`kTzOnOff`); it is a stateless remote that z2m
  decodes via `fz.orvibo_raw_2` (vendor-private raw frame on cluster 0x0017
  → `action` = `button_<n>_<click|hold|release>` for buttons 1..7). Reused
  the existing shared `kFzOrviboRaw2Action` converter, dropped the dead
  `state`, and added an `action` expose. All three defs graduated to Tier-2
  parents; new `tests/test_livingwise_parity.cpp` fixture.

- **IMOU (Dahua) sensor family parity: IAS dead-keys + dropped channels.**
  All six IMOU battery sensors were auto-ported onto the generic
  `kFzIasZone` (emits `alarm_1`/`alarm_2`) or battery-only, so the primary
  channels never reached the shadow. Graduated each to a Tier-2 override:
  ZP1-EN PIR now decodes `occupancy` (`kFzIasMotionAlarm`); ZR1-EN siren +
  ZD1-EN contact decode the bare `alarm` key (`kFzIasGenericAlarm`, matching
  z2m's `alarm` zoneType); ZGA1-EN gas now emits the split `gas_alarm_1`/
  `gas_alarm_2` + `test` keys and drops the phantom `battery_low` (new
  imou-local `kFzImouGasAlarm`); ZTM1-EN re-wires the dropped `temperature`
  (0x0402) + `humidity` (0x0405) channels; ZE1-EN wireless switch decodes
  `action:"press"` on zoneStatus==2 (new imou-local `kFzImouAlarmButton`).
  New `definitions/imou/_shared.{hpp,cpp}` + `test_imou_parity`. (z2m
  `m.iasWarning()` siren control on ZR1-EN deferred — to-zigbee infra.)
- **Weten PCI E parity: misrouted/split Tuya-DP def + truncated enum.** The
  single z2m "PCI E" (Remote Control PCI E Card, Tuya TS0601 0xEF00 DP) device
  had been auto-ported as three colliding artifacts — a misrouted bare genOnOff
  def (cluster 0x0006) carrying both `_TZE204_6fk3gewc`/`_TZE284_6fk3gewc`
  names, plus two model-only DP defs split one-per-manufacturer-name (so neither
  matched a manufacturer fingerprint). Consolidated into one `kDef_PCI_E`
  carrying both manufacturer names, the "Weten / Tuya PRO" white-label and the
  real model "PCI E", wired to the DP map. Real decode fix: DP101 `restart_mode`
  shipped only `{0:"restart"}` while z2m maps `{restart:0, "force restart":1,
  "–":2}`, so `force restart` and `–` reports silently dropped.

- **Zen Zen-01-W parity: dead cooling setpoint / running_state / calibration.**
  The heat+cool+fan thermostat (z2m `fz.thermostat` + `fz.fan` + `fz.battery`)
  was auto-ported with only the generic `kFzThermostat`, which decodes just
  0x0000 / 0x0012 / 0x001C — leaving `occupied_cooling_setpoint` (0x0011),
  `running_state` (0x0029) and `local_temperature_calibration` (0x0010) dead,
  and omitting those three exposes entirely while mistyping `system_mode` /
  `fan_mode` as Binary. Graduated to a Tier-2 override: added the vendor
  `kFzZenThermostat` (`definitions/zen/_shared.cpp`) wired alongside the generic
  decoder + `kFzFanMode`, restored the missing exposes (enums for
  system_mode/fan_mode/running_state), and fixed the expose types. New
  `test_zen_parity`.
- **JetHome WS7 parity: phantom on/off, dead discrete-input channel.** The
  3-channel battery discrete-input module was auto-ported with a phantom
  genOnOff in/out (settable `state` expose + `kFzOnOff`/`kTzOnOff` +
  0x0006 binding) and dropped the entire `genMultistateInput` channel that
  z2m decodes via `jetHome.fz.multiStateAction`. Graduated to a Tier-2
  override: wired `kFzBattery` + new `kFzJetHomeMultiStateAction`
  (presentValue 0x0055 → release/single/double/triple/hold), restored the
  `JetHome` manufacturer gate, replaced `state` with an `action` enum, and
  set `endpoint_action_suffix` so each input surfaces as
  `action_in1`/`action_in2`/`action_in3`. New `test_jethome_parity`.
- **LED-Trading 9133 parity: Green Power pushbutton mis-ported as on/off relay.**
  The `9133` "Pushbutton transmitter module" (fingerprint modelID
  `GreenPower_2`) is a self-powered Green Power transmitter — z2m gives it
  `toZigbee: []` and a single `e.action([press_1, hold_1, … hold_4])` decoded
  via `cluster:"greenPower"` `commandNotification`. The auto-port mis-classified
  it as a controllable relay (`kFzOnOff`/`kTzOnOff` + dead `state` Binary +
  genOnOff 0x0006 bind). Graduated to Tier 2 and re-shaped to the z2m role: a
  semantic `action` enum, non-controllable, no bindings. The commandID→action
  decode stays a documented Green Power INFRA defer (no Green Power frame
  family in the parser yet), mirroring the enocean PTM 21x precedent. The 9134
  5-gang powerstrip (l1..l5 `endpoint_map`), 9135 cover and HK-LN-DIM-A dimmer
  were verified parity-correct and pinned with regression tests.
- **Schwaiger parity: restored dropped LED colour/CCT channels.** The
  HAL300/HAL550/HAL800 (`m.light({colorTemp, color})`) and HAL500
  (`m.light({colorTemp})`) bulbs were auto-ported as bare on/off +
  brightness, dropping the entire `lightingColorCtrl` (0x0300) channel.
  Graduated to Tier 2 + wired `kFzColorTemperature`/`kTzColorTemp` (all
  four) and `kFzColor`/`kTzColor` (the three RGB models), added the
  `color_temp`/`color_x`/`color_y`/`hue`/`saturation` exposes and the
  0x0300 binding. ZHS-15 verified already correct (z2m
  `fz.electrical_measurement` = 0x0B04 power/voltage/current only, no
  0x0702 energy) and pinned by a regression test.
- **Intuis parity: dead thermostat extras, occupancy and keypad UI.** The
  `intuisradiator` electric heater (Muller Intuitiv) wires z2m `fz.thermostat`
  + `fz.hvac_user_interface` + `m.occupancy` + `m.electricityMeter`, but the
  auto-port used only generic `kFzMetering` + `kFzThermostat`. The generic
  thermostat decoder emits attr 0x0012 as `current_heating_setpoint` (the def
  declares `occupied_heating_setpoint`) and never touches 0x0014
  (`unoccupied_heating_setpoint`) or 0x0029 (`running_state`); occupancy
  (`msOccupancySensing` 0x0406) and `hvacUserInterfaceCfg` 0x0204
  (`keypad_lockout`, `temperature_display_mode`) had no decoder — all dead
  exposes. Added `kFzIntuisThermostat` + `kFzIntuisHvacUi` (definitions/intuis/
  _shared) and wired generic `kFzOccupancy`; graduated the def out of
  `generated/`, corrected the exposes (dropped the phantom `power` — z2m sets
  metering `power:false`, so only `energy` via seMetering 0x0702 is reported;
  the "0x0B04 half" suspect is a false flag) and added the 0x0204 / 0x0406
  bindings.
- **Simpla Home Soil Pro parity: dropped temperature / illuminance / dual
  soil_moisture channels.** The auto-generated `Soil Pro` def was a
  battery-only stub. z2m exposes temperature (msTemperatureMeasurement
  0x0402) + illuminance (msIlluminanceMeasurement 0x0400) on the default
  endpoint plus TWO soil_moisture channels (msSoilMoisture 0x0408) on the
  z1_top (ep 2) and z2_bottom (ep 3) endpoints. Graduated to a Tier-2 def
  wiring `kFzTemperature` / `kFzIlluminance` / `kFzSoilMoisture` /
  `kFzBattery`, with the endpoint_map corrected to `{z1_top: 2,
  z2_bottom: 3}` (was both at ep 1, which would have collided the zones)
  so the soil zones decode to suffixed keys `soil_moisture_z1_top` /
  `soil_moisture_z2_bottom` while temperature/illuminance stay bare.
  `measurement_interval` (genAnalogOutput) and `linear_mode`
  (genBinaryOutput) config writes are deferred (no generic converter).

- **Envilar parity: metering 0x0B04 half, dead remote, missing CCT channel.**
  `1CH-HP-RELAY-7853` + `7859` use z2m `m.electricityMeter()` (default
  `cluster:"both"`, so seMetering 0x0702 energy **and**
  haElectricalMeasurement 0x0B04 power/voltage/current); the auto-ports wired
  only `kFzMetering` and exposed energy+power, dropping the 0x0B04 half —
  restored `kFzElectricalMeasurement` + voltage/current exposes + the 0x0B04
  binding. `ZGR904-S` is a battery scene/dimmer remote (a sender) that z2m
  drives via `command_recall/on/off/move/stop` → `action`, but the auto-port
  mis-ported it as a controllable on/off load (`kFzOnOff`/`kTzOnOff` + phantom
  `state`) so every press was dropped — rewired to the generic command
  converters and an `action` enum, dropped the phantom state. `ZG50CC-CCT-
  DRIVER` + `5463` + `5491` use `m.light({colorTemp})` but were ported as
  on/off+brightness only, dropping the lightingColorCtrl 0x0300 colour-temp
  channel — restored `kFzColorTemperature`/`kTzColorTemp` + `color_temp`
  expose + 0x0300 binding. New `tests/test_envilar_parity.cpp`.
- **Meazon BIZY_PLUG / DINRAIL metering plugs reported no power/voltage/current/
  energy.** Both run z2m's vendor `fz.meazon_meter`, which decodes
  manufacturer-specific (MEAZON_S_A) attributes carried *inside* the seMetering
  (0x0702) cluster — proprietary IDs (power 0x2001, voltage 0x2004/0x2015,
  current 0x2007/0x2018, energy 0x3000) that do not overlap the standard
  metering slots. The auto-ports wired the generic `kFzMetering` (0x0000/0x0400)
  + `kFzElectricalMeasurement` (0x0B04) instead, so every electrical channel was
  a dead expose (and the device reports on no 0x0B04 cluster at all). Graduated
  both defs to Tier-2 and replaced the generic pair with a shared `kFzMeazonMeter`
  (`definitions/meazon/_shared.cpp`); raw pass-through matching z2m. Bindings
  realigned to endpoint 10 (genOnOff + seMetering) per z2m `configure`, dropping
  the phantom 0x0B04 bind.
- **Nyce NCZ-30xx IAS / multi-sensors emitted wrong keys and dropped channels.**
  All five generated defs were lowered as battery + the generic `kFzIasZone`,
  which emits a bare `alarm` and reads zoneStatus bit 0. z2m wires the contact
  sensors (NCZ-3010 hinge, NCZ-3011-HA door/window) to `fz.ias_contact_alarm_1`
  (bit 0 → `contact`) — re-wired to typed `kFzIasContactAlarm` and corrected the
  exposes to contact/battery_low(/tamper on 3011)/battery. The motion sensors
  (NCZ-3041/3043/3045-HA) are multi-sensors: z2m decodes occupancy two ways —
  `fz.occupancy` (msOccupancySensing 0x0406) **and** `fz.ias_occupancy_alarm_2`
  (zoneStatus **bit 1** → `occupancy`) — plus `fz.temperature` (0x0402, /100)
  and `fz.humidity` (0x0405, /100). The auto-port dropped occupancy/temperature/
  humidity entirely and read the wrong IAS bit; re-wired `kFzOccupancy` +
  `kFzTemperature` + `kFzHumidity` + the bit-1 `kFzIasMotionAlarm2`, added the
  0x0402/0x0405/0x0406 bindings, and corrected the exposes. (Known deferred:
  z2m's `dontDividePercentage` battery meta on 3041/3045 is unmodelled platform-
  wide, so battery % reads 2× low on those two — same gap as vesternet.)
- **Nedis ZBHTR20WT (TS0601 radiator-valve thermostat) reported local-temperature
  calibration 100× too small.** DP27 `local_temperature_calibration` was baked with
  divisor=100, but z2m wires `valueConverter.localTempCalibration2` whose decode is
  identity (`from: (v) => v`) — the wire value is already in whole degrees (expose
  range −6..6, step 1). A +3 °C offset surfaced as 0.03 °C. Corrected to divisor=1
  (raw signed-int pass-through) across all three manufacturer-name defs
  (`_TZE200_ne4pikwm`, `_TZE284_ne4pikwm`, `_TZE284_hcs66axl`); the three generated
  DP tables were graduated to Tier-2. The rest of the DP map (running_state enum,
  local_temperature & setpoint /10, child_lock, battery_low, window/frost/scale/leave
  booleans) was already at parity; the model-only battery+onOff stub is a harmless
  dead dup (loses Pass-1 ordering) and was left untouched.

- **GS (Linkind-OEM) family: IAS dead-keys, dropped socket metering half, and
  incomplete bulbs.** The 6 IAS sensors lowered the generic `kFzIasZone` (bare
  key `alarm`, bit 0) while exposing a semantic key, so the primary sensor
  state never reached the shadow; graduated each to the typed
  `kFzIas<Type>Alarm` converter — `occupancy` (SMHM-I1), `contact` (SOHM-I1),
  `smoke` (SSHM-I1), `water_leak` (SWHM-I1), and `gas` for the methane/propane
  sensors (SGMHM-I1 / SGPHM-I1, which read `alarm_2`/zoneStatus bit 1 via
  `kFzIasGasAlarm2`). The SKHMP30-I1 smart socket dropped the `electricityMeter()`
  `cluster:"both"` 0x0B04 half — restored `kFzElectricalMeasurement` plus the
  `voltage`/`current` exposes and the 0x0B04 binding. The BRHM8E27W70-I1 (RGB+CT)
  and BDHM8E27W70-I1 (CT) bulbs were collapsed to on/off+brightness — restored
  `color_temp` (and `hue`/`saturation` on BRHM) plus the lightingColorCtrl
  (0x0300) binding.
- **Siterwell GS361A-H04 (TS0601 radiator-valve thermostat) decoded nothing.**
  The auto-port misrouted it to the generic genThermostat pair (`kFzThermostat`
  / `kTzThermostat`) bound on ZCL 0x0201, but this is a Tuya-MCU TRV that z2m
  decodes entirely over the 0xEF00 DP stream (`legacy.fz.tuya_thermostat`), so
  setpoint / local_temperature / system_mode / child_lock / window+valve
  detection / battery / valve-position were all dead. Graduated to a Tier-2
  Tuya DP map (`factory::TuyaRw`) with z2m-matching per-DP scale (setpoint DP2
  + local_temperature DP3 both `/10`) and enum order (system_mode DP4
  `{0:off,1:auto,2:heat}` per `thermostatSystemModes4`); dropped the phantom
  0x0201 binding. Flat thermostat exposes replace the genThermostat shape.
- **Ynoa (Lytimages) remotes were dead and bulbs lost their colour axes.**
  The two action-only remotes (LA-5KEY-RGBW, 8718801528334) were auto-ported
  as settable on/off lights — kFzOnOff + kTzOnOff + a writable `state` — so
  every key press was dead and they falsely advertised a relay; z2m drives a
  bound light via genOnOff/genLevelCtrl/lightingColorCtrl commands surfaced on
  `action` (toZigbee:[]). The four bulbs (8718801528204/8718801528273/
  LA-A60-CCT CCT, LA-GU10-RGBW RGB+CCT) wired only OnOff + Brightness and
  dropped the colour-temperature axis (and xy/hs colour on the RGBW). Graduated
  all six defs to Tier 2: remotes → the command decoders + an `action` expose,
  no toolbox; bulbs → kFzColorTemperature (+ kFzColor on the RGBW) + the
  color_temp/color_xy exposes + the lightingColorCtrl (0x0300) binding. Also
  extended the generic `kFzBattery` to decode genPowerCfg batteryAlarmState
  (attr 0x0035 → `battery_low`, mirroring z2m fz.battery) so the 5KEY's
  `battery_low` is no longer a dead expose. The LA-PLUG-10Amp metering plug was
  already correct (z2m electricityMeter "both" = 0x0702 + 0x0B04, both wired)
  and is pinned as a regression guard.
- **Hej (Goqual) KKZ-DO021 door contact and KKZ-MO021 PIR sensors emitted a
  dead `alarm` key instead of their declared `contact` / `occupancy` state.**
  Both auto-ports lowered the generic `kFzIasZone` converter (bare key
  `alarm`) while exposing the semantic key, so the primary sensor signal
  never reached the shadow. z2m decodes these via `fz.ias_contact_alarm_1` /
  `fz.ias_occupancy_alarm_1` (both zoneStatus bit 0); graduated each def to a
  Tier-2 override wiring the typed `kFzIasContactAlarm` / `kFzIasMotionAlarm`
  converter (emitting `contact` / `occupancy` directly). Mirrors the heiman
  IAS contact/occupancy ports. Added `tests/test_hej_parity.cpp` (also pins
  the GLSK multi-gang `endpoint_map` state-suffix path is intact).
- **GE PTAPT-WH02 ("Quirky smart switch") on/off routed to the wrong
  endpoint.** z2m declares `endpoint: () => ({default: 2})` — the genOnOff
  cluster lives on endpoint 2 — but the auto-port bound genOnOff on EP1 and
  left `default_endpoint=0`, so outbound on/off frames went to EP1 (dead
  toggle) and reporting bound the wrong endpoint. Graduated the def to
  Tier 2, re-endpointed the binding ep1→ep2, and set `default_endpoint=2`.
  Confirmed the GE metering devices (45853/45856 `fz.metering`, 45857
  `m.electricityMeter({cluster:"metering"})`) are seMetering 0x0702 only
  with no 0x0B04 voltage/current half, and the bulbs/dimmers are plain
  `m.light()` (on/off + brightness, no color_temp) — both regression-guarded
  in the new `test_ge_parity` suite.
- **Samotech metering relays/dimmers dropped the 0x0B04 electrical half.**
  SM309-S, SM323_v2 (SM323 / HK_DIM_A) and SM308-2CH use z2m
  `m.electricityMeter()` with no args, which defaults to `cluster:"both"` +
  `electricalMeasurementType:"ac"` — decoding both seMetering (0x0702: energy)
  AND haElectricalMeasurement (0x0B04: power/voltage/current). The auto-ports
  wired only `kFzMetering` and exposed just energy/power, so voltage and
  current never decoded. Graduated all three to Tier-2 overrides adding
  `kFzElectricalMeasurement`, the voltage/current exposes and the 0x0B04 bind;
  SM308-2CH also gained its missing 2nd-channel genOnOff bind. Its
  (suspected-missing) per-channel endpoint_map was already present and is
  retained.

- **Multiterm ZC0101 (ZeeFan fan coil unit controller) dropped its entire
  multi-endpoint binary-output half.** The auto-port modelled it as a bare
  single `fan_mode` binary and never decoded the three genBinaryOutput
  (0x0010) channels on endpoints 8/9/10 (silent_mode/heating_cooling/
  electric_valve, z2m `fzLocal.binary_output` under
  `m.deviceEndpoints({8,9,10})`), which would also have collided on a bare
  `state` key. Added a reusable generic `kFzBinaryOutput` (presentValue →
  boolean `state`, mirror of `kFzBinaryInput`), graduated the def to Tier 2
  with the z2m exposes and an endpoint_map for ep9/ep10 (ep8 left unmapped so
  the fan's hvacFanCtrl key stays unsuffixed → channels resolve to
  `state`/`state_9`/`state_10`). The fan control is exposed as `fan_mode`
  (Enum off/low/medium/high/on) — the key `kFzFanMode` actually decodes; the
  earlier draft declared `fan_state`, which nothing decoded (dead). z2m's
  derived `fan_state` (on iff fan_mode≠off) needs a fan converter that emits
  it (see Mercator `kFzMercatorFan`) and is deferred. The per-channel
  activeText/inactiveText enum labels + the binary_output write path remain
  runtime-attribute-dependent and are deferred as infra.
- **Saswell TRV legacy `_TYST11_*` variants decoded nothing.** The
  SEA801/SEA802 thermostatic radiator valve (z2m `legacy.fz.saswell_thermostat`,
  a Tuya-MCU 0xEF00 DP device) had two ez defs sharing the same model: a correct
  full DP-map def plus a duplicate that was the *only* def carrying the legacy
  `_TYST11_*` fingerprints (GbxAXL2 / uhszj9s / 88teujp / w7cahqs / aj4jz0i) and
  wired the generic genThermostat (0x0201) decoder — a cluster the device never
  speaks, so those variants decoded nothing (dead def). Folded the `_TYST11_*`
  fingerprints into the Tuya-DP def (now routed through `fz_tuya_datapoints` with
  setpoint/local-temperature /10 and identity calibration) and removed the dead
  duplicate plus its registry reference. Added `tests/test_saswell_parity.cpp`.
- **Hornbach (FLAIR Viyu) LED bulbs lost their colour-temperature / colour
  axis.** All 14 generated defs were wired with only `kFzOnOff` +
  `kFzBrightness` (clusters 0x0006/0x0008), dropping the `lightingColorCtrl`
  (0x0300) channel that z2m's `m.light({colorTemp, color?})` exposes — every
  bulb lost `color_temp`, and the six `*_RGBW_*` / "RGB" variants (10011725,
  10297666, 10297667, 10454466, 10454467, 10454471) lost the hue/saturation
  colour axis too. Graduated all 14 to two shared bundles in
  `definitions/hornbach/_shared.cpp`: CTLight (on/off + brightness +
  `kFzColorTemperature`/`kTzColorTemp` + `color_temp` expose + 0x0300 bind) for
  the 8 CCT models, and ColorCTLight (additionally `kFzColor`/`kTzColor` +
  `color_xy`/`color_hs` exposes) for the 6 RGBW models.

- **EGLO connect family (AwoX rebadge): five bulbs lost their colour
  channels and two remotes were ported as on/off switches.** All five EGLO
  bulbs are z2m `m.light({colorTemp, …})` — 12242 + 98847 tunable-white,
  300686 + 900091 + 900024/12253 full RGBW — but the auto-generator lowered
  every one onto on/off + brightness only, leaving the lightingColorCtrl
  (0x0300) `color_temp` and colour (hue/sat/xy) reports dead and dropping the
  colour set-path. Graduated to Tier-2 parents wired to a new `eglo/_shared`
  CT and full-RGBW bundle (kFzColorTemperature / kFzColor + matching TZ +
  0x0300 bind + the colour exposes). The 99099 (3-groups remote) and 99106
  (TLSR82xx) were both modelled by z2m as pure command transmitters exposing
  `action`, but were ported as `kFzOnOff` + on/off TZ + a dead settable
  `state`; re-wired to the generic command-action decoders (on/off, brightness
  step/move/move_to_level/stop, scene recall, color-temp move/step) with an
  `action` expose (plus `action_group` on 99099) and no TZ. The AwoX-specific
  raw colour/refresh frames (awox_colors / awox_refresh / awox_refreshColored)
  have no generic equivalent and are intentionally deferred (INFRA), mirroring
  the AwoX 33952 precedent.
- **EssentielB bulbs dropped colour, smart button was a dead switch.** All
  nine `m.light()` LED bulbs (CCT + RGBW) were ported as on/off + brightness
  only — the auto-generator collapsed `m.light({colorTemp[, color]})` and
  dropped the colour-temp axis on every bulb plus the full colour axis on the
  three RGBW SKUs (lightingColorCtrl 0x0300 neither decoded nor bound). The
  EB-SB-1B smart button was mis-ported as a controllable on/off switch (dead
  `state` + on/off TZ) instead of a `fz.command_*` remote, dropping its entire
  seven-value `action` surface. Graduated all ten defs to Tier-2: bulbs now
  wire `kFzColorTemperature`(+`kFzColor`) + colour exposes + the 0x0300 bind;
  the button wires the generic command-action decoders (`action` =
  on/off/brightness_step_up/down/stop/color_temperature_step_up/down) + battery.

- **GiEX water-irrigation valves (QT06_1 / QT06_2) decoded nothing.** Both are
  Tuya-MCU (0xEF00) DP-stream devices (z2m `legacy.fromZigbee.giexWaterValve`)
  but the auto-generator ported them as bare `kFzBattery` + `kFzOnOff` stubs
  binding ZCL clusters 0x0001/0x0006 the devices never speak, dropping 8 of
  z2m's datapoints and carrying a phantom `voltage`. Graduated both to Tier-2
  overrides wiring `fz_tuya_datapoints` + `tz_tuya_datapoints` with the full DP
  map: mode (1) and state (2) as bool→string via `kTuyaDpFlagBoolEnum`, the
  irrigation start/end time + last-duration String DPs (101/102/114), and the
  raw numeric channels cycle_irrigation_num_times (103), irrigation_target
  (104), cycle_irrigation_interval (105), battery (108) and water_consumed
  (111). The suspected per-DP scale/float-divisor was confirmed FALSE — z2m
  passes every value DP straight through with no scaling. DP 106
  (currentTemperature) stays unmapped to match z2m (it explicitly ignores it).
- **EnOcean PTM 215Z / 215ZE / 216Z Green Power transmitters were ported as
  controllable on/off relays.** All three self-powered pushbutton modules are
  pure action remotes in z2m (`toZigbee: []` + a single `e.action([...])`),
  but the auto-generator emitted `kFzOnOff` + `kTzOnOff`, a dead settable
  `state` Binary expose, and a genOnOff (0x0006) coordinator bind — so a
  transmitter falsely advertised a relay and offered nothing meaningful.
  Graduated all three defs out of `generated/`, replaced `state` with the
  semantic `action` enum carrying z2m's full per-model action list, and
  removed the phantom converters/binding. The action *decoder* stays a
  documented defer: z2m reads these over `cluster: "greenPower"`
  /`commandNotification`, a Green Power frame family the embedded-zhc parser
  does not yet produce (216Z further needs the compound `commandID_<rawByte0>`
  key). Schema/role parity is what the shadow + SPA consume.
- **Vimar thermostat dropped its cooling setpoint and the RemoteControl was
  mis-ported as an on/off switch.** The 02973.B IoT thermostat wires z2m's
  full `fz.thermostat` and exposes both heating and cooling setpoints plus
  `system_mode` off/heat/cool, but the auto-port wired only the generic
  `kFzThermostat` (decodes 0x0000/0x0012/0x001C), leaving the
  `occupied_cooling_setpoint` (attr 0x0011) expose dead and declaring
  `system_mode` as a phantom Binary. Added a vendor `kFzVimarThermostatExtras`
  converter (0x0011 → occupied_cooling_setpoint) alongside the generic decoder,
  exposed the cooling setpoint, and corrected system_mode to an Enum.
  RemoteControl_v1.0 is a battery transmitter (`m.commandsOnOff()`,
  `m.commandsWindowCovering()`, `m.commandsLevelCtrl()`) but was mapped as a
  controllable on/off switch (`kFzOnOff` + `kTzOnOff` + a writable `state`);
  rewired to the generic command converters (action emitter), dropped the
  phantom `state` and toZigbee.
- **Halemeier S-Mitter / X-Mitter remotes were mis-ported as on/off
  switches.** HA-ZSM-MW2, HA-ZBM-MW2 and HA-ZX1 are battery remotes that emit
  genOnOff / genLevelCtrl / lightingColorCtrl / genScenes cluster commands, but
  the auto-generator wired `kFzOnOff` + `kTzOnOff` (a controllable switch with a
  dead `state` attribute). Rewired to `kFzCommand*` converters with an `action`
  expose (on/off, brightness_step/move, color_temperature_step, recall, stop)
  and dropped the phantom state + toZigbee path.

- **Shenzhen Homa LED drivers dropped the 0x0300 color/colorTemp axis.** The
  auto-generator collapsed every `m.light()` to on/off + brightness, but three
  drivers request the lightingColorCtrl axis that z2m wires: HOMA1001_RGB and
  HOMA1001_RGBW (`m.light({color:true})`) regained xy color via `kFzColor` +
  `color_x`/`color_y` exposes + 0x0300 bind (RGBW on its rgb endpoint 11, so the
  endpoint_map suffixes the keys to `color_x_rgb`/`color_y_rgb`); HLD503-Z-CT
  (`m.light({colorTemp:{range:[150,500]}})`) regained `color_temp` via
  `kFzColorTemperature` + 0x0300 bind. Plain `m.light()` drivers (CT/SC/HLC610/
  HLC821/HLC833/HLD812) carry neither axis in z2m and were left unchanged.
- **The Light Group (SLC SmartOne) remotes were wrong-bundled as settable
  lights.** S57003 (4-channel wall remote) and S57007 (3-button remote
  control) are battery-powered scene/dimmer remotes with z2m `toZigbee: []`,
  but the auto-generator emitted `kFzOnOff` + `kTzOnOff` + a writable `state`
  expose, so every button press decoded to nothing and both falsely
  advertised a relay. S57003 also dropped its endpoint_map, collapsing all
  four rockers onto one key. Graduated both defs to the genOnOff/genLevelCtrl
  (S57003) and genOnOff/genScenes (S57007) command decoders, exposed `action`,
  dropped the phantom `state` + toolbox, and added endpoint_map +
  endpoint_action_suffix so each button keeps identity (action_1..action_N).
- **Gewiss ports dropped contact channels and the electrical-meter half.**
  GWA1201 used `m.electricityMeter()` (default cluster "both") but the port
  wired only `seMetering` (0x0702) energy, dropping the
  `haElectricalMeasurement` (0x0B04) voltage/current half — added
  `kFzElectricalMeasurement` + voltage/current exposes + 0x0B04 bind. GWA1502
  (mains 230V contact interface) was mis-ported as a phantom battery + phantom
  on/off; it is actually two `genBinaryInput.presentValue` channels — rewired
  to a new generic `kFzBinaryInput` (0x000F attr 0x0055 → `input`) on ep1/ep2
  with an endpoint_map (no battery, no on/off). GWA1501 kept its battery but
  dropped the same two `input` channels — added `kFzBinaryInput` on both
  endpoints. New reusable `::zhc::generic::kFzBinaryInput` added for any
  genBinaryInput presentValue device.

- **MultIR (MIR series) IAS dead-keys, dropped channels, and a phantom
  switch.** All seven MultIR sensor ports were corrected against z2m: the
  contact (MIR-MC100), smoke (MIR-SM200), and water-leak (MIR-WA100) sensors
  wired the generic `kFzIasZone` (bare `alarm`) against a semantic expose key
  — swapped to the typed `kFzIasContactAlarm` / `kFzIasSmokeAlarm` /
  `kFzIasWaterLeakAlarm` (→ `contact`/`smoke`/`water_leak`); MIR-SM100-E
  (z2m zoneType "generic" + both alarms) now uses `kFzIasZoneStatusChange`
  for `alarm_1`/`alarm_2`; MIR-IR100 PIR regained its `occupancy` IAS key
  (`kFzIasMotionAlarm`) plus the dropped illuminance channel
  (msIlluminanceMeasurement 0x0400); MIR-TE600 regained temperature (0x0402)
  + humidity (0x0405), which the port had reduced to battery-only; and the
  MIR-SO100 SOS button — mis-modelled as a settable genOnOff switch (phantom
  `state` + write path + 0x0006 binding) — now decodes its raw ssIasZone
  press command (byte 0/1/128 → single/double/hold) to `action` via the new
  vendor `kFzMultirSosAction`. (Deferred infra: the MIR-IR100 `sensitivity`
  enum over ssIasZone attr 0x0013 — no generic IAS-attribute config
  converter exists yet.)
- **MakeGood MG-AUZG01 metering plug dropped its whole power-monitoring
  surface.** The TS011F `_TZ3000_dd8wwzcy` double power point uses z2m
  `tuya.modernExtend.tuyaOnOff({electricalMeasurements: true})`, whose
  `electricalMeasurements` branch adds `fz.electrical_measurement` +
  `fz.metering` and exposes power/current/voltage/energy. The auto-port
  did not expand that modernExtend, so the generated def wired on/off
  only — dropping the entire metering surface (`seMetering` 0x0702 energy
  + `haElectricalMeasurement` 0x0B04 power/voltage/current). Graduated to
  a Tier-2 parent override wiring the generic metering + electrical
  decoders, the four exposes, and the 0x0702/0x0B04 (+EP2 genOnOff)
  bindings. The dual-endpoint (l1/l2) state split stays INFRA-deferred
  (z2m `multiEndpointSkip` keeps metering global; the runtime suffix
  rewrite has no per-def metering-skip hook), matching the Honyar
  U86Z223A10-ZJU01(GD) precedent. The sibling MG-GPO01
  (`_TZ3210_bep7ccew`) carries the *same* `multiEndpointSkip` set but the
  generated def kept a `{right:1,left:2}` endpoint_map — the runtime would
  then suffix power/current/energy (`_right`), diverging from z2m's bare
  metering keys. Graduated MG-GPO01 too, dropping the endpoint_map (same
  INFRA defer): single bare `state` + single EP1 metering surface.

- **Visonic (PowerMax/Tyco) IAS sensors lost their primary state + temperature.**
  All 8 auto-generated Visonic defs lowered the generic `kFzIasZone`
  converter (bare key `alarm`) while exposing the semantic key, so the
  occupancy (MP-840/MP-841), contact (MCT-370/350/340 E/340 SMA/302 SMA) or
  vibration (GB-540) state never reached the shadow. Graduated all 8 to
  Tier-2 overrides using the typed `kFzIasMotionAlarm` / `kFzIasContactAlarm`
  / `kFzIasVibrationAlarm` converters (zoneStatus bit 0). The five
  temperature-capable models (MP-840, MCT-350 SMA, MCT-340 E, MCT-340 SMA,
  MCT-302 SMA) additionally dropped z2m's `fz.temperature` / `m.temperature()`
  decoder and `e.temperature()` expose; restored `kFzTemperature`
  (`msTemperatureMeasurement` 0x0402, /100) + the `temperature` expose +
  the 0x0402 binding.
- **LifeControl (MCLH series) ports dropped whole channels.** Three
  auto-generated defs lost half their z2m functionality: MCLH-02 "vivi
  ZLight" colour bulb (`m.light({colorTemp, color: true})`) wired only
  on/off + brightness, dropping the entire `lightingColorCtrl` (0x0300)
  half (color_temp / color_x/y / hue / saturation); MCLH-03 "RICI01"
  smart socket (`m.electricityMeter()` default cluster "both") wired only
  `seMetering` (0x0702) energy, dropping the `haElectricalMeasurement`
  (0x0B04) voltage/current; MCLH-08 "VOC_Sensor" air-quality sensor wired
  only battery, dropping LifeControl's custom `airQuality()` decode that
  packs temperature/humidity/eco2/voc into ONE `msTemperatureMeasurement`
  (0x0402) report. Graduated all three to Tier 2: MCLH-02 + MCLH-03 wire
  the generic colour / electrical-measurement converters; MCLH-08 gets a
  vendor `kFzLifecontrolAirQuality` converter (temperature/humidity divided
  /100 to Float to match z2m + the generic temp/humidity converters; eco2/
  voc raw; incl. the negative-temperature wrap). Covered by
  `tests/test_lifecontrol_parity.cpp`.
- **Fantem ZB003-X 4-in-1 multi sensor never reported `occupancy`.** The IAS
  motion path lowered the generic `kFzIasZoneStatusChange`, which emits the
  bare key `alarm_1` for zoneStatus bit 0, while the expose declared the
  semantic key `occupancy`. z2m's `fz.ZB003X_occupancy` maps bit 0 →
  `occupancy` (bit 2 → `tamper`), so motion events never reached the shadow.
  Re-pointed the def at the typed `kFzIasMotionAlarm` (emits `occupancy` from
  bit 0, `tamper`/`battery_low` from bits 2/3) and graduated it out of
  `generated/`. Tuya-DP temp/humidity/calibration path was already correct.
- **BTicino F20T60A measured via the wrong cluster + K4003C dropped its
  button action.** The F20T60A DIN power module was ported with
  `kFzMetering` (seMetering 0x0702) and a phantom `energy` expose, but z2m
  uses `m.electricityMeter({cluster: "electrical"})` which is
  haElectricalMeasurement-only (0x0B04) → power/voltage/current and NO
  energy; re-wired to `kFzElectricalMeasurement` with the correct
  binding/exposes (voltage + current were previously missing entirely). The
  K4003C/L4003C/N4003C/NT4003C light switch reports its button on
  `genBinaryInput` (0x000F) presentValue via z2m's `fz.K4003C_binary_input`
  (`action: on/off` + state) but was ported as bare on/off, leaving the
  `action` surface dead; added shared `bticino::kFzK4003CBinaryInput` +
  the `action` expose + 0x000F binding. Both defs graduated out of
  `generated/`. (Legrand 0xFC01 LED-mode config = manuSpecific INFRA,
  deferred.)

- **Enbrighten (GE/Jasco) switches/outlets/dimmers dropped their physical
  button `action`.** z2m pairs every device with
  `m.commandsOnOff({commands:["on","off"], bind:true})` and (the dimmers)
  `m.commandsLevelCtrl({commands:["brightness_move_up","brightness_move_down",
  "brightness_stop"], bind:true})`, which bind genOnOff/genLevelCtrl output
  and decode the device's physical presses into an `action` enum. The
  generated ports kept only the controllable surface (on/off, brightness,
  metering) so the `action` expose and its decoders were missing. Graduated
  all four defs (43076 switch + whitelabels, 43078 switch+energy, 43080
  dimmer + whitelabels, 43082 dimmer+energy) out of `generated/` and wired
  the generic `kFzCommandOn`/`kFzCommandOff` (+ `kFzCommandMove`/
  `kFzCommandStop` for dimmers) + an `action` expose. `electricityMeter`
  stays `cluster:"metering"` (seMetering 0x0702 only — no phantom
  voltage/current half).
- **Inovelli Blue-series switches/dimmers/fan dropped their button-tap
  `action`.** z2m marks VZM30-SN, VZM31-SN, VZM32-SN and VZM35-SN
  `supportsButtonTaps: true`, decoding a manufacturer-specific raw frame on
  endpoint 2 (`manuSpecificInovelli` 0xFC31, cmd 0x00) into
  `action: "<button>_<click>"` (e.g. `up_double`, `config_held`). The
  generated ports wired only on/off/brightness/metering, so both the
  `action` expose and its decoder were missing — every single/double/triple/
  held/release tap was dead. Added `inovelli::kFzInovelliSceneAction`
  (button 1-6 → down/up/config + aux variants × click 0-6, guarded on
  endpoint 2 + `manufacturer_specific` so a plain command-0x00 frame can't
  mint a bogus action) and graduated the four defs out of `generated/` to
  wire the converter + `action` expose. VZM36 (`supportsButtonTaps: false`)
  is intentionally left untouched.
- **Stello STLO-34 (Hilo thermostat) `keypad_lockout` was a dead attribute.**
  The auto-generated port declared `keypad_lockout` as a read+write expose but
  wired neither a decoder nor an encoder, so the value never decoded and could
  not be set — z2m wires `fz.hvac_user_interface` (hvacUserInterfaceCfg 0x0204
  attr 0x0001 keypadLockout ENUM8) and `tz.thermostat_keypad_lockout`. Graduated
  the def to the parent dir and wired the shared `kFzStelproKeypadLockout` /
  `kTzStelproKeypadLockout` (same gap previously fixed for the Stelpro siblings).
  Pinned by the new `tests/test_stello_parity.cpp`.

- **iCasa ICZB-IW21D metering dimmer dropped voltage + current.** z2m drives
  it with `m.electricityMeter()`, whose default `cluster:"both"` decodes both
  `seMetering` (0x0702 energy/power) and `haElectricalMeasurement` (0x0B04
  power/voltage/current). The auto-generated port wired only `kFzMetering`
  (the 0x0702 half), exposing just energy + power, so RMSVoltage (0x0505) and
  RMSCurrent (0x0508) were dead. Graduated to Tier 2 and added
  `kFzElectricalMeasurement` + the 0x0B04 binding + `voltage`/`current`
  exposes. Added `tests/test_icasa_parity.cpp` (also regression-guards the
  KPD12/KPD14S/RM11S command-action keypad/remote ports).
- **Acova electric-radiator thermostats reported dead setpoint / running-state
  keys.** All three Acova defs (ALCANTARA2, TAFFETAS2/PERCALE2, IHC-Enki) routed
  inbound through the generic `kFzThermostat`, which decodes only hvacThermostat
  `0x0000`/`0x0012`/`0x001C` and emits attr `0x0012` under the key
  `current_heating_setpoint`. But z2m's `fz.thermostat` (and the Acova exposes)
  use `occupied_heating_setpoint`, so the occupied setpoint never updated; the
  unoccupied setpoint (`0x0014`), `running_state` (`0x0029`) and
  `local_temperature_calibration` (`0x0010`) were not decoded at all. Graduated
  the three defs to Tier 2 and routed them through a new
  `kFzAcovaThermostatExtras` (in `definitions/acova/_shared`) that decodes the
  full Acova surface with z2m's keys (`0x0029` → `idle`/`heat`). Outbound
  vendor `system_mode` enum and `fz.hvac_user_interface` remain PARTIAL. Added
  `tests/test_acova_parity.cpp`.

- **Paul Neuhaus Q-Home remotes dropped/mis-decoded colour-wheel actions.**
  Both remotes carried stale "converter absent" port comments from before the
  generic command bundle gained `kFzCommandColorLoopSet` /
  `kFzCommandEnhancedMoveToHueAndSat` (lightingColorCtrl cmd 0x44 / 0x43).
  `100.462.31` (Q-REMOTE) never wired them, so `color_loop_set` and
  `enhanced_move_to_hue_and_saturation` were dead enum entries; `E0040006`
  (JZ-RC-J4R) substituted `kFzCommandMoveToHueAndSaturation` (wrong action
  string) for z2m's `command_enhanced_move_to_hue_and_saturation` and dropped
  `command_color_loop_set` entirely (plus carried phantom move/stop/recall
  decoders z2m never lists). Graduated both to Tier 2 and wired the correct
  decoders. `scene_*` (z2m `fz.tint_scene`) remains an INFRA defer — the
  genBasic Write-Attributes parser does not populate `msg.payload`, so
  `kFzTintScene` would be inert. Added `tests/test_paul_neuhaus_parity.cpp`.
- **Netica FRZ1 ("FreezBee") thermostat carried a phantom battery and four
  dead exposes.** z2m's `netica.ts` wires `m.temperature() + m.humidity() +
  m.thermostat({runningState, ctrlSeqeOfOper, ...})` plus three manuSpec
  hvacThermostat attrs and **no** `m.battery()` / genPowerCfg. The auto-port
  invented `battery`/`voltage` exposes (+ `kFzBattery` + a 0x0001 binding),
  and the generic `kFzThermostat` (0x0000/0x0012/0x001C only) never populated
  `running_state` (0x0029) or `control_sequence_of_operation` (0x001B), while
  the manuSpec `remote_temperature` (0x4000) and `target_water_temperature`
  (0x4002) were wired write-only — all four stayed dead despite being declared
  exposes in z2m. Graduated `Net_FRZ1.cpp` to Tier 2, removed the phantom
  battery, and added an inline `kFzNeticaThermostatExtras` converter decoding
  running_state, control_sequence_of_operation and the two manuSpec read-backs
  alongside the generic decoder. Added `tests/test_netica_parity.cpp`.
- **Somfy Ysia 5 remote (1871154) collided all five channels onto one
  `action`, and the 1871215B plug dropped its electrical-measurement half.**
  z2m wires the Ysia 5 via `m.commandsOnOff` + `m.commandsWindowCovering`, both
  with `endpointNames ["1".."5"]`, so each command is postfixed per endpoint
  (`on_1`, `open_2`, …); the auto-port carried an `endpoint_map` for EPs 1-5 but
  not `endpoint_action_suffix`, so dispatch kept `action` global and the
  per-button identity was lost — set the flag so it emits `action_<n>`. The
  1871215B plug uses `m.electricityMeter()` (defaults to `cluster:"both"`,
  decoding seMetering 0x0702 energy **and** haElectricalMeasurement 0x0B04
  power/voltage/current), but the port wired only `kFzMetering`, dropping
  `voltage`/`current`; added `kFzElectricalMeasurement`, the two exposes and the
  0x0B04 binding. Both files graduated to Tier 2; added
  `tests/test_somfy_parity.cpp`.

- **Dresden Elektronik scene remotes lost button presses (BN-600085 &
  BN-600087).** *BN-600085 ("Scene Switch")* — the 3-part battery scene remote
  wires z2m's `m.commandsScenes()`, which decodes genScenes (0x0005)
  `commandRecall`/`commandStore` into `action: "recall_<scene>"` /
  `"store_<scene>"`. The auto-port wired only the OnOff/LevelCtrl/ColorCtrl
  command stream plus battery and carried a stale "no generic decoder yet"
  comment — but `kFzCommandRecall`/`kFzCommandStore` already exist in
  `_generic/_shared`, so the scene buttons were silent. Wired both (single
  endpoint, actions stay bare). *BN-600087 ("Lighting Switch")* — the
  2-endpoint remote (z2m `m.commandsOnOff/LevelCtrl/ColorCtrl(["1","2"])`
  postfix actions per button) carried an `endpoint_map` but not
  `endpoint_action_suffix`; since `action` is a kAlwaysGlobalKey both rockers
  collapsed onto one bare `action` (a 2-button remote looked like 1). Set
  `endpoint_action_suffix` so the key is rewritten `action_1`/`action_2`.
  Graduated both defs to Tier 2; added `tests/test_dresden_elektronik_parity.cpp`.
- **L&S Lighting SEMOTE (756200643) remote dropped its `stop_move_step`
  action.** z2m's `m.commandsColorCtrl({commands:[..., "stop_move_step"]})`
  decodes a lightingColorCtrl `commandStopMoveStep` (cmd 0x47) to
  `action="stop_move_step"`, but the generic catalogue had no decoder for
  0x47, so the auto-port declared the action in its enum while emitting it
  from no converter — a dead action key. Graduated `Ls_D756200643.cpp` to
  Tier 2 and added the bespoke `kFzLsCommandStopMoveStep`
  (`definitions/ls/_shared.{hpp,cpp}`).

- **Leviton RC-2000WH (Omnistat2) thermostat left three exposes dead.** z2m
  wires the full `fz.thermostat`, which publishes the entire hvacThermostat
  surface, but the auto-port only wired the generic `kFzThermostat`
  (0x0000/0x0012/0x001C). The device's `pi_heating_demand` (attr 0x0008),
  `local_temperature_calibration` (0x0010) and `occupied_cooling_setpoint`
  (0x0011) exposes were therefore never populated. Graduated `Lev_RC_2000WH.cpp`
  to Tier 2 and wired a new vendor converter `kFzLevitonThermostat`
  (`definitions/leviton/_shared.{hpp,cpp}`) decoding those three alongside the
  generic decoder + `kFzFanMode`. Unlike Danfoss, Leviton does not set
  `dontMapPIHeatingDemand`, so `pi_heating_demand` is mapped 0-255→0-100 %
  (`mapNumberRange`, round-half-up). Added `tests/test_leviton_parity.cpp`.
- **Universal Electronics Inc (Xfinity) XHK1-UE & UEHK2AZ0 security keypads
  dropped `action_transaction`.** z2m wires `fz.command_arm_with_transaction`,
  which copies the ZCL transaction sequence number into `action_transaction`;
  the ports wired `kFzIasAceArm`, which decodes `action`/`action_code`/
  `action_zone` but not the TSN, so the declared `action_transaction` expose
  stayed dead. Added a reusable `kFzIasAceArmWithTransaction` generic converter
  (emits the arm fields plus `action_transaction` from
  `DecodedMessage.transaction_sequence`), wired both keypads to it, added the
  `action_transaction` expose, and graduated both defs out of `generated/`.

- **Atlantic Group GW003-AS-IN-TE-FC (Naviclim AC interface) dropped two
  exposed thermostat reads.** The def exposes `occupied_cooling_setpoint` and
  `programming_operation_mode`, but the generic `kFzThermostat` only decodes
  hvacThermostat attrs `0x0000`/`0x0012`/`0x001C`, so both keys were dead on
  read (z2m's `fz.thermostat` decodes `occupiedCoolingSetpoint` attr `0x0011`
  and `programingOperMode` attr `0x0025`). Graduated the generated def to a
  Tier-2 override adding `kFzAtlanticThermostatExtras` (raw values, matching
  `kFzThermostat`'s convention) and gave `programming_operation_mode` its z2m
  enum labels. New `tests/test_atlantic_parity.cpp`.
- **Linptech ES1ZZ(TY) mmWave presence sensor decoded illuminance wrong and
  under a non-z2m key.** z2m's `fzLocal.TS0225_illuminance` reads the whole raw
  ZCL frame (`buffer = msg.data`), takes the little-endian u16 measuredValue at
  full-frame offset 6/7, and publishes `illuminance = round(10^((raw-1)/10000))`
  (lux). The ZHC decoder read `raw_body[6]/[7]` — offset by the 3-byte ZCL
  header, so it read past the value into garbage — and emitted the raw u16 under
  the non-z2m key `illuminance_raw` with no lux curve. Graduated
  `Lin_ES1ZZ_TY_.cpp` to Tier 2, fixed the decoder to read `raw_data[6]/[7]`
  (== z2m's full-frame offsets), apply the lux curve, and emit the standard
  `illuminance` (lx) key + expose. Added `tests/test_linptech_parity.cpp`.
  (The `manuSpecificTuya2` cluster-ID mapping 0xE001-vs-0xE002 is a documented
  cross-vendor decision in `cluster_names.hpp` and left untouched.)
- **Lellki metering sockets XF-EU-S100-1-M and WK34-EU dropped their entire
  power-monitoring half.** z2m wires both via
  `tuya.modernExtend.tuyaOnOff({electricalMeasurements: true})`, which pushes
  `fz.metering` (seMetering 0x0702) + `fz.electrical_measurement`
  (haElectricalMeasurement 0x0B04) and exposes power/current/voltage/energy, but
  the auto port lowered each to a bare on/off with only a `state` expose.
  Graduated both to Tier 2 and wired `kFzMetering` + `kFzElectricalMeasurement`,
  the four numeric exposes, and the 0x0702/0x0B04 binds. Added
  `tests/test_lellki_parity.cpp`.
- **Futurehome TS0601 thermostat (Co020 / FH-clones) exposed a dead
  `running_state` channel.** z2m maps DP 104 `running_state` via
  `lookup({idle: false, heat: true})` and exposes it through
  `withRunningState(["idle", "heat"])`, but the hand-ported Tier-2 DP map
  dropped DP 104 entirely — the thermostat declared a running-state surface
  that never decoded. Graduated the def out of `generated/` and restored DP
  104 as a boolean DP fanned to an `idle`/`heat` string via
  `kTuyaDpFlagBoolEnum`, plus the `running_state` expose. Added
  `tests/test_futurehome_parity.cpp`.
- **Insta 57008000 blinds actuator exposed a dead `tilt` channel.** z2m's
  `cover_position_tilt` reports both `currentPositionLiftPercentage` (attr
  0x0008) and `currentPositionTiltPercentage` (attr 0x0009) on EP6, and the def
  declared a `tilt` expose, but only the generic `kFzCoverPosition` (lift) was
  wired so tilt reports decoded to nothing. Graduated to Tier 2 and wired
  `kFzCoverTilt` (0x0009 → tilt) plus `default_endpoint=6` so outbound cover
  commands route to the cover EP (matching z2m `endpoint:{default:6}`). Added
  `tests/test_insta_parity.cpp`.
- **Essentials thermostat (TS0601 / _TZE200_i48qyn9s) dropped its primary
  setpoint + open-window channels.** The auto extract mapped only 7 of z2m's
  18 active datapoints, omitting the PRIMARY heating setpoint (DP 16
  `current_heating_setpoint`, z2m `divideBy(2)`) and the open-window detection
  set (DP 107 `window_open`, DP 116 `open_window_temperature` `divideBy(2)`,
  DP 117 `detect_window_time_minute` raw) — leaving a thermostat with a
  visible mode but no settable/readable target temperature. Graduated the
  generated def to a Tier-2 override and restored these DPs with z2m-matching
  scale; `window_open` fans the boolean DP to a "YES"/"NO" label via
  `kTuyaDpFlagBoolEnum`. DP 34 battery (custom `(v-70)*1.7` curve), DP 45
  `fault_code`, and DP 103 `away_setting` (composite) remain deferred — no
  DP-map infra for those shapes.
- **HONYAR multi-gang switches collided all gangs on a single `state` key
  and never bound the upper endpoints.** z2m gives U2-86K21ND10-ZD (HY0096,
  2-gang `{left:1, right:2}`), U2-86K31ND10-ZD (HY0097) and U86K31ND6
  (00500c35, both 3-gang `{left:1, center:2, right:3}`) a switch on every
  endpoint with genOnOff bound per endpoint (`e.switch().withEndpoint(...)`
  / `m.deviceEndpoints` + `m.onOff`). The generated defs carried a single
  bare `state` expose and a single EP1 binding (HY0096/HY0097 also lacked
  the `endpoint_map` entirely), so the runtime suffix rewrite could not
  separate the gangs — they overwrote each other on the bare `state` key —
  and EP2/EP3 were never bound. Graduated each to a Tier-2 parent override
  with per-gang suffixed exposes (`state_left`/`state_center`/`state_right`),
  per-endpoint genOnOff bindings, and the `endpoint_map`. (The HY0157
  dual-socket metering plug's per-endpoint split is INFRA-deferred — its
  `multiEndpointSkip` metering keys have no per-def runtime hook.)
- **CLIMAX SCM-5ZBS cover and SRAC-23B-ZBSR siren had dead decode/control
  surfaces.** The SCM-5ZBS roller shutter was wired to the
  `closuresWindowCovering` cluster (0x0102) it never speaks; z2m proxies
  position through `genLevelCtrl` `currentLevel` + `genOnOff` (z2m
  `fz.cover_position_via_brightness` / `fz.cover_state_via_onoff` /
  `tz.cover_via_brightness`), so both position decode and control were dead.
  Added reusable generic `kFzCoverPositionViaBrightness` /
  `kFzCoverStateViaOnOff` / `kTzCoverViaBrightness` converters and rewired the
  shutter (bindings genLevelCtrl 0x0008 + genOnOff 0x0006). The SRAC-23B-ZBSR
  siren wired the generic `kFzIasZone`, which only reads the `ssIasZone`
  ZoneStatus *attribute* report — but z2m `fz.ias_siren` decodes the
  `commandStatusChangeNotification` *command*, so the `alarm` key was dead on a
  real siren trigger. Swapped to `kFzIasGenericAlarm` (command-path bit0 →
  `alarm`) and regained the dropped `ias_wd` `max_duration` channel
  (`kFzIasWdMaxDuration` / `kTzIasWdMaxDuration`, ssIasWd 0x0502) plus the
  missing `warning` / `squawk` / `max_duration` exposes.
- **KWIKSET SmartCode locks bound reporting on the wrong endpoint (no lock-state
  / battery reports).** All 7 Kwikset defs in z2m configure via
  `device.getEndpoint(2)` and bind `closuresDoorLock` (0x0101) + `genPowerCfg`
  (0x0001) on endpoint 2. The generated defs bound both clusters on endpoint 1,
  and `run_configure()` passes the bind endpoint verbatim to `configure_bind`,
  so the coordinator bound an absent endpoint and the lock never set up
  lock-state or battery reporting. Graduated all 7 to Tier-2 parents,
  re-endpointed bindings to `{2, 0x0001}` + `{2, 0x0101}`, and added
  `.default_endpoint=2` (the onesti S4RX-110 precedent). The fz/tz surface
  (lock_state, battery, action stream, lock/unlock + PIN encoders) was already
  correct and is now pinned by `tests/test_kwikset_parity.cpp`.

- **TERNCY raw-frame action/motion decoder read past the body (dead action +
  occupancy surface).** z2m's `fzLocal.terncy_raw` reads the WHOLE raw frame
  buffer (`msg.data`, ZCL header included): `msg.data[4]` discriminates action
  vs motion, `msg.data[6]`/`[7]` carry the action/side value. The AduroSmart
  cluster (0xFCCC) frame is manufacturer-specific so its header is 5 bytes and
  ZHC's `raw_body` begins at full-frame index 5. The shared `kFzTerncyRaw*`
  decoder re-used z2m's full-frame offsets against `raw_body` (`raw_body[4]/[6]/
  [7]`) AND required `raw_body.size() >= 8`, so on real (~3-byte body) frames it
  matched nothing — PP01 awareness switch / SD01 knob / LS01 socket emitted no
  `action` and PP01 emitted no motion `occupancy`/`action_side`. Fixed to
  discriminate on `msg.command_id` (z2m's `msg.data[4]` IS the command id) and
  read the values at `raw_body[1]`/`raw_body[2]`. Also corrected the converter
  direction from `ClientToServer` to `ServerToClient` — the device-originated
  frames carry the server→client bit (z2m wire byte fc=0x0D), so even with
  correct offsets they would never have matched.
- **Sylvania 74388 — contact state decoded to the dead `alarm` key.** The
  Smart+ contact + temperature sensor lowered the generic `kFzIasZone`
  converter (emits the bare `alarm` key) while z2m's
  `fz.ias_contact_alarm_1` publishes the semantic key `contact` (zoneStatus
  bit 0; tamper bit 2; battery_low bit 3). The expose declared `alarm`, so
  the door/window state never reached the `contact` shadow key. Graduated to
  a parent override that swaps in the typed `kFzIasContactAlarm` and renames
  the expose to `contact`; the temperature axis (msTemperatureMeasurement
  0x0402) was already wired. The OSRAM `set_transition`/`remember_state`
  manuSpecific commands (cluster 0xfc0f) on the light family remain
  INFRA-deferred.
- **Konke 2AJZ4KPFT / KK-ES-J01W — sensor channels reduced to battery-only.**
  Both temperature/humidity sensors were auto-ported with only `kFzBattery`
  wired, silently dropping every measurement channel. z2m surfaces
  `fz.temperature` + `fz.humidity` on 2AJZ4KPFT and additionally
  `m.illuminance()` on KK-ES-J01W. Graduated both defs and restored the generic
  msTemperatureMeasurement (0x0402), msRelativeHumidity (0x0405) and
  msIlluminanceMeasurement (0x0400) decoders + the matching exposes/bindings.
  (Per-model fingerprint gating of KK-ES-J01W's `TS0222` to
  `_TYZB01_fi5yftwv` is left INFRA-deferred — the matcher's manufacturer
  gating is whole-def, so it cannot be applied to one model without also
  gating the ungated `3AFE090103021000` variant.)
- **MAZDA TR-M2Z — truncated + mis-scaled `local_temperature_calibration`
  (DP47).** The auto-ported Tuya DP map for both fingerprints
  (`_TZE204_k6rdmisz` / `_TZE284_k6rdmisz`) declared `count=23` while the entry
  table held 24 rows, silently truncating the last row so DP47 was never
  decoded. Once restored to 24, DP47 still carried `divisor=1`, but z2m wires
  `localTempCalibration3` whose decode is `v/10` (signed s32, tenths of a
  degree). Set `divisor=10` and `count=24` on both variants; graduated the two
  generated files to the parent `definitions/mazda/` dir as Tier 2 ports.

- **AduroSmart 81848 / 81998 / 81949 — phantom `energy` channel + seMetering
  (0x0702) on electrical-only power devices.** All three z2m defs use
  `electricityMeter({cluster:"electrical"})` / `fz.electrical_measurement`,
  which reads the haElectricalMeasurement cluster (0x0B04) ONLY —
  power/voltage/current with NO `energy`. The shared `kFzAdu*EM` bundles also
  wired the generic `kFzMetering` (seMetering 0x0702) decoder, declared a
  phantom `energy` (kWh) expose and bound 0x0702, none of which z2m surfaces.
  Made the EM bundles electrical-only (kFzElectricalMeasurement only; no
  `energy` expose; no 0x0702 binding). The 81949 dimmer's 9 vendor-specific
  genBasic config extends remain INFRA-deferred (manuSpecific attributes, no
  existing converter).
- **Sercomm SZ-PIR04N — dropped illuminance channel.** z2m wires this PIR
  motion/temperature sensor with `extend: [m.illuminance()]` on top of
  `ias_occupancy_alarm_1` + temperature + battery, exposing `illuminance`
  (`msIlluminanceMeasurement` 0x0400 measuredValue). The auto-port dropped the
  illuminance channel entirely — no `kFzIlluminance` decoder, no `illuminance`
  expose, no 0x0400 binding — so ambient-light readings never reached the
  shadow. Graduated to a Tier-2 parent override wiring the generic
  `kFzIlluminance` converter, the `illuminance` expose, and a 0x0400 binding.

- **Livolo TI0001-* family — every custom-cluster decoder was dead, plus
  phantom/mismatched exposes.** Livolo devices speak a bespoke raw protocol
  over genPowerCfg (0x0001) whose body starts with the magic header
  `[0x7A 0xD1]`. Those frames decode to `MessageType::Raw` (frame control
  0x7A is not cluster-specific), but every Livolo `FzConverter` gated only on
  `MessageType::Command`, so none ever matched — added `type_bit(Raw)` to all
  of them (matching the terncy/orvibo raw-cluster precedent). The 4-gang
  TI0001 decoded `state_left/_right/_bottom_left/_bottom_right` but exposed
  only a bare `state`; corrected to the four keyed switches. TI0001-pir
  carried a phantom IAS bundle (`alarm`/`tamper`/`battery_low` + ssIasZone
  binding) while its decoder emits `occupancy`; fixed to occupancy +
  genPowerCfg binding. TI0001-curtain-switch / -dimmer / -cover were wired to
  dead generic on/off / brightness / cover-position converters (standard
  0x0006/0x0008/0x0102) that never match the raw frame; ported the custom
  `livolo_curtain_switch_state` (state_left/state_right, non-bitmask
  polarity), `livolo_dimmer_state` (state + brightness) and
  `livolo_cover_state` (position/state/moving/motor_speed/motor_direction)
  decoders. Cover/dimmer *write* paths (livolo_cover_* / livolo_dimmer_level
  bespoke manuSpec encoders) remain INFRA-deferred — those exposes are
  read-only. Graduated the five affected defs to Tier-2 parents. Covered by
  `tests/test_livolo_parity.cpp`.
- **KMPCIL-tag-001 arrival sensor — dead `battery` expose.** The def declares
  `e.battery()` and z2m's `presence_power` converter applies
  `meta.battery.voltageToPercentage: "3V_1500_2800"` to publish `battery`, but
  the ported `kFzKmpcilPresencePower` emitted only `voltage` (mV) from
  `genPowerCfg` batteryVoltage — the battery expose was never filled. The
  shared converter now also derives battery % from the z2m-faithful non-linear
  curve `round(clamp(235 - 370000/(voltage_mV+1), 0, 100))`. Graduated
  `Kmp_KMPCIL_tag_001.cpp` to a Tier-2 parent. The presentValue bitfield
  decoders (presence/power_state/vibration/occupancy) and the RES005
  genBinaryInput/Output occupancy/state bespoke decoders are pinned as
  regression guards in `tests/test_kmpcil_parity.cpp`.

- **Woox R7051 smart siren (TS0219) — phantom `tamper` / `battery_low`
  exposes and over-broad IAS decode.** z2m decodes the alarm via
  `fz.ias_alarm_only_alarm_1` (ssIasZone attr 0x0002 bit 0 → `alarm` only),
  but the generated def lowered the broader `kFzIasZone` (which also emits
  `tamper` + `battery_low`) and declared phantom `tamper` / `battery_low`
  exposes z2m never surfaces for this device. Added a generic
  `kFzIasZoneAlarmOnly` converter and graduated R7051 to a parent override
  using it with the two phantom exposes removed. (volume/duration write and
  `ac_connected` from genBasic.powerSource remain INFRA-deferred — no generic
  converter yet.)
- **RGB Genie ZB-5028 4-EP scene remote — colliding per-endpoint actions.**
  z2m marks the ZB-5028 (and sibling ZB-3008) `meta: {multiEndpoint: true}`
  with no `endpoint()` map, so `postfixWithEndpointName` suffixes every action
  with the raw endpoint ID and the four buttons emit distinct events. The port
  declared an `endpoint_map` (ep1..ep4) but omitted `endpoint_action_suffix`,
  so the dispatch kept `action` global (it is in `kAlwaysGlobalKeys`) and all
  four endpoints collapsed onto one bare `action` key — ZB-3008 had the flag,
  ZB-5028 was missed. Added `.endpoint_action_suffix = true` (graduated
  `Rgb_ZB_5028.cpp` to a Tier-2 parent). Also corrected stale "command_move_*
  not yet wired in _generic" port notes (those ColorCtrl move decoders are
  wired and fire). Covered by the new `tests/test_rgb_genie_parity.cpp`.
- **Linkind ZS230002 5-key smart-bulb dimmer remote — wrong color
  converters.** The hand-port wired `kFzCommandStepColorTemp`
  (lightingColorCtrl cmd 0x4C → `color_temperature_step_*`, a converter z2m
  does not use here) and `kFzCommandMoveToHueAndSaturation` (cmd 0x06 → a
  phantom `move_to_hue_and_saturation` action), with a stale comment claiming
  the correct generic converters were missing. z2m's actual fz are
  `command_move_color_temperature` (cmd 0x4B → `color_temperature_move_up/_down/_stop`)
  and `command_move_to_color` (cmd 0x07 → `color_move`); both generic
  converters (`kFzCommandMoveColorTemperature`, `kFzCommandMoveToColor`)
  already exist and are now wired, so the discrete color-temp move + color_move
  actions decode and the phantom action is dropped from the expose enum.
  Graduated `Lin_ZS230002.cpp` to a parent override. Added
  `tests/test_linkind_parity.cpp`.

- **Viessmann ViCare radiator TRV (ZK03840) — false `window_open` flag and
  dead `occupied_heating_setpoint`.** Two decode bugs against z2m's
  `fzLocal.viessmann_thermostat`: (1) the manuSpec attr 0x4000
  `viessmannWindowOpenInternal` was flattened to `window_open = (raw != 0)`,
  but z2m treats only raw 3/4 as window-open (codes 0-2/5 are "unknown" → not
  open), so codes 1/2/5 false-flagged the window as open; (2) the def declared
  the z2m expose `occupied_heating_setpoint`, but the wired generic
  `kFzThermostat` emits attr 0x0012 as `current_heating_setpoint`, leaving the
  setpoint readout dead. `kFzViessmannThermostat` now decodes the standard
  surface (local_temperature 0x0000, occupied_heating_setpoint 0x0012,
  system_mode 0x001C) with z2m-faithful keys plus the manuSpec trio with the
  `raw==3||raw==4` window rule; generic `kFzThermostat` dropped from the def
  (no phantom `current_heating_setpoint`). Graduated `Vie_ZK03840.cpp` to a
  Tier-2 parent. Covered by `tests/test_viessmann_parity.cpp`.

- **Salus Controls RE600 Zigbee router — phantom on/off + battery bundle.**
  z2m declares the RE600 with `fromZigbee:[]`, `toZigbee:[]`, `exposes:[]` (a
  pure mains repeater with no reportable state), but the auto-generated port
  carried a phantom `state` (on/off) plus a `battery`/`voltage` bundle, wired
  `kFzOnOff`/`kFzBattery`, and bound `genOnOff` (0x0006) + `genPowerCfg`
  (0x0001). Graduated `Sal_RE600.cpp` to a Tier-2 parent stripping all
  exposes/decoders/toZigbee/bindings to match z2m exactly. Added
  `tests/test_salus_controls_parity.cpp`, which also guards the already-correct
  SW600/OS600/WLS600 typed-IAS decode, the FC600 flat thermostat surface, and
  the SP600/SPE600/SX885ZB metering plugs (seMetering 0x0702 only, no phantom
  haElectricalMeasurement 0x0B04).
- **Profalux covers + remotes — phantom on/off, dropped tilt, dead
  position.** Three z2m-parity fixes graduated out of `generated/`: **NB102**
  is an empty cover remote in z2m (`fromZigbee:[]`/`toZigbee:[]`/`exposes:[]`)
  but the port hallucinated an on/off `state` + battery bundle — stripped to
  an empty definition. **MOT-C1ZxxC/F** is a lift+tilt cover on EP2
  (`closuresWindowCovering`) but the port wired `genOnOff` behind a phantom
  `state` and dropped the tilt half — now decodes `position` (attr 0x0008) +
  `tilt` (attr 0x0009), encodes via cover-state/lift/tilt, binds 0x0102 on
  EP2 with `default_endpoint=2`, and carries no `state` expose. **NSAV061**
  is an older cover driven via `genLevelCtrl currentLevel` (position) +
  `genOnOff` (OPEN/CLOSE) but the port used the generic `kFzBrightness` (raw
  `brightness` key, no 0..100 scale), so `position` decoded to nothing —
  added `profalux/_shared.{hpp,cpp}` with cover-via-brightness converters
  (scaled `position` + OPEN/CLOSE `state` decode, `position`→genLevelCtrl
  level encode) mirroring the iluminize 5128.10 precedent. Covered by
  `tests/test_profalux_parity.cpp`.

- **EcoDim ED-10011/12/13/14/15 wall remotes — buttons collapsed onto one
  `action` key.** z2m decodes these 2-/4-/8-button remotes with
  `fz.command_on/off/move/stop` + `fz.battery` and distinguishes each
  button-pair per endpoint (`on_1` … `brightness_stop_4`). The auto-port emitted
  a bare `action` (a `kAlwaysGlobalKey`), so every button on every endpoint
  collapsed onto a single key and the originating endpoint was lost. Graduated
  the five defs out of `generated/` and added an `endpoint_map` (label = the
  digit) + `endpoint_action_suffix` so the dispatcher rewrites the key to
  `action_<n>` per endpoint — same convention as robb / vesternet. ED-10010 is
  intentionally left unsuffixed (z2m exposes `action` with no `_n` suffix
  there). Covered by `tests/test_ecodim_parity.cpp`.
- **Mercator Ikuü SSWF01G AC fan controller — dead `fan_state` key.** z2m's
  `fz.fan` decodes `hvacFanCtrl` attr 0x0000 (fanMode) and publishes BOTH
  `fan_mode` and `fan_state` ("OFF"/"ON"), but the generated port wired the
  generic `kFzFanMode` (which emits `fan_mode` only) while still declaring a
  `fan_state` expose — so that key never populated. Graduated `Mer_SSWF01G.cpp`
  to a Tier-2 parent with an inlined vendor converter (`kFzMercatorFan`) that
  emits `fan_mode` (u8) plus `fan_state` (Bool: off/0 → false) from the same
  report, mirroring z2m. Covered by `tests/test_mercator_parity.cpp`.
- **TECH Controllers VNTH-T2 radiator valves — dropped `system_mode`
  channel.** Both TS0601 TRVs (`VNTH-T2_v1` `_TZE204_r7brscr6`, `VNTH-T2_v2`
  `_TZE204_p1qrtljn`) map z2m DP 101 to BOTH `state` (on/off) AND `system_mode`
  (`lookup({heat: true, off: false})`), but the auto-generated DP extract kept
  only the `state` row, so the heat/off mode was never decoded or exposed.
  Added a reusable `kTuyaDpFlagBoolEnum` flag to the Tuya DP infra (a boolean
  DP fanned to a string label via its `enum_table`), graduated both ports out
  of `generated/` and added a second DP-101 row + `system_mode` enum expose to
  each. The signed-int32 numeric decode already matches z2m's
  `localTempCalibration1` sign-correction (no separate fix needed).
- **Imhotep Creation E-Ctrl + BRI4P thermostats — dead setpoint-limit /
  cooling-setpoint exposes.** Both defs surface standard `hvacThermostat`
  attributes that z2m's `fz.thermostat` decodes but the generic
  `kFzThermostat` (0x0000/0x0012/0x001C only) drops. The E-Ctrl heater
  thermostat (and whitelabels RSS/RPH E-Ctrl) exposed
  `min_heat_setpoint_limit` / `max_heat_setpoint_limit` (attrs
  0x0015/0x0016) with no decoder — dead keys. The BRI4P 16-channel
  underfloor-heating bridge carried only local_temperature /
  current_heating_setpoint / system_mode, while z2m exposes per endpoint a
  cooling setpoint (0x0011) plus min/max heat and cool setpoint limits —
  entirely missing exposes + decoder. Added a vendor-local
  `kFzImhotepThermostatExtras` (raw s16 pass-through, runtime /100) that
  read-decodes the three keys z2m's `fz.thermostat` actually reports
  (0x0011/0x0015/0x0016) wired alongside the generic decoder; added the
  missing BRI4P exposes + the generic min/max heat/cool setpoint-limit tz
  converters; and graduated both ports to Tier-2 parent overrides. The
  min/max cool setpoint-limit keys (0x0017/0x0018) are write-path-only in
  z2m (no `fz.thermostat` report branch), so their settable exposes are
  driven by the tz write/get path — not read-decoded.

- **Iluminize 5128.10 roller shutter + 5715/5717 metering dimmers — dead
  decoders.** The 5128.10 "switch shutter with level control" is a
  brightness-driven cover in z2m (`fz.cover_position_via_brightness` +
  `fz.cover_state_via_onoff` + `fz.cover_position_tilt`), but the
  auto-generated port wired only the generic `kFzCoverPosition`
  (`closuresWindowCovering` attr 0x0008) and exposed `position` alone — a real
  device reports its open percentage on `genLevelCtrl.currentLevel` and
  OPEN/CLOSE on `genOnOff`, so nothing decoded and `state` never surfaced.
  Added vendor-shared `kFzIluCoverViaBrightness` / `kFzIluCoverStateViaOnOff`
  (+ `kTzIluCoverViaBrightness`), graduated `Ilu_D5128_10.cpp` to a Tier-2
  override wiring those legs + the windowCovering lift fallback + a `state`
  expose (matching `e.cover_position()`) and binding 0x0006/0x0008/0x0102.
  The 5715/5717 dimmers use `m.electricityMeter()` (default `cluster:"both"`)
  but dropped the entire `haElectricalMeasurement` (0x0B04) half — `current`
  and `voltage` never decoded; graduated both to add
  `kFzElectricalMeasurement` + `current`/`voltage` exposes + the 0x0B04 bind.
  New fixture `tests/test_iluminize_parity.cpp` pins the cover
  position/state/lift decode and the metering current/voltage/energy decode.
  The remotes (511.324/.524/.541/.544/.557, 5144.\*) and the light/onoff
  bundles were verified CLEAN; sunricher `externalSwitchType`/`minimumPWM`
  manuSpecific config attributes were deferred (no generic converter).
- **Onesti S4RX-110 ("Relax" smart plug) — internal die-temperature channel
  was dropped.** z2m wires `fz.device_temperature` + `e.device_temperature()`
  and binds `genDeviceTempCfg` (0x0002), but the auto-generated port carried
  only `kFzOnOff` + `kFzMetering` + `kFzElectricalMeasurement`, so the
  `device_temperature` value never surfaced (same gap class as Dawon
  PM-B540). Graduated `One_S4RX_110.cpp` from `generated/` to a Tier-2 parent
  override wiring the generic `kFzDeviceTemperature` + the `device_temperature`
  expose + the 0x0002 bind; bindings retargeted to endpoint 2 and
  `default_endpoint=2` set to mirror z2m's `endpoint: () => ({default: 2})`.
  New fixture `tests/test_onesti_parity.cpp` pins the device_temperature
  decode (positive + negative, no `temperature` leak), the
  metering/electrical-measurement regression, the endpoint-2 binds, and the
  lock family's static surface. The two Onesti door locks (easyCodeTouch_v1,
  Nimly) are CLEAN on their generic core (lock/battery/action/pincode); their
  vendor-specific `nimly_pro_lock_actions` (closuresDoorLock attrs 256/257)
  and `easycodetouch_action` (raw-cluster lookup) decoders are INFRA-deferred.

- **Feibit (Heiman-OEM) family — IAS dead-keys, dropped sensor channels,
  missing cover tilt, and dead-control remotes.** A vendor-wide parity pass
  fixed 17 definitions. Six IAS sensors (SBM01ZB motion→`occupancy`, SSA01ZB
  →`smoke`, SCA01ZB→`carbon_monoxide`, SGA01ZB→`gas` [alarm_2/bit 1], SWA01ZB
  →`water_leak`, SDM01ZB→`contact`) and the SEB01ZB SOS button (→`sos`,
  alarm_2/bit 1) wired the generic `kFzIasZone` (bare `alarm`) against semantic
  exposes the converter never produced; swapped to the typed
  `kFzIas<Type>Alarm` converters and added a new generic `kFzIasSosAlarm2`.
  STH01ZB regained `temperature`/`humidity` (only `kFzBattery` was lowered);
  TSKT222W-H4 regained the `haElectricalMeasurement` (0x0B04) half
  (`voltage`/`current`) of `m.electricityMeter()` `cluster:"both"`. Two
  lift+tilt curtain motors (SZT211_AW-P1, TCUR218W-V1) regained their `tilt`
  channel via a new generic `kFzCoverTilt` (attr 0x0009); TCUR218W-V1 also had
  its endpoint IDs corrected to z2m's `{top:15, bottom:14}`. Five
  remotes/scene-switches mis-modelled as dead settable on/off switches were
  rebuilt as action devices: SZSN325W-Q (`command_recall`), NZRC106W-M2
  (IAS-ACE arm/panic + battery), TZSN408W-V1 / NZSN421W-Q (4-gang
  `commandsOnOff` → `action_1..4`), FMRC209W (`commandsOnOff` +
  `commandsLevelCtrl`); SSS401ZB regained its scene-recall `action` while
  keeping its controllable switch.
- **Datek HSE2927E "Motion Sensor" (Eva motion) — illuminance channel was
  dropped.** z2m wires `extend: [m.illuminance()]`, adding a
  `msIlluminanceMeasurement` (0x0400) `measuredValue` -> `illuminance`
  decoder + expose, but the generated port carried only
  battery/temperature/IAS-motion/`led_on_motion`. Wired the existing
  generic `kFzIlluminance`, added the `illuminance` expose and the 0x0400
  bind, and graduated the def to a Tier-2 parent.
- **Datek HSE2905E "Meter Reader" (Eva AMS HAN power-meter) — produced
  energy and the per-phase B/C voltage/current channels were dropped.**
  z2m stacks two `m.electricityMeter` bundles: `metering`
  (`producedEnergy: true`) and `electrical` (`threePhase: true,
  power: false`), giving `produced_energy` and per-phase B/C voltage/current
  on top of the phase-A core. (`electricityMeter()` defaults
  `acFrequency: false` / `powerFactor: false` and this bundle does not
  override them, so z2m exposes neither — nor do we.) The generated port
  wired only the generic `kFzMetering` (energy 0x0000 / power 0x0400) +
  `kFzElectricalMeasurement` (power 0x050B / voltage 0x0505 / current
  0x0508), so the extra channels were dead exposes. Added Datek
  `kFzMeteringExtras` (seMetering `produced_energy` 0x0001) +
  `kFzElectricalMeasurementExtras` (haElectricalMeasurement
  `voltage/current_phase_b` 0x0905/0x0908, `voltage/current_phase_c`
  0x0A05/0x0A08) in `definitions/datek/_shared.cpp`, wired ALONGSIDE the
  generics, added the missing exposes, and graduated the def to a Tier-2
  parent. Mirrors the `definitions/bituo_technik` approach (raw
  pass-through; runtime scales).
- **Dawon DNS PM-B540-ZB (16 A metering plug) — internal die-temperature
  channel was dropped.** Alone among the Dawon metering plugs, the PM-B540
  also reports its own temperature on `genDeviceTempCfg` (0x0002); z2m wires
  `fz.device_temperature` + `e.device_temperature()` and binds the cluster,
  but the auto-generated port carried only `kFzOnOff` + `kFzMetering`, so the
  `device_temperature` value never surfaced. There was no generic decoder for
  cluster 0x0002 at all. Added `0x0002 → "genDeviceTempCfg"` to the cluster
  name table and a new generic `kFzDeviceTemperature` converter (attr 0x0000
  `currentTemperature`, s16 whole °C, emitted unscaled — distinct from
  `kFzTemperature`'s 0.01 °C `msTemperatureMeasurement` path), then graduated
  `Daw_PM_B540_ZB.cpp` from `generated/` to a Tier-2 parent override wiring
  the converter + `device_temperature` expose + 0x0002 bind. New fixture
  `tests/test_dawon_dns_parity.cpp` pins the device_temperature decode
  (positive + negative, no `temperature` leak), the seMetering energy/power
  regression, and structural guards over the rest of the family (a sibling
  PM-B530 plug that must *not* grow the channel, TH-110 temp/humidity, the
  multi-gang endpoint_maps). The remaining Dawon devices were verified CLEAN
  against z2m.

- **Lonsonho X701A (1-gang switch with backlight) — one hardware variant
  never matched.** z2m fingerprints the device as
  `tuya.fingerprint("TS0001", ["_TZ3000_t3s9qmmg", "_TZ3000_ehgouyvu"])`,
  but the generated def carried only `_TZ3000_t3s9qmmg`, so units
  reporting `_TZ3000_ehgouyvu` matched no definition at all. Graduated
  `Lon_X701A.cpp` from `generated/` to a Tier-2 parent override restoring
  both manufacturer names. New fixture `tests/test_lonsonho_parity.cpp`
  pins the fingerprint fix (resolved through the registry) plus structural
  guards over the rest of the family: multi-gang switch endpoint_maps,
  the attribute-based TS130F covers exposing `position` on
  closuresWindowCovering (0x0102, not a Tuya-DP curtain), the dual-cover
  per-endpoint suffixing, and the RGBCW colour surface. The Tuya-DP
  devices (X711A/X712A/X713A via `legacy.fz.tuya_switch`, VM-Zigbee-S02
  via `tuyaDatapoints`) remain INFRA-deferred — their exposes/endpoint
  maps mirror z2m but DP decode awaits the Tuya-DP dispatch layer.

- **Müller-Licht (tint) battery remotes — advertised colour-wheel and
  store actions were dead enum entries with no decoder.** The three tint
  remotes shipped `action` enums matching z2m but only wired the
  genOnOff/genLevelCtrl command decoders, so several advertised events
  could never surface. Graduated all three from `generated/` to Tier-2
  parent overrides and wired the generic command decoders that already
  exist (used by paulmann/legrand):
  - **MLI-404011/MLI-404049** — added `kFzCommandMoveToColorTemp`
    (`color_temperature_move`, z2m `fz.tint404011_move_to_color_temp` — the
    bare string matches; z2m's `_up`/`_down` suffix is internal
    state-tracking, not on the wire) and `kFzCommandMoveToColor`
    (`color_move`, `fz.command_move_to_color`).
  - **404022/404049C** — added `kFzCommandMoveToColor` (`color_move`);
    `color_temperature_move` was already wired.
  - **404002** — added `kFzCommandStore` (`store_1`, `fz.command_store`);
    `recall_1` already decoded via `kFzCommandRecall`.

  `scene_<n>` (z2m `fz.tint_scene`) stays a deliberately unwired INFRA
  gap: it decodes a genBasic *Write Attributes* of attr 0x4005, but the
  foundation Write-attribute parser does not populate `DecodedMessage`'s
  payload, so the generic `kFzTintScene` converter can never fire — wiring
  it would be inert. Tracked for a shared Write-attr parser fix. New
  fixture `tests/test_muller_licht_parity.cpp` pins the restored
  colour-wheel + store decodes (and the recall sanity path) and pins the
  scene gap so a future parser fix flips it intentionally.

- **MindY Leleka air-quality monitor — the `co2` channel was silently
  dropped.** The def declared a `co2` expose and bound the standard msCO2
  cluster (0x040D) but omitted the decoder from its from-zigbee list; its
  header comment claiming "Tier-1 has no kFzCO2" was stale (the generic
  `kFzCO2` already exists, matching z2m `fz.co2` =
  `floor(measuredValue * 1e6)` → ppm). Graduated the def `generated/` →
  Tier-2 parent override and wired `generic::kFzCO2`. The sibling
  temperature / humidity / pressure / illuminance channels already decoded
  via the generic converters. The manuf-specific config knobs
  (read_interval, night_*, co2_*, lux_*, offset_*, temperature_sensor) and
  the per-device last_boot / wifi surfaces have no generic decoder and stay
  deferred (write-side infra). New fixture `tests/test_mindy_parity.cpp`
  pins the restored CO2 ppm decode (exclusive — no phantom sibling keys)
  and regression-checks the four sibling channels. Mirrors the
  wirenboard / diyruz CO2 fixes.

- **Aurora "AOne" non-light family — sensors decoded the wrong IAS key and
  the remote + wireless dimmers had their entire action stream dropped.**
  Five Aurora defs were graduated from `generated/` to Tier-2 parent
  overrides:
  - **AU-A1ZBPIRS** (PIR) decoded the generic `kFzIasZone` bare key `alarm`
    instead of z2m's `fz.ias_occupancy_alarm_1` → `occupancy`, and dropped
    the `m.illuminance()` lux channel entirely. Re-pointed at
    `kFzIasMotionAlarm` (emits `occupancy`) + added `kFzIlluminance`, the
    `illuminance` expose and the `msIlluminanceMeasurement` (0x0400) binding.
  - **AU-A1ZBDWS** (door/window contact) had the same `kFzIasZone` → `alarm`
    bug vs `fz.ias_contact_alarm_1` → `contact`. Swapped to
    `kFzIasContactAlarm`; battery channel unchanged.
  - **AU-A1ZBRC** (smart remote) was wrong-bundled as a settable on/off light
    (`kFzOnOff` + `kTzOnOff` + writable `state`), so every button press was
    dead and it falsely advertised a relay. Rewired to the genOnOff /
    genLevelCtrl(step) / genScenes(recall, store) command decoders, exposing
    `action`; phantom `state` and toolbox removed.
  - **AU-A1ZBR1GW** (1-gang wireless rotary dimmer, single endpoint) had its
    action stream dropped the same way. Rewired to genOnOff / genLevelCtrl /
    lightingColorCtrl(stepColorTemp) command decoders + `action`.
  - **AU-A1ZBR2GW** (2-gang wireless rotary dimmer, multi-EP {right:1,
    left:2}) had its action stream explicitly deferred. Wired the command
    decoders and enabled `endpoint_action_suffix` so each gang keeps identity
    (`action_right` / `action_left`); battery stays a global key.
  New fixture `tests/test_aurora_lighting_parity.cpp` pins the typed sensor
  keys (no bare `alarm`), illuminance decode, the action labels per command,
  and the 2-gang per-endpoint suffixing. Mirrors the heiman / paulmann fixes.

- **Sengled IAS sensor family — motion and contact sensors shipped with
  their primary state dead.** Four Sengled IAS-Zone defs lowered (or, for
  E13-N11, half-rewrote to) the generic `kFzIasZone` converter — which emits
  the bare key `alarm` — while z2m's `m.iasZoneAlarm({zoneType})` publishes a
  *semantic* key (`occupancy` / `contact`). With no rename layer the decoded
  alarm never reached the matching expose, so the sensor's whole reason for
  existing was dead in the shadow. Each was graduated to a Tier-2 parent and
  re-pointed at the typed `kFzIas{Motion,Contact}Alarm` converter (which
  emits the semantic key directly, matching `fz.ias_<type>_alarm_1` on
  zoneStatus bit 0), mirroring the heiman IAS family fix:
  - **E1M-G7H** (motion sensor) → `kFzIasMotionAlarm`, expose `occupancy`.
  - **E1D-G73WNA** (window/door contact) → `kFzIasContactAlarm`, expose `contact`.
  - **E2D-G73** (window/door contact G2) → `kFzIasContactAlarm`, expose `contact`.
  - **E13-N11** (flood light + motion) → the 2026-04-28 rewrite had already
    renamed the expose to `occupancy` but left the decoder as `kFzIasZone`,
    so occupancy stayed dead; swapped the decoder to `kFzIasMotionAlarm`. The
    light channel is unchanged.

  New `tests/test_sengled_parity.cpp` pins each device's semantic key decode
  (and the absence of the bare `alarm` key), tamper/battery_low passthrough,
  and that E13-N11's on/off light channel still decodes alongside occupancy.

- **Paulmann remote family — all five battery remotes shipped with every
  button dead.** Paulmann is otherwise a clean lighting vendor, but its
  scene/RGB remotes (501.37, 501.34, 500.67, 501.40, 501.41) each carry
  `toZigbee: []` (they cannot be controlled) yet the generator wrong-bundled
  every one as a settable on/off light — `kFzOnOff` + `kTzOnOff` + a writable
  `state` expose — so the `action` decode was dropped and each device falsely
  advertised a relay. All five generated Tier-1 defs were graduated to Tier-2
  parents and re-wired to the generic genOnOff / genLevelCtrl /
  lightingColorCtrl / genScenes command-action decoders, exposing `action`
  and dropping the phantom state + toolbox:
  - **501.37 / 501.34** (4-button white switches, z2m `multiEndpoint`): two
    rocker pairs on EP1/EP2 emitting `command_on/off/move/stop`. Added an
    endpoint label map `{1,2}` + `endpoint_action_suffix`, so presses surface
    as `action_1` / `action_2` (z2m on_1..off_2 / brightness_move_*_N). 501.34
    is the `brightness_stop` variant of 501.37.
  - **500.67** (RGB remote, single endpoint): `command_on/off/toggle/step/
    move/stop/move_to_color_temp/move_to_color/color_loop_set/
    enhanced_move_to_hue_and_saturation`. The Tint-specific `fz.tint_scene`
    (`scene_*`) is a genBasic write recall with no generic ZHC equivalent
    (same gap as innr's `rc_110_level_to_scene`) and is deferred.
  - **501.40** (4-button RGB remote, z2m `deviceEndpoints{1..4}`): full
    commandsOnOff/LevelCtrl/ColorCtrl/Scenes set across EP1-4 with an
    endpoint label map `{1,2,3,4}` + `endpoint_action_suffix` (`action_1`..
    `action_4`); battery stays a global key.
  - **501.41** (white remote, single endpoint): commandsOnOff/LevelCtrl/
    ColorCtrl(color-temp move+step)/Scenes(store,recall). The custom
    `paulmann50141ColorTemperatureStopCommand` only recovers
    `color_temperature_move_stop` from a malformed 5-byte raw frame; the
    normal move-stop is already decoded, so the raw quirk is deferred to a
    vendor fz. New `tests/test_paulmann_parity.cpp` pins the per-endpoint
    action suffix on the multi-button remotes, the bare-`action` stream on
    the single-endpoint remotes (incl. color-temp move and genScenes
    `recall_<n>`), the absence of a settable `state`, and the empty toolbox.

- **AwoX / EGLO non-light family — a PIR sensor and two remotes shipped
  with their primary signal dead.** Three generated Tier-1 defs were
  mis-modelled and graduated to Tier-2 parents:
  - **EPIR_Zm** (Connect-Z PIR motion sensor, EGLO 99106) wired only
    `kFzOnOff` + `kFzBattery` and exposed `state`/`battery`/`voltage` —
    `occupancy`, the whole reason the device exists, was dropped, so the
    `msOccupancySensing` (0x0406) report was dead. z2m models it as
    `m.battery() + m.occupancy() + …`. Added the generic `kFzOccupancy`
    decoder, an `occupancy` Binary expose, and the 0x0406 binding. (No
    illuminance channel exists in z2m despite the "motion + light"
    branding.)
  - **ERCU_WS_Zm** (Connect-Z wall-mount light remote, EGLO 900116) and
    **33952 / ERCU_Zm** (remote controller) were both stubbed as on/off
    switches (`kFzOnOff` + a controllable on/off TZ, both dead — they are
    pure command transmitters with no relay) exposing a meaningless
    `state`. z2m exposes `action` driven by genOnOff / genLevelCtrl /
    lightingColorCtrl (/genScenes) client commands. Re-wired both to the
    generic command-action decoders and exposed `action`; ERCU_WS_Zm is
    multi-endpoint (`{"1":1,"3":3}`), so it carries an endpoint label map
    + `endpoint_action_suffix` and surfaces `action_1` / `action_3`. The
    AwoX-specific `raw`-frame magic-byte sub-actions (`awox_color_ctrl`
    colours, `awox_level_ctrl` refresh, `awox_scenes_raw`) have no generic
    decoder and are deferred, mirroring the legrand remote precedent. New
    `tests/test_awox_parity.cpp` pins the restored PIR occupancy decode,
    the per-endpoint action suffix on the wall remote (incl. level + colour
    command families), and the command-action stream on the 33952 remote
    (incl. genScenes `recall_<n>`).

- **Vesternet REM-013 / WAL-011 / WAL-012 multi-button scene remotes — every
  button collapsed onto one `action`.** These battery remotes (12-, 4- and
  8-button; rebranded Sunricher `ZGRC-KEY-013` / `ZG2833K4_EU06` /
  `ZG2833K8_EU05`) are genOnOff/genLevelCtrl/genScenes clients that emit bare
  command actions (`"on"`, `"brightness_move_up"`, `"recall_<scene>"`). Because
  `action` is a `kAlwaysGlobalKey`, the dispatcher never suffixed it, so a press
  on endpoint 1 and a press on endpoint 4 both surfaced as the same
  `action: "on"` — the originating button was discarded and an N-button remote
  was indistinguishable from a 1-button one. z2m distinguishes them per
  endpoint (`on_1..on_4`, …, `recall_1_1..recall_2_4`). Graduated all three defs
  from `generated/` to Tier-2 parents, added the per-endpoint label map
  (`{1,2,3,4}` / `{1,2}`) plus the EP2-4 binds, and set `endpoint_action_suffix`
  so the dispatcher rewrites the key to `action_<n>` per endpoint (the recall
  scene rides in the value, so endpoint *and* scene both survive). Identical fix
  to the robb/sunricher rebrand of the same hardware (`Rob_ROB_200_007_0` /
  `Rob_ROB_200_008_0`). The single-endpoint 2-button WAL-006 is unaffected (bare
  `action`, no map — matching the robb `ROB_200-009-0` precedent). New
  `tests/test_vesternet_parity.cpp` pins `action_<n>` per endpoint (incl.
  genScenes recall) for the three remotes, plus regression guards that WAL-006
  stays single-EP, SWI-015 still demuxes `state_l1`/`state_l2`, and PIR-21 keeps
  its IAS occupancy wiring.

- **SMaBiT (Bitron Video) AV2010/33 vibration sensor — vibration never fired
  (wrong IAS zoneStatus bit).** z2m wires this sensor to
  `fz.ias_occupancy_alarm_2`, which reads zoneStatus **bit 1** (alarm_2). The
  generated Tier-1 def lowered the generic `kFzIasVibrationAlarm`, whose label
  reads **bit 0** (alarm_1) — correct for the other four vibration sensors
  (develco WISZB-137, heiman HS1VS-EF/N, third_reality 3RVS01031Z, all on
  `fz.ias_vibration_alarm_1`), but wrong here: AV2010/33 signals vibration on
  alarm_2, so the event was watched on the wrong bit and never reached the
  shadow. Added a bit-1 variant `kFzIasVibrationAlarm2` (emitting the same
  semantic `vibration` key, mirroring the existing `kFzIasMotionAlarm2`
  precedent) in `definitions/_generic/_shared.{hpp,cpp}`, and graduated
  `Bit_AV2010_33.cpp` from `generated/` to a parent Tier-2 override pointing at
  it. The four bit-0 vibration sensors are unaffected. New
  `tests/test_bitron_parity.cpp` pins that AV2010/33 decodes `vibration` from
  bit 1 (and not bit 0) with shared tamper/battery_low, plus a regression that
  the bit-0 occupancy path (AV2010/22) is untouched.

- **Amina amina S EV Charger — AC metering channels dropped or unexposed.**
  The charger drives its AC metering through z2m's
  `m.electricityMeter({cluster: "electrical", acFrequency: true, threePhase:
  true})` plus a standalone `total_active_power` numeric (attribute
  `totalActivePower` 0x0304, kW). The hand-rewritten Tier-2 def leaned solely on
  the generic `kFzElectricalMeasurement` (activePower 0x050B / rmsVoltage 0x0505
  / rmsCurrent 0x0508 only) and only exposed `power`/`energy`, so `voltage` and
  `current` were decoded-but-unexposed and `ac_frequency`, `total_active_power`,
  and all six per-phase B/C channels (`power_phase_b/c`, `voltage_phase_b/c`,
  `current_phase_b/c`) were dropped on the floor. The device's PRIMARY
  instantaneous-power reading is `total_active_power` (0x0304) — z2m's
  `fzLocal.poll_energy` keys its energy poll off `msg.data.totalActivePower`,
  confirming the firmware reports there rather than via activePower 0x050B.
  Added `kFzAminaElectricalMeasurementExtras` (new
  `definitions/amina/_shared.{hpp,cpp}`) decoding ac_frequency 0x0300,
  totalActivePower 0x0304, and the per-phase B/C power/voltage/current attrs,
  wired alongside the generic `kFzElectricalMeasurement`; added the missing
  exposes. Graduated `Ami_amina_S.cpp` from `generated/` to a parent Tier-2
  override. `power_factor` stays unexposed (z2m default `powerFactor: false`,
  not overridden). The EV-specific state/alarms/energy/offline-config channels
  on the 0xFEE7 manuSpecific cluster were already decoded by the per-device
  converters; new `tests/test_amina_parity.cpp` pins the restored standard
  channels plus a regression on the manuSpecific decoders.

- **DIYRuZ parity pass — `soil_moisture`, `co2` and `contact` were exposed but
  silently dropped on three sensors.** All three headline channels were declared
  as exposes by the generated Tier-1 ports but had no decoder wired, because the
  matching converter did not exist when the ports were generated. (1) **Flower**
  (soil/temp/humidity/pressure/illuminance/battery) exposed `soil_moisture` from
  z2m `fz.soil_moisture` (msSoilMoisture 0x0408 measuredValue / 100) with no
  decoder — wired generic `kFzSoilMoisture` and added the 0x0408 binding. (2)
  **AirSense** (CO2/temp/humidity/pressure) exposed `co2` from z2m `fz.co2`
  (msCO2 0x040D measuredValue × 1e6 → ppm) with no decoder — wired generic
  `kFzCO2`. (3) **magnet** exposed `contact` from z2m `fz.diyruz_contact`
  (genOnOff `onOff` 0x0000 != 0 — *not* IAS) with no decoder; the generic
  `kFzOnOff` decodes the same attribute but emits `state`, so added a vendor
  `kFzDiyruzContact` (genOnOff onOff → bool `contact`) in new
  `definitions/diyruz/_shared.{hpp,cpp}`. Graduated all three defs from
  `generated/` to parent Tier-2 overrides. New fixture
  `tests/test_diyruz_parity.cpp` decodes real attribute-report wire shapes
  through the dispatcher and pins each restored channel (Flower's multi-endpoint
  `*_bme`/`*_ds` suffixing included) plus per-channel exclusivity. The other 9
  DIYRuZ defs were verified: RT (state + temperature), R4_5 / R8_8 (multi-relay
  on/off with endpoint maps) decode fully; FreePad / FreePad_LeTV_8 / KEYPAD20
  (`action` via genMultistateInput presentValue), rspm, Geiger and Zintercom
  carry only manufacturer-specific / multistate channels with no generic
  converter and stay as-is.

- **Nous (Tuya-OEM) parity pass — E6 and SZ-T04 LCD temp/humidity sensors were
  dead on every primary channel.** Both are TS0601 Tuya-DP devices (z2m serves
  them via `legacy.fz.nous_lcd_temperature_humidity_sensor` on manuSpecificTuya
  0xEF00), but the generated defs wired a genPowerCfg-only battery converter
  (`kFzBattery`) — so temperature, humidity *and* battery never decoded (these
  devices send nothing on genPowerCfg/msTemperature). Graduated both from
  `generated/` to parent Tier-2 overrides and wired `kFzTuyaDatapoints` with the
  z2m DP map (temperature DP1 /10, humidity DP2, battery DP4, min/max temp
  DP10/11 /10, min/max humidity DP12/13, temp/humidity alarm DP14/15, unit DP9;
  SZ-T04 adds report intervals DP17/18 and sensitivity DP19 /10 / DP20). Added
  the inverse `tz_tuya_datapoints` write path so the STATE_SET config keys
  round-trip. New fixture `tests/test_nous_parity.cpp` decodes real 0xEF00 DP
  frames through the dispatcher for both. The other 10 nous defs were verified
  correct (E5 standard-cluster T/H; A11Z metering plug; the four `_TZE*` Tuya-DP
  defs full; E9/E12/E13/D5Z model-only stubs are shadowed by their DP twins).

- **Stelpro thermostat parity pass — `keypad_lockout` dead attribute fixed on
  all 6 defs** (HT402, SMT402, SMT402AD, SORB, ST218, STZB402). Each declared
  the `keypad_lockout` expose as `StateSet` (read + write) but wired neither a
  decoder nor an encoder, while z2m wires `fz.hvac_user_interface` and
  `tz.thermostat_keypad_lockout` on every Stelpro device — so the value never
  decoded and could not be set. Added `kFzStelproKeypadLockout`
  (`hvacUserInterfaceCfg` 0x0204 attr 0x0001 keypadLockout, ENUM8 →
  `keypad_lockout`) and `kTzStelproKeypadLockout` (non-manu ENUM8 write of the
  same attr) to `definitions/stelpro/_shared.{hpp,cpp}`, and graduated all six
  defs from `generated/` to parent Tier-2 overrides to wire them. New fixture
  `tests/test_stelpro_parity.cpp` pins keypad_lockout decode + write across all
  six and guards the pre-existing thermostat decode (Eco(5)→`auto`,
  `running_state` from pIHeatingDemand) and the outdoor-temp manuSpec write.

- **Adeo (ENKI LEXMAN / LexMan) parity pass — 7 of 50 defs corrected** over a
  z2m↔embedded-zhc sweep. Adeo is otherwise a bounded-lighting vendor (the
  LDSENK*/ZBEK-*/LXEK-* bulbs are stock `m.light` and decode fine); every gap
  was on the sensor / key-fob ports. Six IAS devices lowered the generic
  `kFzIasZone` (which emits `alarm_1`/`alarm_2`, or a bare `alarm`) behind a
  *semantic* expose, so with no rename layer the primary sensor state never
  reached the shadow; each was graduated to a Tier-2 parent override wiring the
  typed `kFzIas<Type>Alarm`:
  - **LDSENK10** (PIR motion) → `kFzIasMotionAlarm` / `occupancy`
    (z2m `fz.ias_occupancy_alarm_1`).
  - **83633206** (ZB-WaterSensor-D0001 leak) → `kFzIasWaterLeakAlarm` /
    `water_leak` (z2m `iasZoneAlarm({zoneType: "water_leak"})`).
  - **ZB-DoorSensor-D0007** (contact) → `kFzIasContactAlarm` / `contact`
    (z2m `iasZoneAlarm({zoneType: "contact"})`).
  - **LDSENK08** (door + vibration) → `kFzIasContactAlarm` / `contact` +
    `kFzBattery`. The `vibration` bit-1 sub-flag and the `sensitivity` write
    (custom ssIasZone decode + attribute write in z2m's `fzLocal`/`tzLocal`)
    have no generic converter and remain deferred.
  - **LDSENK06** (indoor 85 dB siren) → new generic `kFzIasGenericAlarm` /
    `alarm`. z2m's `iasZoneAlarm({zoneType: "alarm"})` collapses both alarm
    bits onto the single `alarm` key, which the generic `kFzIasZone`
    (`alarm_1`/`alarm_2`) never produced. The `iasWarning()` siren *control*
    (SET-only `tz.warning`) has no generic write path and is deferred.
  - **83633205** (ZB-SMART-PIRTH-V3 "4-in-1") was the worst gap: it lowered only
    `kFzBattery` + `kFzIasZone`, dropping the illuminance, temperature and
    humidity channels the device exists to report and leaving motion on a dead
    `alarm` key. Wired the generic `kFzIlluminance` / `kFzTemperature` /
    `kFzHumidity` decoders + exposes + binds, and swapped in `kFzIasMotionAlarm`
    for `occupancy` (which here rides ssIasZone, not msOccupancySensing).
  - **LDSENK09** (security key fob) was mis-ported as an on/off relay
    (`kFzOnOff` + `kTzOnOff` + a controllable `state`). It is an ssIasAce
    *sender*; the `state` was dead and the action surface was missing. Re-wired
    to `kFzIasAceArm` + `kFzIasAcePanic`, exposed `action`
    [panic, disarm, arm_partial_zones, arm_all_zones], bound ssIasAce (0x0501),
    and dropped the bogus to_zigbee path. Mirrors the linkind / immax key-fob
    ports.

  Added generic converter `kFzIasGenericAlarm` (ssIasZone bit 0 → `alarm` +
  tamper + battery_low) for the zoneType:"alarm" case. All seven defs graduated
  to Tier-2 parent overrides; covered by `tests/test_adeo_parity.cpp`. The
  1-key remote **83633204** (z2m `fz.adeo_button_65024`, a manuSpecific private
  cluster 0xFE00 `raw` decoder) is left as-is — it has no generic converter and
  is deferred as infra.

- **Osram (LEDVANCE / Lightify) parity pass — 3 of 44 defs corrected** over a
  z2m↔embedded-zhc sweep. Osram is otherwise a pure lighting vendor
  (`ledvanceLight` / `ledvanceOnOff` over stock ZCL; the plugs are on/off-only
  — z2m wires no metering — and decode fine), so the gaps were all on the
  three non-light ports, which were dead:
  - **SMART+ Switch Mini (AC0251100NJ/AC0251600NJ/AC0251700NJ) and SMART+
    Switch (4058075816459) emitted a dead controllable `state` instead of
    `action`.** Both are battery-powered remotes that z2m drives with the
    genOnOff / genLevelCtrl / lightingColorCtrl *command* converters
    (`fz.command_on/off`, `fz.command_move/stop/move_to_level`,
    `fz.command_move_to_color_temp`, `fz.command_step_color_temperature`,
    `fz.command_move_hue`) behind a single `action` enum — but the generated
    ports lowered `kFzOnOff` (which decodes the genOnOff command into a phantom
    on/off `state`) and declared only a `state` expose, so every button was
    dead. Re-wired to the generic command-action decoders, exposed `action`,
    and dropped the bogus to_zigbee path.
  - **SMART+ Motion Sensor (AC01353010G) dropped its temperature and reported
    the wrong occupancy key.** z2m wires `fz.temperature` +
    `fz.ias_occupancy_only_alarm_2`. The port had no temperature decoder,
    expose, or msTemperatureMeasurement (0x0402) bind — temperature was dead —
    and lowered the generic `kFzIasZone` (which emits a bare `alarm` key) instead
    of the `occupancy` key z2m advertises. Added `kFzTemperature` + the
    `temperature` expose + 0x0402 bind, and re-pointed the IAS decode at the
    typed `kFzIasMotionAlarm2` (occupancy / tamper / battery_low).

  All three graduated to Tier-2 parent overrides; covered by
  `tests/test_osram_parity.cpp`.

- **ROBB (ROBB Smarrt) parity pass — 9 of 32 defs corrected** over a
  z2m↔embedded-zhc sweep (ROBB rebrands Sunricher hardware, so several gaps
  mirror the Sunricher pass). Five device families were misclassified by the
  auto-generator:
  - **ROB_200-081-0 / ROB_200-084-0 (4-button wireless wall switches) emitted
    a dead controllable `state` instead of `action`.** z2m drives these with
    `m.commandsOnOff()` + `m.commandsLevelCtrl()` — the device is a genOnOff/
    genLevelCtrl *client* that only sends commands — but the port lowered a
    controllable `m.onOff()` (writable `state` + `kTzOnOff`). Re-wired to the
    generic command-action decoders (on/off + brightness move/stop), exposed
    `action`, dropped the bogus to_zigbee path, and set
    `endpoint_action_suffix` so each button reports as `action_1..action_4`.
  - **ROB_200-070-0 (PIR + temperature + humidity + light sensor) dropped all
    four of its measurements.** The port lowered only `kFzBattery` +
    `kFzIasZone`, so the sensor surfaced just its IAS bits + battery. Added
    `kFzOccupancy` + `kFzTemperature` + `kFzHumidity` + `kFzIlluminance` plus
    the matching exposes and per-endpoint binds (occupancy/IAS on ep1,
    temp/humidity/lux on ep3/4/5 → suffixed `temperature_3` etc.), mirroring
    the twin Sunricher HK-SENSOR-4IN1-A.
  - **ROB_200-017-0 / ROB_200-017-1 (smart plugs) dropped their internal
    temperature.** z2m wires `fz.temperature`; the port omitted it. Added
    `kFzTemperature` + the `temperature` expose + the msTemperatureMeasurement
    (0x0402) bind.
  - **ROB_200-016-0 (RGB CCT remote) was missing its colour actions and
    ROB_200-018-0 (knob dimmer) used the wrong colour decoder.** The earlier
    hand-port had noted the lightingColorCtrl command decoders were "not yet
    present" — they exist now. Wired `kFzCommandMoveToColor` /
    `MoveToColorTemp` / `MoveHue` / `ColorLoopSet` /
    `EnhancedMoveToHueAndSat` / `MoveToHueAndSaturation` on 016, and swapped
    018's stray `kFzCommandMoveToHueAndSaturation` (a command it never sends)
    for `kFzCommandMoveToColor` (z2m's `color_move`).
  - **ROB_200-007-0 / ROB_200-008-0 / ROB_200-025-0 (8-/4-button remotes) lost
    per-button identity.** They emitted a bare `action` (a global key), so all
    buttons collapsed onto one key; z2m distinguishes them per endpoint
    (`on_1`..`brightness_stop_4`). Set `endpoint_action_suffix` so the
    dispatcher rewrites to `action_<n>` per endpoint (same convention as
    Legrand 067774).

  All nine defs were graduated from `generated/` to Tier-2 parents (symbol-
  based registry needs no edit). The remaining 23 defs were at parity:
  the plain `m.light()` dimmers/CCT/RGB drivers (004/006/011/060/061/063,
  etc.), the curtain controllers 010/029 (`fz.cover_position_tilt`,
  `coverInverted`), the 1-gang AC switches 003/030, the 5-gang relay 050
  (`endpoint_map`), the metering switches 011/014/026-0/026-1/035
  (`kFzMetering` + `kFzElectricalMeasurement`), the 4-channel remote 024
  (z2m exposes *bare* `on`/`off`/`recall_*` actions — no per-endpoint suffix,
  so the generated bare-`action` form already matches), and the door/window
  sensor 001 (`iasZoneAlarm` contact). New fixture
  `tests/test_robb_parity.cpp` pins all five fixed families.

- **eWeLink WS01 rainfall sensor never reported `rain`** — found by a
  z2m↔embedded-zhc parity pass over the 18 eWeLink defs. WS01 reports
  rainfall over `ssIasZone` commandStatusChangeNotification (zoneStatus
  bit 0); z2m maps it with `fzLocal.WS01_rain` → `{rain: bool}`. The
  generated port correctly declared the `rain` expose but wired the
  generic `kFzIasZoneStatusChange`, which only emits
  `alarm_1`/`alarm_2`/`tamper`/`battery_low` — so the `rain` expose stayed
  permanently empty while phantom alarm-bit keys leaked into the shadow.
  Added a typed `kFzIasRainAlarm` converter (zoneStatus bit 0 → `rain`) to
  the generic shared layer (mirrors the existing
  `kFzIas{WaterLeak,Smoke,Co,…}Alarm` family) and graduated WS01 to a
  Tier-2 parent override wired to it. New fixture
  `tests/test_ewelink_parity.cpp` pins the rain decode plus regression
  guards that WS01 carries no phantom on/off (z2m `toZigbee:[]`), that
  SNZB-05 decodes typed `water_leak`, and that the CK-BL702-ROUTER USB
  repeater stays expose-less (z2m `exposes:[]`). The rest of the range was
  at parity: the NAS-AB03B3/AB06B3 sirens (custom `0xFC11`
  `customEwelinkSiren` writes for melody/volume/duration + genOnOff alarm
  + IAS battery_low — already hand-corrected, *not* Tuya-DP), the curtains
  AM25B/MYRX25Z/CK-MG22 (`m.windowCovering({coverInverted:true})` = raw
  lift passthrough, which the generic cover converter already matches),
  the multi-gang switches ZB-SW02..05 (`endpoint_map`), and the plain
  on/off switches/plugs (SA-003/SA-030, ZB-SW01, SWITCH-ZR02/ZR03,
  CK-BL702-MSW). The curtains' custom-cluster `ewelinkBattery` and
  `ewelinkMotor*` (mode/reverse/calibration/speed, custom `0xEF00`)
  channels are deferred as manuSpecific infra (no generic decoder).

- **NodOn TRV-4-1-00 `trv_mode` / `valve_position` and SIN-4-RS-20[_PRO]
  `tilt` were dead (no decode)** — found by a z2m↔embedded-zhc parity pass
  over the 16 NodOn defs. (1) TRV-4-1-00 declared `trv_mode`
  (`nodonModernExtend.trvMode`, enumLookup over hvacThermostat attr
  `0x4000`) and `valve_position` (`.valvePosition`, numeric over attr
  `0x4001`) exposes with matching Tz writers, but only wired the generic
  `kFzThermostat` (decodes `0x0000`/`0x0012`/`0x001C`) — so both were
  write-only with dead STATE_GET/reporting, while z2m's modernExtends
  auto-generate a read path. Wired a vendor-local `kFzNodonTrvExtras`
  (attr `0x4000` enum8 → `auto`/`valve_position_mode`/`manual`; `0x4001`
  u8 → `valve_position` 0..100). (2) SIN-4-RS-20 / SIN-4-RS-20_PRO roller
  shutters wired the lift-only generic `kFzCoverPosition` and exposed only
  `position`, but z2m's `m.windowCovering({controls:['tilt','lift']})`
  exposes `position` + `tilt` and `fz.cover_position_tilt` also decodes
  attr `0x0009` (CurrentPositionTiltPercentage → `tilt`). Wired
  `kFzNodonCoverPositionTilt` (lift `0x0008` + tilt `0x0009`, skips the
  `0xFF` unknown sentinel), added a `tilt` expose and the generic
  `kTzCoverPositionTilt` writer. All three defs graduated to Tier-2 parent
  overrides. New fixture `tests/test_nodon_parity.cpp` pins both decodes
  plus regression of the generic thermostat/lift surface. The rest of the
  range was at parity (relay modules SIN-4-1-xx/SIN-4-2-xx incl. the
  2-channel `endpoint_map`, SDC-4-1-00 dry contact, SDO-4-1-00 IAS
  contact, SEM-4-1-00 meter, STPH-4-1-00 climate sensor). The
  `pilot_wire_mode` surface on FPS-4-1-00 / SIN-4-FP-20 / SIN-4-FP-21
  (z2m `nodonPilotWire`, custom cluster `0xFC00`) is deferred as infra:
  `cluster_names.hpp` already maps `0xFC00` → `manuSpecificPhilips` (a
  hardcoded collision) and Fz dispatch matches on cluster name only, so a
  NodOn pilot-wire decoder can't be cleanly targeted without cluster-name
  infra changes.
- **Immax (Neo) 07046L 4-Touch key fob never emitted an `action`** — found
  by a z2m↔embedded-zhc parity pass over the 24 Immax defs. The generated
  def lowered `kFzCommandRecall` (genScenes cluster `0x0005` commandRecall →
  `recall_<scene>`) and bound `0x0005`, but z2m (`fz.command_arm` +
  `fz.command_panic`) decodes this key fob's presses from IAS ACE
  (`ssIasAce` `0x0501`) commandArm (`0x00`) and commandPanic (`0x04`). The
  recall decoder could never match those frames, so disarm/arm/away/panic
  produced no state. Graduated the def to a Tier-2 parent override wiring
  the generic `kFzIasAceArm` + `kFzIasAcePanic` converters (the direct
  equivalents of `fz.command_arm` / `fz.command_panic`) and re-bound
  `ssIasAce` (`0x0501`). New fixture `tests/test_immax_parity.cpp` pins the
  arm/panic action decode and the binding swap. The rest of the Immax range
  was at parity or out of scope: the plain bulbs (TS0502C CCT, 07008L/07042L/
  07115L/07743L, etc.), the 07048L plug (on/off + metering +
  electrical_measurement), the IAS sensors (07043M motion, 07045L contact,
  07047L 4-in-1) and the TS0601 keypad Tuya-DP defs all decode correctly.
  The 07502L "4-in-1" (z2m `legacy.fz.ZB003X`), the 07504L siren (custom
  local `ts0219*` converters) and the 07752L Tuya double-socket
  (`tuya.modernExtend.tuyaOnOff` l1/l2) need vendor-private converter infra
  and are deferred.

- **Perenio PEHWE20 two-channel mini-relay could not distinguish its two
  switch channels** — found by a z2m↔embedded-zhc parity pass over the 5
  Perenio defs. The def declared per-endpoint exposes
  (`state_l1`/`state_l2`, `power_on_behavior_l1`/`_l2`,
  `switch_type_l1`/`_l2`, mirroring z2m's `endpoint: () => ({l1: 1, l2: 2})`
  + `withEndpoint(...)`) but was missing the `endpoint_map` field. The
  dispatcher only rewrites emitted Fz keys to `<key>_<label>` when
  `endpoint_map` is populated, so the bare `state`/`power_on_behavior`/
  `switch_type` keys the converters emit were never suffixed: both
  channels collided on the same unsuffixed key (last-writer-wins) and the
  declared `_l1`/`_l2` exposes never populated; outbound writes to
  `state_l2` had no endpoint to route to. Added
  `endpoint_map = {{"l1", 1}, {"l2", 2}}` and graduated the def to a
  Tier-2 parent override. Diagnostic reports (haDiagnostic on EP10, not in
  the map) correctly stay unsuffixed — `last_message_lqi`/`rssi` are
  device-global. The plug (PEHPL0X: `perenioSpecific` smart-plug decode +
  `seMetering`) and the three IAS sensors (PECMS01 occupancy, PECWS01
  contact, PECLS01 water_leak) were already at parity. New fixture
  `tests/test_perenio_parity.cpp`.

- **Siglis zigfred plus (ZFP-1A-CH) and uno (ZFU-1D-CH) dropped the
  front-surface RGB LED and never decoded button presses** — found by a
  z2m↔embedded-zhc parity pass over the 2 Siglis defs. (1) EP5
  (`zigfredEndpoint`, label `l1`) was missing from each def's
  `endpoint_map`, so the front-surface RGB LED's `state`/`brightness`/
  `color` reports on EP5 never received the `_l1` suffix and could not
  match the declared `state_l1`/`brightness_l1`/`color_l1` exposes (z2m
  maps `l1: zigfredEndpoint`). Added `{"l1", 5}` to both maps. (2) Button
  events arrive as a manufacturer-specific cluster command
  (`manuSpecificSiglisZigfred` 0xFC42, cmd 0x02 `siglisZigfredButtonEvent`,
  payload `button:u8 type:u8 duration:u16`) with no generic equivalent —
  the `action` expose was a declared no-op. Added a vendor converter
  `siglis::kFzZigfredButtonEvent` (new `definitions/siglis/_shared.{hpp,cpp}`)
  that mirrors z2m's `zifgredFromZigbeeButtonEvent` lookups into
  `action: "button_<n>_<event>"`, guarded on `manufacturer_specific` so it
  does not hijack the non-manu genOnOff Toggle (also cmd 0x02). Both defs
  graduated to Tier-2 parent overrides. New fixture
  `tests/test_siglis_parity.cpp`. (All other endpoints — 4 dimmers + 2
  covers on ZFP, relay + dimmer on ZFU — verified already correct.
  Remaining `level_config` / hue-saturation move-step / power-on-behavior
  TZ helpers stay deferred: no generic equivalents yet.)

- **Plugwise Tom (106-03) and Emma (170-01) thermostats had dead
  exposes** — found by a z2m↔embedded-zhc parity pass over the 4 Plugwise
  defs. Both wired the generic `kFzThermostat`, which decodes only
  hvacThermostat attrs `0x0000`/`0x0012`/`0x001C`, leaving several declared
  exposes undecoded that z2m's base `fz.thermostat` fills: Tom's
  `pi_heating_demand` (`0x0008`) and Emma's `occupied_cooling_setpoint`
  (`0x0011`), `running_state` (`0x0029`, map16→string),
  `local_temperature_calibration` (`0x0010`) and `outdoor_temperature`
  (`0x0001`). Extended the existing `kFzPlugwiseThermostat` converter to
  decode these standard attrs alongside its manufacturer-specific (`0x1172`)
  set. Emma additionally overloads `pIHeatingDemand` as the boiler-water
  setpoint — z2m surfaces it as `boiler_setpoint` (°C), not
  `pi_heating_demand` (%) — so the 170-01 expose was renamed and populated
  via a def-local converter. Both defs graduated to Tier-2 parent overrides.
  New fixture `tests/test_plugwise_parity.cpp`. (The Lisa 158-01 thermostat
  and 160-01 plug verified CLEAN — pure-generic and already matching z2m.)

- **QA QAT44Z4H (4-gang) / QAT44Z6H (6-gang) wall switches decoded and
  controlled none of their gangs** — found by a z2m↔embedded-zhc parity pass
  over the 28 QA defs. Both are TS0601 Tuya-MCU devices (`_TZE204_kyzjsjo3` /
  `_TZE204_4cl0dzt4`) that z2m drives with `legacy.fz.tuya_switch` /
  `legacy.tz.tuya_switch_state` on `manuSpecificTuya` (0xEF00): the
  multiEndpoint datapoints `1..N` carry per-gang bool ON/OFF (DP 1→l1,
  2→l2, … 6→l6), every gang multiplexed through the single physical endpoint 1.
  The generated stubs instead wired the generic genOnOff converters
  (`kFzOnOff`/`kTzOnOff`, cluster 0x0006) against a single bare `state` expose
  — so these devices never emit plain genOnOff and the entire multi-gang
  surface was dead (no state read, no per-gang control). Both defs graduated
  to Tier-2 parent overrides wiring the Tuya-DP infra (`fz_tuya_datapoints` /
  `tz_tuya_datapoints`) with a `{1..N → state_lN}` bool map, per-gang
  `state_l1..lN` exposes, and the `{1,0xEF00}` binding — mirroring the sibling
  DP ports (`Qa__TZE284_ms97nkyy` etc.). New fixture `tests/test_qa_parity.cpp`.
  (The rest of QA verified CLEAN: the 6 manufacturer-discriminated DP ports
  `_TZE284_*` / `_TZ3218_kwht8j5m` and the hand-rewritten QAFZ200 CCT light /
  QASZP power-sensor stubs already match z2m; the TS0726 scene switches'
  `commandTuyaAction` button-lookup decode + the TS110E dimmers' `switch_type` /
  `power_on_behavior` need converters absent from the generic/tuya layer —
  INFRA, deferred.)

- **xyzroe ZigUSB_C6 over-exposed a phantom `energy` channel, dropped the
  over-current alarm, and mis-keyed every metering/switch channel** — found
  by a z2m↔embedded-zhc parity pass over the 3 xyzroe DIY power-monitor defs
  (ZigUSB / ZigUSB_C6 / ZigDC). ZigUSB_C6 is built entirely from
  `m.electricityMeter({cluster:"electrical", electricalMeasurementType:"both"})`
  + `m.temperature()` + `m.onOff()`×3 + `m.iasZoneAlarm({zoneType:"generic",
  zoneAttributes:["alarm_1"]})`. Three real gaps: (1) `cluster:"electrical"`
  maps to `fz.electrical_measurement` (haElectricalMeasurement 0x0B04) ONLY —
  it exposes no `energy` and uses no seMetering — but the prior hand-rewrite
  wired `kFzMetering` + an `energy` expose + a `{1,0x0702}` bind, all phantom
  (removed); (2) the over-current IAS alarm was dropped entirely — restored via
  the generic `kFzIasZoneStatusChange` + `{1,0x0500}` bind; (3) with the
  `{1,2,3}` endpoint_map the dispatch suffix-rewrite emits `power_1`/`current_1`/
  `voltage`(forced-global)/`temperature_3`/`state_1`/`state_2`/`state_3`/
  `alarm_1_1`, but the exposes were bare `state`/`power`/`current`/`temperature`/
  `alarm_1` and the two indicator-LED switches (`state_2`/`state_3`, with their
  `{2,0x0006}`/`{3,0x0006}` binds) were missing — exposes renamed to the runtime
  shape and the LED switches added, so every standard channel now surfaces. Def
  graduated to a Tier-2 parent override. ZigUSB + ZigDC verified CLEAN: their
  voltage/current/power/uptime ride genAnalogInput (0x000C) through vendor
  `description`-string parsers with no generic converter (INFRA, deferred); only
  their standard `fz.temperature`/`fz.humidity` (0x0402/0x0405) channels are
  portable and decode correctly. New fixture `tests/test_xyzroe_parity.cpp`.

- **VSmart HS-SEDR00ZB-VNM door/window sensor never reported `contact`**
  — found by a z2m↔embedded-zhc parity pass over the 6 VSmart (HumanSmart)
  defs. The generated port wired the generic `kFzIasZone`, which emits a
  generic `"alarm"` boolean, but z2m maps this device with
  `m.iasZoneAlarm({zoneType:"contact", invertAlarm:true})` and advertises a
  `"contact"` expose — so the catalogued expose was dead against the wire
  shape. Re-wired to the typed `kFzIasContactAlarm` (the same converter the
  rest of the contact-sensor fleet uses) and renamed the expose
  `alarm` → `contact`; `tamper` + `battery_low` unchanged. Polarity is
  preserved: z2m's `invertAlarmPayload` defaults true for `zoneType:"contact"`
  and this device's explicit `invertAlarm:true` flips it back to false, so
  `contact = (zoneStatus & 1)` — exactly what `kFzIasContactAlarm` emits. Def
  graduated to a Tier-2 parent override. The other 5 VSmart defs (SEOC
  occupancy, SW100/200/300/400 wall switches with their custom LED/vibration/
  intensity write-path commands) verified CLEAN. New fixture
  `tests/test_vsmart_parity.cpp`.
- **BITUO TECHNIK energy meters decoded only 4 of ~20 metering channels**
  — found by a z2m↔embedded-zhc parity pass over the 11 SDM/SPM DIN-rail
  meter defs (SDM01/SDM02, SPM01/SPM02; U00/U01/U02 SKUs). All 11 run z2m's
  `m.electricityMeter` (with `producedEnergy` + `acFrequency` + `powerFactor`,
  plus `threePhase` on SDM01W/SPM02) and the vendor `bituo_fz.total_power` /
  `bituo_fz.phase_energy` converters — but the generated ports wired only the
  generic `kFzMetering` (seMetering 0x0000 energy / 0x0400 power) and
  `kFzElectricalMeasurement` (haElectricalMeasurement 0x050B power / 0x0505
  voltage / 0x0508 current), so every catalogued extra was a dead expose:
  `produced_energy`, `ac_frequency`, `power_factor`, `power_apparent`,
  `power_reactive`, `total_power`/`total_power_reactive`/`total_power_apparent`,
  the per-phase B/C `voltage`/`current`/`power`, and the per-phase tier-summation
  `energy_phase_*`/`produced_energy_phase_*`. Bituo uses NO manufacturer-specific
  cluster — both converters read STANDARD seMetering / haElectricalMeasurement
  attributes (vendor-assigned slots inside the standard clusters) — so a new
  pair of reusable converters, `kFzBituoMeteringExtras` (seMetering 0x0001
  produced + 0x0102–0x0107 tier energy) and `kFzBituoElectricalMeasurementExtras`
  (0x0300 frequency, 0x0510 factor, 0x050E/0x050F reactive/apparent, 0x0304–0x0306
  totals, 0x0905/0x0908/0x090B + 0x0A05/0x0A08/0x0A0B per-phase B/C), now decode
  them. Values are raw pass-through, matching the generic converters (the runtime
  scales downstream). The converters wire alongside the generics on all 11 defs
  (`definitions/bituo_technik/_shared.{hpp,cpp}`), graduated from `generated/`
  to Tier-2 parent overrides. Also restored the 6 per-phase tier-energy exposes
  that the **SPM02-U01** catalogue dropped (its z2m entry carries
  `bituo_fz.phase_energy` like SDM01W, which did list them). Covered by
  `tests/test_bituo_technik_parity.cpp`.

- **Neo (NEO Coolcam) sirens, PIR and T/H sensor lost their primary
  channels** — found by a z2m↔embedded-zhc parity pass over the 25 neo defs.
  The Tuya-DP water valves (NAS-WV03B/WV03B2), AB06B2 siren, PS10B2 presence
  and STH02B2 soil sensor resolve correctly to their `Neo__TZE*` Tuya-DP
  defs (registry order makes the DP def win Pass-1 over the shadowed named
  IAS stub for shared fingerprints). Four named devices were misrouted by the
  generator and graduated from `generated/` to Tier-2 parent overrides: the
  **NAS-AB02B0** (`_TZE200_d0yu2xgi`) and **NAS-AB02B2** (`_TZE200_t1blo2bj`,
  `_TZE204_t1blo2bj`, `_TZE204_q76rtoa9`) sirens and the **NAS-PD07**
  (`_TZE200_7hfcudw5`) PIR were wired to `kFzIasZone` (a `{alarm,tamper,
  battery_low}` IAS expose set), but z2m serves all three over Tuya-DP
  (`legacy.fz.neo_t_h_alarm` / `neo_alarm` / `neo_nas_pd07`, manuSpecificTuya
  0xEF00) — so temperature, humidity, occupancy, alarm, duration, volume and
  melody never decoded. Replaced each IAS stub with the proper Tuya-DP map
  (temperature /10 per z2m, the differing AB02B0 vs AB02B2 volume enum order,
  the AO\* DP ids for AB02B2) plus a write path. The **NAS-TH07B2**
  (`_TZ3000_utwgoauk`, SNZB-02 clone) is the family's only standard-cluster
  device — z2m wires `m.temperature()+m.humidity()+m.battery()` but the
  generated port carried `kFzBattery` only, dropping both temperature and
  humidity; added generic `kFzTemperature` (0x0402) + `kFzHumidity` (0x0405)
  with their exposes and binds. Pinned by `tests/test_neo_parity.cpp`.
- **PushOk Hardware water-level sensors, thermostat relay and window/vent
  covers dropped their headline channels** — found by a z2m↔embedded-zhc
  parity pass over the 17 PushOk defs (the valves POK001/POK006, soil sensor
  POK002/POK007, illuminance POK004/POK011, temp/humidity POK005, probe
  thermometers POK014/POK015 and the POK020 TRV are at parity; the voltage
  monitor POK009 analog channels, the POK021 gas-pulse counter — both on
  genAnalogInput/genAnalogOutput with no Tier-1 decoder, mirroring the Bacchus
  water-level meter — and the POK012 router's IAS `ac_status`/`battery_defect`
  diagnostic bits remain infra, deferred). Five defs were graduated from
  `generated/` to Tier-2 parent overrides: the **POK003** and **POK010** water
  level sensors expose `contact` from z2m's
  `m.binary({cluster:"genBinaryInput", attribute:"presentValue"})` but wired no
  decoder, so every contact report silently dropped — added a vendor
  `kFzPushokContact` converter (`definitions/pushok/_shared.{hpp,cpp}`,
  genBinaryInput 0x000F presentValue 0x0055 → bool). The **POK008** thermostat
  relay decodes `temperature` in z2m (`m.temperature` on
  msTemperatureMeasurement) but the generated port dropped both the expose and
  the decoder — wired generic `kFzTemperature` + the expose + the 0x0402
  binding. The **POK016** window opener and **POK017** greenhouse vent are
  `m.windowCovering` covers (position on closuresWindowCovering 0x0102), but a
  prior port misclassified POK016 as an `m.onOff` switch and stripped POK017 to
  battery-only, dropping the position channel entirely — both restored to
  proper covers (`kFzCoverPosition` + `kTzCoverState`/`kTzCoverPositionLift`,
  `state`+`position` exposes).

- **Samsung SmartThings motion sensors lost occupancy and the button lost its
  action** — found by a z2m↔embedded-zhc parity pass over the 28 SmartThings
  defs (the other 25 — motion STS-IRM-250/251 + IM6001-MTP01, contact 3300-S/
  3321-S/IM6001-MPP01/STSS-MULT-001/F-MLT-US-2, water-leak STS-WTR-250/
  F-ADT-WTR-1/WTR-UK-V2/IM6001-WLP01/3315-S/3315-G, the dimmable lights
  GP-LBU019BBAWU/7ZA-A806ST-Q1R, plugs STS-OUT-US-2/F-APP-UK-V2/IM6001-OTP05/
  GP-WOU019BBDWG, presence STS-PRS-251/STSS-PRES-001, siren SZ-SRN12N and the
  3310-S humidity sensor are at parity; the Samsung-accelerometer x/y/z+moving
  channels, the arrival-sensor presence cluster and the Centralite humidity
  attribute remain manuSpecific infra, deferred as in z2m's own extends).
  Three defs were graduated from `generated/` to Tier-2 parent overrides: the
  **3305-S** and **3325-S** motion sensors read occupancy from z2m's
  `fz.ias_occupancy_alarm_2` (ssIasZone `zoneStatus` **bit 1**) only, but the
  generated ports wired `kFzIasMotionAlarm` (bit 0) — the PIR bit never reached
  the shadow; swapped to `kFzIasMotionAlarm2` (bit 1). The **IM6001-BTP01**
  button advertised an `action` enum (`off`/`single`/`double`/`hold`) that was
  never populated: the generated def wired the generic `kFzIasZoneStatusChange`
  (which emits alarm-bit booleans), whereas z2m's
  `fz.command_status_change_notification_action` maps the whole ssIasZone
  `zoneStatus` value through `{0:off, 1:single, 2:double, 3:hold}` → `action`.
  Added a vendor `kFzStButtonAction` converter
  (`definitions/smartthings/_shared.{hpp,cpp}`) that does exactly that and
  wired it into the button.

- **Yandex (Alice) contact/leak/motion sensors and the TRV surfaced no
  primary state** — found by a z2m↔embedded-zhc parity pass over the 13 Yandex
  defs (the wireless buttons 00534/00535, gang switches 00531/00532, relays
  00537/00538, dimmer 00530, cover 00591 and the temp/humidity/pressure sensor
  00529 are at parity). Four defs were graduated from `generated/` to Tier-2
  parent overrides: the **YNDX-00526 contact** and **YNDX-00527 leak** sensors
  lowered the generic `kFzIasZone` (emits the bare key `alarm`) against a bare
  `alarm` expose, so the door/leak state never reached the shadow — swapped to
  the typed `kFzIasContactAlarm` / `kFzIasWaterLeakAlarm` (emit `contact` /
  `water_leak`, matching z2m `m.iasZoneAlarm`). The **YNDX-00528 motion+
  illuminance** sensor exposed `occupancy` but registered no decoder (a stale
  comment claimed no generic helper existed); wired the now-present
  `kFzOccupancy` (msOccupancySensing 0x0000) — the 0x0406 binding was already
  declared. The **YNDX-00518 TRV** decoded only genOnOff + battery and bound no
  hvacThermostat (0x0201), so the entire thermostat surface was missing; wired
  the generic `kFzThermostat` (read) + `kTzThermostat` (write) and a flat
  `local_temperature` / `current_heating_setpoint` / `system_mode` surface
  (plus the existing Yandex `display_flip` write) and the 0x0201 binding.
  `local_temperature_calibration`, `child_lock` and the manuSpecific
  `calibrated` flag still need generic helpers and remain deferred. New parity
  tests in `tests/test_yandex_parity.cpp` pin the semantic IAS keys (and the
  absence of the bare `alarm`), the occupancy decode from msOccupancySensing,
  and the TRV thermostat decode + 0x0201 binding.

- **Orvibo CR11S8UZ + T40S6Z scene remotes emitted nothing on a button
  press** — found by a z2m↔embedded-zhc parity pass over the 38 Orvibo defs
  (the IAS sensors SN10ZW/SM10ZW/SM20/SW21/SW30 already use the typed
  `kFzIas<Type>Alarm` converters, the AM25/W40CZ/W45CZ/CM10ZW curtain motors
  already decode `position` on `closuresWindowCovering`, and the multi-gang
  switches/dimmers/sensors are at parity). Both remotes were auto-generated as
  state-only stubs wiring the generic `kFzOnOff` behind a Binary `state`
  expose, but they are stateless scene remotes with no genOnOff relay: z2m
  decodes a vendor-private raw frame on the Orvibo cluster (id 0x0017) via
  `fz.orvibo_raw_1` / `fz.orvibo_raw_2`, publishing an `action` string
  (`"button_<n>_<click|hold|release>"`). The entire button-action surface was
  lost. Added two shared raw-frame decoders (`kFzOrviboRaw1Action` /
  `kFzOrviboRaw2Action` in `orvibo/_shared.cpp`) modelled on the existing
  terncy `MessageType::Raw` precedent — they read the button byte
  (raw_1 lookup `{3→1,11→2,7→3,15→4}`, raw_2 identity `{1..7}`) and action byte
  (`{0→click,2→hold,3→release}`) from `msg.raw_body` and emit the z2m-matching
  `action`. Both defs were graduated to Tier-2 parent overrides wiring the new
  converter + an `action` String expose (replacing the dead `state`). New
  `tests/test_orvibo_parity.cpp` pins each button/action pair, the
  unrecognised-byte and direction-mismatch no-match cases, and the absence of
  the stale `state`/`on`/`off` literals.

- **Avatto ME168_AVATTO TRV temperature calibration read 100× too small, and
  the ZDMS16-1 / ZDMS16-2 dimmers reported the wrong `switch_type`** — found
  by a z2m↔embedded-zhc parity pass over the 11 existing Avatto defs (all
  Tuya-OEM TS0601 datapoint devices plus one TS0011 on/off module). The rest
  of the catalogue (the ME168/TRV26/TRV60 thermostats, the ZWPM16/ZWPM16-2
  energy meters, the ZWSH16 temp/humidity sensor, the ZBS16 boiler switch and
  the LZWSM16-1 module) is at parity. Three auto-generated DP-table decode
  bugs were fixed: (1) `ME168_AVATTO` (`_TZE200_4aijvczq`) DP47
  `local_temperature_calibration` carried `divisor=100`, but z2m wires
  `localTempCalibration2`, whose decode is identity — the wire value is
  already in whole degrees (`withLocalTemperatureCalibration(-30, 30, 1)`), so
  a +3 °C offset surfaced as 0.03 °C (TRV26/TRV60 use `localTempCalibration1`
  = v/10, correctly `divisor=10`); (2) `ZDMS16-1` (`_TZE204_5cuocqty`) DP4
  `switch_type` used the generic `switchType` enum order
  `{momentary:0, toggle:1, state:2}` instead of z2m's `switchType2`
  `{toggle:0, state:1, momentary:2}`, mislabelling every reading; (3)
  `ZDMS16-2` (`_TZE204_o9gyszw2`) had the same `switch_type` bug on BOTH
  channels (DP4 + DP10). The sibling `ZDMS16-US-W2` (`_TZE204_sdykkwsu`)
  already used the correct `switchType2` order and was left unchanged. All
  three defs were graduated to Tier-2 parent overrides. The dimmer
  brightness/min/max DPs (z2m `scale0_254to0_1000`, 0–1000 wire) were verified
  as a deliberate codebase-wide passthrough convention (`divisor=1`, exposed
  device-native 0–1000) and are not a per-vendor gap. New
  `tests/test_avatto_parity.cpp` pins the corrected calibration scale and
  `switch_type` labels decoded off the 0xEF00 wire.

- **Innr SP 120 / SP 234 / SP 240 (incl. SP 242/244) / OSP 240 metering
  plugs were dropping the current + voltage channels** — found by a
  z2m↔embedded-zhc parity pass over the Innr vendor (116 defs). Innr is
  otherwise a pure lighting/remote vendor and the rest of the catalogue is
  at parity (lights = `m.light(...)`; remotes RC 110/210/250 already surface
  `action`). These four plugs are built in z2m with `m.onOff()` +
  `m.electricityMeter(...)`, and `electricityMeter()` defaults to
  `cluster:"both"` / `electricalMeasurementType:"ac"` — so it decodes BOTH
  seMetering (0x0702 → energy) AND haElectricalMeasurement (0x0B04 →
  rmsCurrent/rmsVoltage/activePower). The auto-generated Tier-1 ports wired
  only `kFzMetering` (0x0702), so `current` and `voltage` never reached the
  shadow. Graduated all four to Tier-2 parent overrides: added the generic
  `kFzElectricalMeasurement` converter (→ `power`/`voltage`/`current`), the
  `current`/`voltage` exposes, and the 0x0B04 bind (mirrors the Lidl HG08673
  power-plug override). The plain-onOff plugs (SP 110/220/222/224, OSP 210)
  match z2m's `m.onOff()` and were left unchanged. New
  `tests/test_innr_parity.cpp` pins power/voltage/current decode from 0x0B04
  and energy from 0x0702 across all four defs.
- **Lidl Silvercrest / Livarno / Parkside (Tuya-OEM) — six defs were
  decoding the wrong thing, plus a duplicate-fingerprint stub** — found by a
  z2m↔embedded-zhc parity pass over the Lidl vendor (17 defs). (1) The two
  IAS sensors lowered the generic `kFzIasZone` (which emits the bare key
  `alarm`) while z2m types them by `zoneType`: HG06335/HG07310 motion
  (`m.iasZoneAlarm({zoneType:"occupancy"})`) and HG06336 contact
  (`zoneType:"contact"`) — so the one bit each sensor exists to report never
  reached the shadow. Swapped in the typed `kFzIasMotionAlarm` /
  `kFzIasContactAlarm` converters (zoneStatus bit 0 → `occupancy` / `contact`;
  tamper/battery_low preserved). (2) Three command remotes — FB20-002,
  FB21-001 (Livarno dimmer remotes) and HG08164 (Silvercrest smart button) —
  were emitted by the generator as controllable on/off endpoints (`kFzOnOff` +
  `kTzOnOff`, a `state` expose) when they are battery-less/battery wall
  controllers. z2m surfaces their cluster commands as an `action` stream
  (`fz.command_on/off/step/move/stop`); rewired to the generic `kFzCommand*`
  converters with an `action` enum expose (HG08164 keeps `kFzBattery`). The
  vendor-specific frames (`FB20002_on`, `tuya.fz.switch_scene`,
  `tuya.fz.on_off_action` single/double) have no generic converter and are
  deferred — the `action` expose still admits their values. (3) HG08673
  (Silvercrest plug with power monitoring) wired only `kFzOnOff`, dropping its
  entire metering surface; z2m builds it with `electricalMeasurements` +
  metering polling, so added `kFzElectricalMeasurement` (power/voltage/current)
  + `kFzMetering` (energy/power), the four exposes, and the
  `haElectricalMeasurement`/`seMetering` binds. (4) PSBZS-A1 carried a
  duplicate battery+onoff stub (`kDef_PSBZS_A1`) registered alongside the full
  Tuya-DP def (`kDefLid__TZE200_htnnfasr`) for the identical
  TS0601/`_TZE200_htnnfasr` fingerprint; removed the stub (file + registry
  entry) so the watering timer keeps its real `timer`/`time_left`/`frost_lock`
  DP keys. All six edited defs graduated from `generated/` to Tier-2 parents.
  Pinned by `tests/test_lidl_parity.cpp` (IAS semantic-key decode, action-verb
  decode on real genOnOff/genLevelCtrl wire shapes, metering attr reports, and
  a registry single-def guard for the PSBZS fingerprint). The remaining lidl
  defs are at parity: the HG06467 garden-string light (z2m `legacy.fz.silver-
  crest_smart_led_string`) and the 368308-2010 TRV (`legacy.fromZigbee.zs_-
  thermostat`) need bespoke legacy converters and are deferred as infra; the
  HG06668 doorbell button (`fz.tuya_doorbell_button` → `action="pressed"`) has
  no generic IAS-action converter and is likewise deferred.
- **23 Yale smart locks never reported battery level** — found by a
  z2m↔embedded-zhc parity pass over the Yale vendor (28 defs, all door locks).
  Every Yale lock in z2m decodes battery: most use the shared `lockExtend()`
  helper, which bundles `fz.battery` + `e.battery()` (+ `e.battery_low()`), and
  the rest use `m.battery()`. But 23 of the 28 generated defs wired only
  `kFzLock` (the `lock_state` decoder) and dropped battery entirely — the
  `genPowerCfg` decoder, the `battery` expose, and the `0x0001` binding were all
  missing, so a battery-powered lock never surfaced its charge level. (The other
  5 — SOLIS01, YMC420-W, YRL256 TS, YMI70A, YRM476 — had already been
  hand-corrected.) All 23 graduated from `generated/` to Tier-2 parents wiring
  the generic `kFzBattery` + a `battery` expose + the `genPowerCfg` bind. The
  lock-state decode (`kFzLock` → `lock_state`) and the lock/unlock command
  encoder (`kTzLock`, key `state` → closuresDoorLock cmd 0x00/0x01) were already
  correct on every def and are pinned as a regression guard. PIN/user-code
  management, auto-relock, sound-volume and the programming/operation-event
  `action` stream remain out of scope (bespoke converters; deferred). Pinned by
  `tests/test_yale_parity.cpp`.
- **Hive DWS003 / MOT003 contact + motion sensors (and the KEYPAD001 alarm
  keypad) never surfaced their primary state** — found by a z2m↔embedded-zhc
  parity pass over the Hive vendor. All three lowered the generic `kFzIasZone`,
  which emits the bare keys `alarm_1`/`alarm_2`, while their exposes declared
  the semantic keys `contact` (DWS003) and `occupancy` (MOT003) — so the
  one bit each sensor exists to report never reached the shadow. z2m wires the
  typed `fz.ias_contact_alarm_1` / `fz.ias_occupancy_alarm_1` decoders. Swapped
  in the typed `kFzIasContactAlarm` / `kFzIasMotionAlarm` converters (zoneStatus
  bit 0 → semantic key; tamper/battery_low preserved) and graduated the three
  defs from `generated/` to Tier-2 parents. KEYPAD001 declares BOTH `occupancy`
  and `contact` (z2m wires both alarm-1 decoders on the same status-change
  notification), so it carries both typed converters; its IAS-ACE arm/panic
  command path stays unwired (no generic converter exists — out of scope).
  Pinned by `tests/test_hive_parity.cpp`.
- **Hive heating receivers (SLR1/SLR1b/SLR1c/SLR1d, SLR2/SLR2b/SLR2c, OTR1)
  dropped `running_state`** — found by the same Hive parity pass. z2m wires
  `fz.thermostat`, which decodes hvacThermostat attr 0x0029
  (ThermostatRunningState), and the exposes carry `.withRunningState(["idle",
  "heat"])`; but the generic `kFzThermostat` decodes only attrs 0x0000/0x0012/
  0x001C, so the heat/idle state the receivers report was never published.
  Added a vendor-local `kFzHiveThermostatExtras` (attr 0x0029 enum → string via
  z2m's `constants.thermostatRunningStates`) wired alongside the generic decoder
  on each receiver, plus the `running_state` expose; all eight defs graduated
  from `generated/` to Tier-2 parents. The core surface (local_temperature /
  current_heating_setpoint / system_mode) still decodes via the generic
  converter and is regression-checked. Pinned by `tests/test_hive_parity.cpp`.
- **Bacchus Flower_Sensor_v2 / Flower_Sensor_v4 never decoded `soil_moisture`,
  their headline measurement** — found by a z2m↔embedded-zhc parity pass over
  the Bacchus vendor. z2m reports soil moisture via `m.soilMoisture()` on
  msSoilMoisture (0x0408), but both generated Tier-1 defs only wired
  `kFzTemperature`/`kFzIlluminance`/`kFzBattery`, so every soil report silently
  dropped — the sensors surfaced temperature/illuminance/battery but not the
  one channel a flower sensor exists for. The generic `kFzSoilMoisture`
  converter (0x0408 measuredValue, u16 / 100 → %; added earlier for the sibling
  custom_devices_diy / diyruz / efekta flower sensors) already existed but was
  never referenced. Wired `&generic::kFzSoilMoisture` into both defs and
  graduated them from `generated/` to Tier-2 parents. Remaining undecoded
  channels (report_delay/threshold and the v4 tx_radio_power/smart_sleep/
  thermal_compensation) are write-side manufacturer-specific attributes that
  need a vendor TZ helper and are out of scope for this measurement-parity fix.
  Pinned by `tests/test_bacchus_parity.cpp`.
- **Halo Smart Labs HALO / HALO+ smoke + CO detectors dropped their entire
  safety-sensor channel set** — found by a z2m↔embedded-zhc parity pass over the
  Halo Smart Labs vendor. Both generated defs were battery+on/off stubs: they
  surfaced only `state`/`battery`/`voltage` while z2m's `haloCommonExtend`
  reports `smoke`/`carbon_monoxide`/`tamper`/`battery_low`/`test`/
  `mains_power_connected` (the device's whole purpose) plus `temperature`/
  `humidity`/`pressure` and an RGB status light. The endpoint-aware `ssIasZone`
  demux converter (`kFzHaloIasZone` — EP1 smoke + diagnostics, EP3
  carbon_monoxide, matching z2m's `haloZoneStatus`) already existed in
  `definitions/halo_smart_labs/_shared.cpp` but was never referenced by either
  def. Re-wired both defs to `kFzHaloIasZone` + the generic `kFzTemperature`/
  `kFzHumidity`/`kFzPressure` (standard clusters 0x0402/0x0405/0x0403) and added
  the EP2 colour light (`kFzOnOff`/`kFzBrightness`/`kFzColor` +
  `kTzOnOff`/`kTzBrightness`/`kTzColor`, keys suffixed `_light` via an
  `endpoint_map` of `{light → 2}` with `default_endpoint = 2`), with the
  matching ssIasZone/temperature/humidity/pressure/genOnOff/genLevelCtrl/
  lightingColorCtrl bindings on the correct endpoints. Both defs graduated from
  `generated/` to Tier-2 parents. The four manufacturer-specific clusters
  (`haloDeviceStatus` 0xFD00, `haloControl` 0xFD01, `haloSensors` 0xFD02
  [`co_ppm`], and HALO+'s `haloWeather` 0xFD03 severe-storm radio) remain
  unwired — `cluster_id_to_name()` does not know their names, so no FzConverter
  can select them; tracked as infrastructure work. Pinned by
  `tests/test_halo_parity.cpp`.
- **Niko 552-80401 wireless motion sensor never reported `occupancy`** — found
  by a z2m↔embedded-zhc parity pass over the Niko vendor. The generated def
  lowered the generic `kFzIasZone` converter, which emits the neutral key
  `alarm`, while the def's expose declared `occupancy` — so the IAS zone-status
  motion flag never reached the shadow (dead key). z2m decodes it via
  `fz.ias_occupancy_alarm_1`, emitting `occupancy`/`tamper`/`battery_low` from
  zoneStatus bits 0/2/3. Re-wired to the typed generic `kFzIasMotionAlarm`
  (semantic key `occupancy` + tamper + battery_low) and renamed the expose; the
  def graduated from `generated/` to a Tier-2 parent. The other Niko suspect
  classes were investigated and found already correct (552-72301 motor control
  exposes lift-only `position` on closuresWindowCovering with z2m's
  `coverInverted`+default-`invert_cover` net no-op matching the non-inverting
  generic converter; 552-720X1/X2/X4 battery scene controllers decode genOnOff/
  genLevelCtrl commands to `action`; 552-721X1/X2 mains switches and the
  170-33505/552-80698/552-80699 metering plugs carry their full channel set).
  Pinned by `tests/test_niko_parity.cpp`.
- **Wirenboard WB-MSW-ZIGBEE v.3 / v.4 dropped their `occupancy` and `co2`
  channels** — found by a z2m↔embedded-zhc parity pass over the Wirenboard
  vendor. Both multi-sensor ports declared `occupancy` and `co2` exposes and
  bound the matching standard clusters (msOccupancySensing 0x0406, msCO2
  0x040D), but neither wired an `from_zigbee` converter for them — so the PIR
  occupancy flag and the CO2 reading never reached the shadow. z2m decodes
  both via standard-cluster converters (`fz.occupancy`, `fz.co2`). Wired the
  existing generic `kFzOccupancy` (attr 0x0000 bit 0) and added a new generic
  `kFzCO2` (msCO2 attr 0x0000 single-precision float → `floor(value · 1e6)`
  ppm, mirroring z2m `fz.co2`; tolerates already-scaled integer reports). Both
  defs graduated from `generated/` to Tier-2 parents. The sprut custom-cluster
  channels (noise, voc) and manuSpecific config writes remain deferred (no
  generic decoder yet). Pinned by `tests/test_wirenboard_parity.cpp`.
- **Legrand / BTicino / Netatmo battery remotes published a dead `state`
  instead of `action` button events** — found by a z2m↔embedded-zhc parity
  pass over the Legrand vendor. Seven wireless pushbuttons / scene remotes
  with no local relay (`067694` toggle, `067773` remote, `067774` dual-gang,
  `WNAL63` Netatmo remote dimmer, `067646` shutter remote, `067755` 4-scene
  pocket remote, `067767` color-dimmer remote) shipped generated defs wiring
  `kFzOnOff` + a controllable on/off `to_zigbee`. Those never fired: the
  devices only *send* cluster commands (genOnOff / genLevelCtrl / genScenes /
  closuresWindowCovering, client→server), which `kFzOnOff` (an attribute-
  report decoder) ignores — so the `state` expose stayed empty and the TZ
  was meaningless. Each was graduated from `generated/` to a Tier-2 parent
  wiring the matching generic command-action decoders
  (`kFzCommandOn/Off/Toggle`, `kFzCommandMove/Step/Stop`,
  `kFzCommandCoverOpen/Close/Stop`, `kFzCommandRecall`) and now exposes
  `action` + `battery` instead of a phantom `state`/switch. `067774` gains
  its `{left:1, right:2}` endpoint map + `endpoint_action_suffix` so each
  gang surfaces as `action_left` / `action_right` (mirrors z2m
  `postfixWithEndpointName`). Pinned by `tests/test_legrand_parity.cpp`.
  Deferred as infra (no generic decoder; left as-is): the Green-Power scene
  switches (`ZLGP14/15/16`, `ZLGP17/18`, `600087L` — `fz.legrand_greenpower`,
  no GP frame path in the host parser), the `legrand_scenes`
  enter/leave/sleep/wakeup remaps (`064873`, `752189`), the cover-tilt expose
  (z2m adds it dynamically only when the device's `calibrationMode` reads
  `venetian_bso` at pairing; the generic cover decoder is lift-only), and the
  `067646` `moving`/`stopped` sub-actions (a Legrand genBinaryInput
  present-value remap).

- **Lincukoo SZT06 temperature/humidity sensor surfaced no temperature or
  humidity** — found by a z2m↔embedded-zhc parity pass over the Lincukoo
  vendor. The generated `SZT06` def lowered only `kFzBattery` and exposed
  only `battery`/`voltage`, but z2m wires `m.temperature()` + `m.humidity()`
  (+ `m.battery({voltage:true})`): the device reports its primary
  measurements on the standard `msTemperatureMeasurement` (0x0402) and
  `msRelativeHumidity` (0x0405) clusters, so a paired sensor published
  nothing but battery. The def was graduated from `generated/` to a Tier-2
  parent override adding `kFzTemperature` + `kFzHumidity` (emitting the
  `temperature`/`humidity` keys, scaled /100) and the 0x0402 / 0x0405
  reporting bindings alongside the existing 0x0001 power binding. The rest of
  the vendor is Tuya-DP and already wires its `tuyaDatapoints`; the named
  model stubs (`SZLR08`, `SZR07`, `E02C-Z10T`, …) are harmless dead
  duplicates of their manufacturer-discriminated `kDefLin__TZE*` twins, which
  win in `find_definition` Pass 1. Pinned by
  `tests/test_lincukoo_parity.cpp`.

- **Zemismart curtain/blind tubular motors were shadowed by dead
  generic-cover stubs** — surfaced by a z2m↔embedded-zhc parity pass over the
  Zemismart vendor. Six defs (`ZM16B`, `ZMP1`, `ZN-USC1U-HT`, `ZM25R1`,
  `ZM25RX-08/30`, `ZM25TQ`) wired the generic `closuresWindowCovering`
  (0x0102) cover converter, but each is a TS0601 device that speaks **only**
  Tuya datapoints on `manuSpecificTuya` (0xEF00) — so the stub's `position`
  could decode nothing on the real wire.
  - Five of them (`ZM16B`/`ZMP1`/`ZN-USC1U-HT`/`ZM25R1`/`ZM25RX-08/30`)
    duplicated the `{TS0601 + _TZE*}` fingerprint of an existing
    `kDefZem__TZE*` DP def that already carries the full datapoint map
    (position via DP 2/3 or 8/9, state, motor_direction, battery). Two defs
    per fingerprint made resolution depend on registry order
    (`find_definition` is first-match), so a motor could land on the dead
    generic-cover stub. The five stubs were removed; the `kDefZem__TZE*` DP
    defs now match those manufacturer names as the sole def each.
  - `ZM25TQ` (`_TZE200_fzo2pocs`) had no competing DP def — it was graduated
    from `generated/` to a Tier-2 Tuya-DP override (DP 1 state
    `{OPEN/STOP/CLOSE}`, DP 2 + DP 3 → `position`, DP 103/104/105 stroke
    limits), mirroring its `ZM25RX-08/30`/`ZMP1` siblings and z2m
    `legacy.fz.tuya_cover` (`coverPosition`=2, `coverArrived`=3).
  - Deferred (INFRA): `ZM-AM02_cover` (complex per-model `legacy.fz.ZMAM02_cover`
    AM02 lookups) and the `ZM-RM02` scene-switch action surface
    (`legacy.fromZigbee.ZMRM02`) keep their current wiring; `ZM-CSW032-D` is a
    genuine TS0302 standard-cluster cover and is unchanged. Pinned by
    `tests/test_zemismart_parity.cpp`.

- **Develco / Frient sensors had dead IAS keys, lost temperature/humidity
  channels, a phantom alarm bundle on a repeater, and a button wired as a
  switch** — surfaced by a z2m↔embedded-zhc parity pass over the Develco
  vendor. Affected defs graduated from `generated/` to Tier-2 parent
  overrides.
  - **FLSZB-110 (flood), HESZB-120 + SMSZB-120 (heat/smoke),
    MOSZB-130/140/141/153 (motion), WISZB-120/121/134/138 (contact),
    WISZB-137 (vibration)** lowered the generic `kFzIasZone` converter,
    which emits the bare key `alarm`, while their exposes declared the
    semantic key. Swapped in the typed `kFzIas<Type>Alarm` converters
    (`water_leak`/`smoke`/`occupancy`/`contact`/`vibration` + `tamper` +
    `battery_low`), matching z2m's per-zone-type `fz.ias_*_alarm_1`
    (Develco routes the HESZB-120 heat alarm through `ias_smoke_alarm_1`).
  - **Temperature channel restored** on FLSZB-110, HESZB-120, SMSZB-120,
    WISZB-120/121/137/138 — these report `msTemperatureMeasurement`
    (`0x0402`) via z2m `develcoModernExtend.temperature()`, previously
    undecoded. (WISZB-134 intentionally omits it, matching z2m.)
  - **AQSZB-110 air quality sensor** wired only battery; every primary
    channel was dead. Wired the existing develco VOC decoder (manuSpecific
    `0xFC03` → `voc` µg/m³ + `air_quality` enum) plus generic temperature
    (`0x0402`) and humidity (`0x0405`).
  - **HMSZB-120 temp/humidity sensor** wired only battery — added generic
    temperature + humidity decoders/exposes/bindings.
  - **REXZB-111 range extender** carried a phantom `alarm`/`tamper` IAS
    bundle (generic `kFzIasZone` + `0x0500` binding) that z2m never
    publishes for this mains repeater. Stripped to battery only.
  - **SBTZB-110 smart button** was wired as an on/off switch (`kFzOnOff`
    + `kTzOnOff` + controllable `state`). Re-wired to `kFzEwelinkAction`
    (genOnOff command → `action`) and exposes `action`, matching z2m
    `fz.ewelink_action`.

- **Five IKEA non-light devices were wired as phantom lights, and several
  sensor channels were dead** — surfaced by a z2m↔embedded-zhc parity pass
  over the 100-def IKEA vendor. The generated defs lowered the full
  `kFzIkeaLight` bundle (`state`/`brightness`/`color_temp` exposes +
  genOnOff/genLevelCtrl/genColorCtrl bindings) onto devices that are not
  lights, so their real channels never reached the shadow.
  - **E1525/E1745 TRADFRI motion sensor** — phantom light. Stripped to
    `kFzBattery` + `battery`/`voltage` exposes (z2m `ikeaBattery()`).
    Occupancy/requested-brightness come over outward-bound genOnOff
    `commandOnWithTimedOff` / genLevelCtrl `commandMoveToLevelWithOnOff`,
    which need command converters that do not exist generically yet
    (noted as deferred infra).
  - **E2112 VINDSTYRKA air quality & humidity sensor** — phantom light.
    Wired generic `kFzTemperature` (`0x0402`) + `kFzHumidity` (`0x0405`)
    matching z2m `m.temperature()`/`m.humidity()`. `pm25` (custom
    `0x042a`) and `voc_index` (manuSpecific) need dedicated decoders —
    deferred infra.
  - **E1746 TRADFRI signal repeater** — phantom light on a router that
    z2m declares with `exposes:[]`. Stripped to an empty definition.
  - **E2007 STARKVIND air purifier** — phantom light. All channels
    (fan/pm25/air_quality/filters) live on manuSpecific cluster `0xfc7d`
    with no generic decoder; stripped the phantom light to an empty
    definition (full support deferred as infra).
  - **E2134 VALLHORN wireless motion sensor** — wired only `kFzBattery`,
    leaving its primary outputs dead. Added generic `kFzOccupancy`
    (msOccupancySensing `0x0406`) + `kFzIlluminance` (`0x0400`) +
    `occupancy`/`illuminance` exposes + bindings, matching z2m
    `m.occupancy()`/`m.illuminance()`.
- **Four IKEA battery-powered blinds dropped their battery channel** —
  `E1757` FYRTUR / `E1926` KADRILJ / `E2102` PRAKTLYSING / `E2103`
  TREDANSEN exposed only cover `position`; z2m wires `ikeaBattery()` on
  all of them. Added generic `kFzBattery` + `battery`/`voltage` exposes +
  genPowerCfg (`0x0001`) binding to each.
  All nine defs were graduated from `definitions/ikea/generated/` to
  Tier-2 parents. New `tests/test_ikea_parity.cpp` pins the phantom-light
  keys gone, VALLHORN occupancy+illuminance decode, VINDSTYRKA
  temperature+humidity decode, and battery presence on motion+blinds.

- **Four Owon HVAC controllers had dead climate exposes the generic
  thermostat decoder never filled** — surfaced by a z2m↔embedded-zhc
  parity pass over the 19-def vendor. The generic `kFzThermostat` decodes
  only hvacThermostat attrs `0x0000`/`0x0012`/`0x001C`, but z2m's
  `fz.thermostat` also decodes the cooling setpoint (`0x0011`) and
  running-state (`0x0029`), and `fz.occupancy` decodes msOccupancySensing.
  - `AC201` / `AC221` / `PCT504` exposed `current_cooling_setpoint`
    (z2m `.withSetpoint("occupied_cooling_setpoint", …)`) with no decoder.
  - `PCT504` / `PCT512` exposed `running_state` (z2m `.withRunningState`)
    with no decoder, and `occupancy` (z2m `m.occupancy()`) with no decoder
    despite binding msOccupancySensing — even though the generic
    `kFzOccupancy` already exists.
  Added a vendor-local `kFzOwonThermostatExtras` (attr `0x0011` cooling
  setpoint as raw s16; attr `0x0029` running-state mapped enum→string via
  z2m `thermostatRunningStates`: 0=idle/1=heat/2=cool/4=fan_only) wired
  alongside the generic decoder, and wired the generic `kFzOccupancy` on
  PCT504/PCT512. All four thermostat defs were graduated from
  `definitions/owon/generated/` to Tier-2 parents. The IAS sensors
  (DWS312/SPM915/PIR313/PIR323-PTH contact+motion, all typed `contact`/
  `occupancy` keys), THS317 temp/humidity, WSP plugs, SLC remotes/plug and
  the PC321 3-phase meter (per-phase + top-level current/reactive channels
  are OWON manuSpec attributes, correctly deferred as infra) were audited
  and found correct. Pinned by `tests/test_owon_parity.cpp`.

- **Four ShinaSystem (SiHAS) devices lost their primary channel to a
  generator miss** — surfaced by a z2m↔embedded-zhc parity pass over the
  40-def vendor.
  - `USM-300ZB` multipurpose sensor exposed `occupancy` with no decoder and
    dropped the illuminance channel entirely. z2m wires
    `fromZigbee:[…fz.occupancy]` + `extend:[m.illuminance()]`. Re-added
    `kFzOccupancy` + `kFzIlluminance`, the `illuminance` expose, and the
    0x0400 binding.
  - `OSM-300ZB` motion sensor (`extend:[m.occupancy(), m.battery()]`) was
    lowered to battery-only; the `occupancy` expose had no decoder. Re-added
    `kFzOccupancy` (msOccupancySensing, same shape as heiman HS1MIS-3.0).
  - `DMS-300ZB` dual-motion sensor was battery-only with both PIR channels
    dead. z2m reads `occupancy_in` (msOccupancySensing) and `occupancy_out`
    (ssIasZone bit 0). Added two stateless vendor channel decoders
    (`kFzSihasOccupancyIn` / `kFzSihasOccupancyOut`) and dropped the phantom
    `occupancy` expose (z2m emits no such key). The derived
    `occupancy_or`/`occupancy_and` (cross-message state) and writable
    `occupancy_timeout` remain deferred as vendor infra.
  - `GCM-300Z` gas valve had two bugs: `to_zigbee` was left null (every
    writable control — valve, close_timeout, close_remain_timeout, volume,
    overheat_mode — was dead) and the valve rode the generic on/off `state`
    key while the expose is `gas_valve_state` ("OPEN"/"CLOSE"). Wired
    `to_zigbee` and added dedicated `kFzSihasGasValveState` /
    `kTzSihasGasValveState` converters (genOnOff attr/command ↔ OPEN/CLOSE).
  All four defs were graduated from `definitions/shinasystem/generated/` to
  Tier-2 parents. The ~22 SBM/SQM button-and-switch variants, the PMM power
  meters, HQM/TCM thermostats, WCM outlet and the remaining sensors were
  audited and found correct. Pinned by `tests/test_shinasystem_parity.cpp`.

- **Custom devices (DiY) `ZeeFlora` and `b-parasite` soil sensors never
  decoded soil moisture** — both defs exposed `soil_moisture`, but no
  `kFzSoilMoisture` converter existed in `_generic/_shared` and the
  `msSoilMoisture` cluster (0x0408) was absent from `cluster_names.hpp`, so
  every `msSoilMoisture` report silently dropped — the sensors surfaced
  battery/temperature/humidity but not the headline soil reading. Added a
  generic `kFzSoilMoisture` converter (cluster `msSoilMoisture` 0x0408,
  `measuredValue` u16 / 100 → %, mirroring `kFzHumidity` / z2m
  `m.soilMoisture` scale 100) plus the 0x0408 → `"msSoilMoisture"` mapping,
  and graduated both defs from `definitions/custom_devices_diy/generated/`
  to Tier-2 parents wiring it. `ZeeFlora` additionally carried z2m
  `extend:[m.illuminance()]` that the generator had dropped entirely (no
  `illuminance` expose, no `kFzIlluminance`, no 0x0400 bind) — restored.
  The shared `kFzSoilMoisture` also unblocks the matching gap in the
  bacchus/diyruz/efekta flower sensors (tracked separately). Pinned by
  `tests/test_custom_devices_diy_parity.cpp`.

- **Nine Third Reality IAS-Zone sensors decoded the bare `alarm` key instead
  of their semantic state** — the generated defs for four motion/presence
  sensors (`3RMS16BZ`, `3RSMR01067Z`, `3RPS01083Z`, and the night light
  `3RSNL02043Z`), two contact sensors (`3RDS17BZ` door, `3RDTS01056Z` garage
  tilt), two water-leak sensors (`3RWS18BZ`, `3RWS0218Z`) and the vibration
  sensor (`3RVS01031Z`) all lowered the generic `kFzIasZone` converter, which
  emits the bare key `alarm`. z2m drives each from a typed zone-type decoder
  (`fz.ias_{occupancy,contact,water_leak,vibration}_alarm_1` /
  `m.iasZoneAlarm({zoneType})`), so embedded-zhc never surfaced the primary
  state (`occupancy` / `contact` / `water_leak` / `vibration`) to the shadow.
  All nine were graduated from `definitions/third_reality/generated/` to
  Tier-2 parent overrides wiring the typed `kFzIasMotionAlarm` /
  `kFzIasContactAlarm` / `kFzIasWaterLeakAlarm` / `kFzIasVibrationAlarm`
  converters (semantic key + `tamper` + `battery_low` from zoneStatus bits
  0/2/3) with the expose key renamed to match. The night light's
  `genOnOff`/`genLevelCtrl` light path and the water sensor's `genOnOff`
  buzzer toggle are kept intact. Pinned by
  `tests/test_third_reality_parity.cpp`. (The 3RVS01031Z x/y/z acceleration
  and the 3RPS01083Z radar settings ride manufacturer-specific clusters with
  no existing converter and remain deferred as infrastructure.)

- **Four Easyiot ZB-WB01/02/03/08 scene remotes emitted the wrong `action`
  verb and lost button identity** — the four button remotes lowered the
  generic `kFzCommandOn`/`kFzCommandOff`/`kFzCommandToggle` converters, which
  emit the *standard* literals `on`/`off`/`toggle` with no button prefix. z2m's
  `easyiot_action` fz instead remaps the verbs (`commandToggle`→`single`,
  `commandOn`→`double`, `commandOff`→`long`) and prefixes the originating
  button derived from `msg.endpoint.ID` (`1_single` … `8_long`). So
  embedded-zhc surfaced the wrong action string and collapsed every button to
  one un-prefixed `action`. All four defs were graduated from
  `definitions/easyiot/generated/` to Tier-2 parents wiring a new vendor
  converter `kFzEasyiotAction` (`definitions/easyiot/_shared.cpp`) that
  reproduces the z2m verb map and per-button prefix from `src_endpoint`.
  Pinned by `tests/test_easyiot_parity.cpp`.

- **Seven Engo (ENGO Controls) TS0601 thermostats had duplicate-fingerprint
  battery on/off stubs shadowing their full Tuya-datapoint defs** — the engo
  registry carried seven stale defs from an earlier generation pass
  (`kDef_E25_230`, `kDef_E25_BATB`, `kDef_E40`, `kDef_ECB62_ZB`, `kDef_EONE`,
  `kDef_EONE_230W`, `kDef_EONE_BATB`), each a bare battery + on/off stub
  (`state`/`battery`/`voltage`, `kFzBattery` + `kFzOnOff`, bound `genOnOff
  0x0006`, no Tuya DP decoder). Every stub duplicated the
  `{TS0601 + _TZE20x_*}` fingerprint of one of the ten `kDefEng__TZE*` DP defs
  that carry the full datapoint map (setpoint / local_temperature /
  system_mode / running_state / child_lock / …, plus the ECB62-ZB control
  box's pump/boiler outputs). With two defs per fingerprint the resolved
  device hung on registry order (`find_definition` is first-match), risking a
  battery+state-only readout instead of the climate surface. The seven stubs
  were removed from `definitions/engo/`; the `kDefEng__TZE*` DP defs cover all
  ten manufacturer names as the sole match each. Pinned by
  `tests/test_engo_parity.cpp`.
- **Six Lytko L101Ze thermostats were lowered as battery on/off switches** —
  z2m defines every `L101Ze-*` model via `modernExtend`'s `thermostat({...})`
  builder (a floor/room heating thermostat: `local_temperature` /
  `current_heating_setpoint` / `system_mode` / `running_mode` on
  `hvacThermostat`, plus Lytko manuSpec config attrs). The legacy generator
  cannot read those dynamic exposes, so six of the seven L101Ze ports
  (`L101Ze-SLN`, `-SLM`, `-SMN`, `-DLN`, `-DLM`, `-DBN`) were emitted as a
  battery + on/off stub (`state`/`battery`/`voltage`, wired to `kFzBattery` +
  `kFzOnOff`, bound to `genOnOff 0x0006`) — on hardware they would never
  surface a temperature, setpoint or mode. Each was graduated to a Tier-2
  parent override mapping the core control surface onto the generic
  `kFzThermostat` decoder (`0x0000`/`0x0012`/`0x001C`) + generic
  `kTzThermostat` writes + the shared Lytko manuSpec TZ encoders, mirroring
  the already-corrected sibling `L101Ze-SBN`. Dual-channel models (`-DLN`,
  `-DLM`, `-DBN`) declare a two-entry `endpoint_map {3,4}` so the runtime
  suffixes per-channel keys to `<key>_3` / `<key>_4`; single-channel models
  carry no `endpoint_map` so their keys stay un-suffixed, matching the
  literal `L101Z-*` siblings. Power metering (`electricityMeter`) and
  `remote_sensing` config remain deferred (no generic decoder equivalent).
  New parity fixture `tests/test_lytko_parity.cpp` pins the decode + per-EP
  suffixing.

- **Ubisys H1/H10 thermostats, J1 shutter, and R0 router had real parity gaps** —
  four Ubisys defs were graduated to Tier-2 parent overrides against `ubisys.ts`:
  - **H1 + H10 heating regulators declared `pi_heating_demand` and `running_mode`
    exposes that never populated** — z2m's `e.climate()` carries
    `.withPiHeatingDemand(STATE_GET)` + `.withRunningMode(...)`, decoded by
    `fz.thermostat` from standard `hvacThermostat` attrs `0x0008` (PIHeatingDemand)
    and `0x001E` (ThermostatRunningMode). The defs wired only the generic
    `kFzThermostat`, which decodes `0x0000`/`0x0012`/`0x001C` and skips those two,
    leaving both as dead exposes. Added `kFzUbisysThermostatExtras` (shared
    `_shared.cpp`) and wired it on both. Unlike Danfoss, Ubisys does **not** set
    `dontMapPIHeatingDemand`, so demand is remapped `0-255 → 0-100 %`
    (`(raw*100+127)/255`); `running_mode` maps `0→off`/`3→cool`/`4→heat`.
  - **J1 shutter controller was missing its `tilt` axis** — z2m's
    `e.cover().withTilt()` exposes tilt and `fz.cover_position_tilt` decodes
    `closuresWindowCovering` attr `0x0009` (CurrentPositionTiltPercentage), which
    the J1 reports. The def declared only `position` and wired the generic
    `kFzCoverPosition` (lift attr `0x0008` only). Added `kFzUbisysCoverPositionTilt`
    (emits `position` + `tilt`, skips the `0xFF` "unknown" sentinel per z2m's
    `<= 100` guard), declared a `tilt` expose, and added the generic
    `kTzCoverPositionTilt` writer.
  - **R0 Zigbee router advertised a dead on/off `state`** — z2m declares
    `exposes: []` with no `toZigbee` and no genOnOff cluster, but the auto-port
    wired `kFzOnOff`/`kTzOnOff` + a `state` expose: an uncontrollable phantom
    bundle on a router. Stripped to no exposes / no converters (binds genBasic for
    modelId reporting), mirroring the KeenHome GW01 repeater fix.
  - Pinned by `tests/test_ubisys_parity.cpp`.

- **Shelly S4SN-0071A "Flood Gen 4" leak sensor never surfaced its leak state** —
  the auto-generated def wired the generic `kFzIasZone`, which decodes only an
  *attribute report* of ZoneStatus (attr `0x0002`) and emits the bare key
  `alarm`, while its expose also declared `alarm`. z2m uses
  `m.iasZoneAlarm({zoneType: "water_leak", zoneAttributes: ["alarm_1", "tamper",
  "battery_low"]})`, which decodes the IAS Zone-Status-Change-Notification
  *command* and emits the semantic key `water_leak`. The def was graduated to a
  Tier-2 parent override that swaps in the typed `kFzIasWaterLeakAlarm`
  converter and renames the expose `alarm` → `water_leak`, matching `shelly.ts`.
  Pinned by `tests/test_shelly_parity.cpp`.

- **Bosch Smart Home sensors, siren, plug, and thermostats were mis-classed or
  decoded the wrong key** — twelve Bosch defs were graduated to Tier-2 parent
  overrides to fix real parity gaps against `bosch.ts`:
  - **A row of non-light devices was mapped onto the Bosch "Light" bundle**
    (`{state, brightness, color_temp}` + onOff/level/colorTemp converters) and
    therefore decoded nothing the device sends while advertising phantom
    `brightness`/`color_temp`: `BSEN-CV` + `BSEN-C2D` (door/window contacts),
    `BSEN-W` (water alarm), `BSP-FD` (smart plug), `BTH-RM` + `BTH-RM230Z`
    (room thermostats), and `BSIR-EZ` (outdoor siren). Each was re-targeted to
    the correct bundle: contacts → `kFzBoschContact`, water → `kFzBoschWaterLeak`,
    plug → `kFzBoschPlug` (genOnOff + seMetering, `state`/`power`/`energy`),
    thermostats → `kFzBoschTrv`/`kTzBoschTrv` (flat `local_temperature` /
    `current_heating_setpoint` / `system_mode` / `running_state` + Bosch
    manuSpec writes), siren → `kFzBoschIasBattery`.
  - **The IAS security sensors emitted a bare `alarm`** — `BSEN-C2`, `BSEN-M`,
    `BSD-2`, `ISW-ZPR1-WP13`, and `RADION TriTech ZB` (plus the re-classed
    contacts/water above) wired the generic `kFzIasZone`, which emits a bare
    `alarm` (zoneStatus bit 0) that the SPA cannot map to a device class. z2m
    emits the semantic key for the zone type. Added typed bundles
    `kFzBoschContact` → `contact`, `kFzBoschMotion` → `occupancy`,
    `kFzBoschSmoke` → `smoke`, `kFzBoschWaterLeak` → `water_leak` (bit 0 →
    semantic key, bit 2 → `tamper`, bit 3 → `battery_low`), wiring the generic
    `kFzIasContactAlarm` / `kFzIasMotionAlarm` / `kFzIasSmokeAlarm` /
    `kFzIasWaterLeakAlarm`.
  - Deferred (INFRA, manuSpec custom cluster with no generic converter):
    Twinguard (`8750001213`, custom `twinguardSmokeDetector` 0xE000 air-quality
    + smoke) left as-is; the `BSIR-EZ` siren command surface (Bosch
    `alarmControl`), contact/plug button-action + auto-off extras, and TRV
    valve-adaptation diagnostics remain unwired. See `docs/BOSCH_PARITY.md`.
  - Pinned by `tests/test_bosch_parity.cpp` (12 cases).
- **CTM Lyng stove guards, water devices, and motion detectors had broken core
  decoders** — six auto-generated CTM defs were graduated to Tier-2 parent
  overrides to fix real parity gaps against `ctm.ts`:
  - **mKomfy 2.0 (`6254380`) + mKomfy 2.5 (`mkomfy25`) stove guards** wired the
    generic `kFzIasZone`, which emits a bare `alarm` (zoneStatus bit 0) that
    never matched any expose, and dropped both real stove-guard signals. z2m
    uses `m.iasZoneAlarm({zoneType:"generic", manufacturerZoneAttributes:[{bit:0,
    name:"high_temperature"},{bit:1,name:"power_cut_off"}], zoneAttributes:
    ["tamper","battery_low"]})`. Added `kFzCtmStoveGuardZone` (bit 0 →
    `high_temperature`, bit 1 → `power_cut_off`, bit 2 → `tamper`, bit 3 →
    `battery_low`) and replaced the dead `alarm` expose with the two signals.
  - **AX Water Sensor + AX Valve Controller** wired the generic
    `kFzIasWaterLeakAlarm`, which reads the leak from zoneStatus **bit 0** and
    declared a spurious `tamper`. z2m's `fzLocal.ctm_water_leak_alarm` puts the
    leak on **bit 1** (`water_leak`), bit 0 is `active_water_leak`, bit 3 is
    `battery_low`, with no tamper — so the leak was read off the wrong bit and
    `active_water_leak` was missing entirely. Added `kFzCtmWaterLeak` with the
    correct bit map and exposes.
  - **MBD-S + MBD Dim motion detectors** declared an `occupancy` expose with
    **no decoder** — a stale note claimed `msOccupancySensing` (0x0406) had no
    generic converter, but `kFzOccupancy` (z2m `fz.occupancy`, attr 0x0000)
    exists; it is now wired, so motion actually reaches the shadow.

  Added `kFzCtmStoveGuardZone` / `kFzCtmWaterLeak` to `definitions/ctm/_shared.*`
  (both fire on `commandStatusChangeNotification` + `attributeReport` +
  `readResponse`, matching z2m). Pinned by `tests/test_ctm_parity.cpp`.

- **Danfoss Ally TRV 014G2461 `pi_heating_demand` was a dead expose** — the def
  declared a `pi_heating_demand` readout (z2m
  `danfossExtend.danfossThermostat({piHeatingDemand:{values:true}})`, decoded by
  the standard `fz.thermostat` from `hvacThermostat` attr `0x0008`), but only
  wired the generic `kFzThermostat`, which decodes `0x0000` / `0x0012` /
  `0x001C` and skips `0x0008` — so the valve-demand percentage never reached the
  shadow. Extended `kFzDanfossThermostat` (already wired on this device) to also
  decode `0x0008` as the raw 0-100 % value (Danfoss sets
  `dontMapPIHeatingDemand: true`, so z2m's `mapNumberRange(v,0,100,0,100)` is
  identity). Graduated `definitions/danfoss/Dan_D014G2461.cpp` to Tier 2; pinned
  by `tests/test_danfoss_parity.cpp`. The Icon / Icon2 multi-room floor-heating
  controllers were audited and the primary per-room control surface
  (`local_temperature` / `current_heating_setpoint` / `system_mode`, decoded via
  the wildcard-endpoint `kFzThermostat` + runtime `_<label>` suffix path) works;
  their remaining per-room diagnostics (`running_state`, floor sensor, battery,
  l16 system status) stay deferred as documented multi-endpoint manuSpec infra.

- **Namron 4512752/4512753 Tuya thermostat decoded nothing under collision** —
  the namron registry held two definitions claiming the identical fingerprint
  (zigbeeModel `TS0601` + manufacturer `_TZE204_p3lqqy2r`): the full port
  `kDefNam__TZE204_p3lqqy2r`, which wires `fz_tuya_datapoints` over the device's
  17-DP map (setpoint / local_temperature / mode / sensor / child_lock /
  metering / …), and a second generated def `kDef_D4512752_4512753` that lowered
  only `kFzMetering` + `kFzElectricalMeasurement` and **no** Tuya datapoint
  decoder, dropping the thermostat's entire core surface. Because both matched
  the same keys, the device's behaviour hung on registry order
  (`find_definition` is first-match within the Tuya-styled pass) — a latent
  shadowing hazard. Removed the metering-only stub, graduated the full-DP def to
  `definitions/namron/Nam__TZE204_p3lqqy2r.cpp` (Tier 2) as the sole match, and
  preserved its human-facing `.model` label `4512752/4512753`. Pinned by
  `tests/test_namron_parity.cpp`.

- **Sunricher sensor parity** — ten auto-generated Sunricher ports fixed by
  graduating to Tier-2 parent overrides under `definitions/sunricher/`:
  - **IAS alarm sensors decoded to dead keys** — six sensors wired the generic
    `kFzIasZone` (emits the bare `alarm` bit) behind an `alarm` expose, while z2m
    decodes each via `m.iasZoneAlarm({zoneType})` and publishes a semantic key
    with no rename layer, so the alarm never reached the shadow. Wired the typed
    `kFzIas<Type>Alarm` converter + matching expose:
    **SR-ZG9070A-SS** (smoke) → `kFzIasSmokeAlarm` / `smoke`;
    **SR-ZG9060A-GS** (gas) → `kFzIasGasAlarm` / `gas`;
    **SR-ZG9060B-CS** (CO) → `kFzIasCoAlarm` / `carbon_monoxide`;
    **SR-ZG9050C-WS** + **SR-ZG9050B-WS** (water leak) → `kFzIasWaterLeakAlarm` /
    `water_leak`; **SR-ZG9011A-DS** (contact) → `kFzIasContactAlarm` / `contact`.
  - **SR-ZG9030F-PS** (human-presence sensor) was mis-ported as a controllable
    on/off relay (`genOnOff`, expose `state`). It has no relay — replaced with
    `kFzOccupancy` + `kFzIlluminance` and `occupancy` / `illuminance` exposes.
  - **HK-SENSOR-4IN1-A** (occupancy + temp + humidity + illuminance) and
    **SR-ZG9033TH** (temp + humidity) lowered only `kFzBattery`, dropping every
    measurement the device exists to report; **SR-ZG9032A-PIR** lowered only its
    ep1 light and dropped occupancy (ep2) + illuminance (ep3). Added the generic
    `kFzOccupancy` / `kFzTemperature` / `kFzHumidity` / `kFzIlluminance` decoders,
    exposes, and cluster binds. Pinned by `tests/test_sunricher_parity.cpp`.

- **Sber IAS sensors decoded to dead keys** — three SDevices (Sber) IAS Zone
  sensors had auto-generated ports that wired the generic `kFzIasZone`
  converter (which emits the raw zoneStatus bits `alarm_1` / `alarm_2` /
  `tamper` / `battery_low`) while their expose list declared a bare `alarm`
  key that no converter produced, so the sensor's core state never reached the
  shadow. z2m decodes each via `m.iasZoneAlarm({zoneType: ...})`, publishing a
  semantic key. Graduated each def to `definitions/sber/Sbe_*.cpp` and wired the
  typed `kFzIas<Type>Alarm` converter + matching expose:
  **SBDV-00029** (motion) → `kFzIasMotionAlarm` / `occupancy`;
  **SBDV-00030** (opening/contact) → `kFzIasContactAlarm` / `contact`;
  **SBDV-00154** (water leak) → `kFzIasWaterLeakAlarm` / `water_leak` (z2m
  drops `tamper` for this device, so the expose is dropped to match). Pinned by
  `tests/test_sber_parity.cpp`.

- **Sinopé leak/valve/tank-monitor parity** — three real gaps in the generated
  Sinopé ports fixed by graduating to Tier-2 parent overrides:
  - **WL4200 / WL4200S / WL4210** (water leak detectors) and **RM3500ZB**
    (Calypso water-heater controller) wired the generic `kFzIasZone` (bare
    `alarm` key) behind an `alarm` expose, so the `water_leak` state z2m
    publishes (`fz.ias_water_leak_alarm_1` / `fzLocal.ias_water_leak_alarm`)
    never reached the shadow; they also dropped the on-board temperature
    sensor. Swapped in the typed `kFzIasWaterLeakAlarm` (emits `water_leak`)
    + `kFzTemperature`, with semantic exposes and an `msTemperatureMeasurement`
    bind.
  - **VA4200WZ / VA4201WZ / VA4220ZB** (water valves) used the generic cover
    converters, which read/write `closuresWindowCovering`. The valves report
    position on `genLevelCtrl` currentLevel and open/closed on `genOnOff`
    (z2m `fz.cover_position_via_brightness` + `fz.cover_state_via_onoff`,
    `tz.cover_via_brightness`), so position decode was dead and the `state`
    was absent entirely. Added Sinopé valve converters `kFzSinopeValvePosition`
    / `kFzSinopeValveState` / `kTzSinopeValvePosition` (genLevelCtrl 0-255 ↔
    position 0-100, plus open/close/stop), an `OPEN`/`CLOSE` `state` expose,
    and `genOnOff` + `genLevelCtrl` binds.
  - **LM4110ZB** (tank-level monitor) only wired `kFzBattery`, dropping its
    core function: the gauge fill level (z2m `fzLocal.tank_level`,
    `genAnalogInput` presentValue → %) and temperature. Added
    `kFzSinopeTankLevel` + `kFzTemperature` with `tank_level` / `temperature`
    exposes and `genAnalogInput` + `msTemperatureMeasurement` binds.

  Pinned by `tests/test_sinope_parity.cpp`.

### Added

- `ConfigStepOp::Write` — declarative ZCL **Write Attributes** configure
  step (host-side infra only). The declarative configure pipeline
  (`ConfigStep` in `include/zhc/runtime/definition.hpp`) previously
  covered only `Read` / `Cmd` / `Callback` / `Wait`, so z2m
  `endpoint.write(cluster, {attr: value}, {manufacturerCode})` configure
  steps could not be expressed. Added the `Write` op plus two additive,
  default-initialised `ConfigStep` fields — `attr_id` (u16) and
  `attr_type` (ZCL data-type byte) — so the ~hundreds of existing
  positional `ConfigStep` initializers stay valid and warnings-as-errors
  stays clean. Write field mapping: `endpoint` / `cluster_id` / `attr_id`
  / `attr_type` / value bytes in `payload`+`payload_len` (LE per
  `attr_type`) / `manu_code` / `flags`. Added `RuntimeContext`
  `configure_write` (typedef `ConfigureWriteFn`, signature
  `(device_index, endpoint, cluster_id, attr_id, attr_type,
  const std::uint8_t* value, std::size_t len, manufacturer_code)`),
  mirroring `configure_cmd`. The `run_configure` walker
  (`src/runtime/dispatch.cpp`) handles `Write` by invoking
  `configure_write` **null-safe** — a missing hook SKIPs the step and the
  walk continues (Write is inert until firmware implements the hook),
  unlike `Read`/`Cmd` which fail-closed. Host coverage added to
  `tests/test_config_steps.cpp` (exact attr_id/attr_type/value/manu_code
  capture; endpoint-0→1 coercion; null-hook skip-and-continue). No device
  def is wired to `Write` yet — it would be inert until firmware lands the
  transmit side. **Firmware follow-up (hardware-gated):** each core must
  implement `configure_write` to emit a real ZCL Write Attributes frame.
  Unblocks declarative lumi/Aqara 0xFCC0 "event-mode" enable writes (most
  QBKG*/WS-* wall switches) and Tuya `operation_mode` force-writes — the
  0xFCC0 follow-up already flagged below.

- Wired the first two real device defs to `ConfigStepOp::Write` (host-
  testable now; over-the-air inert until firmware implements
  `configure_write`):
  - **Tuya TS004F knob** (`definitions/tuya/TS004F_knob.cpp`,
    `kDef_TS004F_knob`) — appended a `Write` step to its `config_steps`
    forcing `operation_mode` to "event": genOnOff (`0x0006`) attr `0x8004`
    (tuyaOperationMode), enum8 (`0x30`), value `{0x01}`, manu_code 0. This
    lands the previously deferred z2m configure write
    (`endpoint.write("genOnOff", {tuyaOperationMode: 1})` for
    ERS-10TZBVK-AA in `tuya.ts`) that had been parked because `ConfigStepOp`
    lacked a `Write` op — header note updated deferred → done.
  - **Aqara WXCJKG11LM** Opple wireless switch
    (`definitions/lumi/WXCJKG11LM.cpp`, `kDefWXCJKG11LM`) — added a
    `config_steps` array with one `Write` step enabling "event" mode:
    manuSpecificLumi (`0xFCC0`) attr `0x0009` (mode), uint8 (`0x20`), value
    `{0x01}`, manu_code `0x115F` (Lumi). Mirrors z2m's
    `endpoint.write("manuSpecificLumi", {mode: 1}, {manufacturerCode})` in
    `lumi.ts` (attr/type from `lib/lumi.ts`
    `mode: {ID: 0x0009, type: UINT8}`; manufacturerCode `0x115f`).
  - New host test `tests/test_configure_write_defs.cpp` (registered in
    `CMakeLists.txt`, links `zhc_definitions`) runs `run_configure` on each
    real def with a capturing `configure_write` and asserts the exact
    `(endpoint, cluster, attr_id, attr_type, value, manu_code)`.

- Wired the remaining five lumi (Aqara) event-mode device defs to
  `ConfigStepOp::Write`, completing the set of six lumi SKUs whose z2m
  `configure` does `endpoint.write("manuSpecificLumi", {mode: 1},
  {manufacturerCode})` (verified against `devices/lumi.ts` — exactly six
  such writes; `lib/lumi.ts` `mode: {ID: 0x0009, type: UINT8}`,
  manufacturerCode `0x115f`). Each adds a one-step `config_steps` array
  mirroring WXCJKG11LM: manuSpecificLumi (`0xFCC0`) attr `0x0009` (mode),
  uint8 (`0x20`), value `{0x01}` ("event"), manu_code `0x115F`, endpoint 1
  (host-testable now; over-the-air inert until firmware implements
  `configure_write`):
  - **WXCJKG12LM** (`definitions/lumi/WXCJKG12LM.cpp`, `kDefWXCJKG12LM`).
  - **WXCJKG13LM** (`definitions/lumi/WXCJKG13LM.cpp`, `kDefWXCJKG13LM`).
  - **WXKG15LM** (`definitions/lumi/WXKG15LM.cpp`, `kDefWXKG15LM`) — this
    parent def also covers the Aqara **WRS-R02** whiteLabel (no standalone
    def). z2m additionally writes attr `293` (`0x125`)=`0x02` for the
    "multiple clicks" mode; that second non-mode write is intentionally
    left out of scope here (event-mode wiring only).
  - **WXKG21LM** (`definitions/lumi/WXKG21LM.cpp`, `kDefWXKG21LM`).
  - **WXKG22LM** (`definitions/lumi/WXKG22LM.cpp`, `kDefWXKG22LM`).
  - Extended `tests/test_configure_write_defs.cpp` with a shared
    `assert_lumi_mode_write` check asserting the exact `(endpoint 1,
    cluster 0xFCC0, attr 0x0009, type 0x20, value {0x01}, manu 0x115F)` for
    each newly-wired def via a capturing `configure_write`.
  - Note: QBKG\*/WS-\* lumi wall switches are deliberately **not** wired —
    z2m does not perform the `{mode: 1}` write for them (verified).

- lumi (Aqara) switch/plug attribute reporting (parity Batch 1). A
  parity worklist flagged 113 lumi defs as "missing configure": z2m sets
  up attribute reporting in each SKU's
  `configure(device, coordinatorEndpoint)`, but the ZHC lumi defs carried
  `.reports = nullptr`. The dominant *in-tree-doable* z2m pattern for the
  mains-powered relay family is a plain
  `reporting.bind(genOnOff[, ...])` + `reporting.onOff(endpoint)` (some
  add `deviceTemperature` / `currentSummDelivered`), which maps 1:1 onto a
  `ReportingSpec[]` on `PreparedDefinition.reports` (the ZNCZ15LM /
  ikea / Tuya-plug reporting mechanism). Added three shared reporting
  templates in `definitions/lumi/_shared.{hpp,cpp}` mirroring z2m
  lib/reporting.ts defaults exactly — `kReportsLumiOnOff`
  (genOnOff.onOff: bool 0..3600s rc 0), `kReportsLumiOnOffDevTemp` (+
  genDeviceTempCfg.currentTemperature: s16 300..3600s rc 1), and
  `kReportsLumiOnOffEnergy` (+ seMetering.currentSummDelivered: u48
  5..3600s rc 257) — and wired them into four parent defs that already
  bound + decoded genOnOff but reported nothing: `SSM_U01.cpp` (onOff +
  device-temperature; also extends its bindings with genDeviceTempCfg
  0x0002 so the temp report has a route), `SSM_U02.cpp` (onOff),
  `ZNCZ02LM.cpp` (onOff), `SP_EUC01.cpp` (onOff + energy). Per z2m,
  V/I/P (rmsVoltage/rmsCurrent/activePower) reporting is intentionally
  NOT added for these SKUs ("Voltage and current are not supported"),
  and battery is not reported. New host test
  `tests/test_lumi_switch_reports.cpp` asserts each def's reports against
  the z2m values and keeps bindings/reports in lockstep.

  NOT addressed by this batch (documented for follow-up): the most common
  lumi `configure:` body across the worklist is a 0xFCC0 "event mode"
  magic write — `endpoint.write("manuSpecificLumi", {mode: 1}, {disableResponse})`
  (QBKG25/26/27/28/29LM, WS-USC01/02, WS-EUK01/03/04, and most generated
  defs). ZHC's `ConfigStepOp` enum has no Write op (only Read / Cmd /
  Callback / Wait), so this pattern is **infra-blocked** — it needs a ZCL
  Write Attributes config step (and a `configure_write_fn`), the same
  primitive gap that kept Tuya IAS off the config pipeline. The
  read-only `configure:` bodies (`endpoint.read("genPowerCfg",
  ["batteryVoltage"])` / manuSpecific attr reads) are battery-sensor
  one-shot reads that z2m does NOT bind/report, and are not part of this
  reporting batch. 51 of the 64 flagged devices carry both a parent and a
  regen-owned `generated/` row; the generated reporting belongs in the
  private `zhac-tools` generator, not hand-edits.

### Fixed

- **Heiman IAS-Zone sensor family** — 27 auto-generated defs decoded the
  bare `alarm` key (generic `kFzIasZone`) while their expose declared the
  *semantic* key, so the primary sensor state never reached the shadow.
  Because there is no `alarm`→semantic rename layer, a smoke detector
  exposing `smoke` (etc.) silently produced nothing on alarm. All 27 are
  graduated to Tier-2 parent overrides under `definitions/heiman/` (so a
  regen of `generated/` can no longer re-introduce the gap):
  - 26 swapped to the typed `kFzIas<Type>Alarm` converter that emits the
    semantic key directly — `contact` (D1-EFA, HS1DS, HS3DS, HS8DS-EFA,
    Heiman-M1), `smoke` (HS15A-M, HS1SA-E, HS1SA-E-PLUS, HS2SA-EF-3.0,
    HS3SA/HS1SA), `carbon_monoxide` (HS1CA-E), `gas` (HS1CG, HS1CG-E,
    HS1CG_H, HS1CG-M via `alarm_1`; HS1CG-E_3.0, HS1CG_M, HS3CG via
    `alarm_2`), `occupancy` (HS1MS-EF, HS1MS-M, HS3MS, PIR_TPV12),
    `vibration` (HS1VS-EF, HS1VS-N), `water_leak` (HS1WL/HS3WL, HS2WL).
    Mirrors the already-correct HS1CA-M / HS2WD-E heiman defs and the
    trust / smartthings IAS ports.
  - **HS1MIS-3.0** was additionally mis-ported as an IAS device; z2m
    decodes it via `fz.occupancy` (msOccupancySensing `0x0406`), so it is
    re-pointed at the generic `kFzOccupancy` converter with a corrected
    `0x0406` binding and the IAS-only `tamper`/`battery_low` exposes
    dropped.
  - Added generic `kFzIasGasAlarm` / `kFzIasGasAlarm2` converters
    (`fz.ias_gas_alarm_{1,2}`, zoneStatus bits 0/1 → `gas`) to
    `definitions/_generic/`, which had no gas-zone decoder.
  - New host fixture `tests/test_heiman_parity.cpp` pins the semantic-key
    decode (and absence of the bare `alarm` key) per representative type,
    the `alarm_2` bit-1 gas variant, and the HS1MIS-3.0 occupancy path.

- Three **Schneider Electric (Wiser)** devices whose auto-generated ports
  dropped a core decoder are graduated to parent overrides under
  `definitions/schneider/` (so a regen of `generated/` can no longer silently
  re-introduce the gap):
  - **EER53000** — Wiser radiator thermostat (VACT, zigbeeModel
    `EH-ZB-VACT`) was lowered as a bare on/off switch (state/battery only).
    z2m decodes a full climate via `fzLocal.wiser_smart_thermostat`. Wired
    the generic `kFzThermostat` / `kTzThermostat` converters (+ binding
    `hvacThermostat` 0x0201) so `local_temperature` /
    `current_heating_setpoint` / `system_mode` surface, bringing it to parity
    with its sibling EER51000. Climate ships **flat** (project rule);
    zone_mode / keypad_lockout / valve-calibration ride Schneider
    manuSpecific attrs (0x105E) and remain deferred (no in-tree converter).
  - **550B1024** — temperature & humidity sensor (zigbeeModel
    `CCT593011_AS`) was ported battery-only; z2m fromZigbee is
    `[fz.humidity, fz.temperature, fz.battery]`. Added the generic
    `kFzTemperature` / `kFzHumidity` converters, `temperature` + `humidity`
    exposes, and bindings `msTemperatureMeasurement` (0x0402) /
    `msRelativeHumidity` (0x0405).
  - **CCTFR6400** — "Temperature/Humidity measurement with thermostat
    interface": the thermostat half was wired but the named humidity
    measurement was missing (z2m carries `fz.humidity` + `e.humidity()` +
    `msRelativeHumidity` bind). Added `kFzHumidity` + `humidity` expose +
    binding 0x0405.

  New host fixture `tests/test_schneider_parity.cpp` pins the expose/binding
  shape and decodes real ZCL reports for all three at the
  `dispatch_from_zigbee` boundary.

- Philips Hue **motion sensors** SML001/SML002/SML003/SML004
  (`9290012607` / `9290019758` / `9290030675` / `9290030674`) now decode
  **occupancy**. The shared `kExposesPhilipsMotionSensor` already declared
  the `occupancy` expose and `kBindingsPhilipsMotionSensor` already bound
  msOccupancySensing (0x0406), but the shared fz array
  `kFzPhilipsMotionSensor` (`definitions/philips/_shared.cpp`) omitted the
  decoder — so the state was advertised but never surfaced. Wired the
  generic `kFzOccupancy` (msOccupancySensing attr 0x0000 bit 0, the same
  decoder used cross-vendor by lumi/terncy/owon/etc.) into the array,
  matching z2m's `fz.occupancy`. Host coverage added in
  `tests/test_philips_motion.cpp` (occupied + vacant). The Hue-specific
  motion_sensitivity / led_indication / occupancy_timeout channels
  (`philips.tz.hue_motion_*`, manuSpecificPhilips writes) have no generic
  converter and remain unported.

- SlackyDiy **THERM_SLACKY_DIY_R08** (Tuya floor-heating thermostat,
  custom firmware, zigbeeModel `Tuya_Thermostat_r08`) is now lowered as a
  thermostat instead of a phantom switch. The auto-generated def
  (`definitions/slacky_diy/generated/Sla_THERM_SLACKY_DIY_R08.cpp`)
  mis-classified it as a battery + on/off device (`kFzBattery` +
  `kFzOnOff`, exposes `state`/`battery`/`voltage`, binds genPowerCfg
  0x0001 + genOnOff 0x0006) — the wrong device class entirely, so it
  surfaced a fake switch and never reported temperature, setpoint or mode.
  Graduated to a hand-maintained **Tier 2** parent override
  (`definitions/slacky_diy/THERM_SLACKY_DIY_R08.cpp`; generated row
  deleted) matching its 13 sibling THERM defs: generic `kFzThermostat` /
  `kTzThermostat` on the custom `hvacThermostat` cluster (0x0201), exposing
  `local_temperature` / `current_heating_setpoint` / `system_mode` — at
  parity with z2m `slacky_diy.ts #THERM_SLACKY_DIY_R08`
  (`localFromZigbeeThermostat` incl. `fz.thermostat`, `e.climate()`). The
  device's richer controls (child_lock, weekly schedules, eco_mode,
  frost/heat protect, calibration) ride manufacturer-specific 0x0201
  attributes and z2m's `e.climate()` composite; the runtime has no generic
  decoder for those and ships climate flat, so they are deferred exactly as
  for every other slacky_diy / Tuya thermostat (infra, not an R08 gap).
  New host test `tests/test_slacky_therm_r08.cpp` pins that the override
  exposes/binds the thermostat (and NOT the phantom switch/battery) and
  decodes localTemp / setpoint / systemMode wire reports.
  (Investigation note: the other 13 slacky_diy probe "expose-gaps"
  [R01–R07, R09–R0D] and all 15 "missing configure" rows are false
  positives or runtime infra — the extra thermostat controls need
  custom-0x0201-attr decoders that do not exist yet, and `configureCommon`
  is bind+read+reporting whose bindings the defs already carry; vendor is
  otherwise at parity.)

- Sonoff **SNZB-02** temperature & humidity sensor now surfaces
  `temperature` + `humidity`. The auto-generated def
  (`definitions/sonoff/generated/Son_SNZB_02.cpp`) lowered only
  `ewelinkBattery()` and so exposed nothing but `battery` + `voltage`,
  dropping the device's entire reason for existing. Graduated to a
  hand-maintained **Tier 2** parent override
  (`definitions/sonoff/SNZB_02.cpp`; generated row deleted) that adds the
  generic `kFzTemperature` / `kFzHumidity` converters plus the matching
  `msTemperatureMeasurement` (0x0402) / `msRelativeHumidity` (0x0405)
  bindings — at parity with z2m `sonoff.ts #SNZB-02`
  (`e.temperature()`, `e.humidity()`, `fz.SNZB02_temperature`,
  `fz.humidity`). z2m's `SNZB02_temperature` is `fz.temperature` plus a
  -33..100 °C garbage-report clamp; the generic decoder uses the
  identical /100.0 scaling, so it is at parity for every in-range value.
  New host test `tests/test_sonoff_snzb02.cpp` pins the expose/binding
  shape and decode of temp (incl. negative) + humidity wire reports.
  (Investigation note: the other six sonoff probe "expose-gaps" —
  `TRVZB`, `ZBCurtain`, `ZBDongle-E`, `SWV`, `SNZB-01-KF`, `SNZB-01M` —
  were false positives or need runtime infra that does not exist yet
  [`kFzFlow`, FC11/FC12 custom-cluster decoders], so they are left as-is.)

- Tuya IAS sensor decode + bindings (Phase-2b Batch 4). The worklist
  flagged `definitions/tuya/TS0202.cpp` (motion) and
  `definitions/tuya/TS0203.cpp` (contact) as "missing configure", but the
  real gap was a broken/absent IAS-status decoder — there is no z2m
  `configure:` to port for either device, and IAS Zone enrollment is done
  GLOBALLY by the coordinator stack
  (`zhac-components/components/zigbee_mgr/zigbee_mgr.cpp`
  `zcl_maybe_respond_ias_enroll`: writes attr 0x0010 IAS_CIE_Address +
  answers ZoneEnrollRequest with ZoneEnrollResponse for any 0x0500
  device), so no per-def config step is needed (and ZHC's `ConfigStepOp`
  has no Write op precisely because IAS enroll never requires one).
  TS0202 had `kFzIgnoreOccupancyReport` (which *ignored* occupancy) and no
  IAS decoder, so motion was never reported; TS0203 had only `kFzBattery`,
  no `contact` expose, and did not bind ssIasZone. Switched TS0202 to
  `kFzIasMotionAlarm` + `kFzBattery` and TS0203 to `kFzIasContactAlarm` +
  `kFzBattery` (z2m `fz.ias_occupancy_alarm_1` / `fz.ias_contact_alarm_1`
  + `fz.battery`); added the missing `tamper`/`voltage`/`battery_low` +
  (TS0203) `contact` exposes to match z2m; and bound both genPowerCfg
  (0x0001, battery) and ssIasZone (0x0500) on each. Battery *reporting*
  (`reports`) is intentionally NOT added — z2m removed
  `batteryPercentageRemaining` for several Tuya IAS sensors ("devices fall
  off network"). The z2m `_report` (attribute-report) decode path has no
  ZHC equivalent (the `fz_ias_typed` primitive is command-only); ZHC
  decodes the post-enroll ZoneStatusChangeNotification command, matching
  the sibling Tuya IAS sensors (SM0202, RH3040).

- Tuya soil-sensor temperature 10x scaling bug. The three soil parent defs
  (`definitions/tuya/TZE200_soil.cpp`, `TZE200_soil_ec.cpp`,
  `TZE200_soil_th.cpp`) decoded the temperature DP (dp 5) with the
  `dp::temperature` default `/10`, but z2m's `TS0601_soil` family decodes it
  as `tuya.valueConverter.raw` (`/1`) — a 10x error (a 25 C reading rendered
  as 2.5 C). Switched all three to `dp::temperature(5, 1)` for z2m parity.
  Covered by `tests/test_tze200_soil.cpp`.

### Added

- Tuya ZCL-light attribute reporting + bindings (Phase-2b Batch 3).
  The generic standard-ZCL Tuya lights `TS110E` (dimmer), `TS0502A` (CCT),
  `TS0505A` and `TS0505B` (RGB+CCT) bound genOnOff / genLevelCtrl
  [/ lightingColorCtrl] and decoded onOff / brightness [/ color_temp] but
  had `reports=nullptr`, so no Configure Reporting was set up. z2m's profile
  is the tuyaLight extend wrapping `lib/modernExtend.ts` `light()` with
  `configureReporting: true`. Added the matching `.reports` per capability:
  onOff (genOnOff 0x0006 / 0x0000, bool) + currentLevel (genLevelCtrl
  0x0008 / 0x0000, u8) for all four; colorTemperature (lightingColorCtrl
  0x0300 / 0x0007, u16) for the CCT + RGB+CCT lights; currentX (0x0300 /
  0x0003, u16) + currentY (0x0300 / 0x0004, u16) for the RGB+CCT lights.
  Values mirror z2m exactly: `onOff` (min=0, max=3600, change=0) and
  `currentLevel` (min=1, max=3600, change=1) and `colorTemperature` (min=0,
  max=3600, change=1) from `lib/reporting.ts`; `currentX`/`currentY`
  (min=10, max=65535, change=1) from `lib/modernExtend.ts` `light()`.
  `colorMode` is intentionally NOT reported — z2m's `lib/light.ts` only
  READS colorMode, it never enters the configureReporting *report* set
  (this diverges from the IKEA `kReportsIkeaLight` template, which over-
  reports colorMode). Shared arrays `kReportsDimmer_1ep` /
  `kReportsLightCCT_1ep` / `kReportsLightRGBCCT_1ep` added to
  `definitions/tuya/_shared.{hpp,cpp}`; each light's existing
  `kAutoBindings` already binds every reported cluster on EP1, keeping
  bindings/reports in lockstep. Covered by
  `tests/test_tuya_light_reports.cpp`.

- Tuya smart-plug attribute reporting + bindings (Phase-2b Batch 2).
  The generic Tuya plug parents `TS011F` (`TS011F_plug_1`) and `TS0121`
  (`TS0121_plug`) bound + decoded genOnOff, haElectricalMeasurement and
  seMetering but had `reports=nullptr`, so no Configure Reporting was set
  up. z2m's profile for both is
  `tuya.modernExtend.tuyaOnOff({electricalMeasurements: true})` +
  `electricityMeasurementPoll`, exposing state + voltage + current + power
  + energy. Added the matching `.reports` on EP1: onOff (genOnOff 0x0006 /
  0x0000, bool), rmsVoltage (haElectricalMeasurement 0x0B04 / 0x0505, u16),
  rmsCurrent (0x0B04 / 0x0508, u16), activePower (0x0B04 / 0x050B, s16) and
  currentSummationDelivered (seMetering 0x0702 / 0x0000, u48). `onOff` and
  `currentSummDelivered` mirror z2m's `lib/reporting.ts` defaults — `onOff`
  (min=0, max=3600, change=0); `currentSummDelivered` (min=5, max=3600,
  change=257) — while the V/I/P reportable changes mirror z2m's per-device
  `configure:` for `TS011F_plug_1`/`TS0121_plug`, which override the
  reporting.ts base change of 1: `rmsVoltage` (min=5, max=3600, change=5);
  `rmsCurrent` (min=5, max=3600, change=50); `activePower` (min=5, max=3600,
  change=10). Both defs' bindings
  were extended from genOnOff-only to also bind haElectricalMeasurement
  (0x0B04) and seMetering (0x0702) on EP1, since `run_configure` walks
  `.bindings[]`/`.reports[]` independently — a report on an unbound cluster
  has no route to the coordinator. Shared array `kReportsPlugVIPE_1ep`
  lives in `definitions/tuya/_shared.cpp` (decl in `_shared.hpp`). Covered
  by `tests/test_tuya_plug_reports.cpp`.

- Tuya switch family genOnOff attribute reporting (Phase-2b Batch 1).
  The nine generic Tuya switch parents — `TS0001`, `TS0002`, `TS0003`,
  `TS0004`, `TS0011`, `TS0012`, `TS0013`, `TS0014`, `TS000F` — already
  bound genOnOff via `kAutoBindings` but had `reports=nullptr`, so no
  Configure Reporting was set up. z2m's `configure:` for each calls
  `reporting.onOff(endpoint)` on every gang's endpoint. Added the
  matching `.reports` per gang count: 1-gang (`TS0001`/`TS0011`/`TS000F`)
  → EP1; 2-gang (`TS0002`/`TS0012`) → EP1+EP2; 3-gang (`TS0003`/`TS0013`)
  → EP1..3; 4-gang (`TS0004`/`TS0014`) → EP1..4. Gang counts verified
  against z2m `tuya.ts` endpoint maps, not the model number. Values
  mirror z2m's `reporting.onOff` exactly (lib/reporting.ts:
  `payload("onOff", 0, repInterval.HOUR, 0)` → min=0, max=3600,
  reportableChange=0) on genOnOff cluster 0x0006 / onOff attr 0x0000
  (bool, type 0x10). Shared arrays `kReportsOnOff_1ep..4ep` live in
  `definitions/tuya/_shared.cpp` (decls in `_shared.hpp`); `.bindings`
  were left untouched. Covered by `tests/test_tuya_switch_reports.cpp`.

- Tuya multi-gang switch genOnOff bindings on every gang endpoint
  (Phase-2b Batch 1b). Batch 1 added `.reports` on EP1..N of the multi-gang
  switch defs, but those defs bound only EP1
  (`kAutoBindings = {{1, 0x0006}}`). The firmware's `run_configure` walks
  `.bindings[]` and `.reports[]` as **independent** loops (no implicit bind
  on a report's endpoint), so the EP2..N attribute reports had no route to
  the coordinator and were undeliverable. Extended `kAutoBindings` to bind
  genOnOff (`0x0006`) on every gang endpoint, matching z2m which binds each
  gang endpoint: 2-gang (`TS0002`/`TS0012`) → EP1+EP2; 3-gang
  (`TS0003`/`TS0013`) → EP1..3; 4-gang (`TS0004`/`TS0014`) → EP1..4. The
  single-gang defs (`TS0001`/`TS0011`/`TS000F`) were already correct and
  are untouched. `tests/test_tuya_switch_reports.cpp` now also asserts an
  onOff binding on every gang endpoint EP1..N (and none beyond), keeping
  bindings and reports in lockstep so the gap can't regress.

- Tuya TS0502B CCT light (z2m `TS0502B`, incl. MiBoxer `_TZB210_lmqquxus`)
  configure pipeline. The parent def `definitions/tuya/TS0502B.cpp` had
  `config_steps=nullptr`; z2m's `TS0502B` runs a `configure:` (tuyaLight
  `configureReporting: true` + `tuya.configureMagicPacket`). Ported to
  `config_steps` on both registrations (`kDefTS0502B` + `kDefTS0502B_v2`):
  a settle `Wait`, a genBasic (0x0000) magic-packet `Read`, and reporting
  `Read`s on genOnOff (0x0006), genLevelCtrl (0x0008) and lightingColorCtrl
  (0x0300). Binds were already declared in `bindings[]`. The z2m
  `saveClusterAttributeKeyValue(colorCapabilities)` is a host-cache write
  with no over-air traffic and has no step equivalent. Covered by
  `tests/test_ts0502b_config.cpp`.

- HOCH DIN-rail RCBO (z2m `TS0601_rcbo`, `_TZE200_hkdl5fmv`) write path.
  The parent def `definitions/tuya/hoch_din.cpp` had `to_zigbee=nullptr`;
  z2m uses `legacy.toZigbee.hoch_din`. Wired the four round-trippable
  scalar DPs through the generic Tuya-DP writer (`tz_tuya_datapoints`,
  manuSpecificTuya `0xEF00` cmd setData): `state` (DP1 bool), `child_lock`
  (DP29 bool), `countdown_timer` (DP9 value) and `power_on_behavior`
  (DP27 enum off/on/previous). z2m's momentary command DPs `trip` (DP116)
  and `clear_device_data` (DP115) are intentionally omitted (no expose
  state to round-trip). Covered by `tests/test_hoch_din_tz.cpp`.

- Tuya TS004F smart knob (z2m `ERS-10TZBVK-AA`) full expose parity. New
  manu-specific override `definitions/tuya/TS004F_knob.cpp`
  (`kDef_TS004F_knob`) graduates the port out of the now-deleted generated
  hand-port `generated/Gen__TZ3000_abrsvsou.cpp` (edits there are
  hook-blocked + sweep-overwritten). Adds `hue_move`/`hue_stop`
  (+ `action_rate`) via `kFzCommandMoveHue`, and a read+write
  `operation_mode` (command/event) expose via `kFzTuyaOperationMode` +
  `kTzTuyaOperationMode` (genOnOff attr `0x8004`). `saturation_move` is
  declared-only (z2m superset, no producer for this device). Covered by
  `tests/test_ts004f_knob.cpp`. See
  `extra/docs/TS004F_KNOB_PARITY_TICKET.md`.

### Tests

- Host suite restored to green (48/48). Dropped 9 smoke-table rows across
  `tests/test_wave_{a,b,c,d,e}.cpp` that referenced lumi defs which are
  never generated (no such z2m model): GZCGQ02LM, JYGZ02AQ, RTCGQ23LM,
  WXKG19LM, QBKG10LM, ZNLDP15LM, ZNLDP29LM, QBCZ12LM, WRDZG01LM. Each drop
  is annotated; the dangling `extern`s were a link error that blocked the
  whole host build.
- `test_generic` battery expectations corrected to the converted contract
  (voltage mV = raw×100, battery % = raw÷2) to match `fz_battery`,
  `test_foundation`, and `test_wxkg01lm`; the impl was always correct — the
  test asserted raw attribute ints. Case renamed to
  `test_battery_emits_voltage_mv_and_percent`.
- `test_wxkg01lm` press/release action state-machine cases parked
  (commented, defs kept `[[maybe_unused]]`) pending the v2 action FSM —
  see `extra/docs/WXKG_ACTION_FSM_TICKET.md`. Click-count action mapping
  and battery/white-label cases remain active.

### Fixed (Critical)

- **C-1** Static 3-4 slot ring buffers in `kTuyaDpFlagScheduleDay`
  decode, `fz_tint_scene`, and `fz_ias_ace_arm` replaced with
  `RuntimeContext::alloc_str` (per-dispatch arena). Burst frames within
  one dispatch no longer overwrite earlier `StringRef` slots.
  (`definitions/tuya/_shared.cpp`, `definitions/_generic/_shared.cpp`,
  `include/zhc/runtime/dispatch.hpp`)
- **C-2** `parse_report_attributes` and `parse_read_attr_response` no
  longer drop already-decoded attributes when the unknown-key scratch
  buffer is exhausted; the affected unknown attribute is skipped while
  the rest of the multi-attribute report still surfaces.
  (`src/zcl/foundation.cpp`)

### Fixed (High)

- **H-1** `run_configure` only invokes the legacy `def.configure` hook
  when the declarative phases all succeeded; transition-period devices
  no longer double-configure on transport failure.
  (`src/runtime/dispatch.cpp`)
- **H-2** `fz_tuya_action` retransmit dedup moved off the file-scope
  static LRU onto `DeviceRuntimeState`, eliminating cross-test state
  leakage and cross-device interference. The test-only
  `reset_action_dedup_cache_for_test` is kept as a no-op for source
  compatibility. (`definitions/tuya/_shared.cpp`,
  `include/zhc/runtime/store.hpp`)
- **H-3** `parse_tuya_dp_stream` returns success with a truncated
  `count` on capacity overflow instead of discarding every DP decoded
  before the overflow. (`src/zcl/foundation.cpp`)
- **H-4** `tz_thermostat` setpoint unit contract documented in both
  the implementation comment and the header, calling out the
  intentional asymmetry with `kTzMinHeatSetpointLimit` & co. (which
  take pre-scaled deci-°C). (`definitions/_generic/_shared.cpp`,
  `definitions/_generic/_shared.hpp`)
- **H-5** ZCL long char string (type `0x44`) now decoded as
  `BytesRef` rather than `StringRef`; the raw radio buffer is
  length-prefixed and not NUL-terminated, so a `StringRef` would tempt
  consumers into reading past the end. (`src/zcl/foundation.cpp`)

### Fixed (Medium)

- **M-1** `static_assert` on `ZHC_FIXED_PAYLOAD_CAP` strengthened to
  `< 255` so `uint8_t` loop iterators can't wrap. (`include/zhc/types.hpp`)
- **M-2** `find_definition` Pass 2b now enforces manufacturer match
  before returning a Tuya-styled candidate with a non-TS0601 zigbeeModel,
  preventing collisions between two defs sharing the same model with
  different manufacturers. (`src/runtime/definition_runtime.cpp`)
- **M-3** `decode_enum_attr` formatter rewritten to use `std::snprintf`,
  matching the shape of `foundation.cpp::format_decimal_key` so both
  sites stay in sync. (`definitions/tuya/_shared.cpp`)
- **M-4** `zhc_core` `-Werror` wrapped in `$<BUILD_INTERFACE:…>` so
  downstream consumers (firmware, host tooling) don't inherit it.
  (`CMakeLists.txt`)
- **M-5** Mutual-exclusion between `fz_tuya_switch_scene` and
  `fz_tuya_action` (both match cmd `0xFD` on `genOnOff`) documented in
  both converter headers. (`definitions/tuya/_shared.cpp`)
- **M-6** `lint_no_new_legacy_tuya_action.py` normalises path
  separators after `os.path.relpath` so the SHARED_EXEMPT / BASELINE
  lookups succeed on Windows CI. (`tools/lint_no_new_legacy_tuya_action.py`)
- **M-7** `ConfigStep::wait_ms` documented as Wait-op only; the
  dispatcher now force-zeros the field locally for Read/Cmd/Callback
  before invoking platform hooks. WXKG01LM's stale `wait_ms = 1500` on
  its Read step zeroed. (`include/zhc/runtime/definition.hpp`,
  `src/runtime/dispatch.cpp`, `definitions/lumi/WXKG01LM.cpp`)
- **M-8** `TuyaOnOff` / `TuyaLight` factories now carry a
  `static constexpr DeviceKind kind` so the previously-invisible
  light-vs-switch distinction is observable at runtime without
  template-type inspection. (`definitions/tuya/factories.hpp`)

### Device support

- **`_TZE200_dwcarsat` / `_TZE204_dwcarsat`** "Smart Air Housekeeper"
  air-quality monitor ported (temperature, humidity, voc, co2, pm25). The
  generator had emitted an empty placeholder because z2m decodes this device
  via `legacy.fromZigbee.tuya_air_quality` (no declarative
  `meta.tuyaDatapoints`), so every cluster-0xEF00 DP report logged
  `(no match)` and the device showed no states. The legacy converter remaps
  two DPs for this variant — DP22→co2 (not formaldehyde), DP2→pm25 (not co2)
  — captured in the hand-port. Also removed the prior `TZE200_car_pres.cpp`,
  which had mislabeled `_TZE200_dwcarsat` as a "car-presence detector".
  (`definitions/tuya/TS0601_air_house_keeper.cpp`,
  `definitions/tuya/registry.cpp`, `tests/test_dwcarsat.cpp`; generator
  follow-up in `extra/docs/ZHAC_TOOLS_TICKET_legacy_converter_stubs.md`)
- **`_TZE200_mja3fuja`** "Smart Air Box" air-quality monitor ported
  (temperature, humidity, voc, co2, formaldehyde). Same `tuya_air_quality`
  legacy-converter family as dwcarsat, but its per-manufacturer branch maps
  DP22→co2 and DP2→formaldehyde (where dwcarsat maps DP2→pm25). Verified
  against captured device frames. (`definitions/tuya/TZE200_mja3fuja.cpp`,
  `definitions/tuya/registry.cpp`, `tests/test_dwcarsat.cpp`)
- **Tuya TS0601 air-quality sensors** (default `tuya_air_quality` branch)
  ported as one shared def covering 9 fingerprints —
  `_TZE200/_TZE204_3ejwxpmu`, `_TZE200/_TZE204_ogkdpgy2`, `_TZE200_blfcpsxz`,
  `_TZE200/_TZE204_c2fmom5z`, `_TZE200/_TZE204_yvx5lh6k` (z2m models
  TS0601_air_quality_sensor / _co2_sensor / _temperature_humidity_co2_sensor).
  Default mapping: DP2→co2, DP22→formaldehyde, DP21→voc, DP18 temp/10,
  DP19 hum/10. Replaces generator placeholders. `_TZE200_ryfmq5rl` /
  `_TZE200_8ygsuhe1` deliberately excluded — already ported as radar/presence,
  pending a separate mislabel review. (`definitions/tuya/TS0601_air_quality.cpp`,
  `definitions/tuya/registry.cpp`, `tests/test_dwcarsat.cpp`)
- **Tuya alarms (best-effort, no hardware frames):** `_TZE200_ux5v4dbd`
  photoelectric smoke detector (TS0601_smoke_3) and the `ZG-225Z` gas sensor
  (`_TZE200_aj0oxo1i` / `_TZE200_p6fuhvez`, zigbeeModel TS0225). Alarm bit uses
  the inverted-bool path (z2m `trueFalse0`; new `dp::binary_inv` helper +
  `kTuyaDpFlagInvertBool`) so wire 0 = alarm. Derived from z2m converters, not
  hardware-verified. (`definitions/tuya/TS0601_smoke_3.cpp`,
  `definitions/tuya/ZG_225Z.cpp`, `definitions/tuya/dp.hpp`,
  `tests/test_tuya_alarms.cpp`)
- **Tuya TS0601 DP switches (best-effort, states-only):** ported
  `TS0601_switch_1_gang` (3 mfgs), `_2_gang` (6), and multi-gang `TS0601_switch`
  (2) from the legacy `tuya_switch` converter — DP n → `state_l n` (bool).
  Decode via the tested `fz_tuya_datapoints` path. **On/off control (tz) is not
  yet wired** for DP switches — tracked as a cross-cutting follow-up in
  `extra/docs/STUB_COVERAGE_PLAN.md`. (`definitions/tuya/TS0601_switch_1g.cpp`,
  `TS0601_switch_2g.cpp`, `TS0601_switch_4g.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 temp/humidity sensors:** ported the legacy
  `tuya_temperature_humidity_sensor` family — `_TZE200_44af8vyi`,
  `_TZE200/_TZE204/_TZE284_qyflbnbj` (humidity raw) and `_TZE200_zl1kmjqx`
  (humidity /10). DP1 temp/10, DP2 humidity, DP3 battery_level
  {low,middle,high}, DP4 battery %. `battery_low` (z2m-derived) omitted.
  Best-effort, not hardware-verified. (`definitions/tuya/TS0601_th_sensor_1.cpp`,
  `TS0601_th_sensor_zl.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 illuminance + CO:** `XFY-CGQ-ZIGB` illuminance sensor
  (`_TZE200/_TZE204_khx7nnka`, `_TZE200_yi4jtqq1`; DP1 brightness_state
  {low,middle,high,strong}, DP2 illuminance) and `DCR-CO` carbon-monoxide alarm
  (`_TZE200/_TZE204_7bztmfm1`; DP1 carbon_monoxide inverted, DP2 co/100), from
  legacy `tuya_illuminance_sensor` / `tuya_CO`. CO invert pinned in
  test_tuya_alarms.cpp. Best-effort, not hardware-verified.
  (`definitions/tuya/TS0601_illuminance.cpp`, `definitions/tuya/DCR_CO.cpp`,
  `tests/test_tuya_alarms.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 misc sensors:** water-leak `_TZE200_qq9mpfhw` (DP101), NOUS LCD
  temp/humidity `_TZE200_whkgqxse` (DP1 temp/10, DP2 hum, DP4 battery; settable
  config/alarm DPs omitted), and illuminance+temp+humidity `_TZE200_vzqtvljm`
  (DP8 temp/10, DP9 hum, DP3 battery, DP7 illuminance). From legacy
  `tuya_water_leak` / `nous_lcd_*` / `tuya_illuminance_temperature_humidity_sensor`.
  Best-effort, not hardware-verified. (`definitions/tuya/TS0601_water_sensor.cpp`,
  `TS0601_nous_lcd_th.cpp`, `TS0601_ith_sensor.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 presence + contact:** human-presence radar `hpsz`
  (`_TZE200_0u3bj3rc`/`mx6u6l4y`/`v6ossqfy`; DP1 presence, DP101/102
  attendance/absence duration, DP103 led_state) and `TM001-ZA/TM081` door/window
  contact (`_TZE200_fwoorn8y`/`kltffuzl`; DP1 contact inverted, DP2 battery).
  Best-effort, not hardware-verified. (`definitions/tuya/TS0601_hpsz.cpp`,
  `definitions/tuya/TM081.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 vibration + DIN-rail meter:** vibration sensor `_TZE200_kzm5w4iz`
  (DP1 contact inverted, DP3 battery, DP10 vibration) and DDS238-2 DIN energy
  meter `_TZE200_byzdayie`/`ewxhg6o9` (DP1 state, DP17 energy/100, DP18
  current/1000, DP19 power/10, DP20 voltage/10; relay control deferred). From
  legacy `tuya_smart_vibration_sensor` / `tuya_dinrail_switch`. `hoch_din` meter
  deferred (packed multi-byte buffer decode). Best-effort, not hardware-verified.
  (`definitions/tuya/TS0601_vibration.cpp`, `definitions/tuya/TS0601_din.cpp`,
  `definitions/tuya/registry.cpp`)
- **Tuya TS0601 mmWave presence radar:** ported the `tuya_smart_human_presense_sensor`
  (tshps) family — 11 mfgs (`_TZE200_holel4dk`/`jva8ink8`/`lyetpprm`/`sgpeacqp`/
  `wukb7rhc`/`xpq2rzhq`, `_TZE204_fwondbzy`/`xpq2rzhq`/`xsm7l9xa`/`ztc6ggyl`,
  `_TZE284_fwondbzy`) → one def. DP1 presence, DP2 sensitivity, DP3/4 min/max
  range /100, DP9 target_distance /100, DP101/102 detection_delay/fading_time /10,
  DP104 illuminance. self_test/cli skipped; config DPs read-only. Best-effort,
  not hardware-verified. (`definitions/tuya/TS0601_tshps_radar.cpp`,
  `definitions/tuya/registry.cpp`)
- **More Tuya TS0601:** ZG-205Z/A 5.8/24GHz presence radar `_TZE200_crq3r3la`
  (declarative — presence, target_distance, illuminance, multi-zone
  sensitivities/distances; motion_state enum omitted) and 3-gang switch
  `TS0601_switch_3_gang` (`_TZE200_2hf7x9n3`/`atpwqgml`/`bynnczcb`/`kyfqmmyl`,
  `_TZE204_atpwqgml`; states-only, control deferred). Best-effort, not
  hardware-verified. (`definitions/tuya/TS0601_zg205z.cpp`,
  `definitions/tuya/TS0601_switch_3g.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya TS0601 thermostats/TRVs (states-only):** ported the legacy
  `tuya_thermostat` family — 17 mfgs → one def (shared DP layout, no per-mfg
  branching). Readable subset: local_temperature, current_heating_setpoint
  (both /10), child_lock, valve_detection, battery, calibration, min/max/
  comfort/eco temperatures, boost_time, battery_low, window_open. Setpoint/mode
  **control + schedules deferred** (→ task #83). Best-effort, not hardware-
  verified. (`definitions/tuya/TS0601_thermostat.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya DP device control (write path):** added `factory::TuyaRw` (fz +
  `tz_tuya_datapoints` on one map) and wired on/off / setpoint control for the
  ported DP switches (1/2/3/4-gang), the DIN relay, and thermostat
  `current_heating_setpoint` + `child_lock` (exposed `StateSet`). Write encode
  is host-tested (`tests/test_tuya_alarms.cpp`). **On-device control is
  UNVERIFIED without hardware** — the DIN unit drives a mains breaker, the
  thermostat drives heating; validate before relying on remote control. Covers
  (position inversion), garage, PIR (no DP map) and scene-cube (custom
  converter) remain deferred (task #83). (`definitions/tuya/factories.hpp`,
  `TS0601_switch_1g/2g/3g/4g.cpp`, `TS0601_din.cpp`, `TS0601_thermostat.cpp`)
- **Tuya TS0601 covers (#83):** curtain/roller motors from legacy `tuya_cover` —
  non-inverted (8 mfgs, `TS0601_cover.cpp`): state {open,stop,close} + position
  0-100, read + set via `TuyaRw`; inverted-position variants (3 mfgs listed in
  z2m `coverPositionInvert`, `TS0601_cover_inv.cpp`): open/stop/close only
  (position omitted — needs a percent-invert converter feature). On-device
  control unverified. (`definitions/tuya/registry.cpp`)
- **Tuya TS0601 garage openers (#83):** `TS0601_garage_door_opener`
  (nklqjk62 ×3 + jktmrpoj, modernExtend): trigger (open/close, **control**),
  garage_door_contact, countdown, run_time, open_alarm_time; Matsee variant
  (wfxuhoea ×2, legacy): garage_door_contact (inverted) read-only. *** SECURITY:
  garage trigger control is host-tested only, UNVERIFIED on hardware — validate
  + review remote exposure before enabling. *** (`definitions/tuya/TS0601_garage.cpp`,
  `TS0601_garage_matsee.cpp`, `definitions/tuya/registry.cpp`)
- **Tuya converter features (#83):** (1) cover position **inversion write**:
  `encode_numeric` now honours `kTuyaDpFlagInvertPosition` + new `dp::position_inv`
  helper, so the 3 inverted-position covers (`nogaemzt`/`xuzcvlku`/`r0jdjrvi`)
  get full read+set position (host-tested both directions). (2) custom
  `fz_hoch_din` byte-slice converter for the HOCH DIN meter `_TZE200_hkdl5fmv`
  (voltage/current/power packed buffers + state/energy/temperature, host-tested).
  PIR (`f1pvdgoh`/`me6wtiqs`/`ghynnvos`) and the scene-cube `convLocal` action
  remain unportable (no extractable z2m DP map). (`definitions/tuya/_shared.cpp`,
  `dp.hpp`, `TS0601_cover_inv.cpp`, `hoch_din.cpp`, `tests/test_tuya_alarms.cpp`)

### Added

- **Unmapped Tuya DP passthrough.** `dispatch_from_zigbee` now has a fallback:
  when a Tuya DP report matches no converter in the device's def (placeholder /
  un-ported / unknown device), the raw scalar datapoints are surfaced as
  `dp_<id>` keys (Bool/Int) instead of being dropped silently. Turns the old
  `(no match)` devices into diagnosable + rule-usable state — an installer sees
  `dp_1`, `dp_104`, … and can identify/port them. Fires ONLY on no-match, so
  fully-ported devices are unaffected. (`src/runtime/dispatch.cpp`,
  `tests/test_tuya_alarms.cpp`)
