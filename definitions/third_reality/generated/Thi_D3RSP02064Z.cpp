// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: ThirdReality 3RSP02064Z — auto-generated.
// Hand-fixed (z2m v26.139.0, third_reality.ts #3RSP02064Z): overload_protection
// on 3rPlugGen3Specialcluster (0xFF03, mfg 0x1407) attr 0x0060 UINT8. Decoded
// as a bool like the 3RDP01072Z metering_only_mode sibling; writes take ON / OFF
// or a bool. cluster_names.hpp labels 0xFF03 + 0x1407, so its attr 0
// (resetTotalEnergy) no longer reaches kFzOnOff / kFzMetering.
// Smart Plug Gen3
// z2m-source: third_reality.ts #3RSP02064Z.
// W6-T7b3: the other 3rPlugGen3Specialcluster settings as z2m — reset_total_energy (Reset = 1), metering_only_mode
// (binary), countdown_to_turn_off / _on (uint16), power_rise_threshold / power_drop_threshold (uint16, herdsman 1..3200)
// — and led_brightness on genBasic 0xFF01 (attribute code 0x1407, max 100); binary writes take every Bool form; the
// settings' configure reads.
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::third_reality {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclAttrRow kLedRows[] = { {0xFF01, "led_brightness"} };
constexpr g::ZclAttrMap kLedMap{kLedRows, sizeof(kLedRows) / sizeof(kLedRows[0]), 0x1407};   // attribute-level code
constexpr FzConverter kFzLed = g::zcl_attr_fz("genBasic", &kLedMap);
constexpr g::ZclWriteSpec kSpecLed{"led_brightness", 0xFF01, 0x20, 0x1407, nullptr, 0, 0, 1, 0, 100};
constexpr TzConverter kTzLed = g::type_range_write_tz("genBasic", 0x0000, &kSpecLed);
constexpr const char* kResetWords[] = { "Reset" };
constexpr g::ZclWriteLookup kReset3[] = { {"Reset", 1} };
constexpr g::ZclWriteSpec kSpecReset{"reset_total_energy", 0x0000, 0x20, 0x1407, kReset3, sizeof(kReset3) / sizeof(kReset3[0])};
constexpr TzConverter kTzReset = g::type_range_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecReset);
constexpr g::ZclWriteLookup kOnOff3[] = { {"ON", 1}, {"OFF", 0} };
constexpr g::ZclWriteSpec kSpecMeter{"metering_only_mode", 0x0050, 0x20, 0x1407, kOnOff3, sizeof(kOnOff3) / sizeof(kOnOff3[0])};
constexpr TzConverter kTzMeter = g::binary_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecMeter);
constexpr g::ZclWriteSpec kSpecOff{"countdown_to_turn_off", 0x0001, 0x21, 0x1407, nullptr, 0, 0, 1, 0, 65535};
constexpr TzConverter kTzOff = g::type_range_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecOff);
constexpr g::ZclWriteSpec kSpecOn{"countdown_to_turn_on", 0x0002, 0x21, 0x1407, nullptr, 0, 0, 1, 0, 65535};
constexpr TzConverter kTzOn = g::type_range_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecOn);
constexpr g::ZclWriteSpec kSpecRise{"power_rise_threshold", 0x0040, 0x21, 0x1407, nullptr, 0, 0, 1, 1, 3200};
constexpr TzConverter kTzRise = g::type_range_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecRise);
constexpr g::ZclWriteSpec kSpecDrop{"power_drop_threshold", 0x0041, 0x21, 0x1407, nullptr, 0, 0, 1, 1, 3200};
constexpr TzConverter kTzDrop = g::type_range_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kSpecDrop);
constexpr std::uint8_t kReadLed[] = { 0x01, 0xFF };
constexpr std::uint8_t kReadPlug[] = { 0x00, 0x00, 0x50, 0x00, 0x60, 0x00, 0x01, 0x00, 0x02, 0x00, 0x40, 0x00, 0x41, 0x00 };
constexpr std::uint16_t kThirdManu = 0x1407;
constexpr ::zhc::generic::ZclAttrRow kPlugRows[] = {
    { 0x0060, "overload_protection", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool },
    { 0x0050, "metering_only_mode", 1, nullptr, 0, static_cast<std::uint8_t>(::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagBoolExact) },
    { 0x0000, "reset_total_energy", 1, kReset3, sizeof(kReset3) / sizeof(kReset3[0]) },
    { 0x0001, "countdown_to_turn_off" }, { 0x0002, "countdown_to_turn_on" },
    { 0x0040, "power_rise_threshold" }, { 0x0041, "power_drop_threshold" },
};
// Any manufacturer code (herdsman resolves the custom cluster by id; T7b3 fix round 1, review m-4).
constexpr ::zhc::generic::ZclAttrMap kPlugMap{ kPlugRows, sizeof(kPlugRows) / sizeof(kPlugRows[0]), 0 };
constexpr FzConverter kFzPlug = ::zhc::generic::zcl_attr_fz("3rDualPlugSpecialcluster", &kPlugMap);
constexpr ::zhc::generic::ZclWriteSpec kOverloadSpec{
    "overload_protection", 0x0060, 0x20, kThirdManu, kOnOff3, sizeof(kOnOff3) / sizeof(kOnOff3[0]) };
