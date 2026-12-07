// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara ZNCWWSQ01LM — Smart pet feeder C1 (white label PETC1-M01).
// z2m-source: lumi.ts #ZNCWWSQ01LM (aqara.feeder.acn001)
//
// z2m lumi_feeder: everything goes through manuSpecificLumi 0xFFF1, an octet
// string [00 05|02, seq, attribute (4 B, BE), length, value (BE)]:
//   0x04150055 feed            0x041502BC feeding report (source, size)
//   0x0D680055 portions_per_day (u16)    0x0D690055 weight_per_day (u32)
//   0x0D0B0055 error           0x04170055 led_indicator   0x04160055 child_lock
//   0x04180055 mode {manual 0, schedule 1}
//   0x0E5C0055 serving_size    0x0E5F0055 portion_weight (written as u32, read as
//                                                         the value's first byte, as z2m)
// Writes go out as [00 02 seq …]; seq is z2m's per-device sendSeq (+1 before each
// write, +1 after). forcePowerSource mains; configure reads 0xFFF1. No lumi_basic.
// Deferred: schedule (a list of {days, hour, minute, size} objects).
#include <algorithm>
#include <cstring>
#include <iterator>
#include <span>

#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"

namespace zhc::devices::lumi {
namespace {

std::uint32_t be(std::span<const std::uint8_t> b) {
    std::uint32_t v = 0;
    for (std::uint8_t x : b) v = (v << 8) | x;
    return v;
}
bool put_str(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* s) {
    Value o{}; o.type = ValueType::StringRef; o.str = s;
    return out.put(key, o);
}
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint8_t v) {
    if (v > 1) return false;   // z2m getFromLookup {1, 0}
    Value o{}; o.type = ValueType::Bool; o.b = v == 1;
    return out.put(key, o);
}
bool put_uint(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint32_t v) {
    Value o{}; o.type = ValueType::Uint; o.u = v;
    return out.put(key, o);
}

bool fz_feeder(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("65521");   // 0xFFF1
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 8) return false;
    const auto b = v->bytes;
    const std::uint32_t attr = be(b.subspan(3, 4));
    const std::size_t len = std::min<std::size_t>(b[7], b.size() - 8);
    const auto val = b.subspan(8, len);
    switch (attr) {
        case 0x04150055: return put_str(out, "feed", "");
        case 0x041502BC: {   // "SS,Z…": source in chars 0-1, size in char 3
            if (val.size() < 4) return false;
            static constexpr const char* kSources[] = {"schedule", "manual", "remote"};
            const int src = (val[0] - '0') * 10 + (val[1] - '0');
            if (src >= 0 && src < 3) put_str(out, "feeding_source", kSources[src]);
            return val[3] >= '0' && val[3] <= '9' && put_uint(out, "feeding_size", val[3] - '0');
        }
        case 0x0D680055: return val.size() >= 2 && put_uint(out, "portions_per_day", be(val.first(2)));
        case 0x0D690055: return val.size() >= 4 && put_uint(out, "weight_per_day", be(val.first(4)));
        case 0x0D0B0055: return !val.empty() && put_bool(out, "error", val[0]);
        case 0x04170055: return !val.empty() && put_bool(out, "led_indicator", val[0]);
        case 0x04160055: return !val.empty() && put_bool(out, "child_lock", val[0]);
        case 0x04180055:
            return !val.empty() && val[0] <= 1 && put_str(out, "mode", val[0] == 1 ? "schedule" : "manual");
        case 0x0E5C0055: return !val.empty() && put_uint(out, "serving_size", val[0]);
        case 0x0E5F0055: return !val.empty() && put_uint(out, "portion_weight", val[0]);
        default: return false;
    }
}
constexpr FzConverter kFzFeeder{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_feeder },
    .user_config       = nullptr,
};

