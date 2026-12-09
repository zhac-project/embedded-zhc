// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0215A_remote — security remote control.
// z2m-source: tuya.ts #TS0215A_remote
//   fz command_arm (action + action_code + action_zone) + command_emergency + battery; no toZigbee.
//   configure: bind genPowerCfg / genTime / genBasic / ssIasAce / ssIasZone on 1 (no reports).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasAceArm,
    &::zhc::generic::kFzIasAceEmergency,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kEnum0[] = { "disarm", "arm_day_zones", "arm_night_zones", "arm_all_zones", "exit_delay", "emergency" };
constexpr const char* kModels[] = { "TS0215A" };
constexpr const char* kManus[] = {
    "_TZ3000_p6ju8myv", "_TZ3000_0zrccfgx", "_TZ3000_fsiepnrh", "_TZ3000_ug1vtuzn", "_TZ3000_eo3dttwe",
    "_TZ3000_jwcixnrz", "_TZ3000_u2bbagu4", "_TZ3000_8utxxtzr",
};
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Diagnostic},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_78cb5f995d30;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Woox", "R7054"},
    {"Nedis", "ZBRC10WT"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0215A_remote{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0215A_remote", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
};
}  // namespace zhc::devices::tuya
