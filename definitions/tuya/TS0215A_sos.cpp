// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0215A_sos — SOS button.
// z2m-source: tuya.ts #TS0215A_sos
//   fz command_emergency (ssIasAce cmd 0x02 -> action emergency) + battery; no toZigbee.
//   configure: bind genPowerCfg / genTime / genBasic / ssIasAce / ssIasZone on 1; battery % + voltage reports.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasAceEmergency,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kEnum0[] = { "emergency" };
constexpr const char* kModels[] = { "TS0215A" };
constexpr const char* kManus[] = {
    "_TZ3000_4fsgukof", "_TZ3000_wr2ucaj9", "_TZ3000_zsh6uat3", "_TZ3000_tj4pwzzm", "_TZ3000_2izubafb",
    "_TZ3000_pkfazisv", "_TZ3000_0dumfk2z", "_TZ3000_ssp0maqm", "_TZ3000_p3fph1go", "_TZ3000_9r5jaajv",
    "_TZ3000_nxdziqzc", "_TZ3000_irwuzilv", "_TZ3000_gjiggmio",
};
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Diagnostic},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_78cb5f995d30;
constexpr ReportingSpec kReports[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0},
    {1, 0x0001, 0x0020, 0x20, 3600, 65000, 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Tuya", "BT400B"},
    {"Woox", "R7052"},
    {"Nedis", "ZBPB10BK"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0215A_sos{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0215A_sos", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}  // namespace zhc::devices::tuya
