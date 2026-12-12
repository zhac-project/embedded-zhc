// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Excellux ZG-301A PIR motion sensor light with night light (Excellux / C6B7KM9), z2m tuya.ts:30559-30622 (tuyaBase({dp: true}),
// meta.tuyaDatapoints). Was a generated min stub (a `state` / `battery` / `voltage` list decoded by the generic on/off and battery clusters a Tuya
// datapoint device never feeds, no writer, SYNTHESIS S4 #49). z2m's nine datapoints:
//   DP1 presence_state {NONE 0, PRESENCE 1} (upper case words), DP13 state (bool, writable: the light trigger), DP14 battery_value (raw %),
//   DP20 illuminance, DP100 bright_value, DP101 illuminance_trig, DP102 presence_time, DP103 presence_delay, DP104 detection_cycle (all raw, writable).
// z2m has no `battery` and no `voltage` for this model: the battery level is `battery_value`. Binds nothing.
// z2m-source: tuya.ts #ZG-301A.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kPresenceState[] = { {0, "NONE"}, {1, "PRESENCE"} };
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::enum_lookup(1, "presence_state", kPresenceState, sizeof(kPresenceState)/sizeof(kPresenceState[0])),
        ::zhc::tuya::dp::binary(13, "state"),
        ::zhc::tuya::dp::numeric(14, "battery_value", 1),
        ::zhc::tuya::dp::numeric(20, "illuminance", 1),
        ::zhc::tuya::dp::numeric(100, "bright_value", 1),
        ::zhc::tuya::dp::numeric(101, "illuminance_trig", 1),
        ::zhc::tuya::dp::numeric(102, "presence_time", 1),
        ::zhc::tuya::dp::numeric(103, "presence_delay", 1),
        ::zhc::tuya::dp::numeric(104, "detection_cycle", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kOptsPresence[] = { "NONE", "PRESENCE" };
// z2m's own list, order and wording (tuya.ts:30565-30607).
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "Light trigger switch", nullptr, 0},
    {"presence_state", ExposeType::Enum, Access::State, nullptr, "NONE: no presence, PRESENCE: presence", kOptsPresence, 2},
    {"battery_value", ExposeType::Numeric, Access::State, nullptr, "Battery value in %", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"bright_value", ExposeType::Numeric, Access::StateSet, nullptr, "When the light brightness is activated after the lights are turned on", nullptr, 0,
     ExposeCategory::State, 5, 100, 1},
    {"presence_time", ExposeType::Numeric, Access::StateSet, "s",
     "How long to wait before turning on the lights after detecting a person and meeting the light conditions", nullptr, 0, ExposeCategory::State, 0, 60, 1},
    {"presence_delay", ExposeType::Numeric, Access::StateSet, "s", "How long after no one is detected will the lights turn off", nullptr, 0,
     ExposeCategory::State, 5, 1800, 1},
    {"illuminance_trig", ExposeType::Numeric, Access::StateSet, "lx", "Detection is only allowed when the illuminance is less than the current value.", nullptr, 0,
     ExposeCategory::State, 0, 10000, 1},
    {"detection_cycle", ExposeType::Numeric, Access::StateSet, "s", "How often is the battery level and illuminance detected", nullptr, 0,
     ExposeCategory::State, 10, 1200, 5},
};
constexpr const char* kModels_ZG_301A[] = { "Excellux" };
constexpr const char* kManus_ZG_301A[] = { "C6B7KM9" };
}  // namespace

extern const PreparedDefinition kDef_ZG_301A{
    .zigbee_models=kModels_ZG_301A, .zigbee_models_count=sizeof(kModels_ZG_301A)/sizeof(kModels_ZG_301A[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZG_301A, .manufacturer_names_count=sizeof(kManus_ZG_301A)/sizeof(kManus_ZG_301A[0]),
    .model="ZG-301A", .vendor="Excellux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
