// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: ShinaSystem CCM-300-WZ SiHAS smart plug (new in z2m v26.139.0). m.onOff without
// power_on_behavior and m.electricityMeter on seMetering only (power from instantaneousDemand,
// energy). Binds genOnOff / seMetering and reports onOff (0 / 3600).
// z2m-source: shinasystem.ts #CCM-300-WZ.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"

namespace zhc::devices::shinasystem {
namespace {
const FzConverter* const kFz[] = { &::zhc::generic::kFzOnOff, &::zhc::generic::kFzMetering };
const TzConverter* const kTz[] = { &::zhc::generic::kTzOnOff };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0006},
    {0, 0x0702},
};
constexpr ReportingSpec kRep[] = { {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0} ,
    ZHC_METER_REPORT_SCALED(0x0702, 0x0400, 0x2A, 10, 65000, 5),
    ZHC_METER_REPORT_SCALED(0x0702, 0x0000, 0x25, 10, 65000, 100),
};
constexpr const char* kModels[] = { "CCM-300-WZ" };
constexpr ConfigStep kMeterSteps_Def_CCM_300_WZ[] = {
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace

extern const PreparedDefinition kDef_CCM_300_WZ{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CCM-300-WZ", .vendor="Shinasystem",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=1,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_CCM_300_WZ,
    .config_steps_count=sizeof(kMeterSteps_Def_CCM_300_WZ)/sizeof(kMeterSteps_Def_CCM_300_WZ[0]),
};

}  // namespace zhc::devices::shinasystem
