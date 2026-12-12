// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TW-03 — 3 gang switch.
// z2m-source: tuya.ts #TW-03
//   tuyaBase() + tuyaOnOff({powerOnBehavior2, endpoints: [l1, l2, l3]}), endpoint {l1: 1, l2: 2, l3: 3}
//   configure: magic packet; bind genOnOff on 1-3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_53927445771f;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_b0db64784be9;
constexpr const char* kModels[] = { "TS0003" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kManus[] = {
    "_TZ3000_ju82pu2b",
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior_l1", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l2", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"power_on_behavior_l3", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
}  // namespace

#define DEF_TW_03(var, manus_, exposes_, skip_, skip_count_) \
    extern const PreparedDefinition var{ \
        .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=manus_, .manufacturer_names_count=sizeof(manus_)/sizeof(manus_[0]), \
        .model="TW-03", .vendor="Tuya", \
        .meta=nullptr, .exposes=exposes_, .exposes_count=sizeof(exposes_)/sizeof(exposes_[0]), \
        .white_labels=nullptr, .white_labels_count=0, \
        .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]), \
        .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]), \
        .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket, \
        .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount, \
        .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]), \
        .endpoint_skip_keys=skip_, .endpoint_skip_keys_count=skip_count_, .power_source_when_unknown=0x01, \
    };
DEF_TW_03(kDef_TW_03, kManus, kExposes, nullptr, 0)
#undef DEF_TW_03
}  // namespace zhc::devices::tuya
