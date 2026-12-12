// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya SP107E-Zigbee (`_TZE204_zajeikkt`) addressable LED music
// controller — triaged in R9 (N47), ported in R10 (N51).
//
// DP5 `color` (Task 62): a 12-hex-character string datapoint HHHHSSSSVVVV, hue 0..360, saturation x10 and value fixed 1000 (tuya.ts:32339-32348,
// `Number.parseInt` of each four characters; the saturation is read / 10). Published as `hue` and `saturation` (z2m: the light_colorhs composite);
// written from `hue` + `saturation` (the sibling of the same message, else the kept state) or `color_hs` ("hue,saturation"), as the string z2m builds:
// [hue, saturation * 10, 1000] each Math.round -> 4 hex digits. Not ported: DP113 `falling_dot_color` (a second composite of the same codec; the hub has no
// second colour key pair). rgb_order / led_chip values outside the tables abstain where z2m publishes "unknown".
//
// z2m-source: tuya.ts #SP107E-Zigbee (+ ms032zColorOrder, sp107eLedChips).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <string_view>

namespace zhc::devices::tuya {
namespace {

static constexpr const auto& kSp107eRgbOrder = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3d815a01222c;
constexpr ::zhc::tuya::TuyaEnumEntry kSp107eLedChip[] = {
    {0, "WS2811"}, {1, "DMX512"}, {2, "FW1935"}, {3, "APA102"}, {4, "SC6803"},
    {5, "WS2801"}, {6, "UCS1903"}, {7, "TM1812"}, {8, "TM1814"}, {9, "SK6812"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kSp107eMode[] = {
    {1, "solid"}, {2, "effects"}, {3, "music_strip"}, {4, "music_screen"},
};

// DP5 -> hue / saturation (a string datapoint arrives as bytes).
bool expand_sp107e_color(const ::zhc::tuya::TuyaDpMapEntry&, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::BytesRef || raw.bytes.size() < 8) return false;
    char h[5] = {}, s[5] = {};
    std::memcpy(h, raw.bytes.data(), 4);
    std::memcpy(s, raw.bytes.data() + 4, 4);
    char* eh = nullptr; char* es = nullptr;
    const long hv = std::strtol(h, &eh, 16), sv = std::strtol(s, &es, 16);
    if (eh != h + 4 || es != s + 4) return false;   // z2m parseInt would give NaN
    Value vh{}; vh.type = ValueType::Int; vh.i = hv;
    Value vs{}; vs.type = ValueType::Float; vs.f = static_cast<float>(sv) / 10.0f;
    out.put("hue", vh);
    out.put("saturation", vs);
    return true;
}
constexpr ::zhc::tuya::TuyaDpMapEntry kSpColorRow[1] = { ::zhc::tuya::dp::text(5, "color") };
constexpr ::zhc::tuya::TuyaDatapointMap kSpColorMap{ kSpColorRow, 1 };
bool sp_number(const Value& in, double& v) {
    if      (in.type == ValueType::Int)   v = static_cast<double>(in.i);
    else if (in.type == ValueType::Uint)  v = static_cast<double>(in.u);
    else if (in.type == ValueType::Float) v = static_cast<double>(in.f);
    else return false;
    return v == v;
}
// hue / saturation / color_hs -> DP5 (z2m tuya.ts:32339-32348).
bool tz_sp107e_color(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def, RuntimeContext& ctx,
                     std::span<std::uint8_t> out, std::size_t& out_size) {
    double h = 0, s = 0;
    if (key == "color_hs") {
        if (in.type != ValueType::StringRef || !in.str) return false;
        char* e1 = nullptr;
        h = std::strtod(in.str, &e1);
        if (e1 == in.str || *e1 != ',') return false;
        char* e2 = nullptr;
        s = std::strtod(e1 + 1, &e2);
        if (e2 == e1 + 1) return false;
    } else {
        const bool is_hue = key == "hue";
        double mine = 0, other = 0;
        if (!sp_number(in, mine)) return false;
        const char* sib = is_hue ? "saturation" : "hue";
        const Value* t = tz_take(ctx, sib);
        if (t) {
            if (!sp_number(*t, other)) return false;
        } else {
            char b[48];
            if (!ctx.state_text || !ctx.state_text(ctx.device_index, sib, b, sizeof b)) return false;   // z2m needs both halves of the composite
            b[sizeof b - 1] = '\0';
            char* e = nullptr;
            other = std::strtod(b, &e);
            if (e == b) return false;
        }
        h = is_hue ? mine : other;
        s = is_hue ? other : mine;
    }
    if (!(h >= 0 && h <= 360 && s >= 0 && s <= 100)) return false;
    char hex[13];
    std::snprintf(hex, sizeof hex, "%04x%04x%04x", static_cast<unsigned>(std::floor(h + 0.5)), static_cast<unsigned>(std::floor(s * 10.0 + 0.5)), 1000u);
    Value w{}; w.type = ValueType::StringRef; w.str = hex;
    TzConverter as_text = self;
    as_text.user_config = &kSpColorMap;
    return ::zhc::tuya::tz_tuya_datapoints("color", w, as_text, def, ctx, out, out_size);
}
constexpr TzConverter kTzSpHue{ .key = "hue", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_sp107e_color, .user_config = &kSpColorMap };
constexpr TzConverter kTzSpSat{ .key = "saturation", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_sp107e_color, .user_config = &kSpColorMap };
constexpr TzConverter kTzSpHs{ .key = "color_hs", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00, .fn = &tz_sp107e_color, .user_config = &kSpColorMap };

struct cfg_sp107e {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::binary(1, "state"),
        { 5, nullptr, ::zhc::TuyaDpType::String, 1, nullptr, 0, 0, 0.0f, &expand_sp107e_color, nullptr },
        ::zhc::tuya::dp::numeric(101, "segment_count", 1),
        ::zhc::tuya::dp::numeric(102, "segment_pixels", 1),
        ::zhc::tuya::dp::enum_lookup(103, "rgb_order", kSp107eRgbOrder, 6),
        ::zhc::tuya::dp::enum_lookup(104, "mode", kSp107eMode, 4),
        ::zhc::tuya::dp::numeric(106, "brightness_percent", 1),
        ::zhc::tuya::dp::numeric(107, "speed", 1),
        ::zhc::tuya::dp::numeric(108, "effect", 1),
        ::zhc::tuya::dp::numeric(109, "music_strip_pattern", 1),
        ::zhc::tuya::dp::numeric(110, "sensitivity", 1),
        ::zhc::tuya::dp::enum_lookup(112, "led_chip", kSp107eLedChip, 10),
        ::zhc::tuya::dp::numeric(114, "music_screen_pattern", 1),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FXSp107e = ::zhc::tuya::factory::TuyaRw<cfg_sp107e>;
const TzConverter* const kTzSp107e[] = { &kTzSpHue, &kTzSpSat, &kTzSpHs, &::zhc::tuya::factory::detail::BoundTz<cfg_sp107e>::converter };

constexpr const char* kSp107eModeOpts[]     = { "solid", "effects", "music_strip", "music_screen" };
constexpr const char* kSp107eRgbOrderOpts[] = { "RGB", "RBG", "GRB", "GBR", "BRG", "BGR" };
constexpr const char* kSp107eLedChipOpts[]  = {
    "WS2811", "DMX512", "FW1935", "APA102", "SC6803", "WS2801", "UCS1903", "TM1812", "TM1814", "SK6812",
};

constexpr Expose kExposes_Sp107e[] = {
    { "state", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "On/off state of this light", nullptr, 0 },
    { "hue", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 360, 1 },
    { "saturation", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1 },
    { "brightness_percent", ExposeType::Numeric, ::zhc::Access::StateSet, "%", "Brightness",
      nullptr, 0, ExposeCategory::State, 0, 100, 1 },
    { "mode", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "Mode", kSp107eModeOpts, 4 },
    { "speed", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Effect speed (1 = fastest)",
      nullptr, 0, ExposeCategory::State, 1, 100, 1 },
    { "effect", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Effect (0 = auto cycle)",
      nullptr, 0, ExposeCategory::State, 0, 180, 1 },
    { "music_strip_pattern", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr,
      "Music strip pattern (0 = auto cycle)", nullptr, 0, ExposeCategory::State, 0, 22, 1 },
    { "music_screen_pattern", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr,
      "Music screen pattern (0 = auto cycle)", nullptr, 0, ExposeCategory::State, 0, 30, 1 },
    { "sensitivity", ExposeType::Numeric, ::zhc::Access::StateSet, "%", "Microphone sensitivity",
      nullptr, 0, ExposeCategory::State, 1, 100, 1 },
    { "segment_count", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Number of segments",
      nullptr, 0, ExposeCategory::Config, 1, 100, 1 },
    { "segment_pixels", ExposeType::Numeric, ::zhc::Access::StateSet, nullptr, "Pixels per segment",
      nullptr, 0, ExposeCategory::Config, 1, 300, 1 },
    { "rgb_order", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "Colour channel order of the strip",
      kSp107eRgbOrderOpts, 6, ExposeCategory::Config },
    { "led_chip", ExposeType::Enum, ::zhc::Access::StateSet, nullptr, "LED driver chip used by the strip",
      kSp107eLedChipOpts, 10, ExposeCategory::Config },
};

constexpr const char* kM_Sp107e[] = { "TS0601" };
constexpr const char* kN_Sp107e[] = { "_TZE204_zajeikkt" };

}  // namespace

extern const PreparedDefinition kDef_SP107E_Zigbee{
    .zigbee_models=kM_Sp107e, .zigbee_models_count=sizeof(kM_Sp107e)/sizeof(kM_Sp107e[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN_Sp107e, .manufacturer_names_count=sizeof(kN_Sp107e)/sizeof(kN_Sp107e[0]),
    .model="SP107E-Zigbee", .vendor="Tuya",
    .meta=nullptr,
    .exposes=kExposes_Sp107e, .exposes_count=sizeof(kExposes_Sp107e)/sizeof(kExposes_Sp107e[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FXSp107e::fz_list, .from_zigbee_count=FXSp107e::fz_count,
    .to_zigbee=kTzSp107e, .to_zigbee_count=sizeof(kTzSp107e)/sizeof(kTzSp107e[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .tuya_query_on_configure=true,   // z2m tuyaBase({queryOnConfigure: true})
};

}  // namespace zhc::devices::tuya
