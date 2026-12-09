// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara JWSP001A Jiawen LED Driver & Dimmer.
// z2m-source: lumi.ts #JWSP001A (lumi.light.cwjwcn01)
// lumiLight({colorTemp: true, powerOutageMemory: "switch"}): on/off, brightness and
// color_temp (153-370 mired), lumi_specific (0x00F7 heartbeat: device temperature,
// outage count) and power_outage_memory (manuSpecificLumi 0x0201, read back).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 2> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,   // power_outage_memory
    }};
    static constexpr std::array<const TzConverter*, 1> tz{{
        &::zhc::lumi::kTzLumiPowerOutageMemory,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=true}, X>;
constexpr const char* kModels[] = { "lumi.light.cwjwcn01" };
}
static constexpr const auto& kExposes = ::zhc::shared_tables::kTbl_Expose_e1d2cfb54ef1;
extern const PreparedDefinition kDefJWSP001A{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="JWSP001A",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
