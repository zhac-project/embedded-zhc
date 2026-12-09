// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// One multiplier / divisor mechanism for every meter, as z2m's fz.metering / fz.electrical_measurement
// (fromZigbee.ts) with m.electricityMeter's configure (modernExtend.ts genericMeter, reporting.ts
// readEletricalMeasurementMultiplierDivisors / readMeteringMultiplierDivisor):
//   * configure reads each pair on every endpoint that has the cluster (ZHC_METER_READS_* below);
//   * the decoder keeps every multiplier / divisor a frame carries (read response or report) through
//     zhc::g_cluster_attr_store, which the hub keeps in flash, so a restart keeps scaling without a re-interview;
//   * a reading is scaled by its pair: factor = multiplier / divisor when both are known and non-zero, else
//     z2m's default (haElectricalMeasurement 1; seMetering none: power and energy as reported), then rounded
//     as z2m's default precision does (2 decimals for power / voltage / current / energy / ac_frequency and
//     their phase keys); power_factor is / 100 rounded to 2. seMetering instantaneousDemand is kW: × factor
//     × 1000 when a factor is known.
//   * a definition that pins a pair (z2m electricityMeter({energy: {divisor: 1000}}) or a configure that saves
//     one with saveClusterAttributeKeyValue) uses it and ignores what the device answers: MeterPins.
// An unscaled reading keeps its integer type; a scaled one is a 32-bit float (energy above ~131,000 kWh loses its
// second decimal). The rounding is by key name, also for a key the definition does not expose (z2m rounds exposed
// keys only).
//
// A small header of its own so its users do not rebuild every includer of _shared.hpp. Implementation in
// _shared.cpp (kFzMetering / kFzElectricalMeasurement are the unpinned converters).

#include <cstdint>

#include "zhc/runtime/attr_store.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::generic {

// A pair a definition pins. `divisor_attr` names it: seMetering 0x0302; haElectricalMeasurement acVoltage
// 0x0601, acCurrent 0x0603, acPower 0x0605, acFrequency 0x0401, dcVoltage 0x0201, dcCurrent 0x0203,
// dcPower 0x0205. `endpoint` 0 = every endpoint.
struct ZHC_PACKED_TABLE MeterPin {
    std::uint16_t divisor_attr;
    std::uint32_t multiplier;
    std::uint32_t divisor;
    std::uint8_t  endpoint;
};
struct MeterPins {
    const MeterPin* pins;
    std::uint8_t    count;
};

bool fz_metering(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                 RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
bool fz_electrical_measurement(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                               RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

constexpr FzConverter meter_scale_fz(const char* cluster, FromZigbeeFn fn, const MeterPins* pins) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = pins,
    };
}
// fz.metering / fz.electrical_measurement with pinned pairs (null = none, as kFzMetering / kFzElectricalMeasurement).
constexpr FzConverter metering_fz(const MeterPins* pins) {
    return meter_scale_fz("seMetering", fz_metering, pins);
}
constexpr FzConverter electrical_measurement_fz(const MeterPins* pins) {
    return meter_scale_fz("haElectricalMeasurement", fz_electrical_measurement, pins);
}
// haElectricalMeasurement totalActivePower / totalReactivePower / totalApparentPower (0x0304..0x0306) ->
// total_active_power / total_reactive_power / total_apparent_power, × the acPower pair as z2m's three-phase
// meters scale them (NodOn SEM-4-3-20's own converter; fz.electrical_measurement does not decode them).
bool fz_electrical_totals(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);
constexpr FzConverter electrical_totals_fz(const MeterPins* pins) {
    return meter_scale_fz("haElectricalMeasurement", fz_electrical_totals, pins);
}

