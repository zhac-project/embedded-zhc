// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Pushok POK006 — Battery powered garden valve.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: pushok.ts #POK006.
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

constexpr ZclWriteLookup kLk_0[] = { {"OFF", 0}, {"ON", 1}, {"MOVING", 2}, {"STUCK", 3} };
constexpr ZclAttrRow kRows0[] = { {0x0055, "status", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("genMultistateInput", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0055, "stall_time"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = zcl_attr_fz("genMultistateValue", &kMap1);
constexpr ZclWriteSpec kSpec0{"stall_time", 0x0055, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("genMultistateValue", 0x0014, &kSpec0);
constexpr const char* kV_status[] = { "OFF", "ON", "MOVING", "STUCK" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
    &kFzA0,
    &kFzA1,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &kTzA0,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"status", ExposeType::Enum, Access::State, nullptr, "Actual valve status", kV_status, sizeof(kV_status) / sizeof(kV_status[0]), ExposeCategory::State},
    {"stall_time", ExposeType::Numeric, Access::StateSet, "s", "Timeout for state transition", nullptr, 0, ExposeCategory::State, 0, 60, 1},
};
constexpr std::uint8_t kRead0[] = { 0x55, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0012, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0014, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
};
constexpr const char* kModels[] = { "POK006" };

}  // namespace

extern const PreparedDefinition kDef_POK006{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK006", .vendor="Pushok",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::pushok
