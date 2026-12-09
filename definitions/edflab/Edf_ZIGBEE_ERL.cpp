// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: EDFLab ZIGBEE_ERL, Linky meter TIC interface (new vendor in z2m
// v26.126.0..v26.133.0). Partial port.
// Ported: m.onOff (no power-on behaviour) and every plain numeric attribute,
// published raw as upstream (m.numeric without scale, STATE_GET, no reporting):
//   seMeterIdentification 0x0B01  meter type / data quality ids, available power,
//                                 power threshold (VA)
//   seMetering 0x0702             summations delivered / received, tiers 1..6 (Wh),
//                                 reactive Q1..Q4 (varh), instantaneous demand and
//                                 current / previous day max demands (W), status,
//                                 tier / mode / disconnect-reason enums
//   haElectricalMeasurement       measurement type, total and per-phase (A/B/C)
//                                 active / apparent power, rms current / voltage
//   genTime 0x000A                time_status, time_zone, dst_shift (s)
// The dailySchedule cluster (0x070D) has no name in zhc/cluster_names.hpp; since D1 an unnamed frame reaches only
// converters whose cluster id it carries, so its tier labels no longer land in the seMetering rows (the gated()
// wrapper that kept them off is gone, W6-T3: it also dropped manufacturer-specific frames of the own cluster).
// W6-T7b: + the text attributes (pod, company_name, serial numbers, meter_model, tariff / tier / aux-switch labels:
// NULs dropped, trailing blanks trimmed), the ZCL timestamps (number + `_text` "YYYY-MM-DD HH:MM:SS" in the hub's
// local time, "not_set" for 0 / 0xFFFFFFFF), extended_status (hex text) — the shared text decoders
// (_generic/text_attrs.hpp), never lookup tables; the dailySchedule numerics and peakPeriodStatus (day colours,
// peak notice, on-peak from linkyPeakPeriodStatus bits); dailySchedule (0x070D) is in kVendorClusters.
// Not ported: writeTimeDailyUtc (genTime poll); the commands (profile, snapshot, sampled data, schedule, day
// profile, messages) and their multi-frame reassembly — composite requests / responses (deferred); identify (hub).
// z2m-source: edflab.ts #ZIGBEE_ERL.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/text_attrs.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::edflab {
namespace {

namespace g = ::zhc::generic;

constexpr g::ZclAttrRow kIdentRows[] = {
    { 0x0001, "meter_type_id" },
    { 0x0004, "data_quality_id" },
    { 0x000D, "available_power" },
    { 0x000E, "power_threshold" },
};
constexpr g::ZclAttrMap kIdentMap{ kIdentRows, sizeof(kIdentRows)/sizeof(kIdentRows[0]) };
constexpr FzConverter kFzIdent = g::zcl_attr_fz("haMeterIdentification", &kIdentMap);

constexpr g::ZclAttrRow kMeteringRows[] = {
    { 0x0000, "current_summ_delivered" },
    { 0x0001, "current_summ_received" },
    { 0x0020, "active_register_tier_delivered" },
    { 0x0023, "number_of_tiers_in_use" },
    { 0x0100, "current_tier1_summ_delivered" },
    { 0x0102, "current_tier2_summ_delivered" },
    { 0x0104, "current_tier3_summ_delivered" },
    { 0x0106, "current_tier4_summ_delivered" },
    { 0x0108, "current_tier5_summ_delivered" },
    { 0x010A, "current_tier6_summ_delivered" },
    { 0x0200, "status" },
    { 0x0208, "service_disconnect_reason" },
    { 0x0209, "linky_mode_of_operation" },
    { 0x0400, "instantaneous_demand" },
    { 0x045D, "current_day_max_demand_delivered" },
    { 0x045F, "current_day_max_demand_received" },
    { 0x0461, "previous_day_max_demand_delivered" },
    { 0x0463, "previous_day_max_demand_received" },
    { 0x0D05, "current_reactive_summation_q1" },
    { 0x0D06, "current_reactive_summation_q2" },
    { 0x0D07, "current_reactive_summation_q3" },
    { 0x0D08, "current_reactive_summation_q4" },
};
constexpr g::ZclAttrMap kMeteringMap{ kMeteringRows, sizeof(kMeteringRows)/sizeof(kMeteringRows[0]) };
constexpr FzConverter kFzMetering = g::zcl_attr_fz("seMetering", &kMeteringMap);

constexpr g::ZclAttrRow kElectricalRows[] = {
    { 0x0000, "measurement_type" },
    { 0x0304, "total_active_power" },
    { 0x0306, "total_apparent_power" },
    { 0x050B, "active_power" },
    { 0x050F, "apparent_power" },
    { 0x0508, "rms_current" },
    { 0x0505, "rms_voltage" },
    { 0x090B, "active_power_ph_b" },
    { 0x090F, "apparent_power_ph_b" },
    { 0x0908, "rms_current_ph_b" },
    { 0x0905, "rms_voltage_ph_b" },
    { 0x0A0B, "active_power_ph_c" },
    { 0x0A0F, "apparent_power_ph_c" },
    { 0x0A08, "rms_current_ph_c" },
    { 0x0A05, "rms_voltage_ph_c" },
};
constexpr g::ZclAttrMap kElectricalMap{ kElectricalRows, sizeof(kElectricalRows)/sizeof(kElectricalRows[0]) };
constexpr FzConverter kFzElectrical = g::zcl_attr_fz("haElectricalMeasurement", &kElectricalMap);

constexpr g::ZclAttrRow kTimeRows[] = {
    { 0x0001, "time_status" },
    { 0x0002, "time_zone" },
    { 0x0005, "dst_shift" },
};
constexpr g::ZclAttrMap kTimeMap{ kTimeRows, sizeof(kTimeRows)/sizeof(kTimeRows[0]) };
constexpr FzConverter kFzTime = g::zcl_attr_fz("genTime", &kTimeMap);


// ── W6-T7b: text attributes, timestamps, dailySchedule ──
using g::TextAttr;
using g::TextAttrRow;
using g::TextAttrMap;
constexpr TextAttrRow kIdentText[] = {
    {0x000C, "pod", TextAttr::Chars}, {0x0000, "company_name", TextAttr::Chars}, {0x0006, "meter_model", TextAttr::Chars} };
constexpr TextAttrMap kIdentTextMap{kIdentText, sizeof(kIdentText) / sizeof(kIdentText[0])};
constexpr FzConverter kFzIdentText = g::text_attr_fz("haMeterIdentification", &kIdentTextMap);
constexpr TextAttrRow kMeteringText[] = {
    {0x0308, "meter_serial_number", TextAttr::Chars}, {0x0307, "site_id", TextAttr::Chars},
    {0x030E, "module_serial_number", TextAttr::Chars},
    {0x045E, "current_day_max_demand_delivered_time", TextAttr::ZclUtc, "current_day_max_demand_delivered_time_text"},
    {0x0460, "current_day_max_demand_received_time", TextAttr::ZclUtc, "current_day_max_demand_received_time_text"},
    {0x0462, "previous_day_max_demand_delivered_time", TextAttr::ZclUtc, "previous_day_max_demand_delivered_time_text"},
    {0x0464, "previous_day_max_demand_received_time", TextAttr::ZclUtc, "previous_day_max_demand_received_time_text"},
    {0x0204, "extended_status", TextAttr::Hex64} };
constexpr TextAttrMap kMeteringTextMap{kMeteringText, sizeof(kMeteringText) / sizeof(kMeteringText[0])};
constexpr FzConverter kFzMeteringText = g::text_attr_fz("seMetering", &kMeteringTextMap);
constexpr TextAttrRow kScheduleText[] = {
    {0x0106, "current_tariff_label", TextAttr::Chars}, {0x0102, "current_tier_label", TextAttr::Chars},
    {0x0104, "peak_start_time", TextAttr::ZclUtc, "peak_start_time_text"},
    {0x0105, "peak_end_time", TextAttr::ZclUtc, "peak_end_time_text"},
    {0x0000, "aux_switch1_label", TextAttr::Chars}, {0x0001, "aux_switch2_label", TextAttr::Chars},
    {0x0002, "aux_switch3_label", TextAttr::Chars}, {0x0003, "aux_switch4_label", TextAttr::Chars},
    {0x0004, "aux_switch5_label", TextAttr::Chars}, {0x0005, "aux_switch6_label", TextAttr::Chars},
    {0x0006, "aux_switch7_label", TextAttr::Chars}, {0x0007, "aux_switch8_label", TextAttr::Chars} };
constexpr TextAttrMap kScheduleTextMap{kScheduleText, sizeof(kScheduleText) / sizeof(kScheduleText[0])};
constexpr FzConverter kFzScheduleText = g::text_attr_fz("dailySchedule", &kScheduleTextMap);
constexpr g::ZclAttrRow kScheduleRows[] = {
    { 0x0101, "current_delivered_tier" }, { 0x0103, "linky_peak_period_status" },
    { 0x0100, "current_auxiliary_load_switch_state" } };
constexpr g::ZclAttrMap kScheduleMap{ kScheduleRows, sizeof(kScheduleRows)/sizeof(kScheduleRows[0]) };
constexpr FzConverter kFzSchedule = g::zcl_attr_fz("dailySchedule", &kScheduleMap);
constexpr TextAttrRow kTimeText[] = {
    {0x0000, "time", TextAttr::ZclUtc, "time_text"}, {0x0006, "standard_time", TextAttr::ZclUtc, "standard_time_text"},
    {0x0007, "local_time", TextAttr::ZclUtc, "local_time_text"}, {0x0008, "last_set_time", TextAttr::ZclUtc, "last_set_time_text"},
    {0x0009, "valid_until_time", TextAttr::ZclUtc, "valid_until_time_text"},
    {0x0003, "dst_start", TextAttr::ZclUtc, "dst_start_text"}, {0x0004, "dst_end", TextAttr::ZclUtc, "dst_end_text"} };
constexpr TextAttrMap kTimeTextMap{kTimeText, sizeof(kTimeText) / sizeof(kTimeText[0])};
constexpr FzConverter kFzTimeText = g::text_attr_fz("genTime", &kTimeTextMap);

// edflab peakPeriodStatus: linkyPeakPeriodStatus bits 0-1 / 2-3 / 4-5 / 6-7 -> the four words.
constexpr const char* kDayColors[] = { "not_used", "blue", "white", "red" };
constexpr const char* kPeakNotices[] = { "no_peak_planned", "peak_1_notice", "peak_2_notice", "peak_3_notice" };
constexpr const char* kOnPeak[] = { "off_peak", "peak_1_in_progress", "peak_2_in_progress", "peak_3_in_progress" };
bool fz_peak_status(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("259");   // 0x0103
    if (!v || v->type != ValueType::Uint) return false;
    const unsigned st = static_cast<unsigned>(v->u);
    auto word = [&](const char* key, const char* w) { Value o{}; o.type = ValueType::StringRef; o.str = w; return out.put(key, o); };
    bool any = word("current_day_color", kDayColors[st & 3]);
    any |= word("next_day_color", kDayColors[(st >> 2) & 3]);
    any |= word("peak_period_prior_notice", kPeakNotices[(st >> 4) & 3]);
    any |= word("on_peak", kOnPeak[(st >> 6) & 3]);
    return any;
}
constexpr FzConverter kFzPeakStatus{
    .family = FrameFamily::Zcl, .cluster = "dailySchedule",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_peak_status }, .user_config = nullptr,
};

