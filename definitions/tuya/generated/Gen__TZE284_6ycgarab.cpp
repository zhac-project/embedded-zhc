// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_smoke_co
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_6ycgarab).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_6ycgarab_alarm_volume_dp5 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_17efe3069714;

// z2m tuya.ts:14054-14067: the null-key reader for DP1 maps the enum {alarm 0, none 1, detecting 2, unknown 3} to BOTH
// `smoke_state` (the word) and `smoke` (= the word is "alarm"): two rows on DP1; the EnumBool row lists the alarm value only.
static constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_6ycgarab_smoke_state_dp1[] = {
    { 0, "alarm" }, { 1, "none" }, { 2, "detecting" }, { 3, "unknown" },
};
static constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_6ycgarab_smoke_dp1[] = { { 0, "alarm" } };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_6ycgarab[] = {
    { 1, "smoke_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_6ycgarab_smoke_state_dp1, sizeof(kEnum__TZE284_6ycgarab_smoke_state_dp1)/sizeof(kEnum__TZE284_6ycgarab_smoke_state_dp1[0]) },
    { 1, "smoke", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_6ycgarab_smoke_dp1, sizeof(kEnum__TZE284_6ycgarab_smoke_dp1)/sizeof(kEnum__TZE284_6ycgarab_smoke_dp1[0]), ::zhc::tuya::kTuyaDpFlagEnumBool },
    { 5, "alarm_volume", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_6ycgarab_alarm_volume_dp5, sizeof(kEnum__TZE284_6ycgarab_alarm_volume_dp5)/sizeof(kEnum__TZE284_6ycgarab_alarm_volume_dp5[0]) },
    { 15, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 16, "silence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 17, "alarm_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 18, "carbon_monoxide", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_6ycgarab{ kEntries__TZE284_6ycgarab, sizeof(kEntries__TZE284_6ycgarab)/sizeof(kEntries__TZE284_6ycgarab[0]) };
constexpr FzConverter kFzDp__TZE284_6ycgarab{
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
    .user_config       = &kMap__TZE284_6ycgarab,
};
const FzConverter* const kFz__TZE284_6ycgarab[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_6ycgarab,
};
constexpr TzConverter kTzDp__TZE284_6ycgarab{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_6ycgarab,
};
const TzConverter* const kTz__TZE284_6ycgarab[] = { &kTzDp__TZE284_6ycgarab };
constexpr const char* kM__TZE284_6ycgarab[] = { "TS0601" };
constexpr const char* kN__TZE284_6ycgarab[] = { "_TZE284_6ycgarab", "_TZE284_aoah6bv8" };
// z2m tuyaBase({bindBasicOnConfigure: true}): configureBindBasic binds genBasic on endpoint 1 (lib/tuya.ts:1356).
constexpr BindingSpec kBindings__TZE284_6ycgarab[] = { {1, 0x0000} };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_6ycgarab_1[] = {"alarm", "none", "detecting", "unknown"};
constexpr const char* kAutoOpts__TZE284_6ycgarab_2[] = {"mute", "low", "medium", "high"};
constexpr Expose kAutoExposes__TZE284_6ycgarab[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"smoke_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_6ycgarab_1, 4},
    {"alarm_volume", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_6ycgarab_2, 4},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"silence", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"alarm_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"carbon_monoxide", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
static constexpr const auto& kWL_kDefGen__TZE284_6ycgarab = ::zhc::tuya::z2m_white_labels::kTS0601_smoke_co;
extern const PreparedDefinition kDefGen__TZE284_6ycgarab{
    .zigbee_models=kM__TZE284_6ycgarab,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_6ycgarab,.manufacturer_names_count=sizeof(kN__TZE284_6ycgarab)/sizeof(kN__TZE284_6ycgarab[0]),
    .model="TS0601_smoke_co",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_6ycgarab,.exposes_count=sizeof(kAutoExposes__TZE284_6ycgarab)/sizeof(kAutoExposes__TZE284_6ycgarab[0]),
    .white_labels=kWL_kDefGen__TZE284_6ycgarab, .white_labels_count=sizeof(kWL_kDefGen__TZE284_6ycgarab)/sizeof(kWL_kDefGen__TZE284_6ycgarab[0]),
    .from_zigbee=kFz__TZE284_6ycgarab,
    .from_zigbee_count=sizeof(kFz__TZE284_6ycgarab)/sizeof(kFz__TZE284_6ycgarab[0]),
    .to_zigbee=kTz__TZE284_6ycgarab,
    .to_zigbee_count=sizeof(kTz__TZE284_6ycgarab)/sizeof(kTz__TZE284_6ycgarab[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,   // z2m tuyaBase({queryOnDeviceAnnounce: true}): dataQuery on a rejoin
    .bindings=kBindings__TZE284_6ycgarab, .bindings_count=sizeof(kBindings__TZE284_6ycgarab)/sizeof(kBindings__TZE284_6ycgarab[0]),
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
