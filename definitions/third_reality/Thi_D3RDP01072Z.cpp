// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Third Reality 3RDP01072Z dual smart plug (+ 3RWP01073Z wall plug),
// graduated from the generated copy. z2m v26.115.1 adds metering_only_mode
// (relay forced ON); ported with the rest of the 3rDualPlugSpecialcluster
// (0xFF03, manufacturer code 0x1407) surface the generated copy lacked:
// reset_total_energy, countdown_time_on_to_off / off_to_on, per endpoint, and
// red_led_brightness (genBasic 0xFF01).
// z2m-source: third_reality.ts #3RDP01072Z
//   m.deviceEndpoints({1: 1, 2: 2}); per outlet "1" / "2": m.onOff (state_N, power_on_behavior_N on
//   startUpOnOff 0x4003), m.electricityMeter({acFrequency, powerFactor, energy: {divisor: 1000}}),
//   reset_total_energy_N / metering_only_mode_N / countdown_time_*_N; red_led_brightness device-wide.
//   configure: m.onOff binds genOnOff and reports onOff {0, MAX, 1} on both outlets; electricityMeter binds,
//   reads the acPower / acCurrent / acFrequency / acVoltage multiplier / divisor pairs (the energy pair is
//   pinned at 1 / 1000, saved, not read) and reports power, current, ac_frequency, power_factor, voltage and
//   energy (its change 0.1 kWh x 1000 = 100 from the pinned divisor) on every endpoint that lists the
//   cluster; the decoders scale each outlet by its pairs (metering.hpp), power_factor / 100.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::third_reality {
namespace {
constexpr std::uint16_t kThirdManu = 0x1407;
constexpr ::zhc::generic::ZclWriteLookup kReset[] = { {"Reset", 1} };
constexpr ::zhc::generic::ZclWriteLookup kOnOffWords[] = { {"ON", 1}, {"OFF", 0} };
constexpr ::zhc::generic::ZclAttrRow kPlugRows[] = {
    { 0x0000, "reset_total_energy", 1, kReset, 1 },
    { 0x0050, "metering_only_mode", 1, nullptr, 0, static_cast<std::uint8_t>(::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact) },
    { 0x0001, "countdown_time_on_to_off" },
    { 0x0002, "countdown_time_off_to_on" },
};
constexpr ::zhc::generic::ZclAttrMap kPlugMap{ kPlugRows, 4, kThirdManu };
constexpr FzConverter kFzPlug = ::zhc::generic::zcl_attr_fz("3rDualPlugSpecialcluster", &kPlugMap);
constexpr ::zhc::generic::ZclAttrRow kLedRows[] = { { 0xFF01, "red_led_brightness" } };
constexpr ::zhc::generic::ZclAttrMap kLedMap{ kLedRows, 1 };
constexpr FzConverter kFzLed = ::zhc::generic::zcl_attr_fz("genBasic", &kLedMap);
constexpr ::zhc::generic::ZclWriteSpec kResetSpec{ "reset_total_energy", 0x0000, 0x20, kThirdManu, kReset, 1 };
constexpr ::zhc::generic::ZclWriteSpec kMeteringOnlySpec{"metering_only_mode", 0x0050, 0x20, kThirdManu, kOnOffWords, 2, ::zhc::generic::kZclWriteBinary};
constexpr ::zhc::generic::ZclWriteSpec kOffSpec{ "countdown_time_on_to_off", 0x0001, 0x21, kThirdManu, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kOnSpec{ "countdown_time_off_to_on", 0x0002, 0x21, kThirdManu, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kLedSpec{"red_led_brightness", 0xFF01, 0x20, 0, nullptr, 0, 0, 1, 0, 100};
constexpr TzConverter kTzReset = ::zhc::generic::zcl_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kResetSpec);
constexpr TzConverter kTzMeteringOnly = ::zhc::generic::zcl_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kMeteringOnlySpec);
constexpr TzConverter kTzCountdownOff = ::zhc::generic::zcl_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kOffSpec);
constexpr TzConverter kTzCountdownOn = ::zhc::generic::zcl_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kOnSpec);
constexpr TzConverter kTzLed = ::zhc::generic::zcl_write_tz("genBasic", 0x0000, &kLedSpec);
// m.electricityMeter energy {divisor: 1000, multiplier: 1}: pinned on every endpoint.
constexpr ::zhc::generic::MeterPin kEnergyPin[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kEnergyPins{kEnergyPin, sizeof(kEnergyPin) / sizeof(kEnergyPin[0])};
constexpr FzConverter kFzEnergy = ::zhc::generic::metering_fz(&kEnergyPins);
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzEnergy,
    &::zhc::generic::kFzElectricalMeasurement,   // ac_frequency and power_factor too
    &kFzPlug,
    &kFzLed,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzReset,
    &kTzMeteringOnly,
    &kTzCountdownOff,
    &kTzCountdownOn,
    &kTzLed,
};
constexpr const char* kOpts7[] = { "Reset" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define OUTLET(n) \
    {"state_" n, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" n, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"power_" n, ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0}, \
    {"voltage_" n, ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0}, \
    {"ac_frequency_" n, ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0}, \
    {"power_factor_" n, ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0}, \
    {"current_" n, ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0}, \
    {"energy_" n, ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0}, \
    {"reset_total_energy_" n, ExposeType::Enum, Access::StateSet, nullptr, "Reset the sum of consumed energy", \
     kOpts7, 1}, \
    {"metering_only_mode_" n, ExposeType::Binary, Access::StateSet, nullptr, \
     "When enabled, the device enters metering-only mode and the relay is forced to stay ON", nullptr, 0}, \
    {"countdown_time_on_to_off_" n, ExposeType::Numeric, Access::StateSet, "s", "(ON-OFF)", nullptr, 0, \
     ExposeCategory::State, 0, 60000, 1}, \
    {"countdown_time_off_to_on_" n, ExposeType::Numeric, Access::StateSet, "s", "(OFF-ON)", nullptr, 0, \
     ExposeCategory::State, 0, 60000, 1}
constexpr Expose kExp[] = {
    OUTLET("1"), OUTLET("2"),
    {"red_led_brightness", ExposeType::Numeric, Access::StateSet, "%", "Set red led brightness", nullptr, 0,
     ExposeCategory::State, 0, 100, 1},
};
#undef OUTLET
constexpr const char* kM[] = { "3RDP01072Z", "3RWP01073Z" };
constexpr WhiteLabel kWL[] = { {"Third Reality", "3RWP01073Z"} };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_9c24416d8ce1;
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    // Scaled by each outlet's kept pair when sent (z2m: change x divisor / multiplier after the read).
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),   // activePower 5 W
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),     // rmsCurrent 0.05 A
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0300, 0x21, 10, 65000, 1000),   // acFrequency 1 Hz
    ZHC_METER_REPORT(0x0B04, 0x0510, 0x28, 10, 65000, 10),            // powerFactor 10 (no pair)
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),   // rmsVoltage 5 V
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),   // currentSummDelivered 0.1 kWh x pinned divisor 1000
};
// z2m runs this configure once per electricityMeter (once per outlet name): the same reads twice. Once here.
constexpr ConfigStep kSteps[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
static constexpr const auto& kEp = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
constexpr const char* kSkip[] = { "red_led_brightness" };
}  // namespace

extern const PreparedDefinition kDefThirdReality_3RDP01072Z{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RDP01072Z", .vendor="Third Reality",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL, .white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .endpoint_suffix_globals=::zhc::kEpSuffixVoltage,
};

}  // namespace zhc::devices::third_reality
