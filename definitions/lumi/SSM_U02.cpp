// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara SSM-U02 single switch module T1 (no neutral).
// z2m-source: lumi.ts #SSM-U02 (lumi.switch.l0agl1)
// z2m-source: lumi.ts #DLKZMK12LM (lumi.switch.l0acn1: the CN twin, same converters and configure;
//   exposes state / power_outage_memory / switch_type only — W5-T4 gives it its own definition)
// One relay on endpoint 1; switch_type (0xFCC0 0x000A) and power_outage_memory
// written and read back. lumi.switch.l0acn2 is not a z2m model; kept as it was.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state"}}; static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: no lumi_basic (0xFF01), the heartbeat only
    static constexpr std::array<const FzConverter*, 3> fz{{
        &::zhc::lumi::kFzLumiHeartbeat,
        &::zhc::lumi::kFzLumiSettings,      // power_outage_memory read-back
        &::zhc::lumi::kFzLumiSettingRead,   // switch_type read-back
    }};
    static constexpr std::array<const TzConverter*, 1> tz{{
        &::zhc::lumi::kTzLumiSwitchType,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.l0acn2", "lumi.switch.l0agl1" };
constexpr const char* kModelsCn[] = { "lumi.switch.l0acn1" };
}

constexpr Expose kExposes[] = {
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeSwitchType,
};
constexpr Expose kExposesCn[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePowerOutageMemory,
    ::zhc::lumi::kLumiExposeSwitchType,
};

static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

extern const PreparedDefinition kDefSSMU02{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="SSM-U02",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    // z2m SSM-U02 configure: reporting.bind(genOnOff) +
    // reporting.onOff(endpoint) on endpoint 1 only.
    .reports=::zhc::lumi::kReportsLumiOnOff,
    .reports_count=::zhc::lumi::kReportsLumiOnOffCount,
    // z2m m.forcePowerSource({powerSource: "Mains (single phase)"}).
    .power_source_override=0x01,
};
extern const PreparedDefinition kDefDLKZMK12LM{
    .zigbee_models=kModelsCn,.zigbee_models_count=sizeof(kModelsCn)/sizeof(kModelsCn[0]),.model="DLKZMK12LM",.vendor="Aqara",
    .meta=nullptr,.exposes=kExposesCn,.exposes_count=sizeof(kExposesCn)/sizeof(kExposesCn[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    // z2m DLKZMK12LM configure: reporting.bind(genOnOff) +
    // reporting.onOff(endpoint) on endpoint 1 only.
    .reports=::zhc::lumi::kReportsLumiOnOff,
    .reports_count=::zhc::lumi::kReportsLumiOnOffCount,
    // z2m m.forcePowerSource({powerSource: "Mains (single phase)"}).
    .power_source_override=0x01,
};
}