constexpr TzConverter kTzOverload = ::zhc::generic::binary_write_tz("3rDualPlugSpecialcluster", 0xFF03, &kOverloadSpec);
const FzConverter* const kFz_D3RSP02064Z[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzMetering,
    &::zhc::generic::kFzElectricalMeasurement,
    &kFzPlug,
    &::zhc::generic::kFzPowerOnBehavior1,
    &kFzLed,
};
const TzConverter* const kTz_D3RSP02064Z[] = {
    &::zhc::generic::kTzOnOff,
    &kTzOverload,
    &::zhc::generic::kTzPowerOnBehavior1,
    &kTzLed,
    &kTzReset,
    &kTzMeter,
    &kTzOff,
    &kTzOn,
    &kTzRise,
    &kTzDrop,
};
constexpr const char* kModels_D3RSP02064Z[] = { "3RSP02064Z", "3RSPU01080Z", "3RSPE02065Z", "3RSP0186Z", "3RSPJ0187Z" };

constexpr ReportingSpec kMeterReports_Def_D3RSP02064Z[] = {
    ZHC_METER_REPORTS_DEFAULT,
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0300, 0x21, 10, 65000, 1000),
    ZHC_METER_REPORT(0x0B04, 0x0510, 0x28, 10, 65000, 10),
};
constexpr ConfigStep kMeterSteps_Def_D3RSP02064Z[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kReadLed, sizeof(kReadLed), 0, 0x1407},
    {ConfigStepOp::Read, 1, 0xFF03, 0x00, 0, kReadPlug, sizeof(kReadPlug), 0, 0x1407},
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcFrequencyScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace


// --- auto-generated by emit_expose_bindings.py ---
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_factor", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    {"overload_protection", ExposeType::Binary, Access::StateSet, nullptr,
     "When enabled, the device will automatically turn off the relay if the power consumption exceeds the threshold.",
     nullptr, 0},
    ::zhc::generic::kExposePowerOnBehavior,
    {"led_brightness", ExposeType::Numeric, Access::StateSet, "%", "Set the brightness of LED", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"reset_total_energy", ExposeType::Enum, Access::StateSet, nullptr, "Reset the sum of consumed energy", kResetWords, 1},
    {"metering_only_mode", ExposeType::Binary, Access::StateSet, nullptr, "When enabled, the device enters metering-only mode and the relay is forced to stay ON.", nullptr, 0},
    {"countdown_to_turn_off", ExposeType::Numeric, Access::StateSet, "s", "(ON-OFF)", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"countdown_to_turn_on", ExposeType::Numeric, Access::StateSet, "s", "(OFF-ON)", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"power_rise_threshold", ExposeType::Numeric, Access::StateSet, "w", "Reports sudden power changes. Power rise and fall alerts can be enabled separately. Threshold adjustable.", nullptr, 0, ExposeCategory::State, 1, 3200, 0},
    {"power_drop_threshold", ExposeType::Numeric, Access::StateSet, "w", "Reports sudden power changes. Power rise and drop alerts can be enabled separately. Threshold adjustable.", nullptr, 0, ExposeCategory::State, 1, 3200, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;
// --- end auto-generated block ---


constexpr WhiteLabel kWhiteLabels_D3RSP02064Z[] = {
    {"Third Reality","3RSPU01080Z"},
    {"Third Reality","3RSPE02065Z"},
    {"Third Reality","3RSP0186Z"},
    {"Third Reality","3RSPJ0187Z"},
};
extern const PreparedDefinition kDef_D3RSP02064Z{
    .zigbee_models=kModels_D3RSP02064Z, .zigbee_models_count=sizeof(kModels_D3RSP02064Z)/sizeof(kModels_D3RSP02064Z[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="3RSP02064Z", .vendor="ThirdReality",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_D3RSP02064Z, .white_labels_count=sizeof(kWhiteLabels_D3RSP02064Z)/sizeof(kWhiteLabels_D3RSP02064Z[0]),
    .from_zigbee=kFz_D3RSP02064Z, .from_zigbee_count=sizeof(kFz_D3RSP02064Z)/sizeof(kFz_D3RSP02064Z[0]),
    .to_zigbee=kTz_D3RSP02064Z, .to_zigbee_count=sizeof(kTz_D3RSP02064Z)/sizeof(kTz_D3RSP02064Z[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_D3RSP02064Z,
.reports_count=sizeof(kMeterReports_Def_D3RSP02064Z)/sizeof(kMeterReports_Def_D3RSP02064Z[0]),
.config_steps=kMeterSteps_Def_D3RSP02064Z,
.config_steps_count=sizeof(kMeterSteps_Def_D3RSP02064Z)/sizeof(kMeterSteps_Def_D3RSP02064Z[0]),
};

}  // namespace zhc::devices::third_reality
