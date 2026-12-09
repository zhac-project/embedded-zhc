// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: SNTZ009 water leak sensor.
// z2m-source: tuya.ts #SNTZ009 — legacy.fromZigbee.tuya_water_leak: dataPoints.waterLeak (101) → water_leak.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr const char* kModels[] = { "q9mpfhw" };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries[] = {
    { 101, "water_leak", ::zhc::TuyaDpType::Bool, 1, nullptr, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap{ kEntries, sizeof(kEntries) / sizeof(kEntries[0]) };
constexpr FzConverter kFzDp{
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
    .user_config       = &kMap,
};
const FzConverter* const kFz[] = { &kFzDp };
constexpr Expose kExposes[] = {
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak", nullptr, 0},
};
}
extern const PreparedDefinition kDefSNTZ009{
    .zigbee_models=kModels,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="SNTZ009",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
