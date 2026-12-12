// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (zigbeeModel = TS0105).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kEntries_Gen_TS0105 = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_98eb9cd313d8;
constexpr ::zhc::tuya::TuyaDatapointMap kMap_Gen_TS0105{ kEntries_Gen_TS0105, sizeof(kEntries_Gen_TS0105)/sizeof(kEntries_Gen_TS0105[0]) };
constexpr FzConverter kFzDp_Gen_TS0105{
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
    .user_config       = &kMap_Gen_TS0105,
};
constexpr TzConverter kTzDp_Gen_TS0105{
    .key         = nullptr,
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap_Gen_TS0105,
};
const TzConverter* const kTz_Gen_TS0105[] = { &kTzDp_Gen_TS0105 };
const FzConverter* const kFzGen_TS0105[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp_Gen_TS0105,
};
constexpr const char* kModelsGen_TS0105[] = { "TS0105" };
// Task 57 (z2m tuya.ts:24200-24216): three STATE_SET switches state_l1..l3 on DP1..3, tuyaBase only (no `action`, no bindings).
constexpr Expose kAutoExposes[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
}

extern const PreparedDefinition kDefGen_TS0105{
    .zigbee_models=kModelsGen_TS0105,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0105",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_TS0105,.from_zigbee_count=sizeof(kFzGen_TS0105)/sizeof(kFzGen_TS0105[0]),
    .to_zigbee=kTz_Gen_TS0105,.to_zigbee_count=sizeof(kTz_Gen_TS0105)/sizeof(kTz_Gen_TS0105[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
};
}
