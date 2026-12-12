// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: iHseno TYSCENECUBE — scene cube (TS0601 / _TZE284_5ys44kzo), z2m tuya.ts:26708-26720: tuyaMagicPacket() + convLocal.sceneCubeAction()
// (tuya.ts:493-546) + dpBattery({dp: 0x0a}).
//   DP1..DP6 -> action side_1 / side_2 / side_3 / side_4 / knock / shake: dpEnumLookup readOnly with the one-word lookup {side_N: 0}, so a report with
//   the value 0 is the action and any other value is refused (valueConverterBasic.lookup throws: nothing is published). z2m reads the datapoint
//   whatever its wire type (getDataValue): an enum or a value datapoint 0 decodes (the Enum row and its decode-only Numeric twin, Q4), a bool does not.
//   DP10 battery (raw %).
// No tuyaBase, no bind, no time sync request of its own; the magic packet at configure. z2m reads the cube with dpEnumLookup / dpBattery handlers
// (getHandlersForDP, lib/tuya.ts:4385) which never call hasAlreadyProcessedMessage: a re-sent report publishes again (tuya_legacy_datapoints).
// Was a placeholder: McuSyncTime + ZCL `state` + battery, `state` / `battery` / `voltage` exposes, a 0xEF00 bind, no datapoint decoded.
// z2m-source: tuya.ts #TYSCENECUBE.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kSide1[] = { {0, "side_1"} };
constexpr ::zhc::tuya::TuyaEnumEntry kSide2[] = { {0, "side_2"} };
constexpr ::zhc::tuya::TuyaEnumEntry kSide3[] = { {0, "side_3"} };
constexpr ::zhc::tuya::TuyaEnumEntry kSide4[] = { {0, "side_4"} };
constexpr ::zhc::tuya::TuyaEnumEntry kKnock[] = { {0, "knock"} };
constexpr ::zhc::tuya::TuyaEnumEntry kShake[] = { {0, "shake"} };
#define ROW(n, tbl) ::zhc::tuya::dp::enum_lookup(n, "action", tbl, 1), \
                    ::zhc::tuya::dp::lookup_twin(n, "action", tbl, 1, ::zhc::TuyaDpType::Numeric)
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
    ROW(1, kSide1), ROW(2, kSide2), ROW(3, kSide3), ROW(4, kSide4), ROW(5, kKnock), ROW(6, kShake),
    ::zhc::tuya::dp::numeric(10, "battery", 1),
};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) }; };
#undef ROW
using FX = ::zhc::tuya::factory::TuyaOnOff<cfg>;
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE284_5ys44kzo" };
constexpr const char* const kActions[] = { "side_1", "side_2", "side_3", "side_4", "knock", "shake" };
// z2m's own list and order: e.battery() (dpBattery), then the action enum.
constexpr Expose kExp[] = {
    { "battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
      ExposeCategory::Diagnostic, 0, 100, 0 },
    { "action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions, sizeof(kActions) / sizeof(kActions[0]),
      ExposeCategory::Diagnostic },
};
}

extern const PreparedDefinition kDefGen__TZE284_5ys44kzo{
    .zigbee_models=kM,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,
    .model="TYSCENECUBE",.vendor="iHseno",
    .meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::magic_packet(),.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: dpEnumLookup / dpBattery handlers, no datapoint retransmit filter
};
}
