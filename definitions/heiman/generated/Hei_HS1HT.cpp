// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Heiman HS1HT — Smart temperature & humidity Sensor.
// T6b-heiman: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: heiman.ts #HS1HT.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::heiman {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

// z2m meta battery.voltageToPercentage {2500, 3000}: battery also from batteryVoltage (fz.battery).
constexpr ::zhc::generic::BatteryVoltageRange kBatRange{2500, 3000};
constexpr FzConverter kFzBatV = ::zhc::generic::battery_voltage_pct_fz(&kBatRange);
const FzConverter* const kFz[] = {
    &kFzBatV,
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBind[] = { {1, 0x0402}, {2, 0x0405}, {2, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {2, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
    {2, 0x0001, 0x0020, 0x20, 3600, 65000, 0, 0x0000},
    {2, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x20, 0x00, 0x21, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 2, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
};
constexpr const char* kModels[] = { "HT-EM", "TH-EM", "TH-T_V14" };

}  // namespace

extern const PreparedDefinition kDef_HS1HT{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS1HT", .vendor="Heiman",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::heiman
