// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: TS0505B colour lights z2m gives their own definition by fingerprint (W3-T3; before, they fell to the
// bare TS0505B / neutered stubs):
//   TS0505B_2            _TZ3210_it1u8ahz, _TZB210_azjhlyvy (MiBoxer FUTC04ZR)
//                        tuyaLight({colorTemp [153, 500], color {modes [hs], applyRedFix}})
//   TS0505B_3            _TZB210_gj0ccsar (QA QADZC5), _TZ3210_jaap6jeb (LEDEPLY SG45-E26)
//                        m.light({colorTemp [153, 500], color {modes [hs], applyRedFix, enhancedHue false}})
//   CK-BL702-AL-01_1     _TZ3210_bfwvfyx1 (eWeLink) m.light({colorTemp [25, 1000] startup, effect, powerOnBehavior,
//                        moveToLevelWithOnOffDisable, color {modes [hs, xy], enhancedHue false}}) + tuya do_not_disturb
//   GKZ-LB431RGBCW-E26   _TZ3210_cnicaghm (Hejhome) tuyaLight({colorTemp [153, 500], color: true}), meta applyRedFix,
//                        m.poll genBasic appVersion every 120 s (the firmware leaves the network without it)
//   (W6-T7c2, were state / battery / voltage stubs in generated/:)
//   CK-BL702-AL-01       zigbeeModel CK-BL702-AL-01(7009_*) tuyaLight({colorTemp [142, 500], color: true}) +
//                        tz/fz.power_on_behavior, meta moveToLevelWithOnOffDisable
//   (Lidl HG08633 / 14153806L, the same tuyaLight: lidl/generated/Lid_HG08633.cpp, Lid_D14153806L.cpp)
// tuyaLight = m.light without power_on_behavior / color_temp_startup, + tuya.fz.brightness (genLevelCtrl 0xF000),
// do_not_disturb, color_power_on_behavior (with colour); applyRedFix on by default. color_mode as z2m's
// fz.color_colortemp publishes it (no z2m expose; the hub shows it). Configure as z2m (configureReporting
// false): no binds, no reporting; light.ts configure reads colorCapabilities and colorTempPhysicalMin / Max.
// Not ported: the colorCapabilities cache write (z2m host bookkeeping), power source "when unknown".
// z2m-source: tuya.ts #TS0505B_2, #TS0505B_3, #CK-BL702-AL-01_1, #GKZ-LB431RGBCW-E26, #CK-BL702-AL-01
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/poll.hpp"
namespace zhc::devices::tuya {
namespace {
using namespace ::zhc::generic;
constexpr const char* kModels[] = { "TS0505B" };
constexpr const char* kEffects[] = {
    "blink", "breathe", "okay", "channel_change", "finish_effect", "stop_effect", "colorloop", "stop_colorloop" };
constexpr const char* kColorPowerOn[] = { "initial", "previous", "customized" };
constexpr std::uint8_t kModeCount = sizeof(kColorModes) / sizeof(kColorModes[0]);
#define ROW_STATE {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define ROW_BRIGHTNESS {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
    ExposeCategory::State, 0, 254, 1}
#define ROW_CT(lo, hi) {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, \
    ExposeCategory::State, lo, hi, 1}
#define ROW_CTS(lo, hi) {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired", \
    "Color temperature after cold power on of this light", nullptr, 0, ExposeCategory::Config, lo, hi, 1}
#define ROWS_HS {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define ROWS_XY {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0}
#define ROW_MODE {"color_mode", ExposeType::Enum, Access::State, nullptr, nullptr, kColorModes, kModeCount}
#define ROW_EFFECT {"effect", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", \
    kEffects, sizeof(kEffects) / sizeof(kEffects[0])}
#define ROW_DND {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0, \
    ExposeCategory::Config}
#define ROW_CPOB {"color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state", \
    kColorPowerOn, sizeof(kColorPowerOn) / sizeof(kColorPowerOn[0]), ExposeCategory::Config}

