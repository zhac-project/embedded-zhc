// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara ZNYB01LM Smart bathroom heater T1
// (z2m v26.92.0 parity, added v26.83.0).
// z2m-source: lumi.ts #ZNYB01LM (lumi.bhf_light.acn001)
//
// z2m: m.light({colorTemp: [153, 370], effect: false, powerOnBehavior: false}) —
// on/off, brightness, color_temp, color_temp_startup; no lumi_basic — plus
// lumiBathroomHeaterT1 on manuSpecificLumi:
//   0x024F packed u64 (also inside the 0x00F7 heartbeat after 0x78 0x27): target
//          temperature (bits 63-48, 0.01 °C) → current_heating_setpoint, current
//          temperature (47-32) → local_temperature, control (31-24: power nibble +
//          mode {warm 0, dry 3, fan_only 4, exhaust 5}) → heater_power,
//          operating_mode, system_mode, running_state; fan control (23-16: fan
//          {low 0, medium 1, high 2} nibble + swing 0x0C on / 0x0D off) → fan_mode,
//          swing_mode. All-ones fields are "unknown".
//   0x0256 mute_prompt_tone, 0x0257 mute prompt window (start minutes in the low
//   16 bits, end in the high 16, as HH:MM), 0x02BE constant_temperature_mode,
//   0x0518 night_light_mode (bit 0 clear = on).
// Writes: the packed attribute with only the changed field set (the rest all
// ones); fan_mode / swing_mode take the other half of the fan byte, and each mute
// time the other time, from the hub's kept state (z2m reads the device first and
// falls back on its state). configure reads the five attributes.
// Deferred: the night_light_mode write (z2m read-modify-writes a 32-bit field
// of which the hub keeps one bit), identify.
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::lumi {
namespace {

constexpr const char* kModes[] = {"warm", nullptr, nullptr, "dry", "fan_only", "exhaust"};
constexpr const char* kFans[] = {"low", "medium", "high"};

bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}
bool put_temp(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t raw) {
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(raw) / 100.0f;
    return out.put(key, o);
}
// decodeYubaPackedState.
bool put_packed(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, std::uint64_t p) {
    bool any = false;
    const std::uint64_t target = (p >> 48) & 0xFFFF, current = (p >> 32) & 0xFFFF;
    const unsigned control = (p >> 24) & 0xFF, fan = (p >> 16) & 0xFF;
    if (target != 0xFFFF) any |= put_temp(out, "current_heating_setpoint", target);
    if (current != 0xFFFF) any |= put_temp(out, "local_temperature", current);
    if (control != 0xFF) {
        const bool powered = (control >> 4) == 1;
        const unsigned mode = control & 0x0F;
        any |= put_bool(out, "heater_power", powered);
        if (!powered) {
            put_str(out, "operating_mode", "off");
            put_str(out, "system_mode", "off");
            put_str(out, "running_state", "idle");
            put_str(out, "swing_mode", "off");
        } else if (mode < std::size(kModes) && kModes[mode]) {
            put_str(out, "operating_mode", kModes[mode]);
            put_str(out, "system_mode", mode == 0 ? "heat" : mode == 3 ? "dry" : "fan_only");
            put_str(out, "running_state", mode == 0 ? "heat" : "fan_only");
        }
    }
    if (fan != 0xFF) {
        const unsigned speed = fan >> 4, swing = fan & 0x0F;
        if (speed < std::size(kFans)) any |= put_str(out, "fan_mode", kFans[speed]);
        if (swing == 0x0C || swing == 0x0D) any |= put_str(out, "swing_mode", swing == 0x0C ? "on" : "off");
    }
    return any;
}
bool fz_heater(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    auto num = [&msg](const char* id, std::uint64_t& n) {
        const Value* v = msg.payload.find(id);
        if (!v || v->type != ValueType::Uint) return false;
        n = v->u;
        return true;
    };
    std::uint64_t n = 0;
    if (num("702", n)) any |= put_bool(out, "constant_temperature_mode", n == 1);   // 0x02BE
    if (num("598", n)) any |= put_bool(out, "mute_prompt_tone", n == 1);            // 0x0256
    if (num("599", n)) {                                                             // 0x0257
        const unsigned start = n & 0xFFFF, end = (n >> 16) & 0xFFFF;
        if (start < 1440 && end < 1440) {
            char b[6];
            std::snprintf(b, sizeof(b), "%02u:%02u", start / 60, start % 60);
            if (const char* s = ctx.alloc_str(b, 5)) any |= put_str(out, "mute_prompt_start_time", s);
            std::snprintf(b, sizeof(b), "%02u:%02u", end / 60, end % 60);
            if (const char* s = ctx.alloc_str(b, 5)) any |= put_str(out, "mute_prompt_end_time", s);
        }
    }
    if (num("1304", n)) any |= put_bool(out, "night_light_mode", (n & 1) == 0);    // 0x0518
    if (num("591", n)) {                                                             // 0x024F
        any |= put_packed(out, n);
    } else if (const Value* hb = msg.payload.find("247"); hb && hb->type == ValueType::BytesRef) {
        const auto b = hb->bytes;
        for (std::size_t i = 0; i + 10 <= b.size(); ++i) {
            if (b[i] != 0x78 || b[i + 1] != 0x27) continue;
            std::uint64_t p = 0;
            for (int k = 7; k >= 0; --k) p = (p << 8) | b[i + 2 + k];
            any |= put_packed(out, p);
            break;
        }
    }
    return any;
}
constexpr FzConverter kFzHeater{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_heater },
    .user_config       = nullptr,
};

