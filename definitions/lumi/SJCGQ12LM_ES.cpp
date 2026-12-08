// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara SJCGQ12LM-ES water-leak sensor T1, engineering-test build.
// New upstream in z2m v26.103.0 (#13071).
//
// The build reports the modelID "lumi.flood.agl02\tF\x01" — the production
// string followed by a TAB, an 'F' and a 0x01 byte. The hub stores device text
// JSON-safe, each control byte as '?' (zhac-components zigbee_copy_text, review
// 2026-10-24 ZR-03), and the matcher compares with strcmp, so the literal below
// is the modelID as stored; the production SJCGQ12LM keeps matching its own
// clean string.
//
// Upstream gives this build the IAS zone alarm only (alarm_1 + battery_low),
// no lumi 0xFCC0 battery / telemetry, and notes it is not Aqara-Home
// compatible.
//
// W5-T1: recognised already (the stored modelID below); the zone decoder is now z2m's iasZoneAlarm with
// alarm_1 + battery_low only (no tamper key, which z2m does not publish) and reads zoneStatus attribute
// reports as well as status-change notifications.
// z2m-source: lumi.ts #SJCGQ12LM-ES (lumi.flood.agl02\tF\x01).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/lumi/_shared.hpp"

namespace zhc::devices::lumi {
namespace {
constexpr ::zhc::generic::IasZoneAlarmCfg kLeak{
    "water_leak", "water_leak", ::zhc::generic::kIasAlarm1 | ::zhc::generic::kIasBatteryLow, false };
constexpr FzConverter kFzLeak = ::zhc::generic::ias_zone_alarm_fz(&kLeak);
const FzConverter* const kFz[] = {
    &kFzLeak,
};
constexpr const char* kModels[] = { "lumi.flood.agl02?F?" };   // sent as "lumi.flood.agl02\tF\x01"
constexpr Expose kExposes[] = {
    {"water_leak",  ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
};

}  // namespace

extern const PreparedDefinition kDefSJCGQ12LM_ES{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "SJCGQ12LM-ES", .vendor = "Aqara",
    .meta = nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}  // namespace zhc::devices::lumi
