// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: graduated to fix wrong-cluster valve position/state.
// Zigbee smart water valve (1").
//
// z2m-source: sinope.ts #VA4201WZ — fromZigbee
//   [fz.cover_position_via_brightness, fz.cover_state_via_onoff, fz.battery],
//   toZigbee [tz.cover_via_brightness].
//
// See Sin_VA4200WZ.cpp for rationale: the generated def read/wrote the
// `closuresWindowCovering` cluster, but this valve uses genLevelCtrl
// (position) + genOnOff (open/closed). Swap in the Sinopé valve
// converters and bind those clusters.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sinope/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sinope {
namespace {
const FzConverter* const kFz_VA4201WZ[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::sinope::kFzSinopeValvePosition,  // genLevelCtrl → position + state
    &::zhc::sinope::kFzSinopeValveState,     // genOnOff → state
};
const TzConverter* const kTz_VA4201WZ[] = {
    &::zhc::sinope::kTzSinopeValvePosition,  // position + state → genLevelCtrl
};
constexpr const char* kModels_VA4201WZ[] = { "VA4201WZ" };

}  // namespace

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_3f84cc7db783;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_525cd5251b95;

extern const PreparedDefinition kDef_VA4201WZ{
    .zigbee_models=kModels_VA4201WZ, .zigbee_models_count=sizeof(kModels_VA4201WZ)/sizeof(kModels_VA4201WZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VA4201WZ", .vendor="Sinope",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_VA4201WZ, .from_zigbee_count=sizeof(kFz_VA4201WZ)/sizeof(kFz_VA4201WZ[0]),
    .to_zigbee=kTz_VA4201WZ, .to_zigbee_count=sizeof(kTz_VA4201WZ)/sizeof(kTz_VA4201WZ[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::sinope
