// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Shared Develco / Frient vendor converters. Every device that pulls
// from this header should carry a `// Tier 2: uses shared develco
// converters` comment and a `// z2m-source:` provenance line.
//
// Develco (manufacturer code 0x1015) extends three standard clusters
// with manu-specific attributes:
//   genBasic    (0x0000) attr 0x8001  develcoLedControl     (bitmap8)
//   ssIasZone   (0x0500) attr 0x8001  develcoAlarmOffDelay  (uint16)
//   manuSpec    (0xFC03) attr 0x0000  measuredValue (VOC ppb, uint16)
//
// z2m-source: zigbee-herdsman-converters/src/lib/develco.ts +
//             devices/develco.ts (top `develco = { fz, tz }` block).

#include "zhc/runtime/definition.hpp"
#include "zhc/types.hpp"

namespace zhc::develco {

// Manufacturer code for Develco Products A/S — used by every manu-
// specific read/write on this vendor.
constexpr std::uint16_t kManuCodeDevelco = 0x1015;

// ── VOC + air-quality decoder (cluster 0xFC03) ────────────────────
//
// Decodes a single u16 attribute report on `manuSpecificDevelcoAirQuality`
// (cluster 0xFC03, attr 0x0000) and emits two payload keys:
//
//   "voc"          — Float, µg/m³ (raw ppb × 4.5 — Sensirion SGP3x note)
//   "air_quality"  — String enum from the AQSZB-110 manual table
//                    {excellent, good, moderate, poor, unhealthy,
//                     out_of_range}
//
// Thresholds (ppb):
//   <= 65    excellent
//   <= 220   good
//   <= 660   moderate
//   <= 2200  poor
//   <= 5500  unhealthy
//   >  5500  out_of_range
//
// z2m-source: lib/develco.ts `develcoModernExtend.voc` +
//             `develcoModernExtend.airQuality`.
bool fz_develco_voc(const DecodedMessage& msg,
                     const FzConverter& self,
                     const PreparedDefinition& def,
                     RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

extern const FzConverter kFzDevelcoVoc;

// ── Fault status (develcoModernExtend.faultStatus, z2m v26.114.0) ──
//
// genBinaryInput reliability (0x0067) -> `reliability` (0 no_fault_detected,
// 7 unreliable_other, 8 process_error) and statusFlags (0x006F) -> `fault`
// (true when the flags are exactly 1, as upstream).
extern const FzConverter kFzDevelcoFaultStatus;

}  // namespace zhc::develco
