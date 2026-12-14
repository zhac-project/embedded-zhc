// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Salus Controls SQ610RFNH (Quantum wireless, battery) and SQ610NH (Quantum hardwired, mains).
// z2m: the iT600 protocol on custom cluster manuSpecificSalusIt600 (0xFC00, Computime 0x1078).
//   fzLocal.it600_status: a `record` (0x31) whose payload starts 0x71 -> current_heating_setpoint = BCD
//   bytes 9-10 / 100, system_mode off when [3] == 7 else cool when [15] == 3 else heat, running_state heat when
//   [17] == 1 else idle, child_lock LOCK when [23] == 1, humidity = BCD byte 24, battery = [0, 10, 25, 50, 75,
//   100][byte 49] (not SQ610NH), local_temperature = BCD bytes 4-5 / 100 unless they read 0x1234 (a
//   placeholder the thermostat sends instead of a reading).
//   Writes are `write` (0x32) command responses [handle 1..127, ASCII command, args…]:
//   current_heating_setpoint -> B33 (cool) / B34 (heat) round(v × 2) + 0x20, by the system_mode the hub last
//   saw; child_lock -> B03 0 0 0x41 (LOCK) / 0x42 (UNLOCK) + 10 zeros.
//   forcePowerSource: Battery (SQ610RFNH) / Mains (SQ610NH).
//   it600Sync(0x20, 9): the thermostat leaves the network unless its syncRequest (0x10) is answered with a
//   syncResponse (0x81, a command response: server to client, Computime's code, default response off) carrying
//   the local time; sent from the decoder (to the asking endpoint), on Device Announce and after the interview
//   (the configure the hub runs then) to endpoint 9; only once the hub clock is set (no 2000-01-01 clock).
//   system_mode (it600_system_mode) -> off: B20 7 (standby); heat / cool: two writes, B20 2 (permanent hold)
//   then B48 4 / 3, the second as the extra frame of the write (access round 2026-12-14).
// Deferred, with the reason:
//   - wiring_centre_zones: pairs with the wiring centre (KL08RF) whose network address z2m keeps globally;
//     the hub has no cross-device store for it.
//   - addGatewayBasic (the coordinator's own genBasic answers), OTA.
// z2m-source: salus_controls.ts #SQ610RFNH #SQ610NH
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::salus_controls {
namespace {

constexpr std::uint16_t kComputime = 0x1078;

// Number(hex digits of the bytes): BCD as decimal; false when a nibble is not a decimal digit.
bool bcd(std::span<const std::uint8_t> r, std::size_t off, std::size_t len, std::uint32_t& out) {
    if (off + len > r.size()) return false;
    out = 0;
    for (std::size_t i = off; i < off + len; ++i) {
        const unsigned hi = r[i] >> 4, lo = r[i] & 0x0F;
        if (hi > 9 || lo > 9) return false;
        out = out * 100 + hi * 10 + lo;
    }
    return true;
}
void put_f(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* k, float f) {
    Value v{}; v.type = ValueType::Float; v.f = f; out.put(k, v);
}
void put_s(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* k, const char* s) {
    Value v{}; v.type = ValueType::StringRef; v.str = s; out.put(k, v);
}

bool fz_it600_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition& def, RuntimeContext&,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto r = msg.raw_body;
    if (r.size() < 25 || r[0] != 0x71) return false;
    std::uint32_t n = 0;
    if (bcd(r, 9, 2, n)) put_f(out, "current_heating_setpoint", static_cast<float>(n) / 100.0f);
    put_s(out, "system_mode", r[3] == 7 ? "off" : r[15] == 3 ? "cool" : "heat");
    put_s(out, "running_state", r[17] == 1 ? "heat" : "idle");
    Value lock{}; lock.type = ValueType::Bool; lock.b = r[23] == 1;
    out.put("child_lock", lock);
    if (bcd(r, 24, 1, n)) put_f(out, "humidity", static_cast<float>(n));
    static constexpr std::uint8_t kBattery[] = { 0, 10, 25, 50, 75, 100 };
    if (std::strcmp(def.model, "SQ610NH") != 0 && r.size() > 49 && r[49] < sizeof(kBattery)) {
        Value b{}; b.type = ValueType::Uint; b.u = kBattery[r[49]];
        out.put("battery", b);
    }
    if (!(r[4] == 0x12 && r[5] == 0x34) && bcd(r, 4, 2, n)) put_f(out, "local_temperature", static_cast<float>(n) / 100.0f);
    return true;
}
constexpr FzConverter kFzStatus{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificSalusIt600", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x31, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_it600_status }, .user_config = nullptr };

// it600Sync: payload [device number 0x20, 0, local seconds since 2000 LE (4), 0x02 (24 h, no DST), 13 (UTC zone:
// the time is local already), 0, 0xFF x 4, 0x31, 0]. z2m always answers (its host always has a clock).
// Until SNTP sets the hub clock nothing is sent (review C9 M1): a 2000-01-01 clock would be worse than none; the
// thermostat repeats its syncRequest, and the next one (or the next announce) gets the time.
bool send_sync(RuntimeContext& ctx, std::uint8_t ep) {
    TimeAttrs t{};
    if (!ctx.wall_clock || !ctx.wall_clock(t)) return false;
    std::uint8_t p[15] = { 0x20, 0x00, 0, 0, 0, 0, 0x02, 13, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x31, 0x00 };
    for (int i = 0; i < 4; ++i) p[2 + i] = static_cast<std::uint8_t>(t.local_time >> (8 * i));
    return ctx.configure_cmd &&
           ctx.configure_cmd(ctx.device_index, ep, 0xFC00, 0x81, p, sizeof(p),
                             kStepFlagServerToClient | kStepFlagDisableDefaultResponse, kComputime, 0);
}
bool fz_sync_request(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    return send_sync(ctx, msg.src_endpoint);
}
constexpr FzConverter kFzSyncRequest{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificSalusIt600", .type_mask = type_bit(MessageType::Command),
    .command_id = 0x10, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_sync_request }, .user_config = nullptr };
void on_event(std::uint16_t, EventId event, RuntimeContext& ctx) {
    if (event == EventId::Announce) send_sync(ctx, 9);
}
// A clock not yet set skips the step (the configure still completes); a send that fails fails it.
bool cfg_sync(std::uint16_t, std::uint8_t ep, RuntimeContext& ctx) {
    TimeAttrs t{};
    return !(ctx.wall_clock && ctx.wall_clock(t)) || send_sync(ctx, ep);
}
constexpr ConfigCallbackFn kCallbacks[] = { cfg_sync };
constexpr ConfigStep kSteps[] = { {ConfigStepOp::Callback, 9, 0, 0, 0, nullptr, 0, 0, 0} };

// it600Write: the `write` command response, manufacturer-specific, server to client, no default response.
std::uint8_t g_handle = 0;   // z2m's module-wide handle (1..127), shared by every iT600 device as there
std::size_t it600_write(std::span<std::uint8_t> out, const char* command, const std::uint8_t* args, std::size_t n) {
    if (out.size() < 9 + n) return 0;
    g_handle = static_cast<std::uint8_t>((g_handle % 0x7F) + 1);
    out[0] = 0x1D;   // cluster-specific | manufacturer-specific | server to client | disable default response
    out[1] = kComputime & 0xFF; out[2] = kComputime >> 8;
    out[3] = 0x00;   // tsn
    out[4] = 0x32;   // write
    out[5] = g_handle;
    std::memcpy(out.data() + 6, command, 3);
    std::memcpy(out.data() + 9, args, n);
    return 9 + n;
}
bool tz_setpoint(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                 RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    double v = 0;
    if (input.type == ValueType::Float && std::isfinite(input.f)) v = input.f;
    else if (input.type == ValueType::Uint) v = static_cast<double>(input.u);
    else if (input.type == ValueType::Int) v = static_cast<double>(input.i);
    else return false;
    if (v < 5 || v > 40) return false;
    char mode[16] = {};
    const bool cool = ctx.state_text && ctx.state_text(ctx.device_index, "system_mode", mode, sizeof(mode)) &&
                      std::strcmp(mode, "cool") == 0;
    const std::uint8_t arg = static_cast<std::uint8_t>(std::lround(v * 2) + 0x20);
    out_size = it600_write(out, cool ? "B33" : "B34", &arg, 1);
    return out_size != 0;
}
bool tz_child_lock(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                   RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    bool lock = false;
    if (input.type == ValueType::Bool) lock = input.b;
    else if (input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "LOCK") == 0) lock = true;
    else if (!(input.type == ValueType::StringRef && input.str && std::strcmp(input.str, "UNLOCK") == 0)) return false;
    std::uint8_t args[13] = { 0, 0, static_cast<std::uint8_t>(lock ? 0x41 : 0x42) };
    out_size = it600_write(out, "B03", args, sizeof(args));
    return out_size != 0;
}
constexpr TzConverter kTzSetpoint{
    .key = "current_heating_setpoint", .cluster = "manuSpecificSalusIt600", .cluster_id = 0xFC00,
    .command_id = 0x32, .fn = tz_setpoint, .user_config = nullptr };
