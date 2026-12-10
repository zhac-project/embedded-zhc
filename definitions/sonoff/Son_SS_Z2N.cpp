// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SS-Z2N soil temperature & moisture sensor (zigbeeModel SS-Z2N),
// new in z2m v26.126.0..v26.133.0; SONOFF/MiBoxer parity round (2026-12-10) completes it.
//   * m.battery (percentage only, reported {1620 s, 1740 s, 2 %} and read), m.temperature
//     (120 s .. 1 h, 1 C), m.soilMoisture (120 s .. 1 h, 3 %), the genPollCtrl bind;
//   * customClusterEwelink 0xFC11 (no manufacturer code, named
//     manuSpecificWoolley here): temperature/humidity calibration (shared table in
//     ewelink.hpp, int16 x100, steps of 0.1), measure_interval (u16 enum), comfort temperature
//     (int16 x100) / humidity (u16 x100) min/max, frost_protection_temperature (int16 x100),
//     the three threshold enables (u8, ON/OFF -> Bool), the last-hour max/min/average
//     temperature and humidity (x100, read-only), every one of them read at configure;
//   * temperature_status / humidity_status (Low / Normal / High against the comfort limits) and
//     frost_risk_status (Risk / Normal against frost_protection_temperature): derived on every
//     temperature / soil moisture report from the kept limits (sonoff.ts:9036-9115, 14571-14679);
//   * the comfort writes refuse an inverted pair (min >= the kept max, max <= the kept min);
//   * refresh_measurements: command 0x00 on 0xFC11, no payload.
// Not ported: z2m also republishes the derived status right after a limit write (convertSet returns it with the
// value). A hub write cannot publish a second key, so the status follows at the next report.
// z2m-source: sonoff.ts #SS-Z2N
#include "definitions/_generic/_shared.hpp"
#include "definitions/sonoff/ewelink.hpp"
#include "zhc/runtime/dispatch.hpp"   // RuntimeContext::state_text

