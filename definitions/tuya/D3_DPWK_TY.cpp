// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya D3-DPWK-TY HVAC controller (zigbeeModel 6dfgetq) — z2m's legacy tuya_thermostat + tuya_dimmer
// datapoints (W6-T7c3; was an empty stub):
//   DP 1 state (tuya_dimmer: ON / OFF, written by tuya_dimmer_state), DP 2 current_heating_setpoint / 10 (written
//   Math.round(v × 10)), DP 3 local_temperature / 10, DP 4 system_mode written only (tuya_thermostat_system_mode
//   with meta thermostatSystemModes2: auto 0 / cool 1 / heat 2 / dry 3 / fan 4 — off is no mode there, z2m throws;
//   a DP 4 report is z2m's preset, not exposed, claimed silently), DP 5 fan_mode (low / medium / high / auto),
//   DP 106 force mode → system_mode by thermostatSystemModes3 (auto / heat / off), DP 109 valve position →
//   position and running_state (heat when non-zero, else idle).
// Not ported: the preset / away_mode and force words z2m also publishes (no expose); tuya_dimmer's brightness / level
// echo of DP 2 / DP 3 (z2m logs them as unexpected); legacy firstDpValue's "first datapoint only" (every datapoint of
// a frame is decoded here).
// z2m-source: tuya.ts #D3-DPWK-TY, lib/legacy.ts tuya_thermostat / tuya_dimmer.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {

// valvePos: {position: value, running_state: value ? "heat" : "idle"}.
bool expand_valve(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Uint && raw.type != ValueType::Int) return false;
    const bool open = raw.type == ValueType::Uint ? raw.u != 0 : raw.i != 0;
    Value s{}; s.type = ValueType::StringRef; s.str = open ? "heat" : "idle";
    return out.put("position", raw) && out.put("running_state", s);
}

constexpr ::zhc::tuya::TuyaEnumEntry kWriteModes[] = { {0, "auto"}, {1, "cool"}, {2, "heat"}, {3, "dry"}, {4, "fan"} };
static constexpr const auto& kForceModes = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25057b60a27a;
static constexpr const auto& kFanModes = ::zhc::shared_tables::kTbl_TuyaEnumEntry_25f810d475bb;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(1, "state"),
        ::zhc::tuya::dp::numeric(2, "current_heating_setpoint", 10),
        ::zhc::tuya::dp::numeric(3, "local_temperature", 10),
        {4, "system_mode", ::zhc::TuyaDpType::Enum, 1, kWriteModes, sizeof(kWriteModes) / sizeof(kWriteModes[0]), 0, 0.0f,
         &::zhc::tuya::tuya_dp_expand_ignore, nullptr},
        ::zhc::tuya::dp::enum_lookup(5, "fan_mode", kFanModes, sizeof(kFanModes) / sizeof(kFanModes[0])),
        ::zhc::tuya::dp::enum_lookup(106, "system_mode", kForceModes, sizeof(kForceModes) / sizeof(kForceModes[0])),
        {109, "running_state", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_valve, nullptr},
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
const FzConverter* const kFz[] = { FX::fz_list[1] };   // no tuyaBase: no time sync
constexpr const char* kModels[] = { "6dfgetq" };
constexpr const char* kSystemModes[] = { "off", "auto", "heat" };
constexpr const char* kRunning[] = { "idle", "heat", "cool" };
constexpr Expose kExp[] = {
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 5, 30, 0},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device",
     nullptr, 0},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModes,
     sizeof(kSystemModes) / sizeof(kSystemModes[0])},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunning,
     sizeof(kRunning) / sizeof(kRunning[0])},
};

}  // namespace

extern const PreparedDefinition kDefD3_DPWK_TY{
    .zigbee_models = kModels, .zigbee_models_count = sizeof(kModels) / sizeof(kModels[0]),
    .manufacturer_name_prefix = nullptr, .manufacturer_names = nullptr, .manufacturer_names_count = 0,
    .model = "D3-DPWK-TY", .vendor = "Tuya",
    .meta = nullptr, .exposes = kExp, .exposes_count = sizeof(kExp) / sizeof(kExp[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz) / sizeof(kFz[0]),
    .to_zigbee = FX::tz_list, .to_zigbee_count = FX::tz_count,
    .configure = nullptr, .on_event = nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::tuya
