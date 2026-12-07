// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Hej GLSK3ZB-1713 — per-channel hand port (z2m v26.139.0 parity).
// Goqual 3 gang Switch
// z2m-source: hej.ts #GLSK3ZB-1713
//   m.deviceEndpoints({endpoints: {top: 1, center: 2, bottom: 3}})
//   m.onOff({configureReporting: false, endpointNames: ["top", "center", "bottom"], powerOnBehavior: false})
//
// Each channel is its own key, as z2m names it: state_<label>.
// configureReporting: false — z2m configures nothing; the port's genOnOff bind is kept.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::hej {
namespace {
const FzConverter* const kFz_GLSK3ZB_1713[] = {
    &::zhc::generic::kFzOnOff,
};
const TzConverter* const kTz_GLSK3ZB_1713[] = {
    &::zhc::generic::kTzOnOff,
};
constexpr const char* kModels_GLSK3ZB_1713[] = { "HejSW03" };

constexpr ::zhc::EndpointLabel kEndpoints_GLSK3ZB_1713[] = { {"top", 1}, {"center", 2}, {"bottom", 3} };
constexpr Expose kExposes_GLSK3ZB_1713[] = {
    {"state_top", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_bottom", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
};
constexpr BindingSpec kBindings_GLSK3ZB_1713[] = { {1, 0x0006} };
}  // namespace

extern const PreparedDefinition kDef_GLSK3ZB_1713{
    .zigbee_models=kModels_GLSK3ZB_1713, .zigbee_models_count=sizeof(kModels_GLSK3ZB_1713)/sizeof(kModels_GLSK3ZB_1713[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GLSK3ZB-1713", .vendor="Hej",
    .meta=nullptr, .exposes=kExposes_GLSK3ZB_1713, .exposes_count=sizeof(kExposes_GLSK3ZB_1713)/sizeof(kExposes_GLSK3ZB_1713[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_GLSK3ZB_1713, .from_zigbee_count=sizeof(kFz_GLSK3ZB_1713)/sizeof(kFz_GLSK3ZB_1713[0]),
    .to_zigbee=kTz_GLSK3ZB_1713, .to_zigbee_count=sizeof(kTz_GLSK3ZB_1713)/sizeof(kTz_GLSK3ZB_1713[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_GLSK3ZB_1713, .bindings_count=sizeof(kBindings_GLSK3ZB_1713)/sizeof(kBindings_GLSK3ZB_1713[0]),
    .endpoint_map=kEndpoints_GLSK3ZB_1713, .endpoint_map_count=sizeof(kEndpoints_GLSK3ZB_1713)/sizeof(kEndpoints_GLSK3ZB_1713[0]),
};

}  // namespace zhc::devices::hej