namespace zhc::devices::sonoff {
namespace {
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::kZclAttrFlagBool;

constexpr ZclWriteLookup kIntervalLut[] = {
    {"2_min", 0}, {"5_min", 1}, {"15_min", 2}, {"30_min", 3}, {"1_hour", 4}, {"2_hours", 5},
};
constexpr ZclWriteLookup kOnOffLut[] = { {"OFF", 0}, {"ON", 1} };
namespace s = ::zhc::sonoff;
constexpr ::zhc::generic::ZclAttrRow kEweRows[] = {
    s::kEwRowTempCal,
    s::kEwRowHumCal,
    { 0x202D, "measure_interval", 1, kIntervalLut, sizeof(kIntervalLut)/sizeof(kIntervalLut[0]) },
    s::kEwRowComfortTMin,
    s::kEwRowComfortTMax,
    s::kEwRowComfortHMin,
    s::kEwRowComfortHMax,
    { 0x6002, "frost_protection_temperature", 100 },
    { 0x202A, "temperature_threshold_enable", 1, nullptr, 0, kZclAttrFlagBool },
    { 0x202B, "humidity_threshold_enable", 1, nullptr, 0, kZclAttrFlagBool },
    { 0x202C, "frost_threshold_enable", 1, nullptr, 0, kZclAttrFlagBool },
    { 0x2008, "temperature_max_in_hour", 100 },
    { 0x2009, "temperature_min_in_hour", 100 },
    { 0x200A, "temperature_aver_in_hour", 100 },
    { 0x200B, "humidity_max_in_hour", 100 },
    { 0x200C, "humidity_min_in_hour", 100 },
    { 0x200D, "humidity_aver_in_hour", 100 },
};
constexpr ::zhc::generic::ZclAttrMap kEweMap{ kEweRows, sizeof(kEweRows)/sizeof(kEweRows[0]) };
constexpr FzConverter kFzEwe = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kEweMap);   // 0xFC11

constexpr ZclWriteSpec kIntervalSpec{ "measure_interval", 0x202D, 0x21, 0, kIntervalLut, sizeof(kIntervalLut)/sizeof(kIntervalLut[0]) };
constexpr ZclWriteSpec kFrostSpec{ "frost_protection_temperature", 0x6002, 0x29, 0, nullptr, 0, 0, 100 };
constexpr ZclWriteSpec kTempThrSpec{"temperature_threshold_enable", 0x202A, 0x20, 0, kOnOffLut, sizeof(kOnOffLut)/sizeof(kOnOffLut[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr ZclWriteSpec kHumThrSpec{"humidity_threshold_enable", 0x202B, 0x20, 0, kOnOffLut, sizeof(kOnOffLut)/sizeof(kOnOffLut[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr ZclWriteSpec kFrostThrSpec{"frost_threshold_enable", 0x202C, 0x20, 0, kOnOffLut, sizeof(kOnOffLut)/sizeof(kOnOffLut[0]), ::zhc::generic::kZclWriteBinary | ::zhc::generic::kZclWriteOnSecond};
constexpr TzConverter kTzInterval = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kIntervalSpec);
constexpr TzConverter kTzFrost = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kFrostSpec);
constexpr TzConverter kTzTempThr = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kTempThrSpec);
constexpr TzConverter kTzHumThr = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kHumThrSpec);
constexpr TzConverter kTzFrostThr = ::zhc::generic::zcl_write_tz("manuSpecificWoolley", 0xFC11, &kFrostThrSpec);

// ssZ2nThresholdConvertSet (sonoff.ts:9048): utils.assertNumber(value), then the write is refused when it would invert the
// pair (min >= the kept max, max <= the kept min; the hub's kept state is z2m's meta.state), else Math.round(value * 100).
struct Threshold { const ZclWriteSpec* spec; const char* pair; bool is_min; };
constexpr Threshold kThTMin{ &s::kEwSpecComfortTMin, "comfort_temperature_max", true };
constexpr Threshold kThTMax{ &s::kEwSpecComfortTMax, "comfort_temperature_min", false };
constexpr Threshold kThHMin{ &s::kEwSpecComfortHMin, "comfort_humidity_max", true };
constexpr Threshold kThHMax{ &s::kEwSpecComfortHMax, "comfort_humidity_min", false };
bool tz_threshold(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition& def,
                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* t = static_cast<const Threshold*>(self.user_config);
    double v = 0;
    if (!t) return false;
    if (in.type == ValueType::Float)     v = in.f;
    else if (in.type == ValueType::Uint) v = static_cast<double>(in.u);
    else if (in.type == ValueType::Int)  v = static_cast<double>(in.i);
    else return false;
    double pair = 0;
    if (s::ew_kept_number(ctx, t->pair, pair) && (t->is_min ? v >= pair : v <= pair)) return false;
    TzConverter write = self;
    write.user_config = t->spec;
    return ::zhc::generic::tz_zcl_write_attr(key, in, write, def, ctx, out, n);
}
constexpr TzConverter threshold_tz(const char* key, const Threshold* t) {
    return TzConverter{ .key = key, .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11, .command_id = 0x02,
                        .fn = tz_threshold, .user_config = t };
}
constexpr TzConverter kTzComfortTMin = threshold_tz("comfort_temperature_min", &kThTMin);
constexpr TzConverter kTzComfortTMax = threshold_tz("comfort_temperature_max", &kThTMax);
constexpr TzConverter kTzComfortHMin = threshold_tz("comfort_humidity_min", &kThHMin);
constexpr TzConverter kTzComfortHMax = threshold_tz("comfort_humidity_max", &kThHMax);

// Derived status keys (sonoff.ts:9036 ssZ2nClassifyStatus / :9095 ssZ2nClassifyFrostRisk, the fzConverts at :14571-14679):
// on every temperature report value = measuredValue / 100 is classified against the kept comfort limits (equal to a limit is
// Normal) and the kept frost threshold; on every soil moisture report against the kept humidity limits. A limit that is
// missing, or no number, gives no status for it.
bool measured(const DecodedMessage& msg, double& value) {
    const Value* v = msg.payload.find("0");
    if (!v) return false;
    if (v->type == ValueType::Uint)     value = static_cast<double>(v->u) / 100.0;
    else if (v->type == ValueType::Int) value = static_cast<double>(v->i) / 100.0;
    else return false;
    return true;
}
bool put_word(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, const char* word) {
    Value v{}; v.type = ValueType::StringRef; v.str = word;
    return out.put(key, v);
}
const char* classify(double value, double min, double max) { return value < min ? "Low" : value > max ? "High" : "Normal"; }
bool fz_temperature_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double value = 0, min = 0, max = 0, frost = 0;
    if (!measured(msg, value)) return false;
    bool any = false;
    if (s::ew_kept_number(ctx, "comfort_temperature_min", min) && s::ew_kept_number(ctx, "comfort_temperature_max", max))
        any |= put_word(out, "temperature_status", classify(value, min, max));
    if (s::ew_kept_number(ctx, "frost_protection_temperature", frost))
        any |= put_word(out, "frost_risk_status", value < frost ? "Risk" : "Normal");
    return any;
}
bool fz_humidity_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    double value = 0, min = 0, max = 0;
    if (!measured(msg, value) || !s::ew_kept_number(ctx, "comfort_humidity_min", min) || !s::ew_kept_number(ctx, "comfort_humidity_max", max)) return false;
    return put_word(out, "humidity_status", classify(value, min, max));
}
constexpr FzConverter kFzTemperatureStatus = s::ewelink_zcl_fz("msTemperatureMeasurement", fz_temperature_status);
constexpr FzConverter kFzHumidityStatus = s::ewelink_zcl_fz("msSoilMoisture", fz_humidity_status);

// sonoffExtend.ssZ2nRefreshMeasurements: cluster command 0x00, empty payload.
bool tz_refresh_measurements(std::string_view key, const Value&, const TzConverter&, const PreparedDefinition&,
                             RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (key != "refresh_measurements" || out.size() < 3) return false;
    out[0] = 0x11;   // cluster-specific, client -> server, no default response
    out[1] = 0x00;   // tsn placeholder
    out[2] = 0x00;   // refreshMeasurements
    n = 3;
    return true;
}
constexpr TzConverter kTzRefresh{
    .key = "refresh_measurements", .cluster = "manuSpecificWoolley", .cluster_id = 0xFC11,
    .command_id = 0x00, .fn = tz_refresh_measurements, .user_config = nullptr,
};

const FzConverter* const kFz_SS_Z2N[] = {
    &s::kFzEwBatteryPct,
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzSoilMoisture,
    &kFzTemperatureStatus,
    &kFzHumidityStatus,
    &kFzEwe,
};
const TzConverter* const kTz_SS_Z2N[] = {
    &kTzRefresh,
    &s::kTzEwTempCal,
    &s::kTzEwHumCal,
    &kTzInterval,
    &kTzComfortTMin,
    &kTzComfortTMax,
    &kTzComfortHMin,
    &kTzComfortHMax,
    &kTzFrost,
    &kTzTempThr,
    &kTzHumThr,
    &kTzFrostThr,
};
constexpr const char* kModels_SS_Z2N[] = { "SS-Z2N" };
constexpr const char* kRefreshOpts[] = { "refresh" };
constexpr const char* kLowNormalHigh[] = { "Low", "Normal", "High" };
constexpr const char* kRiskNormal[] = { "Risk", "Normal" };
constexpr const char* kIntervalOpts[] = { "2_min", "5_min", "15_min", "30_min", "1_hour", "2_hours" };
constexpr Expose kExposes_SS_Z2N[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"temperature", ExposeType::Numeric, Access::State, "\xC2\xB0""C", nullptr, nullptr, 0, ExposeCategory::State, -20, 60, 0},
    {"soil_moisture", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"refresh_measurements", ExposeType::Enum, Access::Set, nullptr,
     "Take new soil temperature and moisture measurements; the device reports them once done.",
     kRefreshOpts, sizeof(kRefreshOpts)/sizeof(kRefreshOpts[0])},
    s::ew_setting("temperature_calibration", "\xC2\xB0""C", "Offset to add/subtract to the reported temperature.", -10, 10),
    {"humidity_calibration", ExposeType::Numeric, Access::StateSet, "%",
     "Offset added to or subtracted from the reported soil moisture value.", nullptr, 0, ExposeCategory::Config, -100, 100, 1},
    {"measure_interval", ExposeType::Enum, Access::StateSet, nullptr,
     "Set the interval for scheduled measurements and reports. Default: 5 minutes.",
     kIntervalOpts, sizeof(kIntervalOpts)/sizeof(kIntervalOpts[0]), ExposeCategory::Config},
    {"comfort_temperature_min", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C",
     "Soil temperature below this value is classified as low. Default: 8 \xC2\xB0""C.", nullptr, 0,
     ExposeCategory::Config, -20, 60, 1},
    {"comfort_temperature_max", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C",
     "Soil temperature above this value is classified as high. Default: 32 \xC2\xB0""C.", nullptr, 0,
     ExposeCategory::Config, -20, 60, 1},
    {"temperature_status", ExposeType::Enum, Access::State, nullptr,
     "Current soil temperature status based on the configured temperature thresholds.",
     kLowNormalHigh, sizeof(kLowNormalHigh)/sizeof(kLowNormalHigh[0])},
    {"comfort_humidity_min", ExposeType::Numeric, Access::StateSet, "%",
     "Soil moisture below this value is classified as low. Default: 15%.", nullptr, 0, ExposeCategory::Config, 1, 99, 1},
    {"comfort_humidity_max", ExposeType::Numeric, Access::StateSet, "%",
     "Soil moisture above this value is classified as high. Default: 30%.", nullptr, 0, ExposeCategory::Config, 1, 99, 1},
    {"humidity_status", ExposeType::Enum, Access::State, nullptr,
     "Current soil moisture status based on the configured moisture thresholds.",
     kLowNormalHigh, sizeof(kLowNormalHigh)/sizeof(kLowNormalHigh[0])},
    {"frost_protection_temperature", ExposeType::Numeric, Access::StateSet, "\xC2\xB0""C",
     "Soil temperature below this value indicates a risk of frost. Default: 5 \xC2\xB0""C.", nullptr, 0,
     ExposeCategory::Config, -10, 20, 1},
    {"frost_risk_status", ExposeType::Enum, Access::State, nullptr,
     "Current frost risk status based on the configured frost risk temperature threshold.",
     kRiskNormal, sizeof(kRiskNormal)/sizeof(kRiskNormal[0])},
    {"temperature_threshold_enable", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables/disables the temperature threshold alarm (wake the device first).", nullptr, 0, ExposeCategory::Config},
    {"humidity_threshold_enable", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables/disables the humidity threshold alarm (wake the device first).", nullptr, 0, ExposeCategory::Config},
    {"frost_threshold_enable", ExposeType::Binary, Access::StateSet, nullptr,
     "Enables/disables the frost protection threshold alarm (wake the device first).", nullptr, 0, ExposeCategory::Config},
    {"temperature_max_in_hour", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Maximum temperature recorded in the last hour", nullptr, 0},
    {"temperature_min_in_hour", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Minimum temperature recorded in the last hour", nullptr, 0},
    {"temperature_aver_in_hour", ExposeType::Numeric, Access::State, "\xC2\xB0""C", "Average temperature recorded in the last hour", nullptr, 0},
    {"humidity_max_in_hour", ExposeType::Numeric, Access::State, "%", "Maximum humidity recorded in the last hour", nullptr, 0},
    {"humidity_min_in_hour", ExposeType::Numeric, Access::State, "%", "Minimum humidity recorded in the last hour", nullptr, 0},
    {"humidity_aver_in_hour", ExposeType::Numeric, Access::State, "%", "Average humidity recorded in the last hour", nullptr, 0},
};
constexpr BindingSpec kBindings_SS_Z2N[] = {
    {1, 0x0001},
    {1, 0x0402},
    {1, 0x0408},
    {1, 0x0020},
};
// m.battery({percentageReportingConfig: {1620, 1740, 2}}) from the firmware spec, then temperature and soil moisture.
constexpr ReportingSpec kReports_SS_Z2N[] = {
    {1, 0x0001, 0x0021, 0x20, 1620, 1740, 2, 0},
    {1, 0x0402, 0x0000, 0x29, 120, 3600, 100, 0},
    {1, 0x0408, 0x0000, 0x21, 120, 3600, 300, 0},
};
// Every GET attribute is read at configure (setupConfigureForReporting), the 0xFC11 ones four at a time.
constexpr ConfigStep kSteps_SS_Z2N[] = {
    s::kEwReadPctStep, s::kEwReadTempStep, s::kEwReadSoilStep,
    s::ew_read<0x2003, 0x2004, 0x202D, 0x0004>(), s::ew_read<0x0003, 0x0005, 0x0006, 0x6002>(),
    s::ew_read<0x202A, 0x202B, 0x202C, 0x2008>(), s::ew_read<0x2009, 0x200A, 0x200B, 0x200C>(), s::ew_read<0x200D>(),
};
}  // namespace

extern const PreparedDefinition kDef_SS_Z2N{
    .zigbee_models=kModels_SS_Z2N, .zigbee_models_count=sizeof(kModels_SS_Z2N)/sizeof(kModels_SS_Z2N[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SS-Z2N", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExposes_SS_Z2N, .exposes_count=sizeof(kExposes_SS_Z2N)/sizeof(kExposes_SS_Z2N[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SS_Z2N, .from_zigbee_count=sizeof(kFz_SS_Z2N)/sizeof(kFz_SS_Z2N[0]),
    .to_zigbee=kTz_SS_Z2N, .to_zigbee_count=sizeof(kTz_SS_Z2N)/sizeof(kTz_SS_Z2N[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SS_Z2N, .bindings_count=sizeof(kBindings_SS_Z2N)/sizeof(kBindings_SS_Z2N[0]),
    .reports=kReports_SS_Z2N, .reports_count=sizeof(kReports_SS_Z2N)/sizeof(kReports_SS_Z2N[0]),
    .config_steps=kSteps_SS_Z2N, .config_steps_count=sizeof(kSteps_SS_Z2N)/sizeof(kSteps_SS_Z2N[0]),
    .power_source_override=3,   // ZCL Basic 0x0007 = Battery (z2m m.battery() / device.powerSource = "Battery")
};

}  // namespace zhc::devices::sonoff
