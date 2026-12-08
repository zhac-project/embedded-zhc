// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Pushok POK008 — Battery powered thermostat relay.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: pushok.ts #POK008.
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

constexpr ZclWriteLookup kLk_0[] = { {"monitor", 0}, {"heater", 1}, {"cooler", 2}, {"monitor_inverted", 3}, {"heater_inverted", 4}, {"cooler_inverted", 5} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "tgt_temperature"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genAnalogOutput", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0055, "hysteresis"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genAnalogValue", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0055, "set_op_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genMultistateOutput", &kMap2);
constexpr ZclWriteSpec kSpec0{"tgt_temperature", 0x0055, 0x39, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = zcl_write_tz("genAnalogOutput", 0x000D, &kSpec0);
constexpr ZclWriteSpec kSpec1{"hysteresis", 0x0055, 0x39, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = zcl_write_tz("genAnalogValue", 0x000E, &kSpec1);
constexpr ZclWriteSpec kSpec2{"set_op_mode", 0x0055, 0x21, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("genMultistateOutput", 0x0013, &kSpec2);
constexpr const char* kV_set_op_mode[] = { "monitor", "heater", "cooler", "monitor_inverted", "heater_inverted", "cooler_inverted" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &kFzA0,
    &kFzA1,
    &kFzA2,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
    &kTzA1,
    &kTzA2,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"tgt_temperature", ExposeType::Numeric, Access::StateSet, "°C", "Target temperature", nullptr, 0, ExposeCategory::State, -45, 125, 1},
    {"hysteresis", ExposeType::Numeric, Access::StateSet, "°C", "Temperature hysteresis", nullptr, 0, ExposeCategory::State},
    {"set_op_mode", ExposeType::Enum, Access::StateSet, nullptr, "Operation mode", kV_set_op_mode, sizeof(kV_set_op_mode) / sizeof(kV_set_op_mode[0]), ExposeCategory::State},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x000D, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x000E, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0013, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
};
constexpr const char* kModels[] = { "POK008" };

}  // namespace

extern const PreparedDefinition kDef_POK008{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK008", .vendor="Pushok",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::pushok