bool write_attr(std::span<std::uint8_t> out, std::size_t& out_size, std::uint16_t attr, std::uint8_t type,
                std::uint64_t v, std::size_t len) {
    if (out.size() < 8 + len) return false;
    const std::uint8_t h[] = {0x14, 0x5F, 0x11, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), type};
    std::memcpy(out.data(), h, sizeof(h));
    for (std::size_t k = 0; k < len; ++k) out[8 + k] = static_cast<std::uint8_t>(v >> (8 * k));
    out_size = 8 + len;
    return true;
}
int index_of(const char* s, const char* const* labels, std::size_t n) {
    for (std::size_t i = 0; s && i < n; ++i)
        if (labels[i] && std::strcmp(s, labels[i]) == 0) return static_cast<int>(i);
    return -1;
}
// "HH:MM" (24 h) → minutes; -1 when malformed.
int clock_minutes(const char* s) {
    if (!s || std::strlen(s) != 5 || s[2] != ':') return -1;
    for (int i : {0, 1, 3, 4})
        if (s[i] < '0' || s[i] > '9') return -1;
    const int h = (s[0] - '0') * 10 + (s[1] - '0'), m = (s[3] - '0') * 10 + (s[4] - '0');
    return h < 24 && m < 60 ? h * 60 + m : -1;
}
int state_minutes(RuntimeContext& ctx, const char* key) {
    char b[48];
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, b, sizeof(b))) return -1;
    return clock_minutes(b);
}
constexpr std::uint64_t kFanState[] = {0xFFFD, 0xFFFE, 0xFFFF};