// tuyaLight with colour: on/off, brightness (+ tuya 0xF000), colour temperature, colour (red fix), effects,
// do_not_disturb, color_power_on_behavior.
const FzConverter* const kFzTuyaLight[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTzTuyaLight[] = {
    &kTzOnOff, &kTzBrightness, &kTzColorTemp, &kTzColorRedFix, &kTzEffect, &kTzEffectColorLoop,
    &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };

// ── TS0505B_2 ──
constexpr const char* kManus2[] = { "_TZ3210_it1u8ahz", "_TZB210_azjhlyvy" };
constexpr Expose kExposes2[] = {
    ROW_STATE, ROW_BRIGHTNESS, ROW_CT(153, 500), ROWS_HS, ROW_MODE, ROW_EFFECT, ROW_DND, ROW_CPOB };
constexpr WhiteLabel kWhiteLabels2[] = { {"MiBoxer", "FUTC04ZR"} };

// ── TS0505B_3 (m.light: power_on_behavior, color_temp_startup; no Tuya extras) ──
constexpr const char* kManus3[] = { "_TZB210_gj0ccsar", "_TZ3210_jaap6jeb" };
constexpr Expose kExposes3[] = {
    ROW_STATE, ROW_BRIGHTNESS, ROW_CT(153, 500), ROW_CTS(153, 500), ROWS_HS, ROW_MODE, ROW_EFFECT,
    kExposePowerOnBehavior };
constexpr WhiteLabel kWhiteLabels3[] = { {"QA", "QADZC5"}, {"LEDEPLY", "SG45-E26"} };
const FzConverter* const kFz3[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &kFzColorTempStartup, &kFzPowerOnBehavior1 };
const TzConverter* const kTz3[] = {
    &kTzOnOff, &kTzBrightness, &kTzColorTemp, &kTzColorRedFix, &kTzColorTempStartup, &kTzPowerOnBehavior1,
    &kTzEffect, &kTzEffectColorLoop };

// ── CK-BL702-AL-01_1 (toZigbee [tuya do_not_disturb] first, then m.light's; brightness as moveToLevel) ──
constexpr const char* kManusCk[] = { "_TZ3210_bfwvfyx1" };
constexpr Expose kExposesCk[] = {
    ROW_DND, ROW_STATE, ROW_BRIGHTNESS, ROW_CT(25, 1000), ROW_CTS(25, 1000), ROWS_HS, ROWS_XY, ROW_MODE, ROW_EFFECT,
    kExposePowerOnBehavior };
const TzConverter* const kTzCk[] = {
    &::zhc::tuya::kTzTuyaDoNotDisturb, &kTzOnOff, &kTzBrightnessMoveToLevel, &kTzColorTemp, &kTzColor,
    &kTzColorTempStartup, &kTzPowerOnBehavior1, &kTzEffect, &kTzEffectColorLoop };

// ── GKZ-LB431RGBCW-E26 (xy) ──
constexpr const char* kManusGkz[] = { "_TZ3210_cnicaghm" };
constexpr Expose kExposesGkz[] = {
    ROW_STATE, ROW_BRIGHTNESS, ROW_CT(153, 500), ROWS_XY, ROW_MODE, ROW_EFFECT, ROW_DND, ROW_CPOB };
// light.ts configure reads + m.poll keep-alive: genBasic appVersion (0x0001) every 120 s.
constexpr std::uint8_t kPollAppVersion[] = { 0x01, 0x00 };
constexpr ConfigStep kConfigGkz[] = {
    kConfigReadLightColor[0], kConfigReadLightColor[1],
    { ConfigStepOp::Read, 1, 0x0000, 0, ::zhc::kStepFlagPoll, kPollAppVersion, sizeof(kPollAppVersion), 120, 0 },
};

// ── CK-BL702-AL-01 (7009 firmwares; toZigbee [tz.power_on_behavior] first, brightness as moveToLevel) ──
constexpr const char* kModelsCk7009[] = {
    "CK-BL702-AL-01(7009_Z102LG03-1)", "CK-BL702-AL-01(7009_Z102LG04-1)", "CK-BL702-AL-01(7009_Z102LG04-2)" };
constexpr Expose kExposesCk7009[] = {
    kExposePowerOnBehavior, ROW_STATE, ROW_BRIGHTNESS, ROW_CT(142, 500), ROWS_XY, ROW_MODE, ROW_EFFECT, ROW_DND,
    ROW_CPOB };
const FzConverter* const kFzCk7009[] = {
    &kFzOnOff, &kFzBrightness, &kFzColorTemperature, &kFzColor, &::zhc::tuya::kFzTuyaBrightness, &kFzPowerOnBehavior1 };
const TzConverter* const kTzCk7009[] = {
    &kTzPowerOnBehavior1, &kTzOnOff, &kTzBrightnessMoveToLevel, &kTzColorTemp, &kTzColorRedFix, &kTzEffect,
    &kTzEffectColorLoop, &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaColorPowerOnBehavior };
#undef ROW_STATE
#undef ROW_BRIGHTNESS
#undef ROW_CT
#undef ROW_CTS
#undef ROWS_HS
#undef ROWS_XY
#undef ROW_MODE
#undef ROW_EFFECT
#undef ROW_DND
#undef ROW_CPOB
}  // namespace

