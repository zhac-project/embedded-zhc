// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Somgoms ZSTY-SM-1CTZG-US-W — curtain switch.
// z2m-source: somgoms.ts #ZSTY-SM-1CTZG-US-W (legacy.fz.tuya_cover /
//   legacy.tz.tuya_cover_control + legacy.tz.tuya_cover_options).
//
// PARITY FIX: the auto-port wired generic kFzCoverPosition/kTzCoverPosition +
// bound windowCovering (0x0102). This is a Tuya-MCU curtain motor that speaks
// the 0xEF00 (manuSpecificTuya) DP stream — windowCovering is never used, so
// the port was DEAD (no position ever decoded). z2m tuya_cover decodes DP2
// (coverPosition) and DP3 (coverArrived) -> position 0-100; tuya_cover_control
// writes DP2. Re-wired onto the Tuya-DP read+write infra (DP2 + DP3 position).
// z2m does NOT invert this manufacturer (not in isCoverInverted list), so the
// position is non-inverted. DP1 state is intentionally ignored by z2m ("not
// reliable between covers"); DP105 coverSpeed is a tz-only config option, not a
// core read — deferred.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::somgoms {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::numeric(2,"position",1),    // DP2 coverPosition 0-100
    ::zhc::tuya::dp::numeric(3,"position",1)};   // DP3 coverArrived (position echo)
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,2}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kModels_ZSTY_SM_1CTZG_US_W[] = { "bordckq" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_c81f6b380901;
}  // namespace

// W6-H5: z2m reads this maker with legacy.fz.tuya_cover and writes it with
// legacy.tz.tuya_cover_control.
// Cover exposes (state, position) as z2m's te.coverPosition(); the earlier converters here were not z2m's.
namespace {
constexpr ::zhc::tuya::LegacyTuyaCoverCfg kH5Cfg{false, 0, 1, 2};
constexpr FzConverter kH5Fz = ::zhc::tuya::legacy_tuya_cover_fz(&kH5Cfg);
constexpr TzConverter kH5Pos = ::zhc::tuya::legacy_tuya_cover_tz("position", &kH5Cfg);
constexpr TzConverter kH5State = ::zhc::tuya::legacy_tuya_cover_tz("state", &kH5Cfg);
const FzConverter* const kH5FzList[] = { &::zhc::tuya::kFzTuyaMcuSyncTime, &kH5Fz };
// + legacy.tz.tuya_cover_options (fix 1).
const TzConverter* const kH5TzList[] = { &kH5Pos, &kH5State, &::zhc::tuya::kTzLegacyTuyaCoverOptions };
}  // namespace
extern const PreparedDefinition kDef_ZSTY_SM_1CTZG_US_W{
    .zigbee_models=kModels_ZSTY_SM_1CTZG_US_W, .zigbee_models_count=sizeof(kModels_ZSTY_SM_1CTZG_US_W)/sizeof(kModels_ZSTY_SM_1CTZG_US_W[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZSTY-SM-1CTZG-US-W", .vendor="Somgoms",
    .meta=nullptr, .exposes=::zhc::tuya::kLegacyTuyaCoverOptionsExposes, .exposes_count=sizeof(::zhc::tuya::kLegacyTuyaCoverOptionsExposes)/sizeof(::zhc::tuya::kLegacyTuyaCoverOptionsExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kH5FzList, .from_zigbee_count=sizeof(kH5FzList)/sizeof(kH5FzList[0]),
    .to_zigbee=kH5TzList, .to_zigbee_count=sizeof(kH5TzList)/sizeof(kH5TzList[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::somgoms
