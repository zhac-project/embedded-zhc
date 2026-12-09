// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Mercator SMA02P — hand-rewritten (typed IAS motion).
// Motion detector.
//
// z2m: fz.ias_occupancy_alarm_1 + fz.battery + fz.ias_occupancy_alarm_1_report
//   exposes: occupancy, battery_low, tamper, battery, battery_voltage
//
// 2026-04-28p MERCATOR sweep — replaces generic kFzIasZone (which
// emits the generator-style `alarm` key) with kFzIasMotionAlarm so
// the surfaced key is the semantic z2m `occupancy` boolean.
//
// z2m-source: mercator.ts #SMA02P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::mercator {
namespace {

static constexpr const auto& kFz_SMA02P = ::zhc::shared_tables::kTbl_FzPtr_8f68c5d7b9da;

constexpr const char* kModels_SMA02P[] = { "TS0202" };
constexpr const char* kManus_SMA02P[] = { "_TYZB01_qjqgmqxr" };

static constexpr const auto& kExposes_SMA02P = ::zhc::shared_tables::kTbl_Expose_9d769514aab4;

static constexpr const auto& kBindings_SMA02P = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

}  // namespace

extern const PreparedDefinition kDef_SMA02P{
    .zigbee_models=kModels_SMA02P, .zigbee_models_count=sizeof(kModels_SMA02P)/sizeof(kModels_SMA02P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SMA02P, .manufacturer_names_count=sizeof(kManus_SMA02P)/sizeof(kManus_SMA02P[0]),
    .model="SMA02P", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SMA02P, .exposes_count=sizeof(kExposes_SMA02P)/sizeof(kExposes_SMA02P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SMA02P, .from_zigbee_count=sizeof(kFz_SMA02P)/sizeof(kFz_SMA02P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SMA02P, .bindings_count=sizeof(kBindings_SMA02P)/sizeof(kBindings_SMA02P[0]),
};

}  // namespace zhc::devices::mercator
