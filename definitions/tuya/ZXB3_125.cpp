// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SMTONOFF ZXB3-125 three-phase breaker (TS0601 / `_TZE204_wbhaespm` with applicationVersion 74).
// z2m-source: tuya.ts #ZXB3-125 (:14375-14509).
//
// The same hardware family as the SUTON STB3L-125-ZJ (Gen__TZE204_wbhaespm.cpp) and the same datapoint list, with one difference: the phase
// blobs on DP6 / 7 / 8 are phase c / b / a here (tuya.ts:14485-14487), a / b / c on the STB3L. z2m tells the two apart by a fingerprint with
// `priority: 1` (applicationVersion 74, hardwareVersion 1, endpoints 1 and 242). The hub passes the Basic applicationVersion to
// find_definition and nothing else (zhac_adapter.cpp), so this fingerprint is that version: EndpointLayout without endpoints (the HOBEIAN
// ZG-101Z/D pattern) checks the version alone, and the definition has no manufacturer names, so no other pass can reach it. A host that
// passes the endpoint list too gets the same answer. Not checkable here: hardwareVersion 1 (EndpointLayout has no such field).
// Tied to tuya.ts:14485-14512; when the STB3L rows change (Gen__TZE204_wbhaespm.cpp), change these too.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries_ZXB3_125[] = {
    // phaseVariant2WithPhase("c" | "b" | "a") (tuya.ts:14485-14487): DP6 is phase c, DP8 phase a.
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &::zhc::tuya::kTuyaPhaseKeysC),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &::zhc::tuya::kTuyaPhaseKeysB),
    ::zhc::tuya::dp::phase_variant2_with_phase(8, &::zhc::tuya::kTuyaPhaseKeysA),
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    // z2m threshold_2 / threshold_3 (tuya.ts:14488-14508): a row for every key, so every record writes.
    ::zhc::tuya::dp::threshold_2(17, &::zhc::tuya::kTuyaThreshold2),
    ::zhc::tuya::dp::threshold_3(18, &::zhc::tuya::kTuyaThreshold3),
    { 21, "leakage_test", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 102, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    ::zhc::tuya::dp::fault_bitmap(9, "faults", &::zhc::tuya::kTuyaCircuitBreakerFaultTable),   // z2m circuitBreakerFaults (tuya.ts:14488)
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_ZXB3_125{ kEntries_ZXB3_125, sizeof(kEntries_ZXB3_125)/sizeof(kEntries_ZXB3_125[0]) };
constexpr FzConverter kFzDp_ZXB3_125{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap_ZXB3_125,
};
const FzConverter* const kFz_ZXB3_125[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_ZXB3_125,
};
constexpr TzConverter kTzDp_ZXB3_125{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_ZXB3_125,
};
const TzConverter* const kTz_ZXB3_125[] = { &kTzDp_ZXB3_125 };
// Same exposes as the STB3L-125-ZJ (tuya.ts:14405-14477 = :14254-14327 but for two descriptions).
static constexpr const auto& kExposes_ZXB3_125 = ::zhc::shared_tables::kTbl_Expose_465fab20b5b1;
constexpr EndpointLayout kApp74{ nullptr, 0, 74 };
constexpr FingerprintPair kFp_ZXB3_125[] = { {"TS0601", "_TZE204_wbhaespm", &kApp74} };
}  // namespace

extern const PreparedDefinition kDef_ZXB3_125{
    .zigbee_models=nullptr,.zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZXB3-125",.vendor="SMTONOFF",
    .meta=nullptr,.exposes=kExposes_ZXB3_125,.exposes_count=sizeof(kExposes_ZXB3_125)/sizeof(kExposes_ZXB3_125[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz_ZXB3_125,
    .from_zigbee_count=sizeof(kFz_ZXB3_125)/sizeof(kFz_ZXB3_125[0]),
    .to_zigbee=kTz_ZXB3_125,
    .to_zigbee_count=sizeof(kTz_ZXB3_125)/sizeof(kTz_ZXB3_125[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .fingerprints=kFp_ZXB3_125,
    .fingerprints_count=sizeof(kFp_ZXB3_125)/sizeof(kFp_ZXB3_125[0]) };
}  // namespace zhc::devices::tuya
