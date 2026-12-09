// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: easyiot ZB-RS232 (Zigbee to RS232 controller) and ZB-24GMS02 (motion and radar sensor).
// Both talk the easyiot data-point protocol inside seTunneling (0x0704) transferData: the device's frames arrive as
// transferData {tunnelId u16, data}; the hub sends transferData (command 0x02) without a default response.
// z2m ZB-RS232: fzLocal.easyiot_ir_recv_command -> last_received_command (the data as hex); send_command (hex text
//   -> data, tunnel 0); rs232_config (composite object, C10; tunnel 1) = baud_rate [01 02 04 23 u32], parity
//   [05 02 01 30 v], stop_bits [09 02 01 30 v] — the members given, at least one, in one frame (easyiot/_shared.cpp).
// z2m ZB-24GMS02: occupancy (msOccupancySensing bit 0); auto_calibration_progress from frames [03 06 .. .. v];
//   detection_range (tunnel 1 [07 06 01 20 range x 10]); work_mode (0x0406 attr 0xFE01 enum8); pir_u2o_delay
//   0x0011, ultrasonic_o2u_delay 0x0020, ultrasonic_u2o_delay 0x0021 (uint16) — writes without a default
//   response; auto_calibration (composite object, C10; tunnel 1 [01 06 06 4C motion hold micro], uint16 LE each;
//   a member that is no JSON number is z2m's default 30, a number outside 0..65535 refuses the object). No configure.
// Decoded beyond z2m's converter list (traceable to the attributes z2m writes / reads with convertGet): the three
//   delays and work_mode from attribute reports / read responses, so their state survives a restart.
// Deferred: OTA. z2m does not validate send_command's hex (Buffer.from drops from the first bad digit); it is
//   refused here instead of sending a cut payload.
// z2m-source: easyiot.ts #ZB-RS232 #ZB-24GMS02 (composites W6-T7b5)
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/easyiot/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::easyiot {
namespace {
namespace g = ::zhc::generic;

bool number_of(const Value& v, double& d) {
    if (v.type == ValueType::Uint) { d = static_cast<double>(v.u); return true; }
    if (v.type == ValueType::Int) { d = static_cast<double>(v.i); return true; }
    if (v.type == ValueType::Float) { d = v.f; return true; }
    return false;
}
#define TUNNEL_TZ(k, f) TzConverter{ .key = k, .cluster = "seTunneling", .cluster_id = 0x0704, .command_id = 0x02, \
    .fn = f, .user_config = nullptr }
// Radar calibration progress: data [03 06 len type value].
bool fz_calibration(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if ((msg.command_id != 0x01 && msg.command_id != 0x02) || msg.raw_body.size() < 7) return false;
    const auto d = msg.raw_body.subspan(2);
    if (d[0] != 0x03 || d[1] != 0x06 || d[4] > 100) return false;
    Value v{}; v.type = ValueType::Uint; v.u = d[4];
    return out.put("auto_calibration_progress", v);
}
// transferData either way: the device answers as the cluster's server (0x01) or sends it as a client (0x02).
#define TUNNEL_FZ(name, f, dir) constexpr FzConverter name{ \
    .family = FrameFamily::Zcl, .cluster = "seTunneling", .type_mask = type_bit(MessageType::Command), \
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, \
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::dir, \
    .fn = { .zcl_fn = f }, .user_config = nullptr };
TUNNEL_FZ(kFzCalibration, fz_calibration, ServerToClient)
TUNNEL_FZ(kFzCalibrationC2S, fz_calibration, ClientToServer)
#undef TUNNEL_FZ
const FzConverter* const kFzRs232[] = { &kFzEasyiotTunnelReceived, &kFzEasyiotTunnelReceivedC2S };
const TzConverter* const kTzRs232List[] = { &kTzEasyiotSendCommand, &kTzEasyiotRs232Config };
#define N(a) a, sizeof(a) / sizeof(a[0])
constexpr Expose kExpRs232[] = {
    {"last_received_command", ExposeType::String, Access::State, nullptr, "Received data", nullptr, 0},
    {"send_command", ExposeType::String, Access::Set, nullptr, "Send data", nullptr, 0},
    {"rs232_config", ExposeType::String, Access::Set, nullptr,
     "RS232 serial port configuration: {baud_rate, parity (none / even / odd), stop_bits (1 / 1.5 / 2)}", nullptr, 0},
};
constexpr FingerprintPair kFpRs232[] = { {"ZB-RS232", "easyiot"} };

