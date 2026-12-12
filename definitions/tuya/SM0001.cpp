// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: SM0001 switch (Zemismart ZM-H7 hand wave wall switch).
// z2m-source: tuya.ts #SM0001 — tuyaBase() + tuyaOnOff(): fz.on_off / tz.on_off and tuyaFz / tuyaTz
// power_on_behavior_1 (genOnOff 0x8002 {off, on, previous}); configure: magic packet + bind genOnOff.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr const char* kModels[] = { "SM0001" };
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kPob[] = { "off", "on", "previous" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss",
     kPob, sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
}
constexpr WhiteLabel kWhiteLabels_SM0001[] = {
    {"Zemismart","ZM-H7"},
};
extern const PreparedDefinition kDefSM0001{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="SM0001",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_SM0001, .white_labels_count=sizeof(kWhiteLabels_SM0001)/sizeof(kWhiteLabels_SM0001[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::magic_packet(),.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .power_source_when_unknown=0x01,
};
}
