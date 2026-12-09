// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: BOX ERC2201-Z (TS0601 / _TZE200_lhpnrfmy) — wireless controller.
// Hand-spot-checked against z2m devices/box.ts during 2026-04-28 BOX sweep.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::box {
namespace {

static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp6 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp7 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp8 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e;
static constexpr const auto& kEnum__TZE200_lhpnrfmy_action_dp10 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_record_rf_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d0ac9cf863d5;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_clear_rf_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_da5a90ba9b4d;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_rf_status_dp103 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_record_scene_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2e89bebaaf2f;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_clear_scene_dp104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a5b7ece1a10c;

static constexpr const auto& kEnum__TZE200_lhpnrfmy_rf_scene_status_dp105 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7d08f1aaa09d;

static constexpr const auto& kEntries__TZE200_lhpnrfmy = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_3c6abd7581c4;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_lhpnrfmy{ kEntries__TZE200_lhpnrfmy, sizeof(kEntries__TZE200_lhpnrfmy)/sizeof(kEntries__TZE200_lhpnrfmy[0]) };
constexpr FzConverter kFzDp__TZE200_lhpnrfmy{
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
    .user_config       = &kMap__TZE200_lhpnrfmy,
};
const FzConverter* const kFz__TZE200_lhpnrfmy[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_lhpnrfmy,
};
constexpr TzConverter kTzDp__TZE200_lhpnrfmy{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_lhpnrfmy,
};
const TzConverter* const kTz__TZE200_lhpnrfmy[] = { &kTzDp__TZE200_lhpnrfmy };
constexpr const char* kM__TZE200_lhpnrfmy[] = { "TS0601" };
constexpr const char* kN__TZE200_lhpnrfmy[] = { "_TZE200_lhpnrfmy" };
}  // namespace

// --- hand-tuned exposes (BOX sweep 2026-04-28p) ---
constexpr const char* kAutoOpts_Box__TZE200_lhpnrfmy_action[] = {"scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6", "scene_7", "scene_8", "scene_9", "scene_10"};
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0): action ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts_Box__TZE200_lhpnrfmy_action, 10},
    {"record_rf", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"clear_rf", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rf_status", ExposeType::Enum, Access::State, nullptr, nullptr, nullptr, 0},
    {"record_scene", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"clear_scene", ExposeType::Enum, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"rf_scene_status", ExposeType::Enum, Access::State, nullptr, nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end hand-tuned block ---

extern const PreparedDefinition kDefBox__TZE200_lhpnrfmy{
    .zigbee_models=kM__TZE200_lhpnrfmy,.zigbee_models_count=sizeof(kM__TZE200_lhpnrfmy)/sizeof(kM__TZE200_lhpnrfmy[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_lhpnrfmy,.manufacturer_names_count=1,
    .model="ERC2201-Z",.vendor="BOX",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_lhpnrfmy,
    .from_zigbee_count=sizeof(kFz__TZE200_lhpnrfmy)/sizeof(kFz__TZE200_lhpnrfmy[0]),
    .to_zigbee=kTz__TZE200_lhpnrfmy,
    .to_zigbee_count=sizeof(kTz__TZE200_lhpnrfmy)/sizeof(kTz__TZE200_lhpnrfmy[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::box
