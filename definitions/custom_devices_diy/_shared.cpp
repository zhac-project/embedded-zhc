// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// custom_devices_diy shared converters. See `_shared.hpp` for the contract.
//
// z2m-source: zigbee-herdsman-converters/src/devices/custom_devices_diy.ts
#include "definitions/custom_devices_diy/_shared.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::custom_devices_diy {

namespace {

// presentValue (0x0055) as `l<endpoint>`, utils.precisionRound(value, 3).
bool fz_ptvo_analog_input(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                          RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("85");
    if (!v) return false;
    double d = 0.0;
    if (v->type == ValueType::Float)     d = static_cast<double>(v->f);
    else if (v->type == ValueType::Uint) d = static_cast<double>(v->u);
    else if (v->type == ValueType::Int)  d = static_cast<double>(v->i);
    else return false;
    char key[8];
    const int n = std::snprintf(key, sizeof(key), "l%u", static_cast<unsigned>(msg.src_endpoint));
    const char* k = n > 0 ? ctx.alloc_str(key, static_cast<std::size_t>(n)) : nullptr;
    if (!k) return false;
    Value o{};
    o.type = ValueType::Float;
    o.f = static_cast<float>(std::round(d * 1000.0) / 1000.0);
    return out.put(k, o);
}

constexpr ::zhc::generic::ZclWriteLookup kPtvoActions[] = {
    {"release", 0}, {"single", 1}, {"double", 2}, {"tripple", 3}, {"hold", 4},
};
constexpr ::zhc::generic::ZclAttrRow kPtvoActionRows[] = {
    {0x0055, "action", 1, kPtvoActions, sizeof(kPtvoActions) / sizeof(kPtvoActions[0])},
};
constexpr ::zhc::generic::ZclAttrMap kPtvoActionMap{kPtvoActionRows, 1};

constexpr ::zhc::generic::ZclWriteLookup kDnckatActions[] = { {"release", 1}, {"hold", 0} };
constexpr ::zhc::generic::ZclAttrRow kDnckatRows[] = {
    {0x0000, "action", 1, kDnckatActions, sizeof(kDnckatActions) / sizeof(kDnckatActions[0])},
};
constexpr ::zhc::generic::ZclAttrMap kDnckatMap{kDnckatRows, 1};

// presentValue as a single float, as tzLocal.ptvo_switch_analog_input writes it.
constexpr ::zhc::generic::ZclWriteSpec kPtvoSpecs[kPtvoChannels] = {
    {"l1", 0x0055, 0x39, 0, nullptr, 0}, {"l2", 0x0055, 0x39, 0, nullptr, 0},
    {"l3", 0x0055, 0x39, 0, nullptr, 0}, {"l4", 0x0055, 0x39, 0, nullptr, 0},
    {"l5", 0x0055, 0x39, 0, nullptr, 0}, {"l6", 0x0055, 0x39, 0, nullptr, 0},
    {"l7", 0x0055, 0x39, 0, nullptr, 0}, {"l8", 0x0055, 0x39, 0, nullptr, 0},
};

}  // namespace

extern const FzConverter kFzPtvoAnalogInput{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ptvo_analog_input },
    .user_config       = nullptr,
};