// it600_system_mode: off -> B20 7; heat / cool -> B20 2, then B48 4 (heat) / 3 (cool). A word z2m's list does not carry is refused (z2m would write heat for any
// other string); each frame takes the next handle, as z2m's module-wide counter does per write.
bool tz_system_mode(std::string_view, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (input.type != ValueType::StringRef || !input.str) return false;
    const bool off = std::strcmp(input.str, "off") == 0, cool = std::strcmp(input.str, "cool") == 0;
    if (!off && !cool && std::strcmp(input.str, "heat") != 0) return false;
    std::uint8_t arg;
    const char* command;
    if (ctx.tz_frame == 0) {
        command = "B20"; arg = off ? 7 : 2;
        if (!off) ctx.tz_frames_after = 1;
    } else {
        command = "B48"; arg = cool ? 3 : 4;
    }
    out_size = it600_write(out, command, &arg, 1);
    return out_size != 0;
}
constexpr TzConverter kTzSystemMode{
    .key = "system_mode", .cluster = "manuSpecificSalusIt600", .cluster_id = 0xFC00, .command_id = 0x32,
    .fn = tz_system_mode, .user_config = nullptr };
constexpr TzConverter kTzChildLock{
    .key = "child_lock", .cluster = "manuSpecificSalusIt600", .cluster_id = 0xFC00, .command_id = 0x32,
    .fn = tz_child_lock, .user_config = nullptr };

