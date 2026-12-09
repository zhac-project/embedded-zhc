// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Lixee ZiPulses — Lixee ZiPulses.
// T6b-lixee: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: lixee.ts #ZiPulses.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::lixee {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

// unitsZiPulses (z2m index = value; "kPA (absolu)" twice: the write takes the first, as indexOf).
constexpr ZclWriteLookup kUnits[] = {
    {"kWh", 0}, {"m3", 1}, {"ft3", 2}, {"ccf", 3}, {"US gl", 4}, {"IMP gl", 5}, {"BTUs", 6}, {"L (litre)", 7},
    {"kPA (jauge)", 8}, {"kPA (absolu)", 9}, {"kPA (absolu)", 10}, {"sans unité", 11}, {"MJ", 12}, {"kVar", 13} };
// fzZiPulses: multiplier / divisor / unitOfMeasure; energy is fz.metering's (kFzMetering, scaled as z2m).
constexpr ZclAttrRow kRows0[] = { {0x0301, "multiplier"}, {0x0302, "divisor"},
    {0x0300, "unitOfMeasure", 1, kUnits, sizeof(kUnits) / sizeof(kUnits[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("seMetering", &kMap0);
constexpr ZclWriteSpec kSpec0{"multiplier", 0x0301, 0x22, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("seMetering", 0x0702, &kSpec0);
constexpr ZclWriteSpec kSpec1{"divisor", 0x0302, 0x22, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = type_range_write_tz("seMetering", 0x0702, &kSpec1);
constexpr ZclWriteSpec kSpecUnit{"unitOfMeasure", 0x0300, 0x30, 0x0000, kUnits, sizeof(kUnits) / sizeof(kUnits[0]), ::zhc::generic::kZclWriteExact};
constexpr TzConverter kTzUnit = zcl_write_tz("seMetering", 0x0702, &kSpecUnit);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &kFzA0,
    &::zhc::generic::kFzMetering,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzUnit,
};
constexpr const char* kVUnits[] = { "kWh", "m3", "ft3", "ccf", "US gl", "IMP gl", "BTUs", "L (litre)", "kPA (jauge)",
    "kPA (absolu)", "kPA (absolu)", "sans unité", "MJ", "kVar" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"multiplier", ExposeType::Numeric, Access::StateSet, nullptr, "It is necessary to press the link button to update", nullptr, 0, ExposeCategory::State, 1, 1000, 0},
    {"divisor", ExposeType::Numeric, Access::StateSet, nullptr, "It is necessary to press the link button to update", nullptr, 0, ExposeCategory::State, 1, 1000, 0},
    {"unitOfMeasure", ExposeType::Enum, Access::StateSet, nullptr, "It is necessary to press the link button to update", kVUnits, sizeof(kVUnits) / sizeof(kVUnits[0]), ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0702}, {1, 0x0402} };
constexpr std::uint8_t kRead0[] = { 0x02, 0x03, 0x00, 0x03, 0x01, 0x03 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0702, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
};
constexpr const char* kModels[] = { "ZiPulses" };

}  // namespace

extern const PreparedDefinition kDef_ZiPulses{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZiPulses", .vendor="Lixee",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lixee
