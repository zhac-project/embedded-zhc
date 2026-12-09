// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/moes.ts (fingerprint TS0601 / _TZE284_5slehgeo).
// Phase 2 (2026-04-27): wired Tuya DP map from legacy.fz.moes_cover
// (legacy.ts:3091-3132). DP ids:
//   1  state (enum 0=OPEN, 1=STOP, 2=CLOSE)
//   2  coverPosition (numeric 0-100; invert per coverPositionInvert list)
//   3  moesCoverCalibration enum (0=ON, 1=OFF)
//   7  moesCoverBacklight bool (ON/OFF)
//   8  moesCoverMotorReversal enum (0=OFF, 1=ON)
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::moes {
namespace {

static constexpr const auto& kEnum_EURC_state = ::zhc::shared_tables::kTbl_TuyaEnumEntry_63eeb7786e6b;
static constexpr const auto& kEnum_EURC_calibration = ::zhc::shared_tables::kTbl_TuyaEnumEntry_c5501a781525;
static constexpr const auto& kEnum_EURC_motor_reversal = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;

static constexpr const auto& kEntries_EURC = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_42f6a0f37826;
constexpr ::zhc::tuya::TuyaDatapointMap kMap_EURC{
    kEntries_EURC,
    sizeof(kEntries_EURC)/sizeof(kEntries_EURC[0])
};

constexpr FzConverter kFzDp_EURC{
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
    .user_config       = &kMap_EURC,
};
constexpr TzConverter kTzDp_EURC{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_EURC,
};

const FzConverter* const kFz_EURC[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_EURC,
};
const TzConverter* const kTz_EURC[] = { &kTzDp_EURC };

constexpr const char* kM_EURC[] = { "TS0601" };
constexpr const char* kN_EURC[] = { "_TZE284_5slehgeo" };

static constexpr const auto& kExp_EURC = ::zhc::shared_tables::kTbl_Expose_4f06abc75718;
static constexpr const auto& kBindings_EURC = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
}  // namespace
extern const PreparedDefinition kDefMoes__TZE284_5slehgeo{
    .zigbee_models=kM_EURC,.zigbee_models_count=sizeof(kM_EURC)/sizeof(kM_EURC[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_EURC, .manufacturer_names_count=1,
    .model="TS0601__TZE284_5slehgeo", .vendor="Moes",
    .meta=nullptr, .exposes=kExp_EURC, .exposes_count=sizeof(kExp_EURC)/sizeof(kExp_EURC[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_EURC, .from_zigbee_count=sizeof(kFz_EURC)/sizeof(kFz_EURC[0]),
    .to_zigbee=kTz_EURC, .to_zigbee_count=sizeof(kTz_EURC)/sizeof(kTz_EURC[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBindings_EURC, .bindings_count=sizeof(kBindings_EURC)/sizeof(kBindings_EURC[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::moes
