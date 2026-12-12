// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_clm4gdw4).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_clm4gdw4_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_8400e3d3e17f;

static constexpr const auto& kEntries__TZE284_clm4gdw4 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_TS0601_cover_10;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_clm4gdw4{ kEntries__TZE284_clm4gdw4, sizeof(kEntries__TZE284_clm4gdw4)/sizeof(kEntries__TZE284_clm4gdw4[0]) };
constexpr FzConverter kFzDp__TZE284_clm4gdw4{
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
    .user_config       = &kMap__TZE284_clm4gdw4,
};
const FzConverter* const kFz__TZE284_clm4gdw4[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_clm4gdw4,
};
constexpr TzConverter kTzDp__TZE284_clm4gdw4{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_clm4gdw4,
};
const TzConverter* const kTz__TZE284_clm4gdw4[] = { &kTzDp__TZE284_clm4gdw4 };
constexpr const char* kM__TZE284_clm4gdw4[] = { "TS0601" };
constexpr const char* kN__TZE284_clm4gdw4[] = { "_TZE284_clm4gdw4" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_clm4gdw4_0[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kAutoOpts__TZE284_clm4gdw4_2[] = {"normal", "reversed"};
constexpr Expose kAutoExposes__TZE284_clm4gdw4[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_clm4gdw4_0, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_clm4gdw4_2, 2, ExposeCategory::Config},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE284_clm4gdw4 = ::zhc::tuya::z2m_white_labels::kTS0601_cover_10;
extern const PreparedDefinition kDefGen__TZE284_clm4gdw4{
    .zigbee_models=kM__TZE284_clm4gdw4,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_clm4gdw4,.manufacturer_names_count=1,
    .model="TS0601_cover_10",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_clm4gdw4,.exposes_count=sizeof(kAutoExposes__TZE284_clm4gdw4)/sizeof(kAutoExposes__TZE284_clm4gdw4[0]),
    .white_labels=kWL_kDefGen__TZE284_clm4gdw4, .white_labels_count=sizeof(kWL_kDefGen__TZE284_clm4gdw4)/sizeof(kWL_kDefGen__TZE284_clm4gdw4[0]),
    .from_zigbee=kFz__TZE284_clm4gdw4,
    .from_zigbee_count=sizeof(kFz__TZE284_clm4gdw4)/sizeof(kFz__TZE284_clm4gdw4[0]),
    .to_zigbee=kTz__TZE284_clm4gdw4,
    .to_zigbee_count=sizeof(kTz__TZE284_clm4gdw4)/sizeof(kTz__TZE284_clm4gdw4[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
