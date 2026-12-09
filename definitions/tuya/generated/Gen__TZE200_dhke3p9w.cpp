// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_dhke3p9w).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4157f32caeaa;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp2 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9f0a33e6d1ca;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3964ca5923b8;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_97fc854587bd;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_943808ea4069;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp6 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_21856f487dbd;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp7 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_bbd62e0c8c3d;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp8 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_313e2eaa5ecc;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9927a6d61d5e;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp10 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a9cdf0d97c95;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp11 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d857b49df0ac;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp12 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_84fda8f2a9c9;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp13 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3c3a7f64171c;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d95db5ceea7f;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp15 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_d321b47b73a1;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp16 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6764c4b8db9;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7e42c62c32a8;

static constexpr const auto& kEnum__TZE200_dhke3p9w_action_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_0b72bfb14c59;

static constexpr const auto& kEntries__TZE200_dhke3p9w = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_8671619c7017;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_dhke3p9w{ kEntries__TZE200_dhke3p9w, 18 };
constexpr FzConverter kFzDp__TZE200_dhke3p9w{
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
    .user_config       = &kMap__TZE200_dhke3p9w,
};
const FzConverter* const kFz__TZE200_dhke3p9w[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_dhke3p9w,
};
constexpr TzConverter kTzDp__TZE200_dhke3p9w{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_dhke3p9w,
};
const TzConverter* const kTz__TZE200_dhke3p9w[] = { &kTzDp__TZE200_dhke3p9w };
constexpr const char* kM__TZE200_dhke3p9w[] = { "TS0601" };
constexpr const char* kN__TZE200_dhke3p9w[] = { "_TZE200_dhke3p9w" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_dhke3p9w_0[] = {"scene_1", "scene_2", "scene_3", "scene_4", "scene_5", "scene_6", "scene_7", "scene_8", "scene_9", "scene_10", "scene_11", "scene_12", "scene_13", "scene_14", "scene_15", "scene_16", "scene_17", "scene_18"};
constexpr Expose kAutoExposes__TZE200_dhke3p9w[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_dhke3p9w_0, 18, ExposeCategory::Diagnostic},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_dhke3p9w{
    .zigbee_models=kM__TZE200_dhke3p9w,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_dhke3p9w,.manufacturer_names_count=1,
    .model="TS0601__TZE200_dhke3p9w",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_dhke3p9w,.exposes_count=sizeof(kAutoExposes__TZE200_dhke3p9w)/sizeof(kAutoExposes__TZE200_dhke3p9w[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_dhke3p9w,
    .from_zigbee_count=sizeof(kFz__TZE200_dhke3p9w)/sizeof(kFz__TZE200_dhke3p9w[0]),
    .to_zigbee=kTz__TZE200_dhke3p9w,
    .to_zigbee_count=sizeof(kTz__TZE200_dhke3p9w)/sizeof(kTz__TZE200_dhke3p9w[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
