// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart TB26-6 6-gang smart wall switch — hand port of the generated copy.
// z2m-source: zemismart.ts #TB26-6  (fingerprint TS0601 / _TZE200_9mahtqtg, _TZE200_r731zlxk, _TZE204_r731zlxk)
//   fromZigbee: legacy.fz.tuya_switch (DP n -> state_l<n>), toZigbee: legacy.tz.tuya_switch_state
//   (setData bool on DP n), exposes state_l1 … state_l6 (state + set), meta {multiEndpoint},
//   endpoint {l1 … l6: 1} (Tuya datapoints, all on endpoint 1)
//   configure: bind genOnOff on 1, on 2 … 6 only where the endpoint exists (optional rows);
//   powerSource = Mains (single phase). No tuyaBase: no time sync, no magic packet.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::zemismart {
namespace {
constexpr ::zhc::tuya::TuyaDpMapEntry kDp_TB26_6[] = {
    { 1, "state_l1", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 2, "state_l2", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 3, "state_l3", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 4, "state_l4", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "state_l5", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 6, "state_l6", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap_TB26_6{ kDp_TB26_6, sizeof(kDp_TB26_6)/sizeof(kDp_TB26_6[0]) };
constexpr FzConverter kFzDp_TB26_6{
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
    .user_config       = &kMap_TB26_6,
};
constexpr TzConverter kTzDp_TB26_6{
    .key         = nullptr,                // claims any key of the map
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_TB26_6,
};
const FzConverter* const kFz_TB26_6[] = { &kFzDp_TB26_6 };
const TzConverter* const kTz_TB26_6[] = { &kTzDp_TB26_6 };
constexpr const char* kModels_TB26_6[] = { "TS0601" };
constexpr const char* kManus_TB26_6[] = { "_TZE200_9mahtqtg", "_TZE200_r731zlxk", "_TZE204_r731zlxk" };
constexpr Expose kExposes_TB26_6[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l4", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l5", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l6", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_TB26_6[] = {
    {1, 0x0006},
    {2, 0x0006},
    {3, 0x0006},
    {4, 0x0006},
    {5, 0x0006},
    {6, 0x0006},
};
}  // namespace

extern const PreparedDefinition kDef_TB26_6{
    .zigbee_models=kModels_TB26_6, .zigbee_models_count=sizeof(kModels_TB26_6)/sizeof(kModels_TB26_6[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TB26_6, .manufacturer_names_count=sizeof(kManus_TB26_6)/sizeof(kManus_TB26_6[0]),
    .model="TB26-6", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExposes_TB26_6, .exposes_count=sizeof(kExposes_TB26_6)/sizeof(kExposes_TB26_6[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TB26_6, .from_zigbee_count=sizeof(kFz_TB26_6)/sizeof(kFz_TB26_6[0]),
    .to_zigbee=kTz_TB26_6, .to_zigbee_count=sizeof(kTz_TB26_6)/sizeof(kTz_TB26_6[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TB26_6, .bindings_count=sizeof(kBindings_TB26_6)/sizeof(kBindings_TB26_6[0]),
    // Endpoints 2 … 6: z2m binds them only `if (device.getEndpoint(n))`.
    .bindings_optional_count=sizeof(kBindings_TB26_6)/sizeof(kBindings_TB26_6[0]) - 1,
    .power_source_override=0x01,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::zemismart
