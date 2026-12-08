// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: MySmartHouse DC meters — msh.ina226, msh.ina226m (INA226) and msh.pzem.dc (PZEM-017, PTVO firmware).
// msh.ina226 / msh.ina226m: m.electricityMeter({endpointNames: ["l2"], dc, configureReporting: false}) ->
//   power / voltage / current on endpoint 2 (haElectricalMeasurement dcPower / dcVoltage / dcCurrent) as
//   power_l2 / voltage_l2 / current_l2. z2m's forced divisors (voltage 100, current 1000, power 10) are saved
//   only by the meter configure, which configureReporting: false skips, so z2m scales by the pairs the device
//   itself reports (else 1) — the library's unpinned converter does the same. `l4` = genAnalogInput
//   presentValue on endpoint 4 (uptime, s) -> l4_l4; ina226m adds temperature on endpoint 5 (temperature_l5).
//   Configure (z2m): ina226 none; ina226m binds + reports genAnalogInput on endpoint 4 {1, 10, 10} and
//   msTemperatureMeasurement on endpoint 5 {10, 3600, 100}.
//   msh.ina226: z2m's endpoint map is {l1: 1, l2: 2}, so its numeric converter finds no name for endpoint 4 and
//   never publishes l4_l4 although it exposes it; ZHAC publishes the exposed key (W2-T1 ruling).
// msh.pzem.dc: ptvo analog inputs, keys carrying their channel (no endpoint map): val1_l2 / val2_l2 / val3_l2 /
//   val5_l2 from the description unit on endpoint 2, l5 = endpoint 5 uptime. No configure.
// Deferred: the ptvo uart converter on msh.pzem.dc (genMultistateValue stateText -> action), which z2m does not
//   expose; ptvo writes to l1 … l16 (every expose is read-only).
// z2m-source: msh.ts #msh.ina226 #msh.ina226m #msh.pzem.dc
#include "definitions/_generic/_shared.hpp"
#include "definitions/custom_devices_diy/_shared.hpp"

namespace zhc::devices::msh {
namespace {

// m.numeric({name: "l4", cluster: "genAnalogInput", attribute: "presentValue", endpointNames: ["l4"]}).
constexpr ::zhc::generic::ZclAttrRow kUptimeRows[] = { {0x0055, "l4"} };
constexpr ::zhc::generic::ZclAttrMap kUptimeMap{ kUptimeRows, sizeof(kUptimeRows) / sizeof(kUptimeRows[0]) };
constexpr FzConverter uptime_fz() {
    FzConverter c = ::zhc::generic::zcl_attr_fz("genAnalogInput", &kUptimeMap);
    c.endpoint = 4;
    return c;
}
constexpr FzConverter kFzUptime = uptime_fz();

constexpr Expose kExpPower[] = {
    {"power_l2", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0},
    {"voltage_l2", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0},
    {"current_l2", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0},
};
#define MSH_UPTIME {"l4_l4", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0}
constexpr Expose kExp_ina226[] = { kExpPower[0], kExpPower[1], kExpPower[2], MSH_UPTIME };
constexpr Expose kExp_ina226m[] = {
    kExpPower[0], kExpPower[1], kExpPower[2],
    {"temperature_l5", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Measured temperature value", nullptr, 0},
    MSH_UPTIME,
};
#undef MSH_UPTIME

const FzConverter* const kFz_ina226[] = { &::zhc::generic::kFzElectricalMeasurement, &kFzUptime };
const FzConverter* const kFz_ina226m[] = {
    &::zhc::generic::kFzElectricalMeasurement, &::zhc::generic::kFzTemperature, &kFzUptime };

constexpr ::zhc::EndpointLabel kEp_ina226[] = { {"l1", 1}, {"l2", 2}, {"l4", 4} };
constexpr ::zhc::EndpointLabel kEp_ina226m[] = { {"l2", 2}, {"l4", 4}, {"l5", 5} };
constexpr BindingSpec kBind_ina226m[] = { {4, 0x000C}, {5, 0x0402} };
constexpr ReportingSpec kRep_ina226m[] = {
    {4, 0x000C, 0x0055, 0x39, 1, 10, 0x41200000u /* 10.0f */, 0},
    {5, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
};

constexpr const char* kModels_ina226[] = { "msh.ina226" };
constexpr const char* kModels_ina226m[] = { "msh.ina226m" };
constexpr const char* kModels_pzem_dc[] = { "msh.pzem.dc" };

const FzConverter* const kFz_pzem_dc[] = { &::zhc::custom_devices_diy::kFzPtvoAnalogInputDescribed };
constexpr Expose kExp_pzem_dc[] = {
    {"val1_l2", ExposeType::Numeric, Access::State, nullptr, "Voltage", nullptr, 0},
    {"val2_l2", ExposeType::Numeric, Access::State, nullptr, "Current", nullptr, 0},
    {"val3_l2", ExposeType::Numeric, Access::State, nullptr, "Power", nullptr, 0},
    {"val5_l2", ExposeType::Numeric, Access::State, nullptr, "Energy", nullptr, 0},
    {"l5", ExposeType::Numeric, Access::State, "s", "Uptime (seconds)", nullptr, 0},
};

}  // namespace

extern const PreparedDefinition kDef_msh_ina226{
    .zigbee_models=kModels_ina226, .zigbee_models_count=sizeof(kModels_ina226)/sizeof(kModels_ina226[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="msh.ina226", .vendor="MySmartHouse",
    .meta=nullptr, .exposes=kExp_ina226, .exposes_count=sizeof(kExp_ina226)/sizeof(kExp_ina226[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ina226, .from_zigbee_count=sizeof(kFz_ina226)/sizeof(kFz_ina226[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .endpoint_map=kEp_ina226, .endpoint_map_count=sizeof(kEp_ina226)/sizeof(kEp_ina226[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,
};

extern const PreparedDefinition kDef_msh_ina226m{
    .zigbee_models=kModels_ina226m, .zigbee_models_count=sizeof(kModels_ina226m)/sizeof(kModels_ina226m[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="msh.ina226m", .vendor="MySmartHouse",
    .meta=nullptr, .exposes=kExp_ina226m, .exposes_count=sizeof(kExp_ina226m)/sizeof(kExp_ina226m[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ina226m, .from_zigbee_count=sizeof(kFz_ina226m)/sizeof(kFz_ina226m[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_ina226m, .bindings_count=sizeof(kBind_ina226m)/sizeof(kBind_ina226m[0]),
    .reports=kRep_ina226m, .reports_count=sizeof(kRep_ina226m)/sizeof(kRep_ina226m[0]),
    .endpoint_map=kEp_ina226m, .endpoint_map_count=sizeof(kEp_ina226m)/sizeof(kEp_ina226m[0]),
    .endpoint_suffix_globals=kEpSuffixVoltage,
};

extern const PreparedDefinition kDef_msh_pzem_dc{
    .zigbee_models=kModels_pzem_dc, .zigbee_models_count=sizeof(kModels_pzem_dc)/sizeof(kModels_pzem_dc[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="msh.pzem.dc", .vendor="MySmartHouse",
    .meta=nullptr, .exposes=kExp_pzem_dc, .exposes_count=sizeof(kExp_pzem_dc)/sizeof(kExp_pzem_dc[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_pzem_dc, .from_zigbee_count=sizeof(kFz_pzem_dc)/sizeof(kFz_pzem_dc[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};

}  // namespace zhc::devices::msh
