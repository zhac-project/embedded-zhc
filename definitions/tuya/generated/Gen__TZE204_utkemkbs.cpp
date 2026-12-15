// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_utkemkbs).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_utkemkbs_battery_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEnum__TZE204_utkemkbs_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

static constexpr const auto& kEntries__TZE204_utkemkbs = ::zhc::tuya::kF3Rows_48935a2a385f;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_utkemkbs{ kEntries__TZE204_utkemkbs, 5 };
constexpr FzConverter kFzDp__TZE204_utkemkbs{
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
    .user_config       = &kMap__TZE204_utkemkbs,
};
const FzConverter* const kFz__TZE204_utkemkbs[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_utkemkbs,
};
constexpr TzConverter kTzDp__TZE204_utkemkbs{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_utkemkbs,
};
const TzConverter* const kTz__TZE204_utkemkbs[] = { &kTzDp__TZE204_utkemkbs };
constexpr const char* kM__TZE204_utkemkbs[] = { "TS0601" };
constexpr const char* kN__TZE204_utkemkbs[] = { "_TZE204_utkemkbs" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_utkemkbs_2[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE204_utkemkbs_3[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE204_utkemkbs[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_utkemkbs_2, 3, ExposeCategory::Diagnostic},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_utkemkbs_3, 2},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE204_utkemkbs = ::zhc::tuya::z2m_white_labels::kTS0601_temperature_humidity_sensor_2;
extern const PreparedDefinition kDefGen__TZE204_utkemkbs{
    .zigbee_models=kM__TZE204_utkemkbs,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_utkemkbs,.manufacturer_names_count=1,
    .model="TS0601_temperature_humidity_sensor_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_utkemkbs,.exposes_count=sizeof(kAutoExposes__TZE204_utkemkbs)/sizeof(kAutoExposes__TZE204_utkemkbs[0]),
    .white_labels=kWL_kDefGen__TZE204_utkemkbs, .white_labels_count=sizeof(kWL_kDefGen__TZE204_utkemkbs)/sizeof(kWL_kDefGen__TZE204_utkemkbs[0]),
    .from_zigbee=kFz__TZE204_utkemkbs,
    .from_zigbee_count=sizeof(kFz__TZE204_utkemkbs)/sizeof(kFz__TZE204_utkemkbs[0]),
    .to_zigbee=kTz__TZE204_utkemkbs,
    .to_zigbee_count=sizeof(kTz__TZE204_utkemkbs)/sizeof(kTz__TZE204_utkemkbs[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
