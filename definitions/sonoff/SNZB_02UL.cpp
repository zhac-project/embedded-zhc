// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Sonoff SNZB-02UL E-ink screen temperature and humidity sensor (z2m v26.139.0 parity).
//
// z2m-source: sonoff.ts #SNZB-02UL. m.battery() (percentage only), m.temperature({5 s, 30 min, 0.2 C}),
// m.humidity({5 s, 30 min, 1 %}), the calculated dew_point / vpd, m.bindCluster genPollCtrl, the definition's own
// configure (bind genOnOff) and the seven 0xFC11 settings (shared table in ewelink.hpp; the comfort temperature is 0..50,
// not the SNZB-02D's -10..60). Every GET attribute is read at configure.
// Also (sonoffExtend.remoteSensorData / getCurrentWeatherInfo02UL, sonoff.ts:4237-4480): remote_sensors_state /
// remote_temperature / remote_humidity / remote_pressure, written as items of the 0xFC11 array 0x601E; periodic_weather_updates
// (longitude / latitude); weather, which the device asks for with command 0x14 and is answered with its TSN.
#include <cmath>
#include <cstring>

#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "definitions/sonoff/ewelink_cmd.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/state_only.hpp"

namespace zhc::devices::sonoff {
namespace {
namespace s = ::zhc::sonoff;
constexpr const char* kModels_SNZB_02UL[] = { "SNZB-02UL" };

constexpr ::zhc::generic::ZclAttrRow kEweRows[] = {
    s::kEwRowComfortTMin, s::kEwRowComfortTMax, s::kEwRowComfortHMin, s::kEwRowComfortHMax, s::kEwRowUnits,
    s::kEwRowTempCal, s::kEwRowHumCal,
};
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows) / sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11
// remoteSensorData (sonoff.ts:4237): writePayload([item]) = 0x601E elements [01 01 00 03, L, count, items], L = 1 + the items'
// bytes; buildItem = [type, sensor id 0, state, value length, value little endian]. Temperature is type 0 (INT16 x100),
// humidity type 1 (UINT16 x100), pressure type 2 (INT32 x100), state 1 = enabled. Math.round(value * 100) must fit the
// Buffer write (writeInt16LE / writeUInt16LE / writeInt32LE throw RangeError); text and Bool are refused (house rule).
struct RemoteItem { std::uint8_t type, len; bool is_signed; };
constexpr RemoteItem kRemoteTemp{ 0, 2, true }, kRemoteHum{ 1, 2, false }, kRemotePress{ 2, 4, true };
bool number_of(const Value& v, double& d) {
    if (v.type == ValueType::Float) d = v.f;
    else if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
    else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
    else return false;
    return std::isfinite(d);
}
bool tz_remote_value(std::string_view, const Value& in, const TzConverter& self, const PreparedDefinition&, RuntimeContext& ctx,
                     std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* it = static_cast<const RemoteItem*>(self.user_config);
    double v = 0;
    if (!it || !number_of(in, v)) return false;
    char state[16];
    if (s::ew_kept_text(ctx, "remote_sensors_state", state, sizeof state) && !std::strcmp(state, "disable")) return state_only(n);
    const double scaled = std::floor(v * 100 + 0.5);   // Math.round
    const double bits = it->len * 8.0;
    const double lo = it->is_signed ? -std::ldexp(1.0, static_cast<int>(bits) - 1) : 0.0;
    const double hi = it->is_signed ? std::ldexp(1.0, static_cast<int>(bits) - 1) - 1 : std::ldexp(1.0, static_cast<int>(bits)) - 1;
    if (scaled < lo || scaled > hi) return false;
    const auto raw = static_cast<std::uint32_t>(static_cast<std::int64_t>(scaled));
    std::uint8_t el[6 + 4 + 4];
    const std::uint8_t head[] = { 0x01, 0x01, 0x00, 0x03, static_cast<std::uint8_t>(1 + 4 + it->len), 0x01, it->type, 0x00, 0x01, it->len };
    std::memcpy(el, head, sizeof head);
    for (std::uint8_t i = 0; i < it->len; ++i) el[sizeof head + i] = static_cast<std::uint8_t>(raw >> (8 * i));
    return s::ew_array_write(out, n, 0x601E, el, sizeof head + it->len);
}
// remote_sensors_state: "enable" only keeps the state; "disable" writes the three item types with state 0 and no value.
bool tz_remote_state(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                     std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    if (!std::strcmp(in.str, "enable")) return state_only(n);
    if (std::strcmp(in.str, "disable")) return false;
    const std::uint8_t el[] = { 0x01, 0x01, 0x00, 0x03, 0x0D, 0x03, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00 };
    return s::ew_array_write(out, n, 0x601E, el, sizeof el);
}
constexpr TzConverter remote_tz(const char* key, ToZigbeeFn fn, const RemoteItem* item) {
    return TzConverter{ .key = key, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, .command_id = 0x02, .fn = fn, .user_config = item };
}
constexpr TzConverter kTzRemoteState = remote_tz("remote_sensors_state", tz_remote_state, nullptr);
constexpr TzConverter kTzRemoteTemp = remote_tz("remote_temperature", tz_remote_value, &kRemoteTemp);
constexpr TzConverter kTzRemoteHum = remote_tz("remote_humidity", tz_remote_value, &kRemoteHum);
constexpr TzConverter kTzRemotePress = remote_tz("remote_pressure", tz_remote_value, &kRemotePress);

// periodic_weather_updates (SET "enable"): longitude 0x5016 = 114057900 and latitude 0x5017 = 22543100 (INT32 micro degrees),
// one Write Attributes of both.
bool tz_coordinates(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str || std::strcmp(in.str, "enable") || out.size() < 17) return false;
    static constexpr std::uint8_t kFrame[] = { 0x10, 0x00, 0x02, 0x16, 0x50, 0x2B, 0xAC, 0x62, 0xCC, 0x06,
                                               0x17, 0x50, 0x2B, 0xFC, 0xFA, 0x57, 0x01 };
    std::memcpy(out.data(), kFrame, sizeof kFrame);
    n = sizeof kFrame;
    return true;
}
// weather: the reply command 0x14 [0x00, 0x01, value] (manufacturer 0x1286, no default response) sent to the device.
constexpr const char* kWeather[] = { "sunny", "partly_cloudy", "overcast", "rain", "snow", "windy" };
int weather_index(const char* w) {
    for (std::size_t i = 0; w && i < sizeof(kWeather) / sizeof(kWeather[0]); ++i)
        if (!std::strcmp(w, kWeather[i])) return static_cast<int>(i);
    return -1;
}
bool tz_weather(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const int w = in.type == ValueType::StringRef ? weather_index(in.str) : -1;
    if (w < 0) return false;
    const std::uint8_t body[] = { 0x00, 0x01, static_cast<std::uint8_t>(w) };
    return s::ewelink_cmd_frame(out, n, 0x14, body, sizeof body, false, s::kCoolkitManufacturerCode);
}
constexpr TzConverter kTzCoordinates = remote_tz("periodic_weather_updates", tz_coordinates, nullptr);
constexpr TzConverter kTzWeather = remote_tz("weather", tz_weather, nullptr);
// The device asks (command 0x14, 9 bytes, type 0): answered with [type, 0x01, the chosen weather, else 0] and its TSN, in the
// opposite direction (getCurrentWeatherInfo02UL, sonoff.ts:4395-4455). Nothing is published.
bool fz_weather_request(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    if (msg.command_id != 0x14 || msg.raw_body.size() != 9 || msg.raw_body[0] != 0x00 || !ctx.configure_cmd) return false;
    char kept[24];
    const int w = s::ew_kept_text(ctx, "weather", kept, sizeof kept) ? weather_index(kept) : -1;
    const std::uint8_t body[] = { 0x00, 0x01, static_cast<std::uint8_t>(w < 0 ? 0 : w) };
    const std::uint8_t flags = static_cast<std::uint8_t>(kStepFlagDisableDefaultResponse | kStepFlagReplyTsn |
                                                         (msg.direction == Direction::ClientToServer ? kStepFlagServerToClient : 0));
    // Handled (like the SWV genTime answer): the frame is not left to the unhandled-frame hook, though no key is published.
    return ctx.configure_cmd(ctx.device_index, msg.src_endpoint, 0xFC11, 0x14, body, sizeof body, flags, s::kCoolkitManufacturerCode,
                             msg.transaction_sequence);
}
constexpr FzConverter weather_request_fz(Direction dir) {
    return FzConverter{ .family = FrameFamily::Zcl, .cluster = "manuSpecificWoolley", .type_mask = type_bit(MessageType::Command),
                        .command_id = 0x14, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
                        .frame_flags_value = 0, .direction = dir, .fn = { .zcl_fn = fz_weather_request }, .user_config = nullptr };
}
constexpr FzConverter kFzWeatherRequest = weather_request_fz(Direction::ServerToClient);
constexpr FzConverter kFzWeatherRequestC = weather_request_fz(Direction::ClientToServer);