extern const PreparedDefinition kDef_TS0505B_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus2, .manufacturer_names_count=sizeof(kManus2)/sizeof(kManus2[0]),
    .model="TS0505B_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes2, .exposes_count=sizeof(kExposes2)/sizeof(kExposes2[0]),
    .white_labels=kWhiteLabels2, .white_labels_count=sizeof(kWhiteLabels2)/sizeof(kWhiteLabels2[0]),
    .from_zigbee=kFzTuyaLight, .from_zigbee_count=sizeof(kFzTuyaLight)/sizeof(kFzTuyaLight[0]),
    .to_zigbee=kTzTuyaLight, .to_zigbee_count=sizeof(kTzTuyaLight)/sizeof(kTzTuyaLight[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

extern const PreparedDefinition kDef_TS0505B_3{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus3, .manufacturer_names_count=sizeof(kManus3)/sizeof(kManus3[0]),
    .model="TS0505B_3", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes3, .exposes_count=sizeof(kExposes3)/sizeof(kExposes3[0]),
    .white_labels=kWhiteLabels3, .white_labels_count=sizeof(kWhiteLabels3)/sizeof(kWhiteLabels3[0]),
    .from_zigbee=kFz3, .from_zigbee_count=sizeof(kFz3)/sizeof(kFz3[0]),
    .to_zigbee=kTz3, .to_zigbee_count=sizeof(kTz3)/sizeof(kTz3[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

extern const PreparedDefinition kDef_CK_BL702_AL_01_1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusCk, .manufacturer_names_count=sizeof(kManusCk)/sizeof(kManusCk[0]),
    .model="CK-BL702-AL-01_1", .vendor="eWeLink",
    .meta=nullptr, .exposes=kExposesCk, .exposes_count=sizeof(kExposesCk)/sizeof(kExposesCk[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz3, .from_zigbee_count=sizeof(kFz3)/sizeof(kFz3[0]),
    .to_zigbee=kTzCk, .to_zigbee_count=sizeof(kTzCk)/sizeof(kTzCk[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};

extern const PreparedDefinition kDef_GKZ_LB431RGBCW_E26{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManusGkz, .manufacturer_names_count=sizeof(kManusGkz)/sizeof(kManusGkz[0]),
    .model="GKZ-LB431RGBCW-E26", .vendor="Hejhome",
    .meta=nullptr, .exposes=kExposesGkz, .exposes_count=sizeof(kExposesGkz)/sizeof(kExposesGkz[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzTuyaLight, .from_zigbee_count=sizeof(kFzTuyaLight)/sizeof(kFzTuyaLight[0]),
    .to_zigbee=kTzTuyaLight, .to_zigbee_count=sizeof(kTzTuyaLight)/sizeof(kTzTuyaLight[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigGkz, .config_steps_count=sizeof(kConfigGkz)/sizeof(kConfigGkz[0]),
    .power_source_when_unknown=0x01,
};

extern const PreparedDefinition kDef_CK_BL702_AL_01{
    .zigbee_models=kModelsCk7009, .zigbee_models_count=sizeof(kModelsCk7009)/sizeof(kModelsCk7009[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CK-BL702-AL-01", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposesCk7009, .exposes_count=sizeof(kExposesCk7009)/sizeof(kExposesCk7009[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzCk7009, .from_zigbee_count=sizeof(kFzCk7009)/sizeof(kFzCk7009[0]),
    .to_zigbee=kTzCk7009, .to_zigbee_count=sizeof(kTzCk7009)/sizeof(kTzCk7009[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kConfigReadLightColor, .config_steps_count=kConfigReadLightColorCount,
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
