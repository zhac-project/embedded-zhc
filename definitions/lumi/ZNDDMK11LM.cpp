// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNDDMK11LM smart light strip driver.
// z2m-source: lumi.ts #ZNDDMK11LM (lumi.dimmer.rcbac1)
// m.deviceEndpoints {l1: 1, l2: 2}: the light per endpoint (m.light with colour
// temperature 153-370 and xy colour; z2m exposes colour on l1 only), keys suffixed
// by the endpoint map; power from genAnalogInput (lumi_power) and the heartbeat,
// energy / voltage / device_temperature from the 0x00F7 heartbeat (lumi_specific),
// power_outage_memory (0xFCC0 0x0201) written and read back — the device's own,
// unsuffixed. z2m's colour composite `color_l1` {x, y} is color_x_l1 / color_y_l1
// here, as on ZHAC's other colour lights.
// Not ported: dimmer_mode (lumi_dimmer_mode writes 0x0509 and then 0x050F, two
// frames; a ZHAC converter sends one).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
    &::zhc::lumi::kFzLumiHeartbeat,     // lumi_specific
    &::zhc::lumi::kFzLumiPowerAnalog,   // lumi_power
    &::zhc::lumi::kFzLumiSettings,      // power_outage_memory read-back
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColor,
    &::zhc::lumi::kTzLumiPowerOutageMemory,
};
constexpr const char* kModels[] = { "lumi.dimmer.rcbac1" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
// The device's own keys, published bare from either endpoint (z2m lumi_power /
// lumi_specific do not suffix).
constexpr const char* kSkip[] = { "power", "energy", "current", "power_outage_memory" };
}

constexpr Expose kExposes[] = {
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254},
    {"color_temp_l1", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y_l1", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254},
    {"color_temp_l2", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
};

extern const PreparedDefinition kDefZNDDMK11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNDDMK11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
};
}
