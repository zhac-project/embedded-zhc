// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_qasjif9e).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/zy_m100.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m tuya.ts:17393-17406 ZY-M100-S_2 DP1 presence (trueFalse1): the shared 8 rows + DP1 (zy_m100.hpp, Task 55).
static constexpr const auto& kEntries__TZE200_qasjif9e = ::zhc::tuya::kZyM100S2Rows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_qasjif9e{ kEntries__TZE200_qasjif9e, sizeof(kEntries__TZE200_qasjif9e)/sizeof(kEntries__TZE200_qasjif9e[0]) };
constexpr FzConverter kFzDp__TZE200_qasjif9e{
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
    .user_config       = &kMap__TZE200_qasjif9e,
};
const FzConverter* const kFz__TZE200_qasjif9e[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_qasjif9e,
};
constexpr TzConverter kTzDp__TZE200_qasjif9e{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_qasjif9e,
};
const TzConverter* const kTz__TZE200_qasjif9e[] = { &kTzDp__TZE200_qasjif9e };
constexpr const char* kM__TZE200_qasjif9e[] = { "TS0601" };
constexpr const char* kN__TZE200_qasjif9e[] = { "_TZE200_qasjif9e" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_qasjif9e = ::zhc::shared_tables::kTbl_Expose_2d9216cb2a6c;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWhiteLabels_Gen_TZE200_qasjif9e = ::zhc::shared_tables::kTbl_WhiteLabel_86ad0628dfca;
extern const PreparedDefinition kDefGen__TZE200_qasjif9e{
    .zigbee_models=kM__TZE200_qasjif9e,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_qasjif9e,.manufacturer_names_count=1,
    .model="ZY-M100-S_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_qasjif9e,.exposes_count=sizeof(kAutoExposes__TZE200_qasjif9e)/sizeof(kAutoExposes__TZE200_qasjif9e[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_qasjif9e, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_qasjif9e)/sizeof(kWhiteLabels_Gen_TZE200_qasjif9e[0]),
    .from_zigbee=kFz__TZE200_qasjif9e,
    .from_zigbee_count=sizeof(kFz__TZE200_qasjif9e)/sizeof(kFz__TZE200_qasjif9e[0]),
    .to_zigbee=kTz__TZE200_qasjif9e,
    .to_zigbee_count=sizeof(kTz__TZE200_qasjif9e)/sizeof(kTz__TZE200_qasjif9e[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
