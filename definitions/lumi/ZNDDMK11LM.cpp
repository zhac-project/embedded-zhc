// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNDDMK11LM smart light strip driver.
// z2m-source: lumi.ts #ZNDDMK11LM (lumi.dimmer.rcbac1)
// Split off the ZNXNKG01LM knob definition, which carried this zigbeeModel, with
// what that gave it: on/off + brightness (genOnOff / genLevelCtrl) and the 0x00F7
// heartbeat (z2m lumi_specific). Not at z2m parity yet: z2m has a light per
// endpoint (l1 with colour, l2), power / energy, dimmer_mode and
// power_outage_memory.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 1> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=false}, X>;
constexpr const char* kModels[] = { "lumi.dimmer.rcbac1" };
}

constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};

extern const PreparedDefinition kDefZNDDMK11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNDDMK11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
};
}
