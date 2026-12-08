// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Philips 929003711201 — auto-generated.
// Hue Twilight sleep and wake-up light white
// z2m-source: philips.ts #929003711201.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/philips/_shared.hpp"

namespace zhc::devices::philips {
namespace {

constexpr const char* kModels_D929003711201[] = { "LGT001", "LGT002", "LGT003" };

constexpr ::zhc::EndpointLabel kEndpoints_D929003711201[] = { {"switch", 1}, {"back", 1}, {"front", 1} };

// W3: not the PhilipsColorCTLight bundle's light settings — z2m exposes them per light, not bare:
// power_on_behavior_front / _back and color_temp_startup_front / _back (two-light gradient lamp; W3-T2 / T3).
constexpr const char* kW6V_929003711201_action[] = {"dot_press", "dot_hold", "dot_press_release", "dot_hold_release", "hue_press", "hue_hold", "hue_press_release", "hue_hold_release"};
const ::zhc::Expose kExposes_D929003711201[] = {
    { "state",      ::zhc::ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_temp", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, "mired", nullptr, nullptr, 0 },
    { "color_x",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "color_y",    ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue",        ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation", ::zhc::ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kW6V_929003711201_action, sizeof(kW6V_929003711201_action) / sizeof(kW6V_929003711201_action[0])},
};
const ::zhc::FzConverter* const kFz_D929003711201[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature,
    &::zhc::generic::kFzColor,
};
const ::zhc::TzConverter* const kTz_D929003711201[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightnessTurnsOffAt1,
    &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzColorEnhancedHue,
};
}  // namespace

extern const PreparedDefinition kDef_D929003711201{
    .zigbee_models           = kModels_D929003711201,
    .zigbee_models_count     = sizeof(kModels_D929003711201)/sizeof(kModels_D929003711201[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "929003711201",
    .vendor                  = "Philips",
    .meta                    = nullptr,
    .exposes                 = kExposes_D929003711201,
    .exposes_count           = sizeof(kExposes_D929003711201) / sizeof(kExposes_D929003711201[0]),
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFz_D929003711201,
    .from_zigbee_count       = sizeof(kFz_D929003711201) / sizeof(kFz_D929003711201[0]),
    .to_zigbee               = kTz_D929003711201,
    .to_zigbee_count         = sizeof(kTz_D929003711201) / sizeof(kTz_D929003711201[0]),
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsPhilipsCTLight,
    .bindings_count          = kBindingsPhilipsCTLightCount,
    .endpoint_map       = kEndpoints_D929003711201,
    .endpoint_map_count = sizeof(kEndpoints_D929003711201)/sizeof(kEndpoints_D929003711201[0]),
};

}  // namespace zhc::devices::philips
