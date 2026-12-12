// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601 curtain motors whose position is INVERTED in z2m
// (manufacturerName in coverPositionInvert): _TZE200_nogaemzt, _TZE200_xuzcvlku,
// _TZE200_r0jdjrvi.
//   DP1 state {open,stop,close} — open/stop/close control,
//   DP2 position 0-100 — inverted via dp::position_inv (decode 100-raw,
//        encode 100-value), so read + set both align with z2m.
// READ + WRITE via factory::TuyaRw. On-device control UNVERIFIED (no hardware).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kCovStInv = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"state",kCovStInv,3),  // DP1 open/stop/close
    ::zhc::tuya::dp::position_inv(2,"position")};         // DP2 0-100 inverted
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,2}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
// z2m TS0601_cover_1 writes position / state with legacy.tz.tuya_cover_control; these three are in its
// coverPositionInvert list, so position goes out as 100 - value after the 0..100 check (W6-H3 fix 6, F5-1).
constexpr ::zhc::tuya::LegacyTuyaCoverCfg kInvCfg{true, 0, 1, 2};
constexpr TzConverter kTzInvPosition{ .key = "position", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &::zhc::tuya::tz_legacy_tuya_cover, .user_config = &kInvCfg };
// legacy.fz.tuya_cover with isCoverInverted: position 100 - (value & 0xFF) (W6-H5).
constexpr FzConverter kFzInvCover = ::zhc::tuya::legacy_tuya_cover_fz(&kInvCfg);
const FzConverter* const kFzInv[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzInvCover };
const TzConverter* const kTzInv[] = { &kTzInvPosition, &::zhc::tuya::kTzLegacyTuyaCoverState,
    &::zhc::tuya::kTzLegacyTuyaCoverOptions /* W6-H5 fix 1 */, FX::tz_list[0] };
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_nogaemzt","_TZE200_xuzcvlku","_TZE200_r0jdjrvi"};
}
static constexpr const auto& kWL_kDefTS0601_cover_inv = ::zhc::tuya::z2m_white_labels::kTS0601_cover_1;
extern const PreparedDefinition kDefTS0601_cover_inv{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=3,.model="TS0601_cover_1",
    .vendor="Tuya",.meta=nullptr,.exposes=::zhc::tuya::kLegacyTuyaCoverOptionsExposes,.exposes_count=3,
    .white_labels=kWL_kDefTS0601_cover_inv, .white_labels_count=sizeof(kWL_kDefTS0601_cover_inv)/sizeof(kWL_kDefTS0601_cover_inv[0]),
    .from_zigbee=kFzInv,.from_zigbee_count=sizeof(kFzInv)/sizeof(kFzInv[0]),
    .to_zigbee=kTzInv,.to_zigbee_count=sizeof(kTzInv)/sizeof(kTzInv[0]),
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
