// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Feibit TCUR218W-V1 — per-track hand port (z2m v26.139.0 parity).
// Dual Track Curtain Panel
// z2m-source: feibit.ts #TCUR218W-V1
//   m.deviceEndpoints({endpoints: {top: 15, bottom: 14}})
//   m.identify()
//   m.windowCovering({controls: ["lift", "tilt"], endpointNames: ["top", "bottom"]})
//
// Per track, as z2m names them: state_<label> (OPEN / CLOSE / STOP), position_<label> and
// tilt_<label>. z2m's fz.cover_position_tilt flips the ZCL percentage (open = 100) and derives
// the state (CLOSE at lift 100); tz.cover_position_tilt sends 100 - value; tz.cover_state the
// upOpen / downClose / stop commands. Configure (windowCovering configureReporting): bind
// closuresWindowCovering and report lift + tilt {1 s, 65000, 1} on both tracks.
// identify is deferred (round-level class).
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::feibit {
namespace {
const FzConverter* const kFz_TCUR218W_V1[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
};
const TzConverter* const kTz_TCUR218W_V1[] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionZ2m,
    &::zhc::generic::kTzCoverTiltZ2m,
};
constexpr const char* kModels_TCUR218W_V1[] = { "FB56+CUR18SB2.0" };

constexpr ::zhc::EndpointLabel kEndpoints_TCUR218W_V1[] = { {"top", 15}, {"bottom", 14} };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
#define TRACK(l) \
    {"state_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, \
     sizeof(kCoverStates) / sizeof(kCoverStates[0])}, \
    {"position_" l, ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1}, \
    {"tilt_" l, ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1}
constexpr Expose kExposes_TCUR218W_V1[] = { TRACK("top"), TRACK("bottom") };
#undef TRACK
constexpr BindingSpec kBindings_TCUR218W_V1[] = { {15, 0x0102}, {14, 0x0102} };
constexpr ReportingSpec kReports_TCUR218W_V1[] = {
    {15, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},   // currentPositionLiftPercentage
    {15, 0x0102, 0x0009, 0x20, 1, 65000, 1, 0},   // currentPositionTiltPercentage
    {14, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},
    {14, 0x0102, 0x0009, 0x20, 1, 65000, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_TCUR218W_V1{
    .zigbee_models=kModels_TCUR218W_V1, .zigbee_models_count=sizeof(kModels_TCUR218W_V1)/sizeof(kModels_TCUR218W_V1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TCUR218W-V1", .vendor="Feibit",
    .meta=nullptr, .exposes=kExposes_TCUR218W_V1, .exposes_count=sizeof(kExposes_TCUR218W_V1)/sizeof(kExposes_TCUR218W_V1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TCUR218W_V1, .from_zigbee_count=sizeof(kFz_TCUR218W_V1)/sizeof(kFz_TCUR218W_V1[0]),
    .to_zigbee=kTz_TCUR218W_V1, .to_zigbee_count=sizeof(kTz_TCUR218W_V1)/sizeof(kTz_TCUR218W_V1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TCUR218W_V1, .bindings_count=sizeof(kBindings_TCUR218W_V1)/sizeof(kBindings_TCUR218W_V1[0]),
    .reports=kReports_TCUR218W_V1, .reports_count=sizeof(kReports_TCUR218W_V1)/sizeof(kReports_TCUR218W_V1[0]),
    .endpoint_map=kEndpoints_TCUR218W_V1, .endpoint_map_count=sizeof(kEndpoints_TCUR218W_V1)/sizeof(kEndpoints_TCUR218W_V1[0]),
};

}  // namespace zhc::devices::feibit
