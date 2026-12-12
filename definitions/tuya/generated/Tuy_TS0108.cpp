// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0108 socket with 2 USB (hand port of the generated copy).
// z2m-source: tuya.ts #TS0108  (fingerprint TS0108 / _TYZB01_7yidyqxd — z2m's only TS0108 definition)
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff()   (no endpoints)
//   exposes: e.switch().withEndpoint("l1" / "l2"); endpoint {l1: 1, l2: 7};
//   meta {multiEndpoint, disableDefaultResponse (no hub equivalent)}
//   configure: tuya.configureMagicPacket, bind genOnOff on 1 and 7 (no reporting)
//
// state_l1 (socket, endpoint 1) / state_l2 (USB, endpoint 7); tuyaOnOff() also exposes a bare `state`
// (written to endpoint 1) and a bare power_on_behavior (genOnOff moesStartUpOnOff 0x8002, ruling W2-T1).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz_TS0108 = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTz_TS0108 = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kModels_TS0108[] = { "TS0108" };
constexpr const char* kManus_TS0108[] = { "_TYZB01_7yidyqxd" };
constexpr ::zhc::EndpointLabel kEndpoints_TS0108[] = { {"l1", 1}, {"l2", 7} };
constexpr const char* kSkip_TS0108[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes_TS0108[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_TS0108[] = {
    {1, 0x0006},
    {7, 0x0006},
};
}  // namespace

constexpr WhiteLabel kWhiteLabels_TS0108[] = {
    {"Larkkey","PS580"},
};
extern const PreparedDefinition kDef_TS0108{
    .zigbee_models=kModels_TS0108, .zigbee_models_count=sizeof(kModels_TS0108)/sizeof(kModels_TS0108[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS0108, .manufacturer_names_count=sizeof(kManus_TS0108)/sizeof(kManus_TS0108[0]),
    .model="TS0108", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_TS0108, .exposes_count=sizeof(kExposes_TS0108)/sizeof(kExposes_TS0108[0]),
    .white_labels=kWhiteLabels_TS0108, .white_labels_count=sizeof(kWhiteLabels_TS0108)/sizeof(kWhiteLabels_TS0108[0]),
    .from_zigbee=kFz_TS0108, .from_zigbee_count=sizeof(kFz_TS0108)/sizeof(kFz_TS0108[0]),
    .to_zigbee=kTz_TS0108, .to_zigbee_count=sizeof(kTz_TS0108)/sizeof(kTz_TS0108[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TS0108, .bindings_count=sizeof(kBindings_TS0108)/sizeof(kBindings_TS0108[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_TS0108, .endpoint_map_count=sizeof(kEndpoints_TS0108)/sizeof(kEndpoints_TS0108[0]),
    .endpoint_skip_keys=kSkip_TS0108, .endpoint_skip_keys_count=sizeof(kSkip_TS0108)/sizeof(kSkip_TS0108[0]),
    .power_source_when_unknown=0x01,
};

}  // namespace zhc::devices::tuya