const FzConverter* const kFz[] = {
    &g::kFzOnOff,
    &kFzIdent,
    &kFzMetering,
    &kFzElectrical,
    &kFzTime,
    &kFzIdentText, &kFzMeteringText, &kFzScheduleText, &kFzSchedule, &kFzPeakStatus, &kFzTimeText,
};
const TzConverter* const kTz[] = {
    &g::kTzOnOff,
};

constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"meter_type_id", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"data_quality_id", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"available_power", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"power_threshold", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"service_disconnect_reason", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"measurement_type", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"linky_mode_of_operation", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"active_register_tier_delivered", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"number_of_tiers_in_use", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_summ_received", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier1_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier2_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier3_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier4_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier5_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_tier6_summ_delivered", ExposeType::Numeric, Access::State, "Wh", nullptr, nullptr, 0},
    {"current_reactive_summation_q1", ExposeType::Numeric, Access::State, "varh", nullptr, nullptr, 0},
    {"current_reactive_summation_q2", ExposeType::Numeric, Access::State, "varh", nullptr, nullptr, 0},
    {"current_reactive_summation_q3", ExposeType::Numeric, Access::State, "varh", nullptr, nullptr, 0},
    {"current_reactive_summation_q4", ExposeType::Numeric, Access::State, "varh", nullptr, nullptr, 0},
    {"instantaneous_demand", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_day_max_demand_delivered", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_day_max_demand_received", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"previous_day_max_demand_delivered", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"previous_day_max_demand_received", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"total_active_power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"total_apparent_power", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"active_power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"apparent_power", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"rms_current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"rms_voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"active_power_ph_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"apparent_power_ph_b", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"rms_current_ph_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"rms_voltage_ph_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"active_power_ph_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"apparent_power_ph_c", ExposeType::Numeric, Access::State, "VA", nullptr, nullptr, 0},
    {"rms_current_ph_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"rms_voltage_ph_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"time_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"time_zone", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"dst_shift", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"pod", ExposeType::String, Access::State, nullptr, "Point of delivery identifier (PRM)", nullptr, 0},
    {"company_name", ExposeType::String, Access::State, nullptr, "Name of the energy supplier", nullptr, 0},
    {"meter_serial_number", ExposeType::String, Access::State, nullptr, "Meter serial number", nullptr, 0},
    {"site_id", ExposeType::String, Access::State, nullptr, "Site identifier", nullptr, 0},
    {"module_serial_number", ExposeType::String, Access::State, nullptr, "Module serial number", nullptr, 0},
    {"meter_model", ExposeType::String, Access::State, nullptr, "Meter model", nullptr, 0},
    {"current_tariff_label", ExposeType::String, Access::State, nullptr, "Name of the tariff plan", nullptr, 0},
    {"current_tier_label", ExposeType::String, Access::State, nullptr, "Name of the tariff register in use", nullptr, 0},
    {"current_delivered_tier", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"peak_start_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"peak_start_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"peak_end_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"peak_end_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"linky_peak_period_status", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_day_color", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"next_day_color", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"peak_period_prior_notice", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"on_peak", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_auxiliary_load_switch_state", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch1_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch2_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch3_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch4_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch5_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch6_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch7_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"aux_switch8_label", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_day_max_demand_delivered_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"current_day_max_demand_delivered_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"current_day_max_demand_received_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"current_day_max_demand_received_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"previous_day_max_demand_delivered_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"previous_day_max_demand_delivered_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"previous_day_max_demand_received_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"previous_day_max_demand_received_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"standard_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"standard_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"local_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"local_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"last_set_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"last_set_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"valid_until_time", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"valid_until_time_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"dst_start", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"dst_start_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"dst_end", ExposeType::Numeric, Access::State, "s", nullptr, nullptr, 0},
    {"dst_end_text", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
    {"extended_status", ExposeType::String, Access::State, nullptr, "Extended meter status flags, as hexadecimal", nullptr, 0},
};

constexpr const char* kM[] = { "ZIGBEE_ERL" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_bf90b87791e1;
}  // namespace

extern const PreparedDefinition kDef_ZIGBEE_ERL{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ZIGBEE_ERL", .vendor="EDFLab",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::edflab
