// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared sonoff converter — SONOFF eWeLink 0xFC11 relay settings decoder + detach writer, see ewelink.hpp.
// z2m-source: sonoff.ts sonoffExtend (externalSwitchTriggerMode, detachRelayModeControl) + the
// m.binary / m.numeric / m.enumLookup rows of the multi-channel switches.
#include "definitions/sonoff/ewelink.hpp"

#include <cstdio>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::device_state

namespace zhc::sonoff {
namespace {

// scratch[0]: kDetachKnown | the outlet bits of the last detachRelayMode2 reported or written; 0 = none.
constexpr std::size_t  kDetachSlot  = 0;
constexpr std::uint8_t kDetachKnown = 0x80;
constexpr std::size_t  kMaxOutlets  = 3;
std::size_t outlet_count(const PreparedDefinition& def) {
    return def.endpoint_map_count < kMaxOutlets ? def.endpoint_map_count : kMaxOutlets;
}
// The definition's outlets: z2m's composite has detach_relay_outlet1..N, the bits above N written 0.
std::uint8_t outlet_mask(const PreparedDefinition& def) {
    return static_cast<std::uint8_t>((1u << outlet_count(def)) - 1);
}

const Value* attr(const DecodedMessage& msg, std::uint16_t id) {
    char key[8];
    std::snprintf(key, sizeof(key), "%u", static_cast<unsigned>(id));
    return msg.payload.find(key);
}

bool as_int(const Value* v, std::int64_t& out) {
    if (!v) return false;
    if (v->type == ValueType::Uint) { out = static_cast<std::int64_t>(v->u); return true; }
    if (v->type == ValueType::Int)  { out = v->i; return true; }
    if (v->type == ValueType::Bool) { out = v->b ? 1 : 0; return true; }
    return false;
}

bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}
bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}

}  // namespace

bool fz_ewelink_switch(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* cfg = static_cast<const EwelinkCfg*>(self.user_config);
    if (!cfg) return false;
    const std::uint8_t f = cfg->features;
    bool any = false;
    std::int64_t v = 0;
    // m.binary valueOn [true, 1] / [true, 0x14]: the on value is true, anything else false.
    if ((f & kEwNetworkIndicator) && as_int(attr(msg, 0x0001), v)) any |= put_bool(out, "network_indicator", v == 1);
    if ((f & kEwTurboMode) && as_int(attr(msg, 0x0012), v)) any |= put_bool(out, "turbo_mode", v == 0x14);
    if (f & kEwDelayedPowerOn) {
        // endpointName l1 / l2: the channel's own key, from its endpoint only.
        static constexpr const char* kStateKeys[] = { "delayed_power_on_state_channel_1",
                                                      "delayed_power_on_state_channel_2" };
        if (msg.src_endpoint >= 1 && msg.src_endpoint <= 2 && as_int(attr(msg, 0x0014), v))
            any |= put_bool(out, kStateKeys[msg.src_endpoint - 1], v == 1);
        if (as_int(attr(msg, 0x0015), v)) {
            Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v) / 2.0f;   // scale 2
            any |= out.put("delayed_power_on_time", o);
        }
    }
    if ((f & kEwExternalTrigger) && as_int(attr(msg, 0x0016), v)) {
        const char* mode = "edge";   // z2m: a value the lookup lacks reads as edge
        for (const auto& m : kEwTriggerModes)
            if (static_cast<std::int64_t>(m.value) == v) mode = m.label;
        any |= put_str(out, "external_trigger_mode", mode);
    }
    if ((f & kEwDeviceWorkMode) && as_int(attr(msg, 0x0018), v) && v >= 0 && v <= 1)
        any |= put_str(out, "device_work_mode", kEwDeviceWorkModeValues[v]);
    if ((f & kEwDetachRelay) && as_int(attr(msg, 0x0019), v)) {
        static constexpr const char* kOutletKeys[kMaxOutlets] = { "detach_relay_outlet1", "detach_relay_outlet2",
                                                                  "detach_relay_outlet3" };
        for (std::size_t i = 0; i < outlet_count(def); ++i) any |= put_bool(out, kOutletKeys[i], (v >> i) & 1);
        if (DeviceRuntimeState* st = ctx.device_state())
            st->scratch[kDetachSlot] = static_cast<std::uint8_t>(kDetachKnown | (v & outlet_mask(def)));
    }
    return any;
}

bool tz_ewelink_detach(std::string_view, const Value& input, const TzConverter& self, const PreparedDefinition& def,
                       RuntimeContext& ctx, std::span<std::uint8_t> out_frame, std::size_t& out_size) {
    out_size = 0;
    const auto* bit = static_cast<const std::uint8_t*>(self.user_config);
    if (!bit || !(*bit & outlet_mask(def))) return false;
    bool on = false;
    if (input.type == ValueType::Bool) on = input.b;
    else if (input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "ENABLE") == 0) on = true;
    else if (!(input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "DISABLE") == 0)) return false;
    DeviceRuntimeState* st = ctx.device_state();
    std::uint8_t mask = 0;
    if (st && (st->scratch[kDetachSlot] & kDetachKnown))
        mask = static_cast<std::uint8_t>(st->scratch[kDetachSlot] & outlet_mask(def));
    mask = static_cast<std::uint8_t>(on ? (mask | *bit) : (mask & ~*bit));
    static constexpr ::zhc::generic::ZclWriteSpec kSpec{ nullptr, 0x0019, 0x18, 0, nullptr, 0,
                                                         ::zhc::generic::kZclWriteFlagDefaultResponse };
    static constexpr TzConverter kWrite = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kSpec);
    Value v{}; v.type = ValueType::Uint; v.u = mask;
    if (!::zhc::generic::tz_zcl_write_attr(self.key, v, kWrite, def, ctx, out_frame, out_size)) return false;
    if (st) st->scratch[kDetachSlot] = static_cast<std::uint8_t>(kDetachKnown | mask);
    return true;
}

}  // namespace zhc::sonoff
