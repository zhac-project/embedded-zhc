// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Diyruz DIYRuZ_FreePad — DiY 8/12/20 button keypad.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// switch_actions_button_10: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_11: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_12: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_13: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_14: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_15: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_16: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_17: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_18: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_19: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_1: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_20: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_2: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_3: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_4: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_5: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_6: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_7: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_8: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_9: z2m decodes it from read responses only; reports decode too.
// switch_type_button_10: z2m decodes it from read responses only; reports decode too.
// switch_type_button_11: z2m decodes it from read responses only; reports decode too.
// switch_type_button_12: z2m decodes it from read responses only; reports decode too.
// switch_type_button_13: z2m decodes it from read responses only; reports decode too.
// switch_type_button_14: z2m decodes it from read responses only; reports decode too.
// switch_type_button_15: z2m decodes it from read responses only; reports decode too.
// switch_type_button_16: z2m decodes it from read responses only; reports decode too.
// switch_type_button_17: z2m decodes it from read responses only; reports decode too.
// switch_type_button_18: z2m decodes it from read responses only; reports decode too.
// switch_type_button_19: z2m decodes it from read responses only; reports decode too.
// switch_type_button_1: z2m decodes it from read responses only; reports decode too.
// switch_type_button_20: z2m decodes it from read responses only; reports decode too.
// switch_type_button_2: z2m decodes it from read responses only; reports decode too.
// switch_type_button_3: z2m decodes it from read responses only; reports decode too.
// switch_type_button_4: z2m decodes it from read responses only; reports decode too.
// switch_type_button_5: z2m decodes it from read responses only; reports decode too.
// switch_type_button_6: z2m decodes it from read responses only; reports decode too.
// switch_type_button_7: z2m decodes it from read responses only; reports decode too.
// switch_type_button_8: z2m decodes it from read responses only; reports decode too.
// switch_type_button_9: z2m decodes it from read responses only; reports decode too.
// z2m-source: diyruz.ts #DIYRuZ_FreePad.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::diyruz {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"button_1_hold", 0}, {"button_1_single", 1}, {"button_1_double", 2}, {"button_1_triple", 3}, {"button_1_quadruple", 4}, {"button_1_release", 255} };
constexpr ZclWriteLookup kLk_1[] = { {"button_2_hold", 0}, {"button_2_single", 1}, {"button_2_double", 2}, {"button_2_triple", 3}, {"button_2_quadruple", 4}, {"button_2_release", 255} };
constexpr ZclWriteLookup kLk_2[] = { {"button_3_hold", 0}, {"button_3_single", 1}, {"button_3_double", 2}, {"button_3_triple", 3}, {"button_3_quadruple", 4}, {"button_3_release", 255} };
constexpr ZclWriteLookup kLk_3[] = { {"button_4_hold", 0}, {"button_4_single", 1}, {"button_4_double", 2}, {"button_4_triple", 3}, {"button_4_quadruple", 4}, {"button_4_release", 255} };
constexpr ZclWriteLookup kLk_4[] = { {"button_5_hold", 0}, {"button_5_single", 1}, {"button_5_double", 2}, {"button_5_triple", 3}, {"button_5_quadruple", 4}, {"button_5_release", 255} };
constexpr ZclWriteLookup kLk_5[] = { {"button_6_hold", 0}, {"button_6_single", 1}, {"button_6_double", 2}, {"button_6_triple", 3}, {"button_6_quadruple", 4}, {"button_6_release", 255} };
constexpr ZclWriteLookup kLk_6[] = { {"button_7_hold", 0}, {"button_7_single", 1}, {"button_7_double", 2}, {"button_7_triple", 3}, {"button_7_quadruple", 4}, {"button_7_release", 255} };
constexpr ZclWriteLookup kLk_7[] = { {"button_8_hold", 0}, {"button_8_single", 1}, {"button_8_double", 2}, {"button_8_triple", 3}, {"button_8_quadruple", 4}, {"button_8_release", 255} };
constexpr ZclWriteLookup kLk_8[] = { {"button_9_hold", 0}, {"button_9_single", 1}, {"button_9_double", 2}, {"button_9_triple", 3}, {"button_9_quadruple", 4}, {"button_9_release", 255} };
constexpr ZclWriteLookup kLk_9[] = { {"button_10_hold", 0}, {"button_10_single", 1}, {"button_10_double", 2}, {"button_10_triple", 3}, {"button_10_quadruple", 4}, {"button_10_release", 255} };
constexpr ZclWriteLookup kLk_10[] = { {"button_11_hold", 0}, {"button_11_single", 1}, {"button_11_double", 2}, {"button_11_triple", 3}, {"button_11_quadruple", 4}, {"button_11_release", 255} };
constexpr ZclWriteLookup kLk_11[] = { {"button_12_hold", 0}, {"button_12_single", 1}, {"button_12_double", 2}, {"button_12_triple", 3}, {"button_12_quadruple", 4}, {"button_12_release", 255} };
constexpr ZclWriteLookup kLk_12[] = { {"button_13_hold", 0}, {"button_13_single", 1}, {"button_13_double", 2}, {"button_13_triple", 3}, {"button_13_quadruple", 4}, {"button_13_release", 255} };
constexpr ZclWriteLookup kLk_13[] = { {"button_14_hold", 0}, {"button_14_single", 1}, {"button_14_double", 2}, {"button_14_triple", 3}, {"button_14_quadruple", 4}, {"button_14_release", 255} };
constexpr ZclWriteLookup kLk_14[] = { {"button_15_hold", 0}, {"button_15_single", 1}, {"button_15_double", 2}, {"button_15_triple", 3}, {"button_15_quadruple", 4}, {"button_15_release", 255} };
constexpr ZclWriteLookup kLk_15[] = { {"button_16_hold", 0}, {"button_16_single", 1}, {"button_16_double", 2}, {"button_16_triple", 3}, {"button_16_quadruple", 4}, {"button_16_release", 255} };
constexpr ZclWriteLookup kLk_16[] = { {"button_17_hold", 0}, {"button_17_single", 1}, {"button_17_double", 2}, {"button_17_triple", 3}, {"button_17_quadruple", 4}, {"button_17_release", 255} };
constexpr ZclWriteLookup kLk_17[] = { {"button_18_hold", 0}, {"button_18_single", 1}, {"button_18_double", 2}, {"button_18_triple", 3}, {"button_18_quadruple", 4}, {"button_18_release", 255} };
constexpr ZclWriteLookup kLk_18[] = { {"button_19_hold", 0}, {"button_19_single", 1}, {"button_19_double", 2}, {"button_19_triple", 3}, {"button_19_quadruple", 4}, {"button_19_release", 255} };
constexpr ZclWriteLookup kLk_19[] = { {"button_20_hold", 0}, {"button_20_single", 1}, {"button_20_double", 2}, {"button_20_triple", 3}, {"button_20_quadruple", 4}, {"button_20_release", 255} };
constexpr ZclWriteLookup kLk_20[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2} };
constexpr ZclWriteLookup kLk_22[] = { {"on", 0}, {"off", 1}, {"toggle", 2} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "action", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0x0055, "action", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap1), 2);
constexpr ZclAttrRow kRows2[] = { {0x0055, "action", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap2), 3);
constexpr ZclAttrRow kRows3[] = { {0x0055, "action", 1, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap3), 4);
constexpr ZclAttrRow kRows4[] = { {0x0055, "action", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap4), 5);
constexpr ZclAttrRow kRows5[] = { {0x0055, "action", 1, kLk_5, sizeof(kLk_5) / sizeof(kLk_5[0])} };
constexpr ZclAttrMap kMap5{kRows5, sizeof(kRows5) / sizeof(kRows5[0]), 0x0000};
constexpr FzConverter kFzA5 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap5), 6);
constexpr ZclAttrRow kRows6[] = { {0x0055, "action", 1, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])} };
constexpr ZclAttrMap kMap6{kRows6, sizeof(kRows6) / sizeof(kRows6[0]), 0x0000};
constexpr FzConverter kFzA6 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap6), 7);
constexpr ZclAttrRow kRows7[] = { {0x0055, "action", 1, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0])} };
constexpr ZclAttrMap kMap7{kRows7, sizeof(kRows7) / sizeof(kRows7[0]), 0x0000};
constexpr FzConverter kFzA7 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap7), 8);
constexpr ZclAttrRow kRows8[] = { {0x0055, "action", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])} };
constexpr ZclAttrMap kMap8{kRows8, sizeof(kRows8) / sizeof(kRows8[0]), 0x0000};
constexpr FzConverter kFzA8 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap8), 9);
constexpr ZclAttrRow kRows9[] = { {0x0055, "action", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])} };
constexpr ZclAttrMap kMap9{kRows9, sizeof(kRows9) / sizeof(kRows9[0]), 0x0000};
constexpr FzConverter kFzA9 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap9), 10);
constexpr ZclAttrRow kRows10[] = { {0x0055, "action", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap10{kRows10, sizeof(kRows10) / sizeof(kRows10[0]), 0x0000};
constexpr FzConverter kFzA10 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap10), 11);
constexpr ZclAttrRow kRows11[] = { {0x0055, "action", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])} };
constexpr ZclAttrMap kMap11{kRows11, sizeof(kRows11) / sizeof(kRows11[0]), 0x0000};
constexpr FzConverter kFzA11 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap11), 12);
constexpr ZclAttrRow kRows12[] = { {0x0055, "action", 1, kLk_12, sizeof(kLk_12) / sizeof(kLk_12[0])} };
constexpr ZclAttrMap kMap12{kRows12, sizeof(kRows12) / sizeof(kRows12[0]), 0x0000};
constexpr FzConverter kFzA12 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap12), 13);
constexpr ZclAttrRow kRows13[] = { {0x0055, "action", 1, kLk_13, sizeof(kLk_13) / sizeof(kLk_13[0])} };
constexpr ZclAttrMap kMap13{kRows13, sizeof(kRows13) / sizeof(kRows13[0]), 0x0000};
constexpr FzConverter kFzA13 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap13), 14);
constexpr ZclAttrRow kRows14[] = { {0x0055, "action", 1, kLk_14, sizeof(kLk_14) / sizeof(kLk_14[0])} };
constexpr ZclAttrMap kMap14{kRows14, sizeof(kRows14) / sizeof(kRows14[0]), 0x0000};
constexpr FzConverter kFzA14 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap14), 15);
constexpr ZclAttrRow kRows15[] = { {0x0055, "action", 1, kLk_15, sizeof(kLk_15) / sizeof(kLk_15[0])} };
constexpr ZclAttrMap kMap15{kRows15, sizeof(kRows15) / sizeof(kRows15[0]), 0x0000};
constexpr FzConverter kFzA15 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap15), 16);
constexpr ZclAttrRow kRows16[] = { {0x0055, "action", 1, kLk_16, sizeof(kLk_16) / sizeof(kLk_16[0])} };
constexpr ZclAttrMap kMap16{kRows16, sizeof(kRows16) / sizeof(kRows16[0]), 0x0000};
constexpr FzConverter kFzA16 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap16), 17);
constexpr ZclAttrRow kRows17[] = { {0x0055, "action", 1, kLk_17, sizeof(kLk_17) / sizeof(kLk_17[0])} };
constexpr ZclAttrMap kMap17{kRows17, sizeof(kRows17) / sizeof(kRows17[0]), 0x0000};
constexpr FzConverter kFzA17 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap17), 18);
constexpr ZclAttrRow kRows18[] = { {0x0055, "action", 1, kLk_18, sizeof(kLk_18) / sizeof(kLk_18[0])} };
constexpr ZclAttrMap kMap18{kRows18, sizeof(kRows18) / sizeof(kRows18[0]), 0x0000};
constexpr FzConverter kFzA18 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap18), 19);
constexpr ZclAttrRow kRows19[] = { {0x0055, "action", 1, kLk_19, sizeof(kLk_19) / sizeof(kLk_19[0])} };
constexpr ZclAttrMap kMap19{kRows19, sizeof(kRows19) / sizeof(kRows19[0]), 0x0000};
constexpr FzConverter kFzA19 = on_endpoint(zcl_attr_fz("genMultistateInput", &kMap19), 20);
constexpr ZclAttrRow kRows20[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap20{kRows20, sizeof(kRows20) / sizeof(kRows20[0]), 0x0000};
constexpr FzConverter kFzA20 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap20), 1);
constexpr ZclAttrRow kRows21[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap21{kRows21, sizeof(kRows21) / sizeof(kRows21[0]), 0x0000};
constexpr FzConverter kFzA21 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap21), 2);
constexpr ZclAttrRow kRows22[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap22{kRows22, sizeof(kRows22) / sizeof(kRows22[0]), 0x0000};
constexpr FzConverter kFzA22 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap22), 3);
constexpr ZclAttrRow kRows23[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap23{kRows23, sizeof(kRows23) / sizeof(kRows23[0]), 0x0000};
constexpr FzConverter kFzA23 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap23), 4);
constexpr ZclAttrRow kRows24[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap24{kRows24, sizeof(kRows24) / sizeof(kRows24[0]), 0x0000};
constexpr FzConverter kFzA24 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap24), 5);
constexpr ZclAttrRow kRows25[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap25{kRows25, sizeof(kRows25) / sizeof(kRows25[0]), 0x0000};
constexpr FzConverter kFzA25 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap25), 6);
constexpr ZclAttrRow kRows26[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap26{kRows26, sizeof(kRows26) / sizeof(kRows26[0]), 0x0000};
constexpr FzConverter kFzA26 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap26), 7);
constexpr ZclAttrRow kRows27[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap27{kRows27, sizeof(kRows27) / sizeof(kRows27[0]), 0x0000};
constexpr FzConverter kFzA27 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap27), 8);
constexpr ZclAttrRow kRows28[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap28{kRows28, sizeof(kRows28) / sizeof(kRows28[0]), 0x0000};
constexpr FzConverter kFzA28 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap28), 9);
constexpr ZclAttrRow kRows29[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap29{kRows29, sizeof(kRows29) / sizeof(kRows29[0]), 0x0000};
constexpr FzConverter kFzA29 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap29), 10);
constexpr ZclAttrRow kRows30[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap30{kRows30, sizeof(kRows30) / sizeof(kRows30[0]), 0x0000};
constexpr FzConverter kFzA30 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap30), 11);
constexpr ZclAttrRow kRows31[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap31{kRows31, sizeof(kRows31) / sizeof(kRows31[0]), 0x0000};
constexpr FzConverter kFzA31 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap31), 12);
constexpr ZclAttrRow kRows32[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap32{kRows32, sizeof(kRows32) / sizeof(kRows32[0]), 0x0000};
constexpr FzConverter kFzA32 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap32), 13);
constexpr ZclAttrRow kRows33[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap33{kRows33, sizeof(kRows33) / sizeof(kRows33[0]), 0x0000};
constexpr FzConverter kFzA33 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap33), 14);
constexpr ZclAttrRow kRows34[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap34{kRows34, sizeof(kRows34) / sizeof(kRows34[0]), 0x0000};
constexpr FzConverter kFzA34 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap34), 15);
constexpr ZclAttrRow kRows35[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap35{kRows35, sizeof(kRows35) / sizeof(kRows35[0]), 0x0000};
constexpr FzConverter kFzA35 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap35), 16);
constexpr ZclAttrRow kRows36[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap36{kRows36, sizeof(kRows36) / sizeof(kRows36[0]), 0x0000};
constexpr FzConverter kFzA36 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap36), 17);
constexpr ZclAttrRow kRows37[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap37{kRows37, sizeof(kRows37) / sizeof(kRows37[0]), 0x0000};
constexpr FzConverter kFzA37 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap37), 18);
constexpr ZclAttrRow kRows38[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap38{kRows38, sizeof(kRows38) / sizeof(kRows38[0]), 0x0000};
constexpr FzConverter kFzA38 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap38), 19);
constexpr ZclAttrRow kRows39[] = { {0x0000, "switch_type", 1, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])}, {0x0010, "switch_actions", 1, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0])} };
constexpr ZclAttrMap kMap39{kRows39, sizeof(kRows39) / sizeof(kRows39[0]), 0x0000};
constexpr FzConverter kFzA39 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap39), 20);
constexpr ZclWriteSpec kSpec0{"switch_type", 0x0000, 0x30, 0x0000, kLk_20, sizeof(kLk_20) / sizeof(kLk_20[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec0);
constexpr ZclWriteSpec kSpec1{"switch_actions", 0x0010, 0x30, 0x0000, kLk_22, sizeof(kLk_22) / sizeof(kLk_22[0]), ::zhc::generic::kZclWriteFlagNaNNonValue | ::zhc::generic::kZclWriteLookupElseNumber, 1, 0, 2};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec1);
constexpr const char* kV_action[] = { "*_single", "*_double", "*_triple", "*_quadruple", "*_release", "*_hold" };
constexpr const char* kV_switch_type_button_1[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_1[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_2[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_2[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_3[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_3[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_4[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_4[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_5[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_5[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_6[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_6[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_7[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_7[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_8[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_8[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_9[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_9[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_10[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_10[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_11[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_11[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_12[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_12[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_13[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_13[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_14[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_14[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_15[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_15[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_16[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_16[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_17[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_17[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_18[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_18[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_19[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_19[] = { "on", "off", "toggle" };
constexpr const char* kV_switch_type_button_20[] = { "toggle", "momentary", "multifunction" };
constexpr const char* kV_switch_actions_button_20[] = { "on", "off", "toggle" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
    &kFzA5,
    &kFzA6,
    &kFzA7,
    &kFzA8,
    &kFzA9,
    &kFzA10,
    &kFzA11,
    &kFzA12,
    &kFzA13,
    &kFzA14,
    &kFzA15,
    &kFzA16,
    &kFzA17,
    &kFzA18,
    &kFzA19,
    &kFzA20,
    &kFzA21,
    &kFzA22,
    &kFzA23,
    &kFzA24,
    &kFzA25,
    &kFzA26,
    &kFzA27,
    &kFzA28,
    &kFzA29,
    &kFzA30,
    &kFzA31,
    &kFzA32,
    &kFzA33,
    &kFzA34,
    &kFzA35,
    &kFzA36,
    &kFzA37,
    &kFzA38,
    &kFzA39,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kV_action, sizeof(kV_action) / sizeof(kV_action[0]), ExposeCategory::Diagnostic},
    {"switch_type_button_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_1, sizeof(kV_switch_type_button_1) / sizeof(kV_switch_type_button_1[0]), ExposeCategory::State},
    {"switch_actions_button_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_1, sizeof(kV_switch_actions_button_1) / sizeof(kV_switch_actions_button_1[0]), ExposeCategory::State},
    {"switch_type_button_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_2, sizeof(kV_switch_type_button_2) / sizeof(kV_switch_type_button_2[0]), ExposeCategory::State},
    {"switch_actions_button_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_2, sizeof(kV_switch_actions_button_2) / sizeof(kV_switch_actions_button_2[0]), ExposeCategory::State},
    {"switch_type_button_3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_3, sizeof(kV_switch_type_button_3) / sizeof(kV_switch_type_button_3[0]), ExposeCategory::State},
    {"switch_actions_button_3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_3, sizeof(kV_switch_actions_button_3) / sizeof(kV_switch_actions_button_3[0]), ExposeCategory::State},
    {"switch_type_button_4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_4, sizeof(kV_switch_type_button_4) / sizeof(kV_switch_type_button_4[0]), ExposeCategory::State},
    {"switch_actions_button_4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_4, sizeof(kV_switch_actions_button_4) / sizeof(kV_switch_actions_button_4[0]), ExposeCategory::State},
    {"switch_type_button_5", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_5, sizeof(kV_switch_type_button_5) / sizeof(kV_switch_type_button_5[0]), ExposeCategory::State},
    {"switch_actions_button_5", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_5, sizeof(kV_switch_actions_button_5) / sizeof(kV_switch_actions_button_5[0]), ExposeCategory::State},
    {"switch_type_button_6", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_6, sizeof(kV_switch_type_button_6) / sizeof(kV_switch_type_button_6[0]), ExposeCategory::State},
    {"switch_actions_button_6", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_6, sizeof(kV_switch_actions_button_6) / sizeof(kV_switch_actions_button_6[0]), ExposeCategory::State},
    {"switch_type_button_7", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_7, sizeof(kV_switch_type_button_7) / sizeof(kV_switch_type_button_7[0]), ExposeCategory::State},
    {"switch_actions_button_7", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_7, sizeof(kV_switch_actions_button_7) / sizeof(kV_switch_actions_button_7[0]), ExposeCategory::State},
    {"switch_type_button_8", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_8, sizeof(kV_switch_type_button_8) / sizeof(kV_switch_type_button_8[0]), ExposeCategory::State},
    {"switch_actions_button_8", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_8, sizeof(kV_switch_actions_button_8) / sizeof(kV_switch_actions_button_8[0]), ExposeCategory::State},
    {"switch_type_button_9", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_9, sizeof(kV_switch_type_button_9) / sizeof(kV_switch_type_button_9[0]), ExposeCategory::State},
    {"switch_actions_button_9", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_9, sizeof(kV_switch_actions_button_9) / sizeof(kV_switch_actions_button_9[0]), ExposeCategory::State},
    {"switch_type_button_10", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_10, sizeof(kV_switch_type_button_10) / sizeof(kV_switch_type_button_10[0]), ExposeCategory::State},
    {"switch_actions_button_10", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_10, sizeof(kV_switch_actions_button_10) / sizeof(kV_switch_actions_button_10[0]), ExposeCategory::State},
    {"switch_type_button_11", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_11, sizeof(kV_switch_type_button_11) / sizeof(kV_switch_type_button_11[0]), ExposeCategory::State},
    {"switch_actions_button_11", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_11, sizeof(kV_switch_actions_button_11) / sizeof(kV_switch_actions_button_11[0]), ExposeCategory::State},
    {"switch_type_button_12", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_12, sizeof(kV_switch_type_button_12) / sizeof(kV_switch_type_button_12[0]), ExposeCategory::State},
    {"switch_actions_button_12", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_12, sizeof(kV_switch_actions_button_12) / sizeof(kV_switch_actions_button_12[0]), ExposeCategory::State},
    {"switch_type_button_13", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_13, sizeof(kV_switch_type_button_13) / sizeof(kV_switch_type_button_13[0]), ExposeCategory::State},
    {"switch_actions_button_13", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_13, sizeof(kV_switch_actions_button_13) / sizeof(kV_switch_actions_button_13[0]), ExposeCategory::State},
    {"switch_type_button_14", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_14, sizeof(kV_switch_type_button_14) / sizeof(kV_switch_type_button_14[0]), ExposeCategory::State},
    {"switch_actions_button_14", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_14, sizeof(kV_switch_actions_button_14) / sizeof(kV_switch_actions_button_14[0]), ExposeCategory::State},
    {"switch_type_button_15", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_15, sizeof(kV_switch_type_button_15) / sizeof(kV_switch_type_button_15[0]), ExposeCategory::State},
    {"switch_actions_button_15", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_15, sizeof(kV_switch_actions_button_15) / sizeof(kV_switch_actions_button_15[0]), ExposeCategory::State},
    {"switch_type_button_16", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_16, sizeof(kV_switch_type_button_16) / sizeof(kV_switch_type_button_16[0]), ExposeCategory::State},
    {"switch_actions_button_16", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_16, sizeof(kV_switch_actions_button_16) / sizeof(kV_switch_actions_button_16[0]), ExposeCategory::State},
    {"switch_type_button_17", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_17, sizeof(kV_switch_type_button_17) / sizeof(kV_switch_type_button_17[0]), ExposeCategory::State},
    {"switch_actions_button_17", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_17, sizeof(kV_switch_actions_button_17) / sizeof(kV_switch_actions_button_17[0]), ExposeCategory::State},
    {"switch_type_button_18", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_18, sizeof(kV_switch_type_button_18) / sizeof(kV_switch_type_button_18[0]), ExposeCategory::State},
    {"switch_actions_button_18", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_18, sizeof(kV_switch_actions_button_18) / sizeof(kV_switch_actions_button_18[0]), ExposeCategory::State},
    {"switch_type_button_19", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_19, sizeof(kV_switch_type_button_19) / sizeof(kV_switch_type_button_19[0]), ExposeCategory::State},
    {"switch_actions_button_19", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_19, sizeof(kV_switch_actions_button_19) / sizeof(kV_switch_actions_button_19[0]), ExposeCategory::State},
    {"switch_type_button_20", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_type_button_20, sizeof(kV_switch_type_button_20) / sizeof(kV_switch_type_button_20[0]), ExposeCategory::State},
    {"switch_actions_button_20", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kV_switch_actions_button_20, sizeof(kV_switch_actions_button_20) / sizeof(kV_switch_actions_button_20[0]), ExposeCategory::State},
};
// z2m binds genMultistateInput on every endpoint whose output clusters list it (the button endpoints, 1..20);
// optional rows, so a pad with fewer keys does not abort the configure.
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0012}, {2, 0x0012}, {3, 0x0012}, {4, 0x0012}, {5, 0x0012}, {6, 0x0012}, {7, 0x0012}, {8, 0x0012}, {9, 0x0012}, {10, 0x0012}, {11, 0x0012}, {12, 0x0012}, {13, 0x0012}, {14, 0x0012}, {15, 0x0012}, {16, 0x0012}, {17, 0x0012}, {18, 0x0012}, {19, 0x0012}, {20, 0x0012} };
constexpr std::uint8_t kBindOptional = sizeof(kBind) / sizeof(kBind[0]) - 1;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_f46a538da43f;
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"button_1", 1}, {"button_2", 2}, {"button_3", 3}, {"button_4", 4}, {"button_5", 5}, {"button_6", 6}, {"button_7", 7}, {"button_8", 8}, {"button_9", 9}, {"button_10", 10}, {"button_11", 11}, {"button_12", 12}, {"button_13", 13}, {"button_14", 14}, {"button_15", 15}, {"button_16", 16}, {"button_17", 17}, {"button_18", 18}, {"button_19", 19}, {"button_20", 20} };
constexpr const char* kSkip[] = { "action", "battery" };
constexpr const char* kModels[] = { "DIYRuZ_FreePad", "FreePadLeTV8" };

}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_FreePad{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_FreePad", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]), .bindings_optional_count=kBindOptional,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};

}  // namespace zhc::devices::diyruz
