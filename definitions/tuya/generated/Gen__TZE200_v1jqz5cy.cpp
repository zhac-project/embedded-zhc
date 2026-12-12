// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_v1jqz5cy).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
#include "definitions/tuya/water_quality.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m tuya.ts:22138 BLE-YL01: the shared 16 rows + DP10 `ph` (water_quality.hpp, Task 54).
static constexpr const auto& kEntries__TZE200_v1jqz5cy = ::zhc::tuya::kBleYl01Rows;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_v1jqz5cy{ kEntries__TZE200_v1jqz5cy, sizeof(kEntries__TZE200_v1jqz5cy)/sizeof(kEntries__TZE200_v1jqz5cy[0]) };
constexpr FzConverter kFzDp__TZE200_v1jqz5cy{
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
    .user_config       = &kMap__TZE200_v1jqz5cy,
};
const FzConverter* const kFz__TZE200_v1jqz5cy[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_v1jqz5cy,
};
constexpr TzConverter kTzDp__TZE200_v1jqz5cy{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_v1jqz5cy,
};
const TzConverter* const kTz__TZE200_v1jqz5cy[] = { &kTzDp__TZE200_v1jqz5cy };
constexpr const char* kM__TZE200_v1jqz5cy[] = { "TS0601" };
constexpr const char* kN__TZE200_v1jqz5cy[] = { "_TZE200_v1jqz5cy" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_v1jqz5cy = ::zhc::shared_tables::kTbl_Expose_59a2859d4a91;
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE200_v1jqz5cy = ::zhc::tuya::z2m_white_labels::kBLE_YL01;
extern const PreparedDefinition kDefGen__TZE200_v1jqz5cy{
    .zigbee_models=kM__TZE200_v1jqz5cy,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_v1jqz5cy,.manufacturer_names_count=1,
    .model="BLE-YL01",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_v1jqz5cy,.exposes_count=sizeof(kAutoExposes__TZE200_v1jqz5cy)/sizeof(kAutoExposes__TZE200_v1jqz5cy[0]),
    .white_labels=kWL_kDefGen__TZE200_v1jqz5cy, .white_labels_count=sizeof(kWL_kDefGen__TZE200_v1jqz5cy)/sizeof(kWL_kDefGen__TZE200_v1jqz5cy[0]),
    .from_zigbee=kFz__TZE200_v1jqz5cy,
    .from_zigbee_count=sizeof(kFz__TZE200_v1jqz5cy)/sizeof(kFz__TZE200_v1jqz5cy[0]),
    .to_zigbee=kTz__TZE200_v1jqz5cy,
    .to_zigbee_count=sizeof(kTz__TZE200_v1jqz5cy)/sizeof(kTz__TZE200_v1jqz5cy[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .config_steps=::zhc::tuya::kConfigStepsTuyaPoll600,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaPollCount,
    .config_callbacks=::zhc::tuya::kConfigCallbacksTuyaDataQuery,
    .config_callbacks_count=::zhc::tuya::kConfigCallbacksTuyaDataQueryCount };
}  // namespace zhc::devices::tuya
