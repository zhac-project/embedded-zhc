// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lixee ZLinky_TIC.
// Lixee ZLinky — French ENEDIS Linky meter ↔ Zigbee bridge.
//
// W6-T7b manual merge with z2m v26.139.0 (every cluster the hand port decoded is still decoded; its rows now carry
// z2m's attribute ids and names): z2m's four converters as attribute rows —
//   lixee_metering (seMetering): summations / tiers 1..10 Wh -> kWh (/ 1000, 2 decimals: z2m's default
//     kWh_precision), siteId / meterSerialNumber as text;
//   fz.meter_identification (haMeterIdentification): software_revision, available_power, power_threshold;
//   lixee_ha_electrical_measurement: the 25 elements, raw, snake-cased herdsman names;
//   lixee_private_fz (liXeePrivate 0xFF66): the 40 elements, strings with NULs dropped and blanks collapsed (text
//     decoders, _generic/text_attrs.hpp), tariffPeriod also as current_price / active_register_tier_delivered,
//     activeEnergyOutD01..04 Wh -> kWh.
// Renamed to z2m's names (rules need them): tier1..4_summ_delivered -> current_tier1..4_summ_delivered,
// schedule_hphc -> schedule_h_p_h_c, avg_rms_voltage_period -> average_rms_voltage_meas_period. The hand port's
// rows on wrong ids are gone (z2m has no such keys): linky_mode (0x0008 is warnDIR3), active_register_tier (0x0020),
// and site_id / meter_serial_number swapped ids are fixed.
// W6-T7b5: relais_breakout and status_register_breakout (objects, published as z2m publishes them, not exposed).
// Deferred: z2m's current_summ_delivered fallback to
// tier1 + tier2 when the meter sends 0, the kWh_precision / linky_mode / tarif options and the measurement poll
// loop (z2m polls the attributes that do not report; the option-driven reporting setup), the expose named
// MOTDETAT (z2m publishes mot_d_etat for it).
// z2m-source: lixee.ts #ZLinky_TIC.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/text_attrs.hpp"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "zhc/runtime/json_text.hpp"

