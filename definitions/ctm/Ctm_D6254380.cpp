// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ctm 6254380 — graduated from generated/ for an IAS-zone fix.
// 2.0 Stove guard.
//
// Parity fix: identical to mkomfy25 — z2m's `m.iasZoneAlarm` labels
// zoneStatus bit 0 = "high_temperature", bit 1 = "power_cut_off",
// bit 2 = "tamper", bit 3 = "battery_low". The auto-port emitted a
// bare `alarm` via the generic `kFzIasZone` and dropped both real
// stove-guard signals. Re-wired onto `kFzCtmStoveGuardZone`.
// z2m-source: ctm.ts #6254380.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/ctm/_shared.hpp"

namespace zhc::devices::ctm {
namespace {
const FzConverter* const kFz_D6254380[] = {
    &::zhc::generic::kFzMetering,
    &::zhc::ctm::kFzCtmStoveGuardZone,
};

constexpr const char* kModels_D6254380[] = { "mKomfy 2.0" };

constexpr ReportingSpec kMeterReports_Def_D6254380[] = {
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ConfigStep kMeterSteps_Def_D6254380[] = {
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace


// Manual: replace the dead generic `alarm` expose with the two z2m
// stove-guard zone signals (high_temperature / power_cut_off).
constexpr Expose kAutoExposes[] = {
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"high_temperature", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"power_cut_off", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0500},
    {0, 0x0702},
};
// --- end auto-generated block ---

extern const PreparedDefinition kDef_D6254380{
    .zigbee_models=kModels_D6254380, .zigbee_models_count=sizeof(kModels_D6254380)/sizeof(kModels_D6254380[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="6254380", .vendor="Ctm",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D6254380, .from_zigbee_count=sizeof(kFz_D6254380)/sizeof(kFz_D6254380[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=1,
.reports=kMeterReports_Def_D6254380,
.reports_count=sizeof(kMeterReports_Def_D6254380)/sizeof(kMeterReports_Def_D6254380[0]),
.config_steps=kMeterSteps_Def_D6254380,
.config_steps_count=sizeof(kMeterSteps_Def_D6254380)/sizeof(kMeterSteps_Def_D6254380[0]),
};

}  // namespace zhc::devices::ctm
