// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Pushok POK017 — battery powered greenhouse vent.
// z2m-source: pushok.ts #POK017.
// Graduated from generated/: z2m wires m.windowCovering({controls:["lift"]})
// — a cover with position on closuresWindowCovering(0x0102), decoded via
// fz.cover_position_tilt + tz.cover_state/cover_position_tilt. A prior port
// over-corrected an earlier mis-emit by removing the cover ENTIRELY, leaving
// the vent battery-only with NO actuator channel. Restored the cover:
// kFzCoverPosition + kTzCoverState/kTzCoverPositionLift, with `state`+
// `position` exposes and the 0x0102 binding.
// W6-T7b2: z2m v26.139.0's thermostat_preset (genMultistateOutput presentValue, off / level_1..9, read + write; was
// exposed as `heat_sensitivity` with no decoder) and status (genMultistateInput presentValue, off / on / moving /
// stuck / middle) decode as m.enumLookup.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::pushok {
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kPresetLut[] = {
    {"off", 0}, {"level_1", 1}, {"level_2", 2}, {"level_3", 3}, {"level_4", 4}, {"level_5", 5}, {"level_6", 6},
    {"level_7", 7}, {"level_8", 8}, {"level_9", 9} };
constexpr const char* kPresets[] = {
    "off", "level_1", "level_2", "level_3", "level_4", "level_5", "level_6", "level_7", "level_8", "level_9" };
constexpr g::ZclAttrRow kPresetRows[] = { {0x0055, "thermostat_preset", 1, kPresetLut, sizeof(kPresetLut) / sizeof(kPresetLut[0])} };
constexpr g::ZclAttrMap kPresetMap{ kPresetRows, sizeof(kPresetRows) / sizeof(kPresetRows[0]) };
constexpr FzConverter kFzPreset = g::zcl_attr_fz("genMultistateOutput", &kPresetMap);
// A number outside the lookup's 0..9 is refused (z2m getFromLookup throws; W6-T7b2 fix round 1, m-3).
constexpr g::ZclWriteSpec kPresetSpec{ "thermostat_preset", 0x0055, 0x21, 0, kPresetLut, sizeof(kPresetLut) / sizeof(kPresetLut[0]), 0, 1, 0, 9 };
constexpr TzConverter kTzPreset = g::type_range_write_tz("genMultistateOutput", 0x0013, &kPresetSpec);
constexpr g::ZclWriteLookup kStatusLut[] = { {"off", 0}, {"on", 1}, {"moving", 2}, {"stuck", 3}, {"middle", 4} };
constexpr const char* kStatuses[] = { "off", "on", "moving", "stuck", "middle" };
constexpr g::ZclAttrRow kStatusRows[] = { {0x0055, "status", 1, kStatusLut, sizeof(kStatusLut) / sizeof(kStatusLut[0])} };
constexpr g::ZclAttrMap kStatusMap{ kStatusRows, sizeof(kStatusRows) / sizeof(kStatusRows[0]) };
constexpr FzConverter kFzStatus = g::zcl_attr_fz("genMultistateInput", &kStatusMap);
const FzConverter* const kFz_POK017[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m,
    &::zhc::generic::kFzBattery,
    &kFzPreset,
    &kFzStatus,
};
const TzConverter* const kTz_POK017[] = {
    &::zhc::generic::kTzCoverState,
    &::zhc::generic::kTzCoverPositionZ2m,
    &kTzPreset,
};

constexpr const char* kModels_POK017[] = { "POK017" };

}  // namespace


// z2m: m.windowCovering -> e.cover().withPosition() (state + position) +
// battery + heat_sensitivity enum + status enum. The two vendor enums sit on
// genMultistateOutput and genMultistateInput respectively; exposed for UI
// (no generic decoder).
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"thermostat_preset", ExposeType::Enum, Access::StateSet, nullptr,
        "Heat sensitivity level for automatic vent opening", kPresets, sizeof(kPresets) / sizeof(kPresets[0]),
        ExposeCategory::Config},
    {"status", ExposeType::Enum, Access::State, nullptr,
        "Actual window status", kStatuses, sizeof(kStatuses) / sizeof(kStatuses[0])},
    {"battery", ExposeType::Numeric, Access::State, "%",  nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0,
        ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_276ba25732f1;

extern const PreparedDefinition kDef_POK017{
    .zigbee_models=kModels_POK017, .zigbee_models_count=sizeof(kModels_POK017)/sizeof(kModels_POK017[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK017", .vendor="Pushok",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_POK017, .from_zigbee_count=sizeof(kFz_POK017)/sizeof(kFz_POK017[0]),
    .to_zigbee=kTz_POK017, .to_zigbee_count=sizeof(kTz_POK017)/sizeof(kTz_POK017[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::pushok
