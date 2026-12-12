// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #ZS-300Z
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_k7p2q5d9).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_k7p2q5d9_battery_state_dp14 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;

static constexpr const auto& kEnum__TZE284_k7p2q5d9_water_warning_dp111 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ca8cce472f67;

static constexpr const auto& kEntries__TZE284_k7p2q5d9 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_14ac790ea353;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_k7p2q5d9{ kEntries__TZE284_k7p2q5d9, sizeof(kEntries__TZE284_k7p2q5d9)/sizeof(kEntries__TZE284_k7p2q5d9[0]) };
constexpr FzConverter kFzDp__TZE284_k7p2q5d9{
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
    .user_config       = &kMap__TZE284_k7p2q5d9,
};
const FzConverter* const kFz__TZE284_k7p2q5d9[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_k7p2q5d9,
};
constexpr TzConverter kTzDp__TZE284_k7p2q5d9{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_k7p2q5d9,
};
const TzConverter* const kTz__TZE284_k7p2q5d9[] = { &kTzDp__TZE284_k7p2q5d9 };
constexpr const char* kM__TZE284_k7p2q5d9[] = { "TS0601" };
constexpr const char* kN__TZE284_k7p2q5d9[] = { "_TZE284_k7p2q5d9" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_k7p2q5d9_0[] = {"none", "alarm"};
constexpr const char* kAutoOpts__TZE284_k7p2q5d9_1[] = {"low", "middle", "high"};
constexpr Expose kAutoExposes__TZE284_k7p2q5d9[] = {
    {"water_warning", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_k7p2q5d9_0, 2},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE284_k7p2q5d9_1, 3, ExposeCategory::Diagnostic},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"soil_sampling", ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 5, 3600, 1},
    {"soil_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, -30, 30, 1},
    {"illuminance_calibration", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"temperature_calibration", ExposeType::Numeric, Access::StateSet, "°C", nullptr, nullptr, 0, ExposeCategory::State, -20, 20, 1, 1},
    {"soil_moisture_warning", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"soil_moisture_warning_threshold", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::Config, 0, 100, 1},
};
// --- end auto-generated exposes ---
}  // namespace

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDefGen__TZE284_k7p2q5d9[] = { {"ZS-304Z", nullptr} };
static constexpr const auto& kWL_kDefGen__TZE284_k7p2q5d9 = ::zhc::tuya::z2m_white_labels::kZS_300Z;
extern const PreparedDefinition kDefGen__TZE284_k7p2q5d9{
    .zigbee_models=kM__TZE284_k7p2q5d9,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_k7p2q5d9,.manufacturer_names_count=1,
    .model="ZS-300Z",.vendor="Arteco",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_k7p2q5d9,.exposes_count=sizeof(kAutoExposes__TZE284_k7p2q5d9)/sizeof(kAutoExposes__TZE284_k7p2q5d9[0]),
    .white_labels=kWL_kDefGen__TZE284_k7p2q5d9, .white_labels_count=sizeof(kWL_kDefGen__TZE284_k7p2q5d9)/sizeof(kWL_kDefGen__TZE284_k7p2q5d9[0]),
    .from_zigbee=kFz__TZE284_k7p2q5d9,
    .from_zigbee_count=sizeof(kFz__TZE284_k7p2q5d9)/sizeof(kFz__TZE284_k7p2q5d9[0]),
    .to_zigbee=kTz__TZE284_k7p2q5d9,
    .to_zigbee_count=sizeof(kTz__TZE284_k7p2q5d9)/sizeof(kTz__TZE284_k7p2q5d9[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .fingerprints=kAnyManu_kDefGen__TZE284_k7p2q5d9, .fingerprints_count=sizeof(kAnyManu_kDefGen__TZE284_k7p2q5d9)/sizeof(kAnyManu_kDefGen__TZE284_k7p2q5d9[0]),
};

}  // namespace zhc::devices::tuya
