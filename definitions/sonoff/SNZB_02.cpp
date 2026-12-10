// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sonoff SNZB-02 / eWeLink RHK08 temperature & humidity sensor.
//
// z2m-source: sonoff.ts #SNZB-02.  z2m exposes:
//     e.battery(), e.temperature(), e.humidity(), e.battery_voltage()
//   fromZigbee: [fz.SNZB02_temperature, fz.humidity, fz.battery]
//
// The auto-generated def (definitions/sonoff/generated/Son_SNZB_02.cpp)
// lowered only `ewelinkBattery()` and so surfaced battery + voltage but
// dropped the device's primary purpose — temperature and humidity. A
// TH sensor that reports neither is broken, so this is graduated to a
// hand-maintained Tier-2 parent override.
//
// fz.SNZB02_temperature (sonoff.ts:1671) is fz.temperature (measuredValue / 100.0)
// published only when -33 < t < 100 °C, guarding the SNZB-02's occasional garbage
// reports (z2m issue #13640); fz.humidity (fromZigbee.ts:498) publishes only 0..100 %
// (issue #798). Both are ported (ewelink.hpp). Configure (sonoff.ts:9333): bind
// temperature, humidity, battery; report temperature {30 s, 1 h, 0.2 °C}, humidity
// {30 s, 1 h, 1 %}, battery voltage and percentage {1 h, MAX, 0}, both read after
// their reporting (reporting.ts:60-68).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {

constexpr const char* kModels_SNZB_02[] = {
    "TH01", "SNZB-02", "CK-TLSR8656-SS5-01(7014)",
};

static constexpr const auto& kExposes_SNZB_02 = ::zhc::shared_tables::kTbl_Expose_13f97ebf5e4a;

const FzConverter* const kFz_SNZB_02[] = {
    &::zhc::sonoff::kFzEwTemperatureSane, &::zhc::sonoff::kFzEwHumiditySane, &::zhc::generic::kFzBattery,
};

static constexpr const auto& kBindings_SNZB_02 = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;

// z2m runs the whole block in try / catch ("Not required for all", issue 5562): a unit that refuses a bind or a report does not
// fail the configure. Every bind and report is optional here (bindings_optional_count, kReportFlagOptional).
constexpr ReportingSpec kReports_SNZB_02[] = {
    { 1, 0x0402, 0x0000, 0x29, 30, 3600, 20, 0, kReportFlagOptional },
    { 1, 0x0405, 0x0000, 0x21, 30, 3600, 100, 0, kReportFlagOptional },
    { 1, 0x0001, 0x0020, 0x20, 3600, 65000, 0, 0, kReportFlagOptional },
    { 1, 0x0001, 0x0021, 0x20, 3600, 65000, 0, 0, kReportFlagOptional },
};
constexpr ConfigStep kSteps_SNZB_02[] = { ::zhc::sonoff::kEwReadVoltStep, ::zhc::sonoff::kEwReadPctStep };

constexpr WhiteLabel kWhiteLabels_SNZB_02[] = {
    { "eWeLink", "RHK08" },
    { "eWeLink", "SNZB-02_eWeLink" },
    { "eWeLink", "CK-TLSR8656-SS5-01(7014)" },
    { "Zbeacon", "TH01" },
};

}  // namespace

// z2m fingerprints (sonoff.ts:9288-9310): eWeLink units that reuse the button's (WB01), the contact sensor's (DS01) and a
// generic (66666) model id on a temperature sensor, told apart by their simple descriptor (device id 770, clusters 0 3
// 1026 1029 1, output 3); and the Zbeacon TH01 by name alone. Rows with a layout match only when the host passes the
// device's endpoints (the hub does not yet): without them WB01 / DS01 stay on SNZB-01 / SNZB-04 (their zigbeeModel).
namespace {
constexpr std::uint16_t kThIn[]  = {0, 3, 1026, 1029, 1};
constexpr std::uint16_t kThOut[] = {3};
constexpr EndpointFingerprint kThEp[] = { {1, 260, 770, kThIn, 5, kThOut, 1} };
constexpr EndpointLayout kThLayout{kThEp, 1};
}  // namespace
constexpr FingerprintPair kFp_SNZB_02[] = {
    {"WB01", "eWeLink", &kThLayout}, {"66666", "eWeLink", &kThLayout}, {"DS01", "eWeLink", &kThLayout},
    {"TH01", "Zbeacon"},
};

extern const PreparedDefinition kDef_SNZB_02{
    .zigbee_models            = kModels_SNZB_02,
    .zigbee_models_count      = sizeof(kModels_SNZB_02)/sizeof(kModels_SNZB_02[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model                    = "SNZB-02",
    .vendor                   = "SONOFF",
    .meta                     = nullptr,
    .exposes                  = kExposes_SNZB_02,
    .exposes_count            = sizeof(kExposes_SNZB_02)/sizeof(kExposes_SNZB_02[0]),
    .white_labels             = kWhiteLabels_SNZB_02,
    .white_labels_count       = sizeof(kWhiteLabels_SNZB_02)/sizeof(kWhiteLabels_SNZB_02[0]),
    .from_zigbee              = kFz_SNZB_02,
    .from_zigbee_count        = sizeof(kFz_SNZB_02)/sizeof(kFz_SNZB_02[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_SNZB_02,
    .bindings_count           = sizeof(kBindings_SNZB_02)/sizeof(kBindings_SNZB_02[0]),
    .bindings_optional_count  = sizeof(kBindings_SNZB_02)/sizeof(kBindings_SNZB_02[0]),
    .reports                  = kReports_SNZB_02,
    .reports_count            = sizeof(kReports_SNZB_02)/sizeof(kReports_SNZB_02[0]),
    .config_steps             = kSteps_SNZB_02,
    .config_steps_count       = sizeof(kSteps_SNZB_02)/sizeof(kSteps_SNZB_02[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
    .fingerprints=kFp_SNZB_02, .fingerprints_count=sizeof(kFp_SNZB_02)/sizeof(kFp_SNZB_02[0]),
};

}  // namespace zhc::devices::sonoff
