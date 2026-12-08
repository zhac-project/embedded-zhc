// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Shelly SBHT-103C — BLU H&T display Zigbee.
// T6b-shelly: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster); W6-T6b: + the light-level bind / reporting / read
// (z2m's configure dump; the run's mock lacked the custom cluster).
// z2m-source: shelly.ts #SBHT-103C.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::shelly {
extern const FzConverter kFzShellyLightLevel;        // She_SBDW.cpp (shellyLightLevel 0xFC21)
extern const TzConverter kTzShellyDarkThreshold;
extern const TzConverter kTzShellyBrightThreshold;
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

constexpr const char* kV_light_level[] = { "dark", "twilight", "bright" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &kFzShellyLightLevel,
};
const TzConverter* const kTz[] = {
    &kTzShellyDarkThreshold,
    &kTzShellyBrightThreshold,
};
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0, ExposeCategory::State},
    {"light_level", ExposeType::Enum, Access::State, nullptr, "Coarse light level", kV_light_level, sizeof(kV_light_level) / sizeof(kV_light_level[0]), ExposeCategory::State},
    {"dark_threshold", ExposeType::Numeric, Access::StateSet, "lx", "Lux threshold below which light level is dark", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"bright_threshold", ExposeType::Numeric, Access::StateSet, "lx", "Lux threshold above which light level is bright", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0xFC21} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0x0000},
    {1, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0x0000},
    {1, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0x0000},
    {1, 0xFC21, 0x0000, 0x20, 60, 900, 0, 0x1490},   // light_level (shellyLightLevel, code 0x1490)
};
constexpr std::uint8_t kRead0[] = { 0x21, 0x00 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0402, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0405, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFC21, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x1490},
};
constexpr FingerprintPair kFp[] = { {"BLU H&T Display ZB", "Shelly"} };   // z2m fingerprint (no zigbeeModel)

}  // namespace

extern const PreparedDefinition kDef_SBHT_103C{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBHT-103C", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::shelly
