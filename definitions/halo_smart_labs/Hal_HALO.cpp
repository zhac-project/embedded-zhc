// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: HaloSmartLabs HALO — graduated from generated/ for a parity fix.
// Halo smart smoke & CO detector
// W6-T7b manual merge: the hand port's IAS / environment / light rows kept; + z2m's haloDeviceStatus /
// haloControl / haloSensors (0xFD00..0xFD02, code 0x1201, endpoint 4: alert / test / hush states, room, co_ppm,
// the room write, the hush / test_cycle commands; halo_smart_labs/_shared.cpp). The light's exposes carry z2m's
// `_light` names (the keys were already published so). Deferred: color_light (composite), the haloWeather
// radio (HALO+ only).
// z2m-source: halo_smart_labs.ts #HALO (haloCommonExtend).
//
// Parity fix (was a battery+on/off stub): the generated def dropped the
// entire safety-sensor channel set. z2m's `haloCommonExtend` surfaces,
// via STANDARD clusters / the existing Halo IAS demux converter:
//   * ssIasZone (0x0500) — smoke / tamper / battery_low / test /
//     mains_power_connected on EP1, carbon_monoxide on EP3
//     (decoded by `kFzHaloIasZone`, already implemented in _shared.cpp).
//   * msTemperatureMeasurement (0x0402) → temperature  (kFzTemperature)
//   * msRelativeHumidity       (0x0405) → humidity     (kFzHumidity)
//   * msPressureMeasurement    (0x0403) → pressure     (kFzPressure)
//   * the EP2 colour light (m.light HS, endpointNames:["light"]) →
//     state/brightness/hue/saturation, suffixed `_light` via endpoint_map.
//
#include "definitions/_generic/_shared.hpp"
#include "definitions/halo_smart_labs/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::halo_smart_labs {
namespace {


constexpr const char* kModels_HALO[] = { "halo" };

const FzConverter* const kFz_HALO[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPressure,
    &kFzHaloIasZone,
    // EP2 colour light.
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColor,
    // W6-T7b: z2m haloDeviceStatus / haloControl / haloSensors (endpoint 4).
    &kFzHaloStatus,
    &kFzHaloControl,
    &kFzHaloSensors,
};
const TzConverter* const kTz_HALO[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzBrightness,
    &::zhc::generic::kTzColor,
    &kTzHaloRoom,
    &kTzHaloHush,
    &kTzHaloTestCycle,
};
constexpr const char* kHushWords[] = { "start", "stop" };
constexpr const char* kTestWords[] = { "start", "cancel" };
constexpr Expose kExp_HALO[] = {
    // Safety sensors (ssIasZone demux — EP1/EP3, bare keys).
    { "smoke",                 ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "carbon_monoxide",       ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "tamper",                ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "battery_low",           ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "test",                  ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    { "mains_power_connected", ExposeType::Binary,  ::zhc::Access::State, nullptr, nullptr, nullptr, 0 },
    // Environmental sensors (standard clusters on EP1, bare keys).
    { "temperature",           ExposeType::Numeric, ::zhc::Access::State, "°C", nullptr, nullptr, 0 },
    { "humidity",              ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "pressure",              ExposeType::Numeric, ::zhc::Access::State, "hPa",nullptr, nullptr, 0 },
    { "battery",               ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "voltage",               ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0 },
    // EP2 colour light — runtime-suffixed `_light` via endpoint_map.
    { "state_light",           ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness_light",      ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "hue_light",             ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "saturation_light",      ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    // W6-T7b: custom clusters (endpoint 4).
    { "halo_alert_state", ExposeType::Enum, ::zhc::Access::State, nullptr, "Device state reported by the manufacturer cluster",
      kHaloAlertStates, 15, ::zhc::ExposeCategory::Diagnostic },
    { "room", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "Spoken room name used in Halo announcements", kHaloRooms, 18 },
    { "halo_test_result", ExposeType::Enum, ::zhc::Access::State, nullptr, "Result of the most recent self-test",
      kHaloTestStates, 9, ::zhc::ExposeCategory::Diagnostic },
    { "test_in_progress", ExposeType::Binary, ::zhc::Access::State, nullptr, "Indicates whether a test is running", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "halo_hush_state", ExposeType::Enum, ::zhc::Access::State, nullptr, "Current hush status", kHaloHushStates, 4,
      ::zhc::ExposeCategory::Diagnostic },
    { "hush_active", ExposeType::Binary, ::zhc::Access::State, nullptr, "Indicates whether the alarm is hushed", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
    { "hush", ExposeType::Enum, ::zhc::Access::Set, nullptr, "Start or cancel hush mode", kHushWords, 2 },
    { "test_cycle", ExposeType::Enum, ::zhc::Access::Set, nullptr, "Start or cancel the built-in test", kTestWords, 2 },
    { "co_ppm", ExposeType::Numeric, ::zhc::Access::State, "ppm", "Carbon monoxide level", nullptr, 0,
      ::zhc::ExposeCategory::Diagnostic },
};
constexpr BindingSpec kBind_HALO[] = {
    { 1, 0x0001 },  // genPowerCfg (battery)
    { 1, 0x0402 },  // msTemperatureMeasurement
    { 1, 0x0405 },  // msRelativeHumidity
    { 1, 0x0403 },  // msPressureMeasurement
    { 1, 0x0500 },  // ssIasZone (smoke + diagnostics)
    { 3, 0x0500 },  // ssIasZone (carbon_monoxide)
    { 2, 0x0006 },  // genOnOff   (light)
    { 2, 0x0008 },  // genLevelCtrl (light)
    { 2, 0x0300 },  // lightingColorCtrl (light)
    { 4, 0xFD00 },  // haloDeviceStatus (W6-T7b)
    { 4, 0xFD01 },  // haloControl
    { 4, 0xFD02 },  // haloSensors
};
// z2m configure reads on endpoint 4 (code 0x1201): deviceStatus / room, testStatus / hushStatus, coPpm.
constexpr std::uint8_t kReadStatus[] = { 0x00, 0x00, 0x02, 0x00 };
constexpr std::uint8_t kReadControl[] = { 0x00, 0x00, 0x01, 0x00 };
constexpr std::uint8_t kReadSensors[] = { 0x02, 0x00 };
// W6-T7b fix 1: z2m setupAttributes haloSensors coPpm (INT16) 10 s / 1 h / 1, code 0x1201.
static constexpr const auto& kRep_HALO = ::zhc::shared_tables::kTbl_ReportingSpec_4076d5c7a7ae;
constexpr ConfigStep kSteps_HALO[] = {
    {ConfigStepOp::Read, 4, 0xFD00, 0x00, 0, kReadStatus, sizeof(kReadStatus), 0, 0x1201},
    {ConfigStepOp::Read, 4, 0xFD01, 0x00, 0, kReadControl, sizeof(kReadControl), 0, 0x1201},
    {ConfigStepOp::Read, 4, 0xFD02, 0x00, 0, kReadSensors, sizeof(kReadSensors), 0, 0x1201},
};
static constexpr const auto& kEndpoints_HALO = ::zhc::shared_tables::kTbl_EndpointLabel_7f796e9de49f;

}  // namespace

extern const PreparedDefinition kDef_HALO{
    .zigbee_models=kModels_HALO, .zigbee_models_count=sizeof(kModels_HALO)/sizeof(kModels_HALO[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HALO", .vendor="HaloSmartLabs",
    .meta=nullptr, .exposes=kExp_HALO, .exposes_count=sizeof(kExp_HALO)/sizeof(kExp_HALO[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HALO, .from_zigbee_count=sizeof(kFz_HALO)/sizeof(kFz_HALO[0]),
    .to_zigbee=kTz_HALO, .to_zigbee_count=sizeof(kTz_HALO)/sizeof(kTz_HALO[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings                 = kBind_HALO,
    .bindings_count           = sizeof(kBind_HALO)/sizeof(kBind_HALO[0]),
    .reports                  = kRep_HALO,
    .reports_count            = sizeof(kRep_HALO)/sizeof(kRep_HALO[0]),
    .config_steps             = kSteps_HALO,
    .config_steps_count       = sizeof(kSteps_HALO)/sizeof(kSteps_HALO[0]),
    .endpoint_map             = kEndpoints_HALO,
    .endpoint_map_count       = sizeof(kEndpoints_HALO)/sizeof(kEndpoints_HALO[0]),
    .default_endpoint         = 2,
};

}  // namespace zhc::devices::halo_smart_labs
