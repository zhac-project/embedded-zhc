// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: VSmart HS-SW400ZB-VNM — uses shared vsmart converters.
// Wall switch 4 gang. PARTIAL coverage — see docs/VSMART_PARITY.md.
// z2m-source: vsmart.ts #HS-SW400ZB-VNM.
//   m.deviceEndpoints({1: 1 … 4: 4}), m.onOff({powerOnBehavior: false, endpointNames}) → state_1 … state_4,
//   genOnOff bound + onOff {0, MAX, 1} per gang. Not ported (set-only composites — one command carries all
//   three values, the device never reports them, a flat key arrives alone): time_periods
//   (morning / evening / night_start_hour) and led_brightness_levels (low / medium / high_brightness_percent).
#include "definitions/_generic/_shared.hpp"
#include "definitions/vsmart/_shared.hpp"

namespace zhc::devices::vsmart {
namespace {
const FzConverter* const kFz_HS_SW400ZB_VNM[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_HS_SW400ZB_VNM[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::vsmart::kTzLedIndicatorColorOn,
    &::zhc::vsmart::kTzLedIndicatorColorOff,
    &::zhc::vsmart::kTzVibrationIntensity,
    &::zhc::vsmart::kTzMorningLedIntensity,
    &::zhc::vsmart::kTzEveningLedIntensity,
    &::zhc::vsmart::kTzNightLedIntensity,
};
constexpr const char* kModels_HS_SW400ZB_VNM[] = { "HS-SWL400ZB-VNM" };

constexpr Expose kAutoExposes[] = {
    {"state_1",                 ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_2",                 ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_3",                 ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_4",                 ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"led_indicator_color_on",  ExposeType::String,  Access::Set,      nullptr, "LED indicator colour when ON (#RRGGBB).", nullptr, 0,
        ExposeCategory::Config},
    {"led_indicator_color_off", ExposeType::String,  Access::Set,      nullptr, "LED indicator colour when OFF (#RRGGBB).", nullptr, 0,
        ExposeCategory::Config},
    {"vibration_intensity",     ExposeType::Numeric, Access::Set,      "%",     "Button vibration intensity (0-100%).", nullptr, 0,
        ExposeCategory::Config},
    {"morning_led_intensity",   ExposeType::Numeric, Access::Set,      "%",     "LED intensity for morning period (0-100%).", nullptr, 0,
        ExposeCategory::Config},
    {"evening_led_intensity",   ExposeType::Numeric, Access::Set,      "%",     "LED intensity for evening period (0-100%).", nullptr, 0,
        ExposeCategory::Config},
    {"night_led_intensity",     ExposeType::Numeric, Access::Set,      "%",     "LED intensity for night period (0-100%).", nullptr, 0,
        ExposeCategory::Config},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
};
// m.onOff configureReporting: onOff {0, MAX, 1} on every gang.
constexpr ReportingSpec kReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {3, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {4, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};

constexpr ::zhc::EndpointLabel kEndpoints_HS_SW400ZB_VNM[] = { {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4} };

}  // namespace

extern const PreparedDefinition kDef_HS_SW400ZB_VNM{
    .zigbee_models=kModels_HS_SW400ZB_VNM, .zigbee_models_count=sizeof(kModels_HS_SW400ZB_VNM)/sizeof(kModels_HS_SW400ZB_VNM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS-SW400ZB-VNM", .vendor="VSmart",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS_SW400ZB_VNM, .from_zigbee_count=sizeof(kFz_HS_SW400ZB_VNM)/sizeof(kFz_HS_SW400ZB_VNM[0]),
    .to_zigbee=kTz_HS_SW400ZB_VNM, .to_zigbee_count=sizeof(kTz_HS_SW400ZB_VNM)/sizeof(kTz_HS_SW400ZB_VNM[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .endpoint_map       = kEndpoints_HS_SW400ZB_VNM,
    .endpoint_map_count = sizeof(kEndpoints_HS_SW400ZB_VNM)/sizeof(kEndpoints_HS_SW400ZB_VNM[0]),
};

}  // namespace zhc::devices::vsmart
