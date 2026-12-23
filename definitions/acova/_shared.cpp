// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Acova shared converters — see _shared.hpp for rationale.
//
// z2m-source: acova.ts via converters/fromZigbee.ts #thermostat.
#include "definitions/acova/_shared.hpp"

#include <iterator>

namespace zhc::devices::acova {
namespace {

// ── Vendor FZ: Acova thermostat decoder ──────────────────────────────
// Standalone (does NOT delegate to the generic kFzThermostat) because the
// generic decoder emits attr 0x0012 under "current_heating_setpoint" — the
// wrong key for the Acova family, which exposes "occupied_heating_setpoint".
bool fz_acova_thermostat(const ::zhc::DecodedMessage& msg,
                         const ::zhc::FzConverter&,
                         const ::zhc::PreparedDefinition&,
                         ::zhc::RuntimeContext&,
                         ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;
    using ::zhc::generic::put_thermostat_celsius;

    // °C as z2m fz.thermostat: 0x0000 localTemp and 0x0012
    // occupiedHeatingSetpoint (s16 / 100, below -273.15 dropped), 0x0010
    // localTemperatureCalibration (s8 / 10), 0x0014 unoccupiedHeatingSetpoint
    // (s16 / 100).
    if (put_thermostat_celsius(out, "local_temperature", msg.payload.find("0"), 100, true))
        emitted = true;
    if (put_thermostat_celsius(out, "local_temperature_calibration", msg.payload.find("16"), 10, false))
        emitted = true;
    if (put_thermostat_celsius(out, "occupied_heating_setpoint", msg.payload.find("18"), 100, true))
        emitted = true;
    if (put_thermostat_celsius(out, "unoccupied_heating_setpoint", msg.payload.find("20"), 100, false))
        emitted = true;

    // 0x0029 runningState — z2m thermostatRunningStates: 0=idle, 1=heat.
    // The Acova family exposes only {idle, heat}.
    if (const ::zhc::Value* v = msg.payload.find("41")) {
        if (v->type == ::zhc::ValueType::Uint) {
            ::zhc::Value o{};
            o.type = ::zhc::ValueType::StringRef;
            o.str  = (v->u == 0) ? "idle" : "heat";
            out.put("running_state", o);
            emitted = true;
        }
    }

    return emitted;
}

// constants.acovaThermostatSystemModes.
constexpr ::zhc::generic::ZclWriteLookup kAcovaModes[] = {{"off", 0}, {"heat", 1}, {"auto", 3}, {"away_or_vacation", 4}};
constexpr ::zhc::generic::ZclAttrRow kAcovaModeRow{0x001C, "system_mode", 1, kAcovaModes, std::size(kAcovaModes)};
constexpr ::zhc::generic::ZclAttrMap kAcovaModeMap{&kAcovaModeRow, 1};
constexpr ::zhc::generic::ZclWriteSpec kAcovaModeSpec{"system_mode", 0x001C, 0x30, 0, kAcovaModes, std::size(kAcovaModes),
                                                      ::zhc::generic::kZclWriteLookupOrNumber};

}  // namespace

const ::zhc::FzConverter kFzAcovaSystemMode = ::zhc::generic::zcl_attr_fz("hvacThermostat", &kAcovaModeMap);
const ::zhc::TzConverter kTzAcovaSystemMode = ::zhc::generic::zcl_write_tz("hvacThermostat", 0x0201, &kAcovaModeSpec);

const ::zhc::FzConverter kFzAcovaThermostatExtras{
    .family            = ::zhc::FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = ::zhc::type_bit(::zhc::MessageType::AttributeReport) |
                         ::zhc::type_bit(::zhc::MessageType::ReadResponse),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = ::zhc::Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_acova_thermostat },
    .user_config       = nullptr,
};

}  // namespace zhc::devices::acova
