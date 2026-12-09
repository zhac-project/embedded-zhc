// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ledvance 4058075729025 SMART+ lamp E27 RGBTW, graduated from the generated
// ColorCTLight copy: z2m v26.114.0 (#13322) adds power_on_behavior
// (ledvanceLight({powerOnBehavior: true}), genOnOff startUpOnOff 0x4003).
// z2m-source: ledvance.ts #4058075729025.
#include "definitions/_generic/_shared.hpp"
#include "definitions/ledvance/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ledvance {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_eb243901e890;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_e9be20ab669e;
constexpr const char* kOpts7[] = { "off", "on", "toggle", "previous" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", nullptr, nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"color_x", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_y", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"hue", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"saturation", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kOpts7, 4, ExposeCategory::Config},
};
constexpr const char* kM[] = { "A60 RGBW T" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;
}  // namespace

extern const PreparedDefinition kDefLedvance_4058075729025{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="4058075729025", .vendor="Ledvance",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::ledvance
