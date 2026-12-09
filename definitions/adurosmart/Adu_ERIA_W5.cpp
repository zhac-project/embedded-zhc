// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: AduroSmart ERIA lights and the 81910 5-in-1 multi contact sensor (z2m v26.139.0).
// Every id is z2m's fingerprints(modelIDs) = each modelID with manufacturerName "AduroSmart ERIA" / "ERIA" /
// "AduroSmart Eria".
// z2m:
//   tunableWhiteLight() = m.light({powerOnBehavior: false, colorTemp: {range: [153, 500]}}): state, brightness,
//     color_temp, color_temp_startup (153-500 mired), effect (identify effects); no configure binds / reports.
//     AD-DL4CT3001 (+AD-DL4CTW3001), AD-DL6CT3001 (+AD-DL6CTW3001), AD-FLMCT3001.
//   colorLight() = the same with color: {modes: ["xy", "hs"]} (not enhanced): + colour (color_x / color_y / hue /
//     saturation), effect + colorloop / stop_colorloop. AD-DL4RGBW3001, AD-DL6RGBW3001,
//     "Extended Color WS Strip V1.0", AD-GU10RGB3001 (+AD-GU10RGBW3001).
//   81910 (CSW_81909) = adurosmart.extend.multiContactSensor(): accelerometer (custom cluster
//     accelerometerMeasurement 0xFCC1, code 4653, command reportAccelerometer 0x0A -> x_axis / y_axis / z_axis =
//     round(((v >> 2) * 977) / 1000 + 0.5)); m.battery {3600, 65000, 2}; m.temperature / m.humidity {10, 3600,
//     100}; m.iasZoneAlarm contact (alarm_1); binds accelerometerMeasurement (endpoint 1) and ssIasZone.
// Deferred: the light configure read of the colour capabilities; OTA.
// z2m-source: adurosmart.ts #AD-DL4CT3001 #AD-DL6CT3001 #AD-FLMCT3001 #AD-DL4RGBW3001 #AD-DL6RGBW3001
//   #Extended Color WS Strip V1.0 #AD-GU10RGB3001 #81910 #81860
#include <cmath>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adurosmart {
namespace {
namespace g = ::zhc::generic;

// ── lights ──────────────────────────────────────────────────────────
const FzConverter* const kFzLight[] = { &g::kFzOnOff, &g::kFzBrightness, &g::kFzColor, &g::kFzColorTempStartup };
const TzConverter* const kTzCt[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzColorTemp, &g::kTzColorTempStartup, &g::kTzEffect,
    &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzColorTempMove, &g::kTzColorTempStep };
const TzConverter* const kTzColor[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzColorTemp, &g::kTzColorTempStartup, &g::kTzColor, &g::kTzEffect,
    &g::kTzEffectColorLoop, &g::kTzBrightnessMove, &g::kTzBrightnessStep, &g::kTzColorTempMove,
    &g::kTzColorTempStep, &g::kTzHueSatMove, &g::kTzHueSatStep };
constexpr const char* kColorEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
#define N(a) a, sizeof(a) / sizeof(a[0])
#define CT_LIGHT \
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, \
     0, 254, 0}, \
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, \
     153, 500, 0}, \
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
     ExposeCategory::Config, 153, 500, 0}
constexpr Expose kExpCt[] = {
    CT_LIGHT, {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, N(g::kIdentifyEffectValues)} };
constexpr Expose kExpColor[] = {
    CT_LIGHT,
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, N(kColorEffects)} };
#undef CT_LIGHT

#define ERIA(m) {m, "AduroSmart ERIA"}, {m, "ERIA"}, {m, "AduroSmart Eria"}
constexpr FingerprintPair kFpDL4CT[] = { ERIA("AD-DL4CT3001"), ERIA("AD-DL4CTW3001") };
constexpr FingerprintPair kFpDL6CT[] = { ERIA("AD-DL6CT3001"), ERIA("AD-DL6CTW3001") };
constexpr FingerprintPair kFpFLMCT[] = { ERIA("AD-FLMCT3001") };
constexpr FingerprintPair kFpDL4RGBW[] = { ERIA("AD-DL4RGBW3001") };
constexpr FingerprintPair kFpDL6RGBW[] = { ERIA("AD-DL6RGBW3001") };
constexpr FingerprintPair kFpStrip[] = { ERIA("Extended Color WS Strip V1.0") };
constexpr FingerprintPair kFpGU10[] = { ERIA("AD-GU10RGB3001"), ERIA("AD-GU10RGBW3001") };
constexpr FingerprintPair kFp81910[] = { ERIA("CSW_81909") };
#undef ERIA