namespace zhc::devices::lixee {
namespace {
namespace g = ::zhc::generic;
using g::TextAttr;
using g::TextAttrRow;
using g::TextAttrMap;

constexpr const char* kModels_ZLinky_TIC[] = { "ZLinky_TIC" };

#define KWH(id, key) {id, key, 1000, nullptr, 0, 0, 2}
constexpr g::ZclAttrRow kMeterRows[] = {
    KWH(0x0000, "current_summ_delivered"), KWH(0x0001, "current_summ_received"),
    {0x0020, "active_register_tier_delivered"},
    KWH(0x0100, "current_tier1_summ_delivered"), KWH(0x0102, "current_tier2_summ_delivered"),
    KWH(0x0104, "current_tier3_summ_delivered"), KWH(0x0106, "current_tier4_summ_delivered"),
    KWH(0x0108, "current_tier5_summ_delivered"), KWH(0x010A, "current_tier6_summ_delivered"),
    KWH(0x010C, "current_tier7_summ_delivered"), KWH(0x010E, "current_tier8_summ_delivered"),
    KWH(0x0110, "current_tier9_summ_delivered"), KWH(0x0112, "current_tier10_summ_delivered") };
constexpr g::ZclAttrMap kMeterMap{kMeterRows, sizeof(kMeterRows) / sizeof(kMeterRows[0])};
constexpr FzConverter kFzMeter = g::zcl_attr_fz("seMetering", &kMeterMap);
constexpr TextAttrRow kMeterText[] = {
    {0x0307, "site_id", TextAttr::Chars}, {0x0308, "meter_serial_number", TextAttr::Chars} };
constexpr TextAttrMap kMeterTextMap{kMeterText, sizeof(kMeterText) / sizeof(kMeterText[0])};
constexpr FzConverter kFzMeterText = g::text_attr_fz("seMetering", &kMeterTextMap);

constexpr g::ZclAttrRow kIdentRows[] = { {0x000D, "available_power"}, {0x000E, "power_threshold"} };
constexpr g::ZclAttrMap kIdentMap{kIdentRows, sizeof(kIdentRows) / sizeof(kIdentRows[0])};
constexpr FzConverter kFzIdent = g::zcl_attr_fz("haMeterIdentification", &kIdentMap);
// softwareRevision is an octet string (herdsman); z2m publishes the Buffer as is — text here (z2m's expose says numeric).
constexpr TextAttrRow kIdentText[] = { {0x000A, "software_revision", TextAttr::Chars} };
constexpr TextAttrMap kIdentTextMap{kIdentText, sizeof(kIdentText) / sizeof(kIdentText[0])};
constexpr FzConverter kFzIdentText = g::text_attr_fz("haMeterIdentification", &kIdentTextMap);

constexpr g::ZclAttrRow kElecRows[] = {
    {0x0305, "total_reactive_power"}, {0x0306, "total_apparent_power"}, {0x0505, "rms_voltage"},
    {0x0508, "rms_current"}, {0x050A, "rms_current_max"}, {0x050B, "active_power"}, {0x050D, "active_power_max"},
    {0x050E, "reactive_power"}, {0x050F, "apparent_power"}, {0x0511, "average_rms_voltage_meas_period"},
    {0x0905, "rms_voltage_ph_b"}, {0x0908, "rms_current_ph_b"}, {0x090A, "rms_current_max_ph_b"},
    {0x090B, "active_power_ph_b"}, {0x090E, "reactive_power_ph_b"}, {0x090D, "active_power_max_ph_b"},
    {0x090F, "apparent_power_ph_b"}, {0x0911, "average_rms_voltage_measure_period_ph_b"},
    {0x0A05, "rms_voltage_ph_c"}, {0x0A08, "rms_current_ph_c"}, {0x0A0A, "rms_current_max_ph_c"},
    {0x0A0D, "active_power_max_ph_c"}, {0x0A0E, "reactive_power_ph_c"}, {0x0A0F, "apparent_power_ph_c"},
    {0x0A11, "average_rms_voltage_meas_period_ph_c"} };
constexpr g::ZclAttrMap kElecMap{kElecRows, sizeof(kElecRows) / sizeof(kElecRows[0])};
constexpr FzConverter kFzElec = g::zcl_attr_fz("haElectricalMeasurement", &kElecMap);

constexpr g::ZclAttrRow kPrivateRows[] = {
    {0x0002, "schedule_h_p_h_c"}, {0x0003, "presence_potential"}, {0x0004, "start_notice_e_j_p"},
    {0x0005, "warn_d_p_s"}, {0x0006, "warn_d_i_r1"}, {0x0007, "warn_d_i_r2"}, {0x0008, "warn_d_i_r3"},
    {0x0201, "current_index_tarif"},
    KWH(0x0203, "active_energy_out_d01"), KWH(0x0204, "active_energy_out_d02"),
    KWH(0x0205, "active_energy_out_d03"), KWH(0x0206, "active_energy_out_d04"),
    {0x0207, "injected_v_a"}, {0x0208, "injected_v_a_max_n"}, {0x0209, "injected_v_a_max_n1"},
    {0x0210, "injected_active_load_n"}, {0x0211, "injected_active_load_n1"}, {0x0212, "drawn_v_a_max_n1"},
    {0x0213, "drawn_v_a_max_n1_p2"}, {0x0214, "drawn_v_a_max_n1_p3"},
    {0x0218, "start_mobile_point1"}, {0x0219, "stop_mobile_point1"}, {0x0220, "start_mobile_point2"},
    {0x0221, "stop_mobile_point2"}, {0x0222, "start_mobile_point3"}, {0x0223, "stop_mobile_point3"},
    {0x0224, "relais"}, {0x0225, "days_number_current_calendar"}, {0x0226, "days_number_next_calendar"} };
#undef KWH
constexpr g::ZclAttrMap kPrivateMap{kPrivateRows, sizeof(kPrivateRows) / sizeof(kPrivateRows[0])};
constexpr FzConverter kFzPrivate = g::zcl_attr_fz("liXeePrivate", &kPrivateMap);
constexpr TextAttrRow kPrivateText[] = {
    {0x0000, "current_tarif", TextAttr::Words}, {0x0001, "tomorrow_color", TextAttr::Words},
    {0x0009, "mot_d_etat", TextAttr::Words},
    {0x0010, "tariff_period", TextAttr::Words}, {0x0010, "current_price", TextAttr::Words},
    {0x0010, "active_register_tier_delivered", TextAttr::Words},
    {0x0200, "current_price", TextAttr::Words}, {0x0202, "current_date", TextAttr::Words},
    {0x0215, "message1", TextAttr::Words}, {0x0216, "message2", TextAttr::Words},
    {0x0217, "status_register", TextAttr::Words},
    {0x0227, "days_profile_current_calendar", TextAttr::Words}, {0x0228, "days_profile_next_calendar", TextAttr::Words} };
constexpr TextAttrMap kPrivateTextMap{kPrivateText, sizeof(kPrivateText) / sizeof(kPrivateText[0])};
constexpr FzConverter kFzPrivateText = g::text_attr_fz("liXeePrivate", &kPrivateTextMap);

// lixee_private_fz breakouts. relais (UINT16): bit i -> relais<i+1>. statusRegister (OCTET_STR, NULs dropped, blanks
// collapsed and trimmed): Number(`0x${val}`) — not all hex digits gives NaN, which every bit test reads as 0; a huge
// value goes through ToUint32 (modulo 2^32 of the double, 0 for one too long to hold low bits).
std::uint32_t status_bits(std::span<const std::uint8_t> bytes) {
    char t[2 + 300];
    std::size_t n = 2;
    t[0] = '0'; t[1] = 'x';
    auto blank = [](std::uint8_t c) { return c == ' ' || (c >= '\t' && c <= '\r'); };
    for (std::uint8_t c : bytes) {
        if (c == 0) continue;
        if (blank(c)) { if (n == 2 || t[n - 1] == ' ') continue; c = ' '; }
        if (n + 1 >= sizeof t) return 0;
        t[n++] = static_cast<char>(c);
    }
    while (n > 2 && t[n - 1] == ' ') --n;
    t[n] = '\0';
    if (n == 2) return 0;
    for (std::size_t i = 2; i < n; ++i)
        if (!std::isxdigit(static_cast<unsigned char>(t[i]))) return 0;
    const double d = std::strtod(t, nullptr);
    if (!std::isfinite(d)) return 0;
    return static_cast<std::uint32_t>(std::fmod(d, 4294967296.0));
}
bool fz_breakouts(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    if (const Value* v = msg.payload.find("548"); v && v->type == ValueType::Uint) {   // 0x0224 relais
        static char buf[160];   // .bss
        int w = std::snprintf(buf, sizeof buf, "%c{", kJsonTextMark);
        for (int i = 0; i < 8 && w > 0; ++i)
            w += std::snprintf(buf + w, sizeof buf - static_cast<std::size_t>(w), "%s\"relais%d\":%u", i ? "," : "",
                               i + 1, static_cast<unsigned>((v->u >> i) & 1));
        if (w > 0 && static_cast<std::size_t>(w) + 2 <= sizeof buf) {
            buf[w++] = '}'; buf[w] = '\0';
            Value o{}; o.type = ValueType::StringRef; o.str = buf;
            any |= out.put("relais_breakout", o);
        }
    }
    if (const Value* v = msg.payload.find("535"); v && v->type == ValueType::BytesRef) {   // 0x0217 statusRegister
        const std::uint32_t x = status_bits(v->bytes);
        static constexpr const char* kCoupure[] = {"ferme", "surpuissance", "surtension", "delestage", "ordre_CPL_Euridis",
                                                   "surchauffe_surcourant", "surchauffe_simple", nullptr};
        static constexpr const char* kEuridis[] = {"desactivee", "activee sans securite", nullptr, "activee avec securite"};
        static constexpr const char* kCpl[] = {"nouveau_deverrouille", "nouveau_verrouille", "enregistre", nullptr};
        static constexpr const char* kTempo[] = {"UNDEF", "BLEU", "BLANC", "ROUGE"};
        static constexpr const char* kPointe[] = {"AUCUN", "PM1", "PM2", "PM3"};
        static char buf[640];   // .bss; the longest object is < 560 bytes
        int w = std::snprintf(buf, sizeof buf, "%c{\"contact_sec\":\"%s\"", kJsonTextMark, (x & 1) ? "ouvert" : "ferme");
        auto add = [&](const char* fmt, auto... a) {
            if (w > 0 && static_cast<std::size_t>(w) < sizeof buf) w += std::snprintf(buf + w, sizeof buf - std::size_t(w), fmt, a...);
        };
        if (const char* c = kCoupure[(x >> 1) & 7]) add(",\"organe_coupure\":\"%s\"", c);
        add(",\"cache_borne_dist\":\"%s\",\"surtension_phase\":%u,\"depassement_ref_pow\":%u,\"producteur\":%u,"
            "\"sens_energie_active\":\"%s\",\"tarif_four\":\"index_%u\",\"tarif_dist\":\"index_%u\",\"horloge\":\"%s\","
            "\"type_tic\":\"%s\"", ((x >> 4) & 1) ? "ouvert" : "ferme", unsigned((x >> 6) & 1), unsigned((x >> 7) & 1),
            unsigned((x >> 8) & 1), ((x >> 9) & 1) ? "negative" : "positive", unsigned(((x >> 10) & 0xF) + 1),
            unsigned(((x >> 14) & 3) + 1), ((x >> 16) & 1) ? "degradee" : "correcte",
            ((x >> 17) & 1) ? "standard" : "historique");
        if (const char* c = kEuridis[(x >> 19) & 3]) add(",\"comm_euridis\":\"%s\"", c);
        if (const char* c = kCpl[(x >> 21) & 3]) add(",\"etat_cpl\":\"%s\"", c);
        add(",\"sync_cpl\":\"%s\",\"tempo_jour\":\"%s\",\"tempo_demain\":\"%s\",\"preavis_pointe_mobile\":\"%s\","
            "\"pointe_mobile\":\"%s\"}", ((x >> 23) & 1) ? "synchronise" : "non_synchronise", kTempo[(x >> 24) & 3],
            kTempo[(x >> 26) & 3], kPointe[(x >> 28) & 3], kPointe[(x >> 30) & 3]);
        if (w > 0 && static_cast<std::size_t>(w) < sizeof buf) {
            Value o{}; o.type = ValueType::StringRef; o.str = buf;
            any |= out.put("status_register_breakout", o);
        }
    }
    return any;
}
constexpr FzConverter kFzBreakouts = [] {
    FzConverter c = g::zcl_attr_fz("liXeePrivate", nullptr);
    c.fn = {.zcl_fn = fz_breakouts};
    return c;
}();

const FzConverter* const kFz_ZLinky_TIC[] = {
    &kFzMeter, &kFzMeterText, &kFzIdent, &kFzIdentText, &kFzElec, &kFzPrivate, &kFzPrivateText, &kFzBreakouts,
};

#define N(key, unit) {key, ExposeType::Numeric, ::zhc::Access::State, unit, nullptr, nullptr, 0}
#define T(key) {key, ExposeType::String, ::zhc::Access::State, nullptr, nullptr, nullptr, 0}
constexpr Expose kExp_ZLinky_TIC[] = {
    N("current_summ_delivered", "kWh"), N("current_summ_received", "kWh"),
    N("current_tier1_summ_delivered", "kWh"), N("current_tier2_summ_delivered", "kWh"),
    N("current_tier3_summ_delivered", "kWh"), N("current_tier4_summ_delivered", "kWh"),
    N("current_tier5_summ_delivered", "kWh"), N("current_tier6_summ_delivered", "kWh"),
    N("current_tier7_summ_delivered", "kWh"), N("current_tier8_summ_delivered", "kWh"),
    N("current_tier9_summ_delivered", "kWh"), N("current_tier10_summ_delivered", "kWh"),
    T("meter_serial_number"), T("site_id"), N("available_power", "kVA"), N("power_threshold", "kVA"),
    T("software_revision"), N("active_power", "W"), N("active_power_ph_b", "W"),
    N("average_rms_voltage_meas_period", "V"), N("total_reactive_power", "VArh"), N("reactive_power", "VArh"),
    N("reactive_power_ph_b", "VArh"), N("reactive_power_ph_c", "VArh"), N("rms_current", "A"), N("rms_voltage", "V"),
    N("active_energy_out_d01", "kWh"), N("active_energy_out_d02", "kWh"), N("active_energy_out_d03", "kWh"),
    N("active_energy_out_d04", "kWh"), T("current_date"), N("current_index_tarif", nullptr), T("current_price"),
    T("current_tarif"), N("days_number_current_calendar", nullptr), N("days_number_next_calendar", nullptr),
    T("days_profile_current_calendar"), T("days_profile_next_calendar"), N("injected_active_load_n", "W"),
    N("injected_active_load_n1", "W"), N("injected_v_a", "VA"), N("injected_v_a_max_n", "VA"),
    N("injected_v_a_max_n1", "VA"), T("message1"), T("message2"), N("relais", nullptr),
    N("start_mobile_point1", nullptr), N("start_mobile_point2", nullptr), N("start_mobile_point3", nullptr),
    T("status_register"), N("stop_mobile_point1", nullptr), N("stop_mobile_point2", nullptr),
    N("stop_mobile_point3", nullptr), N("active_power_max", "VA"), N("apparent_power", "VA"),
    N("drawn_v_a_max_n1", "VA"), N("active_power_max_ph_b", "VA"), N("active_power_max_ph_c", "VA"),
    N("apparent_power_ph_b", "VA"), N("apparent_power_ph_c", "VA"), N("total_apparent_power", "VA"),
    N("average_rms_voltage_meas_period_ph_c", "V"), N("average_rms_voltage_measure_period_ph_b", "V"),
    N("rms_current_ph_b", "A"), N("rms_current_ph_c", "A"), N("rms_voltage_ph_b", "V"), N("rms_voltage_ph_c", "V"),
    N("drawn_v_a_max_n1_p2", "VA"), N("drawn_v_a_max_n1_p3", "VA"),
    // legacy (historique) TIC
    T("active_register_tier_delivered"), N("schedule_h_p_h_c", nullptr), N("start_notice_e_j_p", nullptr),
    T("tomorrow_color"), N("rms_current_max", "A"), N("warn_d_p_s", nullptr), N("rms_current_max_ph_b", "A"),
    N("rms_current_max_ph_c", "A"), N("presence_potential", nullptr), N("warn_d_i_r1", nullptr),
    N("warn_d_i_r2", nullptr), N("warn_d_i_r3", nullptr),
    // z2m publishes these too (not in its expose list): kept from the hand port / its fz.
    T("tariff_period"), T("mot_d_etat"),
};
#undef N
#undef T

// z2m configure: bind the four TIC clusters on EP1, read linkyMode / currentTarif (no manufacturer code).
constexpr BindingSpec kBind_ZLinky_TIC[] = {
    { 1, 0x0702 },  // seMetering
    { 1, 0x0B01 },  // haMeterIdentification
    { 1, 0x0B04 },  // haElectricalMeasurement
    { 1, 0xFF66 },  // liXeePrivate
};
constexpr std::uint8_t kReadMode[] = { 0x00, 0x03, 0x00, 0x00 };
constexpr ConfigStep kSteps_ZLinky_TIC[] = {
    {ConfigStepOp::Read, 1, 0xFF66, 0x00, 0, kReadMode, sizeof(kReadMode), 0, 0x0000},
};

}  // namespace

extern const PreparedDefinition kDef_ZLinky_TIC{
    .zigbee_models             = kModels_ZLinky_TIC,
    .zigbee_models_count       = sizeof(kModels_ZLinky_TIC) / sizeof(kModels_ZLinky_TIC[0]),
    .manufacturer_name_prefix  = nullptr,
    .manufacturer_names        = nullptr,
    .manufacturer_names_count  = 0,
    .model                     = "ZLinky_TIC",
    .vendor                    = "Lixee",
    .meta                      = nullptr,
    .exposes                   = kExp_ZLinky_TIC,
    .exposes_count             = sizeof(kExp_ZLinky_TIC) / sizeof(kExp_ZLinky_TIC[0]),
    .white_labels              = nullptr,
    .white_labels_count        = 0,
    .from_zigbee               = kFz_ZLinky_TIC,
    .from_zigbee_count         = sizeof(kFz_ZLinky_TIC) / sizeof(kFz_ZLinky_TIC[0]),
    .to_zigbee                 = nullptr,
    .to_zigbee_count           = 0,
    .configure                 = nullptr,
    .on_event                  = nullptr,
    .bindings                  = kBind_ZLinky_TIC,
    .bindings_count            = sizeof(kBind_ZLinky_TIC) / sizeof(kBind_ZLinky_TIC[0]),
    .config_steps              = kSteps_ZLinky_TIC,
    .config_steps_count        = sizeof(kSteps_ZLinky_TIC) / sizeof(kSteps_ZLinky_TIC[0]),
};

}  // namespace zhc::devices::lixee
