// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0224 sound + flash siren (z2m v26.139.0 tuya.ts:18517-18532, tz tzLocal.TS0224 :1283-1299).
//
// z2m: extend [m.iasWarning({maxDuration: true}), exposes light + volume with tzLocal.TS0224]. No fromZigbee beyond
// max_duration, no tuyaBase, no configure.
//   - `warning` / `max_duration`: m.iasWarning (ssIasWd 0x0502, maxDuration attr 0x0000, 0..65534 s).
//   - `light` (binary "ON" / "OFF", STATE_SET): genOnOff command on / off, empty payload; any word but "on" (case
//     folded) is off. The hub's web UI sends a Bool; it is taken as ON / OFF.
//   - `volume` (enum mute / low / medium / high, STATE_SET): ssIasWd attribute 0x0002, data type 0x0a (data24), values
//     {mute 0, low 10, medium 30, high 50}; only these words (the converter validates them).
// `action` is gone: this is not a remote, z2m has no such key (an earlier generated stub exposed a made-up `action` and
// bound 0xEF00 / genOnOff). The hub supplement still binds genPowerCfg for the battery.
// Deferred (hub cannot): the GET access bit on max_duration.
//
// z2m-source: tuya.ts #TS0224.
#include <cctype>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_wd.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
namespace g = ::zhc::generic;

// tzLocal.TS0224 `light`: genOnOff on / off, no payload (frame control 0x01 = cluster-specific, default response on,
// as z2m's entity.command without options). A string is on only when it is "on" in any case, as z2m.
bool is_on_word(const char* s) {
    return std::tolower(static_cast<unsigned char>(s[0])) == 'o' && std::tolower(static_cast<unsigned char>(s[1])) == 'n' && !s[2];
}
bool tz_ts0224_light(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                     std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (key != "light" || out.size() < 3) return false;
    bool on = false;
    if (input.type == ValueType::StringRef && input.str) on = is_on_word(input.str);
    else if (!::zhc::tuya::value_as_bool(input, on)) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = on ? 0x01 : 0x00;
    n = 3;
    return true;
}
constexpr TzConverter kTzTs0224Light{ .key = "light", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x01,
                                      .fn = tz_ts0224_light, .user_config = nullptr };

// tzLocal.TS0224 `volume`: write ssIasWd attribute 2, type 0x0a (data24, 3 bytes LE), lookup {mute 0, low 10, medium 30, high 50}.
constexpr g::ZclWriteLookup kVolumeLut[] = { {"mute", 0}, {"low", 10}, {"medium", 30}, {"high", 50} };
constexpr g::ZclWriteSpec kVolumeSpec{"volume", 0x0002, 0x0a, 0, kVolumeLut, sizeof(kVolumeLut) / sizeof(kVolumeLut[0]), g::kZclWriteExact};
constexpr TzConverter kTzTs0224Volume = g::zcl_write_tz("ssIasWd", 0x0502, &kVolumeSpec);

const FzConverter* const kFzGen_TS0224[] = {
    &::zhc::generic::kFzIasWdMaxDuration,
};
const TzConverter* const kTzGen_TS0224[] = {
    &::zhc::generic::kTzIasWdMaxDuration,
    &::zhc::generic::kTzIasWarning,
    &kTzTs0224Light,
    &kTzTs0224Volume,
};
constexpr const char* kModelsGen_TS0224[] = { "TS0224" };
constexpr const char* kVolumeOpts[] = { "mute", "low", "medium", "high" };
}

constexpr Expose kAutoExposes[] = {
    ::zhc::generic::kExposeWarning,
    {"max_duration", ExposeType::Numeric, Access::StateSet, "s",
     "Max duration in seconds of the alarm", nullptr, 0,
     ExposeCategory::Config, 0, 65534, 1},
    {"light", ExposeType::Binary, Access::StateSet, nullptr, "Turn the light of the alarm ON/OFF", nullptr, 0},
    {"volume", ExposeType::Enum, Access::StateSet, nullptr, "Volume of the alarm", kVolumeOpts,
     sizeof(kVolumeOpts) / sizeof(kVolumeOpts[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0502},   // ssIasWd — carries maxDuration
};

extern const PreparedDefinition kDefGen_TS0224{
    .zigbee_models=kModelsGen_TS0224,.zigbee_models_count=sizeof(kModelsGen_TS0224)/sizeof(kModelsGen_TS0224[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,
    .manufacturer_names_count=0,
    .model="TS0224",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFzGen_TS0224,.from_zigbee_count=sizeof(kFzGen_TS0224)/sizeof(kFzGen_TS0224[0]),
    .to_zigbee=kTzGen_TS0224,.to_zigbee_count=sizeof(kTzGen_TS0224)/sizeof(kTzGen_TS0224[0]),
    .configure=nullptr,.on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}
