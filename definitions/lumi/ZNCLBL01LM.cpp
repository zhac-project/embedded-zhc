// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ZNCLBL01LM curtain driver E1 (white labels CM-M01, CM-M01R).
// z2m-source: lumi.ts #ZNCLBL01LM (lumi.curtain.acn003)
//
// z2m: fz.battery (genPowerCfg), lumi_curtain_position_tilt (lift %, as reported),
// lumi_specific (0xFCC0: 0x0401 hand_open = !value, 0x0404 motor_state {0 stopped,
// 1 opening, 2 closing}, 0x040B voltage, 0x041F target_position, 0x0421 motor_state
// {0 closing, 1 opening, 2 stopped} + running (< 2) and the lift read back once
// stopped, 0x0425 action {1 manual_open, 2 manual_close}, 0x0428 hooks_state /
// hooks_lock, 0x0429 illuminance x 50; heartbeat tag 101 battery / 2, 3, 5) and
// fz.power_source (genBasic 0x0007; charging = dc_source). Writes:
// goToLiftPercentage (state OPEN 100 / CLOSE 0), stop, hooks_lock (0x0427),
// hand_open (0x0401, inverted), limits_calibration (0x0407). No lumi_basic, no
// genAnalogOutput position on this model.
// Not ported: the heartbeat's tag 107 position and z2m's terminal-position
// snapping (store-driven heuristics around 0 / 100 %); identify; the battery /
// voltage / power_source / hooks_state get (no get access).
#include <iterator>

#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::lumi {
namespace {

bool put_enum(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t i,
              std::initializer_list<const char*> labels) {
    if (i >= labels.size()) return false;
    Value o{}; o.type = ValueType::StringRef; o.str = labels.begin()[i];
    return out.put(key, o);
}
bool put_bool(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, bool b) {
    Value o{}; o.type = ValueType::Bool; o.b = b;
    return out.put(key, o);
}
bool put_num(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::uint64_t n) {
    Value o{}; o.type = ValueType::Uint; o.u = n;
    return out.put(key, o);
}

// The lumi_specific cases of this model (0xFCC0 attribute reports).
bool fz_specific(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    auto num = [&msg](const char* id, std::uint64_t& n) {
        const Value* v = msg.payload.find(id);
        if (!v) return false;
        if (v->type == ValueType::Uint) n = v->u;
        else if (v->type == ValueType::Bool) n = v->b ? 1 : 0;
        else return false;
        return true;
    };
    std::uint64_t n = 0;
    if (num("1028", n)) {   // 0x0404
        any |= put_enum(out, "motor_state", n, {"stopped", "opening", "closing"});
        any |= put_bool(out, "running", n != 0);
    }
    if (num("1035", n)) any |= put_num(out, "voltage", n);           // 0x040B
    if (num("1055", n)) any |= put_num(out, "target_position", n);   // 0x041F
    if (num("1057", n)) {   // 0x0421
        any |= put_enum(out, "motor_state", n, {"closing", "opening", "stopped"});
        any |= put_bool(out, "running", n < 2);
        if (n >= 2 && ctx.configure_read) {   // stopped: read the final position
            static constexpr std::uint8_t kLift[] = {0x08, 0x00};
            ctx.configure_read(ctx.device_index, 1, 0x0102, kLift, 1, 0);
        }
    }
    if (num("1061", n)) any |= put_enum(out, "action", n == 0 ? 9 : n - 1, {"manual_open", "manual_close"});
    if (num("1064", n)) {   // 0x0428
        any |= put_enum(out, "hooks_state", n, {"unlocked", "locked", "locking", "unlocking"});
        any |= put_enum(out, "hooks_lock", n, {"UNLOCK", "LOCK", "UNLOCK", "LOCK"});
    }
    if (num("1065", n)) any |= put_num(out, "illuminance", n * 50);   // 0x0429
    return any;
}
constexpr FzConverter kFzSpecific{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificLumi",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_specific },
    .user_config       = nullptr,
};

// fz.power_source: genBasic powerSource (0x0007); this model adds charging (dc_source).
bool fz_power_source(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("7");
    if (!v || v->type != ValueType::Uint) return false;
    put_enum(out, "power_source", v->u,
             {"unknown", "mains_single_phase", "mains_three_phase", "battery", "dc_source",
              "emergency_mains_constantly_powered", "emergency_mains_and_transfer_switch"});
    return put_bool(out, "charging", v->u == 4);
}
constexpr FzConverter kFzPowerSource{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_power_source },
    .user_config       = nullptr,
};

