// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Diyruz FreePad_LeTV_8 — LeTV 8key FreePad mod.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// switch_actions_button_1: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_2: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_3: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_4: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_5: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_6: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_7: z2m decodes it from read responses only; reports decode too.
// switch_actions_button_8: z2m decodes it from read responses only; reports decode too.
// switch_type_button_1: z2m decodes it from read responses only; reports decode too.
// switch_type_button_2: z2m decodes it from read responses only; reports decode too.
// switch_type_button_3: z2m decodes it from read responses only; reports decode too.
// switch_type_button_4: z2m decodes it from read responses only; reports decode too.
// switch_type_button_5: z2m decodes it from read responses only; reports decode too.
// switch_type_button_6: z2m decodes it from read responses only; reports decode too.
// switch_type_button_7: z2m decodes it from read responses only; reports decode too.
// switch_type_button_8: z2m decodes it from read responses only; reports decode too.
// z2m-source: diyruz.ts #FreePad_LeTV_8.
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
constexpr ZclWriteLookup kLk_8[] = { {"toggle", 0}, {"momentary", 1}, {"multifunction", 2} };
constexpr ZclWriteLookup kLk_10[] = { {"on", 0}, {"off", 1}, {"toggle", 2} };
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
constexpr ZclAttrRow kRows8[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap8{kRows8, sizeof(kRows8) / sizeof(kRows8[0]), 0x0000};
constexpr FzConverter kFzA8 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap8), 1);
constexpr ZclAttrRow kRows9[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap9{kRows9, sizeof(kRows9) / sizeof(kRows9[0]), 0x0000};
constexpr FzConverter kFzA9 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap9), 2);
constexpr ZclAttrRow kRows10[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap10{kRows10, sizeof(kRows10) / sizeof(kRows10[0]), 0x0000};
constexpr FzConverter kFzA10 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap10), 3);
constexpr ZclAttrRow kRows11[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap11{kRows11, sizeof(kRows11) / sizeof(kRows11[0]), 0x0000};
constexpr FzConverter kFzA11 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap11), 4);
constexpr ZclAttrRow kRows12[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap12{kRows12, sizeof(kRows12) / sizeof(kRows12[0]), 0x0000};
constexpr FzConverter kFzA12 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap12), 5);
constexpr ZclAttrRow kRows13[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap13{kRows13, sizeof(kRows13) / sizeof(kRows13[0]), 0x0000};
constexpr FzConverter kFzA13 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap13), 6);
constexpr ZclAttrRow kRows14[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap14{kRows14, sizeof(kRows14) / sizeof(kRows14[0]), 0x0000};
constexpr FzConverter kFzA14 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap14), 7);
constexpr ZclAttrRow kRows15[] = { {0x0000, "switch_type", 1, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])}, {0x0010, "switch_actions", 1, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0])} };
constexpr ZclAttrMap kMap15{kRows15, sizeof(kRows15) / sizeof(kRows15[0]), 0x0000};
constexpr FzConverter kFzA15 = on_endpoint(zcl_attr_fz("genOnOffSwitchCfg", &kMap15), 8);
constexpr ZclWriteSpec kSpec0{"switch_type", 0x0000, 0x30, 0x0000, kLk_8, sizeof(kLk_8) / sizeof(kLk_8[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec0);
constexpr ZclWriteSpec kSpec1{"switch_actions", 0x0010, 0x30, 0x0000, kLk_10, sizeof(kLk_10) / sizeof(kLk_10[0]), ::zhc::generic::kZclWriteFlagNaNNonValue | ::zhc::generic::kZclWriteLookupElseNumber, 1, 0, 2};
constexpr TzConverter kTzA1 = zcl_write_tz("genOnOffSwitchCfg", 0x0007, &kSpec1);
constexpr const char* kV_action[] = { "*_single", "*_double", "*_triple", "*_quadruple", "*_release" };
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
};
// z2m binds genMultistateInput on every endpoint whose output clusters list it (the button endpoints, 1..8);
// optional rows, so a pad with fewer keys does not abort the configure.
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0012}, {2, 0x0012}, {3, 0x0012}, {4, 0x0012}, {5, 0x0012}, {6, 0x0012}, {7, 0x0012}, {8, 0x0012} };
constexpr std::uint8_t kBindOptional = sizeof(kBind) / sizeof(kBind[0]) - 1;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_f46a538da43f;
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"button_1", 1}, {"button_2", 2}, {"button_3", 3}, {"button_4", 4}, {"button_5", 5}, {"button_6", 6}, {"button_7", 7}, {"button_8", 8} };
constexpr const char* kSkip[] = { "action", "battery" };
constexpr const char* kModels[] = { "FreePad_LeTV_8" };

}  // namespace

extern const PreparedDefinition kDef_FreePad_LeTV_8{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FreePad_LeTV_8", .vendor="Diyruz",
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
