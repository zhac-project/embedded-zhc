// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0603 / _TZE608_c75zqghm).
// Edited by hand (2026-12-11 Tuya parity, Task 7): state is a Bool row, DP12 ignored, genBasic bound. z2m-source: tuya.ts #TS0603
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE608_c75zqghm = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_bf3b0118882d;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE608_c75zqghm{ kEntries__TZE608_c75zqghm, sizeof(kEntries__TZE608_c75zqghm)/sizeof(kEntries__TZE608_c75zqghm[0]) };
constexpr FzConverter kFzDp__TZE608_c75zqghm{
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
    .user_config       = &kMap__TZE608_c75zqghm,
};
const FzConverter* const kFz__TZE608_c75zqghm[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE608_c75zqghm,
};
constexpr TzConverter kTzDp__TZE608_c75zqghm{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE608_c75zqghm,
};
const TzConverter* const kTz__TZE608_c75zqghm[] = { &kTzDp__TZE608_c75zqghm };
constexpr const char* kM__TZE608_c75zqghm[] = { "TS0603" };
constexpr const char* kN__TZE608_c75zqghm[] = { "_TZE608_c75zqghm" };
// z2m binds genBasic on endpoint 1 (tuya.ts:16519-16522).
constexpr BindingSpec kBind__TZE608_c75zqghm[] = { {1, 0x0000} };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE608_c75zqghm = ::zhc::shared_tables::kTbl_Expose_5b1faa09effe;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE608_c75zqghm{
    .zigbee_models=kM__TZE608_c75zqghm,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE608_c75zqghm,.manufacturer_names_count=1,
    .model="TS0603__TZE608_c75zqghm",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE608_c75zqghm,.exposes_count=sizeof(kAutoExposes__TZE608_c75zqghm)/sizeof(kAutoExposes__TZE608_c75zqghm[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE608_c75zqghm,
    .from_zigbee_count=sizeof(kFz__TZE608_c75zqghm)/sizeof(kFz__TZE608_c75zqghm[0]),
    .to_zigbee=kTz__TZE608_c75zqghm,
    .to_zigbee_count=sizeof(kTz__TZE608_c75zqghm)/sizeof(kTz__TZE608_c75zqghm[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kBind__TZE608_c75zqghm, .bindings_count=sizeof(kBind__TZE608_c75zqghm)/sizeof(kBind__TZE608_c75zqghm[0]) };
}  // namespace zhc::devices::tuya
