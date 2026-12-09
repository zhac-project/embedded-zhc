// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: eWeLink CK-TLSR8656-SS5-01(7035) Zigbee smoke alarm (white label
// CK-TLSR8656-Z123SE22DY-01(7035)).
// z2m: m.battery(); m.iasZoneAlarm({zoneType: "smoke", zoneAttributes: ["alarm_1"]}) — smoke only;
//   tamper = m.binary on the Coolkit cluster 0xFC11 attr 0x2000 (u8, manufacturer code 0x1286, STATE_GET).
//   configure: bind ssIasZone, m.battery binds genPowerCfg + batteryPercentageRemaining {1 h, MAX, 10}.
// Deferred: the configure reads (zone status / IAS CIE address / tamper).
// z2m-source: ewelink.ts #CK-TLSR8656-SS5-01(7035)
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::ewelink {
namespace {
namespace g = ::zhc::generic;
constexpr g::IasZoneAlarmCfg kSmoke{ "smoke", "smoke", g::kIasAlarm1, false };
constexpr FzConverter kFzSmoke = g::ias_zone_alarm_fz(&kSmoke);
constexpr g::ZclAttrRow kTamperRows[] = { { 0x2000, "tamper", 1, nullptr, 0, g::kZclAttrFlagBool } };
constexpr g::ZclAttrMap kTamperMap{ kTamperRows, 1 };
constexpr FzConverter kFzTamper = g::zcl_attr_fz("manuSpecificWoolley", &kTamperMap);   // 0xFC11
const FzConverter* const kFz[] = { &g::kFzBattery, &kFzSmoke, &kFzTamper };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"smoke", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Tamper-proof status", nullptr, 0},
};
constexpr const char* kModels[] = { "CK-TLSR8656-SS5-01(7035)", "CK-TLSR8656-Z123SE22DY-01(7035)" };
constexpr WhiteLabel kWl[] = { {"eWeLink", "CK-TLSR8656-Z123SE22DY-01(7035)"} };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_8f76959aa466;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
}  // namespace

extern const PreparedDefinition kDef_CK_TLSR8656_SS5_01_7035_{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CK-TLSR8656-SS5-01(7035)", .vendor="eWeLink",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWl, .white_labels_count=sizeof(kWl)/sizeof(kWl[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::ewelink