namespace {
bool fz_ptvo_analog_input_described(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                                    RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const bool any = fz_ptvo_analog_input(msg, self, def, ctx, out);
    const Value* v = msg.payload.find("85");
    const Value* d = msg.payload.find("28");   // description
    if (!v || !d) return any;
    double raw = 0.0;
    if (v->type == ValueType::Float)     raw = static_cast<double>(v->f);
    else if (v->type == ValueType::Uint) raw = static_cast<double>(v->u);
    else if (v->type == ValueType::Int)  raw = static_cast<double>(v->i);
    else return any;
    char desc[48] = {};
    if (d->type == ValueType::StringRef && d->str) std::snprintf(desc, sizeof(desc), "%s", d->str);
    else if (d->type == ValueType::BytesRef) {
        const std::size_t n = d->bytes.size() < sizeof(desc) - 1 ? d->bytes.size() : sizeof(desc) - 1;
        std::memcpy(desc, d->bytes.data(), n);
    } else return any;
    if (!desc[0]) return any;
    char* comma = std::strchr(desc, ',');
    const char* devid = nullptr;
    if (comma) { *comma = '\0'; devid = comma + 1; char* c2 = std::strchr(comma + 1, ','); if (c2) *c2 = '\0'; }
    const char* unit = desc;
    const unsigned ep = msg.src_endpoint;
    char key[72];
    if (devid && *devid) {
        std::snprintf(key, sizeof(key), "device_l%u", ep);
        const char* k = ctx.alloc_str(key, std::strlen(key));
        const char* s = ctx.alloc_str(devid, std::strlen(devid));
        if (k && s) { Value o{}; o.type = ValueType::StringRef; o.str = s; out.put(k, o); }
    }
    if (!*unit) return true;
    auto round_to = [](double x, int dp) { const double f = dp == 1 ? 10.0 : dp == 2 ? 100.0 : 1000.0; return std::round(x * f) / f; };
    double val = round_to(raw, 1);
    static constexpr struct { const char* unit; const char* name; } kNames[] = {
        {"C", "temperature"}, {"%", "humidity"}, {"m", "altitude"}, {"Pa", "pressure"}, {"ppm", "quality"},
        {"psize", "particle_size"}, {"V", "voltage"}, {"A", "current"}, {"Wh", "energy"}, {"W", "power"},
        {"Hz", "frequency"}, {"pf", "power_factor"}, {"lx", "illuminance"} };
    if ((std::strcmp(unit, "A") == 0 || std::strcmp(unit, "pf") == 0) && raw < 1) val = round_to(raw, 3);
    char name[56] = {};
    if (std::strncmp(unit, "mcpm", 4) == 0 || std::strncmp(unit, "ncpm", 4) == 0) {
        if (unit[4] == 'A') std::snprintf(name, sizeof(name), "%.4s10", unit);
        else std::snprintf(name, sizeof(name), "%s", unit);
        val = round_to(raw, 2);
    } else {
        for (const auto& n : kNames) if (std::strcmp(unit, n.unit) == 0) std::snprintf(name, sizeof(name), "%s", n.name);
        // parseInt: an optional sign and a leading digit make a number.
        const char* u = (*unit == '-' || *unit == '+') ? unit + 1 : unit;
        if (!name[0] && *u >= '0' && *u <= '9') std::snprintf(name, sizeof(name), "val%s", unit);
    }
    if (!name[0]) return true;
    std::snprintf(key, sizeof(key), "%s_l%u", name, ep);
    const char* k = ctx.alloc_str(key, std::strlen(key));
    if (!k) return true;
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(val);
    out.put(k, o);
    return true;
}
}  // namespace

extern const FzConverter kFzPtvoAnalogInputDescribed{
    .family            = FrameFamily::Zcl,
    .cluster           = "genAnalogInput",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ptvo_analog_input_described },
    .user_config       = nullptr,
};


extern const FzConverter kFzPtvoMultistateAction = ::zhc::generic::zcl_attr_fz("genMultistateInput", &kPtvoActionMap);
extern const FzConverter kFzDnckatButtons = ::zhc::generic::zcl_attr_fz("genOnOff", &kDnckatMap);

// ponytail: one converter per channel because the frame's endpoint is the converter's;
// widen kPtvoChannels if a ptvo firmware with more endpoints gets a def.
extern const TzConverter kTzPtvoAnalogInput[kPtvoChannels] = {
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[0], 1),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[1], 2),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[2], 3),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[3], 4),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[4], 5),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[5], 6),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[6], 7),
    ::zhc::generic::zcl_write_tz("genAnalogInput", 0x000C, &kPtvoSpecs[7], 8),
};

}  // namespace zhc::custom_devices_diy
