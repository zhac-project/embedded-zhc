// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: MultIR MIR-SR100 siren.
// z2m: m.onOff({powerOnBehavior: false}) (state; bind + onOff {0, MAX, 1} on every endpoint with genOnOff),
//   m.iasZoneAlarm({zoneType: "alarm", zoneAttributes: ["alarm_1", "tamper"]}) -> alarm, tamper,
//   tzsr100Local.MIRSR100: `warning` -> ssIasWd startWarning, info = mode << 4 | strobe << 2 | level, duration
//   u16, strobe duty cycle (strobe_duty_cycle × 10), strobe level (high 2 unless given); defaults mode
//   emergency, level medium, strobe off, 10 s, duty cycle 0; meta disableDefaultResponse.
//   `warning` is the library's settable binary (no composite exposes): true = the default warning, a number =
//   that many seconds, false = stop (mode stop, 0 s), text = "mode[,level[,strobe[,duration[,strobe_duty_cycle]]]]".
// Deferred: forceDeviceType EndDevice (the hub takes the node type from the interview).
// z2m-source: multir.ts #MIR-SR100
#include <charconv>
#include <cstring>
#include <string_view>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::multir {
namespace {

bool parse_warning(std::string_view s, unsigned& mode, unsigned& level, unsigned& strobe, unsigned& dur,
                   unsigned& duty) {
    static constexpr std::string_view kModes[] = {
        "stop", "burglar", "fire", "emergency", "police_panic", "fire_panic", "emergency_panic" };
    static constexpr std::string_view kLevels[] = { "low", "medium", "high", "very_high" };
    for (unsigned field = 0;; ++field) {
        const std::size_t comma = s.find(',');
        const std::string_view w = s.substr(0, comma);
        bool ok = false;
        if (field == 0) {
            for (unsigned i = 0; i < 7; ++i) if (w == kModes[i]) { mode = i; ok = true; }
        } else if (field == 1) {
            for (unsigned i = 0; i < 4; ++i) if (w == kLevels[i]) { level = i; ok = true; }
        } else if (field == 2) {
            ok = w == "ON" || w == "true" || w == "1" || w == "OFF" || w == "false" || w == "0";
            strobe = (w == "ON" || w == "true" || w == "1") ? 1 : 0;
        } else if (field == 3 || field == 4) {
            unsigned n = 0;
            const auto r = std::from_chars(w.data(), w.data() + w.size(), n);
            ok = !w.empty() && r.ec == std::errc() && r.ptr == w.data() + w.size() &&
                 (field == 3 ? n <= 0xFFFF : n <= 10);
            (field == 3 ? dur : duty) = n;
        }
        if (!ok || field > 4) return false;
        if (comma == std::string_view::npos) return true;
        s.remove_prefix(comma + 1);
    }
}

bool tz_mirsr100_warning(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                         RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "warning" || out.size() < 8) return false;
    unsigned mode = 3, level = 1, strobe = 0, dur = 10, duty = 0;   // emergency, medium, strobe off, 10 s
    if (input.type == ValueType::Bool) {
        if (!input.b) { mode = 0; dur = 0; }
    } else if (input.type == ValueType::Uint) {
        if (input.u > 0xFFFF) return false;
        dur = static_cast<unsigned>(input.u);
    } else if (input.type != ValueType::StringRef || !input.str ||
               !parse_warning(input.str, mode, level, strobe, dur, duty)) {
        return false;
    }
    out[0] = 0x11;   // cluster-specific, client to server, disable default response (meta)
    out[1] = 0x00;   // tsn — the platform numbers it
    out[2] = 0x00;   // startWarning
    out[3] = static_cast<std::uint8_t>((mode << 4) | (strobe << 2) | level);
    out[4] = static_cast<std::uint8_t>(dur & 0xFF);
    out[5] = static_cast<std::uint8_t>(dur >> 8);
    out[6] = static_cast<std::uint8_t>(duty * 10);
    out[7] = 2;      // strobe level high
    out_size = 8;
    return true;
}
constexpr TzConverter kTzWarning{
    .key = "warning", .cluster = "ssIasWd", .cluster_id = 0x0502, .command_id = 0x00,
    .fn = tz_mirsr100_warning, .user_config = nullptr };

constexpr ::zhc::generic::IasZoneAlarmCfg kAlarm{
    "alarm", nullptr, ::zhc::generic::kIasAlarm1 | ::zhc::generic::kIasTamper, false };
constexpr FzConverter kFzAlarm = ::zhc::generic::ias_zone_alarm_fz(&kAlarm);

const FzConverter* const kFz[] = { &::zhc::generic::kFzOnOff, &kFzAlarm };
const TzConverter* const kTz[] = { &kTzWarning, &::zhc::generic::kTzOnOff };
constexpr Expose kExp[] = {
    {"warning", ExposeType::Binary, Access::Set, nullptr, "Start (true, seconds, or mode,level,strobe,duration,"
     "strobe_duty_cycle) or stop (false) a warning", nullptr, 0},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"alarm", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected an alarm", nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device is tampered", nullptr, 0},
};
constexpr const char* kModels[] = { "MIR-SR100" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_5f2ed21337ae;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_82a67028f1c3;
}  // namespace

extern const PreparedDefinition kDef_MIR_SR100{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MIR-SR100", .vendor="MultIR",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::multir
