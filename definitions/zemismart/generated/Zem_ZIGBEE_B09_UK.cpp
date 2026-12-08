// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart ZIGBEE-B09-UK smart outlet with USB port — hand port of the generated copy.
// z2m-source: zemismart.ts #ZIGBEE-B09-UK
//   (fingerprint TS011F / _TZ3000_zigisuyh, _TZ3000_v4mevirn, _TZ3000_mlswgkc3, _TZ3000_gazjngjl)
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({powerOutageMemory, endpoints: ["l1", "l2"]})
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff on 1 and 2, reporting.onOff {0, 1 h, 0} on 1 and 2
//
// state_l1 / state_l2; power_outage_memory (genOnOff moesStartUpOnOff 0x8002, on / off / restore) bare,
// as z2m's fz returns it. _TZ3000_gazjngjl was missing (its generated copy is neutered).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::zemismart {
namespace {
const FzConverter* const kFz_ZIGBEE_B09_UK[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
};
const TzConverter* const kTz_ZIGBEE_B09_UK[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
};
constexpr const char* kModels_ZIGBEE_B09_UK[] = { "TS011F" };
constexpr const char* kManus_ZIGBEE_B09_UK[] = { "_TZ3000_zigisuyh", "_TZ3000_v4mevirn", "_TZ3000_mlswgkc3",
                                                 "_TZ3000_gazjngjl" };
constexpr ::zhc::EndpointLabel kEndpoints_ZIGBEE_B09_UK[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_ZIGBEE_B09_UK[] = { "power_outage_memory" };
constexpr const char* kPomValues[] = { "on", "off", "restore" };
constexpr Expose kExposes_ZIGBEE_B09_UK[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage",
     kPomValues, sizeof(kPomValues) / sizeof(kPomValues[0]), ExposeCategory::Config},
};
constexpr BindingSpec kBindings_ZIGBEE_B09_UK[] = {
    {1, 0x0006},
    {2, 0x0006},
};
constexpr ReportingSpec kReports_ZIGBEE_B09_UK[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_ZIGBEE_B09_UK{
    .zigbee_models=kModels_ZIGBEE_B09_UK, .zigbee_models_count=sizeof(kModels_ZIGBEE_B09_UK)/sizeof(kModels_ZIGBEE_B09_UK[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZIGBEE_B09_UK, .manufacturer_names_count=sizeof(kManus_ZIGBEE_B09_UK)/sizeof(kManus_ZIGBEE_B09_UK[0]),
    .model="ZIGBEE-B09-UK", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExposes_ZIGBEE_B09_UK, .exposes_count=sizeof(kExposes_ZIGBEE_B09_UK)/sizeof(kExposes_ZIGBEE_B09_UK[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZIGBEE_B09_UK, .from_zigbee_count=sizeof(kFz_ZIGBEE_B09_UK)/sizeof(kFz_ZIGBEE_B09_UK[0]),
    .to_zigbee=kTz_ZIGBEE_B09_UK, .to_zigbee_count=sizeof(kTz_ZIGBEE_B09_UK)/sizeof(kTz_ZIGBEE_B09_UK[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZIGBEE_B09_UK, .bindings_count=sizeof(kBindings_ZIGBEE_B09_UK)/sizeof(kBindings_ZIGBEE_B09_UK[0]),
    .reports=kReports_ZIGBEE_B09_UK, .reports_count=sizeof(kReports_ZIGBEE_B09_UK)/sizeof(kReports_ZIGBEE_B09_UK[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_ZIGBEE_B09_UK, .endpoint_map_count=sizeof(kEndpoints_ZIGBEE_B09_UK)/sizeof(kEndpoints_ZIGBEE_B09_UK[0]),
    .endpoint_skip_keys=kSkip_ZIGBEE_B09_UK, .endpoint_skip_keys_count=sizeof(kSkip_ZIGBEE_B09_UK)/sizeof(kSkip_ZIGBEE_B09_UK[0]),
};

}  // namespace zhc::devices::zemismart
