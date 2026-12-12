// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0001 / _TZ3210_7vgttna6).
// z2m-source: tuya.ts #TS0001_fingerbot (C5D: fz.on_off + tz.on_off, genOnOff bind).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/fingerbot.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZ3210_7vgttna6_mode_dp101 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_03f15c9ac6ec;

static constexpr const auto& kEnum__TZ3210_7vgttna6_reverse_dp104_on = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;   // EnumBool: the true raw value (W6-T7c2)

static constexpr const auto& kEntries__TZ3210_7vgttna6 = ::zhc::tuya::kFingerbotDp;   // + DP107 touch (Task 57)
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ3210_7vgttna6{ kEntries__TZ3210_7vgttna6, sizeof(kEntries__TZ3210_7vgttna6)/sizeof(kEntries__TZ3210_7vgttna6[0]) };
constexpr FzConverter kFzDp__TZ3210_7vgttna6{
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
    .user_config       = &kMap__TZ3210_7vgttna6,
};
const FzConverter* const kFz__TZ3210_7vgttna6[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZ3210_7vgttna6,
    &::zhc::generic::kFzOnOff,
};
constexpr TzConverter kTzDp__TZ3210_7vgttna6{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x04,   // z2m meta tuyaSendCommand "sendData" (W6-T7c2 fix round 1, T7c fix-1 review N-1)
    .fn          = &::zhc::tuya::tz_tuya_send_data,
    .user_config = &kMap__TZ3210_7vgttna6,
};
const TzConverter* const kTz__TZ3210_7vgttna6[] = { &::zhc::generic::kTzOnOff, &kTzDp__TZ3210_7vgttna6 };
constexpr const char* kM__TZ3210_7vgttna6[] = { "TS0001" };
constexpr const char* kN__TZ3210_7vgttna6[] = { "_TZ3210_7vgttna6" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZ3210_7vgttna6_2[] = {"click", "switch", "program"};
constexpr Expose kAutoExposes__TZ3210_7vgttna6[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZ3210_7vgttna6_2, 3},
    {"lower", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 50, 100, 1},
    {"upper", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 50, 1},
    {"delay", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 10, 1},
    {"reverse", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"touch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

// z2m configure: reporting.bind(device.getEndpoint(1), ["genOnOff"]).
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;

static constexpr const auto& kWhiteLabels_Gen_TZ3210_7vgttna6 = ::zhc::shared_tables::kTbl_WhiteLabel_cf2b8078b6d8;
extern const PreparedDefinition kDefGen__TZ3210_7vgttna6{
    .zigbee_models=kM__TZ3210_7vgttna6,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ3210_7vgttna6,.manufacturer_names_count=1,
    .model="TS0001_fingerbot",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZ3210_7vgttna6,.exposes_count=sizeof(kAutoExposes__TZ3210_7vgttna6)/sizeof(kAutoExposes__TZ3210_7vgttna6[0]),
    .white_labels=kWhiteLabels_Gen_TZ3210_7vgttna6, .white_labels_count=sizeof(kWhiteLabels_Gen_TZ3210_7vgttna6)/sizeof(kWhiteLabels_Gen_TZ3210_7vgttna6[0]),
    .from_zigbee=kFz__TZ3210_7vgttna6,
    .from_zigbee_count=sizeof(kFz__TZ3210_7vgttna6)/sizeof(kFz__TZ3210_7vgttna6[0]),
    .to_zigbee=kTz__TZ3210_7vgttna6,
    .to_zigbee_count=sizeof(kTz__TZ3210_7vgttna6)/sizeof(kTz__TZ3210_7vgttna6[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
};
}  // namespace zhc::devices::tuya
