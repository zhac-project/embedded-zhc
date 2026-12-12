// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0115 power strip, 4 AC outlets + USB (hand port; was a generated stub that bound
// manuSpecificTuya and decoded nothing but `action`).
// z2m-source: tuya.ts #TS0115  (zigbeeModel ["TS0115"])
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1" … "l5"]})
//   endpoint {l1: 1, l2: 2, l3: 3, l4: 4, l5: 7}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket, bind genOnOff on 1, 2, 3, 4, 7, read onOff + moesStartUpOnOff
//   on 1 and onOff on 2, 3, 4, 7.
//
// state_l1 … state_l5 (l5 = the USB ports on endpoint 7); power_on_behavior (genOnOff moesStartUpOnOff
// 0x8002) bare, as z2m exposes it (ruling W2-T1).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFzGen_TS0115 = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTzGen_TS0115 = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kModelsGen_TS0115[] = { "TS0115" };
constexpr ::zhc::EndpointLabel kEndpointsGen_TS0115[] = { {"l1", 1}, {"l2", 2}, {"l3", 3}, {"l4", 4}, {"l5", 7} };
constexpr const char* kSkipGen_TS0115[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposesGen_TS0115[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindingsGen_TS0115[] = {
    {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {7, 0x0006},
};
constexpr std::uint8_t kReadOnOffStartUp[] = { 0x00, 0x00, 0x02, 0x80 };   // onOff, moesStartUpOnOff
constexpr std::uint8_t kReadOnOff[] = { 0x00, 0x00 };
constexpr ConfigStep kStepsGen_TS0115[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs,
      sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadOnOffStartUp, sizeof(kReadOnOffStartUp), 0 },
    { ConfigStepOp::Read, 2, 0x0006, 0x00, 0, kReadOnOff, sizeof(kReadOnOff), 0 },
    { ConfigStepOp::Read, 3, 0x0006, 0x00, 0, kReadOnOff, sizeof(kReadOnOff), 0 },
    { ConfigStepOp::Read, 4, 0x0006, 0x00, 0, kReadOnOff, sizeof(kReadOnOff), 0 },
    { ConfigStepOp::Read, 7, 0x0006, 0x00, 0, kReadOnOff, sizeof(kReadOnOff), 0 },
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TS0115[] = {
    {"UseeLink","SM-SO306E/K/M"},
};
extern const PreparedDefinition kDefGen_TS0115{
    .zigbee_models=kModelsGen_TS0115,.zigbee_models_count=sizeof(kModelsGen_TS0115)/sizeof(kModelsGen_TS0115[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0115",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposesGen_TS0115,.exposes_count=sizeof(kExposesGen_TS0115)/sizeof(kExposesGen_TS0115[0]),
    .white_labels=kWhiteLabels_Gen_TS0115, .white_labels_count=sizeof(kWhiteLabels_Gen_TS0115)/sizeof(kWhiteLabels_Gen_TS0115[0]),
    .from_zigbee=kFzGen_TS0115,.from_zigbee_count=sizeof(kFzGen_TS0115)/sizeof(kFzGen_TS0115[0]),
    .to_zigbee=kTzGen_TS0115,.to_zigbee_count=sizeof(kTzGen_TS0115)/sizeof(kTzGen_TS0115[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindingsGen_TS0115,.bindings_count=sizeof(kBindingsGen_TS0115)/sizeof(kBindingsGen_TS0115[0]),
    .config_steps=kStepsGen_TS0115,.config_steps_count=sizeof(kStepsGen_TS0115)/sizeof(kStepsGen_TS0115[0]),
    .endpoint_map=kEndpointsGen_TS0115,.endpoint_map_count=sizeof(kEndpointsGen_TS0115)/sizeof(kEndpointsGen_TS0115[0]),
    .endpoint_skip_keys=kSkipGen_TS0115,.endpoint_skip_keys_count=sizeof(kSkipGen_TS0115)/sizeof(kSkipGen_TS0115[0]),
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
