// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_juzago6i).
// z2m-source: tuya.ts #TS0601-PIR-Sensor (C5D: m.battery fz + genPowerCfg bind + reporting).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_juzago6i[] = {
    { 1, "presence", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagInvertBool },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 12, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 101, "detection_distance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 103, "fading_time", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 105, "static_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 106, "motion_detection_sensitivity", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_juzago6i{ kEntries__TZE200_juzago6i, 7 };
constexpr FzConverter kFzDp__TZE200_juzago6i{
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
    .user_config       = &kMap__TZE200_juzago6i,
};
const FzConverter* const kFz__TZE200_juzago6i[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_juzago6i,
    &::zhc::generic::kFzBattery,
};
constexpr TzConverter kTzDp__TZE200_juzago6i{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_juzago6i,
};
const TzConverter* const kTz__TZE200_juzago6i[] = { &kTzDp__TZE200_juzago6i };
constexpr const char* kM__TZE200_juzago6i[] = { "TS0601" };
constexpr const char* kN__TZE200_juzago6i[] = { "_TZE200_juzago6i" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE200_juzago6i_4[] = {"pir", "none"};
constexpr Expose kAutoExposes__TZE200_juzago6i[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"detection_distance", ExposeType::Numeric, Access::StateSet, "m", nullptr, nullptr, 0, ExposeCategory::State, 1, 6, 0},
    {"fading_time", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 10, 180, 10},
    {"last_time", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE200_juzago6i_4, 2},
    {"static_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"motion_detection_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 1, 10, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
// --- end auto-generated exposes ---
}  // namespace
// z2m m.battery(): batteryPercentageRemaining {1_HOUR, MAX, 10}.
static constexpr const auto& kZ2mBinds = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kZ2mReports = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;

// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x21, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
};

extern const PreparedDefinition kDefGen__TZE200_juzago6i{
    .zigbee_models=kM__TZE200_juzago6i,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_juzago6i,.manufacturer_names_count=1,
    .model="TS0601-PIR-Sensor",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_juzago6i,.exposes_count=sizeof(kAutoExposes__TZE200_juzago6i)/sizeof(kAutoExposes__TZE200_juzago6i[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_juzago6i,
    .from_zigbee_count=sizeof(kFz__TZE200_juzago6i)/sizeof(kFz__TZE200_juzago6i[0]),
    .to_zigbee=kTz__TZE200_juzago6i,
    .to_zigbee_count=sizeof(kTz__TZE200_juzago6i)/sizeof(kTz__TZE200_juzago6i[0]),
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
