// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Sunricher ZG2819S-RGBW — auto-generated.
// ZG2819S-RGBW (remote / scene emitter — no toZigbee).
// z2m-source: sunricher.ts #ZG2819S-RGBW.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sunricher {
namespace {
static constexpr const auto& kFz_ZG2819S_RGBW = ::zhc::shared_tables::kTbl_FzPtr_7b253cd3edb6;

constexpr const char* kModels_ZG2819S_RGBW[] = { "ZG2819S-RGBW" };

constexpr const char* kActions_ZG2819S_RGBW[] = {
    "on",
    "off",
    "brightness_step_up",
    "brightness_step_down",
    "brightness_move_up",
    "brightness_move_down",
    "brightness_stop",
    "hue_move",
    "hue_stop",
    "color_move",
    "color_temperature_move",
    "recall_*",
    "store_*",
};

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_ZG2819S_RGBW, sizeof(kActions_ZG2819S_RGBW)/sizeof(kActions_ZG2819S_RGBW[0])},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_34f0139a93d0;

static constexpr const auto& kEndpoints_ZG2819S_RGBW = ::zhc::shared_tables::kTbl_EndpointLabel_d9fe12cc7cf8;

}  // namespace


constexpr WhiteLabel kWhiteLabels_ZG2819S_RGBW[] = {
    {"Iluminize","511.344"},
};
extern const PreparedDefinition kDef_ZG2819S_RGBW{
    .zigbee_models=kModels_ZG2819S_RGBW, .zigbee_models_count=sizeof(kModels_ZG2819S_RGBW)/sizeof(kModels_ZG2819S_RGBW[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZG2819S-RGBW", .vendor="Sunricher",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_ZG2819S_RGBW, .white_labels_count=sizeof(kWhiteLabels_ZG2819S_RGBW)/sizeof(kWhiteLabels_ZG2819S_RGBW[0]),
    .from_zigbee=kFz_ZG2819S_RGBW, .from_zigbee_count=sizeof(kFz_ZG2819S_RGBW)/sizeof(kFz_ZG2819S_RGBW[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .endpoint_map       = kEndpoints_ZG2819S_RGBW,
    .endpoint_map_count = sizeof(kEndpoints_ZG2819S_RGBW)/sizeof(kEndpoints_ZG2819S_RGBW[0]),
};

}  // namespace zhc::devices::sunricher
