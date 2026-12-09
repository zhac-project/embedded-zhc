// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya QS-Zigbee-SEC01-DC — 1 gang DC relay module.
// z2m-source: tuya.ts #QS-Zigbee-SEC01-DC
//   tuyaBase() + tuyaOnOff({powerOutageMemory}) + m.enumLookup switch_type (genOnOff 0x8001, manufacturer 0x1141);
//   configure: magic packet, enumLookup read, bind genOnOff + onOff {0, 1 h, 0}; mains power source.
//   Not ported: z2m also re-labels the device type EndDevice (the hub keeps the interview's type).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/onoff_extras.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: tuyaBase's magic packet; the switch_type enumLookup reads genOnOff 0x8001 (manufacturer 0x1141).
static constexpr const auto& kSteps = ::zhc::shared_tables::kTbl_ConfigStep_5b82a9589f02;
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_22c2890bd154;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_d640e24badbd;
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "momentary", "toggle", "state" };
constexpr const char* kModels[] = { "TS000F" };
constexpr const char* kManus[] = {
    "_TZ3218_hdc8bbha",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "External switch type", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_bf89a45b9e68;
}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_SEC01_DC{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="QS-Zigbee-SEC01-DC", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=0x01,
};
}  // namespace zhc::devices::tuya
