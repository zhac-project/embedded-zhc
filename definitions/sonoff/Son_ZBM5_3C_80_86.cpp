// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: sonoff ZBM5-3C-80/86 — per-channel hand port (z2m v26.139.0 parity).
// Zigbee Smart three-channel wall switch (type 80/86)
// z2m-source: sonoff.ts #ZBM5-3C-120 (white label ZBM5-3C-80/86). Tables shared in zbm5.hpp.
#include "definitions/sonoff/zbm5.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace z = ::zhc::sonoff::zbm5;
constexpr const char* kModels_ZBM5_3C_80_86[] = { "ZBM5-3C-80/86" };
}  // namespace

extern const PreparedDefinition kDef_ZBM5_3C_80_86{
    .zigbee_models=kModels_ZBM5_3C_80_86, .zigbee_models_count=sizeof(kModels_ZBM5_3C_80_86)/sizeof(kModels_ZBM5_3C_80_86[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBM5-3C-80/86", .vendor="SONOFF",
    .meta=nullptr, .exposes=z::kExposes3, .exposes_count=sizeof(z::kExposes3)/sizeof(z::kExposes3[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=z::kFz, .from_zigbee_count=sizeof(z::kFz)/sizeof(z::kFz[0]),
    .to_zigbee=z::kTz, .to_zigbee_count=sizeof(z::kTz)/sizeof(z::kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=z::kBindings3, .bindings_count=sizeof(z::kBindings3)/sizeof(z::kBindings3[0]),
    .reports=z::kReports3, .reports_count=sizeof(z::kReports3)/sizeof(z::kReports3[0]),
    .config_steps=z::kSteps3, .config_steps_count=sizeof(z::kSteps3)/sizeof(z::kSteps3[0]),
    .endpoint_map=z::kEndpoints3, .endpoint_map_count=sizeof(z::kEndpoints3)/sizeof(z::kEndpoints3[0]),
    .endpoint_skip_keys=z::kSkip, .endpoint_skip_keys_count=sizeof(z::kSkip)/sizeof(z::kSkip[0]),
    .endpoint_action_value_suffix=true,
};

}  // namespace zhc::devices::sonoff
