// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0205 IAS smoke sensor. IAS alarm v2.
// z2m-source: tuya.ts #TS0205 (m.battery + m.iasZoneAlarm smoke, alarm_1 +
// tamper): smoke and tamper, no battery_low, from the status change, a zoneStatus
// report and a read response.
// `_TZ3210_up3pngle` (TS0205_smoke_2) has its own def below: z2m configures
// batteryPercentageRemaining reporting for that manufacturer only
// ("Required for this version", PR 8004); on other TS0205 it fails (#22421).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasZoneAlarmSmokeTamper,   // smoke + tamper (no battery_low) from the command, a report and a read response
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzIgnoreIlluminanceReport,
};
constexpr const char* kModels[] = { "TS0205" };
}

// z2m exposes m.battery() (battery %) + the iasZoneAlarm pair smoke, tamper — no battery_low.
constexpr Expose kExposes[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
// Only `_TZ3210_up3pngle` binds genPowerCfg in z2m (tuya.ts:3531-3538); the generic TS0205 binds nothing (#22421).
static constexpr const auto& kBinds_up3pngle = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;


constexpr WhiteLabel kWhiteLabels_TS0205[] = {
    {"Tuya","TS0205_smoke_2"},
    {"Nedis","ZBDS10WT"},
    {"Tesla Smart","TSL-SEN-SMOKE"},
    {"Dongguan Daying Electornics Technology","YG400A"},
};
extern const PreparedDefinition kDefTS0205{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0205",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0205, .white_labels_count=sizeof(kWhiteLabels_TS0205)/sizeof(kWhiteLabels_TS0205[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .bindings=nullptr,.bindings_count=0,
};

namespace {
constexpr const char* kManus_up3pngle[] = { "_TZ3210_up3pngle" };
// z2m reporting.batteryPercentageRemaining: min HOUR, max MAX (65000), change 0.
static constexpr const auto& kReports_up3pngle = ::zhc::shared_tables::kTbl_ReportingSpec_e6bf04130131;
// …followed by a read of the same attribute.
constexpr std::uint8_t kReadBatteryPct[] = { 0x21, 0x00 };
constexpr ConfigStep kConfigSteps_up3pngle[] = {
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBatteryPct, sizeof(kReadBatteryPct), 0 },
};
}  // namespace

static constexpr const auto& kWL_kDefTS0205_up3pngle = ::zhc::tuya::z2m_white_labels::kTS0205;
extern const PreparedDefinition kDefTS0205_up3pngle{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_up3pngle,.manufacturer_names_count=sizeof(kManus_up3pngle)/sizeof(kManus_up3pngle[0]),
    .model="TS0205",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefTS0205_up3pngle, .white_labels_count=sizeof(kWL_kDefTS0205_up3pngle)/sizeof(kWL_kDefTS0205_up3pngle[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBinds_up3pngle,.bindings_count=sizeof(kBinds_up3pngle)/sizeof(kBinds_up3pngle[0]),
    .reports=kReports_up3pngle,.reports_count=sizeof(kReports_up3pngle)/sizeof(kReports_up3pngle[0]),
    .config_steps=kConfigSteps_up3pngle,
    .config_steps_count=sizeof(kConfigSteps_up3pngle)/sizeof(kConfigSteps_up3pngle[0]),
};
}
