// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Easyiot ZB-WB03 — graduated from generated/ for the action remap.
// 3-button remote control
// W6-T7b: `action` is an enum with z2m's values (was text), battery as z2m (no `voltage`, z2m exposes none) with
// z2m's battery reporting.
// z2m-source: easyiot.ts #ZB-WB03 (+ fzLocal.easyiot_action).
//
// Three-endpoint button remote (ep1..ep3). Same notes as ZB-WB01:
// kFzEasyiotAction reproduces z2m's verb remap + per-button prefix
// (ep1 -> "1_*" .. ep3 -> "3_*") from src_endpoint.
#include "definitions/easyiot/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::easyiot {
namespace {
const FzConverter* const kFz_ZB_WB03[] = {
    &kFzEasyiotAction,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kModels_ZB_WB03[] = { "ZB-WB03" };

constexpr const char* kActions_ZB_WB03[] = { "1_single", "1_double", "1_long", "2_single", "2_double", "2_long", "3_single", "3_double", "3_long" };
constexpr Expose kExposes_ZB_WB03[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions_ZB_WB03,
     sizeof(kActions_ZB_WB03) / sizeof(kActions_ZB_WB03[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};

constexpr BindingSpec kBindings_ZB_WB03[] = {
    {1, 0x0001},
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
};
// z2m configure: batteryPercentageRemaining {30, 1800, 1}.
static constexpr const auto& kReports_ZB_WB03 = ::zhc::shared_tables::kTbl_ReportingSpec_db9f0859a303;

}  // namespace

extern const PreparedDefinition kDef_ZB_WB03{
    .zigbee_models=kModels_ZB_WB03, .zigbee_models_count=sizeof(kModels_ZB_WB03)/sizeof(kModels_ZB_WB03[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-WB03", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExposes_ZB_WB03, .exposes_count=sizeof(kExposes_ZB_WB03)/sizeof(kExposes_ZB_WB03[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZB_WB03, .from_zigbee_count=sizeof(kFz_ZB_WB03)/sizeof(kFz_ZB_WB03[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZB_WB03, .bindings_count=sizeof(kBindings_ZB_WB03)/sizeof(kBindings_ZB_WB03[0]),
    .reports=kReports_ZB_WB03, .reports_count=sizeof(kReports_ZB_WB03)/sizeof(kReports_ZB_WB03[0]),
};

}  // namespace zhc::devices::easyiot
