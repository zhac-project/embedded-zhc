// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya MG-DIM02Z dimmer module with power monitoring (`_TZE284_da26abzz`).
// New upstream in z2m v26.102.0 (#13039).
//
// Brightness (dp142) is 0..1000 on the wire, published 0..254 like z2m (`scale0_254to0_1000`, rounded: wire 250 -> 64, 700 -> 178).
// The `brightness` write is z2m's convLocal.mgDim02zBrightness (tuya.ts:221-244): a value <= 0 sends ONLY dp141 = false (no dp142); any other
// value is clamped to 1..254 and written to dp142 as round(v * 1000 / 254), and when the message has no `state` dp141 = true goes first (the frame
// before the main one). z2m's `skip: stateOnAndBrightnessPresent` on dp141 (tuya.ts:3100) is the `state` row: a state write is dropped when the
// message carries `brightness` and the kept state is already the written one (dp::state_skip_on_brightness).
// min/max_brightness (dp143/144) are raw 10..1000 upstream and stay raw.
//
// z2m-source: tuya.ts #MG-DIM02Z.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"

#include <algorithm>
#include <cstring>
#include <span>
#include <string_view>

namespace zhc::devices::tuya {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kPowerOnState[] = {
    {0, "power_off"}, {1, "power_on"}, {2, "memory"} };
constexpr const char* kPowerOnStateOpts[] = { "memory", "power_on", "power_off" };

struct cfg_mg_dim02z {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::numeric(21, "current", 1000),
        ::zhc::tuya::dp::numeric(22, "power",   10),
        ::zhc::tuya::dp::numeric(23, "voltage", 10),
        ::zhc::tuya::dp::state_skip_on_brightness(141, "state"),
        ::zhc::tuya::dp::scale_0_254(142, "brightness"),
        ::zhc::tuya::dp::numeric(143, "min_brightness", 1),
        ::zhc::tuya::dp::numeric(144, "max_brightness", 1),
        ::zhc::tuya::dp::enum_lookup(146, "power_on_state", kPowerOnState, 3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg_mg_dim02z>;

// dp141 as its own one-row map: the frame of a brightness write that switches the light (the `state` row of the def carries the skip flag).
constexpr ::zhc::tuya::TuyaDpMapEntry kStateOnly[] = { ::zhc::tuya::dp::binary(141, "state") };
constexpr ::zhc::tuya::TuyaDatapointMap kStateMap{ kStateOnly, 1 };
constexpr ::zhc::tuya::TuyaDpMapEntry kBrightnessOnly[] = { ::zhc::tuya::dp::scale_0_254(142, "brightness") };
constexpr ::zhc::tuya::TuyaDatapointMap kBrightnessMap{ kBrightnessOnly, 1 };

Value bool_value(bool b) { Value v{}; v.type = ValueType::Bool; v.b = b; return v; }

bool tz_mg_brightness(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                      RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    double v = 0;
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = static_cast<double>(in.f);
    else return false;
    if (v != v) return false;   // NaN
    TzConverter as_state = self;
    as_state.user_config = &kStateMap;
    if (v <= 0) return ::zhc::tuya::tz_tuya_datapoints("state", bool_value(false), as_state, def, ctx, out, out_size);
    bool message_has_state = false;
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i)
        if (ctx.tz_message[i].key && std::strcmp(ctx.tz_message[i].key, "state") == 0) message_has_state = true;
    if (!message_has_state) {
        if (ctx.tz_frame == 1) return ::zhc::tuya::tz_tuya_datapoints("state", bool_value(true), as_state, def, ctx, out, out_size);
        if (ctx.tz_frame == 0) ctx.tz_frames_before = 1;
    }
    Value w{}; w.type = ValueType::Float; w.f = static_cast<float>(std::min(254.0, std::max(1.0, v)));
    TzConverter as_bri = self;
    as_bri.user_config = &kBrightnessMap;
    return ::zhc::tuya::tz_tuya_datapoints(key, w, as_bri, def, ctx, out, out_size);
}
constexpr TzConverter kTzBrightness{
    .key = "brightness", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
    .command_id = 0x00, .fn = &tz_mg_brightness, .user_config = &kBrightnessMap };
const TzConverter* const kTz[] = { &kTzBrightness, &::zhc::tuya::factory::detail::BoundTz<cfg_mg_dim02z>::converter };

constexpr Expose kExposes[] = {
    { "state",      ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "brightness", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 254, 1 },
    { "min_brightness", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Minimum brightness limit", nullptr, 0, ExposeCategory::Config, 10, 1000, 10 },
    { "max_brightness", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Maximum brightness limit", nullptr, 0, ExposeCategory::Config, 10, 1000, 10 },
    { "power_on_state", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "Power-on state after power loss", kPowerOnStateOpts, 3, ExposeCategory::Config },
    { "power",   ExposeType::Numeric, ::zhc::Access::State, "W", nullptr, nullptr, 0 },
    { "current", ExposeType::Numeric, ::zhc::Access::State, "A", nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, ::zhc::Access::State, "V", nullptr, nullptr, 0 },
};

constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[]  = { "_TZE284_da26abzz" };

}  // namespace

extern const PreparedDefinition kDef_MG_DIM02Z{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="MG-DIM02Z", .vendor="Tuya",
    .meta=nullptr,
    .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr };

}  // namespace zhc::devices::tuya
