// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: DAEWOO WKE502Z Zigbee keypad with RFID badge reader (TS0601 _TZE200_rt5dklro).
// z2m: tuyaBase({dp: true}) with the datapoints: 3 battery, 23 armed (write 1 / 0), 24 tamper, 25 arm_mode (as
//   reported, startup only), 26 / 27 / 28 / 29 -> action disarm (sos_alarm false) / arm_away (armed true) /
//   arm_home (armed true) / sos (sos_alarm true), 103 arm_delay_time, 104 beep_sound_enabled, 105
//   quick_home_enabled, 106 quick_disarm_enabled, 107 quick_arm_enabled, 108 admin_code, 109
//   last_added_user_code, 110 quick_sos_enabled, 111 arm_delay_beep_sound, 112 user_id (the number as text), 101
//   hub-mode echo (dropped). The ON / OFF settings publish Bool (the round's binary ruling). Configure: the magic
//   packet, then datapoint 101 = true (hub mode: without it the keypad sends no arm frame). fzAck: a frame with
//   datapoint 27 / 28 is answered with datapoint 23 = true (the keypad retries until it gets it). Device
//   announce: hub mode again, then the volatile settings 104 / 105 / 106 / 107 / 110 the hub has a state for.
//   z2m sends each as dataRequest with seq 1 (UINT16, little-endian 01 00), default response off.
//   F3b: `armed` / `tamper` writes are z2m's `to: v => v ? 1 : 0`, a number, so a VALUE datapoint (type 2), not the boolean one (value_twin below);
//   the keypad's own ACK (fz_ack, DP23 = true) stays the boolean z2m's fzAck sends.
// Deferred:
//   - user_last_seen (the local ISO time of each badge / code event): not in C9's scope; ctx.wall_clock (C9)
//     now gives a decoder the local time to build it from;
//   - the mcuVersionRequest tuyaBase sends at configure.
// z2m-source: daewoo.ts #WKE502Z
#include <cstdio>
#include <utility>

#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/factories.hpp"

