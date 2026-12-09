// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Nyce NCZ-3043-HA — ceiling motion sensor (graduated from generated/).
// Ceiling motion sensor
// z2m-source: nyce.ts #NCZ-3043-HA —
//   fromZigbee:[fz.occupancy, fz.humidity, fz.temperature, fz.battery,
//               fz.ias_occupancy_alarm_2],
//   exposes:[e.occupancy(), e.humidity(), e.temperature(), e.battery(),
//            e.battery_low(), e.tamper()].
//
// Fix: the generated def reduced this multi-sensor to battery + generic
// kFzIasZone, silently dropping occupancy/temperature/humidity AND reading
// the wrong zoneStatus bit. z2m decodes occupancy two ways: msOccupancySensing
// 0x0406 (fz.occupancy) and ssIasZone alarm_2 / bit 1 (fz.ias_occupancy_alarm_2
// -> kFzIasMotionAlarm2, NOT the bit-0 kFzIasMotionAlarm). Re-wired all
// channels and corrected the exposes to occupancy/humidity/temperature/
// battery/battery_low/tamper.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::nyce {
namespace {
static constexpr const auto& kFz_NCZ_3043_HA = ::zhc::shared_tables::kTbl_FzPtr_391de8fe582b;

constexpr const char* kModels_NCZ_3043_HA[] = { "3043" };

}  // namespace


static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_a76ac9392890;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_3238a49b64ec;

extern const PreparedDefinition kDef_NCZ_3043_HA{
    .zigbee_models=kModels_NCZ_3043_HA, .zigbee_models_count=sizeof(kModels_NCZ_3043_HA)/sizeof(kModels_NCZ_3043_HA[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="NCZ-3043-HA", .vendor="Nyce",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_NCZ_3043_HA, .from_zigbee_count=sizeof(kFz_NCZ_3043_HA)/sizeof(kFz_NCZ_3043_HA[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::nyce
