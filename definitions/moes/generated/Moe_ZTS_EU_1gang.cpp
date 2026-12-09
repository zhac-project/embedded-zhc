// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes ZTS-EU_1gang — auto-generated.
// Wall touch light switch (1 gang)
// z2m-source: moes.ts #ZTS-EU_1gang.
// Phase 2 (2026-04-27): wired Tuya DP map from legacy.fz.tuya_switch +
// legacy.fz.moes_switch (legacy.ts:3592-3614).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {

static constexpr const auto& kEnum_ZTS_EU_1gang_pob = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
static constexpr const auto& kEnum_ZTS_EU_1gang_il = ::zhc::shared_tables::kTbl_TuyaEnumEntry_52462a6b55ae;

static constexpr const auto& kEntries_ZTS_EU_1gang = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_0c797f4282e6;
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZTS_EU_1gang{
    kEntries_ZTS_EU_1gang,
    sizeof(kEntries_ZTS_EU_1gang)/sizeof(kEntries_ZTS_EU_1gang[0])
};

constexpr FzConverter kFzDp_ZTS_EU_1gang{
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
    .user_config       = &kMap_ZTS_EU_1gang,
};
constexpr TzConverter kTzDp_ZTS_EU_1gang{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZTS_EU_1gang,
};

const FzConverter* const kFz_ZTS_EU_1gang[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_ZTS_EU_1gang,
};
const TzConverter* const kTz_ZTS_EU_1gang[] = { &kTzDp_ZTS_EU_1gang };

constexpr const char* kModels_ZTS_EU_1gang[] = { "TS0601" };
constexpr const char* kManus_ZTS_EU_1gang[] = { "_TZE200_amp6tsvy", "_TZE200_tviaymwx" };

constexpr const char* kPowerOnBehaviorZ2m[] = { "off", "on", "previous" };   // z2m power_on_behavior values (W3-T2 fix round 1)
constexpr Expose kExp_ZTS_EU_1gang[] = {
    { "state",         ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kPowerOnBehaviorZ2m, sizeof(kPowerOnBehaviorZ2m) / sizeof(kPowerOnBehaviorZ2m[0]), ExposeCategory::Config},
    { "indicate_light",    ExposeType::Enum, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
};
static constexpr const auto& kBind_ZTS_EU_1gang = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
}  // namespace
extern const PreparedDefinition kDef_ZTS_EU_1gang{
    .zigbee_models=kModels_ZTS_EU_1gang, .zigbee_models_count=sizeof(kModels_ZTS_EU_1gang)/sizeof(kModels_ZTS_EU_1gang[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZTS_EU_1gang, .manufacturer_names_count=sizeof(kManus_ZTS_EU_1gang)/sizeof(kManus_ZTS_EU_1gang[0]),
    .model="ZTS-EU_1gang", .vendor="Moes",
    .meta=nullptr, .exposes=kExp_ZTS_EU_1gang, .exposes_count=sizeof(kExp_ZTS_EU_1gang)/sizeof(kExp_ZTS_EU_1gang[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZTS_EU_1gang, .from_zigbee_count=sizeof(kFz_ZTS_EU_1gang)/sizeof(kFz_ZTS_EU_1gang[0]),
    .to_zigbee=kTz_ZTS_EU_1gang, .to_zigbee_count=sizeof(kTz_ZTS_EU_1gang)/sizeof(kTz_ZTS_EU_1gang[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind_ZTS_EU_1gang, .bindings_count=sizeof(kBind_ZTS_EU_1gang)/sizeof(kBind_ZTS_EU_1gang[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::moes
