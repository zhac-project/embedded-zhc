// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0049 / _TZ3290_ixd9mvv4).
// z2m-source: tuya.ts #LYAI-14 (C5D: fz.battery + fz.on_off, m.battery / m.onOff binds + reporting).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZ3290_ixd9mvv4_rain_sensor_status_dp101[] = {
    { 0, "rain" },
    { 1, "no_rain" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZ3290_ixd9mvv4_battery_state_dp103[] = {
    { 0, "no_charge" },
    { 1, "charging" },
    { 2, "charged" },
};

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZ3290_ixd9mvv4[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "error_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "countdown", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "rain_sensor_status", ::zhc::TuyaDpType::Enum, 1, kEnum__TZ3290_ixd9mvv4_rain_sensor_status_dp101, sizeof(kEnum__TZ3290_ixd9mvv4_rain_sensor_status_dp101)/sizeof(kEnum__TZ3290_ixd9mvv4_rain_sensor_status_dp101[0]) },
    { 102, "rain_sensor_switch", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 103, "battery_state", ::zhc::TuyaDpType::Enum, 1, kEnum__TZ3290_ixd9mvv4_battery_state_dp103, sizeof(kEnum__TZ3290_ixd9mvv4_battery_state_dp103)/sizeof(kEnum__TZ3290_ixd9mvv4_battery_state_dp103[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZ3290_ixd9mvv4{ kEntries__TZ3290_ixd9mvv4, 6 };
constexpr FzConverter kFzDp__TZ3290_ixd9mvv4{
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
    .user_config       = &kMap__TZ3290_ixd9mvv4,
};
const FzConverter* const kFz__TZ3290_ixd9mvv4[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZ3290_ixd9mvv4,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzOnOff,
};
constexpr TzConverter kTzDp__TZ3290_ixd9mvv4{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x04,   // z2m meta tuyaSendCommand "sendData" (W6-T7c2, T7c review I-3)
    .fn          = &::zhc::tuya::tz_tuya_send_data,
    .user_config = &kMap__TZ3290_ixd9mvv4,
};
// LYAI-14: m.onOff + tz.on_off — `state` writes genOnOff (W6-T7c; it was decoded with no writer).
const TzConverter* const kTz__TZ3290_ixd9mvv4[] = { &::zhc::generic::kTzOnOff, &kTzDp__TZ3290_ixd9mvv4 };
constexpr const char* kM__TZ3290_ixd9mvv4[] = { "TS0049" };
constexpr const char* kN__TZ3290_ixd9mvv4[] = { "_TZ3290_ixd9mvv4" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZ3290_ixd9mvv4_2[] = {"rain", "no_rain"};
constexpr const char* kAutoOpts__TZ3290_ixd9mvv4_4[] = {"no_charge", "charging", "charged"};
constexpr Expose kAutoExposes__TZ3290_ixd9mvv4[] = {
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"error_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"rain_sensor_status", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZ3290_ixd9mvv4_2, 2},
    {"rain_sensor_switch", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZ3290_ixd9mvv4_4, 3, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
// z2m m.battery() + m.onOff(): batteryPercentageRemaining {1_HOUR, MAX, 10}, onOff {MIN, MAX, 1}.
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_fa2cea9fa098;

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x21, 0x00};
constexpr std::uint8_t kZ2mRead1[] = {0x00, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kZ2mRead1, sizeof(kZ2mRead1), 0},
};

extern const PreparedDefinition kDefGen__TZ3290_ixd9mvv4{
    .zigbee_models=kM__TZ3290_ixd9mvv4,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZ3290_ixd9mvv4,.manufacturer_names_count=1,
    .model="LYAI-14",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZ3290_ixd9mvv4,.exposes_count=sizeof(kAutoExposes__TZ3290_ixd9mvv4)/sizeof(kAutoExposes__TZ3290_ixd9mvv4[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZ3290_ixd9mvv4,
    .from_zigbee_count=sizeof(kFz__TZ3290_ixd9mvv4)/sizeof(kFz__TZ3290_ixd9mvv4[0]),
    .to_zigbee=kTz__TZ3290_ixd9mvv4,
    .to_zigbee_count=sizeof(kTz__TZ3290_ixd9mvv4)/sizeof(kTz__TZ3290_ixd9mvv4[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
    .power_source_when_unknown=0x03,
};
}  // namespace zhc::devices::tuya
