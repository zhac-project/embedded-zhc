// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS15A_M — hand-maintained parity override.
//
// Graduated from generated/Hei_HS15A_M.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "smoke". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_smoke_alarm_1 (zoneStatus bit 0), so the typed kFzIasSmokeAlarm converter — which emits
// "smoke" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Smoke detector relabeled for zipato
// z2m-source: heiman.ts #HS15A-M.
// W6-T6b: + m.iasWarning() (warning: z2m's composite as one object, the library's IAS WD writer; stop defaults
// level low / strobe off / 0 s); configure = m.battery's (genPowerCfg bind, percentage reporting, read); no voltage.
// z2m-source: heiman.ts #HS15A-M
#include "definitions/_generic/ias_wd.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
static constexpr const auto& kTz_HS15A_M = ::zhc::shared_tables::kTbl_TzPtr_735211ea034b;
static constexpr const auto& kFz_HS15A_M = ::zhc::shared_tables::kTbl_FzPtr_79084e741f64;

constexpr const char* kModels_HS15A_M[] = { "HS15A-M" };

}  // namespace


constexpr Expose kExposes_HS15A_M[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    ::zhc::generic::kExposeWarning,
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x0000} };

extern const PreparedDefinition kDef_HS15A_M{
    .zigbee_models=kModels_HS15A_M, .zigbee_models_count=sizeof(kModels_HS15A_M)/sizeof(kModels_HS15A_M[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS15A-M", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS15A_M, .exposes_count=sizeof(kExposes_HS15A_M)/sizeof(kExposes_HS15A_M[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS15A_M, .from_zigbee_count=sizeof(kFz_HS15A_M)/sizeof(kFz_HS15A_M[0]),
    .to_zigbee=kTz_HS15A_M, .to_zigbee_count=sizeof(kTz_HS15A_M)/sizeof(kTz_HS15A_M[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::heiman
