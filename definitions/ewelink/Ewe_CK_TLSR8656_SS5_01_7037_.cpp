// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: eWeLink CK-TLSR8656-SS5-01(7037) Zigbee CO sensor (white label CK-TLSR8656-Z123SE24DY-01(7037)).
// z2m: ewelinkBattery() = m.battery({voltage: true, voltageReporting: true}) with percentage {3600, 7200, 2} and
//   voltage {3600, 7200, 100} reporting; m.iasZoneAlarm({zoneType: "carbon_monoxide", zoneAttributes: ["alarm_1"]});
//   m.numeric co = msCarbonMonoxide measuredValue as reported (ppm, no scale); m.bindCluster genPollCtrl (input);
//   configure binds msCarbonMonoxide + ssIasZone on endpoint 1 and reads the CO level (no report is configured
//   for it, so the read is its first value).
// Deferred: OTA; the configure reads of the battery and IAS zone attributes (reported / notified).
// z2m-source: sonoff.ts #CK-TLSR8656-SS5-01(7037)
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"

namespace zhc::devices::ewelink {
namespace {
namespace g = ::zhc::generic;
constexpr g::IasZoneAlarmCfg kCo{ "carbon_monoxide", "carbon_monoxide", g::kIasAlarm1, false };
constexpr FzConverter kFzCoAlarm = g::ias_zone_alarm_fz(&kCo);
constexpr g::ZclAttrRow kCoRows[] = { {0x0000, "co"} };
constexpr g::ZclAttrMap kCoMap{ kCoRows, 1 };
constexpr FzConverter kFzCoLevel = g::zcl_attr_fz("msCarbonMonoxide", &kCoMap);
const FzConverter* const kFz[] = { &g::kFzBattery, &kFzCoAlarm, &kFzCoLevel };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"carbon_monoxide", ExposeType::Binary, Access::State, nullptr, "Indicates if CO (carbon monoxide) is detected",
     nullptr, 0},
    {"co", ExposeType::Numeric, Access::State, "ppm", "The measured CO level", nullptr, 0, ExposeCategory::State, 0,
     1000, 0},
};
constexpr const char* kModels[] = { "CK-TLSR8656-SS5-01(7037)", "CK-TLSR8656-Z123SE24DY-01(7037)" };
constexpr WhiteLabel kWl[] = { {"eWeLink", "CK-TLSR8656-Z123SE24DY-01(7037)"} };
constexpr BindingSpec kBind[] = { {0, 0x0001}, {1, 0x040C}, {1, 0x0500}, {0, 0x0020} };
constexpr ReportingSpec kRep[] = {
    {0, 0x0001, 0x0021, 0x20, 3600, 7200, 2, 0}, {0, 0x0001, 0x0020, 0x20, 3600, 7200, 100, 0} };
constexpr std::uint8_t kReadCo[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, 0x040C, 0, 0, kReadCo, sizeof(kReadCo), 0, 0} };
}  // namespace

extern const PreparedDefinition kDef_CK_TLSR8656_SS5_01_7037_{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="CK-TLSR8656-SS5-01(7037)", .vendor="eWeLink",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWl, .white_labels_count=sizeof(kWl)/sizeof(kWl[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::ewelink
