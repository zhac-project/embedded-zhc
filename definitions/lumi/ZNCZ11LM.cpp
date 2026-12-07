// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNCZ11LM smart plug (US).
// z2m-source: lumi.ts #ZNCZ11LM (lumi.plug.aq1).
// z2m fz: on_off, lumi_power (genAnalogInput presentValue), lumi_basic in full (energy
// 149, the meter tags, the relay at tag 100). tz: power_outage_memory,
// led_disabled_night and auto_off, each one genBasic 0xFFF0 octet-string write.
// Not ported: m.customTimeResponse("2000_LOCAL") (genTime answers), power `get`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::lumi::kFzLumiPowerAnalog,
    &::zhc::lumi::kFzLumiBasicMeter,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::lumi::kTzLumiPowerOutageMemoryBasic,
    &::zhc::lumi::kTzLumiLedDisabledNightBasic,
    &::zhc::lumi::kTzLumiAutoOffBasic,
};
constexpr const char* kModels[] = { "lumi.plug.aq1" };
}

constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeLedDisabledNight,
    {"auto_off", ExposeType::Binary, Access::StateSet, nullptr,
     "Turn the device automatically off when attached device consumes less than 2W for 30 minutes", nullptr, 0,
     ExposeCategory::Config},
};

extern const PreparedDefinition kDefZNCZ11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNCZ11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}
