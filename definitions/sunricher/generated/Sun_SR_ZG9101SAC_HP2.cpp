// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Sunricher SR-ZG9101SAC-HP2 — per-channel hand port (z2m v26.139.0 parity).
// Zigbee 2 channel AC phase-cut dimmer
// z2m-source: sunricher.ts #SR-ZG9101SAC-HP2
//   m.deviceEndpoints({l1: 1, l2: 2}), m.light({endpointNames: ["l1", "l2"], configureReporting: true}),
//   sunricher.extend.minimumPWM() (genBasic 0x7809 uint8, manufacturer code 0x1224: percent = raw / 5.1,
//   written as percent × 5.1, both rounded)
//
// Per channel: state_lN, brightness_lN, effect_lN, power_on_behavior_lN; minimum_pwm (bare).
// Configure: genOnOff + genLevelCtrl bound, onOff {0, 65000, 1} and currentLevel {5 s, 65000, 1}
// reported on both channels. Not ported: the configure-time minimum PWM read.
#include <cmath>

#include "definitions/_generic/_shared.hpp"
#include "definitions/sunricher/_shared.hpp"

namespace zhc::devices::sunricher {
namespace {
namespace g = ::zhc::generic;

bool fz_minimum_pwm(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("30729");   // 0x7809
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = static_cast<std::uint64_t>(std::lround(static_cast<double>(v->u) / 5.1));
    return out.put("minimum_pwm", o);
}
constexpr FzConverter kFzMinimumPwm = [] {
    FzConverter c = g::zcl_attr_fz("genBasic", nullptr);
    c.fn.zcl_fn = fz_minimum_pwm;
    return c;
}();

constexpr g::ZclWriteSpec kMinimumPwmSpec{ "minimum_pwm", 0x7809, 0x20, ::zhc::sunricher::kManufacturerCode, nullptr, 0 };
bool tz_minimum_pwm(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    double pct = 0;
    if (in.type == ValueType::Uint) pct = static_cast<double>(in.u);
    else if (in.type == ValueType::Int) pct = static_cast<double>(in.i);
    else if (in.type == ValueType::Float) pct = static_cast<double>(in.f);
    else return false;
    if (!(pct >= 0 && pct <= 50)) return false;   // expose range 0-50 %
    Value raw{}; raw.type = ValueType::Uint; raw.u = static_cast<std::uint64_t>(std::lround(pct * 5.1));
    return g::tz_zcl_write_attr(key, raw, self, def, ctx, out, n);
}
constexpr TzConverter kTzMinimumPwm{
    .key = "minimum_pwm", .cluster = "genBasic", .cluster_id = 0x0000, .command_id = 0x02,
    .fn = tz_minimum_pwm, .user_config = &kMinimumPwmSpec,
};

const FzConverter* const kFz_SR_ZG9101SAC_HP2[] = {
    &g::kFzOnOff,
    &g::kFzBrightness,
    &g::kFzPowerOnBehavior1,
    &kFzMinimumPwm,
};
const TzConverter* const kTz_SR_ZG9101SAC_HP2[] = {
    &g::kTzOnOff,
    &g::kTzBrightness,
    &g::kTzEffect,
    &g::kTzPowerOnBehavior1,
    &kTzMinimumPwm,
};

constexpr ::zhc::EndpointLabel kEndpoints_SR_ZG9101SAC_HP2[] = { {"l1", 1}, {"l2", 2} };
constexpr const char* kSkip_SR_ZG9101SAC_HP2[] = { "minimum_pwm" };
constexpr auto& kPob = g::kPowerOnBehaviorValues;   // off / on / toggle / previous
constexpr auto& kEffects = g::kIdentifyEffectValues;
#define CHANNEL(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"brightness_" l, ExposeType::Numeric, Access::StateSet, nullptr, nullptr, nullptr, 0, \
     ExposeCategory::State, 0, 254, 1}, \
    {"effect_" l, ExposeType::Enum, Access::Set, nullptr, "Triggers an effect on the light", \
     kEffects, sizeof(kEffects) / sizeof(kEffects[0])}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}
constexpr Expose kExposes_SR_ZG9101SAC_HP2[] = {
    CHANNEL("l1"), CHANNEL("l2"),
    {"minimum_pwm", ExposeType::Numeric, Access::StateSet, "%",
     "Power off the device and wait for 3 seconds before reconnecting to apply the settings.", nullptr, 0,
     ExposeCategory::State, 0, 50, 1},
};
#undef CHANNEL
constexpr BindingSpec kBindings_SR_ZG9101SAC_HP2[] = { {1, 0x0006}, {1, 0x0008}, {2, 0x0006}, {2, 0x0008} };
constexpr ReportingSpec kReports_SR_ZG9101SAC_HP2[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {2, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {1, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
    {2, 0x0008, 0x0000, 0x20, 5, 65000, 1, 0},
};
constexpr FingerprintPair kFp_SR_ZG9101SAC_HP2[] = { {"DIM", "Sunricher"} };
}  // namespace

extern const PreparedDefinition kDef_SR_ZG9101SAC_HP2{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SR-ZG9101SAC-HP2", .vendor="Sunricher",
    .meta=nullptr, .exposes=kExposes_SR_ZG9101SAC_HP2, .exposes_count=sizeof(kExposes_SR_ZG9101SAC_HP2)/sizeof(kExposes_SR_ZG9101SAC_HP2[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SR_ZG9101SAC_HP2, .from_zigbee_count=sizeof(kFz_SR_ZG9101SAC_HP2)/sizeof(kFz_SR_ZG9101SAC_HP2[0]),
    .to_zigbee=kTz_SR_ZG9101SAC_HP2, .to_zigbee_count=sizeof(kTz_SR_ZG9101SAC_HP2)/sizeof(kTz_SR_ZG9101SAC_HP2[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SR_ZG9101SAC_HP2, .bindings_count=sizeof(kBindings_SR_ZG9101SAC_HP2)/sizeof(kBindings_SR_ZG9101SAC_HP2[0]),
    .reports=kReports_SR_ZG9101SAC_HP2, .reports_count=sizeof(kReports_SR_ZG9101SAC_HP2)/sizeof(kReports_SR_ZG9101SAC_HP2[0]),
    .endpoint_map=kEndpoints_SR_ZG9101SAC_HP2, .endpoint_map_count=sizeof(kEndpoints_SR_ZG9101SAC_HP2)/sizeof(kEndpoints_SR_ZG9101SAC_HP2[0]),
    .endpoint_skip_keys=kSkip_SR_ZG9101SAC_HP2, .endpoint_skip_keys_count=sizeof(kSkip_SR_ZG9101SAC_HP2)/sizeof(kSkip_SR_ZG9101SAC_HP2[0]),
    .fingerprints=kFp_SR_ZG9101SAC_HP2, .fingerprints_count=sizeof(kFp_SR_ZG9101SAC_HP2)/sizeof(kFp_SR_ZG9101SAC_HP2[0]),
};

}  // namespace zhc::devices::sunricher