// ── ZB-24GMS02 ──────────────────────────────────────────────────────
bool tz_detection_range(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                        RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    double d;
    if (!number_of(v, d) || !(d >= 0.7 && d <= 10.0)) return false;
    const std::uint8_t data[] = { 0x07, 0x06, 0x01, 0x20, static_cast<std::uint8_t>(static_cast<long>(d * 10.0 + 0.5)) };
    return easyiot_tunnel_frame(0x0001, data, sizeof(data), out, n);
}
// z2m easyiot_start_auto_calibration: typeof member === "number" ? member : 30; any outside 0..0xFFFF refuses;
// `& 0xffff` truncates a fraction.
bool tz_calibration(std::string_view, const Value& v, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    JsonSpan o{};
    if (v.type != ValueType::StringRef || !v.str || !json_parse(v.str, kTextMax + 1, o) || o.kind() != '{') return false;
    static constexpr const char* kCoef[] = { "motion_coef", "hold_coef", "micro_coef" };
    std::uint16_t coef[3] = { 30, 30, 30 };   // motion, hold, micro
    for (int i = 0; i < 3; ++i) {
        JsonSpan f{};
        double d;
        if (!json_member(o, kCoef[i], f) || !json_number(f, d)) continue;
        if (!(d >= 0 && d <= 0xFFFF)) return false;
        coef[i] = static_cast<std::uint16_t>(std::trunc(d));
    }
    const std::uint8_t data[] = { 0x01, 0x06, 0x06, 0x4C, std::uint8_t(coef[0]), std::uint8_t(coef[0] >> 8),
                                  std::uint8_t(coef[1]), std::uint8_t(coef[1] >> 8), std::uint8_t(coef[2]),
                                  std::uint8_t(coef[2] >> 8) };
    return easyiot_tunnel_frame(0x0001, data, sizeof(data), out, n);
}
constexpr TzConverter kTzRadarTunnel[] = {
    TUNNEL_TZ("detection_range", tz_detection_range), TUNNEL_TZ("auto_calibration", tz_calibration) };
#undef TUNNEL_TZ
constexpr g::ZclWriteLookup kWorkModes[] = {
    {"pirOnly", 1}, {"radarOnly", 2}, {"pirRadarAnd", 3}, {"occupied_first", 4}, {"unoccupied_first", 5} };
constexpr g::ZclWriteSpec kRadarSpecs[] = {
    {"work_mode", 0xFE01, 0x30, 0, kWorkModes, sizeof(kWorkModes) / sizeof(kWorkModes[0]), ::zhc::generic::kZclWriteExact},
    {"pir_u2o_delay", 0x0011, 0x21, 0, nullptr, 0, ::zhc::generic::kZclWriteWhole},
    {"ultrasonic_o2u_delay", 0x0020, 0x21, 0, nullptr, 0, ::zhc::generic::kZclWriteWhole},
    {"ultrasonic_u2o_delay", 0x0021, 0x21, 0, nullptr, 0, ::zhc::generic::kZclWriteWhole},
};
constexpr TzConverter kTzRadarAttrs[] = {
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kRadarSpecs[0]),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kRadarSpecs[1]),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kRadarSpecs[2]),
    g::zcl_write_tz("msOccupancySensing", 0x0406, &kRadarSpecs[3]),
};
constexpr g::ZclAttrRow kRadarRows[] = {
    {0xFE01, "work_mode", 1, kWorkModes, sizeof(kWorkModes) / sizeof(kWorkModes[0])},
    {0x0011, "pir_u2o_delay"}, {0x0020, "ultrasonic_o2u_delay"}, {0x0021, "ultrasonic_u2o_delay"} };
