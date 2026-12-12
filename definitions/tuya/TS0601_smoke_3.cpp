// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: _TZE200_ux5v4dbd photoelectric smoke detector (z2m TS0601_smoke_3).
// z2m-source: tuya.ts meta.tuyaDatapoints —
//   [1 "smoke" trueFalse0 (INVERTED: wire 0 = alarm), 14 "battery_state"].
// BEST-EFFORT: derived from the z2m converter, NOT verified against hardware
// frames. The inverted alarm bit is handled via dp::binary_inv — getting this
// wrong would mute a smoke alarm, so it is pinned by tests/test_tuya_alarms.cpp.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kBatt_ux5v4dbd = ::zhc::shared_tables::kTbl_TuyaEnumEntry_9fac48f0fe21;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::binary_inv(1,"smoke"),                              // DP1 trueFalse0
    ::zhc::tuya::dp::enum_lookup(14,"battery_state",kBatt_ux5v4dbd,3)};  // DP14
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,2}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_ux5v4dbd"};
// z2m exposes: e.smoke(), tuya.exposes.batteryState() (tuya.ts:13907).
constexpr const char* kBattOpts[]={"low","medium","high"};
constexpr Expose kExposes[]={
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_state", ExposeType::Enum, Access::State, nullptr, nullptr, kBattOpts, 3, ExposeCategory::Diagnostic},
};
}
static constexpr const auto& kWL_kDefTS0601_smoke_3 = ::zhc::tuya::z2m_white_labels::kTS0601_smoke_3;
extern const PreparedDefinition kDefTS0601_smoke_3{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,.model="TS0601_smoke_3",
    .vendor="Tuya",.meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWL_kDefTS0601_smoke_3, .white_labels_count=sizeof(kWL_kDefTS0601_smoke_3)/sizeof(kWL_kDefTS0601_smoke_3[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
}  // namespace zhc::devices::tuya
