// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lonsonho TS130F_dual — per-curtain hand port (z2m v26.139.0 parity).
// Dual curtain/blind module
// z2m-source: lonsonho.ts #TS130F_dual
//   extend [tuya.clusters.addTuyaClosuresWindowCoveringCluster(), tuya.modernExtend.tuyaCoverSwitchType()]
//   fromZigbee [fz.cover_position_tilt, tuya.fz.cover_options]
//   toZigbee [tz.cover_state, tz.cover_position_tilt, tuya.tz.cover_calibration, tuya.tz.cover_reversal]
//   meta {multiEndpoint, coverInverted}, endpoint {left: 1, right: 2}
//
// Per curtain: state_<label> (OPEN / CLOSE / STOP; with coverInverted CLOSE at lift 0),
// position_<label> (lift % as reported and sent), moving_<label>, calibration_<label>,
// motor_reversal_<label>, calibration_time_<label>. switch_type (closuresWindowCovering 0x8000,
// momentary / toggle) is published bare as z2m's enumLookup does. tuyaCoverSwitchType reads
// switch_type at configure (GET access): not ported. The port's closuresWindowCovering binds are kept.
// Graduated 2026-09-02 (z2m v26.103.0, #13052) to add `_TZ3000_wvedmwyp`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::lonsonho {
namespace {
const FzConverter* const kFz_TS130F_dual[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::tuya::kFzTuyaCoverOptions,
    &::zhc::tuya::kFzTuyaCoverSwitchType,
};
const TzConverter* const kTz_TS130F_dual[] = {
    &::zhc::generic::kTzCoverPosition,    // position + state, as given (coverInverted)
    &::zhc::tuya::kTzTuyaCoverCalibration,
    &::zhc::tuya::kTzTuyaCoverCalibrationTime,
    &::zhc::tuya::kTzTuyaCoverReversal,
    &::zhc::tuya::kTzTuyaCoverSwitchType,
};
constexpr const char* kModels_TS130F_dual[] = { "TS130F" };
constexpr const char* kManus_TS130F_dual[] = { "_TZ3000_j1xl73iw", "_TZ3000_kmsbwdol", "_TZ3000_esynmmox", "_TZ3000_l6iqph4f", "_TZ3000_xdo0hj1k", "_TZ3000_bmhwnl7s", "_TZ3000_wvedmwyp" };
constexpr ::zhc::EndpointLabel kEndpoints_TS130F_dual[] = { {"left", 1}, {"right", 2} };
constexpr const char* kSkip_TS130F_dual[] = { "switch_type" };
constexpr const char* kEnumMoving[] = { "UP", "STOP", "DOWN" };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kSwitchTypes[] = { "momentary", "toggle" };
#define CURTAIN(l) \
    {"moving_" l, ExposeType::Enum, Access::State, nullptr, nullptr, kEnumMoving, \
     sizeof(kEnumMoving) / sizeof(kEnumMoving[0])}, \
    {"calibration_time_" l, ExposeType::Numeric, Access::StateSet, "s", "Calibration time", nullptr, 0, \
     ExposeCategory::State, 0, 500, 0}, \
    {"state_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates, \
     sizeof(kCoverStates) / sizeof(kCoverStates[0])}, \
    {"position_" l, ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1}, \
    {"calibration_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"motor_reversal_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
constexpr Expose kExposes_TS130F_dual[] = {
    CURTAIN("left"), CURTAIN("right"),
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the installed switch", kSwitchTypes,
     sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]), ExposeCategory::Config},
};
#undef CURTAIN
constexpr BindingSpec kBindings_TS130F_dual[] = { {1, 0x0102}, {2, 0x0102} };
constexpr WhiteLabel kWhiteLabels_TS130F_dual[] = {
    {"Girier","TS130F_GIRIER_DUAL"},
};
}  // namespace

extern const PreparedDefinition kDef_TS130F_dual{
    .zigbee_models=kModels_TS130F_dual, .zigbee_models_count=sizeof(kModels_TS130F_dual)/sizeof(kModels_TS130F_dual[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS130F_dual, .manufacturer_names_count=sizeof(kManus_TS130F_dual)/sizeof(kManus_TS130F_dual[0]),
    .model="TS130F_dual", .vendor="Lonsonho",
    .meta=nullptr, .exposes=kExposes_TS130F_dual, .exposes_count=sizeof(kExposes_TS130F_dual)/sizeof(kExposes_TS130F_dual[0]),
    .white_labels=kWhiteLabels_TS130F_dual, .white_labels_count=sizeof(kWhiteLabels_TS130F_dual)/sizeof(kWhiteLabels_TS130F_dual[0]),
    .from_zigbee=kFz_TS130F_dual, .from_zigbee_count=sizeof(kFz_TS130F_dual)/sizeof(kFz_TS130F_dual[0]),
    .to_zigbee=kTz_TS130F_dual, .to_zigbee_count=sizeof(kTz_TS130F_dual)/sizeof(kTz_TS130F_dual[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TS130F_dual, .bindings_count=sizeof(kBindings_TS130F_dual)/sizeof(kBindings_TS130F_dual[0]),
    .endpoint_map=kEndpoints_TS130F_dual, .endpoint_map_count=sizeof(kEndpoints_TS130F_dual)/sizeof(kEndpoints_TS130F_dual[0]),
    .endpoint_skip_keys=kSkip_TS130F_dual, .endpoint_skip_keys_count=sizeof(kSkip_TS130F_dual)/sizeof(kSkip_TS130F_dual[0]),
};

}  // namespace zhc::devices::lonsonho
