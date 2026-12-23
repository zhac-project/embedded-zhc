// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: shared flash tables, first made by a script and now edited by hand.
// Tables spelled identically in two or more definition files, kept once in flash.
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ballast.hpp"
#include "definitions/_generic/bit_flags.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_generic/ias_wd.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/_generic/lock.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/text_attrs.hpp"
#include "definitions/_generic/thermostat_extra.hpp"
#include "definitions/_generic/wall_clock.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/schneider/_shared.hpp"
#include "definitions/acova/_shared.hpp"
#include "definitions/adurosmart/_shared.hpp"
#include "definitions/airzone_aidoo/_shared.hpp"
#include "definitions/asteroid/_attrs.hpp"
#include "definitions/aurora_lighting/_shared.hpp"
#include "definitions/awox/_shared.hpp"
#include "definitions/bacchus/_attrs.hpp"
#include "definitions/bacchus/_onoff_command.hpp"
#include "definitions/bituo_technik/_shared.hpp"
#include "definitions/bosch/_shared.hpp"
#include "definitions/byun/_shared.hpp"
#include "definitions/candeo/_shared.hpp"
#include "definitions/ctm/_shared.hpp"
#include "definitions/custom_devices_diy/_multi_zig_sw.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"
#include "definitions/databyte/_shared.hpp"
#include "definitions/datek/_shared.hpp"
#include "definitions/develco/_shared.hpp"
#include "definitions/diyruz/_shared.hpp"
#include "definitions/dresden_elektronik/_shared.hpp"
#include "definitions/easyiot/_shared.hpp"
#include "definitions/echostar/_shared.hpp"
#include "definitions/efekta/_attrs.hpp"
#include "definitions/eglo/_shared.hpp"
#include "definitions/eurotronic/_shared.hpp"
#include "definitions/fireangel/_shared.hpp"
#include "definitions/gewiss/_led.hpp"
#include "definitions/gledopto/_shared.hpp"
#include "definitions/halo_smart_labs/_shared.hpp"
#include "definitions/heiman/_shared.hpp"
#include "definitions/hive/_shared.hpp"
#include "definitions/ikea/_shared.hpp"
#include "definitions/iluminize/_shared.hpp"
#include "definitions/imhotepcreation/_shared.hpp"
#include "definitions/imou/_shared.hpp"
#include "definitions/innr/_shared.hpp"
#include "definitions/inovelli/_shared.hpp"
#include "definitions/intuis/_shared.hpp"
#include "definitions/jasco/_shared.hpp"
#include "definitions/jethome/_shared.hpp"
#include "definitions/kami/_shared.hpp"
#include "definitions/keen_home/_shared.hpp"
#include "definitions/konke/_shared.hpp"
#include "definitions/ledvance/_shared.hpp"
#include "definitions/leedarson/_shared.hpp"
#include "definitions/legrand/_shared.hpp"
#include "definitions/leviton/_shared.hpp"
#include "definitions/livolo/_shared.hpp"
#include "definitions/ls/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/lux/_shared.hpp"
#include "definitions/lytko/_shared.hpp"
#include "definitions/meazon/_shared.hpp"
#include "definitions/muller_licht/_shared.hpp"
#include "definitions/multir/_shared.hpp"
#include "definitions/niko/_shared.hpp"
#include "definitions/nobo/_shared.hpp"
#include "definitions/nodon/_shared.hpp"
#include "definitions/orvibo/_shared.hpp"
#include "definitions/owon/_shared.hpp"
#include "definitions/paul_neuhaus/_shared.hpp"
#include "definitions/perenio/_shared.hpp"
#include "definitions/philips/_shared.hpp"
#include "definitions/philips/hue_effects.hpp"
#include "definitions/plaid/_shared.hpp"
#include "definitions/plugwise/_shared.hpp"
#include "definitions/profalux/_shared.hpp"
#include "definitions/qmotion/_shared.hpp"
#include "definitions/rgb_genie/_shared.hpp"
#include "definitions/sengled/_shared.hpp"
#include "definitions/shelly/_gen4_inputs.hpp"
#include "definitions/shinasystem/_shared.hpp"
#include "definitions/sinope/_shared.hpp"
#include "definitions/skydance/_shared.hpp"
#include "definitions/slacky_diy/_actions.hpp"
#include "definitions/slacky_diy/_attrs.hpp"
#include "definitions/slacky_diy/_therm.hpp"
#include "definitions/smartthings/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/sonoff/ewelink_cmd.hpp"
#include "definitions/stelpro/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"
#include "definitions/terncy/_shared.hpp"
#include "definitions/tuya/calibration_4096.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/inching.hpp"
#include "definitions/tuya/onoff_extras.hpp"
#include "definitions/tuya/scene_button.hpp"
#include "definitions/tuya/scene_switch.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/ts110e.hpp"
#include "definitions/tuya/tv02_frost.hpp"
#include "definitions/tuya/zm35hq.hpp"
#include "definitions/ubisys/_shared.hpp"
#include "definitions/vav/_shared.hpp"
#include "definitions/viessmann/_shared.hpp"
#include "definitions/vimar/_shared.hpp"
#include "definitions/vsmart/_shared.hpp"
#include "definitions/yandex/_shared.hpp"
#include "definitions/yokis/_shared.hpp"
#include "definitions/zen/_shared.hpp"
#include "definitions/zosung/_shared.hpp"
#include "definitions/zunzunbee/_shared.hpp"
#include "zhc/color_hex.hpp"
#include "zhc/modern_extend.hpp"
#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "zhc/runtime/poll.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"

