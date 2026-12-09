// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Aqara ZNCJMB14LM — Smart touch panel S1.
// z2m-source: lumi.ts #ZNCJMB14LM (lumi.switch.n4acn4)
//
// z2m: fz / tz.on_off on {left 1, center 2, right 3} (no lumi_basic) and
// lumi_smart_panel_ZNCJMB14LM on manuSpecificLumi: language 0x0210, lcd_brightness
// 0x0211, beep_volume 0x0212, standby_enabled 0x0213, screen_saver_style 0x0214, theme
// 0x0215, standby_time 0x0216 (u32 s), font_size 0x0217, lcd_auto_brightness_enabled
// 0x0218, homepage 0x0219, screen_saver_enabled 0x0221, standby_lcd_brightness 0x0222,
// available_switches 0x022B; switch_N_icon / switch_N_text from 0x0223-0x0225 (octet
// string: icon, then the text). configure: bind genOnOff on 1-3, reporting.onOff on 1.
// switch_N_text_icon (z2m's composite) is written as its flat features: each write is
// one 0x0223+N-1 octet string [icon, text…], the other half from the hub's kept state.
// A text write without a known icon uses z2m's icon 1; an icon write without a known
// text is refused (z2m throws on the missing text). Text: ASCII only (z2m sends each
// character's code unit truncated to a byte, so anything else arrives garbled).
#include <cstdio>
#include <cstring>
#include <iterator>

