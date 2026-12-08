// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara FP400 presence sensor (lumi.models.4447_8295).
// z2m: m.deviceEndpoints "1".."10" (1 the room, 2 the light sensor, 3..10 the sensor's own zones);
//   m.occupancy({endpointNames: ["1"]}) -> occupancy_1, m.illuminance on endpoint 2 -> illuminance_2 (z2m's lux
//   formula, library decoder); the zone endpoints' msOccupancySensing -> occupancy_3 … occupancy_10.
//   Reporting as fp400ShareReporting sets it: room occupancy {0, 3600, 0} on 1, light {10, 3600, 5} on 2.
// Not ported in this task, with the reason: Aqara's private FP400 protocol — clusters 0xFC0A-0xFC0C and 0x0080
//   carried in manufacturer frames 0x8A / 0x8B (fp400Settings: installation, AI and detection settings,
//   absence_timeout, masks, spatial learning; fp400Room / fp400Areas: human_count, activity_state, targets;
//   fp400NativeZones: zone ids, per-zone human_count / sensitivity / timeout, zone editing) and the zone
//   discovery the zone endpoints' reporting depends on (their binds are not made here); identify; OTA;
//   m.skipDefaultResponse (a hub-side reply policy).
// z2m-source: lumi.ts #FP400 (lib/lumi.ts fp400*)
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::lumi {
namespace {
namespace g = ::zhc::generic;
const FzConverter* const kFz[] = { &g::kFzOccupancy, &g::kFzIlluminance };
constexpr ::zhc::EndpointLabel kEp[] = {
    {"1", 1}, {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10} };
#define OCC(n) {"occupancy_" n, ExposeType::Binary, Access::State, nullptr, \
    "Indicates whether the device detected occupancy", nullptr, 0}
constexpr Expose kExp[] = {
    OCC("1"),
    {"illuminance_2", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    OCC("3"), OCC("4"), OCC("5"), OCC("6"), OCC("7"), OCC("8"), OCC("9"), OCC("10"),
};
#undef OCC
constexpr BindingSpec kBind[] = { {1, 0x0406}, {2, 0x0400} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0406, 0x0000, 0x18, 0, 3600, 0, 0},
    {2, 0x0400, 0x0000, 0x21, 10, 3600, 5, 0},
};
constexpr const char* kModels[] = { "lumi.models.4447_8295" };
}  // namespace

extern const PreparedDefinition kDef_FP400{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="FP400", .vendor="Aqara",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .endpoint_map=kEp, .endpoint_map_count=sizeof(kEp)/sizeof(kEp[0]),
};

}  // namespace zhc::devices::lumi