bool tz_heater(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
               RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const char* s = in.type == ValueType::StringRef ? in.str : nullptr;
    if (key == "current_heating_setpoint") {
        double d = 0;
        if (in.type == ValueType::Float)     d = in.f;
        else if (in.type == ValueType::Int)  d = static_cast<double>(in.i);
        else if (in.type == ValueType::Uint) d = static_cast<double>(in.u);
        else return false;
        if (!(d >= 16 && d <= 45)) return false;
        const std::uint64_t t = static_cast<std::uint64_t>(std::llround(d * 100));
        return write_attr(out, out_size, 0x024F, 0x27, (t << 48) | 0x0000FFFFFFFFFFFFull, 8);
    }
    if (key == "operating_mode" || key == "system_mode") {
        int mode = -1;   // -2 = off
        if (s && std::strcmp(s, "off") == 0) mode = -2;
        else if (key == "operating_mode") mode = index_of(s, kModes, std::size(kModes));
        else if (s && std::strcmp(s, "heat") == 0) mode = 0;
        else if (s && std::strcmp(s, "dry") == 0) mode = 3;
        else if (s && std::strcmp(s, "fan_only") == 0) mode = 4;
        if (mode == -1) return false;
        const std::uint64_t p = mode == -2 ? 0xFFFFFFFF0FFFFFFCull
                                           : 0xFFFFFFFF00FFFFFFull | (std::uint64_t(0x10 | mode) << 24);
        return write_attr(out, out_size, 0x024F, 0x27, p, 8);
    }
    if (key == "fan_mode" || key == "swing_mode") {
        static constexpr const char* kSwing[] = {"on", "off"};
        int fan = -1, swing = -1;
        if (key == "fan_mode") {
            fan = index_of(s, kFans, std::size(kFans));
            swing = ctx.state_index("swing_mode", kSwing, std::size(kSwing));
        } else {
            swing = index_of(s, kSwing, std::size(kSwing));
            fan = ctx.state_index("fan_mode", kFans, std::size(kFans));
        }
        if (fan < 0 || swing < 0) return false;   // z2m: "Cannot set … until … is known"
        const std::uint64_t control = (std::uint64_t(fan) << 4) | (swing == 0 ? 0x0C : 0x0D);
        return write_attr(out, out_size, 0x024F, 0x27, 0xFFFFFFFFFF000000ull | (control << 16) | kFanState[fan], 8);
    }
    if (key == "mute_prompt_start_time" || key == "mute_prompt_end_time") {
        const bool start = key == "mute_prompt_start_time";
        const int minutes = clock_minutes(s);
        const int other = state_minutes(ctx, start ? "mute_prompt_end_time" : "mute_prompt_start_time");
        if (minutes < 0 || other < 0) return false;
        const std::uint32_t v = start ? (std::uint32_t(other) << 16) | std::uint32_t(minutes)
                                      : (std::uint32_t(minutes) << 16) | std::uint32_t(other);
        return write_attr(out, out_size, 0x0257, 0x23, v, 4);
    }
    return false;
}
constexpr TzConverter heater_tz(const char* key) {
    return TzConverter{ .key = key, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
                        .fn = tz_heater, .user_config = nullptr };
}
constexpr TzConverter kTzSetpoint = heater_tz("current_heating_setpoint");
constexpr TzConverter kTzOperatingMode = heater_tz("operating_mode");
constexpr TzConverter kTzSystemMode = heater_tz("system_mode");
constexpr TzConverter kTzFanMode = heater_tz("fan_mode");
constexpr TzConverter kTzSwingMode = heater_tz("swing_mode");
constexpr TzConverter kTzMuteStart = heater_tz("mute_prompt_start_time");
constexpr TzConverter kTzMuteEnd = heater_tz("mute_prompt_end_time");
constexpr ::zhc::lumi::LumiSetting kMuteTone{0x0256, 0x20, ::zhc::lumi::LumiSettingKind::Binary};
constexpr ::zhc::lumi::LumiSetting kConstantTemp{0x02BE, 0x20, ::zhc::lumi::LumiSettingKind::Binary};
constexpr TzConverter kTzMuteTone = ::zhc::lumi::lumi_setting_tz("mute_prompt_tone", &kMuteTone);
constexpr TzConverter kTzConstantTemp = ::zhc::lumi::lumi_setting_tz("constant_temperature_mode", &kConstantTemp);

struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // m.light: no lumi_basic
    static constexpr std::array<const FzConverter*, 2> fz{{
        &::zhc::generic::kFzColorTempStartup,
        &kFzHeater,
    }};
    static constexpr std::array<const TzConverter*, 10> tz{{
        &::zhc::generic::kTzColorTempStartup,
        &kTzSetpoint, &kTzOperatingMode, &kTzSystemMode, &kTzFanMode, &kTzSwingMode, &kTzMuteStart, &kTzMuteEnd,
        &kTzMuteTone, &kTzConstantTemp,
    }};
};
using FX = ::zhc::lumi::factory::LumiLight<
    ::zhc::lumi::factory::LumiLightOpts{
        .level      = true,
        .color_temp = true,
    }, X
