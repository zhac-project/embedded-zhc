// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// smarthjemmet.dk MULTI-ZIG-SW / QUAD-ZIG-SW (one z2m surface, two definitions): endpoints button_1..4 = 2..5.
//   fzLocal.multi_zig_sw_switch_buttons: genMultistateInput presentValue 0 release / 1 single / 2 double /
//     3 triple / 4 hold -> action "button_<n>_<word>";
//   fzLocal.multi_zig_sw_battery: genPowerCfg batteryVoltage (100 mV) -> voltage mV, battery = min((mV - 2200) / 8,
//     100);
//   tzLocal.multi_zig_sw_switch_type: switch_type_<n> on endpoint button_<n> -> genOnOffSwitchCfg switchType (enum8,
//     switch 0 / multi-click 2; herdsman max 2, numbers above it refused), routed by the endpoint map.
//   z2m's fzLocal.multi_zig_sw_switch_config publishes `switch_type_button_<n>`, a key it does not expose; here the
//   read-back of switchType is published under the exposed `switch_type_<n>` (suffixed `_button_<n>` by the map), the
//   state z2m's write returns.
// z2m-source: custom_devices_diy.ts #MULTI-ZIG-SW #QUAD-ZIG-SW
#include <cmath>
#include <cstdio>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::custom_devices_diy::multi_zig_sw {

inline bool fz_buttons(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kWords[] = { "release", "single", "double", "triple", "hold" };
    if (msg.src_endpoint < 2 || msg.src_endpoint > 5) return false;
    const Value* v = msg.payload.find("85");   // presentValue
    if (!v || v->type != ValueType::Uint || v->u >= sizeof(kWords) / sizeof(kWords[0])) return false;
    char buf[24];
    const int w = std::snprintf(buf, sizeof(buf), "button_%u_%s", static_cast<unsigned>(msg.src_endpoint - 1), kWords[v->u]);
    const char* s = (w > 0 && static_cast<std::size_t>(w) < sizeof(buf)) ? ctx.alloc_str(buf, static_cast<std::size_t>(w)) : nullptr;
    if (!s) return false;
    Value a{}; a.type = ValueType::StringRef; a.str = s;
    return out.put("action", a);
}
inline bool fz_battery(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("32");   // batteryVoltage
    if (!v || v->type != ValueType::Uint) return false;
    const double mv = static_cast<double>(v->u) * 100.0;
    Value b{}; b.type = ValueType::Float; b.f = static_cast<float>(std::fmin((mv - 2200.0) / 8.0, 100.0));
    Value u{}; u.type = ValueType::Uint; u.u = static_cast<std::uint64_t>(mv);
    return out.put("battery", b) | out.put("voltage", u);
}
constexpr FzConverter attr_fz(const char* cluster, FromZigbeeFn fn) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = { .zcl_fn = fn }, .user_config = nullptr };
}
inline constexpr FzConverter kFzButtons = attr_fz("genMultistateInput", fz_buttons);
inline constexpr FzConverter kFzBattery = attr_fz("genPowerCfg", fz_battery);

inline constexpr ::zhc::generic::ZclWriteLookup kSwitchTypes[] = { {"switch", 0}, {"multi-click", 2} };
inline constexpr const char* kSwitchTypeValues[] = { "switch", "multi-click" };
#define ZHC_MULTI_ZIG_SW_TYPE(n)                                                                                       \
    inline constexpr ::zhc::generic::ZclAttrRow kTypeRows##n[] = {                                                    \
        {0x0000, "switch_type_" #n, 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0])} };               \
    inline constexpr ::zhc::generic::ZclAttrMap kTypeMap##n{ kTypeRows##n, 1 };                                       \
    inline constexpr FzConverter kFzType##n =                                                                          \
        ::zhc::generic::on_endpoint(::zhc::generic::zcl_attr_fz("genOnOffSwitchCfg", &kTypeMap##n), (n) + 1);        \
    inline constexpr ::zhc::generic::ZclWriteSpec kTypeSpec##n{ "switch_type_" #n, 0x0000, 0x30, 0, kSwitchTypes,     \
                                                                sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]),      \
                                                                0, 1, 0, 2 };                                         \
    inline constexpr TzConverter kTzType##n =                                                                          \
        ::zhc::generic::type_range_write_tz("genOnOffSwitchCfg", 0x0007, &kTypeSpec##n);
ZHC_MULTI_ZIG_SW_TYPE(1)
ZHC_MULTI_ZIG_SW_TYPE(2)
ZHC_MULTI_ZIG_SW_TYPE(3)
ZHC_MULTI_ZIG_SW_TYPE(4)
#undef ZHC_MULTI_ZIG_SW_TYPE

inline const FzConverter* const kFz[] = { &kFzButtons, &kFzBattery, &kFzType1, &kFzType2, &kFzType3, &kFzType4 };
inline const TzConverter* const kTz[] = { &kTzType1, &kTzType2, &kTzType3, &kTzType4 };
inline constexpr const char* kActions[] = { "single", "double", "triple", "hold", "release" };
inline constexpr Expose kExp[] = {
    {"switch_type_1_button_1", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypeValues, 2},
    {"switch_type_2_button_2", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypeValues, 2},
    {"switch_type_3_button_3", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypeValues, 2},
    {"switch_type_4_button_4", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSwitchTypeValues, 2},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
inline constexpr ::zhc::EndpointLabel kEp[] = { {"button_1", 2}, {"button_2", 3}, {"button_3", 4}, {"button_4", 5} };

}  // namespace zhc::devices::custom_devices_diy::multi_zig_sw
