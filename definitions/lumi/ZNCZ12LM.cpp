// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNCZ12LM smart plug (US).
// z2m-source: lumi.ts #ZNCZ12LM (lumi.plug.maus01).
// z2m fz: on_off, lumi_power (genAnalogInput), lumi_specific (the 0x00F7 heartbeat,
// 0xFCC0 settings), lumi_basic in full. tz: power_outage_memory as one genBasic 0xFFF0
// octet-string write, auto_off (0x0202), led_disabled_night (0x0203),
// overload_protection (0x020B float). Not ported: power `get`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::lumi::kFzLumiPowerAnalog,
    &::zhc::lumi::kFzLumiHeartbeat,
    &::zhc::lumi::kFzLumiBasicMeter,
    &::zhc::lumi::kFzLumiSettings,            // led_disabled_night
    &::zhc::lumi::kFzLumiConsumerConnected,   // + auto_off / overload_protection
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::lumi::kTzLumiPowerOutageMemoryBasic,
    &::zhc::lumi::kTzLumiAutoOff,
    &::zhc::lumi::kTzLumiLedDisabledNight,
    &::zhc::lumi::kTzLumiOverloadProtection,
};
constexpr const char* kModels[] = { "lumi.plug.maus01" };
}

static constexpr const auto& kExposes = ::zhc::shared_tables::kTbl_Expose_da73a4e5a560;

extern const PreparedDefinition kDefZNCZ12LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNCZ12LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}
