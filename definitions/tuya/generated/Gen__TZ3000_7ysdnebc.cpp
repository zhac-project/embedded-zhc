// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS1101 dimmer module, 2 channels (TS1101 / _TZ3000_7ysdnebc, white label OXT SWTZ25), hand-ported. It was the
// battery-switch stub (one bare `state`, battery / voltage, endpoint 2 not decoded).
// z2m-source: tuya.ts #TS1101_dimmer_module_2ch (tuya.ts:14671) = m.deviceEndpoints {l1: 1, l2: 2} + tuyaLight({minBrightness:
//   "attribute", endpointNames: ["l1", "l2"], configureReporting: true}) + configure = tuya.configureMagicPacket:
//   per gang state_lN, brightness_lN 0..254, min_brightness_lN 1..255 (genLevelCtrl 0xFC00 = min << 8 | 0xFF), effect_lN; one bare
//   do_not_disturb (to endpoint 1); tuyaFz.brightness (0xF000); m.light's brightness_move / brightness_step.
//   configure: the magic packet first, then per cluster and per endpoint bind + report + read: onOff {MIN, MAX, 1}, currentLevel
//   {5 s, MAX, 1} (setupAttributes, read: true). The module lists no lightingColorCtrl, so light.ts' colour reads send nothing.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness,
    &::zhc::tuya::kFzTuyaBrightness, &::zhc::tuya::kFzTuyaMinBrightness,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzBrightnessMove, &::zhc::generic::kTzBrightnessStep,
    &::zhc::generic::kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb, &::zhc::tuya::kTzTuyaMinBrightness,
};
constexpr Expose kExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l1", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness_l2", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"effect_l1", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     ::zhc::generic::kIdentifyEffectValues, sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0]), ExposeCategory::State},
    {"effect_l2", ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light (e.g. make light blink for a few seconds)",
     ::zhc::generic::kIdentifyEffectValues, sizeof(::zhc::generic::kIdentifyEffectValues) / sizeof(::zhc::generic::kIdentifyEffectValues[0]), ExposeCategory::State},
    ::zhc::tuya::kExposeDoNotDisturb,
};
constexpr const char* kSkip[] = { "do_not_disturb" };
constexpr const char* kModels[] = { "TS1101" };
constexpr const char* kManus[]  = { "_TZ3000_7ysdnebc" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
// Bind genOnOff / genLevelCtrl and report onOff {0, MAX, 1} / currentLevel {5 s, MAX, 1} on both endpoints (the CSP052 tables: same z2m call).
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_2bb9f8ad74f0;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_8d99f6030099;
// setupAttributes read: true, after each cluster's report on each endpoint: onOff (0x0000) on 1, 2, then currentLevel (0x0000) on 1, 2.
constexpr std::uint8_t kReadAttr0[] = {0x00, 0x00};
constexpr ConfigStep kReads[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0},
    {ConfigStepOp::Read, 2, 0x0006, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0},
    {ConfigStepOp::Read, 1, 0x0008, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0},
    {ConfigStepOp::Read, 2, 0x0008, 0, 0, kReadAttr0, sizeof(kReadAttr0), 0},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"OXT","SWTZ25"},
};
}  // namespace

extern const PreparedDefinition kDefGen__TZ3000_7ysdnebc{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus,.manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS1101_dimmer_module_2ch",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels,.white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads,.config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip,.endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .power_source_when_unknown=0x01,
    .configure_first=true,
};
}
