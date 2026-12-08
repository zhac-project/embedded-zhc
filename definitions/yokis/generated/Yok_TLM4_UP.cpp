// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Yokis TLM4-UP — Wall-mounted 4-button transmitter.
// T6b-yokis: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7a: m.commandsOnOff / commandsLevelCtrl / commandsWindowCovering restored (W6-T6b had dropped them): `action`
// with z2m's values; z2m publishes the word with the endpoint name on a multi-endpoint model (on_1).
// z2m-source: yokis.ts #TLM4-UP.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::yokis {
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

constexpr ZclAttrRow kRows0[] = { {0x0000, "current_value", 100}, {0x0001, "min_measured_value", 100}, {0x0002, "max_measured_value", 100} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("manuSpecificYokisTemperatureMeasurement", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0003, "offset", 10}, {0x0004, "samplingPeriod"}, {0x0005, "samplingNumber"}, {0x0006, "deltaTemp", 10}, {0x0007, "minimalSendingPeriod"}, {0x0008, "maximalSendingPeriod"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x132D};
constexpr FzConverter kFzA1 = zcl_attr_fz("manuSpecificYokisTemperatureMeasurement", &kMap1);
constexpr ZclWriteSpec kSpec0{"offset", 0x0003, 0x28, 0x132D, nullptr, 0, 0, 10, -128, 127};
constexpr TzConverter kTzA0 = zcl_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec0);
constexpr ZclWriteSpec kSpec1{"samplingPeriod", 0x0004, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA1 = type_range_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec1);
constexpr ZclWriteSpec kSpec2{"samplingNumber", 0x0005, 0x20, 0x132D, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec2);
constexpr ZclWriteSpec kSpec3{"deltaTemp", 0x0006, 0x20, 0x132D, nullptr, 0, 0, 10, 0, 255};
constexpr TzConverter kTzA3 = zcl_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec3);
constexpr ZclWriteSpec kSpec4{"minimalSendingPeriod", 0x0007, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec4);
constexpr ZclWriteSpec kSpec5{"maximalSendingPeriod", 0x0008, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificYokisTemperatureMeasurement", 0xFC0B, &kSpec5);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzBattery,
    ZHC_FZ_COMMANDS_ON_OFF, ZHC_FZ_COMMANDS_LEVEL_CTRL, ZHC_FZ_COMMANDS_WINDOW_COVERING,
    &kFzA0,
    &kFzA1,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
};
constexpr const char* kActions[] = {
    "on", "off", "toggle", "brightness_move_to_level", "brightness_move_up", "brightness_move_down",
    "brightness_step_up", "brightness_step_down", "brightness_stop", "open", "close", "stop" };
constexpr Expose kExp[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Empty battery indicator", nullptr, 0, ExposeCategory::Diagnostic},
    {"current_value", ExposeType::Numeric, Access::State, "°C", "This attribute represents the last value measured.", nullptr, 0, ExposeCategory::Diagnostic, -50, 120, 0},
    {"min_measured_value", ExposeType::Numeric, Access::State, "°C", "Represent the minimal value set since the last power-on/reset.", nullptr, 0, ExposeCategory::Diagnostic, -50, 120, 0},
    {"max_measured_value", ExposeType::Numeric, Access::State, "°C", "Represent the maximal value set since the last power-on/reset.", nullptr, 0, ExposeCategory::Diagnostic, -50, 120, 0},
    {"offset", ExposeType::Numeric, Access::StateSet, "°C", "Represent the offset applicated to the temperature measured.", nullptr, 0, ExposeCategory::Config, -50, 50, 0},
    {"samplingPeriod", ExposeType::Numeric, Access::StateSet, "s", "Represent the sampling period used to process the temperature measurement.", nullptr, 0, ExposeCategory::Config, 1, 120, 1},
    {"samplingNumber", ExposeType::Numeric, Access::StateSet, nullptr, "Represents the sampling number to sense per sampling period defined before.", nullptr, 0, ExposeCategory::Config, 1, 20, 1},
    {"deltaTemp", ExposeType::Numeric, Access::StateSet, "°C", "Represents the temperature variation to request a new temperature sending through reports.", nullptr, 0, ExposeCategory::Config, 0, 10, 0},
    {"minimalSendingPeriod", ExposeType::Numeric, Access::StateSet, nullptr, "Represents the minimal sending period that the device must respect before sending a new value through reporting.", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
    {"maximalSendingPeriod", ExposeType::Numeric, Access::StateSet, nullptr, "Represents the maximal sending period. The device must send a new value through reporting before the end of this period.", nullptr, 0, ExposeCategory::Config, 0, 65535, 1},
};
constexpr BindingSpec kBind[] = { {0, 0x0006}, {0, 0x0008}, {0, 0x0102}, {0, 0x0402}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0402, 0x0000, 0x29, 300, 3600, 10, 0x0000},
    {1, 0x0001, 0x003E, 0x1B, 3600, 65000, 10, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x3E, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 0, 0x0402, 0x00, ::zhc::kStepFlagEveryEndpoint, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
};
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} };
constexpr const char* kSkip[] = { "battery_low", "current_value", "deltaTemp", "max_measured_value", "maximalSendingPeriod", "min_measured_value", "minimalSendingPeriod", "offset", "samplingNumber", "samplingPeriod", "temperature" };
constexpr const char* kModels[] = { "TLM4-UP", "TLM4T503-UP", "TLM4TNO-UP", "TLM4TDK-UP" };

}  // namespace

extern const PreparedDefinition kDef_TLM4_UP{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TLM4-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::yokis
