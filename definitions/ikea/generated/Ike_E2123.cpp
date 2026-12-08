// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ikea E2123 — SYMFONISK sound remote, gen 2.
// W6-T7a: action as z2m (ikea.ts decoders in ikea/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none).
// m.commandsOnOff({commands:["toggle"]}) (decoder keeps every genOnOff command, as z2m), ikeaMediaCommands,
// ikeaDotsClick({endpointNames:["1","2"], dotsPrefix:true}); deviceEndpoints {"1": 2, "2": 3}. z2m postfixes the
// genOnOff word with the endpoint name (toggle_1 from ep 2); the remote sends it from ep 1 (no name) — not ported.
// z2m-source: ikea.ts #E2123
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"

namespace zhc::devices::ikea {
namespace {
const FzConverter* const kFz[] = {
    ZHC_FZ_COMMANDS_ON_OFF, &kFzIkeaMediaVolume, &kFzIkeaMediaVolumeHold, &kFzIkeaMediaTrack,
    &kFzIkeaDotsRawPrefixed, &kFzIkeaDotsButtonPrefixed,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kModels[] = { "SYMFONISK sound remote gen2" };
constexpr const char* kActions[] = {
    "toggle", "track_previous", "track_next", "volume_up", "volume_down",
    "volume_up_hold", "volume_down_hold", "dots_1_initial_press", "dots_1_long_press", "dots_1_short_release",
    "dots_1_long_release", "dots_1_double_press", "dots_2_initial_press", "dots_2_long_press", "dots_2_short_release",
    "dots_2_long_release", "dots_2_double_press" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0020}, {2, 0x0020}, {3, 0x0020}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {1, 0x0008}, {2, 0x0008}, {3, 0x0008}, {2, 0xFC80}, {3, 0xFC80}, {1, 0x0001} };
constexpr ::zhc::EndpointLabel kEndpoints[] = { {"1", 2}, {"2", 3} };
}  // namespace

extern const PreparedDefinition kDef_E2123{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2123", .vendor="Ikea",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::ikea
