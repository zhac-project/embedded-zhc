// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Livolo TI0001-switch-2gang — hand port (z2m v26.139.0 parity).
// Zigbee Switch 2 gang
// z2m-source: livolo.ts #TI0001-switch-2gang
//   fromZigbee [fzLocal.livolo_new_switch_state_2gang], toZigbee [tzLocal.livolo_socket_switch_on_off]
//   exposes switch left / right, endpoint {left: 6, right: 6}, extend [mLocal.poll()]
//
// The decoder already names both gangs (state_left / state_right from the genPowerCfg raw frame);
// both live on endpoint 6, so writes go there (default_endpoint) and no endpoint map is needed.
// z2m binds nothing (the port bound genOnOff on endpoint 1). Deferred: the 300 s keep-alive poll
// (a genOnOff toggle from source endpoint 8) and the genOnOff toggle / moveToLevelWithOnOff
// channel prelude z2m sends before each write (one frame per write here).
#include "definitions/_generic/_shared.hpp"
#include "definitions/livolo/_shared.hpp"

namespace zhc::devices::livolo {
namespace {
const FzConverter* const kFz_TI0001_switch_2gang[] = {
    &::zhc::devices::livolo::kFzLivoloNewSwitchState2Gang,
};
const TzConverter* const kTz_TI0001_switch_2gang[] = {
    &::zhc::devices::livolo::kTzLivoloState,
};
constexpr const char* kModels_TI0001_switch_2gang[] = { "TI0001-switch-2gang" };
constexpr Expose kExposes_TI0001_switch_2gang[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
}  // namespace

extern const PreparedDefinition kDef_TI0001_switch_2gang{
    .zigbee_models=kModels_TI0001_switch_2gang, .zigbee_models_count=sizeof(kModels_TI0001_switch_2gang)/sizeof(kModels_TI0001_switch_2gang[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TI0001-switch-2gang", .vendor="Livolo",
    .meta=nullptr, .exposes=kExposes_TI0001_switch_2gang, .exposes_count=sizeof(kExposes_TI0001_switch_2gang)/sizeof(kExposes_TI0001_switch_2gang[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TI0001_switch_2gang, .from_zigbee_count=sizeof(kFz_TI0001_switch_2gang)/sizeof(kFz_TI0001_switch_2gang[0]),
    .to_zigbee=kTz_TI0001_switch_2gang, .to_zigbee_count=sizeof(kTz_TI0001_switch_2gang)/sizeof(kTz_TI0001_switch_2gang[0]),
    .configure=nullptr, .on_event=nullptr,
    .default_endpoint=6,
};

}  // namespace zhc::devices::livolo
