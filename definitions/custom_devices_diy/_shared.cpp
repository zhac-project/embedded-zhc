// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// custom_devices_diy shared converters. See `_shared.hpp` for the contract.
//
// z2m-source: zigbee-herdsman-converters/src/devices/custom_devices_diy.ts
#include "definitions/custom_devices_diy/_shared.hpp"

#include <cmath>
#include <cstdio>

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
