// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara QBCZ14LM smart wall outlet T1 (lumi.plug.sacn02).
// z2m-source: lumi.ts #QBCZ14LM.
// z2m fz: on_off, lumi_power (genAnalogInput), lumi_specific (no lumi_basic: the
// 0x00F7 heartbeat for energy / current / power / device_temperature, and the 0xFCC0
// settings). tz: power_outage_memory (0x0201), led_disabled_night (0x0203),
// overload_protection (0x020B float), button_lock (0x0200).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,1}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01)
    static constexpr std::array<const FzConverter*, 4> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,   // its settings read back, button_lock among them
        &::zhc::lumi::kFzLumiConsumerConnected,   // overload_protection (+ 519, unexposed as z2m)
        &::zhc::lumi::kFzLumiPowerAnalog,
    }};
    static constexpr std::array<const TzConverter*, 2> tz{{
        &::zhc::lumi::kTzLumiButtonLock,
        &::zhc::lumi::kTzLumiOverloadProtection,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.plug.sacn02" };
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"button_lock", ExposeType::Binary, Access::StateSet, nullptr,
     "Disables the physical switch button", nullptr, 0, ExposeCategory::Config},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    ::zhc::lumi::lumi_expose_overload_protection(100, 2500),
};

extern const PreparedDefinition kDefQBCZ14LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="QBCZ14LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
