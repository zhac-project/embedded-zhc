// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-03PR2 Zigbee PIR sensor. customClusterEwelink is 0xFC11, labelled manuSpecificWoolley here.
// z2m: m.occupancy({reporting: false}); m.illuminance({reporting: false}); m.battery() (binds genPowerCfg, reports
//   batteryPercentageRemaining {1 h, MAX, 10}); pir_occupied_to_unoccupied_delay = msOccupancySensing 0x0010 (uint16,
//   5-60 s; the device may also report it as raw attribute 15360 / 0x3C00, which z2m accepts too);
//   illumination_compensation_offset = 0xFC11 0x2018 (int16, lx, -1000..1000). Both read at configure.
// 2026-12-10 (SONOFF + MiBoxer parity, task 6): m.illuminance({reporting: false}) and m.battery() are read once at configure too;
// m.occupancy({reporting: false}) adds no configure (modernExtend.ts:1244: nothing is read when reporting is false).
// Deferred: OTA.
// z2m-source: sonoff.ts #SNZB-03PR2
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kDelayRows[] = {
    {0x0010, "pir_occupied_to_unoccupied_delay"}, {0x3C00, "pir_occupied_to_unoccupied_delay"} };
constexpr g::ZclAttrMap kDelayMap{ kDelayRows, sizeof(kDelayRows) / sizeof(kDelayRows[0]) };
constexpr FzConverter kFzDelay = g::zcl_attr_fz("msOccupancySensing", &kDelayMap);
constexpr g::ZclAttrRow kOffsetRows[] = { {0x2018, "illumination_compensation_offset"} };
constexpr g::ZclAttrMap kOffsetMap{ kOffsetRows, 1 };
constexpr FzConverter kFzOffset = g::zcl_attr_fz("manuSpecificWoolley", &kOffsetMap);
constexpr g::ZclWriteSpec kDelaySpec{"pir_occupied_to_unoccupied_delay", 0x0010, 0x21, 0, nullptr, 0};
constexpr g::ZclWriteSpec kOffsetSpec{"illumination_compensation_offset", 0x2018, 0x29, 0, nullptr, 0};
constexpr TzConverter kTzDelay = g::zcl_write_tz("msOccupancySensing", 0x0406, &kDelaySpec);
constexpr TzConverter kTzOffset = g::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kOffsetSpec);
const FzConverter* const kFz[] = { &g::kFzOccupancy, &g::kFzIlluminance, &g::kFzBattery, &kFzDelay, &kFzOffset };
const TzConverter* const kTz[] = { &kTzDelay, &kTzOffset };
constexpr Expose kExp[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy",
     nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"pir_occupied_to_unoccupied_delay", ExposeType::Numeric, Access::StateSet, "s", "Detection Duration", nullptr, 0,
     ExposeCategory::Config, 5, 60, 0},
    {"illumination_compensation_offset", ExposeType::Numeric, Access::StateSet, "lx",
     "Light intensity calibration offset", nullptr, 0, ExposeCategory::Config, -1000, 1000, 0},
};
constexpr BindingSpec kBind[] = { {0, 0x0001} };
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_2b8e22fbb6ec;
constexpr std::uint8_t kReadDelay[] = { 0x10, 0x00 };
constexpr std::uint8_t kReadOffset[] = { 0x18, 0x20 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0406, 0, 0, kReadDelay, sizeof(kReadDelay), 0, 0},
    {ConfigStepOp::Read, 1, 0xFC11, 0, 0, kReadOffset, sizeof(kReadOffset), 0, 0},
    ::zhc::sonoff::ew_read<0x0000>(0x0400),   // illuminance
    ::zhc::sonoff::kEwReadPctStep,            // battery percentage
};
constexpr const char* kModels[] = { "SNZB-03PR2" };
}  // namespace

extern const PreparedDefinition kDef_SNZB_03PR2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-03PR2", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::sonoff
