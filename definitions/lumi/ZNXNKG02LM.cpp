// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNXNKG02LM smart rotary knob H1 (wireless).
// Knob rotation: lumiKnobRotation (z2m v26.125.0 parity, no pressed endpoint).
// z2m-source: lumi.ts #ZNXNKG02LM (lumi.remote.rkba01)
// Presses from genMultistateInput (lumiAction {hold 0, single 1, double 2,
// release 255}); sensitivity (0xFCC0 0x0234) written and read back.
// lumi.dimmer.rcbac2 is not a z2m model; kept as it was (with its light).
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
namespace zhc::devices::lumi {
namespace {
// m.enumLookup sensitivity: 0x0234 u16 {low 720, medium 360, high 180}.
constexpr ::zhc::generic::ZclWriteLookup kSensitivityLut[] = {{"low", 720}, {"medium", 360}, {"high", 180}};
constexpr ::zhc::lumi::LumiSetting kSensitivity{0x0234, 0x21, ::zhc::lumi::LumiSettingKind::Enum, 1, 0,
                                                kSensitivityLut, sizeof(kSensitivityLut) / sizeof(kSensitivityLut[0])};
constexpr TzConverter kTzSensitivity = ::zhc::lumi::lumi_setting_tz("sensitivity", &kSensitivity);
constexpr const char* kSensitivities[] = {"low", "medium", "high"};
// What z2m adds on top of the factory bundle (factories.hpp NoExtras).
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr std::array<const FzConverter*, 5> fz{{
        &::zhc::lumi::kFzLumiKnobRotation,
        &::zhc::lumi::kFzLumiBattery,
        &::zhc::lumi::kFzLumiPreventReset,
        &::zhc::lumi::kFzLumiActionHSDR,    // lumiAction
        &::zhc::lumi::kFzLumiSettingRead,   // sensitivity read-back
    }};
    static constexpr std::array<const TzConverter*, 2> tz{{
        &::zhc::lumi::kTzLumiCommandMode,
        &kTzSensitivity,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<::zhc::lumi::factory::LumiLightOpts{.level=true,.color_temp=false}, X>;
constexpr const char* kModels[] = { "lumi.dimmer.rcbac2", "lumi.remote.rkba01" };
}

// lumiAction's options, then lumiKnobRotation's.
constexpr const char* kActions[] = {
    "hold", "single", "double", "release", "start_rotating", "rotation", "stop_rotating"};
constexpr Expose kExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    ZHC_LUMI_KNOB_ROTATION_EXPOSES,
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Command mode is useful for binding. Event mode is useful for processing.",
     ::zhc::lumi::kLumiCommandModeValues, std::size(::zhc::lumi::kLumiCommandModeValues), ExposeCategory::Config},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Rotation sensitivity", kSensitivities,
     std::size(kSensitivities)},
};

extern const PreparedDefinition kDefZNXNKG02LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNXNKG02LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),.white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    // z2m: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
