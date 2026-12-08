// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Bosch BSP-FD — Smart plug compact (type G, RBSH-SP2-ZB-EU).
// Was mis-classed as a Light (state/brightness/color_temp) and decoded
// nothing the device sends. Re-targeted to the bosch/_shared smart-plug
// bundle: genOnOff fz/tz + seMetering fz, exposing state/energy/power —
// same bundle as BSP-FZ2. z2m adds onOff + electricityMeter.
// auto_off_enabled / auto_off_time (boschEnergyDevice 0xFCA0) come with the
// bundle since z2m v26.139.0 parity.
// Gaps vs z2m: led_brightness / energy_saving_mode (boschGeneralEnergyDevice
// 0xFCA0) + reset_energy_meters (seMetering cmd 0x80 mfgcode 0x1209) are
// manuSpec — see BOSCH_PARITY.md.
// z2m-source: bosch.ts #BSP-FD.
#include "definitions/_generic/_shared.hpp"
#include "definitions/bosch/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::bosch {
namespace {


constexpr const char* kModels_BSP_FD[] = { "RBSH-SP2-ZB-EU" };

// boschSmartPlugExtend.electricityMeter(): m.electricityMeter({voltage: false, current: false, power: {change: 1},
// energy: {change: 1}}) — binds, pair reads and reporting on every endpoint with the meter clusters (W6-T3b).
constexpr ReportingSpec kReports_BSP_FD[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 1),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 1),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0001, 0x25, 10, 65000, 100),   // producedEnergy: true
};
constexpr ConfigStep kSteps_BSP_FD[] = {
    ::zhc::generic::kConfigReadStartUpOnOff[0],
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
constexpr Expose kExposes_BSP_FD[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},   // = kExposesBoschPlug
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    kExposeBoschAutoOffEnabled,
    kExposeBoschAutoOffTime,
    ::zhc::generic::kExposePowerOnBehavior,
    {"produced_energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
}  // namespace

extern const PreparedDefinition kDef_BSP_FD{
    .zigbee_models=kModels_BSP_FD, .zigbee_models_count=sizeof(kModels_BSP_FD)/sizeof(kModels_BSP_FD[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BSP-FD", .vendor="Bosch",
    .meta=nullptr, .exposes=kExposes_BSP_FD, .exposes_count=sizeof(kExposes_BSP_FD)/sizeof(kExposes_BSP_FD[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzBoschPlug, .from_zigbee_count=kFzBoschPlugCount,
    .to_zigbee=kTzBoschPlug, .to_zigbee_count=kTzBoschPlugCount,
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBindingsBoschPlug,
    .bindings_count           = kBindingsBoschPlugCount,
    .bindings_optional_count  = 2,   // the meter rows (endpoint 0)
    .reports                  = kReports_BSP_FD,
    .reports_count            = sizeof(kReports_BSP_FD) / sizeof(kReports_BSP_FD[0]),
    // z2m m.onOff({powerOnBehavior, configureReporting}): reads startUpOnOff at configure (W3-T2).
    .config_steps             = kSteps_BSP_FD,
    .config_steps_count       = sizeof(kSteps_BSP_FD) / sizeof(kSteps_BSP_FD[0]),
};

}  // namespace zhc::devices::bosch
