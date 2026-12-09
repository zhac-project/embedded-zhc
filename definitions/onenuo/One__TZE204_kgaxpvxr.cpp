// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Onenuo 288WZ smoke detector (TS0601 / _TZE204_kgaxpvxr).
// z2m-source: onenuo.ts #288WZ — completed the Tuya-DP map: DP1 fans to
// smoke (bool, alarm state) + smoke_state (enum), DP101 self_test_result
// (bool→failure/success). Was generator-incomplete (only DP15/16/102) and
// carried phantom state/action binary exposes.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::onenuo {
namespace {

static constexpr const auto& kEnum__TZE204_kgaxpvxr_sensitivity_dp102 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

// DP1 state enum (z2m lookup): 0=alarm 1=normal 2=detecting 3=unknown.
static constexpr const auto& kEnum__TZE204_kgaxpvxr_smoke_state_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_102cad77870e;
// `smoke` bool is true only in the alarm state (z2m: state === "alarm").
static constexpr const auto& kEnum__TZE204_kgaxpvxr_smoke_dp1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_2ec0af4aac2d;
// DP101 self_test_result (z2m lookup {failure:false, success:true}) over a
// boolean DP → string via kTuyaDpFlagBoolEnum (0=failure, 1=success).
static constexpr const auto& kEnum__TZE204_kgaxpvxr_self_test_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_4df1022705c4;

static constexpr const auto& kEntries__TZE204_kgaxpvxr = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_abc643a38c71;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_kgaxpvxr{ kEntries__TZE204_kgaxpvxr, sizeof(kEntries__TZE204_kgaxpvxr)/sizeof(kEntries__TZE204_kgaxpvxr[0]) };
constexpr FzConverter kFzDp__TZE204_kgaxpvxr{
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
    .user_config       = &kMap__TZE204_kgaxpvxr,
};
const FzConverter* const kFz__TZE204_kgaxpvxr[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_kgaxpvxr,
};
constexpr TzConverter kTzDp__TZE204_kgaxpvxr{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_kgaxpvxr,
};
const TzConverter* const kTz__TZE204_kgaxpvxr[] = { &kTzDp__TZE204_kgaxpvxr };
constexpr const char* kM__TZE204_kgaxpvxr[] = { "TS0601" };
constexpr const char* kN__TZE204_kgaxpvxr[] = { "_TZE204_kgaxpvxr" };
}  // namespace

// Expose enum value lists (mirror z2m onenuo.ts #288WZ exposes).
constexpr const char* kSmokeStateValues__TZE204_kgaxpvxr[] = { "alarm", "normal", "detecting", "unknown" };
constexpr const char* kSelfTestValues__TZE204_kgaxpvxr[]   = { "checking", "success", "failure", "others" };
constexpr const char* kSensitivityValues__TZE204_kgaxpvxr[] = { "low", "medium", "high" };

constexpr Expose kAutoExposes[] = {
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"silence", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"self_test_result", ExposeType::Enum, Access::State, nullptr, nullptr, kSelfTestValues__TZE204_kgaxpvxr, sizeof(kSelfTestValues__TZE204_kgaxpvxr)/sizeof(kSelfTestValues__TZE204_kgaxpvxr[0])},
    {"smoke_state", ExposeType::Enum, Access::State, nullptr, nullptr, kSmokeStateValues__TZE204_kgaxpvxr, sizeof(kSmokeStateValues__TZE204_kgaxpvxr)/sizeof(kSmokeStateValues__TZE204_kgaxpvxr[0])},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSensitivityValues__TZE204_kgaxpvxr, sizeof(kSensitivityValues__TZE204_kgaxpvxr)/sizeof(kSensitivityValues__TZE204_kgaxpvxr[0])},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_e5042bbc549b;
// --- end auto-generated block ---

extern const PreparedDefinition kDefOne__TZE204_kgaxpvxr{
    .zigbee_models=kM__TZE204_kgaxpvxr,.zigbee_models_count=sizeof(kM__TZE204_kgaxpvxr)/sizeof(kM__TZE204_kgaxpvxr[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_kgaxpvxr,.manufacturer_names_count=1,
    .model="TS0601__TZE204_kgaxpvxr",.vendor="Onenuo",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_kgaxpvxr,
    .from_zigbee_count=sizeof(kFz__TZE204_kgaxpvxr)/sizeof(kFz__TZE204_kgaxpvxr[0]),
    .to_zigbee=kTz__TZE204_kgaxpvxr,
    .to_zigbee_count=sizeof(kTz__TZE204_kgaxpvxr)/sizeof(kTz__TZE204_kgaxpvxr[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::onenuo
