// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_switch
// Tier 3: Tuya TS0601 multi-gang switch (z2m TS0601_switch, 1-4 gang, legacy
// tuya_switch): DP1..DP4 <-> state_l1..state_l4 (bool, ON = 1). Devices with
// fewer gangs never report/accept the higher DPs.
// READ + WRITE (control via tz_tuya_datapoints / factory::TuyaRw). Write encode
// host-tested; on-device behaviour unverified (no hardware).
// z2m's TS0601_switch fingerprints (tuya.ts:7441): _TZE200_oisqyl4o (was an outdoor light sensor), _TZ3000_uim07oem (a placeholder) and
// _TZE200_7deq70b8 (a 3-gang switch with the stray model id ZG-302Z3, which z2m gives to TS0013) are this definition. Configure (tuya.ts:7457-7463):
// the magic packet, then genOnOff binds on endpoint 1 and, when the device has them, on endpoints 2 / 3 / 4 (the last three rows are optional).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary(1,"state_l1"),
    ::zhc::tuya::dp::binary(2,"state_l2"),
    ::zhc::tuya::dp::binary(3,"state_l3"),
    ::zhc::tuya::dp::binary(4,"state_l4")};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,4}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_oisqyl4o","_TZ3000_uim07oem","_TZE200_js3mgbjb","_TZE200_7deq70b8","_TZE204_ptaqh9tk"};   // z2m's order
// genOnOff on endpoints 1..4. z2m binds endpoint 1 always and 2 / 3 / 4 only `if (device.getEndpoint(N))`; the hub has no endpoint list at this
// point, so the three extra binds are sent unconditionally. They are the optional rows (`.bindings_optional_count = 3`): a refusal does not abort the
// configure, but a one-endpoint unit (every known TS0601_switch maps l1..l4 to endpoint 1) fails each of them fast, three refused requests per configure.
static constexpr const auto& kBinds = ::zhc::shared_tables::kTbl_BindingSpec_226d2c4285c2;
static constexpr const auto& kExp = ::zhc::shared_tables::kTbl_Expose_a6fde0811e74;
}
// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDefTS0601_switch_4g[] = { {"qnazj70", nullptr}, {"kjintbl", nullptr} };
static constexpr const auto& kWL_kDefTS0601_switch_4g = ::zhc::tuya::z2m_white_labels::kTS0601_switch;
extern const PreparedDefinition kDefTS0601_switch_4g{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_switch",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=4,
    .white_labels=kWL_kDefTS0601_switch_4g, .white_labels_count=sizeof(kWL_kDefTS0601_switch_4g)/sizeof(kWL_kDefTS0601_switch_4g[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kBinds,.bindings_count=sizeof(kBinds)/sizeof(kBinds[0]),.bindings_optional_count=3,
    .fingerprints=kAnyManu_kDefTS0601_switch_4g, .fingerprints_count=sizeof(kAnyManu_kDefTS0601_switch_4g)/sizeof(kAnyManu_kDefTS0601_switch_4g[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
    // z2m sends the magic packet first and binds afterwards (tuya.ts:7458-7459): `configure` runs before the binds (as TS0502B.cpp), so a refused
    // endpoint 1 bind cannot withhold it (the default order runs it last, and only when every mandatory bind went through).
    .configure_first = true,
};

}  // namespace zhc::devices::tuya
