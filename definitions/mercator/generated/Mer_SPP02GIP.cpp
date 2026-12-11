// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Mercator SPP02GIP — hand-rewritten (multi-EP + electricalMeasurements).
// Double power point IP54.
//
// z2m extend: tuya.modernExtend.tuyaOnOff({powerOutageMemory:true,
//   electricalMeasurements:true, endpoints:["left","right"]})
//   + endpoint:(d)=>({left:1,right:2})
//
// 2026-04-28p MERCATOR sweep — fixed up from on/off-only stub.
//
// z2m-source: mercator.ts #SPP02GIP.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::mercator {
namespace {

constexpr ::zhc::generic::MeterPin kMeterPinRows_SPP02GIP[] = { {0x0603, 1, 1000, 1}, {0x0302, 1, 100, 1} };
constexpr ::zhc::generic::MeterPins kMeterPins_SPP02GIP{kMeterPinRows_SPP02GIP, sizeof(kMeterPinRows_SPP02GIP) / sizeof(kMeterPinRows_SPP02GIP[0])};
constexpr FzConverter kFzMeteringPinned_SPP02GIP = ::zhc::generic::metering_fz(&kMeterPins_SPP02GIP);
constexpr FzConverter kFzElectricalPinned_SPP02GIP = ::zhc::generic::electrical_measurement_fz(&kMeterPins_SPP02GIP);
const FzConverter* const kFz_SPP02GIP[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMeteringPinned_SPP02GIP,
    &kFzElectricalPinned_SPP02GIP,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
};
static constexpr const auto& kTz_SPP02GIP = ::zhc::shared_tables::kTbl_TzPtr_59b7fb400af9;
constexpr const char* kModels_SPP02GIP[] = { "TS011F" };
constexpr const char* kManus_SPP02GIP[] = { "_TZ3210_7jnk7l3k" };

constexpr const char* kW6bPomValues[] = {"on", "off", "restore"};   // W6-T4b: z2m tuyaOnOff settings
constexpr Expose kExposes_SPP02GIP[] = {
    { "state",   ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "current", ExposeType::Numeric, Access::State,    "A",     nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, Access::State,    "V",     nullptr, nullptr, 0 },
    { "power",   ExposeType::Numeric, Access::State,    "W",     nullptr, nullptr, 0 },
    { "energy",  ExposeType::Numeric, Access::State,    "kWh",   nullptr, nullptr, 0 },
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kW6bPomValues, sizeof(kW6bPomValues) / sizeof(kW6bPomValues[0]), ExposeCategory::Config},
};

static constexpr const auto& kBindings_SPP02GIP = ::zhc::shared_tables::kTbl_BindingSpec_2689c244db98;

static constexpr const auto& kEndpoints_SPP02GIP = ::zhc::shared_tables::kTbl_EndpointLabel_280d541ee5c0;

static constexpr const auto& kMeterReports_Def_SPP02GIP = ::zhc::shared_tables::kTbl_ReportingSpec_2e35e6cf8e2f;
}  // namespace

extern const PreparedDefinition kDef_SPP02GIP{
    .zigbee_models=kModels_SPP02GIP, .zigbee_models_count=sizeof(kModels_SPP02GIP)/sizeof(kModels_SPP02GIP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_SPP02GIP, .manufacturer_names_count=sizeof(kManus_SPP02GIP)/sizeof(kManus_SPP02GIP[0]),
    .model="SPP02GIP", .vendor="Mercator",
    .meta=nullptr,
    .exposes=kExposes_SPP02GIP, .exposes_count=sizeof(kExposes_SPP02GIP)/sizeof(kExposes_SPP02GIP[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SPP02GIP, .from_zigbee_count=sizeof(kFz_SPP02GIP)/sizeof(kFz_SPP02GIP[0]),
    .to_zigbee=kTz_SPP02GIP, .to_zigbee_count=sizeof(kTz_SPP02GIP)/sizeof(kTz_SPP02GIP[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBindings_SPP02GIP, .bindings_count=sizeof(kBindings_SPP02GIP)/sizeof(kBindings_SPP02GIP[0]),
    .reports=kMeterReports_Def_SPP02GIP,
    .reports_count=sizeof(kMeterReports_Def_SPP02GIP)/sizeof(kMeterReports_Def_SPP02GIP[0]),
    .endpoint_map       = kEndpoints_SPP02GIP,
    .endpoint_map_count = sizeof(kEndpoints_SPP02GIP)/sizeof(kEndpoints_SPP02GIP[0]),
};

}  // namespace zhc::devices::mercator