// ── 81910 accelerometer ─────────────────────────────────────────────
// reportAccelerometer: three {attrEnum u16, valueType u8, value int16} records (x, y, z).
std::int32_t acceleration(std::int16_t v) {
    return static_cast<std::int32_t>(std::lround(std::floor(((v >> 2) * 977) / 1000.0 + 0.5 + 0.5)));
}
bool fz_accelerometer(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0x0A || msg.raw_body.size() < 15) return false;
    static constexpr const char* kKeys[] = { "x_axis", "y_axis", "z_axis" };
    for (std::size_t i = 0; i < 3; ++i) {
        const std::uint8_t* p = msg.raw_body.data() + i * 5 + 3;
        const auto raw = static_cast<std::int16_t>(static_cast<std::uint16_t>(p[0] | (p[1] << 8)));
        Value o{}; o.type = ValueType::Int; o.i = acceleration(raw);
        out.put(kKeys[i], o);
    }
    return true;
}
constexpr FzConverter kFzAccelerometer{
    .family = FrameFamily::Zcl, .cluster = "accelerometerMeasurement", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_accelerometer }, .user_config = nullptr };
constexpr g::IasZoneAlarmCfg kContact{ "contact", "contact", g::kIasAlarm1, true };
constexpr FzConverter kFzContact = g::ias_zone_alarm_fz(&kContact);
const FzConverter* const kFz81910[] = {
    &kFzAccelerometer, &g::kFzBattery, &g::kFzTemperature, &g::kFzHumidity, &kFzContact };
#define DEG "\xC2\xB0""C"
constexpr Expose kExp81910[] = {
    {"x_axis", ExposeType::Numeric, Access::State, nullptr, "X-axis acceleration", nullptr, 0},
    {"y_axis", ExposeType::Numeric, Access::State, nullptr, "Y-axis acceleration", nullptr, 0},
    {"z_axis", ExposeType::Numeric, Access::State, nullptr, "Z-axis acceleration", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, DEG, "Measured temperature value", nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0},
    {"contact", ExposeType::Binary, Access::State, nullptr,
     "Indicates if the contact is closed (= true) or open (= false)", nullptr, 0},
};
#undef DEG
#undef N
constexpr BindingSpec kBind81910[] = { {1, 0xFCC1}, {0, 0x0001}, {0, 0x0402}, {0, 0x0405}, {0, 0x0500} };
constexpr ReportingSpec kRep81910[] = {
    {0, 0x0001, 0x0021, 0x20, 3600, 65000, 2, 0},
    {0, 0x0402, 0x0000, 0x29, 10, 3600, 100, 0},
    {0, 0x0405, 0x0000, 0x21, 10, 3600, 100, 0},
};

// ── 81860 ERIA Dimmable Plug (US) ───────────────────────────────────
// dimmableLight() = m.light({powerOnBehavior: false}) + adurosmart.extend.onOffReporting() (bind genOnOff on
// endpoint 1, report onOff {0, 300, 1}). z2m gives 81855 the "AduroSmart ERIA" / "AduroSmart Eria" ids only.
const FzConverter* const kFz81860[] = { &g::kFzOnOff, &g::kFzBrightness };
const TzConverter* const kTz81860[] = {
    &g::kTzOnOff, &g::kTzBrightness, &g::kTzEffect, &g::kTzBrightnessMove, &g::kTzBrightnessStep };
constexpr Expose kExp81860[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State,
     0, 254, 0},
    {"effect", ExposeType::Enum, Access::Set, nullptr, nullptr, g::kIdentifyEffectValues,
     sizeof(g::kIdentifyEffectValues) / sizeof(g::kIdentifyEffectValues[0])} };