const FzConverter* const kFz[] = { &kFzStatus, &kFzSyncRequest };
const TzConverter* const kTz[] = { &kTzSetpoint, &kTzChildLock, &kTzSystemMode };
constexpr const char* kModes[] = { "off", "heat", "cool" };
constexpr const char* kRunning[] = { "idle", "heat" };
#define SQ610_CLIMATE                                                                                          \
    {"current_heating_setpoint", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C", "Temperature setpoint", \
     nullptr, 0, ExposeCategory::State, 5, 40, 0},                                                             \
    {"local_temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C",                                   \
     "Current temperature measured on the device", nullptr, 0},                                                \
    {"system_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of this device", kModes,                 \
     sizeof(kModes) / sizeof(kModes[0])},                                                                      \
    {"running_state", ExposeType::Enum, Access::State, nullptr, "The current running state", kRunning,         \
     sizeof(kRunning) / sizeof(kRunning[0])},                                                                  \
    {"humidity", ExposeType::Numeric, Access::State, "%", "Measured relative humidity", nullptr, 0}
#define SQ610_LOCK                                                                                             \
    {"child_lock", ExposeType::Binary, Access::StateSet, nullptr, "Enables/disables physical input on the device", \
     nullptr, 0}
constexpr Expose kExpRF[] = {
    SQ610_CLIMATE,
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    SQ610_LOCK,
};
constexpr Expose kExpNH[] = { SQ610_CLIMATE, SQ610_LOCK };
#undef SQ610_CLIMATE
#undef SQ610_LOCK
constexpr const char* kModelsRF[] = { "SQ610RFNH" };
constexpr const char* kModelsNH[] = { "SQ610NH" };
}  // namespace

extern const PreparedDefinition kDef_SQ610RFNH{
    .zigbee_models=kModelsRF, .zigbee_models_count=sizeof(kModelsRF)/sizeof(kModelsRF[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SQ610RFNH", .vendor="Salus Controls",
    .meta=nullptr, .exposes=kExpRF, .exposes_count=sizeof(kExpRF)/sizeof(kExpRF[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=on_event,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
    .power_source_override=3,   // forcePowerSource Battery
};

extern const PreparedDefinition kDef_SQ610NH{
    .zigbee_models=kModelsNH, .zigbee_models_count=sizeof(kModelsNH)/sizeof(kModelsNH[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SQ610NH", .vendor="Salus Controls",
    .meta=nullptr, .exposes=kExpNH, .exposes_count=sizeof(kExpNH)/sizeof(kExpNH[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=on_event,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .config_callbacks=kCallbacks, .config_callbacks_count=sizeof(kCallbacks)/sizeof(kCallbacks[0]),
    .power_source_override=1,   // forcePowerSource Mains (single phase)
};

}  // namespace zhc::devices::salus_controls