// One lumi_feeder key: its attribute, value length and (for strings) its labels
// {off/0 label, on/1 label}.
struct FeederKey {
    std::uint32_t attr;
    std::uint8_t  len;
    const char*   off_label;
    const char*   on_label;
};
bool tz_feeder(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
               RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const auto* k = static_cast<const FeederKey*>(self.user_config);
    if (!k) return false;
    std::uint32_t value = 0;
    if (key == "feed") {
        value = 1;
    } else if (k->on_label) {
        const bool s = in.type == ValueType::StringRef && in.str;
        if (in.type == ValueType::Bool) value = in.b ? 1 : 0;
        else if (s && std::strcmp(in.str, k->on_label) == 0) value = 1;
        else if (s && std::strcmp(in.str, k->off_label) == 0) value = 0;
        else return false;
    } else if (in.type == ValueType::Uint) {
        value = static_cast<std::uint32_t>(in.u);
    } else if (in.type == ValueType::Int && in.i >= 0) {
        value = static_cast<std::uint32_t>(in.i);
    } else if (in.type == ValueType::Float && in.f >= 0.0f && in.f < 4294967295.0f) {
        value = static_cast<std::uint32_t>(in.f + 0.5f);
    } else {
        return false;
    }
    // z2m entity.sendSeq: incremented before the write and once more after it.
    std::uint8_t seq = 1;
    if (DeviceRuntimeState* st = ctx.device_state()) {
        seq = static_cast<std::uint8_t>(st->scratch[0] + 1);
        st->scratch[0] = static_cast<std::uint8_t>(seq + 1);
    }
    const std::size_t n = 8 + k->len;
    if (out.size() < 9 + n) return false;
    std::size_t p = 0;
    for (std::uint8_t x : {std::uint8_t{0x14}, std::uint8_t{0x5F}, std::uint8_t{0x11}, std::uint8_t{0x00},
                           std::uint8_t{0x02}, std::uint8_t{0xF1}, std::uint8_t{0xFF}, std::uint8_t{0x41},
                           static_cast<std::uint8_t>(n), std::uint8_t{0x00}, std::uint8_t{0x02}, seq})
        out[p++] = x;
    for (int s = 24; s >= 0; s -= 8) out[p++] = static_cast<std::uint8_t>(k->attr >> s);
    out[p++] = k->len;
    for (int s = 8 * (k->len - 1); s >= 0; s -= 8) out[p++] = static_cast<std::uint8_t>(value >> s);
    out_size = p;
    return true;
}
constexpr FeederKey kFeed{0x04150055, 1, nullptr, nullptr};
constexpr FeederKey kLed{0x04170055, 1, "OFF", "ON"};
constexpr FeederKey kChildLock{0x04160055, 1, "UNLOCK", "LOCK"};
constexpr FeederKey kMode{0x04180055, 1, "manual", "schedule"};
constexpr FeederKey kServingSize{0x0E5C0055, 4, nullptr, nullptr};
constexpr FeederKey kPortionWeight{0x0E5F0055, 4, nullptr, nullptr};
constexpr TzConverter feeder_tz(const char* key, const FeederKey* k) {
    return TzConverter{ .key = key, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
                        .fn = tz_feeder, .user_config = k };
}
constexpr TzConverter kTzFeed = feeder_tz("feed", &kFeed);
constexpr TzConverter kTzLed = feeder_tz("led_indicator", &kLed);
constexpr TzConverter kTzChildLock = feeder_tz("child_lock", &kChildLock);
constexpr TzConverter kTzMode = feeder_tz("mode", &kMode);
constexpr TzConverter kTzServingSize = feeder_tz("serving_size", &kServingSize);
constexpr TzConverter kTzPortionWeight = feeder_tz("portion_weight", &kPortionWeight);

const FzConverter* const kFz[] = { &kFzFeeder };
const TzConverter* const kTz[] = { &kTzFeed, &kTzLed, &kTzChildLock, &kTzMode, &kTzServingSize, &kTzPortionWeight };
constexpr const char* kModels[] = { "aqara.feeder.acn001" };
constexpr const char* kFeedValues[] = { "", "START" };
constexpr const char* kSources[] = { "schedule", "manual", "remote" };
constexpr const char* kModes[] = { "schedule", "manual" };
constexpr Expose kExposes[] = {
    {"feed", ExposeType::Enum, Access::StateSet, nullptr, "Start feeding", kFeedValues, std::size(kFeedValues)},
    {"feeding_source", ExposeType::Enum, Access::State, nullptr, "Feeding source", kSources, std::size(kSources)},
    {"feeding_size", ExposeType::Numeric, Access::State, "portion", "Feeding size", nullptr, 0},
    {"portions_per_day", ExposeType::Numeric, Access::State, nullptr, "Portions per day", nullptr, 0},
    {"weight_per_day", ExposeType::Numeric, Access::State, "g", "Weight per day", nullptr, 0},
    {"error", ExposeType::Binary, Access::State, nullptr, "Indicates whether there is an error with the feeder", nullptr, 0},
    {"led_indicator", ExposeType::Binary, Access::StateSet, nullptr,
     "LED indicator will be disabled every day from 21:00 to 09:00", nullptr, 0, ExposeCategory::Config},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device",
     nullptr, 0},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Feeding mode", kModes, std::size(kModes)},
    {"serving_size", ExposeType::Numeric, Access::StateSet, "portion", "One serving size", nullptr, 0,
     ExposeCategory::Config, 1, 10},
    {"portion_weight", ExposeType::Numeric, Access::StateSet, "g", "Portion weight", nullptr, 0,
     ExposeCategory::Config, 1, 20},
};
constexpr std::uint8_t kReadFff1[] = { 0xF1, 0xFF };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadFff1, sizeof(kReadFff1), 0, 0x115F },
};

constexpr WhiteLabel kWhiteLabels_ZNCWWSQ01LM[] = {
    {"Aqara","PETC1-M01"},
};

}  // namespace

extern const PreparedDefinition kDefZNCWWSQ01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNCWWSQ01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_ZNCWWSQ01LM, .white_labels_count=sizeof(kWhiteLabels_ZNCWWSQ01LM)/sizeof(kWhiteLabels_ZNCWWSQ01LM[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override = 0x01,   // ZCL Basic 0x0007 = Mains (single phase): z2m forcePowerSource
};

}  // namespace zhc::devices::lumi
