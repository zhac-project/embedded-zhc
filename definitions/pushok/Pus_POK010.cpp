// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Pushok POK010 — Water level and temperature sensor.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: pushok.ts #POK010.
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

constexpr ZclWriteLookup kLk_0[] = { {"contact", 1}, {"counter", 2} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "contact", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genBinaryInput", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0055, "pulse_frequency"}, {0x0100, "pulse_count"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genAnalogOutput", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0055, "operating_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("genMultistateInput", &kMap2);
constexpr ZclWriteSpec kSpec0{"operating_mode", 0x0055, 0x21, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("genMultistateInput", 0x0012, &kSpec0);
constexpr const char* kV_operating_mode[] = { "contact", "counter" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
    &kFzA2,
};
const TzConverter* const kTz[] = {
    &kTzA0,
};
constexpr Expose kExp[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, "Indicates if the contact is closed (= true) or open (= false)", nullptr, 0, ExposeCategory::State},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"pulse_frequency", ExposeType::Numeric, Access::State, "Hz", "Pulse frequency (counter mode)", nullptr, 0, ExposeCategory::State},
    {"pulse_count", ExposeType::Numeric, Access::State, nullptr, "Total pulse count (counter mode)", nullptr, 0, ExposeCategory::State},
    {"operating_mode", ExposeType::Enum, Access::StateSet, nullptr, "Operating mode: contact sensor or pulse counter", kV_operating_mode, sizeof(kV_operating_mode) / sizeof(kV_operating_mode[0]), ExposeCategory::State},
};
constexpr std::uint8_t kRead0[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x000F, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0012, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
};
constexpr const char* kModels[] = { "POK010" };

}  // namespace

extern const PreparedDefinition kDef_POK010{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK010", .vendor="Pushok",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::pushok
