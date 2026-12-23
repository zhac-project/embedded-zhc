// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS011F_with_threshold — din rail switch with power monitoring and threshold settings.
// z2m-source: tuya.ts #TS011F_with_threshold
//   tuyaBase() + tuyaOnOff({electricalMeasurements (TS011F_electrical_measurement), powerOutageMemory, indicatorMode,
//   onOffCountdown, childLock}) + m.identify() + fz temperature / fzLocal.TS011F_threshold + tzLocal.TS011F_threshold.
//   configure: magic packet, genBasic tuyaSetup; bind msTemperatureMeasurement + genOnOff + haElectricalMeasurement +
//   seMetering; rmsVoltage {5, 1 h, 5} / rmsCurrent {5, 1 h, 50} / activePower {5, 1 h, 10} / currentSummDelivered
//   {5, 1 h, 257}; acCurrentDivisor 1000 + metering divisor 100 (pinned here).
//   _TZ3000_303avxxt / _TZ3000_ibefeicf / _TZ3000_zjchz7pd: no temperature exposes (z2m predicate), same converters.
// TS011F_electrical_measurement: power 0 while the state is OFF (kFzTs011fPowerOff, tuya/ts011f_meter.hpp). Deferred: identify (round class); its
// 0-value hold (z2m publishes a 0 power / current / voltage only after twice the reporting interval + 1 s): published as reported.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/ts011f_meter.hpp"
#include <cstdlib>
#include <cstring>
#include "definitions/_generic/metering.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m configure saveClusterAttributeKeyValue: acCurrentDivisor 1000, seMetering divisor 100.
constexpr ::zhc::generic::MeterPin kPinRows[] = { {0x0603, 1, 1000, 0}, {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kPins{kPinRows, sizeof(kPinRows) / sizeof(kPinRows[0])};
constexpr FzConverter kFzElectrical = ::zhc::generic::electrical_measurement_fz(&kPins);
constexpr FzConverter kFzMetering = ::zhc::generic::metering_fz(&kPins);
// z2m fzLocal / tzLocal TS011F_threshold: manuSpecificTuya3 (0xE001) commands setOptions2 (0xE6: temperature 5,
// power 7) / setOptions3 (0xE7: over-current 1, over-voltage 3, under-voltage 4), 4-byte records
// [id, breaker on/off, threshold u16 big-endian]. Breakers publish Bool (binary expose, house rule).
struct ThresholdKey { const char* key; const char* partner; std::uint8_t id; std::uint8_t cmd; bool breaker; };
constexpr ThresholdKey kThresholdKeys[] = {
    {"temperature_threshold", "temperature_breaker", 5, 0xE6, false},
    {"temperature_breaker", "temperature_threshold", 5, 0xE6, true},
    {"power_threshold", "power_breaker", 7, 0xE6, false},
    {"power_breaker", "power_threshold", 7, 0xE6, true},
    {"over_current_threshold", "over_current_breaker", 1, 0xE7, false},
    {"over_current_breaker", "over_current_threshold", 1, 0xE7, true},
    {"over_voltage_threshold", "over_voltage_breaker", 3, 0xE7, false},
    {"over_voltage_breaker", "over_voltage_threshold", 3, 0xE7, true},
    {"under_voltage_threshold", "under_voltage_breaker", 4, 0xE7, false},
    {"under_voltage_breaker", "under_voltage_threshold", 4, 0xE7, true},
};
bool fz_threshold(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0xE6 && msg.command_id != 0xE7) return false;
    bool any = false;
    for (std::size_t i = 0; i + 4 <= msg.raw_body.size(); i += 4) {
        const std::uint8_t id = msg.raw_body[i];
        for (const ThresholdKey& k : kThresholdKeys) {
            if (k.id != id || k.cmd != msg.command_id) continue;
            Value v{};
            if (k.breaker) {
                if (msg.raw_body[i + 1] > 1) continue;   // z2m lookup {0: OFF, 1: ON}
                v.type = ValueType::Bool; v.b = msg.raw_body[i + 1] == 1;
            } else {
                v.type = ValueType::Uint; v.u = (std::uint32_t(msg.raw_body[i + 2]) << 8) | msg.raw_body[i + 3];
            }
            out.put(k.key, v);
            any = true;
        }
    }
    return any;
}
// z2m registers the converter for the raw frame in either direction.
constexpr FzConverter threshold_fz(Direction d) {
    return FzConverter{ .family = FrameFamily::Zcl, .cluster = "manuSpecificTuya3",
        .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID,
        .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = d,
        .fn = { .zcl_fn = &fz_threshold }, .user_config = nullptr };
}
constexpr FzConverter kFzThreshold = threshold_fz(Direction::ServerToClient);
constexpr FzConverter kFzThresholdC2S = threshold_fz(Direction::ClientToServer);
// 1 / 0 for a breaker word or Bool, -1 neither (z2m getFromLookup {on: 1, off: 0}).
int on_off_of(const Value& v) {
    if (v.type == ValueType::Bool) return v.b ? 1 : 0;
    if (v.type != ValueType::StringRef || !v.str) return -1;
    if (!std::strcmp(v.str, "ON") || !std::strcmp(v.str, "on") || !std::strcmp(v.str, "true")) return 1;
    if (!std::strcmp(v.str, "OFF") || !std::strcmp(v.str, "off") || !std::strcmp(v.str, "false")) return 0;
    return -1;
}
bool number_of(const Value& v, std::uint32_t& n) {
    if (v.type == ValueType::Uint) { n = static_cast<std::uint32_t>(v.u); return true; }
    if (v.type == ValueType::Int && v.i >= 0) { n = static_cast<std::uint32_t>(v.i); return true; }
    if (v.type == ValueType::Float && v.f >= 0) { n = static_cast<std::uint32_t>(v.f); return true; }
    if (v.type == ValueType::StringRef && v.str) {
        char* end = nullptr; const unsigned long x = std::strtoul(v.str, &end, 10);
        if (end && end != v.str && *end == '\0') { n = static_cast<std::uint32_t>(x); return true; }
    }
    return false;
}
// The partner value z2m takes from meta.state; unknown = refused (z2m throws on undefined).
bool kept(const RuntimeContext& ctx, const char* key, Value& v, char (&buf)[48]) {
    if (!ctx.state_text || !ctx.state_text(ctx.device_index, key, buf, sizeof buf)) return false;
    buf[sizeof buf - 1] = '\0';
    v = Value{}; v.type = ValueType::StringRef; v.str = buf;
    return true;
}
bool tz_threshold(std::string_view, const Value& input, const TzConverter& self, const PreparedDefinition&,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    const auto& k = *static_cast<const ThresholdKey*>(self.user_config);
    char buf[48]; Value partner{};
    if (!kept(ctx, k.partner, partner, buf)) return false;
    const int on = on_off_of(k.breaker ? input : binary_input(partner));   // the hub keeps a switch as "1" / "0"
    std::uint32_t number = 0;
    if (on < 0 || !number_of(k.breaker ? partner : input, number) || out.size() < 7) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = k.cmd;   // cluster-specific, client to server
    out[3] = k.id; out[4] = static_cast<std::uint8_t>(on);
    // Buffer.from([id, on, 0, number]) keeps the low byte; over_voltage_threshold alone writes a u16 BE.
    const bool wide = !k.breaker && k.id == 3;
    out[5] = wide ? static_cast<std::uint8_t>(number >> 8) : 0;
    out[6] = static_cast<std::uint8_t>(number & 0xFF);
    n = 7;
    return true;
}
constexpr TzConverter threshold_tz(const ThresholdKey* k) {
    return TzConverter{ .key = k->key, .cluster = "manuSpecificTuya3", .cluster_id = 0xE001, .command_id = k->cmd,
                        .fn = &tz_threshold, .user_config = k };
}
constexpr TzConverter kTzThreshold[] = {
    threshold_tz(&kThresholdKeys[0]), threshold_tz(&kThresholdKeys[1]), threshold_tz(&kThresholdKeys[2]),
    threshold_tz(&kThresholdKeys[3]), threshold_tz(&kThresholdKeys[4]), threshold_tz(&kThresholdKeys[5]),
    threshold_tz(&kThresholdKeys[6]), threshold_tz(&kThresholdKeys[7]), threshold_tz(&kThresholdKeys[8]),
    threshold_tz(&kThresholdKeys[9]),
};
static_assert(sizeof(kTzThreshold) / sizeof(kTzThreshold[0]) == sizeof(kThresholdKeys) / sizeof(kThresholdKeys[0]));
// z2m configure: magic packet, genBasic tuyaSetup (0xF0, no payload).
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0 },
    { ConfigStepOp::Cmd, 1, 0x0000, 0xF0, 0, nullptr, 0, 0 },
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &kFzThreshold,
    &kFzThresholdC2S,
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOutageMemory,
    &::zhc::tuya::kFzTuyaIndicatorMode,
    &::zhc::tuya::kFzTuyaChildLock,
    &kFzElectrical,
    &::zhc::tuya::kFzTs011fPowerOff,
    &kFzMetering,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOutageMemory,
    &::zhc::tuya::kTzTuyaIndicatorMode,
    &::zhc::tuya::kTzTuyaChildLock,
    &kTzThreshold[0],
    &kTzThreshold[1],
    &kTzThreshold[2],
    &kTzThreshold[3],
    &kTzThreshold[4],
    &kTzThreshold[5],
    &kTzThreshold[6],
    &kTzThreshold[7],
    &kTzThreshold[8],
    &kTzThreshold[9],
};
constexpr const char* kEnum0[] = { "on", "off", "restore" };
constexpr const char* kEnum1[] = { "off", "off/on", "on/off", "on" };
constexpr const char* kModels[] = { "TS011F" };
constexpr const char* kManus[] = {
    "_TZ3000_cayepv1a", "_TZ3000_lepzuhto", "_TZ3000_qystbcjg", "_TZ3000_zrm3oxsh", "_TZ3000_zv6x8bt2",
    "_TZ3000_yi0n4xfd", "_TZ3000_3o7r0mno",
};
constexpr Expose kExposes[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", "Measured temperature value", nullptr, 0, ExposeCategory::State},
    {"temperature_threshold", ExposeType::Numeric, Access::StateSet, "°C", "High temperature threshold", nullptr, 0, ExposeCategory::State, 40, 100, 1},
    {"temperature_breaker", ExposeType::Binary, Access::StateSet, nullptr, "High temperature breaker", nullptr, 0, ExposeCategory::State},
    {"power_threshold", ExposeType::Numeric, Access::StateSet, "kW", "High power threshold", nullptr, 0, ExposeCategory::State, 1, 26, 1},
    {"power_breaker", ExposeType::Binary, Access::StateSet, nullptr, "High power breaker", nullptr, 0, ExposeCategory::State},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Over-current threshold", nullptr, 0, ExposeCategory::State, 1, 65, 1},
    {"over_current_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Over-current breaker", nullptr, 0, ExposeCategory::State},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Over-voltage threshold", nullptr, 0, ExposeCategory::State, 90, 265, 1},
    {"over_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Over-voltage breaker", nullptr, 0, ExposeCategory::State},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Under-voltage threshold", nullptr, 0, ExposeCategory::State, 75, 240, 1},
    {"under_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Under-voltage breaker", nullptr, 0, ExposeCategory::State},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
};
constexpr const char* kManus_v2[] = {
    "_TZ3000_303avxxt", "_TZ3000_ibefeicf", "_TZ3000_zjchz7pd",
};
constexpr Expose kExposes_v2[] = {
    {"power_threshold", ExposeType::Numeric, Access::StateSet, "kW", "High power threshold", nullptr, 0, ExposeCategory::State, 1, 26, 1},
    {"power_breaker", ExposeType::Binary, Access::StateSet, nullptr, "High power breaker", nullptr, 0, ExposeCategory::State},
    {"over_current_threshold", ExposeType::Numeric, Access::StateSet, "A", "Over-current threshold", nullptr, 0, ExposeCategory::State, 1, 65, 1},
    {"over_current_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Over-current breaker", nullptr, 0, ExposeCategory::State},
    {"over_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Over-voltage threshold", nullptr, 0, ExposeCategory::State, 90, 265, 1},
    {"over_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Over-voltage breaker", nullptr, 0, ExposeCategory::State},
    {"under_voltage_threshold", ExposeType::Numeric, Access::StateSet, "V", "Under-voltage threshold", nullptr, 0, ExposeCategory::State, 75, 240, 1},
    {"under_voltage_breaker", ExposeType::Binary, Access::StateSet, nullptr, "Under-voltage breaker", nullptr, 0, ExposeCategory::State},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0, ExposeCategory::State},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, "Recover state after power outage", kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::Config},
    {"indicator_mode", ExposeType::Enum, Access::StateSet, nullptr, "LED indicator mode", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Config},
    {"power", ExposeType::Numeric, Access::State, "W", "Instantaneous measured power", nullptr, 0, ExposeCategory::State},
    {"current", ExposeType::Numeric, Access::State, "A", "Instantaneous measured electrical current", nullptr, 0, ExposeCategory::State},
    {"voltage", ExposeType::Numeric, Access::State, "V", "Measured electrical potential value", nullptr, 0, ExposeCategory::State},
    {"energy", ExposeType::Numeric, Access::State, "kWh", "Sum of consumed energy", nullptr, 0, ExposeCategory::State},
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", nullptr, 0, ExposeCategory::State},
};
constexpr BindingSpec kBindings[] = { {1, 0x0402}, {1, 0x0006}, {1, 0x0B04}, {1, 0x0702} };
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_4f6f47efc239;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Chayo", "TO-Q-SY2-163JZT"},
    {"EARU", "EAKCB-T-M-Z"},
    {"EARU", "EAYCB-Z-2P"},
    {"UNSH", "SMKG-1KNL-EU-Z"},
    {"Tomzn", "TOB9Z-VAP"},
    {"Immax", "07573L"},
    {"Moes", "A5"},
    {"Nova Digital", "MS-63A"},
};
}  // namespace

extern const PreparedDefinition kDef_TS011F_with_threshold{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS011F_with_threshold", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_when_unknown=0x01,
};
extern const PreparedDefinition kDef_TS011F_with_threshold_v2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS011F_with_threshold", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes_v2, .exposes_count=sizeof(kExposes_v2)/sizeof(kExposes_v2[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
