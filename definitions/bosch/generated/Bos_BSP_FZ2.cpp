// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Bosch BSP-FZ2 — Smart plug compact (type F plug).
// Wires the bosch/_shared smart-plug bundle (genOnOff fz/tz +
// seMetering fz, with state/energy/power exposes, and since z2m v26.139.0
// parity auto_off_enabled / auto_off_time on boschEnergyDevice 0xFCA0,
// mfgcode 0x1209).
//
// Gaps vs z2m: reset_energy_meters (seMetering cmd 0x80 mfgcode 0x1209) is
// not yet wired — see docs/BOSCH_PARITY.md.
//
// White-labels: BSP-EZ2 (RBSH-SP-ZB-FR), BSP-GZ2 (RBSH-SP-ZB-GB).
// z2m-source: bosch.ts #BSP-FZ2.
#include "definitions/_generic/_shared.hpp"
#include "definitions/bosch/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_generic/light.hpp"

namespace zhc::devices::bosch {
namespace {
constexpr const char* kModels_BSP_FZ2[] = {
    "RBSH-SP-ZB-EU", "RBSH-SP-ZB-FR", "RBSH-SP-ZB-GB",
};
// boschSmartPlugExtend.electricityMeter(): m.electricityMeter({voltage: false, current: false, power: {change: 1},
// energy: {change: 1}}) — binds, pair reads and reporting on every endpoint with the meter clusters (W6-T3b).
constexpr ReportingSpec kReports_BSP_FZ2[] = {
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 1),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 1),
};
constexpr ConfigStep kSteps_BSP_FZ2[] = {
    ::zhc::generic::kConfigReadStartUpOnOff[0],
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace

extern const PreparedDefinition kDef_BSP_FZ2{
    .zigbee_models           = kModels_BSP_FZ2,
    .zigbee_models_count     = sizeof(kModels_BSP_FZ2)/sizeof(kModels_BSP_FZ2[0]),
    .manufacturer_name_prefix= nullptr,
    .manufacturer_names      = nullptr,
    .manufacturer_names_count= 0,
    .model                   = "BSP-FZ2",
    .vendor                  = "Bosch",
    .meta                    = nullptr,
    .exposes                 = kExposesBoschPlug,
    .exposes_count           = kExposesBoschPlugCount,
    .white_labels            = nullptr,
    .white_labels_count      = 0,
    .from_zigbee             = kFzBoschPlug,
    .from_zigbee_count       = kFzBoschPlugCount,
    .to_zigbee               = kTzBoschPlug,
    .to_zigbee_count         = kTzBoschPlugCount,
    .configure               = nullptr,
    .on_event                = nullptr,
    .bindings                = kBindingsBoschPlug,
    .bindings_count          = kBindingsBoschPlugCount,
    .bindings_optional_count  = 2,   // the meter rows (endpoint 0)
    .reports                  = kReports_BSP_FZ2,
    .reports_count            = sizeof(kReports_BSP_FZ2) / sizeof(kReports_BSP_FZ2[0]),
    // z2m m.onOff({powerOnBehavior, configureReporting}): reads startUpOnOff at configure (W3-T2).
    .config_steps             = kSteps_BSP_FZ2,
    .config_steps_count       = sizeof(kSteps_BSP_FZ2) / sizeof(kSteps_BSP_FZ2[0]),
};

}  // namespace zhc::devices::bosch
