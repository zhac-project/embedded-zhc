// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_rccxox8p).
// z2m-source: tuya.ts #PA-44Z — also serves z2m's _TZE200_m9skfctm and _TZE284_qvzsq3s2 (the other two names of
// PA-44Z; _TZE284_rccxox8p stays on Gen__TZE284_rccxox8p). They were a wrong plug-style definition before.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries__TZE200_rccxox8p = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_fcf111c87029;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_rccxox8p{ kEntries__TZE200_rccxox8p, 6 };
constexpr FzConverter kFzDp__TZE200_rccxox8p{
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
    .user_config       = &kMap__TZE200_rccxox8p,
};
const FzConverter* const kFz__TZE200_rccxox8p[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_rccxox8p,
};
constexpr TzConverter kTzDp__TZE200_rccxox8p{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_rccxox8p,
};
const TzConverter* const kTz__TZE200_rccxox8p[] = { &kTzDp__TZE200_rccxox8p };
constexpr const char* kM__TZE200_rccxox8p[] = { "TS0601" };
constexpr const char* kN__TZE200_rccxox8p[] = { "_TZE200_rccxox8p", "_TZE200_m9skfctm", "_TZE284_qvzsq3s2" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
static constexpr const auto& kAutoExposes__TZE200_rccxox8p = ::zhc::shared_tables::kTbl_Expose_2316badd443d;
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_rccxox8p{
    .zigbee_models=kM__TZE200_rccxox8p,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_rccxox8p,.manufacturer_names_count=sizeof(kN__TZE200_rccxox8p)/sizeof(kN__TZE200_rccxox8p[0]),
    .model="TS0601__TZE200_rccxox8p",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_rccxox8p,.exposes_count=sizeof(kAutoExposes__TZE200_rccxox8p)/sizeof(kAutoExposes__TZE200_rccxox8p[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_rccxox8p,
    .from_zigbee_count=sizeof(kFz__TZE200_rccxox8p)/sizeof(kFz__TZE200_rccxox8p[0]),
    .to_zigbee=kTz__TZE200_rccxox8p,
    .to_zigbee_count=sizeof(kTz__TZE200_rccxox8p)/sizeof(kTz__TZE200_rccxox8p[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