>;

constexpr const char* kZigbeeModels[] = { "lumi.bhf_light.acn001" };
constexpr const char* kSystemModes[] = { "off", "heat", "dry", "fan_only" };
constexpr const char* kRunningStates[] = { "idle", "heat", "fan_only" };
constexpr const char* kSwingModes[] = { "off", "on" };
constexpr const char* kOperatingModes[] = { "off", "warm", "dry", "fan_only", "exhaust" };

constexpr Expose kExposes[] = {
    {"state",      ExposeType::Binary,  Access::StateSet, nullptr, "Light state",        nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness",         nullptr, 0},
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Colour temperature", nullptr, 0,
     ExposeCategory::State, 153, 370, 1},
    {"color_temp_startup", ExposeType::Numeric, Access::StateSet, "mired",
     "Color temperature after cold power on of this light", nullptr, 0, ExposeCategory::State, 153, 370, 1},
    {"local_temperature", ExposeType::Numeric, Access::State, "°C", "Current temperature measured on the device",
     nullptr, 0},
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "°C", "Temperature setpoint", nullptr, 0,
     ExposeCategory::State, 16, 45, 1},
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kSystemModes,
     std::size(kSystemModes)},
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunningStates,
     std::size(kRunningStates)},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the fan", kFans, std::size(kFans)},
    {"swing_mode", ExposeType::Enum, Access::StateSet, nullptr, "Swing mode", kSwingModes, std::size(kSwingModes)},
    {"heater_power", ExposeType::Binary, Access::State, nullptr, "Bathroom heater power", nullptr, 0},
    {"operating_mode", ExposeType::Enum, Access::StateSet, nullptr, "Bathroom heater operating mode", kOperatingModes,
     std::size(kOperatingModes)},
    {"night_light_mode", ExposeType::Binary, Access::State, nullptr, "Enable scheduled night-light mode", nullptr, 0,
     ExposeCategory::Config},
    {"mute_prompt_tone", ExposeType::Binary, Access::StateSet, nullptr, "Mute device operation prompt tones", nullptr, 0,
     ExposeCategory::Config},
    {"mute_prompt_start_time", ExposeType::String, Access::StateSet, nullptr,
     "Prompt-tone mute start time in HH:MM format", nullptr, 0, ExposeCategory::Config},
    {"mute_prompt_end_time", ExposeType::String, Access::StateSet, nullptr,
     "Prompt-tone mute end time in HH:MM format", nullptr, 0, ExposeCategory::Config},
    {"constant_temperature_mode", ExposeType::Binary, Access::StateSet, nullptr,
     "Automatically regulate warm-air speed at the target temperature", nullptr, 0, ExposeCategory::Config},
};

constexpr std::uint8_t kReadHeater[] = { 0x4F, 0x02, 0x56, 0x02, 0x57, 0x02, 0xBE, 0x02, 0x18, 0x05 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadHeater, sizeof(kReadHeater), 0, 0x115F },
};

}  // namespace

extern const PreparedDefinition kDef_ZNYB01LM{
    .zigbee_models=kZigbeeModels,.zigbee_models_count=sizeof(kZigbeeModels)/sizeof(kZigbeeModels[0]),
    .model               = "ZNYB01LM",
    .vendor              = "Aqara",
    .meta                = nullptr,
    .exposes             = kExposes,
    .exposes_count       = sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels        = nullptr,
    .white_labels_count  = 0,
    .from_zigbee         = FX::fz_list,
    .from_zigbee_count   = FX::fz_count,
    .to_zigbee           = FX::tz_list,
    .to_zigbee_count     = FX::tz_count,
    .configure           = nullptr,
    .on_event            = nullptr,
    .config_steps        = kSteps,
    .config_steps_count  = sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
