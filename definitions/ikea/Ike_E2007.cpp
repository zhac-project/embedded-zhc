// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Ikea E2007 — STARKVIND air purifier (white label E2006, the table model).
//
// z2m-source: ikea.ts #E2007 — ikeaAirPurifier() on IKEA's manuSpecificIkeaAirPurifier cluster (0xFC7D, code
// 0x117C; W6-T7c3, was an empty definition):
//   particulateMatter25Measurement 0x0004 → pm25 (65535 → -1) + air_quality (EU AQI bands); filterRunTime 0x0000 →
//   filter_age + replace_filter (≥ 259200 min); deviceRunTime 0x0008 → device_age; controlPanelLight 0x0003 →
//   led_enable (0 = on); childLock 0x0005 → child_lock; fanSpeed 0x0007 → fan_speed ((v − 5) × 2 / 10 from 10, else
//   0); fanMode 0x0006 → fan_mode ("off" / "auto" / the speed as text) + fan_state.
//   Writes (manufacturer code 0x117C): fan_mode / fan_state (fan_state ON = auto; a speed n = n / 2 × 10 + 5),
//   child_lock (UNLOCK 0, else 1), led_enable (on 0, off 1). Configure: bind, reporting of pm25 / filterRunTime /
//   fanMode / fanSpeed, reads of controlPanelLight / childLock / filterRunTime.
// m.identify as E1746 (W6-T7c). Not ported: OTA, the HA discovery percentage override.
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::ikea {
namespace {

constexpr std::uint16_t kIkea = 0x117C;
constexpr std::uint16_t kCluster = 0xFC7D;

bool uint_attr(const DecodedMessage& msg, const char* id, std::uint64_t& v) {
    const Value* p = msg.payload.find(id);
    if (!p || (p->type != ValueType::Uint && p->type != ValueType::Bool)) return false;   // BOOLEAN: 0 / 1
    v = p->type == ValueType::Bool ? (p->b ? 1 : 0) : p->u;
    return true;
}
bool put_word(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}
bool put_uint(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t u) {   // minutes up to 2^32
    Value o{}; o.type = ValueType::Uint; o.u = u;
    return out.put(key, o);
}
bool put_num(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, double d) {
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(d);
    return out.put(key, o);
}
// ((v − 5) × 2) / 10 as JavaScript prints it (one decimal at most).
const char* speed_text(RuntimeContext& ctx, std::uint64_t v) {
    char b[16];
    const int n = std::snprintf(b, sizeof b, "%g", static_cast<double>(v - 5) * 2 / 10);
    return n > 0 && static_cast<std::size_t>(n) < sizeof b ? ctx.alloc_str(b, static_cast<std::size_t>(n)) : nullptr;
}

bool fz_air_purifier(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    std::uint64_t v = 0;
    if (uint_attr(msg, "4", v)) {
        const char* aq = v <= 10 ? "excellent" : v <= 20 ? "good" : v <= 25 ? "moderate" : v <= 50 ? "poor"
                       : v <= 75 ? "unhealthy" : v <= 800 ? "hazardous" : v < 65535 ? "out_of_range" : "unknown";
        any |= put_num(out, "pm25", v == 65535 ? -1.0 : static_cast<double>(v));
        any |= put_word(out, "air_quality", aq);
    }
    if (uint_attr(msg, "0", v)) {
        any |= put_bool(out, "replace_filter", v >= 259200);
        any |= put_uint(out, "filter_age", v);
    }
    if (uint_attr(msg, "8", v)) any |= put_uint(out, "device_age", v);
    if (uint_attr(msg, "3", v)) any |= put_bool(out, "led_enable", v == 0);
    if (uint_attr(msg, "5", v)) any |= put_bool(out, "child_lock", v != 0);   // LOCK
    if (uint_attr(msg, "7", v)) any |= put_num(out, "fan_speed", v >= 10 ? static_cast<double>(v - 5) * 2 / 10 : 0.0);
    if (uint_attr(msg, "6", v)) {
        const char* mode = v >= 10 ? speed_text(ctx, v) : v == 1 ? "auto" : "off";
        if (mode) {
            any |= put_word(out, "fan_mode", mode);
            any |= put_bool(out, "fan_state", std::strcmp(mode, "off") != 0);
        }
    }
    return any;
}

// The write as z2m: a word (case-insensitive), a number, or a Bool where the expose is binary.
bool lower_word(const Value& v, char* b, std::size_t cap) {
    if (v.type != ValueType::StringRef || !v.str || std::strlen(v.str) >= cap) return false;
    std::size_t i = 0;
    for (; v.str[i]; ++i) b[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(v.str[i])));
    b[i] = '\0';
    return true;
}
bool tz_air_purifier(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition& def,
                     RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    char w[16];
    std::uint64_t raw = 0;
    std::uint16_t attr = 0;
    std::uint8_t type = 0x10;   // BOOLEAN
    if (key == "fan_mode" || key == "fan_state") {
        attr = 0x0006;
        type = 0x20;   // UINT8
        double speed = 0;
        if (v.type == ValueType::Bool) {
            if (key != "fan_state") return false;
            std::strcpy(w, v.b ? "auto" : "off");
        } else if (v.type == ValueType::Uint || v.type == ValueType::Int || v.type == ValueType::Float) {
            std::snprintf(w, sizeof w, "%g", v.type == ValueType::Uint ? double(v.u) : v.type == ValueType::Int ? double(v.i) : double(v.f));
        } else if (!lower_word(v, w, sizeof w)) {
            return false;
        }
        if (key == "fan_state" && !std::strcmp(w, "on")) std::strcpy(w, "auto");
        if (!std::strcmp(w, "off")) raw = 0;
        else if (!std::strcmp(w, "auto")) raw = 1;
        else {
            char* end = nullptr;
            speed = std::strtod(w, &end);
            const double r = speed / 2.0 * 10 + 5;   // (Number(value) / 2.0) * 10 + 5
            if (!*w || *end || !std::isfinite(r) || r < 0 || r > 255 || r != std::floor(r)) return false;
            raw = static_cast<std::uint64_t>(r);
        }
    } else if (key == "child_lock") {
        attr = 0x0005;
        if (v.type == ValueType::Bool) raw = v.b ? 1 : 0;   // the hub's binary: true = LOCK
        else if (lower_word(v, w, sizeof w)) raw = std::strcmp(w, "unlock") ? 1 : 0;
        else return false;   // z2m assertString
    } else if (key == "led_enable") {
        attr = 0x0003;
        if (v.type == ValueType::Bool) raw = v.b ? 0 : 1;
        else if (lower_word(v, w, sizeof w) && (!std::strcmp(w, "true") || !std::strcmp(w, "false"))) raw = w[0] == 't' ? 0 : 1;
        else return false;
    } else {
        return false;
    }
    const ::zhc::generic::ZclWriteSpec spec{nullptr, attr, type, kIkea, nullptr, 0};
    TzConverter t = self;
    t.user_config = &spec;
    Value u{}; u.type = ValueType::Uint; u.u = raw;
    return ::zhc::generic::tz_zcl_write_attr(key, u, t, def, ctx, out, n);
}

constexpr FzConverter kFzAirPurifier{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificIkeaAirPurifier",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fz_air_purifier},
    .user_config = nullptr};
#define TZ(k) TzConverter{.key = k, .cluster = "manuSpecificIkeaAirPurifier", .cluster_id = kCluster, \
                          .command_id = 0x02, .fn = tz_air_purifier, .user_config = nullptr}
