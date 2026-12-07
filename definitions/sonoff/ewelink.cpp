// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared sonoff converter — SONOFF eWeLink 0xFC11 relay settings decoder, see ewelink.hpp.
// z2m-source: sonoff.ts sonoffExtend (externalSwitchTriggerMode, detachRelayModeControl) + the
// m.binary / m.numeric / m.enumLookup rows of the multi-channel switches.
#include "definitions/sonoff/ewelink.hpp"

#include <cstdio>

namespace zhc::sonoff {
namespace {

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
                       RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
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
        static constexpr const char* kOutletKeys[] = { "detach_relay_outlet1", "detach_relay_outlet2",
                                                       "detach_relay_outlet3" };
        constexpr std::size_t kMax = sizeof(kOutletKeys) / sizeof(kOutletKeys[0]);
        const std::size_t outlets = def.endpoint_map_count < kMax ? def.endpoint_map_count : kMax;
        for (std::size_t i = 0; i < outlets; ++i) any |= put_bool(out, kOutletKeys[i], (v >> i) & 1);
    }
    return any;
}

}  // namespace zhc::sonoff
