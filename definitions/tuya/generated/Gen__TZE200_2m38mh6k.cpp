// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #SS9600ZB (tuya.ts:17082-17108; fingerprint TS0601 / _TZE200_2m38mh6k, "6 gang remote").
// Hand-maintained (was a generated placeholder). z2m's only converter is legacy.fromZigbee.tuya_remote (lib/legacy.ts:2965-2983): a datapoint 1..6
// reports the click (value 0 single, 1 double, 2 hold) and publishes `action` = `<button>_<click>`; datapoint 10 is the battery (the value as it is).
// Nothing else: no state, no voltage, no genOnOff / genPowerCfg decoding, no bindings, no toZigbee, no magic packet (z2m has no tuyaBase here), and the
// legacy converter has no datapoint retransmit filter (.tuya_legacy_datapoints). A click value other than 0..2 publishes nothing here (z2m: `<button>_undefined`).
// The Enum rows read the enum report the remote sends; a decode-only value twin reads the same clicks from a value datapoint (z2m getDataValue takes any type).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kBtn1[] = { {0, "1_single"}, {1, "1_double"}, {2, "1_hold"} };
constexpr ::zhc::tuya::TuyaEnumEntry kBtn2[] = { {0, "2_single"}, {1, "2_double"}, {2, "2_hold"} };
constexpr ::zhc::tuya::TuyaEnumEntry kBtn3[] = { {0, "3_single"}, {1, "3_double"}, {2, "3_hold"} };
constexpr ::zhc::tuya::TuyaEnumEntry kBtn4[] = { {0, "4_single"}, {1, "4_double"}, {2, "4_hold"} };
constexpr ::zhc::tuya::TuyaEnumEntry kBtn5[] = { {0, "5_single"}, {1, "5_double"}, {2, "5_hold"} };
constexpr ::zhc::tuya::TuyaEnumEntry kBtn6[] = { {0, "6_single"}, {1, "6_double"}, {2, "6_hold"} };
struct cfg_ss9600zb {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::action(1, kBtn1, 3), ::zhc::tuya::dp::lookup_twin(1, "action", kBtn1, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::action(2, kBtn2, 3), ::zhc::tuya::dp::lookup_twin(2, "action", kBtn2, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::action(3, kBtn3, 3), ::zhc::tuya::dp::lookup_twin(3, "action", kBtn3, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::action(4, kBtn4, 3), ::zhc::tuya::dp::lookup_twin(4, "action", kBtn4, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::action(5, kBtn5, 3), ::zhc::tuya::dp::lookup_twin(5, "action", kBtn5, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::action(6, kBtn6, 3), ::zhc::tuya::dp::lookup_twin(6, "action", kBtn6, 3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::numeric(10, "battery", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_ss9600zb>;
constexpr const char* kActions[] = {
    "1_single", "1_double", "1_hold", "2_single", "2_double", "2_hold", "3_single", "3_double", "3_hold",
    "4_single", "4_double", "4_hold", "5_single", "5_double", "5_hold", "6_single", "6_double", "6_hold" };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 1},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, sizeof(kActions) / sizeof(kActions[0]), ExposeCategory::Diagnostic},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_2m38mh6k" };
}  // namespace
extern const PreparedDefinition kDefGen__TZE200_2m38mh6k{
    .zigbee_models=kM, .zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN, .manufacturer_names_count=1,
    .model="SS9600ZB", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes) / sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .tuya_legacy_datapoints = true,
};
}  // namespace zhc::devices::tuya
