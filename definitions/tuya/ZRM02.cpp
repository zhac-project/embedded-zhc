// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Novato ZRM02 — 2 gang relay module.
// z2m-source: tuya.ts #ZRM02
//   tuyaBase() + tuyaOnOff({powerOutageMemory, endpoints [l1, l2]}) + m.enumLookup switch_type on l1 only
//   (genOnOff 0x8001, manufacturer 0x1141); power_outage_memory bare.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/onoff_extras.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: tuyaBase's magic packet; the switch_type enumLookup reads genOnOff 0x8001 (manufacturer 0x1141).
static constexpr const auto& kSteps = ::zhc::shared_tables::kTbl_ConfigStep_5b82a9589f02;
// m.enumLookup({endpointName: l1}): only endpoint 1's switch_type (switch_type_l1).
constexpr FzConverter kFzSwitchTypeL1 = [] { FzConverter c = ::zhc::tuya::kFzTuyaSwitchType1141; c.endpoint = 1; return c; }();
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &kFzSwitchTypeL1,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_d640e24badbd;
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "momentary", "toggle", "state" };
constexpr const char* kModels[] = { "TS000F" };
constexpr const char* kManus[] = {
    "_TZ3218_sgbsg6mr",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type_l1", ExposeType::Enum, Access::StateSet, nullptr, "External switch type (shared between channels)", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
constexpr const char* kSkip[] = { "power_outage_memory" };
}  // namespace

extern const PreparedDefinition kDef_ZRM02{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZRM02", .vendor="Novato",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
