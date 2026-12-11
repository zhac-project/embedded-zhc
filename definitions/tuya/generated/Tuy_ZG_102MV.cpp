// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Excellux ZG-102MV contact sensor and vibration sensor (Excellux / CAT0001).
// Was a generated min stub (IAS zone decode, `alarm` / `tamper` / `battery_low`, an ssIasZone bind) for a device that speaks
// no ZCL cluster at all; z2m v26.139.0 tuya.ts:30154-30178 (tuyaBase({dp: true}), meta.tuyaDatapoints):
//   DP4 battery (raw)   DP7 contact (trueFalseInvert: wire true = open)   DP3 vibration (raw bool)
//   DP6 vibration_sensitivity (raw, 0..50, writable)
// exposes: contact, vibration, battery, vibration_sensitivity. No genPowerCfg / IAS bind.
// z2m-source: tuya.ts #ZG-102MV.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::tuya {
namespace {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(4, "battery", 1),
        ::zhc::tuya::dp::binary_inv(7, "contact"),
        ::zhc::tuya::dp::binary(3, "vibration"),
        ::zhc::tuya::dp::numeric(6, "vibration_sensitivity", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, "Indicates if the contact is closed (= true) or open (= false)", nullptr, 0},
    {"vibration", ExposeType::Binary, Access::State, nullptr, "Vibration state, true: vibration detected, false: no vibration", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"vibration_sensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Vibration sensitivity", nullptr, 0,
     ExposeCategory::State, 0, 50, 1},
};
// z2m fingerprint("Excellux", ["CAT0001"]): model id Excellux, manufacturer name CAT0001.
constexpr const char* kModels_ZG_102MV[] = { "Excellux" };
constexpr const char* kManus_ZG_102MV[] = { "CAT0001" };
}  // namespace

extern const PreparedDefinition kDef_ZG_102MV{
    .zigbee_models=kModels_ZG_102MV, .zigbee_models_count=sizeof(kModels_ZG_102MV)/sizeof(kModels_ZG_102MV[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZG_102MV, .manufacturer_names_count=sizeof(kManus_ZG_102MV)/sizeof(kManus_ZG_102MV[0]),
    .model="ZG-102MV", .vendor="Excellux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
