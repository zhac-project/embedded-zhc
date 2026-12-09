// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara VC-X01D — Valve controller T1.
// z2m-source: lumi.ts #VC-X01D.
// z2m: m.onOff({powerOnBehavior: false}) + m.battery({dontDividePercentage: true}),
// no lumi_basic. Their configure: bind genOnOff and report onOff {MIN 0, MAX 65000,
// change 1}; bind genPowerCfg and report batteryPercentageRemaining {1 h, MAX, 10}.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBatteryNoDivide,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels[] = { "lumi.valve.agl001" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_336f980f3a96;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
};
}  // namespace

extern const PreparedDefinition kDefVC_X01D{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="VC-X01D",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
};
}  // namespace zhc::devices::lumi