constexpr FingerprintPair kFp81860[] = { {"BDP3001", "ERIA"}, {"BDP3", "ERIA"} };
static constexpr const auto& kBind81860 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kRep81860 = ::zhc::shared_tables::kTbl_ReportingSpec_780289124023;
}  // namespace

#define CNT(a) sizeof(a) / sizeof(a[0])
#define ADU_LIGHT(var, mdl, fp, exp, tz)                                                                    \
    extern const PreparedDefinition var{                                                                   \
        .zigbee_models = nullptr, .zigbee_models_count = 0, .manufacturer_name_prefix = nullptr,           \
        .manufacturer_names = nullptr, .manufacturer_names_count = 0, .model = mdl, .vendor = "AduroSmart", \
        .meta = nullptr, .exposes = exp, .exposes_count = CNT(exp), .white_labels = nullptr,               \
        .white_labels_count = 0, .from_zigbee = kFzLight, .from_zigbee_count = CNT(kFzLight),              \
        .to_zigbee = tz, .to_zigbee_count = CNT(tz), .configure = nullptr, .on_event = nullptr,           \
        .fingerprints = fp, .fingerprints_count = CNT(fp), };
ADU_LIGHT(kDef_AD_DL4CT3001, "AD-DL4CT3001", kFpDL4CT, kExpCt, kTzCt)
ADU_LIGHT(kDef_AD_DL6CT3001, "AD-DL6CT3001", kFpDL6CT, kExpCt, kTzCt)
ADU_LIGHT(kDef_AD_FLMCT3001, "AD-FLMCT3001", kFpFLMCT, kExpCt, kTzCt)
ADU_LIGHT(kDef_AD_DL4RGBW3001, "AD-DL4RGBW3001", kFpDL4RGBW, kExpColor, kTzColor)
ADU_LIGHT(kDef_AD_DL6RGBW3001, "AD-DL6RGBW3001", kFpDL6RGBW, kExpColor, kTzColor)
ADU_LIGHT(kDef_Extended_Color_WS_Strip_V1_0, "Extended Color WS Strip V1.0", kFpStrip, kExpColor, kTzColor)
ADU_LIGHT(kDef_AD_GU10RGB3001, "AD-GU10RGB3001", kFpGU10, kExpColor, kTzColor)
#undef ADU_LIGHT

extern const PreparedDefinition kDef_D81910{
    .zigbee_models = nullptr, .zigbee_models_count = 0, .manufacturer_name_prefix = nullptr,
    .manufacturer_names = nullptr, .manufacturer_names_count = 0, .model = "81910", .vendor = "AduroSmart",
    .meta = nullptr, .exposes = kExp81910, .exposes_count = CNT(kExp81910), .white_labels = nullptr,
    .white_labels_count = 0, .from_zigbee = kFz81910, .from_zigbee_count = CNT(kFz81910),
    .to_zigbee = nullptr, .to_zigbee_count = 0, .configure = nullptr, .on_event = nullptr,
    .bindings = kBind81910, .bindings_count = CNT(kBind81910), .reports = kRep81910, .reports_count = CNT(kRep81910),
    .fingerprints = kFp81910, .fingerprints_count = CNT(kFp81910),
};

extern const PreparedDefinition kDef_D81860{
    .zigbee_models = nullptr, .zigbee_models_count = 0, .manufacturer_name_prefix = nullptr,
    .manufacturer_names = nullptr, .manufacturer_names_count = 0, .model = "81860", .vendor = "AduroSmart",
    .meta = nullptr, .exposes = kExp81860, .exposes_count = CNT(kExp81860), .white_labels = nullptr,
    .white_labels_count = 0, .from_zigbee = kFz81860, .from_zigbee_count = CNT(kFz81860),
    .to_zigbee = kTz81860, .to_zigbee_count = CNT(kTz81860), .configure = nullptr, .on_event = nullptr,
    .bindings = kBind81860, .bindings_count = CNT(kBind81860), .reports = kRep81860, .reports_count = CNT(kRep81860),
    .fingerprints = kFp81860, .fingerprints_count = CNT(kFp81860),
};
#undef CNT

}  // namespace zhc::devices::adurosmart
