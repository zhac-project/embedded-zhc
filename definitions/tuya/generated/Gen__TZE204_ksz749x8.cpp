// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_temperature_humidity_sensor_2
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_ksz749x8).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_ksz749x8_battery_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEnum__TZE204_ksz749x8_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

static constexpr const auto& kEntries__TZE204_ksz749x8 = ::zhc::tuya::kF3Rows_48935a2a385f;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_ksz749x8{ kEntries__TZE204_ksz749x8, 5 };
constexpr FzConverter kFzDp__TZE204_ksz749x8{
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
    .user_config       = &kMap__TZE204_ksz749x8,
};
const FzConverter* const kFz__TZE204_ksz749x8[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_ksz749x8,
};
constexpr TzConverter kTzDp__TZE204_ksz749x8{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_ksz749x8,
};
const TzConverter* const kTz__TZE204_ksz749x8[] = { &kTzDp__TZE204_ksz749x8 };
constexpr const char* kM__TZE204_ksz749x8[] = { "TS0601" };
constexpr const char* kN__TZE204_ksz749x8[] = { "_TZE204_ksz749x8", "_TZE284_ksz749x8" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_ksz749x8_2[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE204_ksz749x8_3[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE204_ksz749x8[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_ksz749x8_2, 3, ExposeCategory::Diagnostic},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_ksz749x8_3, 2},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE204_ksz749x8 = ::zhc::tuya::z2m_white_labels::kTS0601_temperature_humidity_sensor_2;
extern const PreparedDefinition kDefGen__TZE204_ksz749x8{
    .zigbee_models=kM__TZE204_ksz749x8,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_ksz749x8,.manufacturer_names_count=sizeof(kN__TZE204_ksz749x8)/sizeof(kN__TZE204_ksz749x8[0]),
    .model="TS0601_temperature_humidity_sensor_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_ksz749x8,.exposes_count=sizeof(kAutoExposes__TZE204_ksz749x8)/sizeof(kAutoExposes__TZE204_ksz749x8[0]),
    .white_labels=kWL_kDefGen__TZE204_ksz749x8, .white_labels_count=sizeof(kWL_kDefGen__TZE204_ksz749x8)/sizeof(kWL_kDefGen__TZE204_ksz749x8[0]),
    .from_zigbee=kFz__TZE204_ksz749x8,
    .from_zigbee_count=sizeof(kFz__TZE204_ksz749x8)/sizeof(kFz__TZE204_ksz749x8[0]),
    .to_zigbee=kTz__TZE204_ksz749x8,
    .to_zigbee_count=sizeof(kTz__TZE204_ksz749x8)/sizeof(kTz__TZE204_ksz749x8[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
