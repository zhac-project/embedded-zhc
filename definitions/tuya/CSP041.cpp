// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: ClickSmart+ CSP041 — 1 gang switch module.
// z2m-source: tuya.ts #CSP041
//   m.onOff({powerOnBehavior: false}) (bind + onOff {0, 1 h, 0}); configure also: magic packet, bind genOnOff,
//   mains power source.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels[] = { "TS0011" };
constexpr const char* kManus[] = {
    "_TZ3000_uaa34g7v",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
// Task 58: z2m m.onOff configure = reporting.onOff {min 0, max 65000 (MAX), change 1} (modernExtend.ts:633-637, TIME_LOOKUP :116-128), not {0, 3600, 0}.
constexpr ReportingSpec kReports[] = { {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0} };
}  // namespace

extern const PreparedDefinition kDef_CSP041{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="CSP041", .vendor="ClickSmart+",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_override=0x01,
};
}  // namespace zhc::devices::tuya
