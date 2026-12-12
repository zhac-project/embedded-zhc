// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: TZE200_vdiuwbkq cover motor — z2m parity v26.95.0.
// GRADUATED from definitions/tuya/generated/Gen__TZE200_vdiuwbkq.cpp.
// z2m v26.95.0 renamed the motor_direction labels: the inline lookup
// {forward:0, back:1} became valueConverter.tubularMotorDirection,
// {normal:0, reversed:1}. Wire values unchanged; only the published
// strings differ. Renamed for z2m parity (product decision).
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_vdiuwbkq).
// Task 41 (z2m tuya.ts:26583-26599 M515EGBZTN, tuyaBase({dp: true})): `_TZE200_gubdgai2` is the same definition (it was a dual curtain stub: DP2 `position_left`,
// DP3 `position_right`, DP7 `moving`, no write); DP16 is `cover_limit` {set_up 0, set_down 1, delete_up 2, delete_down 3, delete_both 4} (coverLimit, lib/tuya.ts:1772), not
// `border` {up, down, up_delete, down_delete, remove_top_bottom}; the exposes are z2m's list (te.coverPosition, te.motorDirection, te.coverLimit), no longer derived
// from the datapoint map. DP1 coverAction (+ CONTINUE 3, decode only), DP2 coverPositionInverted (100 - raw both ways, state from the published position).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_vdiuwbkq_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum__TZE200_vdiuwbkq_motor_direction_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f;

static constexpr const auto& kEnum__TZE200_vdiuwbkq_cover_limit_dp16 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_00a05c02c543;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_vdiuwbkq[] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_vdiuwbkq_state_dp1, sizeof(kEnum__TZE200_vdiuwbkq_state_dp1)/sizeof(kEnum__TZE200_vdiuwbkq_state_dp1[0]) },
    ::zhc::tuya::dp::cover_position_inv(2, "position"),
    { 5, "motor_direction", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_vdiuwbkq_motor_direction_dp5, sizeof(kEnum__TZE200_vdiuwbkq_motor_direction_dp5)/sizeof(kEnum__TZE200_vdiuwbkq_motor_direction_dp5[0]) },
    { 16, "cover_limit", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_vdiuwbkq_cover_limit_dp16, sizeof(kEnum__TZE200_vdiuwbkq_cover_limit_dp16)/sizeof(kEnum__TZE200_vdiuwbkq_cover_limit_dp16[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_vdiuwbkq{ kEntries__TZE200_vdiuwbkq, 4 };
constexpr FzConverter kFzDp__TZE200_vdiuwbkq{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE200_vdiuwbkq,
};
const FzConverter* const kFz__TZE200_vdiuwbkq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_vdiuwbkq,
};
constexpr TzConverter kTzDp__TZE200_vdiuwbkq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_vdiuwbkq,
};
const TzConverter* const kTz__TZE200_vdiuwbkq[] = { &kTzDp__TZE200_vdiuwbkq };
constexpr const char* kM__TZE200_vdiuwbkq[] = { "TS0601" };
constexpr const char* kN__TZE200_vdiuwbkq[] = { "_TZE200_gubdgai2", "_TZE200_vdiuwbkq" };   // z2m's order (tuya.ts:26584)
// z2m: te.coverPosition() (state OPEN / CLOSE / STOP + position 0..100), te.motorDirection() (config), te.coverLimit() (config).
constexpr const char* kCoverStates__TZE200_vdiuwbkq[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kMotorDirections__TZE200_vdiuwbkq[] = { "normal", "reversed" };
constexpr const char* kCoverLimits__TZE200_vdiuwbkq[] = { "set_up", "set_down", "delete_up", "delete_down", "delete_both" };
constexpr Expose kExposes__TZE200_vdiuwbkq[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates__TZE200_vdiuwbkq,
     sizeof(kCoverStates__TZE200_vdiuwbkq)/sizeof(kCoverStates__TZE200_vdiuwbkq[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, "Motor rotation direction", kMotorDirections__TZE200_vdiuwbkq,
     sizeof(kMotorDirections__TZE200_vdiuwbkq)/sizeof(kMotorDirections__TZE200_vdiuwbkq[0]), ExposeCategory::Config},
    {"cover_limit", ExposeType::Enum, Access::StateSet, nullptr, "Set current position as the limit position", kCoverLimits__TZE200_vdiuwbkq,
     sizeof(kCoverLimits__TZE200_vdiuwbkq)/sizeof(kCoverLimits__TZE200_vdiuwbkq[0]), ExposeCategory::Config},
};
}  // namespace
extern const PreparedDefinition kDef_TZE200_vdiuwbkq{
    .zigbee_models=kM__TZE200_vdiuwbkq,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_vdiuwbkq,.manufacturer_names_count=sizeof(kN__TZE200_vdiuwbkq)/sizeof(kN__TZE200_vdiuwbkq[0]),
    .model="M515EGBZTN",.vendor="Quoya",
    .meta=nullptr,.exposes=kExposes__TZE200_vdiuwbkq,.exposes_count=sizeof(kExposes__TZE200_vdiuwbkq)/sizeof(kExposes__TZE200_vdiuwbkq[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_vdiuwbkq,
    .from_zigbee_count=sizeof(kFz__TZE200_vdiuwbkq)/sizeof(kFz__TZE200_vdiuwbkq[0]),
    .to_zigbee=kTz__TZE200_vdiuwbkq,
    .to_zigbee_count=sizeof(kTz__TZE200_vdiuwbkq)/sizeof(kTz__TZE200_vdiuwbkq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
