// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Yokis MVR500E-UP — Roller shutter module 500W.
// T6b-yokis: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// W6-T7b: + m.commandsWindowCovering action (open / close / stop) from the library decoders (W6-T7a).
// z2m-source: yokis.ts #MVR500E-UP.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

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

constexpr ZclWriteLookup kLk_0[] = { {"last_state", 0}, {"off", 1}, {"on", 2}, {"blink", 3} };
constexpr ZclWriteLookup kLk_2[] = { {"unknown", 0}, {"push_button", 1}, {"switch", 2}, {"relay", 3}, {"fp_in", 4} };
constexpr ZclWriteLookup kLk_4[] = { {"nc", 0}, {"no", 1} };
constexpr ZclWriteLookup kLk_6[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclAttrRow kRows0[] = { {0x0001, "power_failure_mode", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x132D};
constexpr FzConverter kFzA0 = zcl_attr_fz("manuSpecificYokisSubSystem", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0000, "input_mode", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x0001, "contact_mode", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x132D};
constexpr FzConverter kFzA1 = zcl_attr_fz("manuSpecificYokisInput", &kMap1);
constexpr ZclAttrRow kRows2[] = { {0x0002, "last_local_command_state", 1, nullptr, 0, kZclAttrFlagBool}, {0x0003, "last_bp_connect_state", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = zcl_attr_fz("manuSpecificYokisInput", &kMap2);
constexpr ZclAttrRow kRows3[] = { {0x0001, "enable_short_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0002, "enable_long_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0003, "long_press_duration"}, {0x0004, "time_between_press"}, {0x0005, "enable_R12M_long_press", 1, nullptr, 0, kZclAttrFlagBool}, {0x0006, "enable_local_config_lock", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap3{kRows3, sizeof(kRows3) / sizeof(kRows3[0]), 0x132D};
constexpr FzConverter kFzA3 = zcl_attr_fz("manuSpecificYokisEntryConfigurator", &kMap3);
constexpr ZclWriteSpec kSpec0{"power_failure_mode", 0x0001, 0x30, 0x132D, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])};
constexpr TzConverter kTzA0 = zcl_write_tz("manuSpecificYokisSubSystem", 0xFC04, &kSpec0);
constexpr ZclWriteSpec kSpec1{"input_mode", 0x0000, 0x30, 0x132D, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])};
constexpr TzConverter kTzA1 = zcl_write_tz("manuSpecificYokisInput", 0xFC02, &kSpec1);
constexpr ZclWriteSpec kSpec2{"contact_mode", 0x0001, 0x10, 0x132D, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])};
constexpr TzConverter kTzA2 = zcl_write_tz("manuSpecificYokisInput", 0xFC02, &kSpec2);
constexpr ZclWriteSpec kSpec3{"enable_short_press", 0x0001, 0x10, 0x132D, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA3 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec3);
constexpr ZclWriteSpec kSpec4{"enable_long_press", 0x0002, 0x10, 0x132D, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA4 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec4);
constexpr ZclWriteSpec kSpec5{"long_press_duration", 0x0003, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec5);
constexpr ZclWriteSpec kSpec6{"time_between_press", 0x0004, 0x21, 0x132D, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec6);
constexpr ZclWriteSpec kSpec7{"enable_R12M_long_press", 0x0005, 0x10, 0x132D, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA7 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec7);
constexpr ZclWriteSpec kSpec8{"enable_local_config_lock", 0x0006, 0x10, 0x132D, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])};
constexpr TzConverter kTzA8 = zcl_write_tz("manuSpecificYokisEntryConfigurator", 0xFC03, &kSpec8);
constexpr const char* kV_power_failure_mode[] = { "last_state", "off", "on", "blink" };
constexpr const char* kV_input_mode[] = { "unknown", "push_button", "switch", "relay", "fp_in" };
constexpr const char* kV_contact_mode[] = { "nc", "no" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,   // m.windowCovering({controls: ["lift"]}) — kept from before W6-T6b
    ZHC_FZ_COMMANDS_WINDOW_COVERING,           // W6-T7b: m.commandsWindowCovering -> action open / close / stop
    &kFzA0,
    &kFzA1,
    &kFzA2,
    &kFzA3,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverState,
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
};
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state
constexpr const char* kActions[] = { "open", "close", "stop" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"power_failure_mode", ExposeType::Enum, Access::StateSet, nullptr, "Define the device behavior after power failure", kV_power_failure_mode, sizeof(kV_power_failure_mode) / sizeof(kV_power_failure_mode[0]), ExposeCategory::Config},
    {"input_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicate how the input should be handled", kV_input_mode, sizeof(kV_input_mode) / sizeof(kV_input_mode[0]), ExposeCategory::Config},
    {"contact_mode", ExposeType::Enum, Access::StateSet, nullptr, "Indicate the contact nature of the entry", kV_contact_mode, sizeof(kV_contact_mode) / sizeof(kV_contact_mode[0]), ExposeCategory::Config},
    {"last_local_command_state", ExposeType::Binary, Access::State, nullptr, "Indicate the last known state of the local BP", nullptr, 0, ExposeCategory::Diagnostic},
    {"last_bp_connect_state", ExposeType::Binary, Access::State, nullptr, "Indicate the last known state of the Bp connect", nullptr, 0, ExposeCategory::Diagnostic},
    {"enable_short_press", ExposeType::Binary, Access::StateSet, nullptr, "Use to enable short press action", nullptr, 0, ExposeCategory::Config},
    {"enable_long_press", ExposeType::Binary, Access::StateSet, nullptr, "Use to enable long press action", nullptr, 0, ExposeCategory::Config},
    {"long_press_duration", ExposeType::Numeric, Access::StateSet, "ms", "Define long Press duration in milliseconds", nullptr, 0, ExposeCategory::Config, 0, 5000, 1},
    {"time_between_press", ExposeType::Numeric, Access::StateSet, "ms", "Define the maximum time between 2 press to keep in a sequence (In milliseconds)", nullptr, 0, ExposeCategory::Config, 100, 600, 1},
    {"enable_R12M_long_press", ExposeType::Binary, Access::StateSet, nullptr, "Enable R12M Long Press action", nullptr, 0, ExposeCategory::Config},
    {"enable_local_config_lock", ExposeType::Binary, Access::StateSet, nullptr, "Disable local configuration", nullptr, 0, ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_90d30210627a;
constexpr ReportingSpec kRep[] = {
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x08, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0102, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
};
constexpr const char* kModels[] = { "MVR500E-UP" };

}  // namespace

extern const PreparedDefinition kDef_MVR500E_UP{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MVR500E-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::yokis
