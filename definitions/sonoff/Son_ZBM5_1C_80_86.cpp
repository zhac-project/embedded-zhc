// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: sonoff ZBM5-1C-80/86 — one-gang hand port (z2m v26.139.0 parity).
// Zigbee Smart one-channel wall switch (type 80/86)
// z2m-source: sonoff.ts #ZBM5-1C-120 (white label ZBM5-1C-80/86). Tables shared in zbm5.hpp.
#include "definitions/sonoff/zbm5.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace z = ::zhc::sonoff::zbm5;
constexpr const char* kModels_ZBM5_1C_80_86[] = { "ZBM5-1C-80/86" };
}  // namespace

extern const PreparedDefinition kDef_ZBM5_1C_80_86{
    .zigbee_models=kModels_ZBM5_1C_80_86, .zigbee_models_count=sizeof(kModels_ZBM5_1C_80_86)/sizeof(kModels_ZBM5_1C_80_86[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBM5-1C-80/86", .vendor="SONOFF",
    .meta=nullptr, .exposes=z::kExposes1, .exposes_count=sizeof(z::kExposes1)/sizeof(z::kExposes1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=z::kFz, .from_zigbee_count=sizeof(z::kFz)/sizeof(z::kFz[0]),
    .to_zigbee=z::kTz, .to_zigbee_count=sizeof(z::kTz)/sizeof(z::kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=z::kBindings1, .bindings_count=sizeof(z::kBindings1)/sizeof(z::kBindings1[0]),
    .reports=z::kReports1, .reports_count=sizeof(z::kReports1)/sizeof(z::kReports1[0]),
    .config_steps=z::kSteps1, .config_steps_count=sizeof(z::kSteps1)/sizeof(z::kSteps1[0]),
};

}  // namespace zhc::devices::sonoff
