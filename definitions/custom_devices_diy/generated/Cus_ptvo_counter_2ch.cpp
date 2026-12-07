// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy ptvo_counter_2ch — hand port (z2m v26.139.0 parity).
// 2 channel counter
// z2m-source: custom_devices_diy.ts #ptvo_counter_2ch
//   fromZigbee [fz.battery, fzLocal.ptvo_switch_analog_input, fz.on_off]
//   toZigbee [tzLocal.ptvo_switch_trigger, tzLocal.ptvo_switch_analog_input, tz.on_off]
//   endpoint: {l3: 3, l5: 5, l6: 6}, meta.multiEndpoint
//
// Counters `l3` / `l5` (genAnalogInput presentValue on endpoints 3 / 5; a write sets the
// counter, or the wake-up interval when negative), the switch `state_l6`, battery and its
// voltage. ptvo_switch_trigger (trigger / interval) has no expose and is not ported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
const FzConverter* const kFz_ptvo_counter_2ch[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::custom_devices_diy::kFzPtvoAnalogInput,
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_ptvo_counter_2ch[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[2],   // l3
    &::zhc::custom_devices_diy::kTzPtvoAnalogInput[4],   // l5
};
constexpr const char* kModels_ptvo_counter_2ch[] = { "ptvo_counter_2ch" };

constexpr ::zhc::EndpointLabel kEndpoints_ptvo_counter_2ch[] = { {"l3", 3}, {"l5", 5}, {"l6", 6} };
// The counter keys carry their endpoint already.
constexpr const char* kSkipKeys_ptvo_counter_2ch[] = { "l3", "l5" };

}  // namespace

constexpr Expose kExposes_ptvo_counter_2ch[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"l3", ExposeType::Numeric, Access::StateSet, nullptr, "Counter 1 value", nullptr, 0, ExposeCategory::State,
     -999999999, 999999999},
    {"l5", ExposeType::Numeric, Access::StateSet, nullptr, "Counter 2 value", nullptr, 0, ExposeCategory::State,
     -999999999, 999999999},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

// z2m binds nothing; the port's binds stay, but may not abort the configure.
constexpr BindingSpec kBindings_ptvo_counter_2ch[] = {
    {6, 0x0006},
    {1, 0x0001},
};

extern const PreparedDefinition kDef_ptvo_counter_2ch{
    .zigbee_models=kModels_ptvo_counter_2ch, .zigbee_models_count=sizeof(kModels_ptvo_counter_2ch)/sizeof(kModels_ptvo_counter_2ch[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ptvo_counter_2ch", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=kExposes_ptvo_counter_2ch, .exposes_count=sizeof(kExposes_ptvo_counter_2ch)/sizeof(kExposes_ptvo_counter_2ch[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ptvo_counter_2ch, .from_zigbee_count=sizeof(kFz_ptvo_counter_2ch)/sizeof(kFz_ptvo_counter_2ch[0]),
    .to_zigbee=kTz_ptvo_counter_2ch, .to_zigbee_count=sizeof(kTz_ptvo_counter_2ch)/sizeof(kTz_ptvo_counter_2ch[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ptvo_counter_2ch, .bindings_count=sizeof(kBindings_ptvo_counter_2ch)/sizeof(kBindings_ptvo_counter_2ch[0]),
    .bindings_optional_count=sizeof(kBindings_ptvo_counter_2ch)/sizeof(kBindings_ptvo_counter_2ch[0]),   // all of them
    .endpoint_map=kEndpoints_ptvo_counter_2ch, .endpoint_map_count=sizeof(kEndpoints_ptvo_counter_2ch)/sizeof(kEndpoints_ptvo_counter_2ch[0]),
    .endpoint_skip_keys=kSkipKeys_ptvo_counter_2ch,
    .endpoint_skip_keys_count=sizeof(kSkipKeys_ptvo_counter_2ch)/sizeof(kSkipKeys_ptvo_counter_2ch[0]),
};

}  // namespace zhc::devices::custom_devices_diy
