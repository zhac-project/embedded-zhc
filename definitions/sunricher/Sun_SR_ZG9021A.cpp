// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sunricher SR-ZG9021A smart plug with power monitoring and temperature measurement (z2m
// v26.139.0, fingerprint HK-LN-SOCKET-A + Sunricher). Before this port it fell to LED-Trading 9134
// (zigbeeModel HK-LN-SOCKET-A, no manufacturer gate), which keeps that fingerprint for other makers.
// m.onOff (power_on_behavior), m.electricityMeter (power / voltage / current, energy), m.temperature.
// Binds genOnOff / seMetering / haElectricalMeasurement / msTemperatureMeasurement; reports onOff
// (0 / 3600) and temperature (10 s .. 1 h, change 100); the metering reports z2m scales by the
// device's divisors are left to the device defaults.
// z2m-source: sunricher.ts #SR-ZG9021A.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzPowerOnBehavior1, &::zhc::generic::kFzElectricalMeasurement,
    &::zhc::generic::kFzMetering, &::zhc::generic::kFzTemperature,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_9ba8e77480d1;
constexpr const char* kPob[] = { "off", "on", "toggle", "previous" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, sizeof(kPob) / sizeof(kPob[0]),
     ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0006}, {1, 0x0402} ,
    ZHC_METER_BIND,
};
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    ZHC_METER_REPORTS_DEFAULT,
};
constexpr const char* kModels[] = { "HK-LN-SOCKET-A" };
constexpr const char* kManus[] = { "Sunricher" };
static constexpr const auto& kMeterSteps_Def_SR_ZG9021A = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9021A{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="SR-ZG9021A", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_SR_ZG9021A,
    .config_steps_count=sizeof(kMeterSteps_Def_SR_ZG9021A)/sizeof(kMeterSteps_Def_SR_ZG9021A[0]),
};

}  // namespace zhc::devices::sunricher
