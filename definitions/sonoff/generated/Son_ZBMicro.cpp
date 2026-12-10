// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF ZBMicro (Zigbee USB repeater plug), hand-kept (was auto-generated); SONOFF + MiBoxer parity round
// (2026-12-10, task 6). z2m: m.onOff() (state, power_on_behavior), rf_turbo_mode (m.binary on radioPowerWithManuCode,
// 0xFC11 0x0012 INT16 with manufacturer code 0x1286: on 0x14, off 0x09, written with default responses) and
// sonoffExtend.inchingControlSet(). z2m's configure binds genOnOff, reports onOff {1, 1800, 0}, reads
// radioPowerWithManuCode (code 0x1286); m.onOff's own configure then replaces the report with {MIN, MAX, 1} = {0, 65000, 1}
// (index.ts:296: the definition's configure runs first) and reads onOff and startUpOnOff, so only the final entry is sent.
// Deferred: GET of the settings, OTA.
// z2m-source: sonoff.ts #ZBMicro.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light.hpp"   // kExposePowerOnBehavior
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace g = ::zhc::generic;
namespace s = ::zhc::sonoff;
constexpr const char* kModels_ZBMicro[] = { "ZBMicro" };
constexpr s::EwelinkCfg kCfg{ s::kEwRfTurboMode };
constexpr FzConverter kFzEw = s::ewelink_fz(&kCfg);
const FzConverter* const kFz_ZBMicro[] = { &g::kFzOnOff, &g::kFzPowerOnBehavior1, &kFzEw };
const TzConverter* const kTz_ZBMicro[] = { &g::kTzOnOff, &g::kTzPowerOnBehavior1, &s::kTzEwRfTurbo, &s::kTzEwInching };
constexpr Expose kExposes_ZBMicro[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    g::kExposePowerOnBehavior,
    {"rf_turbo_mode", ExposeType::Binary, Access::StateSet, nullptr, "Enable/disable Radio power turbo mode", nullptr, 0,
     ExposeCategory::Config},
    ZHC_EW_INCHING_EXPOSE("3599.5"),
};
constexpr BindingSpec kBindings_ZBMicro[] = { {1, 0x0006} };
constexpr ReportingSpec kReports_ZBMicro[] = { {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0} };
constexpr ConfigStep kSteps_ZBMicro[] = {
    s::ew_read<0x0000, 0x4003>(0x0006),
    s::ew_read<0x0012>(0xFC11, 0x1286),
};
}  // namespace

extern const PreparedDefinition kDef_ZBMicro{
    .zigbee_models=kModels_ZBMicro, .zigbee_models_count=sizeof(kModels_ZBMicro)/sizeof(kModels_ZBMicro[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZBMicro", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_ZBMicro, .exposes_count=sizeof(kExposes_ZBMicro)/sizeof(kExposes_ZBMicro[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZBMicro, .from_zigbee_count=sizeof(kFz_ZBMicro)/sizeof(kFz_ZBMicro[0]),
    .to_zigbee=kTz_ZBMicro, .to_zigbee_count=sizeof(kTz_ZBMicro)/sizeof(kTz_ZBMicro[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ZBMicro, .bindings_count=sizeof(kBindings_ZBMicro)/sizeof(kBindings_ZBMicro[0]),
    .reports=kReports_ZBMicro, .reports_count=sizeof(kReports_ZBMicro)/sizeof(kReports_ZBMicro[0]),
    .config_steps=kSteps_ZBMicro, .config_steps_count=sizeof(kSteps_ZBMicro)/sizeof(kSteps_ZBMicro[0]),
};

}  // namespace zhc::devices::sonoff