constexpr TzConverter kTz[] = { TZ("fan_mode"), TZ("fan_state"), TZ("child_lock"), TZ("led_enable") };
#undef TZ
const FzConverter* const kFzList[] = { &kFzAirPurifier };
const TzConverter* const kTzList[] = { &kTz[0], &kTz[1], &kTz[2], &kTz[3], &::zhc::generic::kTzIdentify };

constexpr const char* kModels_E2007[] = { "STARKVIND Air purifier", "STARKVIND Air purifier table" };
constexpr const char* kFanModes[] = { "off", "auto", "1", "2", "3", "4", "5", "6", "7", "8", "9" };
constexpr const char* kAirQuality[] = { "excellent", "good", "moderate", "poor", "unhealthy", "hazardous",
                                        "out_of_range", "unknown" };
constexpr auto kCfg = ExposeCategory::Config;
constexpr auto kDiag = ExposeCategory::Diagnostic;
constexpr Expose kExp[] = {
    {"fan_state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this fan", nullptr, 0},
    {"fan_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this fan", kFanModes,
     sizeof(kFanModes) / sizeof(kFanModes[0])},
    {"fan_speed", ExposeType::Numeric, Access::State, nullptr, "Current fan speed", nullptr, 0, ExposeCategory::State,
     0, 9, 0},
    {"pm25", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM2.5 (particulate matter) concentration",
     nullptr, 0},
    {"air_quality", ExposeType::Enum, Access::State, nullptr, "Calculated air quality", kAirQuality,
     sizeof(kAirQuality) / sizeof(kAirQuality[0])},
    {"led_enable", ExposeType::Binary, Access::StateSet, nullptr, "Controls the LED", nullptr, 0, kCfg},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Controls physical input on the device", nullptr, 0,
     kCfg},
    {"replace_filter", ExposeType::Binary, Access::State, nullptr,
     "Indicates if the filter is older than 6 months and needs replacing", nullptr, 0, kDiag},
    {"filter_age", ExposeType::Numeric, Access::State, "minutes", "Duration the filter has been used", nullptr, 0,
     kDiag},
    {"device_age", ExposeType::Numeric, Access::State, "minutes", "Duration the air purifier has been used", nullptr,
     0, kDiag},
    ::zhc::generic::kExposeIdentify,   // m.identify
};
constexpr BindingSpec kBind[] = { {1, kCluster} };
constexpr ReportingSpec kRep[] = {
    {1, kCluster, 0x0004, 0x21, 60, 3600, 1, kIkea},     // particulateMatter25Measurement
    {1, kCluster, 0x0000, 0x23, 3600, 3600, 0, kIkea},   // filterRunTime
    {1, kCluster, 0x0006, 0x20, 0, 3600, 1, kIkea},      // fanMode
    {1, kCluster, 0x0007, 0x20, 0, 3600, 1, kIkea},      // fanSpeed
};
constexpr std::uint8_t kReads[] = { 0x03, 0x00, 0x05, 0x00, 0x00, 0x00 };   // controlPanelLight, childLock, filterRunTime
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Read, 1, kCluster, 0, 0, kReads, sizeof(kReads), 0, kIkea} };

}  // namespace

constexpr WhiteLabel kWhiteLabels_E2007[] = {
    {"IKEA","E2006"},
};
extern const PreparedDefinition kDef_E2007{
    .zigbee_models=kModels_E2007, .zigbee_models_count=sizeof(kModels_E2007)/sizeof(kModels_E2007[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2007", .vendor="Ikea",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWhiteLabels_E2007, .white_labels_count=sizeof(kWhiteLabels_E2007)/sizeof(kWhiteLabels_E2007[0]),
    .from_zigbee=kFzList, .from_zigbee_count=sizeof(kFzList)/sizeof(kFzList[0]),
    .to_zigbee=kTzList, .to_zigbee_count=sizeof(kTzList)/sizeof(kTzList[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::ikea
