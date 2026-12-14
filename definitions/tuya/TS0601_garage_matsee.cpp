// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya garage-door opener GDC311ZBQ1 (LoraTap; _TZE200_wfxuhoea, _TZE204_wfxuhoea; tuya.ts:16489-16507, legacy
// matsee_garage_door_opener, lib/legacy.ts:2603-2622): DP1 report -> `action` "trigger" (an event whatever the value, as the
// legacy fz does), DP3 garage_door_contact (INVERTED: Boolean(!value) — closed when wire 0), DP12 "naive and misleading" status,
// ignored (claimed, nothing published). configure binds genBasic on endpoint 1 (tuya.ts:16499-16500).
// z2m also exposes `trigger` (STATE_SET) and writes DP1 bool (legacy.ts:4630-4637, a momentary action). That writer is NOT here:
// it opens a physical garage door, and the owner decided (2026-12-11) the hub does not move garage doors. Read-only:
// factory::TuyaOnOff has no toZigbee; `trigger` is listed READ-ONLY (access round 2026-12-14: z2m lists it STATE_SET, the owner ruling keeps it read-only; nothing publishes it).
// Best-effort, not hardware-verified.
// z2m-source: tuya.ts #GDC311ZBQ1
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kTrigger[]={{0,"trigger"},{1,"trigger"}};   // either wire value is the same event
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    {1,"action",::zhc::TuyaDpType::Bool,1,kTrigger,sizeof(kTrigger)/sizeof(kTrigger[0]),::zhc::tuya::kTuyaDpFlagBoolEnum},  // DP1 event
    ::zhc::tuya::dp::binary_inv(3,"garage_door_contact"),   // DP3 !value
    ::zhc::tuya::dp::ignored(12)};                          // DP12 status, ignored by z2m
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FX=::zhc::tuya::factory::TuyaOnOff<cfg>;
constexpr const char* kM[]={"TS0601"};
constexpr const char* kN[]={"_TZE200_wfxuhoea","_TZE204_wfxuhoea"};
constexpr const char* const kActionOpts[]={"trigger"};
constexpr Expose kExp[]={
    {"garage_door_contact", ExposeType::Binary, Access::State, nullptr,
     "Indicates if the garage door contact is closed (= true) or open (= false)", nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActionOpts, sizeof(kActionOpts)/sizeof(kActionOpts[0])},
    {"trigger", ExposeType::Binary, Access::State, nullptr, "Trigger the door movement", nullptr, 0}};
constexpr BindingSpec kBind[]={{1,0x0000}};   // genBasic
}
static constexpr const auto& kWL_kDefTS0601_garage_matsee = ::zhc::tuya::z2m_white_labels::kGDC311ZBQ1;
extern const PreparedDefinition kDefTS0601_garage_matsee{
    .zigbee_models=kM,.zigbee_models_count=1,.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=2,.model="GDC311ZBQ1",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDefTS0601_garage_matsee, .white_labels_count=sizeof(kWL_kDefTS0601_garage_matsee)/sizeof(kWL_kDefTS0601_garage_matsee[0]),
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kBind,.bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