constexpr g::ZclAttrMap kRadarMap{ kRadarRows, sizeof(kRadarRows) / sizeof(kRadarRows[0]) };
constexpr FzConverter kFzRadarAttrs = g::zcl_attr_fz("msOccupancySensing", &kRadarMap);
const FzConverter* const kFzRadar[] = { &kFzCalibration, &kFzCalibrationC2S, &g::kFzOccupancy, &kFzRadarAttrs };
const TzConverter* const kTzRadar[] = {
    &kTzRadarTunnel[0], &kTzRadarAttrs[0], &kTzRadarAttrs[1], &kTzRadarAttrs[2], &kTzRadarAttrs[3],
    &kTzRadarTunnel[1] };
constexpr const char* kWorkModeValues[] = { "pirOnly", "radarOnly", "pirRadarAnd", "occupied_first", "unoccupied_first" };
#define DELAY(k, d) {k, ExposeType::Numeric, Access::StateSet, nullptr, d, nullptr, 0, ExposeCategory::State, 0, 65534, 0}
constexpr Expose kExpRadar[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy",
     nullptr, 0},
    {"detection_range", ExposeType::Numeric, Access::StateSet, nullptr,
     "Detection range in meters (0.7 - 10.0, step 0.1)", nullptr, 0, ExposeCategory::State, 0, 10, 0},
    DELAY("pir_u2o_delay", "PIR unoccupied to occupied delay in seconds"),
    DELAY("ultrasonic_o2u_delay", "Ultrasonic occupied to unoccupied delay in seconds"),
    DELAY("ultrasonic_u2o_delay", "Ultrasonic unoccupied to occupied delay in seconds"),
    {"auto_calibration", ExposeType::String, Access::Set, nullptr,
     "Start automatic threshold calibration: {motion_coef, hold_coef, micro_coef} (10..200, defaults 30; about 90 s, "
     "room unoccupied)", nullptr, 0},
    {"auto_calibration_progress", ExposeType::Numeric, Access::State, nullptr, "Auto-calibration progress (0-100)",
     nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"work_mode", ExposeType::Enum, Access::Set, nullptr,
     "Work mode: pirOnly/radarOnly/pirRadarAnd/occupied_first/unoccupied_first", N(kWorkModeValues)},
};
#undef DELAY
#undef N
constexpr FingerprintPair kFpRadar[] = { {"ZB-24GMS02", "easyiot"} };
}  // namespace

extern const PreparedDefinition kDef_ZB_RS232{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-RS232", .vendor="easyiot",
    .meta=nullptr, .exposes=kExpRs232, .exposes_count=sizeof(kExpRs232)/sizeof(kExpRs232[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzRs232, .from_zigbee_count=sizeof(kFzRs232)/sizeof(kFzRs232[0]),
    .to_zigbee=kTzRs232List, .to_zigbee_count=sizeof(kTzRs232List)/sizeof(kTzRs232List[0]),
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFpRs232, .fingerprints_count=sizeof(kFpRs232)/sizeof(kFpRs232[0]),
};

extern const PreparedDefinition kDef_ZB_24GMS02{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZB-24GMS02", .vendor="easyiot",
    .meta=nullptr, .exposes=kExpRadar, .exposes_count=sizeof(kExpRadar)/sizeof(kExpRadar[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzRadar, .from_zigbee_count=sizeof(kFzRadar)/sizeof(kFzRadar[0]),
    .to_zigbee=kTzRadar, .to_zigbee_count=sizeof(kTzRadar)/sizeof(kTzRadar[0]),
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFpRadar, .fingerprints_count=sizeof(kFpRadar)/sizeof(kFpRadar[0]),
};

}  // namespace zhc::devices::easyiot
