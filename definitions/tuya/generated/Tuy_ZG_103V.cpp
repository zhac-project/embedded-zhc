// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Excellux ZG-103V vibration sensor (Excellux / VABRATE), z2m tuya.ts:30226-30248 (tuyaBase({dp: true}), meta.tuyaDatapoints).
// Was a generated min stub (a `state` / `battery` / `voltage` list, genOnOff / genPowerCfg binds) that decoded no datapoint.
//   DP3 vibration (raw: a bool datapoint), DP4 battery (raw), DP6 vibration_sensitivity (raw, 0..50, writable). Binds nothing.
// z2m-source: tuya.ts #ZG-103V.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::tuya {
namespace {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(4, "battery", 1),
        ::zhc::tuya::dp::binary(3, "vibration"),
        ::zhc::tuya::dp::numeric(6, "vibration_sensitivity", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
// z2m: e.binary("vibration", STATE, true, false), e.battery(), vibration_sensitivity 0..50 step 1 (tuya.ts:30232-30239).
constexpr Expose kExp[] = {
    {"vibration", ExposeType::Binary, Access::State, nullptr, "Vibration state", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"vibration_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Vibration sensitivity", nullptr, 0, ExposeCategory::State, 0, 50, 1},
};
constexpr const char* kModels_ZG_103V[] = { "Excellux" };
constexpr const char* kManus_ZG_103V[] = { "VABRATE" };
}  // namespace

extern const PreparedDefinition kDef_ZG_103V{
    .zigbee_models=kModels_ZG_103V, .zigbee_models_count=sizeof(kModels_ZG_103V)/sizeof(kModels_ZG_103V[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZG_103V, .manufacturer_names_count=sizeof(kManus_ZG_103V)/sizeof(kManus_ZG_103V[0]),
    .model="ZG-103V", .vendor="Excellux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
