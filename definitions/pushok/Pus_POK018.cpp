// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: PushOk Hardware POK018 MP3 player.
// z2m: status = genMultistateInput presentValue (unknown 0 / idle 1 / playing 2 / no_tracks 3 / no_sd_card 4 /
//   no_module 5), num_tracks = genMultistateValue presentValue (both STATE_GET, no reporting: read at
//   configure); pushokExtend.mp3Play: a `track` write (1..255, rounded and clamped) sends genOnOff
//   onWithTimedOff {ctrlbits 0, ontime track, offwaittime volume index} without a default response;
//   m.battery({percentage, voltage, lowStatus: false, percentageReporting: false}): battery + voltage, no
//   reporting.
//   `volume` (one of z2m's ten levels) z2m keeps in its state only, for the next track write: a state-only write
//   (C10 phase B); the track write takes the kept level, z2m's default "24" (index 7) when none.
// Deferred: OTA.
// z2m-source: pushok.ts #POK018
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/state_only.hpp"
#include "zhc/runtime/attr_store.hpp"   // kStepFlagEveryEndpoint

namespace zhc::devices::pushok {
namespace {
namespace g = ::zhc::generic;

constexpr g::ZclWriteLookup kStatus[] = {
    {"unknown", 0}, {"idle", 1}, {"playing", 2}, {"no_tracks", 3}, {"no_sd_card", 4}, {"no_module", 5} };
constexpr g::ZclAttrRow kStatusRows[] = { {0x0055, "status", 1, kStatus, sizeof(kStatus) / sizeof(kStatus[0])} };
constexpr g::ZclAttrMap kStatusMap{ kStatusRows, sizeof(kStatusRows) / sizeof(kStatusRows[0]) };
constexpr FzConverter kFzStatus = g::zcl_attr_fz("genMultistateInput", &kStatusMap);
constexpr g::ZclAttrRow kTracksRows[] = { {0x0055, "num_tracks"} };
constexpr g::ZclAttrMap kTracksMap{ kTracksRows, sizeof(kTracksRows) / sizeof(kTracksRows[0]) };
constexpr FzConverter kFzTracks = g::zcl_attr_fz("genMultistateValue", &kTracksMap);

constexpr std::uint8_t kDefaultVolumeIndex = 7;   // "24"
constexpr const char* kVolumes[] = { "3", "6", "9", "12", "15", "18", "21", "24", "27", "30" };
constexpr std::size_t kVolumeCount = sizeof(kVolumes) / sizeof(kVolumes[0]);
bool tz_volume(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
               std::span<std::uint8_t>, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str) return false;
    for (const char* v : kVolumes) if (std::strcmp(v, input.str) == 0) return state_only(out_size);
    return false;
}
bool tz_track(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
              std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    if (input.type == ValueType::Uint) v = static_cast<double>(input.u);
    else if (input.type == ValueType::Int) v = static_cast<double>(input.i);
    else if (input.type == ValueType::Float && std::isfinite(input.f)) v = input.f;
    else return false;
    long track = std::lround(v);
    if (track < 1) track = 1;
    if (track > 255) track = 255;
    if (out.size() < 8) return false;
    out[0] = 0x11;   // cluster-specific, disable default response
    out[1] = 0x00;   // tsn
    out[2] = 0x42;   // onWithTimedOff
    out[3] = 0x00;   // ctrlbits
    out[4] = static_cast<std::uint8_t>(track);
    out[5] = 0x00;
    const int kept = ctx.state_index("volume", kVolumes, kVolumeCount);
    out[6] = kept >= 0 ? static_cast<std::uint8_t>(kept) : kDefaultVolumeIndex;
    out[7] = 0x00;
    out_size = 8;
    return true;
}
constexpr TzConverter kTzTrack{
    .key = "track", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x42, .fn = tz_track,
    .user_config = nullptr };

const FzConverter* const kFz[] = { &kFzStatus, &kFzTracks, &g::kFzBattery };
constexpr TzConverter kTzVolume{
    .key = "volume", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x42, .fn = tz_volume,
    .user_config = nullptr };
const TzConverter* const kTz[] = { &kTzTrack, &kTzVolume };
constexpr const char* kStatusValues[] = { "unknown", "idle", "playing", "no_tracks", "no_sd_card", "no_module" };
constexpr Expose kExp[] = {
    {"status", ExposeType::Enum, Access::State, nullptr, nullptr, kStatusValues,
     sizeof(kStatusValues) / sizeof(kStatusValues[0])},
    {"num_tracks", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 255, 1},
    {"track", ExposeType::Numeric, Access::Set, nullptr,
     "Track number to play; writing it starts playback at the current volume", nullptr, 0, ExposeCategory::State, 1,
     255, 1},
    {"volume", ExposeType::Enum, Access::Set, nullptr, "Playback volume", kVolumes, kVolumeCount},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
};
constexpr std::uint8_t kReadPresentValue[] = { 0x55, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 0, 0x0012, 0, kStepFlagEveryEndpoint, kReadPresentValue, sizeof(kReadPresentValue), 0, 0},
    {ConfigStepOp::Read, 0, 0x0014, 0, kStepFlagEveryEndpoint, kReadPresentValue, sizeof(kReadPresentValue), 0, 0},
};
constexpr const char* kModels[] = { "POK018" };
}  // namespace

extern const PreparedDefinition kDef_POK018{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="POK018", .vendor="PushOk Hardware",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::pushok
