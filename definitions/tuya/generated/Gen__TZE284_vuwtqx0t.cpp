// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE284_vuwtqx0t).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/water_rows.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEnum__TZE284_vuwtqx0t_report_period_dp4 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_36560fe6fc88;

static constexpr const auto& kEntries__TZE284_vuwtqx0t = ::zhc::tuya::kWaterValveDp;
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_vuwtqx0t{ kEntries__TZE284_vuwtqx0t, sizeof(::zhc::tuya::kWaterValveDp)/sizeof(::zhc::tuya::kWaterValveDp[0]) };
constexpr FzConverter kFzDp__TZE284_vuwtqx0t{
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
    .user_config       = &kMap__TZE284_vuwtqx0t,
};
const FzConverter* const kFz__TZE284_vuwtqx0t[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE284_vuwtqx0t,
};
constexpr TzConverter kTzDp__TZE284_vuwtqx0t{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_vuwtqx0t,
};
const TzConverter* const kTz__TZE284_vuwtqx0t[] = { &kTzDp__TZE284_vuwtqx0t };
constexpr const char* kM__TZE284_vuwtqx0t[] = { "TS0601" };
constexpr const char* kN__TZE284_vuwtqx0t[] = { "_TZE284_vuwtqx0t" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE284_vuwtqx0t_11[] = {"1h", "2h", "3h", "4h", "6h", "8h", "12h", "24h"};
constexpr Expose kAutoExposes__TZE284_vuwtqx0t[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"water_consumed", ExposeType::Numeric, Access::State, "L", nullptr, nullptr, 0, ExposeCategory::State, 0, 0, 1, 3},
    {"reverse_water_consumed", ExposeType::Numeric, Access::State, "L", nullptr, nullptr, 0, ExposeCategory::State, 0, 0, 1, 3},
    {"month_consumption", ExposeType::Numeric, Access::State, "L", nullptr, nullptr, 0, ExposeCategory::State, 0, 0, 1, 3},
    {"daily_consumption", ExposeType::Numeric, Access::State, "L", nullptr, nullptr, 0, ExposeCategory::State, 0, 0, 1, 3},
    {"flow_rate", ExposeType::Numeric, Access::State, "L/h", nullptr, nullptr, 0},
    {"auto_clean", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"meter_id", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"faults", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"report_period", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE284_vuwtqx0t_11, 8},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE284_vuwtqx0t{
    .zigbee_models=kM__TZE284_vuwtqx0t,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_vuwtqx0t,.manufacturer_names_count=1,
    .model="TS0601_water_valve",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE284_vuwtqx0t,.exposes_count=sizeof(kAutoExposes__TZE284_vuwtqx0t)/sizeof(kAutoExposes__TZE284_vuwtqx0t[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE284_vuwtqx0t,
    .from_zigbee_count=sizeof(kFz__TZE284_vuwtqx0t)/sizeof(kFz__TZE284_vuwtqx0t[0]),
    .to_zigbee=kTz__TZE284_vuwtqx0t,
    .to_zigbee_count=sizeof(kTz__TZE284_vuwtqx0t)/sizeof(kTz__TZE284_vuwtqx0t[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
