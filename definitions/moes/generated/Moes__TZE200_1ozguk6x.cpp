// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/moes.ts (fingerprint TS0601 / _TZE200_1ozguk6x).
// Phase 2 (2026-04-27): wired Tuya DP map from legacy.fz.tuya_switch +
// legacy.fz.moes_switch (legacy.ts:3592-3614). DPs:
//   1..4 state per endpoint l1..l4
//   14 powerOnBehavior Enum (0=off/1=on/2=previous)
//   15 indicateLight Enum (0=off/1=switch/2=position/3=freeze)
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::moes {
namespace {

static constexpr const auto& kEnum_ZTS_EU_power_on_behavior = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
static constexpr const auto& kEnum_ZTS_EU_indicate_light = ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae;

static constexpr const auto& kEntries_ZTS_EU = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_ed34f2a06406;
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZTS_EU{
    kEntries_ZTS_EU,
    sizeof(kEntries_ZTS_EU)/sizeof(kEntries_ZTS_EU[0])
};

constexpr FzConverter kFzDp_ZTS_EU{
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
    .user_config       = &kMap_ZTS_EU,
};
constexpr TzConverter kTzDp_ZTS_EU{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZTS_EU,
};

const FzConverter* const kFz_ZTS_EU[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_ZTS_EU,
};
const TzConverter* const kTz_ZTS_EU[] = { &kTzDp_ZTS_EU };

constexpr const char* kM_ZTS_EU[] = { "TS0601" };
constexpr const char* kN_ZTS_EU[] = { "_TZE200_1ozguk6x" };

constexpr Expose kExp_ZTS_EU[] = {
    { "state_l1",       ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "state_l2",       ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "state_l3",       ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "state_l4",       ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "power_on_behavior", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "indicate_light",    ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
static constexpr const auto& kBindings_ZTS_EU = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
}  // namespace
extern const PreparedDefinition kDefMoes__TZE200_1ozguk6x{
    .zigbee_models=kM_ZTS_EU,.zigbee_models_count=sizeof(kM_ZTS_EU)/sizeof(kM_ZTS_EU[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_ZTS_EU, .manufacturer_names_count=1,
    .model="TS0601__TZE200_1ozguk6x", .vendor="Moes",
    .meta=nullptr, .exposes=kExp_ZTS_EU, .exposes_count=sizeof(kExp_ZTS_EU)/sizeof(kExp_ZTS_EU[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZTS_EU, .from_zigbee_count=sizeof(kFz_ZTS_EU)/sizeof(kFz_ZTS_EU[0]),
    .to_zigbee=kTz_ZTS_EU, .to_zigbee_count=sizeof(kTz_ZTS_EU)/sizeof(kTz_ZTS_EU[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBindings_ZTS_EU, .bindings_count=sizeof(kBindings_ZTS_EU)/sizeof(kBindings_ZTS_EU[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::moes
