// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZG-103Z vibration sensor, graduated from the generated copy.
// z2m v26.115.1 moves `_TZE200_yjryxpot` from here to ZG-102ZM. Datapoints:
// 1 vibration / 7 tilt (trueFalseEnum1), 101-103 x / y / z (signed 8-bit since
// v26.125.0, twosComplement8Bit), 104 sensitivity,
// 105 battery. zigbeeModel ZG-103Z: an any-manufacturer row.
// z2m-source: hobeian.ts #ZG-103Z.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kSensitivity104 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5714a4824163;
static constexpr const auto& kEnum1 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3d9ef1024912;   // trueFalseEnum1
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 1, "vibration", ::zhc::TuyaDpType::Enum, 1, kEnum1, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
        { 7, "tilt", ::zhc::TuyaDpType::Enum, 1, kEnum1, 1, ::zhc::tuya::kTuyaDpFlagEnumBool },
        { 101, "x", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
        { 102, "y", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
        { 103, "z", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, ::zhc::tuya::kTuyaDpFlagSigned8 },
        ::zhc::tuya::dp::enum_lookup(104, "sensitivity", kSensitivity104, 3),
        ::zhc::tuya::dp::numeric(105, "battery", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kOpts6[] = { "low", "middle", "high" };
constexpr Expose kExp[] = {
    {"vibration", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tilt", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"x", ExposeType::Numeric, Access::State, nullptr, "X coordinate", nullptr, 0, ExposeCategory::State, -128, 127, 1},
    {"y", ExposeType::Numeric, Access::State, nullptr, "Y coordinate", nullptr, 0, ExposeCategory::State, -128, 127, 1},
    {"z", ExposeType::Numeric, Access::State, nullptr, "Z coordinate", nullptr, 0, ExposeCategory::State, -128, 127, 1},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Vibration detection sensitivity", kOpts6, 3},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_iba1ckek", "_TZE200_hggxgsjj", "_TZE200_afycb3cg" };
constexpr WhiteLabel kWL[] = { {"HOBEIAN", "ZG-103Z"} };
}  // namespace

// z2m zigbeeModel ids, any manufacturer (FingerprintPair with no manufacturer, W6-T1).
constexpr FingerprintPair kAnyManu_kDef_ZG_103Z[] = { {"ZG-103Z", nullptr} };
extern const PreparedDefinition kDef_ZG_103Z{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),
    .model="ZG-103Z",.vendor="Tuya",.meta=nullptr,
    .exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL,.white_labels_count=sizeof(kWL)/sizeof(kWL[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .fingerprints=kAnyManu_kDef_ZG_103Z, .fingerprints_count=sizeof(kAnyManu_kDef_ZG_103Z)/sizeof(kAnyManu_kDef_ZG_103Z[0]),
};

namespace {
}  // namespace

}  // namespace zhc::devices::tuya
