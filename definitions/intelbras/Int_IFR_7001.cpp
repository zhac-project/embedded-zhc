// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Intelbras IFR 7001 smart mortise door lock (fingerprint TY0A01 / _TYST12_snr3p274).
// z2m speaks a private protocol on cluster 0xEF00 (custom cluster "intelbrasLock"): every frame is
// AES-128-ECB encrypted with a session key the converter negotiates with the lock (startSession at
// configure and again on any decryption failure), keeps per device, and uses to answer the lock from its
// fromZigbee converter. Lock state, battery, sound volume, access actions and credential enrolment all ride
// inside that session.
// Deferred, with the reason: the whole protocol. The library has no cipher, keeps no per-device session
// key, and a fromZigbee converter cannot send the replies the session needs. This definition gives the
// lock its identity and claims its 0xEF00 frames so the hub does not publish their ciphertext as raw
// Tuya datapoints; it exposes nothing it cannot decode.
// z2m-source: intelbras.ts #IFR 7001
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::intelbras {
namespace {
bool fz_ignore_ciphertext(std::span<const TuyaDpRecord>, const DecodedMessage&, const FzConverter&,
                          const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    return true;
}
constexpr FzConverter kFzSession{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = fz_ignore_ciphertext }, .user_config = nullptr,
};
// The same frames when they do not parse as datapoints (ZCL family).
constexpr FzConverter kFzSessionZcl{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = ::zhc::generic::fz_ignore }, .user_config = nullptr,
};
const FzConverter* const kFz[] = { &kFzSession, &kFzSessionZcl };
constexpr FingerprintPair kFp[] = { {"TY0A01", "_TYST12_snr3p274"} };
}  // namespace

extern const PreparedDefinition kDef_IFR_7001{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IFR 7001", .vendor="Intelbras",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::intelbras
