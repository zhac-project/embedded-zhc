// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes MS-108ZR — Zigbee + RF curtain switch module.
// z2m-source: tuya.ts #MS-108ZR
//   tuyaBase() + tuyaCoverSwitchType() + fz tuya cover_options (moving / motor_reversal / calibration_time) +
//   cover_position_tilt with meta coverInverted; tz cover_state / cover_position_tilt, moes_cover_calibration
//   (calibration_time × 10), cover_reversal. Converters as Lonsonho TS130F_dual (tuyaCoverSwitchType, coverInverted).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure: tuyaBase's magic packet; tuyaCoverSwitchType (m.enumLookup) reads closuresWindowCovering 0x8000.
constexpr std::uint8_t kSwitchTypeAttr[] = { 0x00, 0x80 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Read, 1, 0x0102, 0, 0, kSwitchTypeAttr, sizeof(kSwitchTypeAttr), 0 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2mInverted,
    &::zhc::tuya::kFzTuyaCoverOptions,
    &::zhc::tuya::kFzTuyaCoverSwitchType,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzCoverPosition,
    &::zhc::tuya::kTzTuyaCoverCalibrationTime,
    &::zhc::tuya::kTzTuyaCoverReversal,
    &::zhc::tuya::kTzTuyaCoverSwitchType,
};
constexpr const char* kEnum0[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kEnum1[] = { "UP", "STOP", "DOWN" };
constexpr const char* kEnum2[] = { "momentary", "toggle" };
constexpr const char* kModels[] = { "TS130F" };
constexpr const char* kManus[] = {
    "_TZ3000_1dd0d5yi",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"calibration_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 500, 0},
    {"moving", ExposeType::Enum, Access::State, nullptr, nullptr, kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::State},
    {"motor_reversal", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State},
    {"switch_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of the installed switch", kEnum2, sizeof(kEnum2) / sizeof(kEnum2[0]), ExposeCategory::Config},
};
}  // namespace

extern const PreparedDefinition kDef_MS_108ZR{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="MS-108ZR", .vendor="Moes",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};
}  // namespace zhc::devices::tuya