#include "definitions/lumi/_shared.hpp"
#include "definitions/lumi/factories.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lumi {
namespace {

using ::zhc::lumi::LumiSetting;
using ::zhc::lumi::LumiSettingKind;
using ::zhc::lumi::lumi_setting_tz;
using ::zhc::generic::ZclWriteLookup;

constexpr ZclWriteLookup kThemeLut[] = {{"classic", 0}, {"concise", 1}};
constexpr ZclWriteLookup kBeepLut[] = {{"mute", 0}, {"low", 1}, {"medium", 2}, {"high", 3}};
constexpr ZclWriteLookup kLanguageLut[] = {{"chinese", 0}, {"english", 1}};
constexpr ZclWriteLookup kSaverLut[] = {{"classic", 1}, {"analog clock", 2}};
constexpr ZclWriteLookup kFontLut[] = {{"small", 3}, {"medium", 4}, {"large", 5}};
constexpr ZclWriteLookup kHomepageLut[] = {{"scene", 0}, {"feel", 1}, {"thermostat", 2}, {"switch", 3}};
constexpr ZclWriteLookup kSwitchesLut[] = {
    {"none", 0}, {"1", 1}, {"2", 2}, {"1 and 2", 3}, {"3", 4}, {"1 and 3", 5}, {"2 and 3", 6}, {"all", 7}};

constexpr LumiSetting kLanguage{0x0210, 0x20, LumiSettingKind::Enum, 1, 0, kLanguageLut, std::size(kLanguageLut)};
constexpr LumiSetting kLcdBrightness{0x0211, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kBeep{0x0212, 0x20, LumiSettingKind::Enum, 1, 0, kBeepLut, std::size(kBeepLut)};
constexpr LumiSetting kStandbyEnabled{0x0213, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kSaverStyle{0x0214, 0x20, LumiSettingKind::Enum, 1, 0, kSaverLut, std::size(kSaverLut)};
constexpr LumiSetting kTheme{0x0215, 0x20, LumiSettingKind::Enum, 1, 0, kThemeLut, std::size(kThemeLut)};
constexpr LumiSetting kStandbyTime{0x0216, 0x23, LumiSettingKind::Numeric};
constexpr LumiSetting kFontSize{0x0217, 0x20, LumiSettingKind::Enum, 1, 0, kFontLut, std::size(kFontLut)};
constexpr LumiSetting kAutoBrightness{0x0218, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kHomepage{0x0219, 0x20, LumiSettingKind::Enum, 1, 0, kHomepageLut, std::size(kHomepageLut)};
constexpr LumiSetting kSaverEnabled{0x0221, 0x10, LumiSettingKind::Binary};
constexpr LumiSetting kStandbyBrightness{0x0222, 0x20, LumiSettingKind::Numeric};
constexpr LumiSetting kSwitches{0x022B, 0x20, LumiSettingKind::Enum, 1, 0, kSwitchesLut, std::size(kSwitchesLut)};

constexpr TzConverter kTzLanguage = lumi_setting_tz("language", &kLanguage);
constexpr TzConverter kTzLcdBrightness = lumi_setting_tz("lcd_brightness", &kLcdBrightness);
constexpr TzConverter kTzBeep = lumi_setting_tz("beep_volume", &kBeep);
constexpr TzConverter kTzStandbyEnabled = lumi_setting_tz("standby_enabled", &kStandbyEnabled);
constexpr TzConverter kTzSaverStyle = lumi_setting_tz("screen_saver_style", &kSaverStyle);
constexpr TzConverter kTzTheme = lumi_setting_tz("theme", &kTheme);
constexpr TzConverter kTzStandbyTime = lumi_setting_tz("standby_time", &kStandbyTime);
constexpr TzConverter kTzFontSize = lumi_setting_tz("font_size", &kFontSize);
constexpr TzConverter kTzAutoBrightness = lumi_setting_tz("lcd_auto_brightness_enabled", &kAutoBrightness);
constexpr TzConverter kTzHomepage = lumi_setting_tz("homepage", &kHomepage);
constexpr TzConverter kTzSaverEnabled = lumi_setting_tz("screen_saver_enabled", &kSaverEnabled);
constexpr TzConverter kTzStandbyBrightness = lumi_setting_tz("standby_lcd_brightness", &kStandbyBrightness);
constexpr TzConverter kTzSwitches = lumi_setting_tz("available_switches", &kSwitches);

// switch_N_icon / switch_N_text: 0x0223 + N - 1, [icon, text…].
constexpr const char* kIcons[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11"};
bool fz_switch_text(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kAttr[] = {"547", "548", "549"};
    static constexpr const char* kIconKey[] = {"switch_1_icon", "switch_2_icon", "switch_3_icon"};
    static constexpr const char* kTextKey[] = {"switch_1_text", "switch_2_text", "switch_3_text"};
    bool any = false;
    for (std::size_t i = 0; i < std::size(kAttr); ++i) {
        const Value* v = msg.payload.find(kAttr[i]);
        if (!v || v->type != ValueType::BytesRef || v->bytes.empty()) continue;
        const std::uint8_t icon = v->bytes[0];
        if (icon >= 1 && icon <= std::size(kIcons)) {
            Value o{}; o.type = ValueType::StringRef; o.str = kIcons[icon - 1];
            any |= out.put(kIconKey[i], o);
        }
        const char* text = ctx.alloc_str(reinterpret_cast<const char*>(v->bytes.data() + 1), v->bytes.size() - 1);
        if (text) {
            Value o{}; o.type = ValueType::StringRef; o.str = text;
            any |= out.put(kTextKey[i], o);
        }
    }
    return any;
}
// The switch_N_text_icon write, one flat key: N from the key, the other feature kept.
bool tz_switch_text(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key.size() < 13 || key.substr(0, 7) != "switch_" || key[7] < '1' || key[7] > '3') return false;
    const int n = key[7] - '0';
    const bool icon_key = key.substr(8) == "_icon";
    char other_key[24];
    std::snprintf(other_key, sizeof(other_key), "switch_%d_%s", n, icon_key ? "text" : "icon");
    char kept[64] = "";
    const bool known = ctx.state_text && ctx.state_text(ctx.device_index, other_key, kept, sizeof(kept));
    // An icon without a known text is refused: z2m throws there ("".text), and an empty
    // text would blank the label. A text without a known icon takes z2m's icon 1.
    if (icon_key && !known) return false;
    const char* icon_s = icon_key ? (in.type == ValueType::StringRef ? in.str : nullptr) : (known ? kept : "1");
    const char* text = icon_key ? kept : (in.type == ValueType::StringRef ? in.str : nullptr);
    std::uint8_t icon = 0;
    for (std::size_t i = 0; icon_s && i < std::size(kIcons); ++i)
        if (std::strcmp(icon_s, kIcons[i]) == 0) icon = static_cast<std::uint8_t>(i + 1);
    if (!icon || !text) return false;
    const std::size_t len = std::strlen(text);
    for (std::size_t i = 0; i < len; ++i)
        if (static_cast<unsigned char>(text[i]) >= 0x80) return false;
    const std::uint16_t attr = static_cast<std::uint16_t>(0x0223 + n - 1);
    if (len > 200 || out.size() < 10 + len) return false;
    const std::uint8_t h[] = {0x14, 0x5F, 0x11, 0x00, 0x02, std::uint8_t(attr), std::uint8_t(attr >> 8), 0x41,
                              std::uint8_t(len + 1), icon};
    std::memcpy(out.data(), h, sizeof(h));
    std::memcpy(out.data() + sizeof(h), text, len);
    out_size = sizeof(h) + len;
    return true;
}
constexpr TzConverter switch_text_tz(const char* key) {
    return TzConverter{ .key = key, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02,
                        .fn = tz_switch_text, .user_config = nullptr };
}
constexpr TzConverter kTzSwitchTexts[] = {
    switch_text_tz("switch_1_icon"), switch_text_tz("switch_1_text"), switch_text_tz("switch_2_icon"),
    switch_text_tz("switch_2_text"), switch_text_tz("switch_3_icon"), switch_text_tz("switch_3_text"),
};

constexpr FzConverter kFzSwitchText{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_switch_text },
    .user_config       = nullptr,
};

struct E { static constexpr ::zhc::lumi::DeviceEndpointLabel e[]={{1,"state_left"}, {2,"state_center"}, {3,"state_right"}};
          static constexpr ::zhc::lumi::DeviceEndpointLabels map{e,sizeof(e)/sizeof(e[0])}; };
struct X : ::zhc::lumi::factory::NoExtras {
    static constexpr bool basic = false;   // z2m: fz.on_off + the panel converter only
    static constexpr std::array<const FzConverter*, 2> fz{{
        &::zhc::lumi::kFzLumiSettingRead,
        &kFzSwitchText,
    }};
    static constexpr std::array<const TzConverter*, 22> tz{{
        &::zhc::lumi::kTzLumiStateLeft, &::zhc::lumi::kTzLumiStateCenter, &::zhc::lumi::kTzLumiStateRight3,
        &kTzLanguage, &kTzLcdBrightness, &kTzBeep, &kTzStandbyEnabled, &kTzSaverStyle, &kTzTheme, &kTzStandbyTime,
        &kTzFontSize, &kTzAutoBrightness, &kTzHomepage, &kTzSaverEnabled, &kTzStandbyBrightness, &kTzSwitches,
        &kTzSwitchTexts[0], &kTzSwitchTexts[1], &kTzSwitchTexts[2], &kTzSwitchTexts[3], &kTzSwitchTexts[4],
        &kTzSwitchTexts[5],
    }};
};
using FX = ::zhc::lumi::factory::LumiOnOff<E, X>;
constexpr const char* kModels[] = { "lumi.switch.n4acn4" };

constexpr const char* kThemes[] = {"classic", "concise"};
constexpr const char* kBeeps[] = {"mute", "low", "medium", "high"};
constexpr const char* kLanguages[] = {"chinese", "english"};
constexpr const char* kSavers[] = {"classic", "analog clock"};
constexpr const char* kFonts[] = {"small", "medium", "large"};
constexpr const char* kHomepages[] = {"scene", "feel", "thermostat", "switch"};
constexpr const char* kSwitchSets[] = {"none", "1", "2", "3", "1 and 2", "1 and 3", "2 and 3", "all"};

constexpr Expose kExposes[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"standby_enabled", ExposeType::Binary, Access::StateSet, nullptr, "Enable standby", nullptr, 0},
    {"theme", ExposeType::Enum, Access::StateSet, nullptr, "Display theme", kThemes, std::size(kThemes)},
    {"beep_volume", ExposeType::Enum, Access::StateSet, nullptr, "Beep volume", kBeeps, std::size(kBeeps)},
    {"lcd_brightness", ExposeType::Numeric, Access::StateSet, "%",
     "LCD brightness (will not persist if auto-brightness is enabled)", nullptr, 0, ExposeCategory::State, 1, 100},
    {"language", ExposeType::Enum, Access::StateSet, nullptr, "Interface language", kLanguages, std::size(kLanguages)},
    {"screen_saver_style", ExposeType::Enum, Access::StateSet, nullptr, "Screen saver style", kSavers, std::size(kSavers)},
    {"standby_time", ExposeType::Numeric, Access::StateSet, "s", "Display standby time", nullptr, 0,
     ExposeCategory::State, 0, 65534},
    {"font_size", ExposeType::Enum, Access::StateSet, nullptr, "Display font size", kFonts, std::size(kFonts)},
    {"lcd_auto_brightness_enabled", ExposeType::Binary, Access::StateSet, nullptr, "Enable LCD auto brightness", nullptr, 0},
    {"homepage", ExposeType::Enum, Access::StateSet, nullptr, "Default display homepage", kHomepages, std::size(kHomepages)},
    {"screen_saver_enabled", ExposeType::Binary, Access::StateSet, nullptr, "Enable screen saver", nullptr, 0},
    {"standby_lcd_brightness", ExposeType::Numeric, Access::StateSet, "%", "Standby LCD brightness", nullptr, 0,
     ExposeCategory::State, 1, 100},
    {"available_switches", ExposeType::Enum, Access::StateSet, nullptr,
     "Control which switches are available in the switches screen (none disables switches screen)", kSwitchSets,
     std::size(kSwitchSets)},
    {"switch_1_icon", ExposeType::Enum, Access::StateSet, nullptr, "Switch 1 icon", kIcons, std::size(kIcons)},
    {"switch_1_text", ExposeType::String, Access::StateSet, nullptr, "Switch 1 text", nullptr, 0},
    {"switch_2_icon", ExposeType::Enum, Access::StateSet, nullptr, "Switch 2 icon", kIcons, std::size(kIcons)},
    {"switch_2_text", ExposeType::String, Access::StateSet, nullptr, "Switch 2 text", nullptr, 0},
    {"switch_3_icon", ExposeType::Enum, Access::StateSet, nullptr, "Switch 3 icon", kIcons, std::size(kIcons)},
    {"switch_3_text", ExposeType::String, Access::StateSet, nullptr, "Switch 3 text", nullptr, 0},
};

// z2m configure: bind genOnOff on every rocker, reporting.onOff on the left one only
// ({0, 1 h, 0}; z2m notes the others fail).
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;

}  // namespace

extern const PreparedDefinition kDefZNCJMB14LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="ZNCJMB14LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=::zhc::lumi::kReportsLumiOnOff,.reports_count=::zhc::lumi::kReportsLumiOnOffCount,
};

}  // namespace zhc::devices::lumi
