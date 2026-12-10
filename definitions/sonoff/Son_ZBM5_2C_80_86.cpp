// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: sonoff ZBM5-2C-80/86 — per-channel hand port (z2m v26.139.0 parity).
// Zigbee Smart two-channel wall switch (type 80/86)
// z2m-source: sonoff.ts #ZBM5-2C-120 (white label ZBM5-2C-80/86). Tables shared in zbm5.hpp.
#include "definitions/sonoff/zbm5.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace z = ::zhc::sonoff::zbm5;
constexpr const char* kModels_ZBM5_2C_80_86[] = { "ZBM5-2C-80/86" };
}  // namespace

extern const PreparedDefinition kDef_ZBM5_2C_80_86{
    .zigbee_models=kModels_ZBM5_2C_80_86, .zigbee_models_count=sizeof(kModels_ZBM5_2C_80_86)/sizeof(kModels_ZBM5_2C_80_86[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBM5-2C-80/86", .vendor="SONOFF",
    .meta=nullptr, .exposes=z::kExposes2, .exposes_count=sizeof(z::kExposes2)/sizeof(z::kExposes2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=z::kFz, .from_zigbee_count=sizeof(z::kFz)/sizeof(z::kFz[0]),
    .to_zigbee=z::kTz, .to_zigbee_count=sizeof(z::kTz)/sizeof(z::kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=z::kBindings2, .bindings_count=sizeof(z::kBindings2)/sizeof(z::kBindings2[0]),
    .reports=z::kReports2, .reports_count=sizeof(z::kReports2)/sizeof(z::kReports2[0]),
    .config_steps=z::kSteps2, .config_steps_count=sizeof(z::kSteps2)/sizeof(z::kSteps2[0]),
    .endpoint_map=z::kEndpoints2, .endpoint_map_count=sizeof(z::kEndpoints2)/sizeof(z::kEndpoints2[0]),
    .endpoint_skip_keys=z::kSkip, .endpoint_skip_keys_count=sizeof(z::kSkip)/sizeof(z::kSkip[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sonoff
