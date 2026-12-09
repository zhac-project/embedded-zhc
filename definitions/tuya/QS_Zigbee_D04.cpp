// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: LEDRON QS-Zigbee-D04 — LED dimmer.
// z2m-source: tuya.ts #QS-Zigbee-D04
//   tuyaBase() + fz tuya TS110E (min / max brightness 0xFC03 / 0xFC04, brightness 0xF000) + on_off;
//   tz TS110E_onoff_brightness (state on / off; brightness = moveToLevelTuya 0xF0), TS110E_options (min / max
//   brightness, light_type, switch_type), light_brightness_move.
//   configure: magic packet; bind genOnOff + genLevelCtrl; onOff {0, 1 h, 0}.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/ts110e.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaTs110e,
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::tuya::kTzTuyaTs110eBrightness,
    &::zhc::tuya::kTzTuyaTs110eMinBrightness,
    &::zhc::tuya::kTzTuyaTs110eMaxBrightness,
    &::zhc::tuya::kTzTuyaTs110eLightType,
    &::zhc::tuya::kTzTuyaTs110eSwitchType,
    &::zhc::generic::kTzBrightnessMove,
};
constexpr const char* kModels[] = { "TS110E" };
constexpr const char* kManus[] = {
    "_TZ3210_guijtl8k", "_TZ3210_hquixjeg",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0, ExposeCategory::State},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"min_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Minimum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
    {"max_brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Maximum light brightness", nullptr, 0, ExposeCategory::State, 1, 255, 0},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_bf89a45b9e68;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Ledron", "QS-Zigbee-D06-DC"},
};
}  // namespace

extern const PreparedDefinition kDef_QS_Zigbee_D04{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="QS-Zigbee-D04", .vendor="LEDRON",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};
}  // namespace zhc::devices::tuya
