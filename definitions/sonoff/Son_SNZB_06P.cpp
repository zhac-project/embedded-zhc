// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-06P, hand-kept since PR #1 (@DBAG-ks405): occupancy, occupancy_timeout,
// occupancy_sensitivity and the eWeLink 0xFC11 illumination, as z2m; the generated copy exposed a
// switch with battery and voltage.
// z2m-source: sonoff.ts #SNZB-06P.
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"

#include <cmath>
#include <iterator>

namespace zhc::devices::sonoff {
namespace {
using namespace ::zhc::generic;

constexpr const char* kModels[] = {"SNZB-06P"};
constexpr const char* kSensitivityLabels[] = {"low", "medium", "high"};
constexpr ZclWriteLookup kSensitivity[] = {{"low", 1}, {"medium", 2}, {"high", 3}};
constexpr ZclAttrRow kSettings[] = {
    {0x0020, "occupancy_timeout"},
    {0x0022, "occupancy_sensitivity", 1, kSensitivity, std::size(kSensitivity)},
};
constexpr ZclAttrMap kSettingsMap{kSettings, std::size(kSettings)};
constexpr auto kFzSettings = zcl_attr_fz("msOccupancySensing", &kSettingsMap);
const FzConverter* const kFz[] = {&kFzOccupancy, &kFzSettings, &::zhc::sonoff::kFzEwIllumination};

constexpr ZclWriteSpec kTimeoutSpec{"occupancy_timeout", 0x0020, 0x21, 0, nullptr, 0};
constexpr ZclWriteSpec kSensitivitySpec{
    "occupancy_sensitivity", 0x0022, 0x20, 0, kSensitivity, std::size(kSensitivity)
};

bool write_setting(std::string_view key, const Value& value, const TzConverter& self,
                   const PreparedDefinition& def, RuntimeContext& ctx,
                   std::span<std::uint8_t> frame, std::size_t& size) {
    size = 0;
    if (key == "occupancy_timeout") {
        double seconds;
        switch (value.type) {
            case ValueType::Uint:  seconds = static_cast<double>(value.u); break;
            case ValueType::Int:   seconds = static_cast<double>(value.i); break;
            case ValueType::Float: seconds = value.f; break;
            default: return false;
        }
        if (!(seconds >= 15 && seconds <= 65535 && seconds == std::trunc(seconds))) return false;
    } else if (value.type != ValueType::StringRef) {
        return false;
    }
    return tz_zcl_write_attr(key, value, self, def, ctx, frame, size);
}

constexpr TzConverter kTzTimeout{"occupancy_timeout", "msOccupancySensing", 0x0406, 0x02, write_setting, &kTimeoutSpec};
constexpr TzConverter kTzSensitivity{"occupancy_sensitivity", "msOccupancySensing", 0x0406, 0x02, write_setting, &kSensitivitySpec};
const TzConverter* const kTz[] = {&kTzTimeout, &kTzSensitivity};
constexpr Expose kExposes[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    // z2m m.numeric / m.enumLookup without unit and entityCategory (sonoff.ts:10108): neither a unit nor a category.
    {"occupancy_timeout", ExposeType::Numeric, Access::StateSet, nullptr, "Occupied to unoccupied delay", nullptr, 0, ExposeCategory::State, 15, 65535, 1},
    {"occupancy_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Sensitivity of human presence detection", kSensitivityLabels, std::size(kSensitivityLabels), ExposeCategory::State},
    {"illumination", ExposeType::Enum, Access::State, nullptr, nullptr, ::zhc::sonoff::kEwIlluminationValues,
     std::size(::zhc::sonoff::kEwIlluminationValues)},
};
// Refresh all readable attributes together. Illumination is reported only.
constexpr std::uint8_t kReadOccupancy[] = {0x00, 0x00, 0x20, 0x00, 0x22, 0x00};
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0406, 0, 0, kReadOccupancy, sizeof(kReadOccupancy), 0, 0},
};
}  // namespace

extern const PreparedDefinition kDef_SNZB_06P{
    .zigbee_models=kModels, .zigbee_models_count=std::size(kModels),
    .manufacturer_name_prefix=nullptr, .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-06P", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes, .exposes_count=std::size(kExposes),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=std::size(kFz),
    .to_zigbee=kTz, .to_zigbee_count=std::size(kTz),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=std::size(kSteps),
};
}  // namespace zhc::devices::sonoff
