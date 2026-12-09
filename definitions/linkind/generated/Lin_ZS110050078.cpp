// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Linkind ZS110050078 — hand-rewritten 2026-04-28q.
// Door/window Sensor.
// z2m bundle: fz.ias_contact_alarm_1 + fz.battery → typed IAS.
// z2m-source: linkind.ts #ZS110050078.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::linkind {
namespace {
static constexpr const auto& kFz_ZS110050078 = ::zhc::shared_tables::kTbl_FzPtr_b7e655ec14be;

constexpr const char* kModels_ZS110050078[] = { "ZB-DoorSensor-D0003" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_cca59b5adc54;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

extern const PreparedDefinition kDef_ZS110050078{
    .zigbee_models=kModels_ZS110050078, .zigbee_models_count=sizeof(kModels_ZS110050078)/sizeof(kModels_ZS110050078[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZS110050078", .vendor="Linkind",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZS110050078, .from_zigbee_count=sizeof(kFz_ZS110050078)/sizeof(kFz_ZS110050078[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::linkind
