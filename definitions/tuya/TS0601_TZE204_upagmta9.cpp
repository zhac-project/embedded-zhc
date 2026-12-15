// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0601 / _TZE204_upagmta9 — temperature & humidity sensor (ZTH-series).
//
// Graduated from generated/Gen__TZE204_upagmta9.cpp to add EXPOSES WITH UNITS. The
// generated def shipped `.exposes=nullptr`, so device.get returned an empty exposes
// array → neither the local web-ui (which renders units from the device's exposes) nor
// the cloud (which resolves capabilities from those exposes) could show the °/% units —
// only WSD500A, which had explicit exposes, did. The DP decode (temperature /10,
// humidity, battery_state, temperature_unit) is byte-for-byte the generated def's; this
// only declares the exposes so the units render everywhere. Pure temp/humidity sensor →
// the cloud classifies it `climate_sensor`.
//
// z2m-source: tuya.ts fingerprint TS0601 / _TZE204_upagmta9.
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/lookup_value_rows.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE204_upagmta9_battery_state_dp3 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;
static constexpr const auto& kEnum__TZE204_upagmta9_temperature_unit_dp9 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_43fcd5c47159;
static constexpr const auto& kEntries__TZE204_upagmta9 = ::zhc::tuya::kF3Rows_48935a2a385f;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_upagmta9{ kEntries__TZE204_upagmta9, 5 };
constexpr FzConverter kFzDp__TZE204_upagmta9{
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
    .user_config       = &kMap__TZE204_upagmta9,
};
const FzConverter* const kFz__TZE204_upagmta9[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_upagmta9,
};
constexpr TzConverter kTzDp__TZE204_upagmta9{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_upagmta9,
};
const TzConverter* const kTz__TZE204_upagmta9[] = { &kTzDp__TZE204_upagmta9 };

constexpr const char* kEnum_TH2_battery_state[] = { "low", "medium", "high" };
constexpr const char* kEnum_TH2_temperature_unit[] = { "celsius", "fahrenheit" };
constexpr Expose kExp__TZE204_upagmta9[] = {
    {"temperature", ExposeType::Numeric, Access::State, "\xc2\xb0""C", "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, "State of the battery", kEnum_TH2_battery_state, 3, ExposeCategory::Diagnostic},
    {"temperature_unit", ExposeType::Enum, Access::StateSet, nullptr, "Temperature unit", kEnum_TH2_temperature_unit, 2},
};

constexpr const char* kM__TZE204_upagmta9[] = { "TS0601" };
constexpr const char* kN__TZE204_upagmta9[] = { "_TZE204_upagmta9" };
}  // namespace

static constexpr const auto& kWL_kDef_TS0601_TZE204_upagmta9 = ::zhc::tuya::z2m_white_labels::kTS0601_temperature_humidity_sensor_2;
extern const PreparedDefinition kDef_TS0601_TZE204_upagmta9{
    .zigbee_models=kM__TZE204_upagmta9,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_upagmta9,.manufacturer_names_count=1,
    .model="TS0601_temperature_humidity_sensor_2",.vendor="Tuya",
    .meta=nullptr,
    .exposes=kExp__TZE204_upagmta9,.exposes_count=sizeof(kExp__TZE204_upagmta9)/sizeof(kExp__TZE204_upagmta9[0]),
    .white_labels=kWL_kDef_TS0601_TZE204_upagmta9, .white_labels_count=sizeof(kWL_kDef_TS0601_TZE204_upagmta9)/sizeof(kWL_kDef_TS0601_TZE204_upagmta9[0]),
    .from_zigbee=kFz__TZE204_upagmta9,
    .from_zigbee_count=sizeof(kFz__TZE204_upagmta9)/sizeof(kFz__TZE204_upagmta9[0]),
    .to_zigbee=kTz__TZE204_upagmta9,
    .to_zigbee_count=sizeof(kTz__TZE204_upagmta9)/sizeof(kTz__TZE204_upagmta9[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=::zhc::tuya::on_event_query_on_announce,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::tuya
