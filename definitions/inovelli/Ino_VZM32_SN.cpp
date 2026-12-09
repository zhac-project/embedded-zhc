// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Inovelli VZM32-SN — uses shared inovelli converters.
// mmWave Zigbee Dimmer
// W6-T7b4: led_effect / individual_led_effect / notificationComplete / energy_reset.
// z2m-source: inovelli.ts #VZM32-SN.
// W6-T6b: z2m's parameter set (manuSpecificInovelli + MMWave) merged from the z2m run.
// Graduated from generated/ to wire the scene/button-tap `action`
// decoder (z2m `supportsButtonTaps: true`): manuSpec raw frame on
// endpoint 2 → action `<button>_<click>`.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/inovelli/_shared.hpp"

namespace zhc::devices::inovelli {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPinRows_VZM32_SN[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeterPins_VZM32_SN{kMeterPinRows_VZM32_SN, sizeof(kMeterPinRows_VZM32_SN) / sizeof(kMeterPinRows_VZM32_SN[0])};
constexpr FzConverter kFzMeteringPinned_VZM32_SN = ::zhc::generic::metering_fz(&kMeterPins_VZM32_SN);
constexpr FzConverter kFzElectricalPinned_VZM32_SN = ::zhc::generic::electrical_measurement_fz(&kMeterPins_VZM32_SN);   // cluster "both" (W6-T3b)
// W6-T6b: every manuSpecificInovelli / MMWave parameter z2m exposes, from z2m's run (w6t5b gen_full rows:
// decode lookup / divisor, write type / lookup / code 0x122F, herdsman-type range refusal).
using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;
constexpr ZclWriteLookup kLk_0[] = { {"No", 0}, {"Yes", 1} };
constexpr ZclWriteLookup kLk_1[] = { {"Yes", 1}, {"No", 0} };
constexpr ZclWriteLookup kLk_2[] = { {"Stay Off", 0}, {"1 Second", 1}, {"2 Seconds", 2}, {"3 Seconds", 3}, {"4 Seconds", 4}, {"5 Seconds", 5}, {"6 Seconds", 6}, {"7 Seconds", 7}, {"8 Seconds", 8}, {"9 Seconds", 9}, {"10 Seconds", 10} };
constexpr ZclWriteLookup kLk_3[] = { {"Stay Off", 0}, {"1 Second", 1}, {"2 Seconds", 2}, {"3 Seconds", 3}, {"4 Seconds", 4}, {"5 Seconds", 5}, {"6 Seconds", 6}, {"7 Seconds", 7}, {"8 Seconds", 8}, {"9 Seconds", 9}, {"10 Seconds", 10}, {"Stay On", 11} };
constexpr ZclWriteLookup kLk_4[] = { {"Single Pole", 0}, {"Aux Switch", 1} };
constexpr ZclWriteLookup kLk_6[] = { {"No Alert", 0}, {"Overheated", 1} };
constexpr ZclWriteLookup kLk_7[] = { {"0ms", 0}, {"100ms", 1}, {"200ms", 2}, {"300ms", 3}, {"400ms", 4}, {"500ms", 5}, {"600ms", 6}, {"700ms", 7}, {"800ms", 8}, {"900ms", 9} };
constexpr ZclWriteLookup kLk_9[] = { {"Disabled", 0}, {"Smart Bulb Mode", 1} };
constexpr ZclWriteLookup kLk_11[] = { {"Disabled", 0}, {"Enabled", 1} };
constexpr ZclWriteLookup kLk_15[] = { {"Old Behavior", 0}, {"New Behavior", 1}, {"Down Always Off", 2} };
constexpr ZclWriteLookup kLk_17[] = { {"Disabled", 0}, {"Multi Tap", 1}, {"Cycle", 2}, {"Toggle", 3} };
constexpr ZclWriteLookup kLk_26[] = { {"All", 0}, {"One", 1} };
constexpr ZclWriteLookup kLk_32[] = { {"Enabled (Default)", 0}, {"Disabled", 1} };
constexpr ZclWriteLookup kLk_34[] = { {"Non Neutral", 0}, {"Neutral", 1} };
constexpr ZclWriteLookup kLk_35[] = { {"Dimmer", 0}, {"On/Off", 1} };
constexpr ZclWriteLookup kLk_37[] = { {"Gen3 method (VZM-style)", 0}, {"Gen2 method (LZW-style)", 1} };
constexpr ZclWriteLookup kLk_39[] = { {"Disabled (default)", 0}, {"Enabled", 1} };
constexpr ZclWriteLookup kLk_41[] = { {"Leading edge", 0}, {"Trailing edge", 1} };
constexpr ZclWriteLookup kLk_42[] = { {"Zigbee (259)", 0}, {"mmWave (260)", 1}, {"Alternating (259 & 260) (default)", 2} };
constexpr ZclWriteLookup kLk_44[] = { {"Disabled", 0}, {"Occupancy (default)", 1}, {"Vacancy", 2}, {"Wasteful Occupancy", 3}, {"Mirrored Occupancy", 4}, {"Mirrored Vacancy", 5}, {"Mirrored Wasteful Occupancy", 6} };
constexpr ZclWriteLookup kLk_46[] = { {"Custom", 0}, {"Small", 1}, {"Medium", 2}, {"Large", 3} };
constexpr ZclWriteLookup kLk_48[] = { {"Low", 0}, {"Medium", 1}, {"High (default)", 2} };
constexpr ZclWriteLookup kLk_50[] = { {"Slow (5s)", 0}, {"Medium (1s)", 1}, {"Fast (0.2s, default)", 2} };
constexpr ZclWriteLookup kLk_52[] = { {"Disable (default)", 0}, {"Enable", 1} };
constexpr const char* kV_invertSwitch[] = { "Yes", "No" };
constexpr const char* kV_loadLevelIndicatorTimeout[] = { "Stay Off", "1 Second", "2 Seconds", "3 Seconds", "4 Seconds", "5 Seconds", "6 Seconds", "7 Seconds", "8 Seconds", "9 Seconds", "10 Seconds", "Stay On" };
constexpr const char* kV_switchType[] = { "Single Pole", "Aux Switch" };
constexpr const char* kV_overheat[] = { "No Alert", "Overheated" };
constexpr const char* kV_buttonDelay[] = { "0ms", "100ms", "200ms", "300ms", "400ms", "500ms", "600ms", "700ms", "800ms", "900ms" };
constexpr const char* kV_smartBulbMode[] = { "Disabled", "Smart Bulb Mode" };
constexpr const char* kV_doubleTapUpToParam55[] = { "Disabled", "Enabled" };
constexpr const char* kV_doubleTapDownToParam56[] = { "Disabled", "Enabled" };
constexpr const char* kV_singleTapBehavior[] = { "Old Behavior", "New Behavior", "Down Always Off" };
constexpr const char* kV_fanControlMode[] = { "Disabled", "Multi Tap", "Cycle", "Toggle" };
constexpr const char* kV_auxSwitchUniqueScenes[] = { "Disabled", "Enabled" };
constexpr const char* kV_bindingOffToOnSyncLevel[] = { "Disabled", "Enabled" };
constexpr const char* kV_localProtection[] = { "Disabled", "Enabled" };
constexpr const char* kV_remoteProtection[] = { "Disabled", "Enabled" };
constexpr const char* kV_onOffLedMode[] = { "All", "One" };
constexpr const char* kV_firmwareUpdateInProgressIndicator[] = { "Disabled", "Enabled" };
constexpr const char* kV_fanTimerMode[] = { "Disabled", "Enabled" };
constexpr const char* kV_doubleTapClearNotifications[] = { "Enabled (Default)", "Disabled" };
constexpr const char* kV_powerType[] = { "Non Neutral", "Neutral" };
constexpr const char* kV_outputMode[] = { "Dimmer", "On/Off" };
constexpr const char* kV_ledBarScaling[] = { "Gen3 method (VZM-style)", "Gen2 method (LZW-style)" };
constexpr const char* kV_higherOutputInNonNeutral[] = { "Disabled (default)", "Enabled" };
constexpr const char* kV_dimmingMode[] = { "Leading edge", "Trailing edge" };
constexpr const char* kV_otaImageType[] = { "Zigbee (259)", "mmWave (260)", "Alternating (259 & 260) (default)" };
constexpr const char* kV_mmwaveControlWiredDevice[] = { "Disabled", "Occupancy (default)", "Vacancy", "Wasteful Occupancy", "Mirrored Occupancy", "Mirrored Vacancy", "Mirrored Wasteful Occupancy" };
constexpr const char* kV_mmWaveRoomSizePreset[] = { "Custom", "Small", "Medium", "Large" };
constexpr const char* kV_mmWaveDetectSensitivity[] = { "Low", "Medium", "High (default)" };
constexpr const char* kV_mmWaveDetectTrigger[] = { "Slow (5s)", "Medium (1s)", "Fast (0.2s, default)" };
constexpr const char* kV_mmWaveTargetInfoReport[] = { "Disable (default)", "Enable" };
constexpr ZclAttrRow kRows0[] = { {0x0001, "dimmingSpeedUpRemote"}, {0x0002, "dimmingSpeedUpLocal"}, {0x0003, "rampRateOffToOnRemote"}, {0x0004, "rampRateOffToOnLocal"}, {0x0005, "dimmingSpeedDownRemote"}, {0x0006, "dimmingSpeedDownLocal"}, {0x0007, "rampRateOnToOffRemote"}, {0x0008, "rampRateOnToOffLocal"}, {0x000B, "invertSwitch", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x000C, "autoTimerOff"}, {0x000D, "defaultLevelLocal"}, {0x000E, "defaultLevelRemote"}, {0x000F, "stateAfterPowerRestored"}, {0x0011, "loadLevelIndicatorTimeout", 1, kLk_2, sizeof(kLk_2) / sizeof(kLk_2[0])}, {0x0016, "switchType", 1, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0])}, {0x0020, "internalTemperature"}, {0x0021, "overheat", 1, kLk_6, sizeof(kLk_6) / sizeof(kLk_6[0])}, {0x0032, "buttonDelay", 1, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0])}, {0x0033, "deviceBindNumber"}, {0x0034, "smartBulbMode", 1, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0])}, {0x0035, "doubleTapUpToParam55", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0036, "doubleTapDownToParam56", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0037, "brightnessLevelForDoubleTapUp"}, {0x0038, "brightnessLevelForDoubleTapDown"}, {0x005F, "ledColorWhenOn"}, {0x0060, "ledColorWhenOff"}, {0x0061, "ledIntensityWhenOn"}, {0x0062, "ledIntensityWhenOff"}, {0x0078, "singleTapBehavior", 1, kLk_15, sizeof(kLk_15) / sizeof(kLk_15[0])}, {0x0082, "fanControlMode", 1, kLk_17, sizeof(kLk_17) / sizeof(kLk_17[0])}, {0x0083, "lowLevelForFanControlMode"}, {0x0084, "mediumLevelForFanControlMode"}, {0x0085, "highLevelForFanControlMode"}, {0x0086, "ledColorForFanControlMode"}, {0x007B, "auxSwitchUniqueScenes", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x007D, "bindingOffToOnSyncLevel", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0100, "localProtection", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0101, "remoteProtection", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0103, "onOffLedMode", 1, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0])}, {0x0104, "firmwareUpdateInProgressIndicator", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x003C, "defaultLed1ColorWhenOn"}, {0x003D, "defaultLed1ColorWhenOff"}, {0x003E, "defaultLed1IntensityWhenOn"}, {0x003F, "defaultLed1IntensityWhenOff"}, {0x0041, "defaultLed2ColorWhenOn"}, {0x0042, "defaultLed2ColorWhenOff"}, {0x0043, "defaultLed2IntensityWhenOn"}, {0x0044, "defaultLed2IntensityWhenOff"}, {0x0046, "defaultLed3ColorWhenOn"}, {0x0047, "defaultLed3ColorWhenOff"}, {0x0048, "defaultLed3IntensityWhenOn"}, {0x0049, "defaultLed3IntensityWhenOff"}, {0x004B, "defaultLed4ColorWhenOn"}, {0x004C, "defaultLed4ColorWhenOff"}, {0x004D, "defaultLed4IntensityWhenOn"}, {0x004E, "defaultLed4IntensityWhenOff"}, {0x0050, "defaultLed5ColorWhenOn"}, {0x0051, "defaultLed5ColorWhenOff"}, {0x0052, "defaultLed5IntensityWhenOn"}, {0x0053, "defaultLed5IntensityWhenOff"}, {0x0055, "defaultLed6ColorWhenOn"}, {0x0056, "defaultLed6ColorWhenOff"}, {0x0057, "defaultLed6IntensityWhenOn"}, {0x0058, "defaultLed6IntensityWhenOff"}, {0x005A, "defaultLed7ColorWhenOn"}, {0x005B, "defaultLed7ColorWhenOff"}, {0x005C, "defaultLed7IntensityWhenOn"}, {0x005D, "defaultLed7IntensityWhenOff"}, {0x0079, "fanTimerMode", 1, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0])}, {0x0106, "doubleTapClearNotifications", 1, kLk_32, sizeof(kLk_32) / sizeof(kLk_32[0])}, {0x0107, "fanLedLevelType"}, {0x0009, "minimumLevel"}, {0x000A, "maximumLevel"}, {0x0015, "powerType", 1, kLk_34, sizeof(kLk_34) / sizeof(kLk_34[0])}, {0x0102, "outputMode", 1, kLk_35, sizeof(kLk_35) / sizeof(kLk_35[0])}, {0x0064, "ledBarScaling", 1, kLk_37, sizeof(kLk_37) / sizeof(kLk_37[0])}, {0x0012, "activePowerReports"}, {0x0013, "periodicPowerAndEnergyReports"}, {0x0014, "activeEnergyReports"}, {0x0017, "quickStartTime"}, {0x0018, "quickStartLevel"}, {0x0019, "higherOutputInNonNeutral", 1, kLk_39, sizeof(kLk_39) / sizeof(kLk_39[0])}, {0x001A, "dimmingMode", 1, kLk_41, sizeof(kLk_41) / sizeof(kLk_41[0])}, {0x0022, "otaImageType", 1, kLk_42, sizeof(kLk_42) / sizeof(kLk_42[0])}, {0x006E, "mmwaveControlWiredDevice", 1, kLk_44, sizeof(kLk_44) / sizeof(kLk_44[0])}, {0x0075, "mmWaveRoomSizePreset", 1, kLk_46, sizeof(kLk_46) / sizeof(kLk_46[0])} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x122F};
constexpr FzConverter kFzA0 = zcl_attr_fz("manuSpecificInovelli", &kMap0);
constexpr ZclAttrRow kRows1[] = { {0x0072, "mmWaveHoldTime"}, {0x0070, "mmWaveDetectSensitivity", 1, kLk_48, sizeof(kLk_48) / sizeof(kLk_48[0])}, {0x0071, "mmWaveDetectTrigger", 1, kLk_50, sizeof(kLk_50) / sizeof(kLk_50[0])}, {0x006B, "mmWaveTargetInfoReport", 1, kLk_52, sizeof(kLk_52) / sizeof(kLk_52[0])}, {0x006C, "mmWaveStayLife"}, {0x0073, "mmWaveVersion"}, {0x0065, "mmWaveHeightMin"}, {0x0066, "mmWaveHeightMax"}, {0x0067, "mmWaveWidthMin"}, {0x0068, "mmWaveWidthMax"}, {0x0069, "mmWaveDepthMin"}, {0x006A, "mmWaveDepthMax"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x122F};
constexpr FzConverter kFzA1 = zcl_attr_fz("manuSpecificInovelliMMWave", &kMap1);
constexpr ZclWriteSpec kSpec0{"dimmingSpeedUpRemote", 0x0001, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec0);
constexpr ZclWriteSpec kSpec1{"dimmingSpeedUpLocal", 0x0002, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA1 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec1);
constexpr ZclWriteSpec kSpec2{"rampRateOffToOnRemote", 0x0003, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec2);
constexpr ZclWriteSpec kSpec3{"rampRateOffToOnLocal", 0x0004, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec3);
constexpr ZclWriteSpec kSpec4{"dimmingSpeedDownRemote", 0x0005, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec4);
constexpr ZclWriteSpec kSpec5{"dimmingSpeedDownLocal", 0x0006, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec5);
constexpr ZclWriteSpec kSpec6{"rampRateOnToOffRemote", 0x0007, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec6);
constexpr ZclWriteSpec kSpec7{"rampRateOnToOffLocal", 0x0008, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA7 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec7);
constexpr ZclWriteSpec kSpec8{"invertSwitch", 0x000B, 0x10, 0x122F, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA8 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec8);
constexpr ZclWriteSpec kSpec9{"autoTimerOff", 0x000C, 0x21, 0x122F, nullptr, 0};
constexpr TzConverter kTzA9 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec9);
constexpr ZclWriteSpec kSpec10{"defaultLevelLocal", 0x000D, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA10 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec10);
constexpr ZclWriteSpec kSpec11{"defaultLevelRemote", 0x000E, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA11 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec11);
constexpr ZclWriteSpec kSpec12{"stateAfterPowerRestored", 0x000F, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA12 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec12);
constexpr ZclWriteSpec kSpec13{"loadLevelIndicatorTimeout", 0x0011, 0x20, 0x122F, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA13 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec13);
constexpr ZclWriteSpec kSpec14{"switchType", 0x0016, 0x20, 0x122F, kLk_4, sizeof(kLk_4) / sizeof(kLk_4[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA14 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec14);
constexpr ZclWriteSpec kSpec15{"buttonDelay", 0x0032, 0x20, 0x122F, kLk_7, sizeof(kLk_7) / sizeof(kLk_7[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA15 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec15);
constexpr ZclWriteSpec kSpec16{"smartBulbMode", 0x0034, 0x10, 0x122F, kLk_9, sizeof(kLk_9) / sizeof(kLk_9[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA16 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec16);
constexpr ZclWriteSpec kSpec17{"doubleTapUpToParam55", 0x0035, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA17 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec17);
constexpr ZclWriteSpec kSpec18{"doubleTapDownToParam56", 0x0036, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA18 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec18);
constexpr ZclWriteSpec kSpec19{"brightnessLevelForDoubleTapUp", 0x0037, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA19 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec19);
constexpr ZclWriteSpec kSpec20{"brightnessLevelForDoubleTapDown", 0x0038, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA20 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec20);
constexpr ZclWriteSpec kSpec21{"ledColorWhenOn", 0x005F, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA21 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec21);
constexpr ZclWriteSpec kSpec22{"ledColorWhenOff", 0x0060, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA22 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec22);
constexpr ZclWriteSpec kSpec23{"ledIntensityWhenOn", 0x0061, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA23 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec23);
constexpr ZclWriteSpec kSpec24{"ledIntensityWhenOff", 0x0062, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA24 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec24);
constexpr ZclWriteSpec kSpec25{"singleTapBehavior", 0x0078, 0x20, 0x122F, kLk_15, sizeof(kLk_15) / sizeof(kLk_15[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA25 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec25);
constexpr ZclWriteSpec kSpec26{"fanControlMode", 0x0082, 0x20, 0x122F, kLk_17, sizeof(kLk_17) / sizeof(kLk_17[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA26 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec26);
constexpr ZclWriteSpec kSpec27{"lowLevelForFanControlMode", 0x0083, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA27 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec27);
constexpr ZclWriteSpec kSpec28{"mediumLevelForFanControlMode", 0x0084, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA28 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec28);
constexpr ZclWriteSpec kSpec29{"highLevelForFanControlMode", 0x0085, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA29 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec29);
constexpr ZclWriteSpec kSpec30{"ledColorForFanControlMode", 0x0086, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA30 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec30);
constexpr ZclWriteSpec kSpec31{"auxSwitchUniqueScenes", 0x007B, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA31 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec31);
constexpr ZclWriteSpec kSpec32{"bindingOffToOnSyncLevel", 0x007D, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA32 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec32);
constexpr ZclWriteSpec kSpec33{"localProtection", 0x0100, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA33 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec33);
constexpr ZclWriteSpec kSpec34{"onOffLedMode", 0x0103, 0x10, 0x122F, kLk_26, sizeof(kLk_26) / sizeof(kLk_26[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA34 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec34);
constexpr ZclWriteSpec kSpec35{"firmwareUpdateInProgressIndicator", 0x0104, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA35 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec35);
constexpr ZclWriteSpec kSpec36{"defaultLed1ColorWhenOn", 0x003C, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA36 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec36);
constexpr ZclWriteSpec kSpec37{"defaultLed1ColorWhenOff", 0x003D, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA37 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec37);
constexpr ZclWriteSpec kSpec38{"defaultLed1IntensityWhenOn", 0x003E, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA38 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec38);
constexpr ZclWriteSpec kSpec39{"defaultLed1IntensityWhenOff", 0x003F, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA39 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec39);
constexpr ZclWriteSpec kSpec40{"defaultLed2ColorWhenOn", 0x0041, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA40 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec40);
constexpr ZclWriteSpec kSpec41{"defaultLed2ColorWhenOff", 0x0042, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA41 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec41);
constexpr ZclWriteSpec kSpec42{"defaultLed2IntensityWhenOn", 0x0043, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA42 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec42);
constexpr ZclWriteSpec kSpec43{"defaultLed2IntensityWhenOff", 0x0044, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA43 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec43);
constexpr ZclWriteSpec kSpec44{"defaultLed3ColorWhenOn", 0x0046, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA44 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec44);
constexpr ZclWriteSpec kSpec45{"defaultLed3ColorWhenOff", 0x0047, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA45 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec45);
constexpr ZclWriteSpec kSpec46{"defaultLed3IntensityWhenOn", 0x0048, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA46 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec46);
constexpr ZclWriteSpec kSpec47{"defaultLed3IntensityWhenOff", 0x0049, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA47 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec47);
constexpr ZclWriteSpec kSpec48{"defaultLed4ColorWhenOn", 0x004B, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA48 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec48);
constexpr ZclWriteSpec kSpec49{"defaultLed4ColorWhenOff", 0x004C, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA49 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec49);
constexpr ZclWriteSpec kSpec50{"defaultLed4IntensityWhenOn", 0x004D, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA50 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec50);
constexpr ZclWriteSpec kSpec51{"defaultLed4IntensityWhenOff", 0x004E, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA51 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec51);
constexpr ZclWriteSpec kSpec52{"defaultLed5ColorWhenOn", 0x0050, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA52 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec52);
constexpr ZclWriteSpec kSpec53{"defaultLed5ColorWhenOff", 0x0051, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA53 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec53);
constexpr ZclWriteSpec kSpec54{"defaultLed5IntensityWhenOn", 0x0052, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA54 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec54);
constexpr ZclWriteSpec kSpec55{"defaultLed5IntensityWhenOff", 0x0053, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA55 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec55);
constexpr ZclWriteSpec kSpec56{"defaultLed6ColorWhenOn", 0x0055, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA56 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec56);
constexpr ZclWriteSpec kSpec57{"defaultLed6ColorWhenOff", 0x0056, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA57 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec57);
constexpr ZclWriteSpec kSpec58{"defaultLed6IntensityWhenOn", 0x0057, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA58 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec58);
constexpr ZclWriteSpec kSpec59{"defaultLed6IntensityWhenOff", 0x0058, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA59 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec59);
constexpr ZclWriteSpec kSpec60{"defaultLed7ColorWhenOn", 0x005A, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA60 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec60);
constexpr ZclWriteSpec kSpec61{"defaultLed7ColorWhenOff", 0x005B, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA61 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec61);
constexpr ZclWriteSpec kSpec62{"defaultLed7IntensityWhenOn", 0x005C, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA62 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec62);
constexpr ZclWriteSpec kSpec63{"defaultLed7IntensityWhenOff", 0x005D, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA63 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec63);
constexpr ZclWriteSpec kSpec64{"fanTimerMode", 0x0079, 0x10, 0x122F, kLk_11, sizeof(kLk_11) / sizeof(kLk_11[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA64 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec64);
constexpr ZclWriteSpec kSpec65{"doubleTapClearNotifications", 0x0106, 0x10, 0x122F, kLk_32, sizeof(kLk_32) / sizeof(kLk_32[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA65 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec65);
constexpr ZclWriteSpec kSpec66{"fanLedLevelType", 0x0107, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA66 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec66);
constexpr ZclWriteSpec kSpec67{"minimumLevel", 0x0009, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA67 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec67);
constexpr ZclWriteSpec kSpec68{"maximumLevel", 0x000A, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA68 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec68);
constexpr ZclWriteSpec kSpec69{"outputMode", 0x0102, 0x10, 0x122F, kLk_35, sizeof(kLk_35) / sizeof(kLk_35[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA69 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec69);
constexpr ZclWriteSpec kSpec70{"ledBarScaling", 0x0064, 0x10, 0x122F, kLk_37, sizeof(kLk_37) / sizeof(kLk_37[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA70 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec70);
constexpr ZclWriteSpec kSpec71{"activePowerReports", 0x0012, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA71 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec71);
constexpr ZclWriteSpec kSpec72{"periodicPowerAndEnergyReports", 0x0013, 0x21, 0x122F, nullptr, 0};
constexpr TzConverter kTzA72 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec72);
constexpr ZclWriteSpec kSpec73{"activeEnergyReports", 0x0014, 0x21, 0x122F, nullptr, 0};
constexpr TzConverter kTzA73 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec73);
constexpr ZclWriteSpec kSpec74{"quickStartTime", 0x0017, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA74 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec74);
constexpr ZclWriteSpec kSpec75{"quickStartLevel", 0x0018, 0x20, 0x122F, nullptr, 0};
constexpr TzConverter kTzA75 = type_range_write_tz("manuSpecificInovelli", 0xFC31, &kSpec75);
constexpr ZclWriteSpec kSpec76{"higherOutputInNonNeutral", 0x0019, 0x10, 0x122F, kLk_39, sizeof(kLk_39) / sizeof(kLk_39[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA76 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec76);
constexpr ZclWriteSpec kSpec77{"otaImageType", 0x0022, 0x20, 0x122F, kLk_42, sizeof(kLk_42) / sizeof(kLk_42[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA77 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec77);
constexpr ZclWriteSpec kSpec78{"mmwaveControlWiredDevice", 0x006E, 0x20, 0x122F, kLk_44, sizeof(kLk_44) / sizeof(kLk_44[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA78 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec78);
constexpr ZclWriteSpec kSpec79{"mmWaveRoomSizePreset", 0x0075, 0x20, 0x122F, kLk_46, sizeof(kLk_46) / sizeof(kLk_46[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA79 = zcl_write_tz("manuSpecificInovelli", 0xFC31, &kSpec79);
constexpr ZclWriteSpec kSpec80{"mmWaveHoldTime", 0x0072, 0x23, 0x122F, nullptr, 0};
constexpr TzConverter kTzA80 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec80);
constexpr ZclWriteSpec kSpec81{"mmWaveDetectSensitivity", 0x0070, 0x20, 0x122F, kLk_48, sizeof(kLk_48) / sizeof(kLk_48[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA81 = zcl_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec81);
constexpr ZclWriteSpec kSpec82{"mmWaveDetectTrigger", 0x0071, 0x20, 0x122F, kLk_50, sizeof(kLk_50) / sizeof(kLk_50[0]), ::zhc::generic::kZclWriteLabelOrZero};
constexpr TzConverter kTzA82 = zcl_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec82);
constexpr ZclWriteSpec kSpec83{"mmWaveTargetInfoReport", 0x006B, 0x20, 0x122F, kLk_52, sizeof(kLk_52) / sizeof(kLk_52[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzA83 = zcl_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec83);
constexpr ZclWriteSpec kSpec84{"mmWaveStayLife", 0x006C, 0x23, 0x122F, nullptr, 0};
constexpr TzConverter kTzA84 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec84);
constexpr ZclWriteSpec kSpec85{"mmWaveHeightMin", 0x0065, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA85 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec85);
constexpr ZclWriteSpec kSpec86{"mmWaveHeightMax", 0x0066, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA86 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec86);
constexpr ZclWriteSpec kSpec87{"mmWaveWidthMin", 0x0067, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA87 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec87);
constexpr ZclWriteSpec kSpec88{"mmWaveWidthMax", 0x0068, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA88 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec88);
constexpr ZclWriteSpec kSpec89{"mmWaveDepthMin", 0x0069, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA89 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec89);
constexpr ZclWriteSpec kSpec90{"mmWaveDepthMax", 0x006A, 0x29, 0x122F, nullptr, 0};
constexpr TzConverter kTzA90 = type_range_write_tz("manuSpecificInovelliMMWave", 0xFC32, &kSpec90);
constexpr std::uint8_t kInoRead0[] = { 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x08, 0x00, 0x0B, 0x00, 0x0C, 0x00 };
constexpr std::uint8_t kInoRead1[] = { 0x0D, 0x00, 0x0E, 0x00, 0x0F, 0x00, 0x11, 0x00, 0x16, 0x00, 0x20, 0x00, 0x21, 0x00, 0x32, 0x00, 0x33, 0x00, 0x34, 0x00 };
constexpr std::uint8_t kInoRead2[] = { 0x35, 0x00, 0x36, 0x00, 0x37, 0x00, 0x38, 0x00, 0x5F, 0x00, 0x60, 0x00, 0x61, 0x00, 0x62, 0x00, 0x78, 0x00, 0x82, 0x00 };
constexpr std::uint8_t kInoRead3[] = { 0x83, 0x00, 0x84, 0x00, 0x85, 0x00, 0x86, 0x00, 0x7B, 0x00, 0x7D, 0x00, 0x00, 0x01, 0x01, 0x01, 0x03, 0x01, 0x04, 0x01 };
constexpr std::uint8_t kInoRead4[] = { 0x3C, 0x00, 0x3D, 0x00, 0x3E, 0x00, 0x3F, 0x00, 0x41, 0x00, 0x42, 0x00, 0x43, 0x00, 0x44, 0x00, 0x46, 0x00, 0x47, 0x00 };
constexpr std::uint8_t kInoRead5[] = { 0x48, 0x00, 0x49, 0x00, 0x4B, 0x00, 0x4C, 0x00, 0x4D, 0x00, 0x4E, 0x00, 0x50, 0x00, 0x51, 0x00, 0x52, 0x00, 0x53, 0x00 };
constexpr std::uint8_t kInoRead6[] = { 0x55, 0x00, 0x56, 0x00, 0x57, 0x00, 0x58, 0x00, 0x5A, 0x00, 0x5B, 0x00, 0x5C, 0x00, 0x5D, 0x00, 0x79, 0x00, 0x06, 0x01 };
constexpr std::uint8_t kInoRead7[] = { 0x07, 0x01, 0x09, 0x00, 0x0A, 0x00, 0x15, 0x00, 0x02, 0x01, 0x64, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14, 0x00, 0x17, 0x00 };
constexpr std::uint8_t kInoRead8[] = { 0x18, 0x00, 0x19, 0x00, 0x1A, 0x00, 0x22, 0x00, 0x6E, 0x00, 0x75, 0x00 };
constexpr std::uint8_t kInoRead9[] = { 0x72, 0x00, 0x70, 0x00, 0x71, 0x00, 0x6B, 0x00, 0x6C, 0x00, 0x73, 0x00, 0x65, 0x00, 0x66, 0x00, 0x67, 0x00, 0x68, 0x00 };
constexpr std::uint8_t kInoRead10[] = { 0x69, 0x00, 0x6A, 0x00 };
constexpr std::uint8_t kInoReadB0[] = { 0x05, 0x06, 0x04, 0x06, 0x03, 0x06, 0x02, 0x06, 0x01, 0x06, 0x00, 0x06, 0x0B, 0x05, 0x08, 0x05, 0x05, 0x05 };
constexpr std::uint8_t kInoReadB1[] = { 0x00, 0x00 };
constexpr std::uint8_t kInoReadB2[] = { 0x00, 0x00 };
constexpr std::uint8_t kInoReadB3[] = { 0x00, 0x00 };
const FzConverter* const kFz_VZM32_SN[] = {
    &::zhc::generic::kFzOccupancy,
    &kFzA0,
    &kFzA1,
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &kFzElectricalPinned_VZM32_SN,
    &kFzMeteringPinned_VZM32_SN,
    &::zhc::generic::kFzIlluminance,
    &kFzInovelliSceneAction,  // z2m supportsButtonTaps → action <button>_<click>
    &kFzInoLedEffectComplete,   // W6-T7b4 notificationComplete
};
const TzConverter* const kTz_VZM32_SN[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
    &kTzA7,
    &kTzA8,
    &kTzA9,
    &kTzA10,
    &kTzA11,
    &kTzA12,
    &kTzA13,
    &kTzA14,
    &kTzA15,
    &kTzA16,
    &kTzA17,
    &kTzA18,
    &kTzA19,
    &kTzA20,
    &kTzA21,
    &kTzA22,
    &kTzA23,
    &kTzA24,
    &kTzA25,
    &kTzA26,
    &kTzA27,
    &kTzA28,
    &kTzA29,
    &kTzA30,
    &kTzA31,
    &kTzA32,
    &kTzA33,
    &kTzA34,
    &kTzA35,
    &kTzA36,
    &kTzA37,
    &kTzA38,
    &kTzA39,
    &kTzA40,
    &kTzA41,
    &kTzA42,
    &kTzA43,
    &kTzA44,
    &kTzA45,
    &kTzA46,
    &kTzA47,
    &kTzA48,
    &kTzA49,
    &kTzA50,
    &kTzA51,
    &kTzA52,
    &kTzA53,
    &kTzA54,
    &kTzA55,
    &kTzA56,
    &kTzA57,
    &kTzA58,
    &kTzA59,
    &kTzA60,
    &kTzA61,
    &kTzA62,
    &kTzA63,
    &kTzA64,
    &kTzA65,
    &kTzA66,
    &kTzA67,
    &kTzA68,
    &kTzA69,
    &kTzA70,
    &kTzA71,
    &kTzA72,
    &kTzA73,
    &kTzA74,
    &kTzA75,
    &kTzA76,
    &kTzA77,
    &kTzA78,
    &kTzA79,
    &kTzA80,
    &kTzA81,
    &kTzA82,
    &kTzA83,
    &kTzA84,
    &kTzA85,
    &kTzA86,
    &kTzA87,
    &kTzA88,
    &kTzA89,
    &kTzA90,
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    // Inovelli manuSpec writeable parameters (cluster 0xFC31, mfg 0x122f).
    &kTzInoLedEffect,
    &kTzInoIndividualLedEffect,
    &kTzInoEnergyReset,
};
constexpr const char* kModels_VZM32_SN[] = { "VZM32-SN" };

constexpr ReportingSpec kMeterReports_Def_VZM32_SN[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {0, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0x0000},
    {0, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0x0000},
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50),
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr ConfigStep kMeterSteps_Def_VZM32_SN[] = {
    {ConfigStepOp::Read, 0, 0x0B04, 0x00, ::zhc::kStepFlagEveryEndpoint, kInoReadB0, sizeof(kInoReadB0), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0702, 0x00, ::zhc::kStepFlagEveryEndpoint, kInoReadB1, sizeof(kInoReadB1), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0400, 0x00, ::zhc::kStepFlagEveryEndpoint, kInoReadB2, sizeof(kInoReadB2), 0, 0x0000},
    {ConfigStepOp::Read, 0, 0x0406, 0x00, ::zhc::kStepFlagEveryEndpoint, kInoReadB3, sizeof(kInoReadB3), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead0, sizeof(kInoRead0), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead1, sizeof(kInoRead1), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead2, sizeof(kInoRead2), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead3, sizeof(kInoRead3), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead4, sizeof(kInoRead4), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead5, sizeof(kInoRead5), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead6, sizeof(kInoRead6), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead7, sizeof(kInoRead7), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC31, 0x00, 0, kInoRead8, sizeof(kInoRead8), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC32, 0x00, 0, kInoRead9, sizeof(kInoRead9), 0, 0x122F},
    {ConfigStepOp::Read, 1, 0xFC32, 0x00, 0, kInoRead10, sizeof(kInoRead10), 0, 0x122F},
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale),
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale),
};
}  // namespace


constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    // z2m e.action(BUTTON_TAP_SEQUENCES) — scene/button taps.
    {"action", ExposeType::Enum, Access::State, nullptr, "<button>_<click>", nullptr, 0},
    // Inovelli COMMON_DIMMER + COMMON_DIMMER_ON_OFF parameter exposes.
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"dimmingSpeedUpRemote", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims up when controlled from the hub. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 25 (2.5s)", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"dimmingSpeedUpLocal", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims up when controlled at the switch. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOffToOnRemote", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns on when controlled from the hub. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOffToOnLocal", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns on when controlled at the switch. A setting of 0 turns the light immediately on. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"dimmingSpeedDownRemote", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims down when controlled from the hub. A setting of 0 turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"dimmingSpeedDownLocal", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light dims down when controlled at the switch. A setting of 0 turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with dimmingSpeedUpLocal setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOnToOffRemote", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns off when controlled from the hub. A setting of 'instant' turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with rampRateOffToOnRemote setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"rampRateOnToOffLocal", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the speed that the light turns off when controlled at the switch. A setting of 'instant' turns the light immediately off. Increasing the value slows down the transition speed. Every number represents 100ms. Default = 127 - Keep in sync with rampRateOffToOnLocal setting.", nullptr, 0, ExposeCategory::Config, 0, 127, 0},
    {"invertSwitch", ExposeType::Enum, Access::StateSet, nullptr, "Inverts the orientation of the switch. Useful when the switch is installed upside down. Essentially up becomes down and down becomes up.", kV_invertSwitch, sizeof(kV_invertSwitch) / sizeof(kV_invertSwitch[0]), ExposeCategory::Config},
    {"autoTimerOff", ExposeType::Numeric, Access::StateSet, "seconds", "Automatically turns the switch off after this many seconds. When the switch is turned on a timer is started. When the timer expires, the switch is turned off. 0 = Auto off is disabled.", nullptr, 0, ExposeCategory::Config, 0, 32767, 0},
    {"defaultLevelLocal", ExposeType::Numeric, Access::StateSet, nullptr, "Default level for the load when it is turned on at the switch. A setting of 255 means that the switch will return to the level that it was on before it was turned off.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLevelRemote", ExposeType::Numeric, Access::StateSet, nullptr, "Default level for the load when it is turned on from the hub. A setting of 255 means that the switch will return to the level that it was on before it was turned off.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"stateAfterPowerRestored", ExposeType::Numeric, Access::StateSet, nullptr, "The state the switch should return to when power is restored after power failure. 0 = off, 1-254 = level, 255 = previous.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"loadLevelIndicatorTimeout", ExposeType::Enum, Access::StateSet, nullptr, "Shows the level that the load is at for x number of seconds after the load is adjusted and then returns to the Default LED state. 0 = Stay Off, 1-10 = seconds, 11 = Stay On.", kV_loadLevelIndicatorTimeout, sizeof(kV_loadLevelIndicatorTimeout) / sizeof(kV_loadLevelIndicatorTimeout[0]), ExposeCategory::Config},
    {"switchType", ExposeType::Enum, Access::StateSet, nullptr, "Set the switch configuration.", kV_switchType, sizeof(kV_switchType) / sizeof(kV_switchType[0]), ExposeCategory::Config},
    {"internalTemperature", ExposeType::Numeric, Access::State, "°C", "The temperature measured by the temperature sensor inside the chip, in degrees Celsius", nullptr, 0, ExposeCategory::State, 0, 127, 0},
    {"overheat", ExposeType::Enum, Access::State, nullptr, "Indicates if the internal chipset is currently in an overheated state.", kV_overheat, sizeof(kV_overheat) / sizeof(kV_overheat[0]), ExposeCategory::State},
    {"buttonDelay", ExposeType::Enum, Access::StateSet, nullptr, "This will set the button press delay. 0 = no delay (Disables Button Press Events), Default = 500ms.", kV_buttonDelay, sizeof(kV_buttonDelay) / sizeof(kV_buttonDelay[0]), ExposeCategory::Config},
    {"deviceBindNumber", ExposeType::Numeric, Access::State, nullptr, "The number of devices currently bound (excluding gateways) and counts one group as two devices", nullptr, 0, ExposeCategory::State},
    {"smartBulbMode", ExposeType::Enum, Access::StateSet, nullptr, "For use with Smart Bulbs that need constant power and are controlled via commands rather than power.", kV_smartBulbMode, sizeof(kV_smartBulbMode) / sizeof(kV_smartBulbMode[0]), ExposeCategory::Config},
    {"doubleTapUpToParam55", ExposeType::Enum, Access::StateSet, nullptr, "Enable or Disable setting level to parameter 55 on double-tap UP.", kV_doubleTapUpToParam55, sizeof(kV_doubleTapUpToParam55) / sizeof(kV_doubleTapUpToParam55[0]), ExposeCategory::Config},
    {"doubleTapDownToParam56", ExposeType::Enum, Access::StateSet, nullptr, "Enable or Disable setting level to parameter 56 on double-tap DOWN.", kV_doubleTapDownToParam56, sizeof(kV_doubleTapDownToParam56) / sizeof(kV_doubleTapDownToParam56[0]), ExposeCategory::Config},
    {"brightnessLevelForDoubleTapUp", ExposeType::Numeric, Access::StateSet, nullptr, "Set this level on double-tap UP (if enabled by P53). 255 = send ON command.", nullptr, 0, ExposeCategory::Config, 2, 255, 0},
    {"brightnessLevelForDoubleTapDown", ExposeType::Numeric, Access::StateSet, nullptr, "Set this level on double-tap DOWN (if enabled by P54). 255 = send OFF command.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"ledColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Set the color of the LED Indicator when the load is on.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"ledColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Set the color of the LED Indicator when the load is off.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"ledIntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Set the intensity of the LED Indicator when the load is on.", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"ledIntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Set the intensity of the LED Indicator when the load is off.", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"singleTapBehavior", ExposeType::Enum, Access::StateSet, nullptr, "Behavior of single tapping the on or off button. Old behavior turns the switch on or off. New behavior cycles through the levels set by P131-133. Down Always Off is like the new behavior but down always turns the switch off instead of going to next lower speed.", kV_singleTapBehavior, sizeof(kV_singleTapBehavior) / sizeof(kV_singleTapBehavior[0]), ExposeCategory::Config},
    {"fanControlMode", ExposeType::Enum, Access::StateSet, nullptr, "Which mode to use when binding EP3 (config button) to another device (like a fan module).", kV_fanControlMode, sizeof(kV_fanControlMode) / sizeof(kV_fanControlMode[0]), ExposeCategory::Config},
    {"lowLevelForFanControlMode", ExposeType::Numeric, Access::StateSet, nullptr, "Level to send to device bound to EP3 when set to low.", nullptr, 0, ExposeCategory::Config, 2, 254, 0},
    {"mediumLevelForFanControlMode", ExposeType::Numeric, Access::StateSet, nullptr, "Level to send to device bound to EP3 when set to medium.", nullptr, 0, ExposeCategory::Config, 2, 254, 0},
    {"highLevelForFanControlMode", ExposeType::Numeric, Access::StateSet, nullptr, "Level to send to device bound to EP3 when set to high.", nullptr, 0, ExposeCategory::Config, 2, 254, 0},
    {"ledColorForFanControlMode", ExposeType::Numeric, Access::StateSet, nullptr, "LED color used to display fan control mode.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"auxSwitchUniqueScenes", ExposeType::Enum, Access::StateSet, nullptr, "Have unique scene numbers for scenes activated with the aux switch.", kV_auxSwitchUniqueScenes, sizeof(kV_auxSwitchUniqueScenes) / sizeof(kV_auxSwitchUniqueScenes[0]), ExposeCategory::Config},
    {"bindingOffToOnSyncLevel", ExposeType::Enum, Access::StateSet, nullptr, "Send Move_To_Level using Default Level with Off/On to bound devices.", kV_bindingOffToOnSyncLevel, sizeof(kV_bindingOffToOnSyncLevel) / sizeof(kV_bindingOffToOnSyncLevel[0]), ExposeCategory::Config},
    {"localProtection", ExposeType::Enum, Access::StateSet, nullptr, "Ability to control switch from the wall.", kV_localProtection, sizeof(kV_localProtection) / sizeof(kV_localProtection[0]), ExposeCategory::Config},
    {"remoteProtection", ExposeType::Enum, Access::State, nullptr, "Ability to control switch from the hub.", kV_remoteProtection, sizeof(kV_remoteProtection) / sizeof(kV_remoteProtection[0]), ExposeCategory::State},
    {"onOffLedMode", ExposeType::Enum, Access::StateSet, nullptr, "When the device is in On/Off mode, use full LED bar or just one LED.", kV_onOffLedMode, sizeof(kV_onOffLedMode) / sizeof(kV_onOffLedMode[0]), ExposeCategory::Config},
    {"firmwareUpdateInProgressIndicator", ExposeType::Enum, Access::StateSet, nullptr, "Display progress on LED bar during firmware update.", kV_firmwareUpdateInProgressIndicator, sizeof(kV_firmwareUpdateInProgressIndicator) / sizeof(kV_firmwareUpdateInProgressIndicator[0]), ExposeCategory::Config},
    {"defaultLed1ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed1ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed1IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed1IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed2ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed2ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed2IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed2IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed3ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed3ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed3IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed3IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed4ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed4ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed4IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed4IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed5ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed5ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed5IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed5IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed6ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed6ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed6IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed6IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed7ColorWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed7ColorWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "0-254:This is the color of the LED strip in a hex representation. 255:Synchronization with default all LED strip color parameter.", nullptr, 0, ExposeCategory::Config, 0, 255, 0},
    {"defaultLed7IntensityWhenOn", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when on. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"defaultLed7IntensityWhenOff", ExposeType::Numeric, Access::StateSet, nullptr, "Intensity of LED strip when off. 101 = Synchronized with default all LED strip intensity parameter.", nullptr, 0, ExposeCategory::Config, 0, 101, 0},
    {"fanTimerMode", ExposeType::Enum, Access::StateSet, nullptr, "Enable or disable advanced timer mode to have the switch act like a bathroom fan timer", kV_fanTimerMode, sizeof(kV_fanTimerMode) / sizeof(kV_fanTimerMode[0]), ExposeCategory::Config},
    {"doubleTapClearNotifications", ExposeType::Enum, Access::StateSet, nullptr, "Double-Tap the Config button to clear notifications.", kV_doubleTapClearNotifications, sizeof(kV_doubleTapClearNotifications) / sizeof(kV_doubleTapClearNotifications[0]), ExposeCategory::Config},
    {"fanLedLevelType", ExposeType::Numeric, Access::StateSet, nullptr, "Level display of the LED Strip", nullptr, 0, ExposeCategory::Config, 0, 10, 0},
    {"minimumLevel", ExposeType::Numeric, Access::StateSet, nullptr, "The minimum level that the dimmer allows the bulb to be dimmed to. Useful when the user has an LED bulb that does not turn on or flickers at a lower level.", nullptr, 0, ExposeCategory::Config, 1, 254, 0},
    {"maximumLevel", ExposeType::Numeric, Access::StateSet, nullptr, "The maximum level that the dimmer allows the bulb to be dimmed to.Useful when the user has an LED bulb that reaches its maximum level before the dimmer value of 99 or when the user wants to limit the maximum brightness.", nullptr, 0, ExposeCategory::Config, 2, 255, 0},
    {"powerType", ExposeType::Enum, Access::State, nullptr, "Set the power type for the device.", kV_powerType, sizeof(kV_powerType) / sizeof(kV_powerType[0]), ExposeCategory::State},
    {"outputMode", ExposeType::Enum, Access::StateSet, nullptr, "Use device as a Dimmer or an On/Off switch.", kV_outputMode, sizeof(kV_outputMode) / sizeof(kV_outputMode[0]), ExposeCategory::Config},
    {"ledBarScaling", ExposeType::Enum, Access::StateSet, nullptr, "Method used for scaling.", kV_ledBarScaling, sizeof(kV_ledBarScaling) / sizeof(kV_ledBarScaling[0]), ExposeCategory::Config},
    {"activePowerReports", ExposeType::Numeric, Access::StateSet, nullptr, "Percent power level change that will result in a new power report being sent. 0 = Disabled", nullptr, 0, ExposeCategory::Config, 0, 100, 0},
    {"periodicPowerAndEnergyReports", ExposeType::Numeric, Access::StateSet, nullptr, "Time period between consecutive power & energy reports being sent (in seconds). The timer is reset after each report is sent.", nullptr, 0, ExposeCategory::Config, 0, 32767, 0},
    {"activeEnergyReports", ExposeType::Numeric, Access::StateSet, nullptr, "Energy reports Energy level change which will result in sending a new energy report.0 = disabled, 1-32767 = 0.01kWh-327.67kWh. Default setting: 10 (0.1 kWh)", nullptr, 0, ExposeCategory::Config, 0, 32767, 0},
    {"quickStartTime", ExposeType::Numeric, Access::StateSet, nullptr, "Duration of full power output while lamp transitions from Off to On. In 60th of second. 0 = disable, 1 = 1/60s, 60 = 1s", nullptr, 0, ExposeCategory::Config, 0, 60, 0},
    {"quickStartLevel", ExposeType::Numeric, Access::StateSet, nullptr, "Level of power output during Quick Start Light time (P23).", nullptr, 0, ExposeCategory::Config, 1, 254, 0},
    {"higherOutputInNonNeutral", ExposeType::Enum, Access::StateSet, nullptr, "Increase level in non-neutral mode", kV_higherOutputInNonNeutral, sizeof(kV_higherOutputInNonNeutral) / sizeof(kV_higherOutputInNonNeutral[0]), ExposeCategory::Config},
    {"dimmingMode", ExposeType::Enum, Access::State, nullptr, "Switches the dimming mode from leading edge (default) to trailing edge. 1. Trailing Edge is only available on neutral single-pole and neutral multi-way with an aux/add-on switch (multi-way with a dumb/existing switch and non-neutral setups are not supported and will default back to Leading Edge). This parameter can only be changed at the switch.", kV_dimmingMode, sizeof(kV_dimmingMode) / sizeof(kV_dimmingMode[0]), ExposeCategory::State},
    {"otaImageType", ExposeType::Enum, Access::StateSet, nullptr, "Which endpoint should the switch advertise for OTA update (Zigbee, mmWave, or both).", kV_otaImageType, sizeof(kV_otaImageType) / sizeof(kV_otaImageType[0]), ExposeCategory::Config},
    {"mmwaveControlWiredDevice", ExposeType::Enum, Access::StateSet, nullptr, "Controls whether the wired load is automatically turned on / off by the presence detector. 0 = Disabled (manual control of the load), 1 = Occupancy (default; turn on automatically with presence; turn off automatically without presence), 2 = Vacancy (does not turn on automatically; turn off automatically without presence), 3 = Wasteful Occupancy (turn on automatically with presence; does not turn off automatically), 4 = Mirrored Occupancy (turn on automatically without presence; turn off automatically with presence), 5 = Mirrored Vacancy (turn on automatically without presence; does not turn off automatically), 6 = Mirrored Wasteful Occupancy (does not turn on automatically; turns off automatically with presence).", kV_mmwaveControlWiredDevice, sizeof(kV_mmwaveControlWiredDevice) / sizeof(kV_mmwaveControlWiredDevice[0]), ExposeCategory::Config},
    {"mmWaveRoomSizePreset", ExposeType::Enum, Access::StateSet, nullptr, "Allows selection of predefined room dimensions for mmWave sensor processing. Useful for optimizing detection zones based on installation environment. Defaults to Custom which allows for manual dimension configuration via other parameters. \nOptions: 0=Custom (User-defined), 1=Small (X: −100 to 100, Y: 0 to 200, Z: −100 to 100), 2=Medium (X: −160 to 160, Y: 0 to 280, Z: −100 to 100), 3=Large (X: −210 to 210, Y: 0 to 360, Z: −100 to 100)", kV_mmWaveRoomSizePreset, sizeof(kV_mmWaveRoomSizePreset) / sizeof(kV_mmWaveRoomSizePreset[0]), ExposeCategory::Config},
    {"mmWaveHoldTime", ExposeType::Numeric, Access::StateSet, nullptr, "This changes the duration, measured in seconds, after the mmWave radar detects transition from the presence of a person to their absence. Default = 10 (seconds).", nullptr, 0, ExposeCategory::Config},
    {"mmWaveDetectSensitivity", ExposeType::Enum, Access::StateSet, nullptr, "The sensitivity of the mmWave sensor.", kV_mmWaveDetectSensitivity, sizeof(kV_mmWaveDetectSensitivity) / sizeof(kV_mmWaveDetectSensitivity[0]), ExposeCategory::Config},
    {"mmWaveDetectTrigger", ExposeType::Enum, Access::StateSet, nullptr, "The time from detecting a person to triggering an action.", kV_mmWaveDetectTrigger, sizeof(kV_mmWaveDetectTrigger) / sizeof(kV_mmWaveDetectTrigger[0]), ExposeCategory::Config},
    {"mmWaveTargetInfoReport", ExposeType::Enum, Access::StateSet, nullptr, "Send target info report when bound to mmWave cluster.", kV_mmWaveTargetInfoReport, sizeof(kV_mmWaveTargetInfoReport) / sizeof(kV_mmWaveTargetInfoReport[0]), ExposeCategory::Config},
    {"mmWaveStayLife", ExposeType::Numeric, Access::StateSet, nullptr, "The delay time of the stay area is set to 50ms when it is set to 1, to 1 second when it is set to 20, and the default value is 300, that is, 15 seconds", nullptr, 0, ExposeCategory::Config},
    {"mmWaveVersion", ExposeType::Numeric, Access::State, nullptr, "The firmware version number of the mmWave module.", nullptr, 0, ExposeCategory::State},
    {"mmWaveHeightMin", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area (negative values are below the switch, positive values are above)", nullptr, 0, ExposeCategory::Config, -600, 600, 0},
    {"mmWaveHeightMax", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area (negative values are below the switch, positive values are above)", nullptr, 0, ExposeCategory::Config, -600, 600, 0},
    {"mmWaveWidthMin", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area (negative values are left of the switch facing away from the wall, positive values are right)", nullptr, 0, ExposeCategory::Config, -600, 600, 0},
    {"mmWaveWidthMax", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area (negative values are left of the switch facing away from the wall, positive values are right)", nullptr, 0, ExposeCategory::Config, -600, 600, 0},
    {"mmWaveDepthMin", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area in front of the switch", nullptr, 0, ExposeCategory::Config, 0, 600, 0},
    {"mmWaveDepthMax", ExposeType::Numeric, Access::StateSet, nullptr, "Defines the detection area in front of the switch", nullptr, 0, ExposeCategory::Config, 0, 600, 0},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0, ExposeCategory::State},
    // W6-T7b4: inovelli.m.ledEffects() + energyReset()
    ZHC_INO_LED_EFFECT_EXPOSES,
    ZHC_INO_ENERGY_RESET_EXPOSE,
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {1, 0x0008},
    {1, 0x0400},  // illuminance
    {1, 0x0406},
    {1, 0xFC31},
    {2, 0xFC31},  // manuSpecificInovelli — for parameter writes/reports.
    {1, 0xFC32},  // manuSpecificInovelliMMWave — TODO mmWave runtime.
    ZHC_METER_BIND,
};

extern const PreparedDefinition kDef_VZM32_SN{
    .zigbee_models=kModels_VZM32_SN, .zigbee_models_count=sizeof(kModels_VZM32_SN)/sizeof(kModels_VZM32_SN[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="VZM32-SN", .vendor="Inovelli",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_VZM32_SN, .from_zigbee_count=sizeof(kFz_VZM32_SN)/sizeof(kFz_VZM32_SN[0]),
    .to_zigbee=kTz_VZM32_SN, .to_zigbee_count=sizeof(kTz_VZM32_SN)/sizeof(kTz_VZM32_SN[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
.reports=kMeterReports_Def_VZM32_SN,
.reports_count=sizeof(kMeterReports_Def_VZM32_SN)/sizeof(kMeterReports_Def_VZM32_SN[0]),
.config_steps=kMeterSteps_Def_VZM32_SN,
.config_steps_count=sizeof(kMeterSteps_Def_VZM32_SN)/sizeof(kMeterSteps_Def_VZM32_SN[0]),
};

}  // namespace zhc::devices::inovelli
