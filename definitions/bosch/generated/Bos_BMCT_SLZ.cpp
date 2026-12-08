// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Bosch BMCT-SLZ — auto-generated.
// Light/shutter control unit II
// z2m-source: bosch.ts #BMCT-SLZ (+ lib/bosch.ts boschBmctExtend.slzExtends).
//
// z2m switches its exposes by device mode: shutter = the cover on endpoint 1
// (`state` OPEN / CLOSE / STOP + `position`), light = two relays on endpoints
// 2 / 3 (`state_left` / `state_right`). ZHAC has no mode-dependent exposes, so
// it lists both. `state` is routed by endpoint as slzExtends does: on endpoint
// 1 tz.cover_state, elsewhere tz.on_off (C3 fix round 1). Configure binds as
// z2m: genOnOff (+ onOff reporting) on 2 / 3, windowCovering (+ lift reporting)
// on 1.
#include <cctype>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::bosch {
namespace {

bool is_word(const char* s, const char* w) {
    for (; *s && *w; ++s, ++w)
        if (std::toupper(static_cast<unsigned char>(*s)) != *w) return false;
    return !*s && !*w;
}

// `state`: the shutter's on endpoint 1 (tz.cover_state, which also takes ON / OFF as open / close), a relay's
// elsewhere (tz.on_off). Endpoint not known (0): by value — OPEN / CLOSE / STOP the shutter, the rest the relay.
bool tz_bmct_state(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition& def,
                   RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const TzConverter& cover = ::zhc::generic::kTzCoverState;
    const TzConverter& relay = ::zhc::generic::kTzOnOff;
    const bool text = in.type == ValueType::StringRef && in.str;
    bool to_cover = ctx.tz_endpoint == 1;
    if (!ctx.tz_endpoint)
        to_cover = text && (is_word(in.str, "OPEN") || is_word(in.str, "CLOSE") || is_word(in.str, "STOP"));
    Value v = in;
    if (to_cover && text && is_word(in.str, "ON"))  v.str = "OPEN";
    if (to_cover && text && is_word(in.str, "OFF")) v.str = "CLOSE";
    const TzConverter& c = to_cover ? cover : relay;
    if (!c.fn(key, v, c, def, ctx, out, n)) return false;
    ctx.tz_cluster_override = c.cluster_id;
    return true;
}

const FzConverter* const kFz_BMCT_SLZ[] = {
    &::zhc::generic::kFzOnOff,                  // relays, endpoints 2 / 3 -> state_left / state_right
    &::zhc::generic::kFzCoverPositionTiltZ2m,   // shutter, endpoint 1 -> state / position
    &::zhc::generic::kFzElectricalMeasurement,   // m.electricityMeter cluster "both" (W6-T3b)
    &::zhc::generic::kFzMetering,
};
constexpr TzConverter kTzBmctState{
    .key         = "state",
    .cluster     = "closuresWindowCovering",   // or genOnOff: tz_bmct_state sets it per write
    .cluster_id  = 0x0102,
    .command_id  = 0x00,
    .fn          = tz_bmct_state,
    .user_config = nullptr,
};
const TzConverter* const kTz_BMCT_SLZ[] = {
    &kTzBmctState,
    &::zhc::generic::kTzCoverPositionZ2m,
};
constexpr const char* kModels_BMCT_SLZ[] = { "RBSH-MMS-ZB-EU" };

constexpr ::zhc::EndpointLabel kEndpoints_BMCT_SLZ[] = { {"left", 2}, {"right", 3} };

constexpr ConfigStep kMeterSteps_Def_BMCT_SLZ[] = {
    ZHC_METER_READ(0x0B04, ::zhc::generic::kReadAcPowerScale),
    ZHC_METER_READ(0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace


constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0102},
    {2, 0x0006},
    {3, 0x0006},
    ZHC_METER_BIND,
};
constexpr ReportingSpec kReports_BMCT_SLZ[] = {
    {1, 0x0102, 0x0008, 0x20, 1, 65000, 1, 0},   // reporting.currentPositionLiftPercentage
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},    // reporting.onOff
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0},
    ZHC_METER_REPORT(0x0B04, 0x050B, 0x29, 10, 65000, 1),
    ZHC_METER_REPORT(0x0702, 0x0000, 0x25, 10, 65000, 1),
};

extern const PreparedDefinition kDef_BMCT_SLZ{
    .zigbee_models=kModels_BMCT_SLZ, .zigbee_models_count=sizeof(kModels_BMCT_SLZ)/sizeof(kModels_BMCT_SLZ[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="BMCT-SLZ", .vendor="Bosch",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_BMCT_SLZ, .from_zigbee_count=sizeof(kFz_BMCT_SLZ)/sizeof(kFz_BMCT_SLZ[0]),
    .to_zigbee=kTz_BMCT_SLZ, .to_zigbee_count=sizeof(kTz_BMCT_SLZ)/sizeof(kTz_BMCT_SLZ[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
.bindings_optional_count=2,
    .reports=kReports_BMCT_SLZ, .reports_count=sizeof(kReports_BMCT_SLZ)/sizeof(kReports_BMCT_SLZ[0]),
    .config_steps=kMeterSteps_Def_BMCT_SLZ,
    .config_steps_count=sizeof(kMeterSteps_Def_BMCT_SLZ)/sizeof(kMeterSteps_Def_BMCT_SLZ[0]),
    .endpoint_map       = kEndpoints_BMCT_SLZ,
    .endpoint_map_count = sizeof(kEndpoints_BMCT_SLZ)/sizeof(kEndpoints_BMCT_SLZ[0]),
    .default_endpoint   = 1,
};

}  // namespace zhc::devices::bosch
