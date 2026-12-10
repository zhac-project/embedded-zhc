// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Skydance WZ5_rgb_1 — hand-rewritten for parity (wrong-bundle fix).
// Zigbee & RF 5 in 1 LED controller (RGB mode), TS0503B / _TZB210_zdvrsts8.
// z2m: extend:[tuya.modernExtend.tuyaLight({color:{modes:["hs","xy"]}})] —
// real ZCL color light on genOnOff/genLevelCtrl/lightingColorCtrl, NOT
// a battery+onOff sensor (the auto-generated minimal bundle was wrong).
// z2m-source: skydance.ts #WZ5_rgb_1.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_generic/light.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::skydance {
namespace {

static constexpr const auto& kFz_WZ5_rgb_1 = ::zhc::shared_tables::kTbl_FzPtr_34153cc73a8e;
static constexpr const auto& kTz_WZ5_rgb_1 = ::zhc::shared_tables::kTbl_TzPtr_20b22794e907;
constexpr const char* kModels_WZ5_rgb_1[] = { "TS0503B" };
constexpr const char* kManus_WZ5_rgb_1[]  = { "_TZB210_zdvrsts8" };

constexpr const char* kW6CpobValues[] = {"initial", "previous", "customized"};
constexpr Expose kExp_WZ5_rgb_1[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_xy",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"color_hs",   ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Controls state after power outage: false = on, true = restore previous state. Power-cycle twice to ignore this setting and force on", nullptr, 0, ExposeCategory::Config},
    {"color_power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Power on behavior state", kW6CpobValues, 3, ExposeCategory::Config},
};

static constexpr const auto& kBind_WZ5_rgb_1 = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

}  // namespace

extern const PreparedDefinition kDef_WZ5_rgb_1{
    .zigbee_models=kModels_WZ5_rgb_1, .zigbee_models_count=sizeof(kModels_WZ5_rgb_1)/sizeof(kModels_WZ5_rgb_1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_WZ5_rgb_1, .manufacturer_names_count=sizeof(kManus_WZ5_rgb_1)/sizeof(kManus_WZ5_rgb_1[0]),
    .model="WZ5_rgb_1", .vendor="Skydance",
    .meta=nullptr, .exposes=kExp_WZ5_rgb_1, .exposes_count=sizeof(kExp_WZ5_rgb_1)/sizeof(kExp_WZ5_rgb_1[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WZ5_rgb_1, .from_zigbee_count=sizeof(kFz_WZ5_rgb_1)/sizeof(kFz_WZ5_rgb_1[0]),
    .to_zigbee=kTz_WZ5_rgb_1, .to_zigbee_count=sizeof(kTz_WZ5_rgb_1)/sizeof(kTz_WZ5_rgb_1[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind_WZ5_rgb_1, .bindings_count=sizeof(kBind_WZ5_rgb_1)/sizeof(kBind_WZ5_rgb_1[0]),
};

}  // namespace zhc::devices::skydance