// ── Configure rows of m.electricityMeter (genericMeter) ─────────────
// z2m binds, reads and reports on every endpoint getEndpointsWithCluster finds: endpoint 0 rows, optional as
// the meter binds of this round (z2m throws when no endpoint has the cluster). The reportable change z2m
// computes is `change × divisor / multiplier` from the pair it has just read: ZHC_METER_REPORT_SCALED rows carry
// z2m's change in thousandths (kReportFlagMeterChange) and the configure walker sends them after the pair reads,
// per endpoint, scaled by that endpoint's kept pair (the change for divisor 1 when none is known).
// A change z2m forces (electricityMeter({power: {change: 50}})) is sent as is, as z2m does: ZHC_METER_REPORT.
#define ZHC_METER_BIND {0, 0x0B04}, {0, 0x0702}
#define ZHC_METER_REPORT(cluster, attr, type, min, max, change) \
    {0, cluster, attr, type, min, max, change, 0, ::zhc::kReportFlagOptional}
#define ZHC_METER_REPORT_SCALED(cluster, attr, type, min, max, change_milli) \
    {0, cluster, attr, type, min, max, change_milli, 0, ::zhc::kReportFlagOptional | ::zhc::kReportFlagMeterChange}
// activePower 5 W, rmsCurrent 0.05 A, rmsVoltage 5 V, currentSummDelivered 0.1 kWh; min 10 s, max MAX (65000).
#define ZHC_METER_REPORTS_DEFAULT \
    ZHC_METER_REPORT_SCALED(0x0B04, 0x050B, 0x29, 10, 65000, 5000), \
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0508, 0x21, 10, 65000, 50), \
    ZHC_METER_REPORT_SCALED(0x0B04, 0x0505, 0x21, 10, 65000, 5000), \
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100)

// The [divisor, multiplier] reads in z2m's order (attribute ids little-endian).
inline constexpr std::uint8_t kReadAcPowerScale[]     = {0x05, 0x06, 0x04, 0x06};   // acPowerDivisor, -Multiplier
inline constexpr std::uint8_t kReadAcCurrentScale[]   = {0x03, 0x06, 0x02, 0x06};   // acCurrentDivisor, -Multiplier
inline constexpr std::uint8_t kReadAcFrequencyScale[] = {0x01, 0x04, 0x00, 0x04};   // acFrequencyDivisor, -Multiplier
inline constexpr std::uint8_t kReadAcVoltageScale[]   = {0x01, 0x06, 0x00, 0x06};   // acVoltageDivisor, -Multiplier
inline constexpr std::uint8_t kReadDcPowerScale[]     = {0x05, 0x02, 0x04, 0x02};   // dcPowerDivisor, -Multiplier
inline constexpr std::uint8_t kReadDcVoltageScale[]   = {0x01, 0x02, 0x00, 0x02};   // dcVoltageDivisor, -Multiplier
inline constexpr std::uint8_t kReadDcCurrentScale[]   = {0x03, 0x02, 0x02, 0x02};   // dcCurrentDivisor, -Multiplier
inline constexpr std::uint8_t kReadMeteringScale[]    = {0x02, 0x03, 0x01, 0x03};   // divisor, multiplier

#define ZHC_METER_READ(cluster, ids) \
    {::zhc::ConfigStepOp::Read, 0, cluster, 0, ::zhc::kStepFlagEveryEndpoint, ids, sizeof(ids), 0, 0}
// A pair read on one endpoint (a legacy configure: readMeteringMultiplierDivisor(endpoint) /
// readEletricalMeasurementMultiplierDivisors(endpoint), reporting.ts); its rows are plain ReportingSpec rows on that
// endpoint with the change z2m sends.
#define ZHC_METER_READ_EP(ep, cluster, ids) \
    {::zhc::ConfigStepOp::Read, ep, cluster, 0, 0, ids, sizeof(ids), 0, 0}
// electricityMeter() defaults: power, current, voltage, then the metering pair.
#define ZHC_METER_READS_DEFAULT \
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale), \
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcCurrentScale), \
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcVoltageScale), \
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale)

}  // namespace zhc::generic
