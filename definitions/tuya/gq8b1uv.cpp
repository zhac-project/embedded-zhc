// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: gq8b1uv Zigbee smart dimmer.
// z2m-source: tuya.ts #gq8b1uv — legacy.fromZigbee.tuya_dimmer (dp 1 state; dp 3 dimmerLevel, value type:
// brightness = mapNumberRange(v, 10, 1000, 0, 254), level = v), legacy.toZigbee.tuya_dimmer_state (dp 1) and
// tuya_dimmer_level (brightness 0..254 -> dp 3 mapNumberRange(v, 0, 254, 0, 1000), else refused);
// configure: magic packet + bind genOnOff / genLevelCtrl.
#include <cmath>
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {

constexpr const char* kModels[] = { "gq8b1uv" };

// utils.mapNumberRange with precision 0 = Math.round (half up).
double map_range(double v, double fl, double fh, double tl, double th) {
    return std::floor(tl + (v - fl) * (th - tl) / (fh - fl) + 0.5);
}

bool expand_level(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double v = 0;
    if (raw.type == ValueType::Uint) v = static_cast<double>(raw.u);
    else if (raw.type == ValueType::Int) v = static_cast<double>(raw.i);
    else return false;
    Value b{}; b.type = ValueType::Int; b.i = static_cast<std::int64_t>(map_range(v, 10, 1000, 0, 254));
    out.put("brightness", b);
    out.put("level", raw);
    return true;
}

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0 },
    { 3, "brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 0.0f, &expand_level, nullptr },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap{ kEntries, sizeof(kEntries) / sizeof(kEntries[0]) };
constexpr FzConverter kFzDp{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap,
};
const FzConverter* const kFz[] = { &kFzDp };

constexpr ::zhc::tuya::TuyaDpMapEntry kStateEntries[] = { { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0 } };
constexpr ::zhc::tuya::TuyaDatapointMap kStateMap{ kStateEntries, sizeof(kStateEntries) / sizeof(kStateEntries[0]) };
constexpr ::zhc::tuya::TuyaDpMapEntry kLevelEntries[] = { { 3, "brightness", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0 } };
constexpr ::zhc::tuya::TuyaDatapointMap kLevelMap{ kLevelEntries, sizeof(kLevelEntries) / sizeof(kLevelEntries[0]) };
constexpr TzConverter kTzLevelRaw{
    .key = "brightness", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &::zhc::tuya::tz_tuya_datapoints, .user_config = &kLevelMap,
};
bool tz_brightness(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    double v = 0;
    if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) v = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) v = in.f;
    else return false;
    if (v < 0 || v > 254) return false;   // z2m: "Dimmer brightness is out of range 0..254"
    Value raw{}; raw.type = ValueType::Uint; raw.u = static_cast<std::uint64_t>(map_range(v, 0, 254, 0, 1000));
    return ::zhc::tuya::tz_tuya_datapoints(key, raw, kTzLevelRaw, def, ctx, out, out_size);
}
constexpr TzConverter kTzBrightness{
    .key = "brightness", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_brightness, .user_config = nullptr,
};
constexpr TzConverter kTzState{
    .key = "state", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &::zhc::tuya::tz_tuya_datapoints, .user_config = &kStateMap,
};
const TzConverter* const kTz[] = { &kTzState, &kTzBrightness };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_fac588940e7e;
}
extern const PreparedDefinition kDefgq8b1uv{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="gq8b1uv",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::magic_packet(),.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
