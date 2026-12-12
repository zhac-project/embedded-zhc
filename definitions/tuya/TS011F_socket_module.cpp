// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_socket_module — socket module.
// z2m-source: tuya.ts #TS011F_socket_module
//   tuyaBase() + tuyaOnOff(); configure: magic packet; bind genOnOff + reporting.onOff {0, 1 h, 0} on 1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kEnum0[] = { "off", "previous", "on" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_oiymh3qu",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_bf89a45b9e68;
constexpr WhiteLabel kWhiteLabels[] = {
    {"LoraTap", "RR400ZB"},
    {"LoraTap", "SP400ZB"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_socket_module{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_socket_module", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