// lumi_curtain_hooks_lock: 0x0427 {UNLOCK 0, LOCK 1}; z2m reads nothing back from 0x0427.
constexpr ::zhc::generic::ZclWriteLookup kHooksLut[] = {{"UNLOCK", 0}, {"LOCK", 1}};
constexpr ::zhc::generic::ZclWriteSpec kHooksSpec{"hooks_lock", 0x0427, 0x20, 0x115F, kHooksLut, std::size(kHooksLut)};
constexpr TzConverter kTzHooksLock = ::zhc::generic::zcl_write_tz("manuSpecificLumi", 0xFCC0, &kHooksSpec);

const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &::zhc::lumi::kFzLumiCoverLift,
    &kFzSpecific,
    &::zhc::lumi::kFzLumiSettingRead,   // hand_open
    &::zhc::lumi::kFzLumiHeartbeat,
    &kFzPowerSource,
};
const TzConverter* const kTz[] = {
    &::zhc::lumi::kTzLumiCurtainStopNoRead,
    &::zhc::lumi::kTzLumiCurtainLiftState,
    &::zhc::lumi::kTzLumiCurtainLiftPosition,
    &kTzHooksLock,
    &::zhc::lumi::kTzLumiCurtainHandOpen,
    &::zhc::lumi::kTzLumiCurtainLimitsCalibration,
};
constexpr const char* kModels[] = { "lumi.curtain.acn003", "lumi.curtain.agl001" };
constexpr const char* kMotorStates[] = { "stopped", "opening", "closing", "pause" };
constexpr const char* kHooksLock[] = { "LOCK", "UNLOCK" };
constexpr const char* kHooksStates[] = { "unlocked", "locked", "locking", "unlocking" };
constexpr const char* kPowerSources[] = { "battery", "dc_source" };
constexpr const char* kActions[] = { "manual_open", "manual_close" };

// z2m configure: reads 0x00EE (firmware), battery %, 0x040B, 0x0428, power source, lift.
constexpr std::uint8_t kReadLumi[] = { 0xEE, 0x00, 0x0B, 0x04, 0x28, 0x04 };
constexpr std::uint8_t kReadBattery[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadPowerSource[] = { 0x07, 0x00 };
constexpr std::uint8_t kReadLift[] = { 0x08, 0x00 };
constexpr ConfigStep kSteps[] = {
    { ConfigStepOp::Read, 1, 0xFCC0, 0x00, 0, kReadLumi, sizeof(kReadLumi), 0, 0x115F },
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery, sizeof(kReadBattery), 0, 0 },
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kReadPowerSource, sizeof(kReadPowerSource), 0, 0 },
    { ConfigStepOp::Read, 1, 0x0102, 0x00, 0, kReadLift, sizeof(kReadLift), 0, 0 },
};

constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiCoverStates,
     std::size(::zhc::lumi::kLumiCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 1},
    {"hand_open", ExposeType::Binary, Access::StateSet, nullptr, "Pulling curtains by hand starts the motor", nullptr, 0},
    {"limits_calibration", ExposeType::Enum, Access::Set, nullptr, "Calibrate the position limits",
     ::zhc::lumi::kLumiLimitsCalibrationValues, std::size(::zhc::lumi::kLumiLimitsCalibrationValues)},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions, std::size(kActions)},
    {"motor_state", ExposeType::Enum, Access::State, nullptr, "Motor state", kMotorStates, std::size(kMotorStates)},
    {"running", ExposeType::Binary, Access::State, nullptr, "Whether the motor is moving or not", nullptr, 0},
    {"hooks_lock", ExposeType::Enum, Access::StateSet, nullptr, "Lock the curtain driver hooks", kHooksLock,
     std::size(kHooksLock)},
    {"hooks_state", ExposeType::Enum, Access::State, nullptr, "Hooks state", kHooksStates, std::size(kHooksStates)},
    {"target_position", ExposeType::Numeric, Access::State, "%", "Target position", nullptr, 0},
    {"power_source", ExposeType::Enum, Access::State, nullptr, "The current power source", kPowerSources,
     std::size(kPowerSources)},
    {"charging", ExposeType::Binary, Access::State, nullptr, "The current charging state", nullptr, 0},
};

constexpr WhiteLabel kWhiteLabels_ZNCLBL01LM[] = {
    {"Aqara","CM-M01"},
    {"Aqara","CM-M01R"},
};

}  // namespace

extern const PreparedDefinition kDefZNCLBL01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),.model="ZNCLBL01LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_ZNCLBL01LM, .white_labels_count=sizeof(kWhiteLabels_ZNCLBL01LM)/sizeof(kWhiteLabels_ZNCLBL01LM[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .config_steps=kSteps,.config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::lumi
