// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Develco Co019 smart relay 16A (white label Futurehome FH9047).
// z2m: m.onOff({powerOnBehavior: false}) — binds genOnOff and reports onOff {0, MAX, 1} on every endpoint with the
//   cluster; m.electricityMeter() — power / voltage / current / energy scaled by the read multiplier / divisor pairs,
//   z2m's default reporting (metering.hpp rows).
// Deferred: OTA; the onOff configure read.
// z2m-source: develco.ts #Co019
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::develco {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = { &g::kFzOnOff, &g::kFzElectricalMeasurement, &g::kFzMetering };
const TzConverter* const kTz[] = { &g::kTzOnOff };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_b312bc6b9a0b;   // the meter rows optional
constexpr ReportingSpec kRep[] = { {0, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0}, ZHC_METER_REPORTS_DEFAULT };
static constexpr const auto& kSteps = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
constexpr const char* kModels[] = { "Co019" };
constexpr WhiteLabel kWl[] = { {"Futurehome", "FH9047"} };
}  // namespace

extern const PreparedDefinition kDef_Co019{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Co019", .vendor="Develco",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWl, .white_labels_count=sizeof(kWl)/sizeof(kWl[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]), .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::develco
