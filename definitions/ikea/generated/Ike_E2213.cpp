// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ikea E2213 — SOMRIG shortcut button.
// W6-T7a: action as z2m (ikea.ts decoders in ikea/_shared); the generated `state` expose + genOnOff
// state / write converters are gone (a remote: z2m has none).
// ikeaDotsClick({endpointNames:["1","2"]}); deviceEndpoints {"1": 1, "2": 2}.
// z2m-source: ikea.ts #E2213
#include "definitions/ikea/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ikea {
namespace {
const FzConverter* const kFz[] = {
    &kFzIkeaDotsRaw, &kFzIkeaDotsButton,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kModels[] = { "SOMRIG shortcut button" };
constexpr const char* kActions[] = {
    "1_initial_press", "1_long_press", "1_short_release", "1_long_release", "1_double_press",
    "2_initial_press", "2_long_press", "2_short_release", "2_long_release", "2_double_press" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
constexpr BindingSpec kBind[] = { {1, 0x0020}, {2, 0x0020}, {1, 0xFC80}, {2, 0xFC80}, {1, 0x0001} };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_9ccf865c25ae;
}  // namespace

extern const PreparedDefinition kDef_E2213{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2213", .vendor="Ikea",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::ikea
