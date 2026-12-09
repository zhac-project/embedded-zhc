// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Terncy CL001 — generic on/off + level + color_temp.
// Beevon ceiling light (range 50..500 mireds, powerOnBehavior +
// effect explicitly disabled by z2m). The auto-generator collapsed
// `m.light({colorTemp: {range: …}})` to on/off+brightness only,
// dropping the CT axis. Hand-rewritten to add kFzColorTemperature /
// kTzColorTemp + the lightingColorCtrl binding.
// z2m-source: terncy.ts #CL001.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::terncy {
namespace {

static constexpr const auto& kFz_CL001 = ::zhc::shared_tables::kTbl_FzPtr_01ae9b24077f;
static constexpr const auto& kTz_CL001 = ::zhc::shared_tables::kTbl_TzPtr_edf182ee8499;
constexpr const char* kModels_CL001[] = { "CL001" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_1a423f485eb7;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_CL001{
    .zigbee_models=kModels_CL001, .zigbee_models_count=sizeof(kModels_CL001)/sizeof(kModels_CL001[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CL001", .vendor="Terncy",
    .meta=nullptr,
    .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_CL001, .from_zigbee_count=sizeof(kFz_CL001)/sizeof(kFz_CL001[0]),
    .to_zigbee=kTz_CL001, .to_zigbee_count=sizeof(kTz_CL001)/sizeof(kTz_CL001[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::terncy
