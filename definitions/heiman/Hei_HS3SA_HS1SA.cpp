// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS3SA_HS1SA — hand-maintained parity override.
//
// Graduated from generated/Hei_HS3SA_HS1SA.cpp: the generated def lowered the
// generic kFzIasZone (which emits the bare key "alarm") while the
// expose declares the semantic key "smoke". With no rename layer the
// primary sensor state never reached the shadow. z2m decodes this via
// fz.ias_smoke_alarm_1 (zoneStatus bit 0), so the typed kFzIasSmokeAlarm converter — which emits
// "smoke" directly — is at parity. Mirrors the already-correct
// HS1CA-M / HS2WD-E heiman defs and the trust / smartthings IAS ports.
// Smoke detector
// z2m-source: heiman.ts #HS3SA/HS1SA.
//
// TODO(heiman): older SmokeSensor-N / SmokeSensor-EM models do not
// publish heimanClusterSpecial in z2m today; if a future revision
// adds it, swap kFzIasZone-only for kFzHeimanSmokeSpecial alongside
// it (mirror Hei_HS1SA_E_PLUS).
// W6-T6b: z2m exposes smoke / battery_low / battery / test (fz.ias_smoke_alarm_1 + fz.battery); configure =
// genPowerCfg bind + battery reporting. tamper is still published (z2m does), not exposed; no voltage.
// z2m-source: heiman.ts #HS3SA/HS1SA
#include "definitions/heiman/_shared.hpp"
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::heiman {
namespace {
const FzConverter* const kFz_HS3SA_HS1SA[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIasSmokeAlarm,
    &::zhc::heiman::kFzHeimanIasTest,
    &::zhc::heiman::kFzHeimanIasTestAttr,
};

constexpr const char* kModels_HS3SA_HS1SA[] = { "SmokeSensor-N", "SmokeSensor-EM" };

}  // namespace


constexpr Expose kExposes_HS3SA_HS1SA[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected smoke", nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, "Indicates if the battery of this device is almost empty", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"test", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is being tested", nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0001},
    {1, 0x0500},   // ssIasZone: kept until the hub's IAS enrolment is HW-verified (W6-T3 I-1 ruling; z2m binds genPowerCfg only)
};
constexpr ReportingSpec kRep[] = { {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0} };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0x0000} };

extern const PreparedDefinition kDef_HS3SA_HS1SA{
    .zigbee_models=kModels_HS3SA_HS1SA, .zigbee_models_count=sizeof(kModels_HS3SA_HS1SA)/sizeof(kModels_HS3SA_HS1SA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS3SA/HS1SA", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS3SA_HS1SA, .exposes_count=sizeof(kExposes_HS3SA_HS1SA)/sizeof(kExposes_HS3SA_HS1SA[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS3SA_HS1SA, .from_zigbee_count=sizeof(kFz_HS3SA_HS1SA)/sizeof(kFz_HS3SA_HS1SA[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::heiman