namespace zhc::shared_tables {
constexpr ::zhc::BindingSpec kTbl_BindingSpec_009b725d3d63[5] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0003},  // genIdentify
    {1, 0x0500},  // ssIasZone
    {1, 0x0501},  // ssIasAce
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_00f6c0f65d48[3] = {
 {1, 0x0402}, {2, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_0269b420914b[4] = {
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x0403},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_03a5570d98ba[2] = {
    {1, 0x0006},
    {1, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_042d339f70e3[2] = {
 {1, 0x0003}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_04349b8d0489[2] = {
 {11, 0x0006}, {12, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_05d23c9163bd[3] = {
 {2, 0x0402}, {2, 0x0405}, {3, 0x0201} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_063fd4dea2cb[3] = {
    {1, 0x0006},
    {2, 0x0006},
    {1, 0xFF00},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_06d107a64163[6] = {
    {1, 0x0006}, {2, 0x0006}, {1, 0x0005}, {2, 0x0005}, {0, 0x0B04}, {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_088ca4a11379[5] = {
 {0, 0x0006}, {0, 0x0008}, {0, 0x0102}, {0, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_09401479b8fb[12] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0102},
    {2, 0x0006}, {2, 0x0008}, {2, 0x0102},
    {3, 0x0006}, {3, 0x0008}, {3, 0x0102},
    {4, 0x0006}, {4, 0x0008}, {4, 0x0102},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_09abefb9f516[1] = {
    {1, 0x0012},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_0bd02075d77a[2] = {
 {3, 0x0201}, {4, 0x0201} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_0d40f059ad9f[1] = {
    {1, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_0e6df1b01361[9] = {
 {1, 0x0000}, {1, 0x0003}, {1, 0x0004}, {1, 0x0201}, {1, 0x0204}, {1, 0x0402}, {1, 0xFF01}, ZHC_METER_BIND 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_0ec289a417a1[2] = {
    {1, 0x0001},
    {1, 0x0406},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_113b96306679[1] = {
 {3, 0x0201} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_11767fb24c69[4] = {
 {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0403} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_1469cf47b3f7[4] = {
 {1, 0x0402}, {1, 0x0405}, {1, 0x0403}, {1, 0x040D} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_1555377bc773[4] = {
    {1, 0x0003},  // genIdentify (m.identify())
    {1, 0x0006},  // genOnOff
    {1, 0x0008},  // genLevelCtrl
    {1, 0x0300},  // lightingColorCtrl (CT + color)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_17e6ba8e6a6c[2] = {
    {1, 0x0001},
    {1, 0xFC90},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_184c34b4581c[2] = {
    {1, 0x0001},
    {1, 0x0502},  // ssIasWd (warning sink)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_197c12966bd4[2] = {
    {1, 0x0006},
    {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_1b578faa9af9[1] = {
    {1, 0x0501},  // ssIasAce
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_1bc9d7178d82[2] = {
    { 1, 0x0406 },  // msOccupancySensing
    { 1, 0x0400 },  // msIlluminanceMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_1c5e5370145f[1] = {
    { 1, 0x0000 },  // genBasic
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_21c7161346e2[2] = {
    {1, 0x0006},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_226d2c4285c2[4] = {
 {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_23c8588c2949[5] = {
    { 1, 0x0001 },  // genPowerCfg
    { 1, 0x0006 },  // genOnOff
    { 1, 0x0008 },  // genLevelCtrl
    { 1, 0x0300 },  // lightingColorCtrl
    { 1, 0x0005 },  // genScenes (best-effort; z2m uses adeo-private 65024)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_241132c2a3cf[3] = {
 {1, 0x0403}, {1, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_244f40dc1530[3] = {
 {1, 0x0402}, {1, 0x0405}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_252812b16c83[3] = {
    {1, 0x0001},
    {1, 0x0201},
    {1, 0x0202},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_256ff06b0620[3] = {
 {0, 0x0B04}, {0, 0x0702}, {0, 0x0402} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2689c244db98[4] = {
 {1, 0x0006}, {2, 0x0006} ,
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_276ba25732f1[2] = {
    {1, 0x0102},   // closuresWindowCovering
    {1, 0x0001},   // genPowerCfg
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_28d39564c16a[4] = {
 {1, 0x0006}, {1, 0x0008}, {1, 0xFC00}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_291a675821c0[3] = {
    {35, 0x000F},
    {35, 0x0001},
    {38, 0x0402},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2bafd4f6a6c2[8] = {
 {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006}, {6, 0x0006}, {7, 0x0006}, {8, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2bb9f8ad74f0[4] = {
    {1, 0x0006},
    {1, 0x0008},
    {2, 0x0006},
    {2, 0x0008}
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2bf2a61b2b04[2] = {
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2e0a7a02a43f[3] = {
    {1, 0x0201},
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_2fb0d6f7e772[5] = {
 {1, 0x0408}, {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0400} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_3238a49b64ec[5] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x0406},
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_32713b9633c4[2] = {
    {1, 0x0006},
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_331972b95e9a[2] = {
    { 1, 0x0001 }, // genPowerCfg
    { 1, 0x0402 }, // msTemperatureMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_336f980f3a96[2] = {
    {1, 0x0006},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_34f0139a93d0[4] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0300}, {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_355d39f03cf5[4] = {
 {1, 0x0006}, {1, 0x0B04}, {1, 0x0702}, {2, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_358b5bfc218b[2] = {
    {10, 0x0006},
    {10, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_3859b9653431[3] = {
 {1, 0x0006}, {1, 0x0B04}, {1, 0x0702} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_3b0ecc408c8a[3] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x0405}
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_3ff8ca592a49[7] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_4024677d82dd[2] = {
    { 1, 0x0402 }, { 1, 0x0405 },
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_4157b734894a[3] = {
    {1, 0x0006},
    {1, 0x0008},
    {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_46850176eeef[1] = {
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_47f6a834d481[2] = {
 { 1, 0xEF00 }, { 1, 0x0000 } 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_4959dc20064c[2] = {
    {1, 0x0001},
    {1, 0x000F},   // genBinaryInput
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_4d448fc26748[2] = {
    {1, 0xEF00},
    {1, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_4f1b9239f9b2[3] = {
    {1, 0x0001},
    {1, 0x0402},
    {2, 0x0405},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_525cd5251b95[3] = {
    {1, 0x0001},
    {1, 0x0006}, {1, 0x0008},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_53b49a1430f6[2] = {
 {1, 0x0006}, {2, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_53f1984e4270[9] = {
    {1, 0x0001},
    {2, 0x0007}, {3, 0x0007}, {4, 0x0007}, {5, 0x0007},  // genOnOffSwitchCfg
    {2, 0x0012}, {3, 0x0012}, {4, 0x0012}, {5, 0x0012},  // genMultistateInput
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_53f2ab3209ed[2] = {
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0500},  // ssIasZone
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_56164a968361[2] = {
    {1, 0x0001},
    {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_56bd023a5fe2[4] = {
    {1, 0x0006},
    {1, 0x0008},
    ZHC_METER_BIND,
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_59ba64ffdf6a[2] = {
    {1, 0x0006},
    {11, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_5a1b58bc63c4[2] = {
    {1, 0x0008},
    {1, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_5abbb3fec61a[2] = {
    {1, 0x0500},
    {1, 0x0502},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_5bda8a04eaf1[2] = {
 {3, 0x0201}, {0, 0x0204} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_5ea1c2d82389[3] = {
    {1, 0x0006},
    {2, 0x0006},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_5f2ed21337ae[1] = {
 {0, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_60fd216a1e2a[5] = {
 {1, 0x0006}, {1, 0x0008}, {1, 0x0102}, {1, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_61cf024a6ff7[5] = {
{1, 0x0201}, {1, 0x0204}, {1, 0x0202}, {1, 0x0008}, {2, 0x0008}
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_64b585109fe5[1] = {
 {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_65ea4ac00adb[4] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {1, 0xFF00},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_667f04c90884[3] = {
    {1, 0x0003},
    {1, 0x0006},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_68cc9f6d1bc8[2] = {
    {1, 0x0500},  // ssIasZone
    {1, 0x0402},  // msTemperatureMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_691579b9edff[3] = {
    { 1, 0x0201 },   // hvacThermostat
    { 1, 0x0402 },   // msTemperatureMeasurement
    { 1, 0x0405 },   // msRelativeHumidity
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_6a0ab88d11d7[3] = {
 {1, 0x0006}, {1, 0x0012}, {1, 0x0B05} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_6a61091a3d48[4] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x040D},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_6b622dc5e99e[3] = {
    {1, 0x0402},  // msTemperatureMeasurement
    ZHC_METER_BIND,
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_6d636004d1a6[2] = {
    {11, 0x0001},
    {11, 0x0201},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_71d2bdbf88b1[3] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_746d9436dcef[3] = {
    {1, 0x0006},
    ZHC_METER_BIND,
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_75ba2cea3065[2] = {
    {1, 0x0001},
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_76d179a932a8[2] = {
    {1, 0x0201},  // hvacThermostat
    {1, 0x0202},  // hvacFanCtrl
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_78cb5f995d30[5] = {
 {1, 0x0001}, {1, 0x000A}, {1, 0x0000}, {1, 0x0501}, {1, 0x0500} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_7c210d669d9b[2] = {
    {1, 0x0006},  // genOnOff (per z2m configure)
    {1, 0x0005},  // genScenes (per z2m configure)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_7e36563eca51[5] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_7f4cd19b1134[3] = {
 {16, 0x0006}, {17, 0x0006}, {18, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_82b5c357f6e5[4] = {
    {1, 0x0001},   // genPowerCfg (battery)
    {1, 0x0006},   // genOnOff    (alarm)
    {1, 0x0500},   // ssIasZone   (battery_low + zone status)
    {1, 0xFC11},   // customEwelinkSiren
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_887526319eda[3] = {
    { 2, 0x0006 }, { 2, 0x0008 }, { 2, 0x0300 },
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_8b06266306ac[5] = {
 {1, 0x0408}, {1, 0x0001}, {1, 0x0400}, {1, 0x0402}, {1, 0x0405} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_8d95bebe260d[3] = {
    {2, 0x0006},
    ZHC_METER_BIND,
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_8f76959aa466[2] = {
 {1, 0x0500}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_8f7ea93fb338[4] = {
    {1, 0x0001},
    {1, 0x0500},
    {1, 0x0402},
    {1, 0x0405},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9021de1f5d51[4] = {
 {1, 0x0408}, {1, 0x0402}, {1, 0x0400}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9099fc4dc965[2] = {
    {1, 0x0201},
    {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_90d30210627a[1] = {
    {1, 0x0102},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_928327b94e6b[5] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0008},  // genLevelCtrl
    {1, 0x0300},  // lightingColorCtrl (step color temp)
    {1, 0x0005},  // genScenes (recall)
    {1, 0x0001},  // genPowerCfg (battery)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_93731b1d518a[3] = {
{1, 0x0201}, {1, 0x0204}, {1, 0x0202}
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_93ec596fa9ee[3] = {
    {1, 0x0001},
    {1, 0x0500},
    {1, 0x0501},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_93f571900a6a[3] = {
 {10, 0x0006}, {11, 0x0006}, {12, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9583d68ae0a2[6] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
    {5, 0x0006},
    {6, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9786c9267033[2] = {
    { 1, 0x0001 }, { 1, 0x0006 },
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9be58efd7142[2] = {
    {1, 0xEF00},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9c24416d8ce1[4] = {
    {1, 0x0006},
    {2, 0x0006},
    ZHC_METER_BIND,   // optional (the last two rows)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9dc3e4a8ac61[2] = {
    {11, 0x0702},
    {11, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_9dd9d1c54754[6] = {
 {1, 0x0001}, {0, 0x0006}, {0, 0x0012}, {0, 0x0008}, {0, 0x0300}, {0, 0x0005} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_a32d78b5ca2c[3] = {
 {1, 0x0006}, {2, 0x0006}, {3, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_a3c0b410f1ff[7] = {
    {25, 0x0000},  // genBasic
    {25, 0x0003},  // genIdentify
    {25, 0x0004},  // genGroups
    {25, 0x0201},  // hvacThermostat
    {25, 0x0204},  // hvacUserInterfaceCfg
    {25, 0x0405},  // msRelativeHumidity
    {25, 0x0402},  // msTemperatureMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_a5888def2015[3] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0201},  // hvacThermostat
    {1, 0x0202},  // hvacFanCtrl
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_a6e5571256c0[5] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_aa668c9a6538[9] = {
    {1, 0x0001},
    {1, 0x0006}, {1, 0x0008},
    {2, 0x0006}, {2, 0x0008},
    {3, 0x0006}, {3, 0x0008},
    {4, 0x0006}, {4, 0x0008},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_ae5f7402dec2[2] = {
 {1, 0x0001}, {1, 0xFC21} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_af9fa48385fe[2] = {
 {16, 0x0006}, {17, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_afbb74973f8e[2] = {
 {10, 0x0006}, {11, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_afd56b068cee[3] = {
    {1, 0x0006},
    {6, 0x0702},
    {6, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b05e98e4c516[5] = {
    {1, 0x0001},
    {1, 0x0006}, {1, 0x0008},
    {2, 0x0006}, {2, 0x0008},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b07a6cd342c4[3] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0300},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b090d204faa5[2] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0400},  // msIlluminanceMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b0b25e3c0387[3] = {
    {1, 0x0001},
    {1, 0x0500},
    {1, 0x0400}
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b14bbd607c90[6] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0102},
    {2, 0x0006}, {2, 0x0008}, {2, 0x0102},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b312bc6b9a0b[3] = {
 {0, 0x0006}, ZHC_METER_BIND 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b3a9bc683fe0[4] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x040C},
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b3e04ba2a95c[4] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b453fd8be3d7[9] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0001},
    {2, 0x0006},
    {2, 0x0008},
    {3, 0x0006},
    {3, 0x0008},
    {4, 0x0006},
    {4, 0x0008},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b78b827cda24[2] = {
    {1, 0x0005},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b7ca3479455d[2] = {
    {1, 0x0001},
    {1, 0x0102},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_b8b347e4d0de[3] = {
    {1, 0x0201},
    {1, 0x0406},
    {0, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_babdeddf0922[1] = {
    {1, 0x1000},  // seTunneling
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_bbf06a93abd2[1] = {
 {10, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_bbf5db7490bd[5] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0001},
    {2, 0x0006},
    {2, 0x0008},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_bc949974a46c[4] = {
    {1, 0x0001},   // genPowerCfg
    {1, 0x0008},   // genLevelCtrl  (cover-via-brightness)
    {1, 0x0402},   // msTemperatureMeasurement
    {1, 0x0403},   // msPressureMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_bd67f3824e54[3] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0500},  // ssIasZone
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_bdee839723b6[2] = {
    {1, 0x0008}, {1, 0x0001},   // z2m configure binds genLevelCtrl + genPowerCfg (W6-H3 fix 5)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c050508bf23e[4] = {
    {1, 0x0001},  // genPowerCfg (battery)
    {1, 0x0006},  // genOnOff
    {1, 0x0008},  // genLevelCtrl (command_step)
    {1, 0x0300},  // lightingColorCtrl (command_step_color_temperature)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c065d5cc4ed2[4] = {
 {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c5f732341c4f[2] = {
    {1, 0x0006},
    {0, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c603f98f5a15[3] = {
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0405},  // msRelativeHumidity
    {1, 0x0400},  // msIlluminanceMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c815cffb3be2[3] = {
    {1, 0x0006},
    {1, 0x0001},
    {3, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_c945280ee643[3] = {
    {1, 0x0201},
    {1, 0x0406},
    {1, 0x0702},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_cc6c00de4218[4] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0402},  // msTemperatureMeasurement
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_ce624f3987c3[2] = {
 {1, 0x0006}, {1, 0xFC00} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_cfeeed13ccb6[7] = {
    {1, 0x0001},  // genPowerCfg (battery — first EP only)
    {1, 0x0006}, {1, 0x0008}, {1, 0x0300},  // gang 1 (right): onOff/level/colorCtrl
    {2, 0x0006}, {2, 0x0008}, {2, 0x0300},  // gang 2 (left)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_d1eceb6cc492[1] = {
    {16, 0x0006},  // z2m endpoint:()=>({default:16}) — genOnOff on ep16
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_d23d1f8fd8a3[3] = {
    {1, 0x0001},  // genPowerCfg (battery)
    {1, 0x0006},  // genOnOff (command source)
    {1, 0x0102},  // closuresWindowCovering (command source)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_d7052151ac65[1] = {
    {1, 0x0406},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_d7233a51887d[3] = {
    {6, 0x0402},  // msTemperatureMeasurement
    {6, 0x0001},  // genPowerCfg
    {6, 0x0500},  // ssIasZone
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_da5442ee4bf2[3] = {
    {1, 0x0006},   // genOnOff               (cover_state_via_onoff)
    {1, 0x0008},   // genLevelCtrl           (cover_position_via_brightness)
    {1, 0x0102},   // closuresWindowCovering (cover_position_tilt lift)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_dae2f7da3bcf[1] = {
    {1, 0x0201},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_dba5db3b4377[2] = {
    {1, 0x0006},
    {1, 0xFC11},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_dd0bcd75ed0a[2] = {
    ZHC_METER_BIND,
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_de1dbcdc2a03[2] = {
    {1, 0x0006},
    {1, 0xFF00},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_df4c3890d4dd[5] = {
    {1, 0x0001},
    {1, 0x0500},
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x0400},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e26977f24cbc[3] = {
    {1, 0x0006},
    {1, 0x0702},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e2751ddaa3fc[6] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0300},
    {3, 0x0006}, {3, 0x0008}, {3, 0x0300},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e329e4e0cefc[5] = {
    {1, 0x0001},
    {1, 0x0400},
    {1, 0x0402},
    {1, 0x0405},
    {1, 0x0406},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e39e34c840a8[2] = {
 {1, 0x0001}, {1, 0xFF03} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e467930f153f[2] = {
 {1, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e5042bbc549b[1] = {
    { 1, 0xEF00 },
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e5fd70d301f2[5] = {
 {1, 0x0403}, {2, 0x0403}, {1, 0x0402}, {2, 0x0402}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e6fb683bb035[1] = {
    { 1, 0x0002 },   // genDeviceTempCfg
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e7614dec8af0[4] = {
 {10, 0x0006}, {10, 0x0008}, {11, 0x0006}, {11, 0x0008} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e7d578209332[3] = {
 {1, 0x0201}, {1, 0x0202}, {1, 0x0006} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e7f393405fb5[3] = {
    {1, 0x0006},  // genOnOff
    {1, 0x0008},  // genLevelCtrl
    {1, 0x0005},  // genScenes
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e88dd59c1186[8] = {
 {1, 0x0006}, {1, 0x0012}, {2, 0x0006}, {2, 0x0012}, {1, 0xFCCF}, {1, 0x0B05},
    // Cover mode (endpoint 3): z2m binds these only after a genBasic deviceEnabled read shows cover mode; the
    // hub cannot branch on the read, so they are the last 2 rows and optional (W6-T7a fix 1): a device in
    // switch mode may refuse them without aborting the configure. {3, 0x0102} predates W6-T6b, {3, 0xFCCF} is new.
    {3, 0x0102}, {3, 0xFCCF} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e8e80ddc3dad[2] = {
    {1, 0x0005},  // genScenes
    {1, 0x0006},  // genOnOff
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_e9224ad887c6[10] = {
 {5, 0x0000}, {5, 0x0003}, {5, 0x0009}, {5, 0x000A}, {5, 0x0201}, {6, 0x0000}, {6, 0x0003}, {6, 0x0009}, {6, 0x000A}, {6, 0x0201} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_ea8c2c758d8e[3] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_ead52fde13c6[3] = {
    {1, 0xEF00},
    {1, 0x0001},
    {1, 0x0006},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_edbb9d439bd4[5] = {
 {1, 0x0402}, {2, 0x0402}, {1, 0x0405}, {2, 0x0405}, {1, 0x0001} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_efde3adfd48c[2] = {
    {2, 0x0001},  // genPowerCfg  (z2m device.getEndpoint(2))
    {2, 0x0101},  // closuresDoorLock
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f0c3bf158ea8[3] = {
    {1, 0x0006},
    {1, 0x0001},
    {1, 0x0500},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f25db43fd5d4[4] = {
    {1, 0x0006}, {1, 0x0008}, {1, 0x0005}, {1, 0x0300},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f4028fdd2ebe[2] = {
    {1, 0x0001},  // genPowerCfg
    {1, 0x0101},  // closuresDoorLock
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f745d1daca32[3] = {
 {1, 0x040D}, {1, 0x0402}, {1, 0x0405} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f8a2f159a211[1] = {
    {1, 0x0B04},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f94503eec761[3] = {
    {1, 0x0402},  // msTemperatureMeasurement (ep1)
    {1, 0x0001},  // genPowerCfg (ep1)
    {2, 0x0405},  // msRelativeHumidity (ep2)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_f97a8c19518a[6] = {
    {25, 0x0000},  // genBasic
    {25, 0x0003},  // genIdentify
    {25, 0x0004},  // genGroups
    {25, 0x0201},  // hvacThermostat
    {25, 0x0204},  // hvacUserInterfaceCfg
    {25, 0x0402},  // msTemperatureMeasurement
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_fac588940e7e[2] = {
    { 1, 0x0006 },  // genOnOff (z2m configure)
    { 1, 0x0008 },  // genLevelCtrl (z2m configure)
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_fcdb3352b224[2] = {
    {1, 0x0001},
    {1, 0x0201},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_fce98c0684e4[2] = {
 {1, 0x0006}, {1, 0x0002} 
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_ff7d773199f8[4] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0005},
    {1, 0x0001},
};
constexpr ::zhc::BindingSpec kTbl_BindingSpec_fff9ef234607[3] = {
    {1, 0x0006},
    {10, 0x0702},
    {10, 0x0B04},
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_03ce6863b819[5] = {
    ZHC_METER_READ_EP(11, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(11, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(11, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(11, 0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ_EP(11, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_1af8ebd542c0[1] = {
    ZHC_METER_READ_EP(3, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_1c8224ee94fa[3] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_22349148efd5[3] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_248fa05116b8[3] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_24cbca675753[1] = {
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_2654f7ed36fb[2] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_312211abf38e[4] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_36d30daf9f3d[5] = {
    ZHC_METER_READ_EP(10, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(10, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(10, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(10, 0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ_EP(10, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_3b1a77ffb47a[3] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_5b82a9589f02[2] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0006, 0, 0, ::zhc::tuya::kSwitchType1141Attr, sizeof(::zhc::tuya::kSwitchType1141Attr), 0, 0x1141 },
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_6256d083dd93[1] = {
    ZHC_METER_READ_EP(4, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_70f152c2178d[5] = {
    ::zhc::generic::kConfigReadStartUpOnOff[0],
    ZHC_METER_READS_DEFAULT,
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_af2c745847bb[2] = {
    ZHC_METER_READ_EP(6, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(6, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_b46e42596c31[4] = {
    ZHC_METER_READS_DEFAULT,
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_bc2e331871d3[3] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_c035905c5971[4] = {
    ZHC_METER_READ_EP(2, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(2, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(2, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(2, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_c2c63e233040[1] = {
    ZHC_METER_READ_EP(2, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_d01601b64a52[1] = {
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_dac3d3ca2119[1] = {
    ZHC_METER_READ_EP(11, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_e3b4d9c9e71e[2] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_e3ebd77a7992[2] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_e40be0b87493[1] = {
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_f2de1f796802[3] = {
    ::zhc::generic::kConfigReadStartUpOnOff[0],
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_fb476ac695be[5] = {
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ_EP(1, 0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::ConfigStep kTbl_ConfigStep_fd8615d1d596[5] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_0a0b74bec442[2] = {
 {"1", 1}, {"3", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_1855ea143741[3] = {
 {"l1", 10}, {"l2", 11}, {"l3", 12} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_1fe90a51179f[2] = {
 {"top", 16}, {"bottom", 17} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_211386272b94[1] = {
 {"1", 1} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_280d541ee5c0[2] = {
    {"left", 1}, {"right", 2},
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_2b5e877c5224[1] = {
    {"l1", 11},
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_2ed6c00ab460[4] = {
 {"top_left", 1}, {"bottom_left", 2}, {"top_right", 3}, {"bottom_right", 4} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_41a57421a0a4[5] = {
 {"top_left", 1}, {"center_left", 2}, {"bottom_left", 3}, {"top_right", 4}, {"bottom_right", 5} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_46872ff19c89[2] = {
 {"left", 2}, {"right", 1} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_476fd26465be[4] = {
 {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_501635032d3e[8] = {
    {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5}, {"l6", 6}, {"l7", 7}, {"l8", 8},
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_518fa8b323cb[3] = {
 {"top", 1}, {"center", 2}, {"bottom", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_51ba28b23574[6] = {
 {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5}, {"l6", 6} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_5244dbeabe78[2] = {
    {"right", 1}, {"left", 2},
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_546287caec77[2] = {
 {"2", 2}, {"3", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_56ea6603e5af[5] = {
    {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 5},
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_5738882a5639[6] = {
 {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_5c5a6ac5a462[2] = {
 {"l1", 1}, {"l2", 1} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_69929da1ec62[6] = {
 {"top_left", 1}, {"center_left", 2}, {"bottom_left", 3}, {"top_right", 4}, {"center_right", 5}, {"bottom_right", 6} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_6ed8ddd6f7f2[3] = {
 {"switch_1", 1}, {"switch_2", 2}, {"cover", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_6f975611f8bf[1] = {
 {"l1", 1} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_7d056f1afaed[3] = {
 {"l1", 1}, {"l2", 1}, {"l3", 1} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_7f796e9de49f[1] = {
 {"light", 2} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_8a5c716889b4[3] = {
 {"1", 1}, {"2", 2}, {"3", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_9095e2a36a33[3] = {
 {"1", 1}, {"3", 3}, {"4", 4} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_987a836e801f[3] = {
 {"l1", 1}, {"l2", 2}, {"l3", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_9a2ba83f77a6[2] = {
 {"left", 16}, {"right", 17} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_9a8d3146e983[4] = {
 {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_9ccf865c25ae[2] = {
 {"1", 1}, {"2", 2} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_aaa37d0c3174[8] = {
 {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_aed03dcfc907[1] = {
 {"sw1", 2} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_c0901966462b[2] = {
 {"l1", 1}, {"l3", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_c4892391eaba[2] = {
 {"top", 1}, {"bottom", 2} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_c5512519ad42[3] = {
 {"3", 3}, {"4", 4}, {"5", 5} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_cee1aa1b838f[1] = {
 {"l1", 10} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_cf64c38ebd0f[3] = {
 {"left", 1}, {"center", 2}, {"right", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_d0ebf47e9301[2] = {
 {"l1", 1}, {"l2", 2} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_d9fe12cc7cf8[4] = {
    { "ep1", 1 }, { "ep2", 2 }, { "ep3", 3 }, { "ep4", 4 },
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_de1800414a9b[2] = {
 {"top", 11}, {"bottom", 12} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_dfaa3c0283e0[3] = {
 {"l1", 1}, {"l3", 3}, {"l4", 4} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_e58692db26b9[3] = {
 {"right", 1}, {"center", 2}, {"left", 3} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_fac4c62c6ab9[3] = {
 {"left", 16}, {"center", 17}, {"right", 18} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_fcbce6742801[2] = {
 {"l1", 10}, {"l2", 11} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_fd3f151e7e2a[2] = {
 {"heat", 5}, {"water", 6} 
};
constexpr ::zhc::EndpointLabel kTbl_EndpointLabel_ffb8dba84713[1] = {
 {"2", 2} 
};
constexpr ::zhc::Expose kTbl_Expose_031f254db867[12] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l9", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l10", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l11", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l12", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_034cb4dfa201[8] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_049a6011275f[6] = {
    {"battery",     ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
    {"occupancy",   ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper",      ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_04fda46a5114[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", nullptr, nullptr, 0},
    {"co", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
    {"carbon_monoxide", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_05de8f7b7ae5[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_074ff660e7f0[15] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"data_report_duration", ExposeType::Numeric, Access::Set, nullptr,
     "Setting it also resets the meter's other alarm settings to the values the hub sends with it: over-current on at 60 A, unbalanced load off at 10 %, over-voltage on at 253 V, under-voltage off at 180 V, phase loss on, reverse energy on, locate off.",
     nullptr, 0, ExposeCategory::State, 30, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_08e6d5c94949[3] = {
    {"action",  ExposeType::String,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%",     nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV",    nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_09214cf77903[13] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_0f6e49f3a57d[3] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_10941103014c[3] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     ::zhc::generic::kIdentifyEffectValues, sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0])},
};
constexpr ::zhc::Expose kTbl_Expose_127c5857e8d5[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 556},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_13f97ebf5e4a[4] = {
    { "battery",     ExposeType::Numeric, Access::State,
      "%",  nullptr, nullptr, 0 },
    { "temperature", ExposeType::Numeric, Access::State,
      "\xC2\xB0""C", nullptr, nullptr, 0 },
    { "humidity",    ExposeType::Numeric, Access::State,
      "%",  nullptr, nullptr, 0 },
    { "voltage",     ExposeType::Numeric, Access::State,
      "mV", nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_14560d959a31[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_147895afdfdc[3] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_14b9a3ac37bc[1] = {
    {"action",  ExposeType::Enum,    Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_150a59b44e8a[4] = {
    {"battery",           ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "mV",    nullptr, nullptr, 0},
    {"temperature",       ExposeType::Numeric, Access::State,    "°C",    nullptr, nullptr, 0},
    {"humidity",          ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr, 0}
};
constexpr ::zhc::Expose kTbl_Expose_1755e7f88476[8] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"data_report_duration", ExposeType::Numeric, Access::Set, nullptr,
     "WARNING: You must update device firmware to V3.1.3 before changing this setting! Use Tuya gateway/app to update firmware. Data report duration set (Threshold value range 30~3600 seconds) Setting it also resets the meter's other alarm settings to the values the hub sends with it: over-current on at 60 A, over-voltage on at 253 V, under-voltage off at 180 V, reverse energy on, locate off.",
     nullptr, 0, ExposeCategory::State, 30, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_1a10da8bab64[8] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_1a423f485eb7[4] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_1bda2c90239b[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_1c2a35bb7993[9] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_apparent", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_20dd2d402d1b[6] = {
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", "Measured soil moisture value", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
};
constexpr ::zhc::Expose kTbl_Expose_20f38fe882a7[4] = {
    { "temperature", ExposeType::Numeric, ::zhc::Access::State, "°C", nullptr, nullptr, 0 },
    { "humidity",    ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "battery",     ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "voltage",     ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_222d2ce1f15f[4] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_2316badd443d[6] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"silence", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"test", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"smoke_concentration", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
    {"device_fault", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_23ae832186bf[4] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"energy",            ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State, "W",   nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_24b6285e4a20[9] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"device_locating", ExposeType::Binary, Access::Set, nullptr, nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_2501ed3d8556[3] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_26b11d78e861[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 555},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_27c7b5a72918[6] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_29efbca96758[4] = {
    {"state",                      ExposeType::Binary,  Access::StateSet, nullptr,
        nullptr, nullptr, 0},
    {"impulse_mode_configuration", ExposeType::Numeric, Access::StateSet, "ms",
        "Set the impulse duration in milliseconds (0 = disabled).",
        nullptr, 0, ExposeCategory::Config},
    {"switch_type",                ExposeType::Enum,    Access::StateSet, nullptr,
        "Switch type: bistable, monostable or auto-detect.",
        nullptr, 0, ExposeCategory::Config},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_2aa23b9b6ef7[6] = {
    {"state",       ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy",      ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power",       ExposeType::Numeric, Access::State, "W",   nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "V",   nullptr, nullptr, 0},
    {"current",     ExposeType::Numeric, Access::State, "A",   nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C",  nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_2adbcd675a2d[9] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 555},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_2b35d493d606[1] = {
    {"action", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_2c37be30eec5[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_2d9216cb2a6c[8] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"target_distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"radar_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 9, 1},
    {"minimum_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 950, 15, 2},
    {"maximum_range", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 0, 950, 15, 2},
    {"detection_delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1, 1},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 15000, 10, 1},
};
constexpr ::zhc::Expose kTbl_Expose_30b9aac3811f[3] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on", nullptr, 0, ExposeCategory::Config},
};
constexpr ::zhc::Expose kTbl_Expose_30e0411be1b9[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 154, 500},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_30fc90a58247[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"carbon_monoxide", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_328def7715b6[3] = {
    { "state",   ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "battery", ExposeType::Numeric, ::zhc::Access::State,    "%",  nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, ::zhc::Access::State,    "mV", nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_32e020cb0ce1[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 50, 1000},
    {"color_xy", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_hs", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_3962c80f5f46[9] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
{"color_x",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
{"color_y",    ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
{"hue",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
{"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_398543078576[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"alarm", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_3a41b90237a5[1] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// Valves (the first two words) and vents, by the words they report.
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr ::zhc::Expose kTbl_Expose_3f84cc7db783[4] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, 2},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_3fcfd8a3eb38[3] = {
    { "action",  ExposeType::Enum,    ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "battery", ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_43c97da45e17[3] = {
    {"vibration", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"sensitivity", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 2, 0},
    {"buzzer_mute", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_465fab20b5b1[28] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"leakage_test", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"over_current_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", nullptr, nullptr, 0, ExposeCategory::State, 1, 63, 0},
    {"over_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", nullptr, nullptr, 0, ExposeCategory::State, 250, 300, 0},
    {"under_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", nullptr, nullptr, 0, ExposeCategory::State, 150, 200, 0},
    {"insufficient_balance_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"insufficient_balance_threshold", ExposeType::Numeric, Access::StateSet, "kWh", nullptr, nullptr, 0, ExposeCategory::State, 1, 65535, 0},
    {"overload_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"overload_threshold", ExposeType::Numeric, Access::StateSet, "kW", nullptr, nullptr, 0, ExposeCategory::State, 1, 25, 0},
    {"leakage_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"leakage_threshold", ExposeType::Numeric, Access::StateSet, "mA", nullptr, nullptr, 0, ExposeCategory::State, 10, 90, 0},
    {"high_temperature_breaker", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"high_temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 40, 100, 0},
    {"faults", ExposeType::String, Access::State, nullptr, "List of current faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr ::zhc::Expose kTbl_Expose_4671bfa2e0c6[6] = {
    {"battery",     ExposeType::Numeric, ::zhc::Access::State,    "%",   nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, ::zhc::Access::State,    "mV",  nullptr, nullptr, 0},
    {"position",    ExposeType::Numeric, ::zhc::Access::StateSet, "%",   nullptr, nullptr, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, 3},
    {"temperature", ExposeType::Numeric, ::zhc::Access::State,    "°C",  nullptr, nullptr, 0},
    {"pressure",    ExposeType::Numeric, ::zhc::Access::State,    "hPa", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_4705f9515041[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 160, 450},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_47497d66fede[7] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"states", ExposeType::Enum, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"led_enable", ExposeType::Binary, Access::StateSet, nullptr, "Enabled LED", nullptr, 0},
    {"keep_time", ExposeType::Enum, Access::StateSet, nullptr, "PIR keep time", nullptr, 0},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"illuminance_calibration", ExposeType::Numeric, Access::StateSet, nullptr, "Illuminance calibration", nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_48eaf46fc926[2] = {
    {"action",       ExposeType::Enum,    Access::State, nullptr, nullptr, nullptr, 0},
    {"action_group", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_4932aa275df6[4] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
};
constexpr ::zhc::Expose kTbl_Expose_4f06abc75718[5] = {
    { "state",          ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "position",       ExposeType::Numeric, ::zhc::Access::StateSet, "%",     nullptr, nullptr, 0 },
    { "calibration",    ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "backlight",      ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "motor_reversal", ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_4f92f0c49280[1] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_5184a2e41ac4[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeBallastMinimumLevel,
    ::zhc::generic::kExposeBallastMaximumLevel,
    {"led_in_dark", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
    {"led_if_on", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::Config},
};
constexpr ::zhc::Expose kTbl_Expose_51ba8a6dc923[24] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"data_report_duration", ExposeType::Numeric, Access::Set, nullptr,
     "Setting it also resets the meter's other alarm settings to the values the hub sends with it: over-current on at 60 A, unbalanced load off at 10 %, over-voltage on at 253 V, under-voltage off at 180 V, phase loss on, reverse energy on, locate off.",
     nullptr, 0, ExposeCategory::State, 5, 3600, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr const char* kRunningStateIdleHeat[] = { "idle", "heat" };
constexpr ::zhc::Expose kTbl_Expose_530a2c69bd7f[17] = {
    { "current_heating_setpoint",      ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    nullptr, nullptr, 0 },
    { "local_temperature",             ExposeType::Numeric, ::zhc::Access::State,    "°C",    nullptr, nullptr, 0 },
    { "local_temperature_calibration", ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    nullptr, nullptr, 0 },
    { "max_temperature",               ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    nullptr, nullptr, 0 },
    { "min_temperature",               ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    nullptr, nullptr, 0 },
    { "eco_temperature",               ExposeType::Numeric, ::zhc::Access::StateSet, "°C",    nullptr, nullptr, 0 },
    { "battery",                       ExposeType::Numeric, ::zhc::Access::State,    "%",     nullptr, nullptr, 0 },
    { "position",                      ExposeType::Numeric, ::zhc::Access::State,    "%",     nullptr, nullptr, 0 },
    { "preset",                        ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "child_lock",                    ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "window_detection",              ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "window",                        ExposeType::Binary,  ::zhc::Access::State,    nullptr, nullptr, nullptr, 0 },
    { "boost_heating",                 ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "boost_heating_countdown",       ExposeType::Numeric, ::zhc::Access::State,    "s",     nullptr, nullptr, 0 },
    { "boost_heating_countdown_time_set",ExposeType::Numeric, ::zhc::Access::StateSet, "s",   nullptr, nullptr, 0 },
    { "eco_mode",                      ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "running_state",                 ExposeType::Enum,    ::zhc::Access::State,    nullptr, nullptr, kRunningStateIdleHeat, 2 },
};
constexpr ::zhc::Expose kTbl_Expose_53a8b7964206[12] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_reactive", ExposeType::Numeric, Access::State, "VAR", nullptr, nullptr, 0},
    {"energy_reactive", ExposeType::Numeric, Access::State, "kVArh", nullptr, nullptr, 0},
    {"total_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"faults", ExposeType::String, Access::State, nullptr, "List of current faults, comma separated; empty when none", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr ::zhc::Expose kTbl_Expose_53f67f2b99f4[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_55b40021e0d5[3] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
};
constexpr ::zhc::Expose kTbl_Expose_55d1eeab435f[24] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_564b17ee54b4[5] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_56a74c63c0a1[4] = {
    { "state",             ExposeType::Binary, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "power_on_behavior", ExposeType::Enum,   ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "indicator_mode",    ExposeType::Enum,   ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "child_lock",        ExposeType::Binary, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_56f30405bced[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_582110fa74ca[7] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"detection_interval", ExposeType::Numeric, Access::StateSet, "s", "Time interval for detecting actions", nullptr,
     0, ExposeCategory::State, 2, 65535},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_58ae9c1e2c1a[8] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 555},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_59159283da93[5] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"co2", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
    {"voc", ExposeType::Numeric, Access::State, "ppb", nullptr, nullptr, 0},
    {"formaldehyd", ExposeType::Numeric, Access::State, "µg/m³", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_59a2859d4a91[17] = {
    {"tds", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"ph", ExposeType::Numeric, Access::State, "pH", nullptr, nullptr, 0},
    {"ec", ExposeType::Numeric, Access::State, "µS/cm", nullptr, nullptr, 0},
    {"orp", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"free_chlorine", ExposeType::Numeric, Access::State, "mg/L", nullptr, nullptr, 0},
    {"ph_max", ExposeType::Numeric, Access::StateSet, "pH", nullptr, nullptr, 0, ExposeCategory::State, 0, 140, 0},
    {"ph_min", ExposeType::Numeric, Access::StateSet, "pH", nullptr, nullptr, 0, ExposeCategory::State, 0, 140, 0},
    {"ec_max", ExposeType::Numeric, Access::StateSet, "µS/cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 20000, 0},
    {"ec_min", ExposeType::Numeric, Access::StateSet, "µS/cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 20000, 0},
    {"orp_max", ExposeType::Numeric, Access::StateSet, "mV", nullptr, nullptr, 0, ExposeCategory::State, 0, 1200, 0},
    {"orp_min", ExposeType::Numeric, Access::StateSet, "mV", nullptr, nullptr, 0, ExposeCategory::State, 0, 1200, 0},
    {"free_chlorine_max", ExposeType::Numeric, Access::StateSet, "mg/L", nullptr, nullptr, 0, ExposeCategory::State, 0, 40, 0},
    {"free_chlorine_min", ExposeType::Numeric, Access::StateSet, "mg/L", nullptr, nullptr, 0, ExposeCategory::State, 0, 40, 0},
    {"salinity", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
    {"backlightvalue", ExposeType::Numeric, Access::StateSet, "gg", nullptr, nullptr, 0, ExposeCategory::State, 0, 1, 0},
};
constexpr ::zhc::Expose kTbl_Expose_59a7de678762[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 100, 350},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_59baee6b66a9[2] = {
    { "alarm",   ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0 },
    { "warning", ExposeType::Binary, Access::Set,   nullptr, nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_59e097def7eb[4] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_5b1faa09effe[2] = {
    {"state", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},   // z2m STATE_SET; read-only by owner decision 2026-12-11
    {"garage_door_contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_5b8d5db8536e[4] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_5bffb3534b7d[4] = {
    {"action_group", ExposeType::Numeric, Access::State, nullptr, "Group where the action was triggered on", nullptr, 0},   // z2m addActionGroup (W6-H)
    {"action",  ExposeType::Enum,    Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%",     nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV",    nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_626f61686b3f[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior3,   // z2m e.power_on_behavior(): off / previous / on
};
constexpr ::zhc::Expose kTbl_Expose_62f6597aa42a[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_64e8f189f41e[3] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_662ab19e3732[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_6679794871d6[3] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C",
        "Measured temperature value", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
};
constexpr ::zhc::Expose kTbl_Expose_66ac55520f66[4] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_697c9807d5c6[2] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_6aa485faf14a[4] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_6c68ae4dde6c[2] = {
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"state",    ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_6c8d478bccbc[10] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_x",           ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y",           ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue",               ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp",        ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
constexpr ::zhc::Expose kTbl_Expose_6ca887826c92[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_6e735c7749a2[18] = {
    {"voltage_l1", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_l2", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_l1", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_l2", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_l1", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_l2", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"energy_l1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_l2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_l1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_l2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_l1", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_l2", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_6e9f75f51f11[19] = {
    {"voltage_l1", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_l2", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_l1", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_l2", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_l1", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_l2", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"device_locating", ExposeType::Binary, Access::Set, nullptr, nullptr, nullptr, 0},
    {"energy_l1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_l2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_l1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_l2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_l1", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_l2", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_6fda906fa45d[4] = {
    { "action",         ExposeType::Enum,    ::zhc::Access::State,    nullptr, nullptr, nullptr, 0 },
    { "operation_mode", ExposeType::Enum,    ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "battery",        ExposeType::Numeric, ::zhc::Access::State,    "%",     nullptr, nullptr, 0 },
    { "voltage",        ExposeType::Numeric, ::zhc::Access::State,    "mV",    nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_70054f1755a2[11] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    {"external_switch_type", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeOnOffTransitionTime,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
constexpr ::zhc::Expose kTbl_Expose_7130c18e7a4e[3] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_737a848247bf[9] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"presence_timeout", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 180, 1},
    {"move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"move_minimum_range", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 600, 10},
    {"move_maximum_range", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 600, 10},
    {"breath_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"breath_minimum_range", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 600, 10},
    {"breath_maximum_range", ExposeType::Numeric, Access::StateSet, "cm", nullptr, nullptr, 0, ExposeCategory::State, 0, 600, 10},
};
constexpr ::zhc::Expose kTbl_Expose_73ff51300c34[8] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_75c0dc69a8c7[3] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr ::zhc::Expose kTbl_Expose_7609eb32790b[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_76a835d90b29[4] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_7757f1d518d5[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_789e81e3a9cb[2] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior3,
};
constexpr ::zhc::Expose kTbl_Expose_7b24a0d06fc2[4] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_7d2eab8d1a47[2] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_8069a26e632b[4] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_80c1af696243[2] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_8159fc3f6d8e[3] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_83d50bf16232[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mireds", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_844f5407cb8a[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_8929f9dc232e[4] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on", nullptr, 0, ExposeCategory::Config},
};
constexpr ::zhc::Expose kTbl_Expose_89d0136d0517[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
};
constexpr ::zhc::Expose kTbl_Expose_8bccbcbbe907[6] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    {"color_xy",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_8d647c29fb74[4] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_8dda7f38cae2[24] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l7", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l8", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l9", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l10", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l11", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l12", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l13", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l14", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l15", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l16", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l17", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l18", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l19", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l20", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l21", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l22", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l23", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l24", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_90bde3143442[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_90ffed5813df[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_92613c37f764[4] = {
    {"contact",     ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper",      ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_9523e4e0df2d[3] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_95bf6d57fc03[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 500},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_963bcf2b5af0[3] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_96a9af9f0dc3[3] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};
constexpr const char* kPressed[] = { "pressed" };
constexpr ::zhc::Expose kTbl_Expose_974b7199603d[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kPressed, sizeof(kPressed) / sizeof(kPressed[0])},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_975de886d507[4] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
constexpr ::zhc::Expose kTbl_Expose_97ab0c27e467[3] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_98f9a8c5ee77[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_99183dc29594[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_99f856ae5629[4] = {
    {"alarm", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
};
constexpr ::zhc::Expose kTbl_Expose_9bf1cb83005d[3] = {
    { "battery",   ExposeType::Numeric, Access::State, "%",    nullptr, nullptr, 0 },
    { "voltage",   ExposeType::Numeric, Access::State, "mV",   nullptr, nullptr, 0 },
    { "occupancy", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_9d0126e71a71[3] = {
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_9d769514aab4[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_9da0081d43fc[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 556},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_9fb70543eb37[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 200, 454},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_a32fe48727d9[4] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_a34bfa628862[2] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}
};
constexpr ::zhc::Expose kTbl_Expose_a3de56c01eb9[13] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"admin_code", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"last_added_user_code", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"arm_delay_time", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"beep_sound_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"quick_home_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"quick_disarm_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"quick_arm_enabled", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"arm_delay_beep_sound", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"user_id", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_a595f5eca47d[4] = {
    {"action",      ExposeType::Enum,    Access::State, nullptr, nullptr, nullptr, 0},
    {"battery",     ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_a5a85444c1fd[2] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_a6fde0811e74[4] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_a76ac9392890[6] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_a81c62711291[1] = {
 ::zhc::generic::kExposeIdentify 
};
constexpr ::zhc::Expose kTbl_Expose_aaba4ef2ea06[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"alarm", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
};
constexpr ::zhc::Expose kTbl_Expose_ab4f99cf37f1[4] = {
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ab8850b4f7ef[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_ad4ee5bcde8d[8] = {
    {"local_temperature",         ExposeType::Numeric, Access::State,    "\xC2\xB0""C", nullptr, nullptr, 0},
    {"keypad_lockout",            ExposeType::Enum,    Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"humidity",                  ExposeType::Numeric, Access::State,    "%",  nullptr, nullptr, 0},
    {"occupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", nullptr, nullptr, 0},
    {"current_heating_setpoint",  ExposeType::Numeric, Access::State,    "\xC2\xB0""C", nullptr, nullptr, 0},
    {"system_mode",               ExposeType::Enum,    Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"running_state",             ExposeType::Enum,    Access::State,    nullptr, nullptr, nullptr, 0},
    {"outdoor_temperature_display", ExposeType::Numeric, Access::Set,    "\xC2\xB0""C",
        "Outdoor temperature displayed on the thermostat", nullptr, 0,
        ExposeCategory::Config},
};
constexpr ::zhc::Expose kTbl_Expose_ae6a217c39ac[5] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ae741f404dc2[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"vibration", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_aee73110bd35[2] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b063979681bd[4] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected smoke", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"test", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is being tested", nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b0a336a20fb8[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b1cbfe58fb2f[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b1f32d7c8e62[11] = {
    {"state",             ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness",        ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy",            ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0},
    {"power",             ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0},
    {"current",           ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeOnTransitionTime,
    ::zhc::generic::kExposeOffTransitionTime,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
constexpr ::zhc::Expose kTbl_Expose_b39aa64c1481[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"lock_state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sound_volume", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"pin_code", ExposeType::String, Access::Set, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b57ec2606376[25] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"device_locating", ExposeType::Binary, Access::Set, nullptr, nullptr, nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b5d9210ce691[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 50, 1000},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_b75afa593ec7[8] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_b83d0f050be3[5] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0,
     ExposeCategory::State, 153, 370, 0},   // 153-454 -> 153-370 upstream (R10 R035)
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_b8d5467d8440[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 150, 500},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
    {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)", ::zhc::generic::kIdentifyEffectValues, sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0])},
};
constexpr ::zhc::Expose kTbl_Expose_b9683c27ad18[3] = {
    {"action",  ExposeType::Enum,    Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%",     nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV",    nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_bbb58428756d[4] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"gas_value", ExposeType::Numeric, Access::State, "LEL %", nullptr, nullptr, 0},
    {"carbon_monoxide", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"co", ExposeType::Numeric, Access::State, "ppm", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_bbb8a803555e[3] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr,  nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr,  nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired",  nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_bc13ba01aa7b[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 555},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_bc97e36c36db[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_be0b0d66e56c[6] = {
    {"battery",     ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
    {"water_leak",  ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper",      ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_bebdef4e49e8[3] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_beddcc36b7ed[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"alarm_1", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"alarm_2", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c0f6e8fc6856[14] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c1cb3cc111f4[6] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c333ed7b376e[5] = {
    {"battery",           ExposeType::Numeric, Access::State,    "%",     nullptr, nullptr, 0},
    {"voltage",           ExposeType::Numeric, Access::State,    "mV",    nullptr, nullptr, 0},
    {"contact",           ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr, 0},
    {"battery_low",       ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr, 0},
    {"tamper",            ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr, 0}
};
constexpr ::zhc::Expose kTbl_Expose_c368c3e882c0[8] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c403fafc5596[4] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
};
constexpr ::zhc::Expose kTbl_Expose_c50b4bd290b9[2] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c53911e4ceff[3] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
};
constexpr ::zhc::Expose kTbl_Expose_c6371c596369[11] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeOnOffTransitionTime,
    ::zhc::generic::kExposeOnTransitionTime,
    ::zhc::generic::kExposeOffTransitionTime,
    ::zhc::generic::kExposeExecuteIfOff,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
    ::zhc::generic::kExposeBallastMinimumLevel,
    ::zhc::generic::kExposeBallastMaximumLevel,
    {"dimmer_mode", ExposeType::Enum, Access::StateSet, nullptr, "Sets dimming mode to autodetect or fixed RC/RL/RL_LED mode (max load is reduced in RL_LED)", ::zhc::schneider::kWiserDimmerModeValues, 4, ExposeCategory::Config},
};
constexpr ::zhc::Expose kTbl_Expose_c66618980e4f[11] = {
    {"battery",            ExposeType::Numeric, Access::State, "%",          nullptr, nullptr, 0},
    {"voltage",            ExposeType::Numeric, Access::State, "mV",         nullptr, nullptr, 0},
    {"temperature",        ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
    {"occupancy",          ExposeType::Binary,  Access::State, nullptr,      nullptr, nullptr, 0},
    {"contact",            ExposeType::Binary,  Access::State, nullptr,      nullptr, nullptr, 0},
    {"tamper",             ExposeType::Binary,  Access::State, nullptr,      nullptr, nullptr, 0},
    {"battery_low",        ExposeType::Binary,  Access::State, nullptr,      nullptr, nullptr, 0},
    {"action",             ExposeType::Enum,    Access::State, nullptr,      nullptr, nullptr, 0},
    {"action_code",        ExposeType::Numeric, Access::State, nullptr,      nullptr, nullptr, 0},
    {"action_zone",        ExposeType::Numeric, Access::State, nullptr,      nullptr, nullptr, 0},
    {"action_transaction", ExposeType::Numeric, Access::State, nullptr,      nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c67821c5f0d1[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c81f6b380901[1] = {
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_c8474af8aa6a[3] = {
    { "state",         ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "power_on_behavior", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "indicate_light",    ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_c878386956f2[8] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_c89964829e4e[3] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr ::zhc::Expose kTbl_Expose_ca7817191446[3] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
};
constexpr ::zhc::Expose kTbl_Expose_cc32c650482d[2] = {
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_cca59b5adc54[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ccdab007658a[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_cd7bb298200c[8] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 200, 454},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_d1ee7127c494[6] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"gas_value", ExposeType::Numeric, Access::State, "LEL", nullptr, nullptr, 0},
    {"preheat", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"fault_alarm", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"alarm_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"silence", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d438a5eba36a[10] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"supervision_reports", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"restore_reports", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"test", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposeWarning,
    ::zhc::generic::kExposeSquawk,
    {"max_duration", ExposeType::Numeric, Access::StateSet, "s", "Max duration in seconds of the alarm", nullptr, 0, ExposeCategory::State, 0, 900},
};
constexpr ::zhc::Expose kTbl_Expose_d4d9e640a556[5] = {
    {"local_temperature",           ExposeType::Numeric, Access::State,    "°C", nullptr, nullptr, 0},
    {"occupied_heating_setpoint",   ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"unoccupied_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0},
    {"system_mode",                 ExposeType::Enum,    Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"running_mode",                ExposeType::Enum,    Access::State,    nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d663a2df36d6[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"pressure", ExposeType::Numeric, Access::State, "kPa", "The measured atmospheric pressure", nullptr, 0, ExposeCategory::State},
};
constexpr ::zhc::Expose kTbl_Expose_d69cdd4d7ffd[6] = {
    {"battery",     ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
    {"contact",     ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper",      ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d6b1acaf70bc[3] = {
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d7bb2fe2b15e[2] = {
    {"state",  ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum,   Access::State,    nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d869c6d7c670[2] = {
    {"state",  ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum,   Access::State,    nullptr, "Triggered button action", nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_d9561964a4c9[4] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_da73a4e5a560[12] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposeConsumerConnected,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    {"auto_off", ExposeType::Binary, Access::StateSet, nullptr,
     "Turn the device automatically off when attached device consumes less than 2W for 20 minutes", nullptr, 0,
     ExposeCategory::Config},
    ::zhc::lumi::lumi_expose_overload_protection(100, 2300),
};
constexpr ::zhc::Expose kTbl_Expose_dc2b4a0defab[13] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"distance", ExposeType::Numeric, Access::State, "m", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"move_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 1},
    {"presence_timeout", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 1, 600, 1},
    {"detection_distance_max", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 75, 900, 75, 2},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"living_room", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"bedroom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"bathroom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"sleep", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"radar_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e044022459cc[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e0a12dcecb75[10] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 100, 1000},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::generic::kColorModes, sizeof(::zhc::generic::kColorModes) / sizeof(::zhc::generic::kColorModes[0])},
};
constexpr ::zhc::Expose kTbl_Expose_e0b9a8a0de96[6] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e14f3d25eded[3] = {
    {"water_leak", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e1d2cfb54ef1[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
};
constexpr ::zhc::Expose kTbl_Expose_e65f2da9d075[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e66d69f7102f[5] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_e9ce1d34caca[4] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", nullptr, nullptr, 0},
    {"humidity",    ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0},
    {"battery",     ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0},
    {"voltage",     ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ecfd826b6c02[1] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ee2a9c8ed41f[1] = {
    {"action", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_ee9fde60f773[2] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_f0955a04447b[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 200, 370, 0},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
};
constexpr ::zhc::Expose kTbl_Expose_f0d377d70524[25] = {
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_produced_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"update_frequency", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 0},
    {"device_locating", ExposeType::Binary, Access::Set, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_f1ef61192f87[4] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "energy",     ::zhc::ExposeType::Numeric, ::zhc::Access::State,    "kWh",   nullptr, nullptr, 0 },
    { "power",      ::zhc::ExposeType::Numeric, ::zhc::Access::State,    "W",     nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_f2e6da85e385[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 160, 450, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_f46b3eb99517[3] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_f4a54f6829f1[6] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_f8c9417fd804[6] = {
    { "battery",     ExposeType::Numeric, Access::State, "%",    nullptr, nullptr, 0 },
    { "voltage",     ExposeType::Numeric, Access::State, "mV",   nullptr, nullptr, 0 },
    { "occupancy",   ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0 },
    { "temperature", ExposeType::Numeric, Access::State, "°C",  nullptr, nullptr, 0 },
    { "humidity",    ExposeType::Numeric, Access::State, "%",    nullptr, nullptr, 0 },
    { "illuminance", ExposeType::Numeric, Access::State, "lx",   nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_f906b0c2109c[3] = {
    { "battery",     ExposeType::Numeric, Access::State, "%",          nullptr, nullptr, 0 },
    { "temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", nullptr, nullptr, 0 },
    { "humidity",    ExposeType::Numeric, Access::State, "%",          nullptr, nullptr, 0 },
};
constexpr ::zhc::Expose kTbl_Expose_f987070a55c7[1] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_fbccfa482e4d[9] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeColorTempStartup,
};
constexpr ::zhc::Expose kTbl_Expose_fbfe59479048[5] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_fcb71e7e67f9[31] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_phase_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_phase_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_reactive", ExposeType::Numeric, Access::State, "VAR", nullptr, nullptr, 0},
    {"power_reactive_phase_b", ExposeType::Numeric, Access::State, "VAR", nullptr, nullptr, 0},
    {"power_reactive_phase_c", ExposeType::Numeric, Access::State, "VAR", nullptr, nullptr, 0},
    {"power_apparent", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"power_apparent_phase_b", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"power_apparent_phase_c", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_factor_phase_b", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_factor_phase_c", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_phase_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_phase_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_phase_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_phase_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"total_power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"total_power_reactive", ExposeType::Numeric, Access::State, "VAR", nullptr, nullptr, 0},
    {"total_power_apparent", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"energy_phase_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_phase_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_phase_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy_phase_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy_phase_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"produced_energy_phase_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_fd7c80a145aa[7] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
};
constexpr ::zhc::Expose kTbl_Expose_fdfec72ed7c9[7] = {
    {"illuminance_raw", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"illuminance_average_20min", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"illuminance_maximum_today", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"cleaning_reminder", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"rain_intensity", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"rain", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr ::zhc::Expose kTbl_Expose_fec5d6b253af[5] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    ::zhc::generic::kExposeOnLevel,
    ::zhc::generic::kExposeCurrentLevelStartup,
};
constexpr ::zhc::Expose kTbl_Expose_fecdd13922b8[4] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_00a84047fb72[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_01ae9b24077f[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_02104c5f0369[1] = {
    &::zhc::generic::kFzOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_05149f7a91dc[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_05dbcce16fd4[8] = {
    &::zhc::generic::kFzCommandRecall,   // recall_1 / recall_2
    &::zhc::generic::kFzCommandOn,       // on
    &::zhc::generic::kFzCommandOff,      // off
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,     // brightness_move_up / brightness_move_down
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,     // brightness_stop
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_0850a1e27f43[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_09322641d3e2[2] = {
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzThermostat,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_09c796a96b32[3] = {
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_0a9dea499ca5[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_0e087792001d[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_0e81ec08e46e[2] = {
    &::zhc::generic::kFzElectricalMeasurement,   // m.electricityMeter cluster "both" (W6-T3b)
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1088f0084e48[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,   // m.electricityMeter cluster "both" (W6-T3b)
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_160c48bb175b[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,   // m.electricityMeter cluster "both" (W6-T3b)
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_162e13c3e353[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1683f0ab63fb[1] = {
    &::zhc::generic::kFzIasContactAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1768e48a367b[3] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_176d8eea6219[1] = {
    &::zhc::generic::kFzIasZone,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_194d04d6b4d7[2] = {
    &::zhc::generic::kFzIasAceArm,
    &::zhc::generic::kFzIasAcePanic,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_19b1af5df9cd[4] = {
    &::zhc::tuya::kFzTuyaTs110e,
    &::zhc::tuya::kFzTuyaTs110eSwitchType,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::generic::kFzOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1a781493ec2c[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1c0b055c7801[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1c23bf4fd7ff[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1cbbd5c1d33a[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_1dcd85013280[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_22407487ab11[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_225e1d8cae65[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasMotionAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_22c2890bd154[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType1141,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_2406504f54a5[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_24bf2f894787[1] = {
    &::zhc::generic::kFzThermostatZ2m,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_25f2b6db8a92[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasAceArm,
    &::zhc::generic::kFzIasAceEmergency,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_2631a14d2869[8] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_29b0bdc6c560[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_2aa901c4f078[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_31f1facd5373[4] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzLock,
    &::zhc::generic::kFzLockProgrammingEvent,
    &::zhc::generic::kFzLockOperationEvent,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_32d906c9763c[1] = {
    &::zhc::generic::kFzIasSmokeAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_34153cc73a8e[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_350728e09be3[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_35d02adf4feb[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStore,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_373c13b0beb6[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasWaterLeakAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_3869180dd8d8[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_391de8fe582b[5] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzOccupancy,
    &::zhc::generic::kFzIasMotionAlarm2,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_3db386cf3fc9[5] = {
    &::zhc::generic::kFzOnOff,
    ZHC_FZ_COMMANDS_ON_OFF,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_3e0e4bc45df7[12] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToHueAndSaturation,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_3f9655d26e75[9] = {
    &::zhc::generic::kFzCommandOn,      // genOnOff cmd 0x01 → action "on"
    &::zhc::generic::kFzCommandOff,     // genOnOff cmd 0x00 → action "off"
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,    // genLevelCtrl 0x02 → brightness_step_<up|down>
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,    // genLevelCtrl 0x01 → brightness_move_<up|down>
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,    // genLevelCtrl 0x03 → brightness_stop
    &::zhc::generic::kFzCommandRecall,  // genScenes   0x05 → recall_<scene>
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_3fb586cdc53e[7] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzOccupancy,
    &::zhc::generic::kFzIgnoreIlluminanceReport,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiOccupancyIlluminance,
    &::zhc::lumi::kFzLumiSettingRead,
    &::zhc::lumi::kFzLumiBatteryVoltage,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_403850072f55[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasZone,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_427549d87837[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_44fe1fdd1e05[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_46140af8b5dd[4] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_493253c67200[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_49914abba6b4[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaBacklightMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_4b4ad067d933[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_4ba220728c13[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaTs110eSwitchType,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_4f3178e0eb78[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_525b2a246240[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_53927445771f[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_548986587103[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_54ff2441546b[1] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_550a6c20f07c[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaChildLock,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5525d2a0cc28[1] = {
    &::zhc::generic::kFzIasGasAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5587fc07db64[2] = {
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5589aeb31df4[1] = {
    &::zhc::generic::kFzCommandRecall,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5848192c3237[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_58b86f220454[7] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiSwitchActionLRB,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiSettingRead,       // click_mode
    &::zhc::lumi::kFzLumiCommandToggleEp,    // fz.command_toggle (command mode)
    &::zhc::lumi::kFzLumiOperationMode,     // operation_mode
    &::zhc::lumi::kFzLumiBatteryVoltage,    // fz.battery
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_594a7c28534a[1] = {
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_59bbda4f3fda[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzIlluminance
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_59bc599be030[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasVibrationAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5d1e80cfc606[3] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5d4bf8066da3[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::schneider::kFzSchneiderVisaSwitch,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_5fd17bf75b70[1] = {
    &::zhc::schneider::kFzVisaKeyEvent,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_61b79aaa358b[14] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToHueAndSaturation,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_648a09e2c9de[7] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_64d15b06a8eb[2] = {
    &::zhc::generic::kFzIasContactAlarm,
    &::zhc::generic::kFzTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_65de77d439d6[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasContactAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_661ef024fe4a[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_66755e24bd18[3] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiManuContact,
    &::zhc::lumi::kFzLumiContact,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6758692495a4[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_67916bea1233[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasWaterLeakAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6860da4390dc[5] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzLock,
    &::zhc::generic::kFzLockProgrammingEvent,
    &::zhc::generic::kFzLockOperationEvent,
    &::zhc::generic::kFzLockUserStatusResponse,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_68c727302a67[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzElectricalMeasurement,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6c532360251e[3] = {
    &::zhc::lumi::kFzLumiBasicVoltage,   // lumi_basic: tag 1 voltage only (no meta.battery)
    &::zhc::lumi::kFzLumiCurtainPosition,
    &::zhc::lumi::kFzLumiCoverLift,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6c535e75ee98[4] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasCoAlarm,
    &::zhc::generic::kFzCO,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6cad9a01496f[1] = {
    &::zhc::generic::kFzDeviceTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6cba3fb74930[7] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorNoneRelayPos,
    &::zhc::tuya::kFzTuyaSwitchMode,
    &::zhc::tuya::kFzTuyaSceneAction,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_6cbf09984b06[28] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzPowerOnBehavior1,
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_COLOR_CTRL,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_712c2cddd49b[3] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::tuya::kFzTuyaCoverOptions,
    &::zhc::tuya::kFzTuyaCoverSwitchType,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_71b33c00f23d[6] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,            // brightness_step_up / _down
    &::zhc::generic::kFzCommandStepColorTemp,   // color_temperature_step_up / _down
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_72e83ea00280[11] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToHueAndSaturation,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_743a654f3d34[2] = {
    &::zhc::generic::kFzCoverPositionViaBrightness,
    &::zhc::generic::kFzCoverStateViaOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_74bc36794bc4[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_75517090c2dd[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,   // genOnOff 0x8002 moesStartUpOnOff
    &::zhc::tuya::kFzTuyaSwitchType,        // manuSpecificTuya3 (0xE001) 0xD030 switchType
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_77e59c824de8[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_78502ae3c07c[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_78b7cf9341b7[3] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::generic::kFzBattery, &::zhc::generic::kFzOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_79084e741f64[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasSmokeAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_7af3285a8060[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaSceneButton,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_7b253cd3edb6[13] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStepColorTemp,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToHueAndSaturation,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_7baa70ce26a9[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasCoAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_7fbfa93257c8[8] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMove,
    &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_862a4b8fafca[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_88b2b36a52a5[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_89f59da32564[1] = {
    &::zhc::generic::kFzIasWaterLeakAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8aca8393350d[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8b219f2b04fa[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBinaryInput,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8d0bbfc638c7[2] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8f4af27f7091[4] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8f68c5d7b9da[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8fb484600d28[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightModeLmh,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_8fffb46305b9[1] = {
    &::zhc::generic::kFzOccupancy,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_901c27f99797[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_919c5b186470[10] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_95210dd8174c[4] = {
    &::zhc::generic::kFzCommandCoverOpen,
    &::zhc::generic::kFzCommandCoverClose,
    &::zhc::generic::kFzCommandCoverStop,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9690f8645499[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzLevelConfig,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_970da5bf1140[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9786482256d7[3] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzOccupancy,
    &::zhc::generic::kFzIgnoreIlluminanceReport,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_98f9ba16372f[1] = {
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9b0b8c7b4daa[5] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzIasContactAlarm,
    &::zhc::generic::kFzIasAceArmWithTransaction,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9b1ea8054350[5] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaBrightness,
    &::zhc::generic::kFzColorTemperature, &::zhc::generic::kFzColor 
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9dccc2cd273a[1] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9eabf1b7d499[2] = {
    &::zhc::generic::kFzIlluminance,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_9eb04764ca59[2] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasContactAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a01f5b1e836a[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::generic::kFzLightingBallast,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a04649976f2f[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightModeLmh,
    &::zhc::tuya::kFzTuyaChildLock,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a086e7952ae8[2] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a405630330e4[4] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a51815a2c725[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a740c857e8a2[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior,   // genOnOff 0x4003 startUpOnOff
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a74573c17f3b[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_a9eab962d250[2] = {
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_aad60f3c3e0a[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSceneAction,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_afe516ffeea1[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b07cb0881549[4] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzLock,
    &::zhc::generic::kFzLockOperationEvent,
    &::zhc::generic::kFzLockProgrammingEvent,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b14bb8124d95[5] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzIlluminance,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b1744f3b84a6[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b5568e08bbc0[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b71b8c27640f[8] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b7e655ec14be[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasContactAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b86e8fbefe9e[2] = {
    &::zhc::generic::kFzEwelinkAction,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_b8ff6e8190ae[1] = {
    &::zhc::generic::kFzIasMotionAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_c0de791708df[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCoverPositionTiltZ2m,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_c3beb0a0745b[9] = {
    &::zhc::generic::kFzCommandRecall,
    &::zhc::generic::kFzCommandStore,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop, &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_c4f8ab1d05b7[14] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandOffWithEffect,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMoveToLevel,
    &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMove,
    &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStep,
    &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_c51f6278a745[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzLock,
    &::zhc::generic::kFzLockUserStatusResponse,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_c74c8bd2f56c[7] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandCoverOpen,
    &::zhc::generic::kFzCommandCoverClose,
    &::zhc::generic::kFzCommandCoverStop,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_ca19698ea3a4[4] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPressure,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_cad283c6efad[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_cdb660ffd97a[7] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_cf080985e15b[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d01bcdf579ad[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d01e3e72b3ed[4] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d0cb725b3952[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasContactAlarm,
    &::zhc::generic::kFzTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d2cc8d8fb161[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzLevelConfig,
    &::zhc::schneider::kFzSchneiderBallast,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d3310598a8ba[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaSwitchType,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d38c747c00fd[2] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiContact,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d429db556390[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaSwitchType,
    &::zhc::tuya::kFzTuyaBacklightSwitch,
    &::zhc::tuya::kFzTuyaIndicatorMode,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d49da701c225[1] = {
    &::zhc::generic::kFzCommandToggle,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d4b926b52e45[2] = {
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d524345cd2fe[1] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_d9bd99e62382[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandRecall,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_da9f8708c002[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_dace3ee88f61[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzMetering,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_dd40b8780201[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_de0b023ebe45[3] = {
    &::zhc::lumi::kFzLumiCoverLift,
    &::zhc::lumi::kFzLumiCurtainModeReverse,
    &::zhc::lumi::kFzLumiCurtainStates,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_de73725756eb[2] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::tuya::kFzTuyaCoverSwitchType,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_df16618d131c[1] = {
    &::zhc::generic::kFzIasGasAlarm2,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e03b09a219df[2] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e0918d427106[1] = {
    &::zhc::lumi::kFzLumiBasic,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e157c510208d[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasGenericAlarm,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e1d41be85ff7[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasZone,
    &::zhc::generic::kFzIasWdMaxDuration,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e46048aecd4e[15] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandToggle,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMove, &::zhc::generic::kFzCommandMoveWithOnOff,
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,
    &::zhc::generic::kFzCommandStop,
    &::zhc::generic::kFzCommandStopWithOnOff,
    &::zhc::generic::kFzCommandCoverOpen,
    &::zhc::generic::kFzCommandCoverClose,
    &::zhc::generic::kFzCommandCoverStop,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e60f893f872e[7] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
    &::zhc::generic::kFzCommandMoveToLevel, &::zhc::generic::kFzCommandMoveToLevelWithOnOff,
    &::zhc::generic::kFzCommandMoveToColorTemp,
    &::zhc::generic::kFzCommandMoveToColor,
    &::zhc::generic::kFzBattery,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e6860c9e344e[2] = {
 &::zhc::lumi::kFzLumiBasic, &::zhc::generic::kFzOnOff 
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e73841be1aa5[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::schneider::kFzSchneiderVisaMode,     // visaIndicatorMode only, as z2m
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e7cac6ef6ffc[3] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzIasMotionAlarm2,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e7fd42459e28[2] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzTemperature,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_e9d9dab04a22[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzLevelConfig,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_ead09f4f6bd2[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_eb243901e890[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior1,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_eb86fc10909e[2] = {
 &::zhc::generic::kFzBattery, &::zhc::generic::kFzIasZoneStatusChange 
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_eda2e1d9ad10[3] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_f46ba4b808b9[4] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOnBehavior2,
    &::zhc::tuya::kFzTuyaSceneAction,
    &::zhc::tuya::kFzTuyaIndicatorNoneRelayPos,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_f537961e0d25[2] = {
 &::zhc::tuya::kFzTuyaMcuSyncTime, &::zhc::tuya::kFzLegacyTuyaCover 
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_f6386ad55210[2] = {
    &::zhc::generic::kFzCommandOn,
    &::zhc::generic::kFzCommandOff,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_f66ba28307b8[2] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzThermostatZ2m,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_f8d3b2b2a47c[5] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzPowerOnBehavior1,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_fe037144ceea[6] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::generic::kFzPowerOnBehavior,
    &::zhc::generic::kFzColorTempStartup,
};
constexpr const ::zhc::FzConverter* kTbl_FzPtr_ff2ef457d4a4[1] = {
 &::zhc::lumi::kFzLumiDoorLockReport 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_006aafa05d90[4] = {
    {1, 0x0B04, 0x0505, 0x21, 10, 3600, 20, 0},
    {1, 0x0B04, 0x0508, 0x21, 10, 3600, 10, 0},
    {1, 0x0B04, 0x050B, 0x29, 10, 3600, 15, 0},
    {1, 0x0702, 0x0000, 0x25, 300, 3600, 257, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_00f9c9f6cae3[4] = {
    {35, 0x000F, 0x0067, 0x30, 0, 65000, 0, 0},    // reliability
    {35, 0x000F, 0x006F, 0x18, 0, 65000, 0, 0},    // statusFlags
    {35, 0x0001, 0x0020, 0x20, 3600, 65000, 10, 0}, // batteryVoltage
    {38, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},   // temperature
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_017f9a6836a2[1] = {
    {4, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_0c3ff98559ba[1] = {
    {2, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_0cd3bf6ad2e8[5] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0},
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 3600, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_0f7992194bac[1] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 14400, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_0fd9988d7f15[10] = {
    ZHC_METER_REPORTS_DEFAULT,
    ZHC_METER_REPORT(0x0B04, 0x0605, 0x21, 1, 65535, 1),
    ZHC_METER_REPORT(0x0B04, 0x0604, 0x21, 1, 65535, 1),
    ZHC_METER_REPORT(0x0B04, 0x0603, 0x21, 1, 65535, 1),
    ZHC_METER_REPORT(0x0B04, 0x0602, 0x21, 1, 65535, 1),
    ZHC_METER_REPORT(0x0B04, 0x0601, 0x21, 1, 65535, 1),
    ZHC_METER_REPORT(0x0B04, 0x0600, 0x21, 1, 65535, 1),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_101c846ff06a[5] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_10815a91b10a[3] = {
    {16, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {17, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {18, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_140de0011d42[6] = {
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},     // onOff
    ZHC_METER_REPORTS_DEFAULT,
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0300, 0x21, 10, 65000, 1000),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_1a604c5d64e9[1] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_1b4a55e417a2[3] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_1f68ea861737[4] = {
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_20325eaf0f85[4] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 10),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_2233c4d42053[2] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_243a053679c4[2] = {
    {0, 0x0402, 0x0000, 0x29, 300, 3600, 10, 0x0000},
    {1, 0x0001, 0x003E, 0x1B, 3600, 65000, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_26c9596c1086[1] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_29cd35437951[3] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {12, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_2b8e22fbb6ec[1] = {
 {0, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_2bd772a43c8e[5] = {
    ZHC_METER_REPORTS_DEFAULT,
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0300, 0x21, 10, 65000, 1000),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_2e35e6cf8e2f[3] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_2f3e0d630a03[3] = {
    { 1, 0x0006, 0x0000, 0x10, 0,    3600, 1, 0 },   // onOff (bool)
    { 1, 0x0008, 0x0000, 0x20, 5,    3600, 1, 0 },   // currentLevel (u8)
    { 1, 0x0300, 0x0007, 0x21, 5,    3600, 1, 0 },   // colorTemperature (u16)
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_36b2afb441a4[1] = {
 {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_36c97f400214[3] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_36cbdd4d71b2[3] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_37c6131bdf1c[2] = {
    {1, 0x0006, 0x0000, 0x10, 0, 0, 0, 0},
    {1, 0x0008, 0x0000, 0x20, 1, 0, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_39ad64a2754f[2] = {
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_39e375434933[3] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_3e30898b348a[2] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 10, 600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_4076d5c7a7ae[1] = {
 {4, 0xFD02, 0x0002, 0x29, 10, 3600, 1, 0x1201} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_424795519d1a[5] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_425e84064736[6] = {
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},
    {1, 0x0102, 0x0009, 0x20, 1, 65000, 1, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_443f8e02e511[2] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_4f6f47efc239[4] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},      // rmsVoltage
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},     // rmsCurrent
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},     // activePower
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},    // currentSummDelivered
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_56b8404c36bb[4] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_5af558b0d551[4] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_6266503c9ef1[3] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 10, 600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_63c7a4fa2f2f[3] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_646446af68f0[12] = {
    {5, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {5, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0x0000},
    {5, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {5, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {5, 0x0201, 0x0023, 0x30, 0, 3600, 0, 0x0000},
    {5, 0x0201, 0x0024, 0x21, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0x0000},
    {6, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {6, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {6, 0x0201, 0x0023, 0x30, 0, 3600, 0, 0x0000},
    {6, 0x0201, 0x0024, 0x21, 0, 3600, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_65ff52b7b4c6[6] = {
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0300, 0x21, 10, 65000, 10),
    ZHC_METER_REPORT(0x0B04, 0x0510, 0x28, 10, 65000, 10),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_674be34ff6a5[3] = {
    {1, 0x040D, 0x0000, 0x39, 10, 600, 0x358637BDu /* 1e-06 */, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_6d2e3a12ea39[5] = {
    {1, 0x0403, 0x0000, 0x29, 30, 1800, 1, 0x0000},
    {2, 0x0403, 0x0000, 0x29, 30, 1800, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_6d3052b90dd2[2] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 7200, 2, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 7200, 100, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_6e3c6be3eaaf[13] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_6f46ac449346[1] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_73ed82e06528[2] = {
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_759ab596c7a2[4] = {
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_763834aa42d0[10] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0008, 0x20, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {1, 0x0201, 0x0029, 0x19, 1, 65535, 0, 0x0000},
    {1, 0x0402, 0x0003, 0x21, 1, 65535, 1, 0x0000},
    {1, 0x0201, 0x0014, 0x29, 0, 3600, 10, 0x0000},
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_76ec449482f7[14] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0029, 0x19, 0, 3600, 0, 0},
    {1, 0x0201, 0x001C, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0010, 0x28, 0, 3600, 0, 0},
    {1, 0x0204, 0x0001, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0025, 0x18, 0, 3600, 0, 0},
    {1, 0x0201, 0xF000, 0x30, 0, 3600, 0, 0},
    {1, 0x0201, 0x0019, 0x28, 0, 3600, 0, 0},
    {1, 0x0201, 0x0015, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0016, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0x0001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF001, 0x29, 0, 3600, 0, 0},
    {1, 0x0201, 0xF002, 0x29, 0, 3600, 0, 0}
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_780289124023[1] = {
 {1, 0x0006, 0x0000, 0x10, 0, 300, 1, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_7842bf79123d[3] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 1, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 1, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_7edb2dd37146[6] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_804b074c73e0[4] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 5, 300, 10),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 5, 900, 10),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 5, 600, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 5, 1800, 50),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_82a67028f1c3[1] = {
 {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_839d6ecc059f[1] = {
    {1, 0x0702, 0x0400, 0x2A, 10, 3600, 2, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_83b016f35057[4] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 65000, 5),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 10),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_860434b6cadb[3] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 2, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 10, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 2, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_871bc096746e[1] = {
    {1, 0x0000, 0x0000, 0x20, 3600, 14400, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_8d99f6030099[4] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_8df786d27378[2] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_924463528152[3] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_9aa590c26d5c[8] = {
    {3, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 1, 120, 1, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 1, 120, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_9bcef902d44b[2] = {
    {1, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
    {1, 0x0702, 0x0000, 0x25, 10, 3600, 5, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_9d92d4f7ebdd[4] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 10, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_a03836a6f1db[1] = {
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_a1727c9ec89d[4] = {
    {1, 0x0001, 0x0021, 0x20, 0, 21600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 21600, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 21600, 0, 0x0000},
    {1, 0x0403, 0x0000, 0x29, 0, 21600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_a493547b2b1a[3] = {
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_a4e78ba4f2c9[3] = {
    {1, 0x0001, 0x0021, 0x20, 0, 21600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 21600, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 21600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_a5b600040075[3] = {
    {0, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0x0000},
    {0, 0x0400, 0x0000, 0x21, 0, 3600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ac00ff73d7d9[2] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ac55dc7317fa[1] = {
    {3, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_b46b136d518f[2] = {
    {1, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_b5359b2239e7[2] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
    {1, 0x0007, 0xF001, 0x30, 0, 65000, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_b71b29dd8b21[4] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_bd38f25cc925[3] = {
    {1, 0x0403, 0x0000, 0x29, 30, 1800, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_bf89a45b9e68[1] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_bf90b87791e1[1] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},   // onOff MIN..MAX
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_bfab3a8a009a[6] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_c0697de722f8[6] = {
    {1, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {2, 0x0402, 0x0000, 0x29, 30, 1800, 10, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 30, 1800, 10, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_c4869ebb9c16[1] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_c69bb76fe51d[4] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 600, 50),
    ZHC_METER_REPORT(0x0B04, 0x0508, 0x21, 10, 600, 500),
    ZHC_METER_REPORT(0x0B04, 0x0505, 0x21, 10, 600, 500),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 1800, 360000),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_cbed67a148ab[4] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 1, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 1, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_cec1104c91ab[2] = {
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
    {1, 0x0702, 0x0000, 0x25, 60, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ced8f435582b[1] = {
    {1, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_d259ebd52ca3[16] = {
    {3, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {3, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001C, 0x30, 1, 120, 1, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 10, 3600, 0, 0x0000},
    {3, 0x0201, 0x001E, 0x30, 1, 120, 1, 0x0000},
    {4, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0x0000},
    {4, 0x0201, 0x0000, 0x29, 60, 120, 50, 0x0000},
    {4, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0x0000},
    {4, 0x0201, 0x0012, 0x29, 1, 120, 50, 0x0000},
    {4, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0x0000},
    {4, 0x0201, 0x001C, 0x30, 1, 120, 1, 0x0000},
    {4, 0x0201, 0x001E, 0x30, 10, 3600, 0, 0x0000},
    {4, 0x0201, 0x001E, 0x30, 1, 120, 1, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_d4ef35758688[1] = {
    {1, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_d65391931f54[2] = {
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_db31d64b1a7a[8] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {5, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {6, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {7, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {8, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_db9f0859a303[1] = {
 {1, 0x0001, 0x0021, 0x20, 30, 1800, 1, 0x0000} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_dbdfe188fa2a[2] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e0a22b05061c[6] = {
    {1, 0x0408, 0x0000, 0x21, 600, 7200, 100, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 1, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 120, 3600, 25, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 300, 3600, 50, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 120, 3600, 25, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e0cc03def407[4] = {
    {10, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {11, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {10, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {11, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e1a959c8d698[2] = {
    {16, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {17, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e343cf5c47d7[4] = {
    {1, 0x0408, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 3600, 0, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e3f38c5b0fa3[5] = {
    {1, 0x0201, 0x0000, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x0012, 0x29, 0, 3600, 10, 0},
    {1, 0x0201, 0x001C, 0x30, 10, 3600, 0, 0},
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},
    {1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e6bf04130131[1] = {
 {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_e8b293dfcbf6[2] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ea509a10a563[4] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ef9779a34de7[2] = {
    {1, 0x0402, 0x0000, 0x29, 300, 3600, 10, 0x0000},
    {1, 0x0001, 0x003E, 0x1B, 3600, 65000, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_f1335402d9f8[2] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 21600, 0, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 3600, 21600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_f2bf3a08934a[3] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_f46a538da43f[2] = {
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 0, 3600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_f49d180c4e92[2] = {
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
    {1, 0x0B04, 0x050F, 0x21, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_f876cab142f4[5] = {
    {1, 0x0408, 0x0000, 0x21, 0, 21600, 0, 0x0000},
    {1, 0x0001, 0x0021, 0x20, 0, 21600, 0, 0x0000},
    {1, 0x0400, 0x0000, 0x21, 0, 21600, 0, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 0, 21600, 0, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 0, 21600, 0, 0x0000},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_fa2cea9fa098[2] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_fb2cf34c514e[1] = {
 {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0} 
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_fd664d80857d[1] = {
    {1, 0x0002, 0x0000, 0x29, 300, 3600, 1, 0},   // genDeviceTempCfg currentTemperature
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_fe4de27975bb[1] = {
    {11, 0x0702, 0x0400, 0x2A, 5, 3600, 1, 0},
};
constexpr ::zhc::ReportingSpec kTbl_ReportingSpec_ffae9024e534[2] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_020355400fa7[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint, &::zhc::generic::kTzThermostat,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_0563d594bd9d[2] = {
    &::zhc::tuya::kTzTuyaZm35hqSensitivity,
    &::zhc::tuya::kTzTuyaZm35hqKeepTime,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_0ce1798d3064[2] = {
 &::zhc::lumi::kTzLumiIasSensitivity, &::zhc::lumi::kTzLumiIasSelftest 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_11db53aab68e[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_14e892a6e0ee[1] = {
    &::zhc::generic::kTzWarning,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_19d4b7010b2f[1] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_1dd470428edb[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_20b22794e907[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorRedFix,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
    &::zhc::tuya::kTzTuyaColorPowerOnBehavior,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_27442aba7a8f[8] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaTs110eBrightness,
    &::zhc::tuya::kTzTuyaTs110eMinBrightness,
    &::zhc::tuya::kTzTuyaTs110eMaxBrightness,
    &::zhc::tuya::kTzTuyaTs110eLightType,
    &::zhc::tuya::kTzTuyaTs110eSwitchType,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::generic::kTzBrightnessMove,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_28405efcaf0a[3] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverTiltZ2m,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_2e779df98055[10] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzBrightnessMove,
    &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzColorTempMove,
    &::zhc::generic::kTzColorTempStep,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_2ece76e85490[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,   // W4: e.effect() (m.light effect: true)
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_301d5eb49ea3[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_30adc471e3bd[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_32b48ad4f011[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_32bc2369a979[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaBacklightMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_38eea61561e7[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_3c1c7c849c94[7] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_3e71f57af0b2[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_3fac369ad873[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_4024a06dfcef[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_41e783464c4c[2] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_443ad5afc325[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchType,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_46957d2265dd[3] = {
    &::zhc::generic::kTzLock,
    &::zhc::generic::kTzLockPinCode,
    &::zhc::generic::kTzLockSoundVolume,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_48053c3b5c8e[4] = {
    &::zhc::tuya::kTzTuyaTs110eSwitchType,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_4b374f0d7c6d[3] = {
    &::zhc::generic::kTzIasWarningReversed,
    &::zhc::generic::kTzIasWdMaxDuration,
    &::zhc::generic::kTzIasWdSquawk,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_4c36dbc2f445[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
    &::zhc::tuya::kTzTuyaIndicatorNoneRelayPos,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_4edc0fce1aa2[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_516091df3464[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_51aefdf04f72[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_54bd4aced025[2] = {
    &::zhc::lumi::kTzLumiSwitchClickMode,
    &::zhc::lumi::kTzLumiCommandMode,       // lumi_operation_mode_opple
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_5505e42ab7e2[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_574a31c69335[5] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatOccupiedCoolingSetpoint,
    &::zhc::generic::kTzThermostat,
    &::zhc::generic::kTzAcLouverPosition,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_59b7fb400af9[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_5c11cc35bc20[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_5da896df69fe[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_6088d2edae4f[2] = {
    &::zhc::generic::kTzIasWarningReversed,
    &::zhc::generic::kTzIasWdMaxDuration,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_61728e5837e4[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_66a8cf743409[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_6869019749ca[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_6cd4a81a5555[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_6eb790530ffc[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaRelayDinIndicator,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_6f27ff426c10[3] = {
 &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzEffect 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_735211ea034b[1] = {
    &::zhc::generic::kTzIasWarning,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_76be625c64f1[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_77c1cb326aa4[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_7822bac0e8c9[8] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_7adbe3fefd51[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_7c64a56f8268[7] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::generic::kTzColorOptionsExecuteIfOff,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_7cac3583d2dd[8] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp, &::zhc::generic::kTzColorRedFix,
    &::zhc::generic::kTzEffect, &::zhc::generic::kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_81d8bb5dc14d[1] = {
 &::zhc::lumi::kTzLumiDetectionInterval 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_821aefdeb245[1] = {
    &::zhc::lumi::kTzLumiSwitchClickMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8890c1dfeb21[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_894bf49fd072[1] = {
 &::zhc::generic::kTzIdentify 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8a11e8a4b117[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8a9e94317801[4] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzThermostat,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8bcd6559e54c[2] = {
    &::zhc::generic::kTzCoverPosition,
    &::zhc::tuya::kTzTuyaCoverSwitchType,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8e9a69d10b73[2] = {
    // z2m tz.cover_via_brightness, whole: position and state (W6-H3 fix 6; before position only, whole numbers).
    &::zhc::generic::kTzCoverViaBrightnessPositionZ2m, &::zhc::generic::kTzCoverViaBrightnessStateZ2m,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_8f56acc85d31[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_921aed7696db[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_95a6c5990caf[1] = {
    &::zhc::generic::kTzCoverPosition,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_95ac6c136760[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_96d35909d0a3[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzLevelConfig,
    &::zhc::schneider::kTzSchneiderBallastMin,
    &::zhc::schneider::kTzSchneiderBallastMax,
    &::zhc::schneider::kTzSchneiderDimmerMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_9ba8e77480d1[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_9cc913d4e08e[4] = {
    &::zhc::generic::kTzWarning,
    &::zhc::generic::kTzIasWdWarningSimple,
    &::zhc::generic::kTzIasWdSquawk,
    &::zhc::generic::kTzIasWdMaxDuration,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_9f9ca3da6b25[1] = {
 &::zhc::lumi::kTzLumiCommandMode 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_a06079ec0c00[4] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatTemperatureSetpointHold,
    &::zhc::generic::kTzThermostatTemperatureSetpointHoldDuration,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_a63239673614[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_a7250fc2dd6e[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_a8e9fe43cfa9[3] = {
    &::zhc::lumi::kTzLumiCurtainStop,
    &::zhc::lumi::kTzLumiCurtainState,
    &::zhc::lumi::kTzLumiCurtainPosition,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_a974d6790e1f[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_ab2197adacdb[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::schneider::kTzSchneiderIndicatorLuminance,
    &::zhc::schneider::kTzSchneiderIndicatorColor,
    &::zhc::schneider::kTzSchneiderIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_abef4ef67e7d[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_acc95e6087e4[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_ae0cb97a2d49[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_aeea8401dde4[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaSwitchType,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_b0db64784be9[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_b123291ee8c7[2] = {
 &::zhc::generic::kTzOnOff, &::zhc::lumi::kTzLumiPowerOutageMemoryBasic2 
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_b1929af6b56d[9] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionLift,
    &::zhc::lumi::kTzLumiCurtainModeReverse,
    &::zhc::lumi::kTzLumiCurtainSpeed,
    &::zhc::lumi::kTzLumiCurtainManualOpenClose,
    &::zhc::lumi::kTzLumiCurtainAdaptivePullingSpeed,
    &::zhc::lumi::kTzLumiCurtainManualStop,
    &::zhc::lumi::kTzLumiCurtainIdentifyBeep,
    &::zhc::lumi::kTzLumiCurtainLimitsCalibration,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_b1eb59ada71f[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_bf935a93a904[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_bfa29ea1fa85[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaSwitchMode,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_c0ec8806518d[3] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverTiltZ2m,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_c4415d407bea[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior2,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
    &::zhc::tuya::kTzTuyaIndicatorNoneRelayPos,
    &::zhc::tuya::kTzTuyaSwitchMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_c6df0dd1563c[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_c77af57048ee[14] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzEffectColorLoop,
    &::zhc::generic::kTzBrightnessMove,
    &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzColorTempMove,
    &::zhc::generic::kTzColorTempStep,
    &::zhc::generic::kTzHueSatMove,
    &::zhc::generic::kTzHueSatStep,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_c7bfa01cd089[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaIndicatorMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_ca63e20ae814[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_ceeb50f41f95[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_d03a9188e1e5[2] = {
    &::zhc::generic::kTzIasWarning,
    &::zhc::generic::kTzIasWdMaxDuration,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_d640e24badbd[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaSwitchType1141,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e0868bfd0e1b[3] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostat,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e0c7de040fc4[4] = {
    &::zhc::generic::kTzLock,
    &::zhc::generic::kTzLockPinCode,
    &::zhc::generic::kTzLockSoundVolume,
    &::zhc::generic::kTzLockAutoRelockTime,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e28200c0662f[2] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e38967c33b74[5] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    &::zhc::generic::kTzThermostatOccupiedCoolingSetpoint,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzThermostat,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e3bd4720d24f[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorRedFix,
    &::zhc::tuya::kTzTuyaDoNotDisturb,
    &::zhc::tuya::kTzTuyaColorPowerOnBehavior,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e62c03b3e549[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzPowerOnBehavior1,
    &::zhc::generic::kTzLevelConfig,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_e9be20ab669e[5] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_edf182ee8499[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f04e82ca4b2b[4] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f1215a9ecf8c[2] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionZ2m,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f1ffc82f72bc[2] = {
    &::zhc::generic::kTzLock,
    &::zhc::generic::kTzLockPinCode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f2b1f10ed91e[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f4a64f1dcd88[1] = {
    &::zhc::tuya::kTzTuyaOperationMode,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_f542f944a143[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightSwitch,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_fc9bfa4463a6[2] = {
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint, &::zhc::generic::kTzThermostat,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_fd194370de9c[3] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaChildLock,
};
constexpr const ::zhc::TzConverter* kTbl_TzPtr_ff9ce1ae0fec[6] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorTempStartup,
    &::zhc::generic::kTzEffect,
    &::zhc::generic::kTzPowerOnBehavior1,
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_0000e6801dd2[1] = {
    {"RGB Genie","ZGRC-KEY-013"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_0043e82adc4f[1] = {
    {"Sygonix","SY-6811314"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_0716a7e4e2a4[1] = {
    {"RTX","TS0601_RTX_DIN"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_0e674dc2b140[7] = {
    {"AVATTO","ME167"},
    {"AVATTO","ME168_1"},
    {"AVATTO","TRV06_1"},
    {"EARU","TRV06"},
    {"AVATTO","AVATTO_TRV06"},
    {"THALEOS","TRV06-AT"},
    {"Echos","Eco-4160"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_10518e686ca6[2] = {
    {"Tuya","ZT24"},
    {"Tuya","ZX24"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_12cd48365ff2[2] = {
    {"AVATTO","ME167_1"},
    {"AVATTO","TRV06_1b"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_14e1c2039615[18] = {
    {"Moes","ZS-SR-EUD-1"},
    {"Moes","MS-105Z"},
    {"Mercator Ikuü","SSWM-DIMZ"},
    {"Zemismart","ZN2S-US1-SD"},
    {"Mercator Ikuü","SSWRM-ZB"},
    {"Lonsonho","EDM-1ZBB-EU"},
    {"ION Industries","ID200W-ZIGB"},
    {"ION Industries","90.500.090"},
    {"ION Industries","90.500.040"},
    {"Lerlink","X706U"},
    {"Moes","ZS-EUD_1gang"},
    {"Larkkey","ZSTY-SM-1DMZG-EU"},
    {"Earda","EDM-1ZAA-EU"},
    {"Earda","EDM-1ZAB-EU"},
    {"Earda","EDM-1ZBA-EU"},
    {"Mercator Ikuü","SSWD01"},
    {"Moes","ZS-USD"},
    {"Moes","EDM-1ZBB-EU"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_193206c545ea[3] = {
    {"Moes","ZS-SR-EUD-2"},
    {"Moes","ZS-EUD_2gang"},
    {"Moes","MS-105B"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_1ae8555e4819[1] = {
    {"Tuya","PJ-1203-W"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_20742336628c[1] = {
    {"Wenzhou Taiye Electric","TAC7361C BI"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_28b4eddd8ff6[1] = {
    {"Sunricher","SR-ZG9001K8-DIM"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_2b8f547c4969[1] = {
    {"Nova Digital","FZB-4"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_2cbb533ee490[1] = {
    {"Nova Digital","ZTS-MM"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_32caec84af71[1] = {
    {"DYGSM","DY-RQ500A"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_3a067feeb18c[2] = {
    {"YPHIX","50208695"},
    {"Samotech","SM311"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_4405ca5d2786[3] = {
    {"Chayo","TOWSMR1-40A-AC"},
    {"Chayo","TOWSMR1-40A-A"},
    {"Chayo","TOWSMR1-20A-AC"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_4c30fc2ff26a[1] = {
    {"OWON","THS317-ET-EY"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_4c32f7f1edc9[2] = {
    {"Nova Digital","ZC-GM42"},
    {"Moes","ZC-LS02"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_4e5c2c145bc8[1] = {
    {"AVATTO","WT-100-BH"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_55e594390b51[1] = {
    {"Moes","TRV801"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_5c01d2694562[1] = {
    {"Moes","TRV801Z"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_5c6506d751bf[1] = {
    {"Chayo","TOSA1-01WXJAT2A"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_60247c6dca4b[2] = {
    {"Lincukoo","V06-Z10T"},
    {"Lincukoo","V04-Z20T"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_6888b5e8b813[1] = {
    {"SUTON","STB3L-125/ZJ"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_6bac95eace5c[2] = {
    {"id3","GTZ06"},
    {"AVATTO","TRV07"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_71312a29339c[4] = {
    {"Tuya","MTG275-ZB-RL"},
    {"Tuya","MTG035-ZB-RL"},
    {"Tuya","MTG235-ZB-RL"},
    {"QA","QASZ24R"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_7495c7e8a0ac[1] = {
    {"XOCA","DAC2161C"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_7a368d28919d[1] = {
    {"Sunricher","SR-ZG9101SAC-HP-SWITCH-B"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_7a51ff1a6819[2] = {
    {"Moes","ZM-105B-M"},
    {"KnockautX","FMD2C018"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_7eb180aebc1e[1] = {
    {"Moes","MS-105-M"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_7ffd8a1ba687[1] = {
    {"Nous","E8"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_8197580a853b[5] = {
    {"Ltech","TY-12-100-400-W1Z"},
    {"Ltech","TY-75-24-G2Z2"},
    {"Lifud","LF-AAZ012-0400-42"},
    {"Lifud","LF-GAZ150A6250-24"},
    {"Lifud","LF-GAZ150B6250-24"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_8451b08a21e7[3] = {
    {"Nous","L14"},
    {"NEO","NAS-WV05B2"},
    {"NEO","NAS-WV05B2-L"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_86ad0628dfca[1] = {
    {"iHseno","TY_24G_Sensor_V2"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_87f19c66379e[1] = {
 {"Liwokit", "Fan+Light-01"} 
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_8d3ecaf3e1d0[2] = {
    {"Immax","07527L"},
    {"Conecto","COZIGPMS"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_93851f613101[1] = {
    {"Tuya","LY-108"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_9456c8980154[1] = {
    {"Sunricher","SR-ZG9001K2-DIM"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_94b5f504ba42[2] = {
    {"Coswall","X99-G-kbFan-1g-ZG-LN-11"},
    {"Zemismart","ZN2S-RS1E-FL / ZN2S-US1U-FL"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_a1a2e9806d3a[1] = {
    {"Conecto","COZIGVS"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_a6c00eb43f27[2] = {
    {"Sber","SBDV-00185"},
    {"Moes","TRV801_1"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_ab432d6051da[2] = {
    {"GIEX","GX04"},
    {"GIEX","GX06"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_ac27743a6ec3[1] = {
    {"Tuya","TZE200_t3xd7l44"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_acca0d16f4b0[2] = {
    {"Hiking","DDS238-2"},
    {"Tuya","RC-MCB"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_ade302ad09bc[3] = {
    {"THALEOS","TH-P1Z"},
    {"RKHK","TH-P0Z"},
    {"MAZDA","MZTE1Z"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_ae3f6e411ea0[3] = {
    {"Moes","ZS-SR-EUD-3"},
    {"Zemismart","ZN2S-RS3E-DH"},
    {"Moes","ZS-EUD_3gang"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_ae4a892519fd[1] = {
    {"ELECTSMART","EST-120Z"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_b5a52adace9c[1] = {
    {"Lincukoo","W10-Z10T"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_bf3f7ec3e6df[10] = {
    {"Moes","ZTRV-ZX-TV01-MS"},
    {"Moes","TV01-ZB"},
    {"AlecoAir","HA-08_THERMO"},
    {"GIEX","TV06"},
    {"Moes","ZTRV-ZX-TV02"},
    {"EKF","ETT-8"},
    {"AVATTO","TRV06-1"},
    {"Tesla Smart","TSL-TRV-TV01ZG"},
    {"Tesla Smart","TSL-TRV-TV05ZG"},
    {"Unknown/id3.pl","GTZ08"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_c20459d4c1f7[1] = {
    {"Lerlink","T2-Z67/T2-W67"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_c655cf8b0df6[1] = {
    {"Nous","E10"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_cf2b8078b6d8[1] = {
    {"Adaprox","TS0001_fingerbot_1"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_d7839b0f6438[1] = {
    {"Wenzhi","WZ-M100-W"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_d93f6be9c345[1] = {
    {"Zemismart","ZM25R3"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_e278587736da[2] = {
{"Tuya","ZY-M100-L"},{"Moes","ZSS-QY-HP"}
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_e86695bc325f[1] = {
    {"Sunricher","SR-ZG9001K4-DIM2"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_f6d82b53ade2[1] = {
    {"Tuya","BAC-003"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_fcd8241c9ca6[2] = {
    {"ONENUO","TH05Z"},
    {"Tuya","TZE284_cwyqwqbf"},
};
constexpr ::zhc::WhiteLabel kTbl_WhiteLabel_fd1e66db7d49[1] = {
    {"MatSee Plus","DAC2161C"},
};
}  // namespace zhc::shared_tables