namespace zhc::devices::daewoo {
namespace {
using ::zhc::tuya::TuyaDpMapEntry;
using ::zhc::TuyaDpType;
namespace dp = ::zhc::tuya::dp;

// Datapoints 26-29: the action plus the state z2m sets with it (expand_cfg = row of kActions).
struct ActionRow { const char* action; const char* key; bool value; };
constexpr ActionRow kActions[] = {
    {"disarm", "sos_alarm", false}, {"arm_away", "armed", true}, {"arm_home", "armed", true}, {"sos", "sos_alarm", true} };
bool expand_action(const TuyaDpMapEntry& e, const Value&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* row = static_cast<const ActionRow*>(e.expand_cfg);
    Value a{}; a.type = ValueType::StringRef; a.str = row->action;
    Value b{}; b.type = ValueType::Bool; b.b = row->value;
    out.put("action", a);
    out.put(row->key, b);
    return true;
}
// Datapoint 112: z2m String(v).
bool expand_user_id(const TuyaDpMapEntry& e, const Value& raw, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    char buf[24];   // any int64: 20 digits + sign
    int n;
    if (raw.type == ValueType::Uint) n = std::snprintf(buf, sizeof(buf), "%llu", static_cast<unsigned long long>(raw.u));
    else if (raw.type == ValueType::Int) n = std::snprintf(buf, sizeof(buf), "%lld", static_cast<long long>(raw.i));
    else return false;
    const char* s = ctx.alloc_str(buf, static_cast<std::size_t>(n));
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put(e.out_key, v);
}
// z2m `[23, "armed", {to: v => v ? 1 : 0}]` and the same for `tamper` (DP24): a JS number, so tz.datapoints writes a VALUE datapoint (type 2, 0 / 1), not the boolean one (F3b).
// A Bool row beside this decode-only value twin writes the s32 (tz_tuya_datapoints, has_value_twin); the twin reads a value report as z2m's `v === 1`, the Bool row any other wire type.
constexpr ::zhc::tuya::TuyaEnumEntry kValueOne[] = { {1, "true"} };
constexpr TuyaDpMapEntry value_twin(std::uint8_t dp_id, const char* key) {
    return { dp_id, key, TuyaDpType::Numeric, 1, kValueOne, 1,
             static_cast<std::uint16_t>(::zhc::tuya::kTuyaDpFlagDecodeOnly | ::zhc::tuya::kTuyaDpFlagNumericLookup), 0.0f, &::zhc::tuya::tuya_dp_expand_value_is, nullptr };
}
#define ACTION_DP(id, row) TuyaDpMapEntry{ id, nullptr, TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_action, &kActions[row] }
struct cfg {
    static constexpr TuyaDpMapEntry e[] = {
        dp::binary(23, "armed"),
        value_twin(23, "armed"),
        dp::numeric(3, "battery"),
        dp::binary(24, "tamper"),
        value_twin(24, "tamper"),
        TuyaDpMapEntry{ 25, "arm_mode", TuyaDpType::Enum, 1, nullptr, 0 },
        ACTION_DP(26, 0), ACTION_DP(27, 1), ACTION_DP(28, 2), ACTION_DP(29, 3),
        dp::numeric(103, "arm_delay_time"),
        dp::binary(104, "beep_sound_enabled"),
        dp::binary(105, "quick_home_enabled"),
        dp::binary(106, "quick_disarm_enabled"),
        dp::binary(107, "quick_arm_enabled"),
        dp::text(108, "admin_code"),
        dp::text(109, "last_added_user_code"),
        dp::binary(110, "quick_sos_enabled"),
        dp::binary(111, "arm_delay_beep_sound"),
        TuyaDpMapEntry{ 112, "user_id", TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_user_id, nullptr },
        dp::ignored(101),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
#undef ACTION_DP
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
// sendDataPointBool(endpoint 1, dp, v, "dataRequest", 1).
bool send_bool(RuntimeContext& ctx, std::uint8_t dp, bool v) {
    const std::uint8_t body[] = { 0x01, 0x00, dp, 0x01, 0x00, 0x01, static_cast<std::uint8_t>(v) };
    return ctx.configure_cmd &&
           ctx.configure_cmd(ctx.device_index, 1, 0xEF00, 0x00, body, sizeof(body), kStepFlagDisableDefaultResponse, 0, 0);
}
bool fz_ack(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
            RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    for (const TuyaDpRecord& d : dps)
        if (d.dp_id == 27 || d.dp_id == 28) { send_bool(ctx, 23, true); break; }
    return false;   // publishes nothing
}
constexpr FzConverter kFzAck = [] {
    FzConverter c = ::zhc::tuya::factory::detail::BoundFz<cfg>::converter;
    c.fn.tuya_fn = fz_ack;
    c.user_config = nullptr;
    return c;
}();
const FzConverter* const kFz[] = { FX::fz_list[0], FX::fz_list[1], &kFzAck };
void on_event(std::uint16_t, EventId event, RuntimeContext& ctx) {
    if (event != EventId::Announce) return;
    send_bool(ctx, 101, true);
    static constexpr std::pair<std::uint8_t, const char*> kVolatile[] = {
        {104, "beep_sound_enabled"}, {105, "quick_home_enabled"}, {106, "quick_disarm_enabled"},
        {107, "quick_arm_enabled"}, {110, "quick_sos_enabled"} };
    static constexpr const char* kOff[] = { "0", "false", "OFF" };
    static constexpr const char* kOn[] = { "1", "true", "ON" };
    for (const auto& [dp, key] : kVolatile) {
        if (ctx.state_index(key, kOn, 3) >= 0) send_bool(ctx, dp, true);
        else if (ctx.state_index(key, kOff, 3) >= 0) send_bool(ctx, dp, false);
    }
}
constexpr const char* kActionValues[] = { "disarm", "arm_away", "arm_home", "sos" };
#define SETTING(k, d) {k, ExposeType::Binary, Access::StateSet, nullptr, d, nullptr, 0}
constexpr Expose kExp[] = {
    {"arm_mode", ExposeType::Numeric, Access::State, nullptr,
     "Arm mode reported at startup only: 0=disarmed, 2=armed. NOT updated in real-time.", nullptr, 0},
    {"armed", ExposeType::Binary, Access::StateSet, nullptr,
     "Arm state \xE2\x80\x94 write true to manually confirm arm_away/arm_home to the keypad", nullptr, 0},
    {"sos_alarm", ExposeType::Binary, Access::State, nullptr,
     "SOS alarm active \xE2\x80\x94 set true by SOS keypress, cleared false by disarm", nullptr, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is tampered", nullptr, 0},
    {"user_id", ExposeType::String, Access::State, nullptr,
     "User ID (RFID badge slot or PIN index) that triggered the last action", nullptr, 0},
    {"last_added_user_code", ExposeType::String, Access::State, nullptr, "Last code entered by a user", nullptr, 0},
    {"admin_code", ExposeType::String, Access::StateSet, nullptr, "Admin code (change with caution)", nullptr, 0},
    {"arm_delay_time", ExposeType::Numeric, Access::StateSet, "s", "Delay before arming (0-180 s)", nullptr, 0,
     ExposeCategory::State, 0, 180, 0},
    SETTING("beep_sound_enabled", "Enable keypad beep on key press"),
    SETTING("arm_delay_beep_sound", "Beep during arm delay countdown"),
    SETTING("quick_home_enabled", "Allow arm-home without entering a code"),
    SETTING("quick_arm_enabled", "Allow arm-away without entering a code"),
    SETTING("quick_disarm_enabled", "Allow disarm without entering a code"),
    SETTING("quick_sos_enabled", "Allow SOS without entering a code"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActionValues,
     sizeof(kActionValues) / sizeof(kActionValues[0])},
};
#undef SETTING
// Magic packet, then dataRequest datapoint 101 (bool) = true: [seq 1 LE, dp, type, len hi lo, value].
constexpr std::uint8_t kHubMode[] = { 0x01, 0x00, 101, 0x01, 0x00, 0x01, 0x01 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs),
     0, 0},
    {ConfigStepOp::Cmd, 1, 0xEF00, 0x00, 0, kHubMode, sizeof(kHubMode), 0, 0},
};
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE200_rt5dklro" };
}  // namespace

extern const PreparedDefinition kDef_WKE502Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="WKE502Z", .vendor="DAEWOO",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=nullptr, .on_event=on_event,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::daewoo
