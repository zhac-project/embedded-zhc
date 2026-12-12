// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_noixx2uz); since Task 45 of the Tuya parity round (2026-12) edited by hand.
// z2m-source: tuya.ts #AR331
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/preset_setpoint.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_noixx2uz_preset_dp2[] = {
    { 0, "auto" },
    { 1, "manual" },
    { 2, "leave" },
};

static constexpr const auto& kEnum__TZE284_noixx2uz_running_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7b4cd53a1427;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_noixx2uz[] = {
    { 2, "preset", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_noixx2uz_preset_dp2, sizeof(kEnum__TZE284_noixx2uz_preset_dp2)/sizeof(kEnum__TZE284_noixx2uz_preset_dp2[0]) },
    { 3, "running_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_noixx2uz_running_state_dp3, sizeof(kEnum__TZE284_noixx2uz_running_state_dp3)/sizeof(kEnum__TZE284_noixx2uz_running_state_dp3[0]) },
    // DP4: /10; the write clamps (tz_ar331_setpoint below, tuya.ts:6432-6446).
    { 4, "current_heating_setpoint", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    // DP5: `(value > 32767 ? value - 65536 : value) / 10` (tuya.ts:6447-6452).
    { 5, "local_temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned16 },
    { 6, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    // DP7 lookup({LOCK: false, UNLOCK: true}) (tuya.ts:6455): the DP is false while the lock is on, so the Bool is inverted (true = LOCK).
    ::zhc::tuya::dp::binary_inv(7, "child_lock"),
    // trv603ScheduleConverter(day) (tuya.ts:6456-6462): [day] + 4 x [HH][MM][tHi][tLo], the codec of thermostatScheduleDayMultiDPWithDayNumber(day, 4)
    ::zhc::tuya::dp::schedule_day(28, "schedule_monday", 4, 1),
    ::zhc::tuya::dp::schedule_day(29, "schedule_tuesday", 4, 2),
    ::zhc::tuya::dp::schedule_day(30, "schedule_wednesday", 4, 3),
    ::zhc::tuya::dp::schedule_day(31, "schedule_thursday", 4, 4),
    ::zhc::tuya::dp::schedule_day(32, "schedule_friday", 4, 5),
    ::zhc::tuya::dp::schedule_day(33, "schedule_saturday", 4, 6),
    ::zhc::tuya::dp::schedule_day(34, "schedule_sunday", 4, 7),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_noixx2uz{ kEntries__TZE284_noixx2uz, sizeof(kEntries__TZE284_noixx2uz)/sizeof(kEntries__TZE284_noixx2uz[0]) };
constexpr FzConverter kFzDp__TZE284_noixx2uz{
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
    .user_config       = &kMap__TZE284_noixx2uz,
};
const FzConverter* const kFz__TZE284_noixx2uz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_noixx2uz,
};
constexpr TzConverter kTzDp__TZE284_noixx2uz{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_noixx2uz,
};
// z2m DP4 `to` (tuya.ts:6432-6446): min 5, and the "leave" preset caps it at 15; nothing else caps it from above.
constexpr ::zhc::tuya::TuyaPresetCap kSetpointCaps__TZE284_noixx2uz[] = {
    { "leave", 15.0, NAN },
};
constexpr ::zhc::tuya::TuyaPresetSetpointRule kSetpointRule__TZE284_noixx2uz{ 5.0, NAN, kSetpointCaps__TZE284_noixx2uz,
    sizeof(kSetpointCaps__TZE284_noixx2uz)/sizeof(kSetpointCaps__TZE284_noixx2uz[0]) };
bool tz_ar331_setpoint(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                       std::span<std::uint8_t> out, std::size_t& n) {
    return ::zhc::tuya::tz_preset_setpoint(key, in, self, def, ctx, out, n, kSetpointRule__TZE284_noixx2uz);
}
constexpr TzConverter kTzSetpoint__TZE284_noixx2uz{
    .key         = "current_heating_setpoint",
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &tz_ar331_setpoint,
    .user_config = &kMap__TZE284_noixx2uz,
};
const TzConverter* const kTz__TZE284_noixx2uz[] = { &kTzSetpoint__TZE284_noixx2uz, &kTzDp__TZE284_noixx2uz };
constexpr const char* kM__TZE284_noixx2uz[] = { "TS0601" };
constexpr const char* kN__TZE284_noixx2uz[] = { "_TZE284_noixx2uz" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_noixx2uz_2[] = {"auto", "manual", "leave"};
constexpr const char* kAutoOpts__TZE284_noixx2uz_5[] = {"heat"};
constexpr const char* kAutoOpts__TZE284_noixx2uz_6[] = {"idle", "heat"};
constexpr Expose kAutoExposes__TZE284_noixx2uz[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"preset", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_noixx2uz_2, 3},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, 50, 400, 5, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_noixx2uz_5, 1},
    {"running_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_noixx2uz_6, 2},
    {"schedule_monday", ExposeType::String, Access::StateSet, nullptr, "Schedule for monday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_tuesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for tuesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_wednesday", ExposeType::String, Access::StateSet, nullptr, "Schedule for wednesday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_thursday", ExposeType::String, Access::StateSet, nullptr, "Schedule for thursday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_friday", ExposeType::String, Access::StateSet, nullptr, "Schedule for friday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_saturday", ExposeType::String, Access::StateSet, nullptr, "Schedule for saturday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
    {"schedule_sunday", ExposeType::String, Access::StateSet, nullptr, "Schedule for sunday, example: \"HH:MM/C HH:MM/C HH:MM/C HH:MM/C\"", nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_noixx2uz{
    .zigbee_models=kM__TZE284_noixx2uz,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_noixx2uz,.manufacturer_names_count=1,
    .model="AR331",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_noixx2uz,.exposes_count=sizeof(kAutoExposes__TZE284_noixx2uz)/sizeof(kAutoExposes__TZE284_noixx2uz[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_noixx2uz,
    .from_zigbee_count=sizeof(kFz__TZE284_noixx2uz)/sizeof(kFz__TZE284_noixx2uz[0]),
    .to_zigbee=kTz__TZE284_noixx2uz,
    .to_zigbee_count=sizeof(kTz__TZE284_noixx2uz)/sizeof(kTz__TZE284_noixx2uz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
