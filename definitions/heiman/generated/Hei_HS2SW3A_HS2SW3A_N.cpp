// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Heiman HS2SW3A/HS2SW3A-N — per-gang hand port (z2m v26.139.0 parity).
// Smart switch - 3 gang with neutral wire
// z2m-source: heiman.ts #HS2SW3A/HS2SW3A-N
//   fromZigbee [fz.on_off, fz.device_temperature], toZigbee [tz.on_off]
//   endpoint {left: 1, center: 2, right: 3}, meta.multiEndpoint
//   configure: bind genOnOff + genDeviceTempCfg on 1, genOnOff on 2 and 3,
//              reporting.deviceTemperature(1) {300, 3600, 1}
//
// state_left / state_center / state_right per gang; device_temperature stays global.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::heiman {
namespace {
const FzConverter* const kFz_HS2SW3A_HS2SW3A_N[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzDeviceTemperature,
};
static constexpr const auto& kTz_HS2SW3A_HS2SW3A_N = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_HS2SW3A_HS2SW3A_N[] = { "HS2SW3L-EF-3.0", "HS2SW3L-EFR-3.0", "HS2SW3A-N", "HS6SW3A-W-EF-3.0", "HS5SW3A-W-EF-3.0", "HS2SW3A-EF-3.0", "HS2SW3A-EFR-3.0" };

static constexpr const auto& kEndpoints_HS2SW3A_HS2SW3A_N = ::zhc::shared_tables::kTbl_EndpointLabel_cf64c38ebd0f;
constexpr Expose kExposes_HS2SW3A_HS2SW3A_N[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};
constexpr BindingSpec kBindings_HS2SW3A_HS2SW3A_N[] = { {1, 0x0006}, {1, 0x0002}, {2, 0x0006}, {3, 0x0006} };
static constexpr const auto& kReports_HS2SW3A_HS2SW3A_N = ::zhc::shared_tables::kTbl_ReportingSpec_fd664d80857d;
}  // namespace

constexpr FingerprintPair kFp_HS2SW3A_HS2SW3A_N[] = {
    {"HS2SW3A-EF-3.0", "HEIMAN"},
    {"HS2SW3A-EFR-3.0", "HEIMAN"},
};

extern const PreparedDefinition kDef_HS2SW3A_HS2SW3A_N{
    .zigbee_models=kModels_HS2SW3A_HS2SW3A_N, .zigbee_models_count=sizeof(kModels_HS2SW3A_HS2SW3A_N)/sizeof(kModels_HS2SW3A_HS2SW3A_N[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HS2SW3A/HS2SW3A-N", .vendor="Heiman",
    .meta=nullptr, .exposes=kExposes_HS2SW3A_HS2SW3A_N, .exposes_count=sizeof(kExposes_HS2SW3A_HS2SW3A_N)/sizeof(kExposes_HS2SW3A_HS2SW3A_N[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HS2SW3A_HS2SW3A_N, .from_zigbee_count=sizeof(kFz_HS2SW3A_HS2SW3A_N)/sizeof(kFz_HS2SW3A_HS2SW3A_N[0]),
    .to_zigbee=kTz_HS2SW3A_HS2SW3A_N, .to_zigbee_count=sizeof(kTz_HS2SW3A_HS2SW3A_N)/sizeof(kTz_HS2SW3A_HS2SW3A_N[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HS2SW3A_HS2SW3A_N, .bindings_count=sizeof(kBindings_HS2SW3A_HS2SW3A_N)/sizeof(kBindings_HS2SW3A_HS2SW3A_N[0]),
    .reports=kReports_HS2SW3A_HS2SW3A_N, .reports_count=sizeof(kReports_HS2SW3A_HS2SW3A_N)/sizeof(kReports_HS2SW3A_HS2SW3A_N[0]),
    .endpoint_map=kEndpoints_HS2SW3A_HS2SW3A_N, .endpoint_map_count=sizeof(kEndpoints_HS2SW3A_HS2SW3A_N)/sizeof(kEndpoints_HS2SW3A_HS2SW3A_N[0]),
    .fingerprints=kFp_HS2SW3A_HS2SW3A_N, .fingerprints_count=sizeof(kFp_HS2SW3A_HS2SW3A_N)/sizeof(kFp_HS2SW3A_HS2SW3A_N[0]),
};

}  // namespace zhc::devices::heiman
