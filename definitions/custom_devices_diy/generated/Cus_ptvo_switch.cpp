// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy ptvo.switch — per-channel hand port (z2m v26.139.0 parity).
// Multi-functional device
// z2m-source: custom_devices_diy.ts #ptvo.switch
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
// z2m: ptvo.switch is a runtime-configurable firmware. The TS definition reads device.meta
// "device_config" (genBasic 0x8000) at configure and builds its endpoints and exposes from it
// and the endpoints' clusters (`ptvoAddStandardExposes` + `endpoint(device)`). Without a
// config it falls back to channels l1 .. l8 (endpoints 1-8), each a text `lN` ("state or
// sensor value", fzLocal.ptvo_switch_analog_input / tzLocal of the same name) and a switch
// `state_lN` — the oracle's set, ported here. A channel's other values (metering, IAS, …)
// still decode, per endpoint as z2m's postfixWithEndpointName names them (power_l2), but
// are not exposed: which ones a unit has is in its config. ptvo_multistate_action gives
// `single_l1` and the like. Not ported: the config-driven exposes, ptvo_switch_uart text,
// trigger / interval, light brightness and colour, the description-named analog keys.
constexpr ::zhc::generic::MeterPin kMeterPinRows_ptvo_switch[] = { {0x0203, 1, 1000, 0}, {0x0205, 1, 10, 0}, {0x0201, 1, 100, 0}, {0x0601, 1, 100, 0}, {0x0603, 1, 1000, 0}, {0x0605, 1, 1, 0}, {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_ptvo_switch{kMeterPinRows_ptvo_switch, sizeof(kMeterPinRows_ptvo_switch) / sizeof(kMeterPinRows_ptvo_switch[0])};
constexpr FzConverter kFzMeteringPinned_ptvo_switch = ::zhc::generic::metering_fz(&kMeterPins_ptvo_switch);
constexpr FzConverter kFzElectricalPinned_ptvo_switch = ::zhc::generic::electrical_measurement_fz(&kMeterPins_ptvo_switch);
const FzConverter* const kFz_ptvo_switch[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBattery,
    &kFzMeteringPinned_ptvo_switch,
    &kFzElectricalPinned_ptvo_switch,
    &::zhc::generic::kFzIasZone,
    &::zhc::custom_devices_diy::kFzPtvoAnalogInput,
    &::zhc::custom_devices_diy::kFzPtvoMultistateAction,
};
const TzConverter* const kTz_ptvo_switch[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[0],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[1],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[2],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[3],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[4],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[5],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[6],
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[7],
};
constexpr const char* kModels_ptvo_switch[] = { "ptvo.switch" };

static constexpr const auto& kEndpoints_ptvo_switch = ::zhc::shared_tables::kTbl_EndpointLabel_501635032d3e;
// The analog keys carry their endpoint already.
constexpr const char* kSkipKeys_ptvo_switch[] = { "l1", "l2", "l3", "l4", "l5", "l6", "l7", "l8" };

}  // namespace

#define PTVO_CHANNEL(n) \
    {"l" #n, ExposeType::String, Access::StateSet, nullptr, "State or sensor value", nullptr, 0}, \
    {"state_l" #n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
constexpr Expose kExposes_ptvo_switch[] = {
    PTVO_CHANNEL(1), PTVO_CHANNEL(2), PTVO_CHANNEL(3), PTVO_CHANNEL(4),
    PTVO_CHANNEL(5), PTVO_CHANNEL(6), PTVO_CHANNEL(7), PTVO_CHANNEL(8),
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
#undef PTVO_CHANNEL

// z2m binds nothing (configure only reads the device config); which clusters endpoint 1
// carries depends on the config, so none of these binds may abort the configure.
static constexpr const auto& kBindings_ptvo_switch = ::zhc::shared_tables::kTbl_BindingSpec_f0c3bf158ea8;

extern const PreparedDefinition kDef_ptvo_switch{
    .zigbee_models=kModels_ptvo_switch, .zigbee_models_count=sizeof(kModels_ptvo_switch)/sizeof(kModels_ptvo_switch[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ptvo.switch", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExposes_ptvo_switch, .exposes_count=sizeof(kExposes_ptvo_switch)/sizeof(kExposes_ptvo_switch[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ptvo_switch, .from_zigbee_count=sizeof(kFz_ptvo_switch)/sizeof(kFz_ptvo_switch[0]),
    .to_zigbee=kTz_ptvo_switch, .to_zigbee_count=sizeof(kTz_ptvo_switch)/sizeof(kTz_ptvo_switch[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ptvo_switch, .bindings_count=sizeof(kBindings_ptvo_switch)/sizeof(kBindings_ptvo_switch[0]),
    .bindings_optional_count=3,   // all of them
    .endpoint_map=kEndpoints_ptvo_switch, .endpoint_map_count=sizeof(kEndpoints_ptvo_switch)/sizeof(kEndpoints_ptvo_switch[0]),
    .endpoint_skip_keys=kSkipKeys_ptvo_switch,
    .endpoint_skip_keys_count=sizeof(kSkipKeys_ptvo_switch)/sizeof(kSkipKeys_ptvo_switch[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::custom_devices_diy
