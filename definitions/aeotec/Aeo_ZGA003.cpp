// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aeotec ZGA003 — per-channel hand port (z2m v26.139.0 parity).
// "Pico switch duo with power meter".
// z2m-source: aeotec.ts #ZGA003
//   m.deviceEndpoints({1, 2, 3, 4})
//   m.deviceTemperature() + m.identify()
//   m.onOff({powerOnBehavior: false, endpointNames: ["1", "2"]})   -> state_1 / state_2
//   m.electricityMeter({endpointNames: ["1", "2"]})                -> power_1 … energy_2
//   m.commandsOnOff({endpointNames: ["3", "4"]})                   -> action on_3, off_4, …
//   m.commandsLevelCtrl({endpointNames: ["3", "4"]})               -> action brightness_*_3 / _4
//     (fz command_move_to_level / command_move / command_step / command_stop: each with its
//     WithOnOff command type)
//
// Every metered key is per endpoint, voltage too (endpoint_suffix_globals takes it out of the
// device-global list). The command actions keep the key `action` and carry the endpoint in
// the value, as z2m's postfixWithEndpointName does; their companion keys stay bare.
// identify is a round-level class, not ported here.
// Configure: onOff binds genOnOff and reports onOff {0, 65000, 1} on endpoints 1 / 2; the meter
// (electricityMeter) binds, reads its multiplier / divisor pairs and reports on every endpoint that lists
// the cluster (metering.hpp), and the decoders scale by those pairs.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::aeotec {
namespace {
const FzConverter* const kFz_ZGA003[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzDeviceTemperature,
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
static constexpr const auto& kTz_ZGA003 = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_ZGA003[] = { "ZGA003" };

static constexpr const auto& kEndpoints_ZGA003 = ::zhc::shared_tables::kTbl_EndpointLabel_476fd26465be;
constexpr const char* kSkipKeys_ZGA003[] = { "action_level", "action_rate", "action_step_size", "action_transition_time" };

// commands.flatMap((c) => endpointNames.map((e) => `${c}_${e}`)).
constexpr const char* kActions_ZGA003[] = {
    "on_3", "on_4", "off_3", "off_4", "toggle_3", "toggle_4",
    "brightness_move_to_level_3", "brightness_move_to_level_4",
    "brightness_move_up_3", "brightness_move_up_4", "brightness_move_down_3", "brightness_move_down_4",
    "brightness_step_up_3", "brightness_step_up_4", "brightness_step_down_3", "brightness_step_down_4",
    "brightness_stop_3", "brightness_stop_4",
};
}  // namespace

constexpr Expose kExposes_ZGA003[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"state_1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_1", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_2", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage_1", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_2", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current_1", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_2", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy_1", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_2", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_ZGA003,
     sizeof(kActions_ZGA003) / sizeof(kActions_ZGA003[0])},
};

constexpr BindingSpec kBindings_ZGA003[] = {
    {1, 0x0006}, {2, 0x0006},
    {1, 0x0002},
    {3, 0x0006}, {4, 0x0006},
    {3, 0x0008}, {4, 0x0008},
    ZHC_METER_BIND,   // optional (the last two rows)
};
static constexpr const auto& kReports_ZGA003 = ::zhc::shared_tables::kTbl_ReportingSpec_bfab3a8a009a;
static constexpr const auto& kSteps_ZGA003 = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;

extern const PreparedDefinition kDef_ZGA003{
    .zigbee_models=kModels_ZGA003, .zigbee_models_count=sizeof(kModels_ZGA003)/sizeof(kModels_ZGA003[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZGA003", .vendor="Aeotec",
    .meta=nullptr, .exposes=kExposes_ZGA003, .exposes_count=sizeof(kExposes_ZGA003)/sizeof(kExposes_ZGA003[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZGA003, .from_zigbee_count=sizeof(kFz_ZGA003)/sizeof(kFz_ZGA003[0]),
    .to_zigbee=kTz_ZGA003, .to_zigbee_count=sizeof(kTz_ZGA003)/sizeof(kTz_ZGA003[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZGA003, .bindings_count=sizeof(kBindings_ZGA003)/sizeof(kBindings_ZGA003[0]),
    .bindings_optional_count=2,
    .reports=kReports_ZGA003, .reports_count=sizeof(kReports_ZGA003)/sizeof(kReports_ZGA003[0]),
    .config_steps=kSteps_ZGA003, .config_steps_count=sizeof(kSteps_ZGA003)/sizeof(kSteps_ZGA003[0]),
    .endpoint_map=kEndpoints_ZGA003, .endpoint_map_count=sizeof(kEndpoints_ZGA003)/sizeof(kEndpoints_ZGA003[0]),
    .endpoint_skip_keys=kSkipKeys_ZGA003,
    .endpoint_skip_keys_count=sizeof(kSkipKeys_ZGA003)/sizeof(kSkipKeys_ZGA003[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::aeotec
