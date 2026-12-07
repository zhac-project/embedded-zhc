// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBKG23LM smart wall switch D1 (with neutral, single rocker).
// z2m-source: lumi.ts #QBKG23LM (lumi.switch.b1nacn02).
// Power from genAnalogInput (lumi_power), energy / voltage (tag 150 x 0.1, over
// tag 1) / current / power from the MI struct (lumi_basic), the rocker from
// genMultistateInput (lumi_action_multistate).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory's tz bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const TzConverter*, 1> tz{{
        &::zhc::lumi::kTzLumiOperationModeBasic,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
// The factory's fz with lumi_basic's meter tags (149-152).
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasicMeter,
    &FX::kFzOnOffBound,
    &::zhc::lumi::kFzLumiSwitchAction,   // lumi_action_multistate
    &::zhc::lumi::kFzLumiPowerAnalog,    // lumi_power
    &::zhc::lumi::kFzLumiPreventReset,
};
constexpr const char* kModels[] = { "lumi.switch.b1nacn02" };
constexpr const char* kActions[] = {"single", "release"};
}

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},   // e.voltage()
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Decoupled mode",
     ::zhc::lumi::kLumiOperationModeValues, std::size(::zhc::lumi::kLumiOperationModeValues), ExposeCategory::Config},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
};

extern const PreparedDefinition kDefQBKG23LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="QBKG23LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    // z2m m.forcePowerSource({powerSource: "Mains (single phase)"}).
    .power_source_override=0x01,
};
}
