// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0207 water-leak sensor.
// z2m-source: tuya.ts #TS0207_water_leak_detector.
//   fromZigbee: [fz.ias_water_leak_alarm_1, fz.battery]
//   exposes:    water_leak, battery_low, battery, tamper (no voltage; tamper is also kept for the few names z2m hides it for,
//               the hub cannot vary exposes by manufacturer name)
//   configure:  bind genPowerCfg, reporting.batteryPercentageRemaining {HOUR, MAX, 0} and the read of 0x0021 after it (no try/catch,
//               so both are mandatory).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"

namespace zhc::devices::tuya {
namespace {

// Use the typed water-leak FZ so ZoneStatusChangeNotification bit 0
// surfaces as the "water_leak" expose declared below. The generic
// kFzIasZoneStatusChange would emit "alarm_1" / "alarm_2" instead and
// the UI's water_leak label would never light up. Auto-enroll lives
// at the platform layer (zigbee_mgr::zcl_maybe_respond_ias_enroll) so
// no per-device configure step is required here.
static constexpr const auto& kFz_TS0207 = ::zhc::shared_tables::kTbl_FzPtr_373c13b0beb6;

// FNB54-WTS08ML1.0 / AY222Z / HS222Z: upstream TS0207_water_leak_detector zigbeeModels
// (HS222Z new in v26.126.0..v26.133.0). The separate water-leak def stays
// unregistered: it would race this one for "TS0207" (R10 R09 / D17).
constexpr const char* kModels_TS0207[] = { "TS0207", "FNB54-WTS08ML1.0", "AY222Z", "HS222Z" };

constexpr Expose kExposes_TS0207[] = {
    { "water_leak",   ExposeType::Binary,  ::zhc::Access::State,
      nullptr, nullptr, nullptr, 0 },
    { "tamper",       ExposeType::Binary,  ::zhc::Access::State,
      nullptr, nullptr, nullptr, 0 },
    { "battery_low",  ExposeType::Binary,  ::zhc::Access::State,
      nullptr, nullptr, nullptr, 0 },
    { "battery",      ExposeType::Numeric, ::zhc::Access::State,
      "%",  nullptr, nullptr, 0 },
};

// {1, genPowerCfg}, {1, ssIasZone}: z2m binds genPowerCfg only. ssIasZone stays as the one OPTIONAL last row (bindings_optional_count = 1,
// as TS0202) until the hub's IAS enrolment is hardware-verified, so a refusal does not stop the battery report and read below.
static constexpr const auto& kBindings_TS0207 = ::zhc::shared_tables::kTbl_BindingSpec_75ba2cea3065;

// reporting.batteryPercentageRemaining: HOUR .. MAX (constants.ts repInterval 3600 / 65000), change 0 ...
constexpr ReportingSpec kReports_TS0207[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0},
};
// ... and the read of the attribute right after it.
constexpr std::uint8_t kReadBattery_TS0207[] = { 0x21, 0x00 };
constexpr ConfigStep kConfigSteps_TS0207[] = {
    {ConfigStepOp::Read, 1, 0x0001, 0, 0, kReadBattery_TS0207, sizeof(kReadBattery_TS0207), 0},
};

}  // namespace

static constexpr const auto& kWL_kDef_TS0207 = ::zhc::tuya::z2m_white_labels::kTS0207_water_leak_detector;
extern const PreparedDefinition kDef_TS0207{
    .zigbee_models            = kModels_TS0207,
    .zigbee_models_count      = sizeof(kModels_TS0207)/sizeof(kModels_TS0207[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model                    = "TS0207_water_leak_detector",
    .vendor                   = "Tuya",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS0207,
    .exposes_count            = sizeof(kExposes_TS0207)/sizeof(kExposes_TS0207[0]),
    .white_labels=kWL_kDef_TS0207, .white_labels_count=sizeof(kWL_kDef_TS0207)/sizeof(kWL_kDef_TS0207[0]),
    .from_zigbee              = kFz_TS0207,
    .from_zigbee_count        = sizeof(kFz_TS0207)/sizeof(kFz_TS0207[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS0207,
    .bindings_count           = sizeof(kBindings_TS0207)/sizeof(kBindings_TS0207[0]),
    .bindings_optional_count  = 1,   // the trailing ssIasZone bind (z2m binds genPowerCfg only; earlier ruling keeps it, as TS0202)
    .reports                  = kReports_TS0207,
    .reports_count            = sizeof(kReports_TS0207)/sizeof(kReports_TS0207[0]),
    .config_steps             = kConfigSteps_TS0207,
    .config_steps_count       = sizeof(kConfigSteps_TS0207)/sizeof(kConfigSteps_TS0207[0]),
};

}  // namespace zhc::devices::tuya
