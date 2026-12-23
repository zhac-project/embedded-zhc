// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: NoDieby ND-01 — infrasonic intrusion detector (z2m v26.77.0 parity).
// z2m-source: nodieby.ts #ND-01
//   Occupancy via IAS Zone alarm_1 + on/off for the
//   armed state (EP1 "state") and siren (EP2 "state_siren" via endpoint_map),
//   wired to kFzOnOff / kTzOnOff.
//   The five settings live on the vendor custom cluster 0xFC00 (z2m
//   "nodiebyConfig", attrs 0x0001-0x0005, no manufacturer code, plain
//   writeAttributes). z2m marks them access ALL and its convertSet hands the
//   value back as state, so they are StateSet: the hub shows the value it set
//   last. ZHAC wires the WRITE path via the generic tz_zcl_write_attr encoder;
//   no read-back fz (z2m reads them only on a get). Defaults to EP1 (alarm)
//   where the attrs live.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::tz_endpoint
#include "zhc/runtime/switch_number.hpp"

namespace zhc::devices::nodieby {
namespace {

constexpr ::zhc::generic::IasZoneAlarmCfg kIas_ND_01{"occupancy", nullptr, ::zhc::generic::kIasAlarm1, false};
constexpr FzConverter kFzIas_ND_01 = ::zhc::generic::ias_zone_alarm_fz(&kIas_ND_01);
const FzConverter* const kFz_ND_01[] = {
    &kFzIas_ND_01,                           // ssIasZone alarm_1 -> "occupancy"
    &::zhc::generic::kFzOnOff,               // genOnOff -> "state" (armed EP1 / siren EP2)
};

// ── 0xFC00 "nodiebyConfig" write specs ──────────────────────────────
// All attributes are plain UINT8 on the wire except alarm_duration (UINT16).
// sensitivity is a UINT8 with a {low:0, medium:1, high:2} label lookup.
constexpr ::zhc::generic::ZclWriteLookup kSensitivityLookup_ND_01[] = {
    {"low", 0}, {"medium", 1}, {"high", 2},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecLedBrightness_ND_01{"led_brightness", 0x0001, 0x20, 0x0000, nullptr, 0, 0, 1, INT32_MIN, 100};
constexpr ::zhc::generic::ZclWriteSpec kSpecVolume_ND_01{"volume", 0x0002, 0x20, 0x0000, nullptr, 0, 0, 1, INT32_MIN, 100};
constexpr ::zhc::generic::ZclWriteSpec kSpecSensitivity_ND_01{
    "sensitivity", 0x0003, 0x20, 0x0000, kSensitivityLookup_ND_01,
    sizeof(kSensitivityLookup_ND_01)/sizeof(kSensitivityLookup_ND_01[0]) };
constexpr ::zhc::generic::ZclWriteSpec kSpecAlarmDuration_ND_01{"alarm_duration", 0x0004, 0x21, 0x0000, nullptr, 0, 0, 1, INT32_MIN, 300};
constexpr ::zhc::generic::ZclWriteSpec kSpecAlarmDelay_ND_01{"alarm_delay", 0x0005, 0x20, 0x0000, nullptr, 0, 0, 1, INT32_MIN, 120};

constexpr TzConverter kTzLedBrightness_ND_01{
    "led_brightness", "nodiebyConfig", 0xFC00, 0x02,
    &::zhc::generic::tz_zcl_write_attr, &kSpecLedBrightness_ND_01 };
constexpr TzConverter kTzVolume_ND_01{
    "volume", "nodiebyConfig", 0xFC00, 0x02,
    &::zhc::generic::tz_zcl_write_attr, &kSpecVolume_ND_01 };
constexpr TzConverter kTzSensitivity_ND_01{
    "sensitivity", "nodiebyConfig", 0xFC00, 0x02,
    &::zhc::generic::tz_zcl_write_attr, &kSpecSensitivity_ND_01 };
constexpr TzConverter kTzAlarmDuration_ND_01{
    "alarm_duration", "nodiebyConfig", 0xFC00, 0x02,
    &::zhc::generic::tz_zcl_write_attr, &kSpecAlarmDuration_ND_01 };
constexpr TzConverter kTzAlarmDelay_ND_01{
    "alarm_delay", "nodiebyConfig", 0xFC00, 0x02,
    &::zhc::generic::tz_zcl_write_attr, &kSpecAlarmDelay_ND_01 };

// `state` on both endpoints (the alarm, 1, and the siren, 2 = the sender's `state_siren`) takes a Bool, the words ON / OFF / TOGGLE and a number that is exactly 0 / 1 (Int, Uint,
// Float 0.0 / 1.0), nothing else: z2m's tz.on_off (toZigbee.ts:16-20) validates `isString(state) ? state.toLowerCase() : null` and throws for a number; the generic writer turned every
// non-zero Uint / Int but 2 into ON, which would arm the alarm or start the siren (7 stays refused). 0 / 1 are the exception because the hub's Home Assistant bridge sends a switch as
// "1" / "0" (ha_discovery.cpp payload_on / payload_off, an Int / Uint at the library): HA arm / disarm and the siren off must work (final review I-1; z2m refuses numbers because its
// MQTT payload is a word).
bool tz_state_ND_01(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def, RuntimeContext& ctx,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    Value w = in;
    bool on = false;
    if (::zhc::switch_number(in, on)) { w = Value{}; w.type = ValueType::Bool; w.b = on; }
    else if (in.type != ValueType::Bool && in.type != ValueType::StringRef) return false;
    return ::zhc::generic::kTzOnOff.fn(key, w, ::zhc::generic::kTzOnOff, def, ctx, out, n);
}
constexpr TzConverter kTzState_ND_01{ "state", "genOnOff", 0x0006, 0x00, &tz_state_ND_01, nullptr };

const TzConverter* const kTz_ND_01[] = {
    &kTzState_ND_01,             // arm/disarm (EP1) + siren (EP2 via endpoint_map)
    &kTzLedBrightness_ND_01,
    &kTzVolume_ND_01,
    &kTzSensitivity_ND_01,
    &kTzAlarmDuration_ND_01,
    &kTzAlarmDelay_ND_01,
};

constexpr const char* kModels_ND_01[] = { "ND-01" };

// z2m enumLookup {low:0, medium:1, high:2}.
constexpr const char* kSensitivityValues_ND_01[] = { "low", "medium", "high" };

constexpr Expose kExposes_ND_01[] = {
    {"occupancy",      ExposeType::Binary,  Access::State,    nullptr, nullptr, nullptr,                  0},
    {"state",          ExposeType::Binary,  Access::StateSet, nullptr, nullptr, nullptr,                  0},
    // z2m m.onOff({endpointNames: ["alarm", "siren"]}): the siren is endpoint 2, key state_siren (the sender splits the `siren` label off and writes `state` to endpoint 2).
    {"state_siren",    ExposeType::Binary,  Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    // Config settings on vendor cluster 0xFC00 — write-only (SET), see header.
    {"led_brightness", ExposeType::Numeric, Access::StateSet, "%",     "Brightness of the status LED",                    nullptr,                  0, ExposeCategory::Config},
    {"volume",         ExposeType::Numeric, Access::StateSet, "%",     "Siren volume",                                    nullptr,                  0, ExposeCategory::Config},
    {"sensitivity",    ExposeType::Enum,    Access::StateSet, nullptr, "Intrusion detection sensitivity",                 kSensitivityValues_ND_01, 3, ExposeCategory::Config},
    {"alarm_duration", ExposeType::Numeric, Access::StateSet, "s",     "Siren duration once triggered",                   nullptr,                  0, ExposeCategory::Config},
    {"alarm_delay",    ExposeType::Numeric, Access::StateSet, "s",     "Delay before the alarm triggers after detection", nullptr,                  0, ExposeCategory::Config},
};

constexpr BindingSpec kBindings_ND_01[] = {
    {1, 0x0500},  // ssIasZone (occupancy)
    {1, 0x0006},  // genOnOff  (armed, EP1)
    {2, 0x0006},  // genOnOff  (siren, EP2)
};

// EP1 = alarm (default), EP2 = siren; siren onOff surfaces as "state_siren".
constexpr ::zhc::EndpointLabel kEndpoints_ND_01[] = { {"siren", 2} };

}  // namespace

extern const PreparedDefinition kDef_ND_01{
    .zigbee_models=kModels_ND_01, .zigbee_models_count=sizeof(kModels_ND_01)/sizeof(kModels_ND_01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ND-01", .vendor="NoDieby",
    .meta=nullptr, .exposes=kExposes_ND_01, .exposes_count=sizeof(kExposes_ND_01)/sizeof(kExposes_ND_01[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ND_01, .from_zigbee_count=sizeof(kFz_ND_01)/sizeof(kFz_ND_01[0]),
    .to_zigbee=kTz_ND_01, .to_zigbee_count=sizeof(kTz_ND_01)/sizeof(kTz_ND_01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_ND_01, .bindings_count=sizeof(kBindings_ND_01)/sizeof(kBindings_ND_01[0]),
    .endpoint_map=kEndpoints_ND_01, .endpoint_map_count=sizeof(kEndpoints_ND_01)/sizeof(kEndpoints_ND_01[0]),
    .default_endpoint=1,
};

}  // namespace zhc::devices::nodieby
