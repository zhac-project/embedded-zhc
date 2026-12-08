// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Mercator SPPUSB02 — hand-rewritten (multi-EP + electricalMeasurements).
// Double power point with USB.
//
// z2m extend: tuya.modernExtend.tuyaOnOff({powerOutageMemory:true,
//   electricalMeasurements:true, endpoints:["left","right"]})
//   + endpoint:(d)=>({left:1,right:2})
//
// 2026-04-28p MERCATOR sweep — fixed up from on/off-only stub.
//
// z2m-source: mercator.ts #SPPUSB02.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::mercator {
namespace {

constexpr ::zhc::generic::MeterPin kMeterPinRows_SPPUSB02[] = { {0x0603, 1, 1000, 1}, {0x0302, 1, 100, 1} };
constexpr ::zhc::generic::MeterPins kMeterPins_SPPUSB02{kMeterPinRows_SPPUSB02, sizeof(kMeterPinRows_SPPUSB02) / sizeof(kMeterPinRows_SPPUSB02[0])};
constexpr FzConverter kFzMeteringPinned_SPPUSB02 = ::zhc::generic::metering_fz(&kMeterPins_SPPUSB02);
constexpr FzConverter kFzElectricalPinned_SPPUSB02 = ::zhc::generic::electrical_measurement_fz(&kMeterPins_SPPUSB02);
const FzConverter* const kFz_SPPUSB02[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMeteringPinned_SPPUSB02,
    &kFzElectricalPinned_SPPUSB02,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
};
const TzConverter* const kTz_SPPUSB02[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
};
constexpr const char* kModels_SPPUSB02[] = { "TS011F" };
constexpr const char* kManus_SPPUSB02[] = { "_TZ3210_pfbzs1an" };

constexpr const char* kW6bPomValues[] = {"on", "off", "restore"};   // W6-T4b: z2m tuyaOnOff settings
constexpr Expose kExposes_SPPUSB02[] = {
    { "state",   ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "current", ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0 },
    { "power",   ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0 },
    { "energy",  ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0 },
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kW6bPomValues, sizeof(kW6bPomValues) / sizeof(kW6bPomValues[0]), ExposeCategory::Config},
};

constexpr BindingSpec kBindings_SPPUSB02[] = {
    { 1, 0x0006 }, { 2, 0x0006 },
    {1, 0x0702},
    {1, 0x0B04},
};

constexpr ::zhc::EndpointLabel kEndpoints_SPPUSB02[] = {
    { "left",  1 },
    { "right", 2 },
};

constexpr ReportingSpec kMeterReports_Def_SPPUSB02[] = {
    {1, 0x0B04, 0x0505, 0x21, 5, 3600, 5, 0},
    {1, 0x0B04, 0x0508, 0x21, 5, 3600, 50, 0},
    {1, 0x0B04, 0x050B, 0x29, 5, 3600, 1, 0},
};
}  // namespace

extern const PreparedDefinition kDef_SPPUSB02{
    .zigbee_models=kModels_SPPUSB02, .zigbee_models_count=sizeof(kModels_SPPUSB02)/sizeof(kModels_SPPUSB02[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SPPUSB02, .manufacturer_names_count=sizeof(kManus_SPPUSB02)/sizeof(kManus_SPPUSB02[0]),
    .model="SPPUSB02", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SPPUSB02, .exposes_count=sizeof(kExposes_SPPUSB02)/sizeof(kExposes_SPPUSB02[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SPPUSB02, .from_zigbee_count=sizeof(kFz_SPPUSB02)/sizeof(kFz_SPPUSB02[0]),
    .to_zigbee=kTz_SPPUSB02, .to_zigbee_count=sizeof(kTz_SPPUSB02)/sizeof(kTz_SPPUSB02[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SPPUSB02, .bindings_count=sizeof(kBindings_SPPUSB02)/sizeof(kBindings_SPPUSB02[0]),
    .reports=kMeterReports_Def_SPPUSB02,
    .reports_count=sizeof(kMeterReports_Def_SPPUSB02)/sizeof(kMeterReports_Def_SPPUSB02[0]),
    .endpoint_map       = kEndpoints_SPPUSB02,
    .endpoint_map_count = sizeof(kEndpoints_SPPUSB02)/sizeof(kEndpoints_SPPUSB02[0]),
};

}  // namespace zhc::devices::mercator
