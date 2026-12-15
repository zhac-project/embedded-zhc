// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_yjjdcqsq).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_yjjdcqsq_battery_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;

static constexpr const auto& kEnum__TZE284_yjjdcqsq_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;

static constexpr const auto& kEntries__TZE284_yjjdcqsq = ::zhc::tuya::kF3Rows_48935a2a385f;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_yjjdcqsq{ kEntries__TZE284_yjjdcqsq, 5 };
constexpr FzConverter kFzDp__TZE284_yjjdcqsq{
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
    .user_config       = &kMap__TZE284_yjjdcqsq,
};
const FzConverter* const kFz__TZE284_yjjdcqsq[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_yjjdcqsq,
};
constexpr TzConverter kTzDp__TZE284_yjjdcqsq{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_yjjdcqsq,
};
const TzConverter* const kTz__TZE284_yjjdcqsq[] = { &kTzDp__TZE284_yjjdcqsq };
constexpr const char* kM__TZE284_yjjdcqsq[] = { "TS0601" };
constexpr const char* kN__TZE284_yjjdcqsq[] = { "_TZE284_yjjdcqsq" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_yjjdcqsq_2[] = {"low", "medium", "high"};
constexpr const char* kAutoOpts__TZE284_yjjdcqsq_3[] = {"celsius", "fahrenheit"};
constexpr Expose kAutoExposes__TZE284_yjjdcqsq[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_yjjdcqsq_2, 3, ExposeCategory::Diagnostic},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_yjjdcqsq_3, 2},
};
// --- end auto-generated exposes ---
}  // namespace

static constexpr const auto& kWL_kDefGen__TZE284_yjjdcqsq = ::zhc::tuya::z2m_white_labels::kTS0601_temperature_humidity_sensor_2;
extern const PreparedDefinition kDefGen__TZE284_yjjdcqsq{
    .zigbee_models=kM__TZE284_yjjdcqsq,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_yjjdcqsq,.manufacturer_names_count=1,
    .model="TS0601_temperature_humidity_sensor_2",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_yjjdcqsq,.exposes_count=sizeof(kAutoExposes__TZE284_yjjdcqsq)/sizeof(kAutoExposes__TZE284_yjjdcqsq[0]),
    .white_labels=kWL_kDefGen__TZE284_yjjdcqsq, .white_labels_count=sizeof(kWL_kDefGen__TZE284_yjjdcqsq)/sizeof(kWL_kDefGen__TZE284_yjjdcqsq[0]),
    .from_zigbee=kFz__TZE284_yjjdcqsq,
    .from_zigbee_count=sizeof(kFz__TZE284_yjjdcqsq)/sizeof(kFz__TZE284_yjjdcqsq[0]),
    .to_zigbee=kTz__TZE284_yjjdcqsq,
    .to_zigbee_count=sizeof(kTz__TZE284_yjjdcqsq)/sizeof(kTz__TZE284_yjjdcqsq[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};
}  // namespace zhc::devices::tuya
