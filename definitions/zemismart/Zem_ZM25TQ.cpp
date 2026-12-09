// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart ZM25TQ tubular motor (TS0601 / _TZE200_fzo2pocs, _TZE284_fzo2pocs).
//
// Graduated from the generated generic-cover stub. ZM25TQ is a pure Tuya
// datapoint device (z2m `tuya.modernExtend.tuyaBase({dp:true})`) — it speaks
// ONLY manuSpecificTuya (0xEF00), never the standard closuresWindowCovering
// (0x0102) cluster the stub bound. The stub wired generic::kFzCoverPosition /
// kTzCoverPosition + bound 0x0102, so `position` could never decode and the
// device surfaced nothing on the real wire.
//
// DP map: z2m v26.125.0 folds ZM25TQ into TS0601_cover_8 as a white-label,
// so it follows that table: DP1 coverAction, DP2 / DP3 coverPositionInverted
// (100 - raw; the legacy tuya_cover read raw, so the direction flips), DP5
// reverse_direction, DP12 motor_fault, DP103-105 stroke limits (lookup
// {SET: true, RESET: false} on BOOL datapoints), DP106 motor_working_mode.
//
// z2m-source: tuya.ts #TS0601_cover_8 (whiteLabel Zemismart ZM25TQ).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::zemismart {
namespace {

static constexpr const auto& kEnum_ZM25TQ_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;

static constexpr const auto& kEnum_ZM25TQ_stroke_limit = ::zhc::shared_tables::kTbl_TuyaEnumEntry_6816a304babb;
static constexpr const auto& kEnum_ZM25TQ_reverse_direction = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25841f353778;
static constexpr const auto& kEnum_ZM25TQ_motor_working_mode = ::zhc::shared_tables::kTbl_TuyaEnumEntry_be61c56ce14c;
// z2m v26.133.0 (#13679): DP7 work_state, DP101 remote_pairing lookup({PAIR: true}).
static constexpr const auto& kEnum_ZM25TQ_work_state = ::zhc::shared_tables::kTbl_TuyaEnumEntry_03234456a683;
constexpr ::zhc::tuya::TuyaEnumEntry kEnum_ZM25TQ_remote_pairing[] = { {1, "PAIR"} };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_ZM25TQ[] = {
    { 1, "state", ::zhc::TuyaDpType::Enum, 1, kEnum_ZM25TQ_state_dp1, sizeof(kEnum_ZM25TQ_state_dp1)/sizeof(kEnum_ZM25TQ_state_dp1[0]) },
    { 2, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 3, "position", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertPosition },
    { 5, "reverse_direction", ::zhc::TuyaDpType::Enum, 1, kEnum_ZM25TQ_reverse_direction, 2 },
    { 7, "work_state", ::zhc::TuyaDpType::Enum, 1, kEnum_ZM25TQ_work_state, 2 },
    { 12, "motor_fault", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 101, "remote_pairing", ::zhc::TuyaDpType::Bool, 1, kEnum_ZM25TQ_remote_pairing, 1, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 103, "upper_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum_ZM25TQ_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 104, "middle_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum_ZM25TQ_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 105, "lower_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kEnum_ZM25TQ_stroke_limit, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 106, "motor_working_mode", ::zhc::TuyaDpType::Enum, 1, kEnum_ZM25TQ_motor_working_mode, 2 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZM25TQ{ kEntries_ZM25TQ, sizeof(kEntries_ZM25TQ)/sizeof(kEntries_ZM25TQ[0]) };

constexpr FzConverter kFzDp_ZM25TQ{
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
    .user_config       = &kMap_ZM25TQ,
};
const FzConverter* const kFz_ZM25TQ[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_ZM25TQ,
};
constexpr TzConverter kTzDp_ZM25TQ{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZM25TQ,
};
const TzConverter* const kTz_ZM25TQ[] = { &kTzDp_ZM25TQ };
constexpr const char* kModels_ZM25TQ[] = { "TS0601" };
constexpr const char* kManus_ZM25TQ[] = { "_TZE200_fzo2pocs", "_TZE284_fzo2pocs" };

constexpr const char* kOptsState[]     = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kOptsReverse[]   = { "forward", "back" };
constexpr const char* kOptsStroke[]    = { "SET", "RESET" };
constexpr const char* kOptsWorkMode[]  = { "continuous", "intermittently" };
constexpr const char* kOptsWorkState[] = { "opening", "closing" };
constexpr const char* kOptsPairing[]   = { "PAIR" };
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOptsState, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reverse_direction", ExposeType::Enum, Access::StateSet, nullptr, "Reverse the motor direction", kOptsReverse, 2},
    {"motor_fault", ExposeType::Binary, Access::State, nullptr, "Motor Fault", nullptr, 0},
    {"upper_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOptsStroke, 2, ExposeCategory::Config},
    {"middle_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOptsStroke, 2, ExposeCategory::Config},
    {"lower_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kOptsStroke, 2, ExposeCategory::Config},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, "Motor operating mode", kOptsWorkMode, 2, ExposeCategory::Config},
    {"work_state", ExposeType::Enum, Access::State, nullptr, "Direction of the last movement", kOptsWorkState, 2},
    {"remote_pairing", ExposeType::Enum, Access::Set, nullptr, "Put the motor in remote pairing mode, then press up on the remote", kOptsPairing, 1, ExposeCategory::Config},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
}  // namespace

extern const PreparedDefinition kDef_ZM25TQ{
    .zigbee_models=kModels_ZM25TQ, .zigbee_models_count=sizeof(kModels_ZM25TQ)/sizeof(kModels_ZM25TQ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZM25TQ, .manufacturer_names_count=sizeof(kManus_ZM25TQ)/sizeof(kManus_ZM25TQ[0]),
    .model="ZM25TQ", .vendor="Zemismart",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZM25TQ, .from_zigbee_count=sizeof(kFz_ZM25TQ)/sizeof(kFz_ZM25TQ[0]),
    .to_zigbee=kTz_ZM25TQ, .to_zigbee_count=sizeof(kTz_ZM25TQ)/sizeof(kTz_ZM25TQ[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .power_source_override=0x01,   // m.forcePowerSource Mains (single phase)
};

}  // namespace zhc::devices::zemismart
