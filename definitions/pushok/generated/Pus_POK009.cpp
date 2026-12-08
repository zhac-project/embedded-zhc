// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Pushok POK009 — Voltage monitor.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: pushok.ts #POK009.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::pushok {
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

constexpr ZclWriteLookup kLk_0[] = { {"AC", 0}, {"DC", 1}, {"DC_COUNTER", 2} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "ext_voltage", 1, nullptr, 0, 0, 1} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genAnalogInput", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0055, "comp_state", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genBinaryInput", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0055, "tgt_voltage"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genMultistateValue", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0055, "voltage_type", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x0000};
constexpr FzConverter kFzA3 = zcl_attr_fz("genMultistateOutput", &kMap3);
constexpr ZclAttrRow kRows4[] = { {0x0055, "pulse_frequency"}, {0x0100, "pulse_count"} };
constexpr ZclAttrMap kMap4{kRows4, sizeof(kRows4) / sizeof(kRows4[0]), 0x0000};
constexpr FzConverter kFzA4 = zcl_attr_fz("genAnalogOutput", &kMap4);
constexpr ZclWriteSpec kSpec0{"tgt_voltage", 0x0055, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("genMultistateValue", 0x0014, &kSpec0);
constexpr ZclWriteSpec kSpec1{"voltage_type", 0x0055, 0x21, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("genMultistateOutput", 0x0013, &kSpec1);
constexpr const char* kV_voltage_type[] = { "AC", "DC", "DC_COUNTER" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
    &kFzA4,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
};
constexpr Expose kExp[] = {
    {"ext_voltage", ExposeType::Numeric, Access::State, "V", "Mains voltage", nullptr, 0, ExposeCategory::State},
    {"comp_state", ExposeType::Binary, Access::State, nullptr, "Voltage status", nullptr, 0, ExposeCategory::State},
    {"tgt_voltage", ExposeType::Numeric, Access::StateSet, "V", "Voltage threshold", nullptr, 0, ExposeCategory::State, 4, 340, 1},
    {"voltage_type", ExposeType::Enum, Access::StateSet, nullptr, "Mode", kV_voltage_type, sizeof(kV_voltage_type) / sizeof(kV_voltage_type[0]), ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"pulse_frequency", ExposeType::Numeric, Access::State, "Hz", "Pulse frequency (counter mode)", nullptr, 0, ExposeCategory::State},
    {"pulse_count", ExposeType::Numeric, Access::State, nullptr, "Total pulse count (counter mode)", nullptr, 0, ExposeCategory::State},
};
constexpr std::uint8_t kRead0[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x000C, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x000F, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0014, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0013, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "POK009" };

}  // namespace

extern const PreparedDefinition kDef_POK009{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK009", .vendor="Pushok",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::pushok
