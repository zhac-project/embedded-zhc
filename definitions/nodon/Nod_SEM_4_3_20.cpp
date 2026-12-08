// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: NodOn SEM-4-3-20 three-phase energy meter (SEM-4-3-20_70A / SEM-4-3-20_120A).
// z2m: m.electricityMeter({threePhase, voltage / current {10, 3600, 100}, power {10, 3600, 250}, acFrequency
//   {60, 3600, 10}, energy / producedEnergy {300, 3600, 100}}) — the library's fz.electrical_measurement /
//   fz.metering with the pairs read at configure; reactive / apparent power and power factor per phase,
//   total_active / reactive / apparent_power (× the acPower pair) and energy_tier_1..3 / produced_energy_tier_1..3
//   (per-phase energy NodOn carries in the tariff-tier attributes), reported as the definition's configure sets
//   them; energy_reset = genBasic resetFactDefault.
// Deferred: identify; OTA.
// z2m-source: nodon.ts #SEM-4-3-20
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::nodon {
namespace {
namespace g = ::zhc::generic;

bool tz_energy_reset(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                     RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str || std::string_view(input.str) != "reset" || out.size() < 3)
        return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = 0x00;   // genBasic resetFactDefault
    out_size = 3;
    return true;
}
constexpr TzConverter kTzEnergyReset{
    .key = "energy_reset", .cluster = "genBasic", .cluster_id = 0x0000, .command_id = 0x00, .fn = tz_energy_reset,
    .user_config = nullptr };
constexpr FzConverter kFzTotals = g::electrical_totals_fz(nullptr);

const FzConverter* const kFz[] = { &kFzTotals, &g::kFzElectricalMeasurement, &g::kFzMetering };
const TzConverter* const kTz[] = { &kTzEnergyReset };
constexpr const char* kReset[] = { "reset" };
#define NUM(key, unit) {key, ExposeType::Numeric, Access::State, unit, nullptr, nullptr, 0}
constexpr Expose kExp[] = {
    {"energy_reset", ExposeType::Enum, Access::Set, nullptr, "Reset all energy counters to 0", kReset,
     sizeof(kReset) / sizeof(kReset[0]), ExposeCategory::Config},
    NUM("power_factor", nullptr), NUM("power_factor_phase_b", nullptr), NUM("power_factor_phase_c", nullptr),
    NUM("power_reactive", "VAR"), NUM("power_reactive_phase_b", "VAR"), NUM("power_reactive_phase_c", "VAR"),
    NUM("power_apparent", "VA"), NUM("power_apparent_phase_b", "VA"), NUM("power_apparent_phase_c", "VA"),
    NUM("total_active_power", "W"), NUM("total_reactive_power", "VAR"), NUM("total_apparent_power", "VA"),
    NUM("energy_tier_1", "kWh"), NUM("produced_energy_tier_1", "kWh"), NUM("energy_tier_2", "kWh"),
    NUM("produced_energy_tier_2", "kWh"), NUM("energy_tier_3", "kWh"), NUM("produced_energy_tier_3", "kWh"),
    NUM("power", "W"), NUM("voltage", "V"), NUM("ac_frequency", "Hz"), NUM("current", "A"), NUM("energy", "kWh"),
    NUM("produced_energy", "kWh"), NUM("power_phase_b", "W"), NUM("power_phase_c", "W"), NUM("voltage_phase_b", "V"),
    NUM("voltage_phase_c", "V"), NUM("current_phase_b", "A"), NUM("current_phase_c", "A"),
};
#undef NUM
constexpr BindingSpec kBind[] = { {1, 0x0B04}, {1, 0x0702} };
#define EM(attr, type, min, change) {1, 0x0B04, attr, type, min, 3600, change, 0}
#define SE(attr) {1, 0x0702, attr, 0x25, 300, 3600, 100, 0}
constexpr ReportingSpec kRep[] = {
    // m.electricityMeter (the changes this definition gives, sent as they are)
    EM(0x050B, 0x29, 10, 250), EM(0x090B, 0x29, 10, 250), EM(0x0A0B, 0x29, 10, 250),   // activePower A / B / C
    EM(0x0508, 0x21, 10, 100), EM(0x0908, 0x21, 10, 100), EM(0x0A08, 0x21, 10, 100),   // rmsCurrent
    EM(0x0505, 0x21, 10, 100), EM(0x0905, 0x21, 10, 100), EM(0x0A05, 0x21, 10, 100),   // rmsVoltage
    EM(0x0300, 0x21, 60, 10),                                                          // acFrequency
    SE(0x0000), SE(0x0001),                                                            // summ delivered / received
    // the definition's configure
    EM(0x050E, 0x29, 10, 250), EM(0x090E, 0x29, 10, 250), EM(0x0A0E, 0x29, 10, 250),   // reactivePower
    EM(0x050F, 0x21, 10, 250), EM(0x090F, 0x21, 10, 250), EM(0x0A0F, 0x21, 10, 250),   // apparentPower
    EM(0x0510, 0x28, 60, 20), EM(0x0910, 0x28, 60, 20), EM(0x0A10, 0x28, 60, 20),      // powerFactor
    EM(0x0304, 0x2B, 10, 250), EM(0x0305, 0x2B, 10, 250), EM(0x0306, 0x23, 10, 250),   // total active / reactive / apparent
    SE(0x0100), SE(0x0101), SE(0x0102), SE(0x0103), SE(0x0104), SE(0x0105),           // tier 1..3 delivered / received
};
#undef EM
#undef SE
constexpr ConfigStep kSteps[] = {
    ZHC_METER_READ(0x0B04, g::kReadAcPowerScale), ZHC_METER_READ(0x0B04, g::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, g::kReadAcFrequencyScale), ZHC_METER_READ(0x0B04, g::kReadAcVoltageScale),
    ZHC_METER_READ(0x0702, g::kReadMeteringScale) };
constexpr const char* kModels[] = { "SEM-4-3-20_70A", "SEM-4-3-20_120A" };
}  // namespace

extern const PreparedDefinition kDef_SEM_4_3_20{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SEM-4-3-20", .vendor="NodOn",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::nodon
