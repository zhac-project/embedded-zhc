// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara LLKZMK11LM dual relay module.
// z2m-source: lumi.ts #LLKZMK11LM (lumi.relay.c2acn01)
// z2m endpoint map {l1: 1, l2: 2}. power from genAnalogInput (lumi_power) and the
// MI struct, energy / voltage / current from the MI struct (lumi_basic: tags 149,
// 150 x 0.1, 151 as is, 152); interlock written to genBinaryOutput 0xFF06
// (lumi_interlock, no read-back in z2m either).
// power_outage_memory: z2m's two genBasic 0xFFF0 writes (kTzLumiPowerOutageMemoryBasic2, W6-T1).
// Not ported: lumi_basic_raw (genBasic "raw" frames), the relay state from MI tags 100 / 101.
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_l1"}, {2,"state_l2"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
// z2m lumi_interlock: genBinaryOutput 65286 (0xFF06) bool, code 0x115F.
constexpr ::zhc::generic::ZclWriteSpec kInterlockSpec{"interlock", 0xFF06, 0x10, 0x115F, nullptr, 0, ::zhc::generic::kZclWriteTruthy};
constexpr TzConverter kTzInterlock = ::zhc::generic::zcl_write_tz("genBinaryOutput", 0x0010, &kInterlockSpec);
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 2> fz{{
        &::zhc::lumi::kFzLumiBasicMeter,    // lumi_basic: tags 149-152
        &::zhc::lumi::kFzLumiPowerAnalog,   // lumi_power
    }};
    static constexpr std::array<const TzConverter*, 3> tz{{
        &::zhc::lumi::kTzLumiStateL1,
        &::zhc::lumi::kTzLumiStateL2,
        &kTzInterlock,
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
// The factory's list with z2m's power-outage writer (two genBasic 0xFFF0 writes) in place of its 0xFCC0 one,
// which would claim the key first.
const TzConverter* const kTz[] = { &::zhc::generic::kTzOnOff, &::zhc::lumi::kTzLumiPowerOutageMemoryBasic2,
    &::zhc::lumi::kTzLumiLedDisabledNight, &::zhc::lumi::kTzLumiStateL1, &::zhc::lumi::kTzLumiStateL2, &kTzInterlock };
constexpr const char* kModels[] = { "lumi.relay.c2acn01" };
}

constexpr Expose kExposes[] = {
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    ::zhc::lumi::kLumiExposePower,
    ::zhc::lumi::kLumiExposeEnergy,
    ::zhc::lumi::kLumiExposeCurrent,
    {"power_outage_memory", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable the power outage memory, this recovers the on/off mode after power failure", nullptr, 0, ExposeCategory::Config},
    {"interlock", ExposeType::Binary, Access::StateSet, nullptr,
     "Enabling prevents both relais being on at the same time", nullptr, 0},
};

extern const PreparedDefinition kDefLLKZMK11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="LLKZMK11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    // z2m m.forcePowerSource({powerSource: "Mains (single phase)"}).
    .power_source_override=0x01,
};
}
