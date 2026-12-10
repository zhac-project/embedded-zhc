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
// fz.SNZB02_temperature is fz.temperature (measuredValue / 100.0) plus a
// -33..100 °C sanity clamp guarding the SNZB-02's occasional garbage
// reports (z2m issue #13640). The generic kFzTemperature decoder applies
// the identical /100.0 scaling, so it is at parity for every in-range
// value; the clamp is a robustness nicety, not a semantic difference.
// Humidity (msRelativeHumidity, /100.0) maps directly to kFzHumidity.

#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sonoff {
namespace {

constexpr const char* kModels_SNZB_02[] = {
    "TH01", "SNZB-02", "CK-TLSR8656-SS5-01(7014)",
};

static constexpr const auto& kExposes_SNZB_02 = ::zhc::shared_tables::kTbl_Expose_13f97ebf5e4a;

static constexpr const auto& kFz_SNZB_02 = ::zhc::shared_tables::kTbl_FzPtr_1768e48a367b;

static constexpr const auto& kBindings_SNZB_02 = ::zhc::shared_tables::kTbl_BindingSpec_244f40dc1530;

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
    .vendor                   = "Sonoff",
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
    .fingerprints=kFp_SNZB_02, .fingerprints_count=sizeof(kFp_SNZB_02)/sizeof(kFp_SNZB_02[0]),
};

}  // namespace zhc::devices::sonoff
