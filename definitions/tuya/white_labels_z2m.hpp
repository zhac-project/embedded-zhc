// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m v26.139.0 tuya.ts `whiteLabel` lists (Task 33 of the Tuya parity round; written by
// zhac-tools/parity/tuya_2026_12_11/scripts/white_labels.py, then hand-maintained). One table per z2m definition (named after it;
// a definition two z2m definitions with names reach gets both in the name): every registered definition those fingerprints
// reach points at it, one copy in flash. z2m's order, no duplicates, minus the pair equal to the definition's own (vendor, model).
// `_generic`: the same list without the names ZHAC keeps on the definition of their manufacturer (the line above the table says
// which). The manufacturer fingerprint of a tuya.whitelabel(vendor, model, description, [manufacturers]) entry is not kept:
// ZHAC's WhiteLabel is a plain pair.
#pragma once
#include "zhc/types.hpp"

namespace zhc::tuya::z2m_white_labels {
// z2m BLE-YL01
inline constexpr ::zhc::WhiteLabel kBLE_YL01[] = {
    {"Tuya", "YK-S03"},
    {"Tuya", "YY-1099L"},
};
// z2m GDC311ZBQ1
inline constexpr ::zhc::WhiteLabel kGDC311ZBQ1[] = {
    {"LoraTap", "GDC311ZBQ1"},
};
// z2m ME201WZ
inline constexpr ::zhc::WhiteLabel kME201WZ[] = {
    {"Tuya", "ME202WZ"},
};
// z2m MG-AU03GPOZLP-XX
inline constexpr ::zhc::WhiteLabel kMG_AU03GPOZLP_XX[] = {
    {"EyZEE", "0403-MG-GPO04ZSLP"},
};
// z2m TOQCB2-80
inline constexpr ::zhc::WhiteLabel kTOQCB2_80[] = {
    {"Chayo", "TOQCB2-80-2P"},
};
// z2m TS0001
inline constexpr ::zhc::WhiteLabel kTS0001[] = {
    {"CR Smart Home", "TS0001"},
    {"Lonsonho", "X701"},
    {"Bandi", "BDS03G1"},
    {"Nous", "B1Z"},
    {"Tuya", "XMSJ"},
    {"Tuya", "ZG-001"},
    {"Nova Digital", "SA-1"},
    {"Moes", "ZS-US1-LN"},
    {"Mowe", "MW786Z"},
};
// z2m TS0014
inline constexpr ::zhc::WhiteLabel kTS0014[] = {
    {"TUYATEC", "GDKES-04TZXD"},
    {"Vizo", "VZ-221S"},
    {"Vizo", "VZ-222S"},
    {"Vizo", "VZ-223S"},
    {"MakeGood", "MG-ZG04W/B/G"},
    {"Mercator Ikuü", "SSW04"},
};
// z2m TS0041
inline constexpr ::zhc::WhiteLabel kTS0041[] = {
    {"Smart9", "S9TSZGB"},
    {"Lonsonho", "TS0041"},
    {"Benexmart", "ZM-sui1"},
    {"Tuya", "SH-SC07"},
    {"Tuya", "MINI-ZSB"},
    {"Nous", "LZ4"},
    {"Marmitek", "Push_LE"},
    {"Moes", "ZT-YK01"},
};
// z2m TS0042
inline constexpr ::zhc::WhiteLabel kTS0042[] = {
    {"Smart9", "S9TSZGB"},
    {"Lonsonho", "TS0042"},
    {"ClickSmart+", "CSPGM2075PW"},
    {"Marmitek", "Push_LO"},
    {"Moes", "ZT-YK02"},
};
// z2m TS0043
inline constexpr ::zhc::WhiteLabel kTS0043[] = {
    {"Smart9", "S9TSZGB"},
    {"Lonsonho", "TS0043"},
    {"LoraTap", "SS600ZB"},
    {"Moes", "ZT-YK03"},
};
// z2m TS0044
inline constexpr ::zhc::WhiteLabel kTS0044[] = {
    {"Lonsonho", "TS0044"},
    {"Haozee", "ESW-OZAA-EU"},
    {"Moes", "ZT-SY-EU-G-4S-WH-MS"},
    {"Nedis", "ZBWS40WT"},
    {"Nous", "C1"},
    {"Moes", "ZT-SR-EU4"},
    {"Tuya", "TS0044_1"},
    {"iHseno", "_TZ3000_mh9px7cq"},
    {"iHseno", "TS0044_5tqxpine"},
    {"Tuya", "TM-YKQ004"},
    {"HOBEIAN", "ZG-101ZS"},
    {"Moes", "XH-SY-04Z"},
    {"LoraTap", "SS6400ZB"},
    {"Zemismart", "ZMR4_1"},
    {"Tuya", "TS0044_2"},
    {"Mowe", "MW794Z"},
};
// z2m TS004F
inline constexpr ::zhc::WhiteLabel kTS004F[] = {
    {"Zemismart", "ZMR4"},
    {"Moes", "TS004F_1"},
    {"Nobø", "SWS-IZ"},
};
// z2m TS011F_plug_1 + TS011F_plug_3
inline constexpr ::zhc::WhiteLabel kTS011F_plug_1__TS011F_plug_3[] = {
    {"LELLKI", "TS011F_plug"},
    {"BlitzWolf", "BW-SHP15"},
    {"BlitzWolf", "BW-SHP13"},
    {"MatSee Plus", "PJ-ZSW01"},
    {"MODEMIX", "MOD037"},
    {"MODEMIX", "MOD048"},
    {"Coswall", "CS-AJ-DE2U-ZG-11"},
    {"Aubess", "TS011F_plug_1"},
    {"NEO Coolcam", "PLUG-001SPB2"},
    {"Haozee", "HT-SP-ZB-01"},
    {"BSEED", "TS011F_plug_1_2"},
    {"BSEED", "_TZ3210_5ct6e7ye"},
    {"Nous", "A1Z"},
    {"Moes", "Moes_plug"},
    {"Moes", "ZK-EU"},
    {"Elivco", "LSPA9"},
    {"PSMART", "T440"},
    {"Nous", "A6Z"},
    {"Nedis", "ZBPO130FWT"},
    {"Nous", "A9Z"},
    {"Girier", "JR-ZPM01"},
    {"Nous", "A7Z"},
    {"Zbeacon", "TS011F_plug_1_1"},
    {"AOYAN", "TS011F_AOYAN"},
    {"NEO", "NAS-WR01B"},
    {"GreenSun", "HSC-ZW-EU"},
    {"Nous", "A10Z"},
    {"MatSee Plus", "PJ-MINI-ZSW01"},
    {"EIGHTREE", "EIGHTREE Socket"},
    {"EMOS", "IP-3010S"},
    {"VIKEFON", "TS011F"},
    {"AVATTO", "MIUCOT10Z"},
    {"NEO", "PLUG-001SPB2"},
    {"BSEED", "TS011F_plug_3_1"},
    {"Nous", "A6Z_polling"},
    {"Girier", "JR-ZPM03"},
    {"OURTOP", "ATMS1603AZ"},
};
// z2m TS011F_plug_1 + TS011F_plug_3
// without Elivco / LSPA9: ZHAC keeps it on the definition of its manufacturer only
inline constexpr ::zhc::WhiteLabel kTS011F_plug_1__TS011F_plug_3_generic[] = {
    {"LELLKI", "TS011F_plug"},
    {"BlitzWolf", "BW-SHP15"},
    {"BlitzWolf", "BW-SHP13"},
    {"MatSee Plus", "PJ-ZSW01"},
    {"MODEMIX", "MOD037"},
    {"MODEMIX", "MOD048"},
    {"Coswall", "CS-AJ-DE2U-ZG-11"},
    {"Aubess", "TS011F_plug_1"},
    {"NEO Coolcam", "PLUG-001SPB2"},
    {"Haozee", "HT-SP-ZB-01"},
    {"BSEED", "TS011F_plug_1_2"},
    {"BSEED", "_TZ3210_5ct6e7ye"},
    {"Nous", "A1Z"},
    {"Moes", "Moes_plug"},
    {"Moes", "ZK-EU"},
    {"PSMART", "T440"},
    {"Nous", "A6Z"},
    {"Nedis", "ZBPO130FWT"},
    {"Nous", "A9Z"},
    {"Girier", "JR-ZPM01"},
    {"Nous", "A7Z"},
    {"Zbeacon", "TS011F_plug_1_1"},
    {"AOYAN", "TS011F_AOYAN"},
    {"NEO", "NAS-WR01B"},
    {"GreenSun", "HSC-ZW-EU"},
    {"Nous", "A10Z"},
    {"MatSee Plus", "PJ-MINI-ZSW01"},
    {"EIGHTREE", "EIGHTREE Socket"},
    {"EMOS", "IP-3010S"},
    {"VIKEFON", "TS011F"},
    {"AVATTO", "MIUCOT10Z"},
    {"NEO", "PLUG-001SPB2"},
    {"BSEED", "TS011F_plug_3_1"},
    {"Nous", "A6Z_polling"},
    {"Girier", "JR-ZPM03"},
    {"OURTOP", "ATMS1603AZ"},
};
// z2m TS011F_plug_3
inline constexpr ::zhc::WhiteLabel kTS011F_plug_3[] = {
    {"VIKEFON", "TS011F"},
    {"BlitzWolf", "BW-SHP15"},
    {"AVATTO", "MIUCOT10Z"},
    {"NEO", "PLUG-001SPB2"},
    {"BSEED", "TS011F_plug_3_1"},
    {"Nous", "A6Z_polling"},
    {"Girier", "JR-ZPM03"},
    {"OURTOP", "ATMS1603AZ"},
};
// z2m TS0121_plug
inline constexpr ::zhc::WhiteLabel kTS0121_plug[] = {
    {"BlitzWolf", "BW-SHP13"},
    {"Connecte", "4500990"},
    {"Connecte", "4500991"},
    {"Connecte", "4500992"},
    {"Connecte", "4500993"},
};
// z2m TS0201
inline constexpr ::zhc::WhiteLabel kTS0201[] = {
    {"BlitzWolf", "BW-IS4"},
    {"Tuya", "TS0201_1"},
    {"Tuya", "ZTH01/ZTH02"},
    {"Tuya", "ZY-ZTH02"},
    {"SEDEA", "eTH730"},
    {"Moes", "ZSS-S01-TH"},
    {"Danfoss", "014G2480"},
    {"Tuya", "HS09"},
    {"Nedis", "ZBSC10WT"},
    {"Tuya", "TH09Z"},
    {"Tuya", "ZTH05_1"},
    {"Tuya", "TS0201_2"},
    {"Shenzhen Forever Young Technology", "UZ-05T"},
};
// z2m TS0201
// without SEDEA / eTH730: ZHAC keeps it on the definition of its manufacturer only
inline constexpr ::zhc::WhiteLabel kTS0201_generic[] = {
    {"BlitzWolf", "BW-IS4"},
    {"Tuya", "TS0201_1"},
    {"Tuya", "ZTH01/ZTH02"},
    {"Tuya", "ZY-ZTH02"},
    {"Moes", "ZSS-S01-TH"},
    {"Danfoss", "014G2480"},
    {"Tuya", "HS09"},
    {"Nedis", "ZBSC10WT"},
    {"Tuya", "TH09Z"},
    {"Tuya", "ZTH05_1"},
    {"Tuya", "TS0201_2"},
    {"Shenzhen Forever Young Technology", "UZ-05T"},
};
// z2m TS0202
inline constexpr ::zhc::WhiteLabel kTS0202[] = {
    {"Mercator Ikuü", "SMA02P"},
    {"Tuya", "TY-ZPR06"},
    {"Tesla Smart", "TS0202"},
    {"MiBoxer", "PIR1-ZB"},
    {"Tuya", "ZMS01"},
    {"Nous", "E2"},
    {"Tuya", "809WZT"},
    {"Niceboy", "ORBIS Motion Sensor"},
    {"Luminea", "ZX-5311"},
    {"Tuya", "HW500A"},
    {"Nedis", "ZBSM10WT"},
};
// z2m TS0203
inline constexpr ::zhc::WhiteLabel kTS0203[] = {
    {"CR Smart Home", "TS0203"},
    {"Tuya", "iH-F001"},
    {"Tesla Smart", "TSL-SEN-DOOR"},
    {"Cleverio", "SS100"},
    {"AOYAN", "AY-101Z"},
    {"Niceboy", "ORBIS Windows & Door Sensor"},
    {"Tuya", "ZD06"},
    {"Tuya", "ZD08"},
    {"Tuya", "MC500A"},
    {"Tuya", "19DZT"},
    {"Tuya", "DS04"},
    {"Moes", "ZSS-JM-GWM-C-MS"},
    {"Moes", "ZSS-S01-GWM-C-MS"},
    {"Moes", "ZSS-X-GWM-C"},
    {"Luminea", "ZX-5232"},
    {"QA", "QASD1"},
    {"Nous", "E3"},
    {"Woox", "R7047"},
    {"Wing", "WZDA1"},
    {"Mowe", "MW811D"},
};
// z2m TS0205
inline constexpr ::zhc::WhiteLabel kTS0205[] = {
    {"Tesla Smart", "TSL-SEN-SMOKE"},
    {"Dongguan Daying Electornics Technology", "YG400A"},
    {"Tuya", "TS0205_smoke_2"},
    {"Nedis", "ZBDS10WT"},
};
// z2m TS0207_water_leak_detector
inline constexpr ::zhc::WhiteLabel kTS0207_water_leak_detector[] = {
    {"CR Smart Home", "TS0207"},
    {"AOYAN", "AY222Z"},
    {"HYSYIOT", "HS222Z"},
    {"Meian", "SW02"},
    {"Aubess", "IH-K665"},
    {"HOBEIAN", "ZG-222ZA"},
    {"Tuya", "_TZ3000_mqiev3jk"},
    {"Tuya", "TS0207_water_leak_detector_1"},
    {"Tuya", "TS0207_water_leak_detector_3"},
    {"Moes", "ZSS-QY-WL-C-MS"},
    {"Tuya", "899WZ"},
    {"Niceboy", "ORBIS Water Sensor"},
    {"Nous", "E4"},
    {"Mowe", "MW815R"},
};
// z2m TS0210
inline constexpr ::zhc::WhiteLabel kTS0210[] = {
    {"Niceboy", "ORBIS Vibration Sensor"},
    {"iHseno", "_TZ3000_lzdjjfss"},
    {"ONENUO", "TS0210_5oy7cysk"},
    {"EKAZA", "EKVZ-T1016"},
};
// z2m TS0505B_1
inline constexpr ::zhc::WhiteLabel kTS0505B_1[] = {
    {"Mercator Ikuü", "SMD4106W-RGB-ZB"},
    {"Tuya", "A5C-21F7-01"},
    {"Mercator Ikuü", "S9E27LED9W-RGB-Z"},
    {"Hatsy", "SDL-312Z"},
    {"Aldi", "L122CB63H11A9.0W"},
    {"Lidl", "14153706L"},
    {"Zemismart", "LXZB-ZB-09A"},
    {"Feconn", "FE-GU10-5W"},
    {"Nedis", "ZBLC1E14"},
    {"Emos", "GoSmart ZQZ516R"},
    {"Emos", "GoSmart ZQZ322R"},
    {"Aldi", "L122FF63H11A5.0W"},
    {"Aldi", "L122AA63H11A6.5W"},
    {"Aldi", "C422AC11D41H140.0W"},
    {"Aldi", "C422AC14D41H140.0W"},
    {"Lidl", "14156506L"},
    {"Lidl", "HG08010"},
    {"Lidl", "HG08008"},
    {"Lidl", "14158704L"},
    {"Lidl", "14158804L"},
    {"Lidl", "HG07834A/HG09155A/HG08131A"},
    {"Lidl", "HG07834B/HG09155B/HG08131B"},
    {"Lidl", "HG07834B"},
    {"Lidl", "HG08131C"},
    {"Lidl", "HG07834C/HG09155C/HG08131C"},
    {"Lidl", "HG08383B"},
    {"Lidl", "HG08383A"},
    {"Garza Smart", "Garza-Standard-A60"},
    {"UR Lighting", "TH008L10RGBCCT"},
    {"Lidl", "HG08007"},
    {"Lidl", "399629_2110"},
    {"Nous", "P3Z"},
    {"Nous", "P4Z"},
    {"Nous", "P8Z"},
    {"Moes", "ZLD-RCW_1"},
    {"Moes", "ZB-TD5-RCW-GU10"},
    {"Moes", "ZB-TDA9-RCW-E27-MS"},
    {"Moes", "ZB-TDA14-RCW-E27-MS"},
    {"Moes", "ZB-LZD10-RCW"},
    {"Moes", "ZB-TDC6-RCW-E14"},
    {"Moes", "ZB-TDD6-RCW-4"},
    {"Moes", "ZB-TD6-RCW-GX53-MS"},
    {"MiBoxer", "E3-ZR"},
    {"MiBoxer", "SZ5"},
    {"MiBoxer", "FUT037Z+"},
    {"MiBoxer", "FUT039Z"},
    {"MiBoxer", "FUT066Z"},
    {"MiBoxer", "FUT068ZR"},
    {"MiBoxer", "FUT103ZR"},
    {"MiBoxer", "FUT105ZR"},
    {"MiBoxer", "FUT106ZR"},
    {"Tuya", "TS0505B_1_1"},
    {"MiBoxer", "FUTC11ZR"},
    {"TechToy", "_TZ3210_iw0zkcu8"},
    {"LUUMR", "10010128"},
    {"ECODO", "BU-GU10-Zigbee"},
    {"KOJIMA", "GX53-RGB-WW-CW-7W-ZGB"},
    {"Ledisons", "LDN22-RGBWW5"},
    {"ECODO", "PSL-24V/RGBCW/ECD"},
};
// z2m TS0601_cover_1
inline constexpr ::zhc::WhiteLabel kTS0601_cover_1[] = {
    {"Yushun", "YS-MT750"},
    {"Yushun", "YS-MT750L"},
    {"Zemismart", "ZM79E-DT"},
    {"Binthen", "BCM100D"},
    {"Binthen", "CV01A"},
    {"Zemismart", "M515EGB"},
    {"Oz Smart Things", "ZM85EL-1Z"},
    {"Tuya", "M515EGZT"},
    {"Tuya", "DT82LEMA-1.2N"},
    {"Tuya", "ZD82TN"},
    {"Larkkey", "ZSTY-SM-1SRZG-EU"},
    {"Zemismart", "AM43"},
    {"Zemismart", "M2805EGBZTN"},
    {"Zemismart", "BCM500DS-TYZ"},
    {"A-OK", "AM25"},
    {"Alutech", "AM/R-Sm"},
    {"Shenzhen Golden Security Technology", "GM46"},
    {"Roximo", "CRTZ01"},
    {"Quoya", "AT8510-TY"},
    {"Somgoms", "ZSTY-SM-1DMZG-US-W_1"},
    {"HUARUI", "CMD900LE"},
    {"Novato", "WPK"},
    {"Zemismart", "ZMS1-TYZ"},
    {"Trublockout", "TB25-DC-10/25Z"},
    {"RINNconnect", "RINN WSCMQ20"},
};
// z2m TS0601_cover_10
inline constexpr ::zhc::WhiteLabel kTS0601_cover_10[] = {
    {"Nova Digital", "ZC-GM42"},
};
// z2m TS0601_cover_12
inline constexpr ::zhc::WhiteLabel kTS0601_cover_12[] = {
    {"Tuya", "TS0601_cover_13"},
    {"Tuya", "TS0601_cover_14"},
};
// z2m TS0601_cover_2
inline constexpr ::zhc::WhiteLabel kTS0601_cover_2[] = {
    {"Zemismart", "BCM100DB"},
    {"Nova Digital", "ZBCMR-01"},
};
// z2m TS0601_cover_3
inline constexpr ::zhc::WhiteLabel kTS0601_cover_3[] = {
    {"Zemismart", "ZM16EL-03/33"},
    {"Zemismart", "ZM25EL"},
    {"Zemismart", "ZM85EL-2Z"},
    {"Hiladuo", "B09M3R35GC"},
    {"Tuya", "MYQ-RM25-1.3/25-BZ"},
    {"Shaman", "25EB-1/30-TYZ"},
    {"Nova Digital", "ZBCMR-02"},
};
// z2m TS0601_cover_5
inline constexpr ::zhc::WhiteLabel kTS0601_cover_5[] = {
    {"Homeetec", "37022483"},
    {"BSEED", "_TZE284_uqfph8ah"},
    {"Moes", "ZRS-USC-WH"},
};
// z2m TS0601_cover_8
inline constexpr ::zhc::WhiteLabel kTS0601_cover_8[] = {
    {"Lilistore", "TS0601_lilistore"},
    {"Zemismart", "ZM90E-DT250N/A400"},
    {"Nova Digital", "CMR-1"},
    {"Tuya", "TS0601_alh14edn"},
};
// z2m TS0601_garage_door_opener
inline constexpr ::zhc::WhiteLabel kTS0601_garage_door_opener[] = {
    {"MatSee Plus", "PJ-ZGD01"},
    {"Moes", "ZM-102-M"},
};
// z2m TS0601_rcbo
inline constexpr ::zhc::WhiteLabel kTS0601_rcbo[] = {
    {"HOCH", "ZJSBL7-100Z"},
    {"WDYK", "ZJSBL7-100Z"},
};
// z2m TS0601_smoke_3
inline constexpr ::zhc::WhiteLabel kTS0601_smoke_3[] = {
    {"KnockautX", "SMOAL024"},
};
// z2m TS0601_smoke_co
inline constexpr ::zhc::WhiteLabel kTS0601_smoke_co[] = {
    {"Moes", "JKD-513COM-Z"},
};
// z2m TS0601_switch
inline constexpr ::zhc::WhiteLabel kTS0601_switch[] = {
    {"Norklmes", "MKS-CM-W5"},
    {"Somgoms", "ZSQB-SMB-ZB"},
    {"Moes", "WS-EUB1-ZG"},
    {"AVATTO", "ZGB-WS-EU"},
};
// z2m TS0601_switch_1_gang
inline constexpr ::zhc::WhiteLabel kTS0601_switch_1_gang[] = {
    {"Shawader", "SMKG-1KNL-US/TZB-W"},
};
// z2m TS0601_switch_3_gang
inline constexpr ::zhc::WhiteLabel kTS0601_switch_3_gang[] = {
    {"Nova Digital", "WS-US-ZB"},
};
// z2m TS0601_switch_4_gang_1
inline constexpr ::zhc::WhiteLabel kTS0601_switch_4_gang_1[] = {
    {"ZYXH", "TY-04Z"},
    {"Norklmes", "MKS-CM-W5"},
    {"Somgoms", "ZSQB-SMB-ZB"},
    {"Moes", "WS-EUB1-ZG"},
    {"AVATTO", "ZGB-WS-EU"},
    {"AVATTO", "WSMD-4"},
    {"AVATTO", "ZWSMD-4"},
    {"Tuya", "MG-ZG04W"},
    {"Tuya", "DIY-DC-04"},
};
// z2m TS0601_switch_6_gang
inline constexpr ::zhc::WhiteLabel kTS0601_switch_6_gang[] = {
    {"Mercator Ikuü", "SSW06G"},
    {"Nova Digital", "NTZB-04-W-B"},
    {"Nova Digital", "FZB-6"},
    {"Nova Digital", "SA-6"},
    {"Ekaza", "EKAT-T3074-6WZ"},
    {"Ekaza", "EKGD-T4085P-4Z"},
    {"JWCOM", "SA-ZB417F-BR"},
};
// z2m TS0601_temperature_humidity_sensor_2
inline constexpr ::zhc::WhiteLabel kTS0601_temperature_humidity_sensor_2[] = {
    {"Tuya", "ZTH01"},
    {"Tuya", "SZTH02"},
    {"Tuya", "ZTH02"},
    {"Tuya", "ZTH05"},
    {"Tuya", "ZTH08-E"},
    {"Tuya", "ZTH08"},
    {"Tuya", "ZTH13"},
};
// z2m TS0601_thermostat
inline constexpr ::zhc::WhiteLabel kTS0601_thermostat[] = {
    {"Moes", "HY368"},
    {"Moes", "HY369RT"},
    {"SHOJZJ", "378RT"},
    {"Silvercrest", "TVR01"},
    {"Immax", "07732B"},
    {"Immax", "07732L"},
    {"Evolveo", "Heat M30"},
    {"Emos", "P5630S"},
    {"THALEOS", "HY368"},
};
// z2m TS0601_water_sensor
inline constexpr ::zhc::WhiteLabel kTS0601_water_sensor[] = {
    {"NEO", "NAS-WS02B0"},
};
// z2m ZF24Pro
inline constexpr ::zhc::WhiteLabel kZF24Pro[] = {
    {"Tuya", "ZT24Pro"},
};
// z2m ZIS-03
inline constexpr ::zhc::WhiteLabel kZIS_03[] = {
    {"Novato", "ZIS-04"},
};
// z2m ZS-300Z
inline constexpr ::zhc::WhiteLabel kZS_300Z[] = {
    {"Arteco", "ZS-302Z"},
    {"Arteco", "ZS-304Z"},
};
// z2m ZTH05Z
inline constexpr ::zhc::WhiteLabel kZTH05Z[] = {
    {"ONENUO", "TH05Z"},
    {"Tuya", "TZE284_cwyqwqbf"},
};
// z2m ZG-105NTH
inline constexpr ::zhc::WhiteLabel kZG_105NTH[] = {
    {"Excellux", "ZG-106NTH"},
    {"Excellux", "EZ-L01NTH"},
};
// z2m TS0001
// without Moes / ZS-US1-LN: ZHAC keeps it on the definition of its manufacturer only
inline constexpr ::zhc::WhiteLabel kTS0001_generic[] = {
    {"CR Smart Home", "TS0001"},
    {"Lonsonho", "X701"},
    {"Bandi", "BDS03G1"},
    {"Nous", "B1Z"},
    {"Tuya", "XMSJ"},
    {"Tuya", "ZG-001"},
    {"Nova Digital", "SA-1"},
    {"Mowe", "MW786Z"},
};
// z2m TS130F
inline constexpr ::zhc::WhiteLabel kTS130F[] = {
    {"BSEED", "EC-GL86ZPCRS31"},
    {"BSEED", "S-PC86ZPCS11B"},
    {"Danor", "SK-Z802C-US"},
    {"LoraTap", "SC400"},
    {"LoraTap", "SC500ZB"},
    {"LoraTap", "SC500ZB-v4"},
    {"Moes", "ZM-108-M"},
    {"Nous", "B4Z"},
    {"Nous", "L12Z"},
    {"Zemismart", "ZN-LC1E"},
    {"Girier", "TS130F_GIRIER"},
    {"Zemismart", "TS130F_ZEMISMART"},
    {"QA", "QACZ1"},
};
}  // namespace zhc::tuya::z2m_white_labels
