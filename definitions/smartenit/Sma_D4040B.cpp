// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Smartenit 4040B — wireless metering 30A dual-load switch (z2m v26.139.0 parity).
// z2m-source: smartenit.ts #4040B — fz.on_off, fz.metering; endpoint: {l1: 1, l2: 2};
//             exposes switch(l1) + switch(l2) + power + energy; configure binds genOnOff + seMetering
//             on endpoints 1 and 2.
//
// Each load is its own key, as z2m exposes them: state_l1 / state_l2 (z2m's definition has no
// meta.multiEndpoint, so its fz.on_off publishes a bare `state` that matches neither expose; the
// keys follow the exposes). power / energy stay bare (endpoint_skip_keys).
// z2m saves seMetering divisor 100000 / multiplier 1 on endpoint 2 at configure (the device does not
// answer the read): pinned there, so endpoint 2's energy is / 100000 and its power × 1000 / 100000;
// endpoint 1 gets no divisor and stays as reported, as in z2m (metering.hpp).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::smartenit {
namespace {
constexpr ::zhc::generic::MeterPin kMeterPin[] = { {0x0302, 1, 100000, 2} };
constexpr ::zhc::generic::MeterPins kMeterPins{kMeterPin, sizeof(kMeterPin) / sizeof(kMeterPin[0])};
constexpr FzConverter kFzMeter = ::zhc::generic::metering_fz(&kMeterPins);
const FzConverter* const kFz_D4040B[] = {
    &::zhc::generic::kFzOnOff,
    &kFzMeter,
};
static constexpr const auto& kTz_D4040B = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_D4040B[] = { "ZBMLC30" };

static constexpr const auto& kEndpoints_D4040B = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip_D4040B[] = { "power", "energy" };
constexpr Expose kExposes_D4040B[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};

constexpr BindingSpec kBindings_D4040B[] = {
    {1, 0x0006},  // genOnOff   ep1 (l1)
    {1, 0x0702},  // seMetering ep1
    {2, 0x0006},  // genOnOff   ep2 (l2)
    {2, 0x0702},  // seMetering ep2
};

}  // namespace

extern const PreparedDefinition kDef_D4040B{
    .zigbee_models=kModels_D4040B, .zigbee_models_count=sizeof(kModels_D4040B)/sizeof(kModels_D4040B[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4040B", .vendor="Smartenit",
    .meta=nullptr, .exposes=kExposes_D4040B, .exposes_count=sizeof(kExposes_D4040B)/sizeof(kExposes_D4040B[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D4040B, .from_zigbee_count=sizeof(kFz_D4040B)/sizeof(kFz_D4040B[0]),
    .to_zigbee=kTz_D4040B, .to_zigbee_count=sizeof(kTz_D4040B)/sizeof(kTz_D4040B[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_D4040B, .bindings_count=sizeof(kBindings_D4040B)/sizeof(kBindings_D4040B[0]),
    .endpoint_map=kEndpoints_D4040B, .endpoint_map_count=sizeof(kEndpoints_D4040B)/sizeof(kEndpoints_D4040B[0]),
    .endpoint_skip_keys=kSkip_D4040B, .endpoint_skip_keys_count=sizeof(kSkip_D4040B)/sizeof(kSkip_D4040B[0]),
};

}  // namespace zhc::devices::smartenit
