// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya WLS-100z water leak sensor (TS0601 / _TZE200_jthf7vb6). It was registered as a methane gas sensor
// (`gas`, `gas_value`, `state`); z2m has only the water sensor for this name (tuya.ts, legacy fz wls100z_water_leak,
// lib/legacy.ts:3600-3620):
//   DP1 water_leak = value < 1 (wire 0 = leak; a bool, an enum or a value datapoint alike)   DP4 battery = value (raw %)
// exposes: battery, water_leak. tuyaBase({bindBasicOnConfigure: true}) = magic packet + a genBasic bind; no genOnOff.
// z2m-source: tuya.ts #WLS-100z.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::tuya {
namespace {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary_inv(1, "water_leak"),
        ::zhc::tuya::dp::numeric(4, "battery", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaOnOff<cfg>;   // read-only: z2m has no toZigbee for this model
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak", nullptr, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0000} };
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_jthf7vb6" };
}  // namespace

extern const PreparedDefinition kDefWLS_100z{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]), .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN, .manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="WLS-100z", .vendor="Tuya", .meta=nullptr,
    .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::tuya
