// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sonoff SNZB-01 / eWeLink RHK07 wireless button.
//
// z2m-source: sonoff.ts #SNZB-01.  Exposes `action` with values
// single / double / long; uses `fz.ewelink_action` which reinterprets
// `genOnOff` commands as click types (toggle 0x02 single, on 0x01 double, off 0x00 long) and
// ewelinkBattery(): percentage {3600, 7200, 2} and voltage {3600, 7200, 100} reported and read at configure
// (SONOFF/MiBoxer parity round, 2026-12-10).

#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {

constexpr const char* kModels_SNZB_01[] = {
    "WB01", "WB-01", "SNZB-01", "CK-TLSR8656-SS5-01(7000)",
};

constexpr const char* kActions_SNZB_01[] = {
    "single",
    "double",
    "long",
};

constexpr Expose kExposes_SNZB_01[] = {
    { "action",  ExposeType::Enum,    Access::State,
      nullptr, nullptr,
      kActions_SNZB_01, sizeof(kActions_SNZB_01)/sizeof(kActions_SNZB_01[0]) },
    { "battery", ExposeType::Numeric, Access::State,
      "%",  nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, Access::State,
      "mV", nullptr, nullptr, 0 },
};

static constexpr const auto& kFz_SNZB_01 = ::zhc::shared_tables::kTbl_FzPtr_b86e8fbefe9e;

static constexpr const auto& kBindings_SNZB_01 = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
static constexpr const auto& kReports_SNZB_01 = ::zhc::shared_tables::kTbl_ReportingSpec_6d3052b90dd2;
constexpr ConfigStep kReads_SNZB_01[] = { ::zhc::sonoff::kEwReadPctStep, ::zhc::sonoff::kEwReadVoltStep };
// sonoff.ts:9234: eWeLink RHK07 and the two modelID white labels (their fingerprints are matched by zigbee model here).
constexpr WhiteLabel kWhiteLabels_SNZB_01[] = {
    {"eWeLink", "RHK07"},
    {"eWeLink", "SNZB-01_eWeLink"},
    {"eWeLink", "CK-TLSR8656-SS5-01(7000)"},
};

}  // namespace

extern const PreparedDefinition kDef_SNZB_01{
    .zigbee_models            = kModels_SNZB_01,
    .zigbee_models_count      = sizeof(kModels_SNZB_01)/sizeof(kModels_SNZB_01[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model                    = "SNZB-01",
    .vendor                   = "SONOFF",
    .meta                     = nullptr,
    .exposes                  = kExposes_SNZB_01,
    .exposes_count            = sizeof(kExposes_SNZB_01)/sizeof(kExposes_SNZB_01[0]),
    .white_labels             = kWhiteLabels_SNZB_01,
    .white_labels_count       = sizeof(kWhiteLabels_SNZB_01)/sizeof(kWhiteLabels_SNZB_01[0]),
    .from_zigbee              = kFz_SNZB_01,
    .from_zigbee_count        = sizeof(kFz_SNZB_01)/sizeof(kFz_SNZB_01[0]),
    .to_zigbee                = nullptr,
    .to_zigbee_count          = 0,
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_SNZB_01,
    .bindings_count           = sizeof(kBindings_SNZB_01)/sizeof(kBindings_SNZB_01[0]),
    .reports                  = kReports_SNZB_01,
    .reports_count            = sizeof(kReports_SNZB_01)/sizeof(kReports_SNZB_01[0]),
    .config_steps             = kReads_SNZB_01,
    .config_steps_count       = sizeof(kReads_SNZB_01)/sizeof(kReads_SNZB_01[0]),
};

}  // namespace zhc::devices::sonoff