const FzConverter* const kFz_SNZB_02UL[] = {
    &s::kFzEwBatteryPct, &::zhc::generic::kFzTemperature, &::zhc::generic::kFzHumidity,
    &s::kFzEwDewTemperature, &s::kFzEwDewHumidity, &kFzEwe, &kFzWeatherRequest, &kFzWeatherRequestC,
};
const TzConverter* const kTz_SNZB_02UL[] = {
    &s::kTzEwComfortTMin, &s::kTzEwComfortTMax, &s::kTzEwUnits, &s::kTzEwComfortHMin, &s::kTzEwComfortHMax,
    &s::kTzEwTempCal, &s::kTzEwHumCal,
    &kTzRemoteState, &kTzRemoteTemp, &kTzRemoteHum, &kTzRemotePress, &kTzCoordinates, &kTzWeather,
};
constexpr const char* kRemoteStates[] = { "enable", "disable" };
constexpr const char* kEnableOnly[] = { "enable" };
constexpr Expose kExposes_SNZB_02UL[] = {
    s::kEwBatteryExpose, s::kEwTemperatureExpose, s::kEwHumidityExpose, s::kEwDewPointExpose, s::kEwVpdExpose,
    s::ew_setting("comfort_temperature_min", "°C",
                  "Minimum temperature that is considered comfortable. The device will display a snowflake icon❄ when the "
                  "temperature is lower than this value." ZHC_EW_WAKE_BACK, 0, 50),
    s::ew_setting("comfort_temperature_max", "°C",
                  "Maximum temperature that is considered comfortable. The device will display a flame icon\U0001F525 when the "
                  "temperature is higher than this value." ZHC_EW_WAKE_BACK, 0, 50),
    s::kEwUnitsExpose,
    s::ew_setting("comfort_humidity_min", "%",
                  "Minimum humidity that is considered comfortable. The device will display an empty droplet icon\U0001F4A7 when "
                  "the humidity is lower than this value." ZHC_EW_WAKE_BACK, 5, 95),
    s::ew_setting("comfort_humidity_max", "%",
                  "Maximum humidity that is considered comfortable. The device will display a half‑filled droplet "
                  "icon\U0001F4A7 when the humidity is higher than this value." ZHC_EW_WAKE_BACK, 5, 95),
    s::ew_setting("temperature_calibration", "°C",
                  "Calibrated temperature target value (supports 0.1°C step)." ZHC_EW_WAKE_BACK, -50, 50),
    s::ew_setting("humidity_calibration", "%",
                  "Calibrated relative humidity target value (supports 0.1% step)." ZHC_EW_WAKE_BACK, -50, 50),
    {"remote_sensors_state", ExposeType::Enum, Access::StateSet, nullptr,
     "The remote temperature\u2011humidity source shares the same display area with the date. When the remote "
     "temperature\u2011humidity source is enabled, the date will no longer be shown." ZHC_EW_WAKE_BACK,
     kRemoteStates, sizeof(kRemoteStates) / sizeof(kRemoteStates[0]), ExposeCategory::Config},
    s::ew_setting("remote_temperature", "°C",
                  "Remote temperature value displayed on the E-ink screen." ZHC_EW_WAKE_BACK, -20, 60),
    {"remote_humidity", ExposeType::Numeric, Access::StateSet, "%",
     "Remote humidity value displayed on the E-ink screen." ZHC_EW_WAKE_BACK, nullptr, 0, ExposeCategory::Config, 5, 95, 0},
    s::ew_setting("remote_pressure", "hPa",
                  "Remote atmospheric pressure value displayed on the E-ink screen." ZHC_EW_WAKE_BACK, 700, 1100),
    {"periodic_weather_updates", ExposeType::Enum, Access::Set, nullptr,
     "Enable weather updates every 4 hours. Note: This feature does not fetch weather data. A Blueprint or custom external "
     "converter is required to provide weather information. After enabling, press the device button to save the setting.",
     kEnableOnly, 1, ExposeCategory::Config},
    {"weather", ExposeType::Enum, Access::StateSet, nullptr,
     "Manually select a weather icon to display on the E-Ink screen. The display updates immediately if the device is awake. "
     "Otherwise, the selected weather will be saved and applied at the next weather update (if Weather Updates is enabled).",
     kWeather, sizeof(kWeather) / sizeof(kWeather[0]), ExposeCategory::Config},
};
// m.battery / temperature / humidity / genPollCtrl binds, then the definition's own configure's genOnOff.
constexpr BindingSpec kBindings_SNZB_02UL[] = { {1, 0x0001}, {1, 0x0402}, {1, 0x0405}, {1, 0x0020}, {1, 0x0006} };
constexpr ReportingSpec kReports_SNZB_02UL[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0x0402, 0x0000, 0x29, 5, 1800, 20, 0},
    {1, 0x0405, 0x0000, 0x21, 5, 1800, 100, 0},
};
constexpr ConfigStep kSteps_SNZB_02UL[] = {
    s::kEwReadPctStep, s::kEwReadTempStep, s::kEwReadHumStep,
    s::ew_read<0x0004, 0x0003, 0x0007, 0x0005>(), s::ew_read<0x0006, 0x2003, 0x2004>(),
};
}  // namespace
extern const PreparedDefinition kDef_SNZB_02UL{
    .zigbee_models=kModels_SNZB_02UL, .zigbee_models_count=sizeof(kModels_SNZB_02UL)/sizeof(kModels_SNZB_02UL[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-02UL", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_SNZB_02UL, .exposes_count=sizeof(kExposes_SNZB_02UL)/sizeof(kExposes_SNZB_02UL[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_02UL, .from_zigbee_count=sizeof(kFz_SNZB_02UL)/sizeof(kFz_SNZB_02UL[0]),
    .to_zigbee=kTz_SNZB_02UL, .to_zigbee_count=sizeof(kTz_SNZB_02UL)/sizeof(kTz_SNZB_02UL[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SNZB_02UL, .bindings_count=sizeof(kBindings_SNZB_02UL)/sizeof(kBindings_SNZB_02UL[0]),
    .reports=kReports_SNZB_02UL, .reports_count=sizeof(kReports_SNZB_02UL)/sizeof(kReports_SNZB_02UL[0]),
    .config_steps=kSteps_SNZB_02UL, .config_steps_count=sizeof(kSteps_SNZB_02UL)/sizeof(kSteps_SNZB_02UL[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};
}  // namespace zhc::devices::sonoff
