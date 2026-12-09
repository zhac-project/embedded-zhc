// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Mercator SMA04P — hand-rewritten (typed IAS contact).
// Contact sensor.
//
// z2m: fz.ias_contact_alarm_1 + fz.battery + fz.ias_contact_alarm_1_report
//   exposes: contact, battery_low, tamper, battery, battery_voltage
//
// 2026-04-28p MERCATOR sweep — replaces generic kFzIasZone (which
// emits the generator-style `alarm` key) with kFzIasContactAlarm so
// the surfaced key is the semantic z2m `contact` boolean.
//
// z2m-source: mercator.ts #SMA04P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::mercator {
namespace {

static constexpr const auto& kFz_SMA04P = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

constexpr const char* kModels_SMA04P[] = { "TS0203" };
constexpr const char* kManus_SMA04P[] = { "_TZ3000_wbrlnkm9" };

static constexpr const auto& kExposes_SMA04P = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kBindings_SMA04P = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

}  // namespace

extern const PreparedDefinition kDef_SMA04P{
    .zigbee_models=kModels_SMA04P, .zigbee_models_count=sizeof(kModels_SMA04P)/sizeof(kModels_SMA04P[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SMA04P, .manufacturer_names_count=sizeof(kManus_SMA04P)/sizeof(kManus_SMA04P[0]),
    .model="SMA04P", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SMA04P, .exposes_count=sizeof(kExposes_SMA04P)/sizeof(kExposes_SMA04P[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SMA04P, .from_zigbee_count=sizeof(kFz_SMA04P)/sizeof(kFz_SMA04P[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SMA04P, .bindings_count=sizeof(kBindings_SMA04P)/sizeof(kBindings_SMA04P[0]),
};

}  // namespace zhc::devices::mercator
