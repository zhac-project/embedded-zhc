// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: CustomDevicesDiy QUAD-ZIG-SW — FUGA compatible switch from Smarthjemmet.dk.
// W6-T7b2: z2m's whole surface from custom_devices_diy/_multi_zig_sw.hpp (shared with the twin definition): button
// actions from genMultistateInput, the voltage battery formula, switch_type_<n>_button_<n> read + write on
// genOnOffSwitchCfg. The generic kFzBattery (z2m does not use fz.battery here) is replaced by z2m's formula.
// Configure: z2m reads genBasic only; the per-endpoint binds of the old port are kept (harmless, the reports are
// what the decoders need).
// z2m-source: custom_devices_diy.ts #QUAD-ZIG-SW
#include "definitions/custom_devices_diy/_multi_zig_sw.hpp"

namespace zhc::devices::custom_devices_diy {
namespace {
namespace mz = multi_zig_sw;
constexpr const char* kModels[] = { "QUAD-ZIG-SW" };
constexpr BindingSpec kBind[] = {
    {1, 0x0001},
    {2, 0x0007}, {3, 0x0007}, {4, 0x0007}, {5, 0x0007},  // genOnOffSwitchCfg
    {2, 0x0012}, {3, 0x0012}, {4, 0x0012}, {5, 0x0012},  // genMultistateInput
};
}  // namespace

extern const PreparedDefinition kDef_QUAD_ZIG_SW{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="QUAD-ZIG-SW", .vendor="CustomDevicesDiy",
    .meta=nullptr, .exposes=mz::kExp, .exposes_count=sizeof(mz::kExp)/sizeof(mz::kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=mz::kFz, .from_zigbee_count=sizeof(mz::kFz)/sizeof(mz::kFz[0]),
    .to_zigbee=mz::kTz, .to_zigbee_count=sizeof(mz::kTz)/sizeof(mz::kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=mz::kEp, .endpoint_map_count=sizeof(mz::kEp)/sizeof(mz::kEp[0]),
};

}  // namespace zhc::devices::custom_devices_diy
