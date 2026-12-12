// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Parity tests for the z2m tuya_air_quality (Smart Air Box / Housekeeper)
// family — devices whose DPs the legacy converter remaps per manufacturer.
// z2m-source: lib/legacy.ts tuya_air_quality.
//   _TZE200/_TZE204_dwcarsat: DP22 -> co2, DP2 -> pm25 (dropped above 1000),
//                             DP20 -> formaldehyd (tuyaSahkFormaldehyd).
//   _TZE200_mja3fuja:         DP22 -> co2, DP2 -> formaldehyd.
//   default branch (3ejwxpmu/ogkdpgy2/blfcpsxz/c2fmom5z/yvx5lh6k):
//                             DP2 -> co2, DP22 -> formaldehyd.
// Pins those mappings at the dispatch boundary.

#include <cassert>
#include <cmath>
#include <cstdint>
#include <span>

#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::tuya {
extern const PreparedDefinition kDefTS0601_air_house_keeper;
extern const PreparedDefinition kDefTZE200_mja3fuja;
extern const PreparedDefinition kDefTS0601_air_quality;
extern const PreparedDefinition kDefGen__TZE200_blfcpsxz;
}

using namespace zhc;

static bool approx(float a, float b, float eps) {
    return std::fabs(a - b) <= eps;
}

static void test_dwcarsat_air_quality_dps() {
    // BE u32 wire payloads (Tuya DP type 0x02 = Numeric).
    const std::uint8_t kTemp251[] = { 0x00, 0x00, 0x00, 0xFB }; // 251 -> 25.1 C
    const std::uint8_t kHum426[]  = { 0x00, 0x00, 0x01, 0xAA }; // 426 -> 42.6 %
    const std::uint8_t kVoc100[]  = { 0x00, 0x00, 0x00, 0x64 }; // 100 ppb
    const std::uint8_t kCo2800[]  = { 0x00, 0x00, 0x03, 0x20 }; // 800 ppm
    const std::uint8_t kPm25_35[] = { 0x00, 0x00, 0x00, 0x23 }; // 35 ug/m3

    const TuyaDpRecord recs[] = {
        { 18, 0x02, std::span<const std::uint8_t>(kTemp251, 4) },
        { 19, 0x02, std::span<const std::uint8_t>(kHum426,  4) },
        { 21, 0x02, std::span<const std::uint8_t>(kVoc100,  4) },
        { 22, 0x02, std::span<const std::uint8_t>(kCo2800,  4) },
        {  2, 0x02, std::span<const std::uint8_t>(kPm25_35, 4) },
    };

    DecodedMessage msg{};
    msg.family       = FrameFamily::TuyaDp;
    msg.type         = MessageType::Command;
    msg.cluster      = "manuSpecificTuya";
    msg.direction    = Direction::ServerToClient;
    msg.command_id   = 0x02;
    msg.src_endpoint = 1;
    msg.dst_endpoint = 1;

    InboundApsFrame raw{};
    raw.cluster_id   = 0xEF00;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;

    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg,
        std::span<const TuyaDpRecord>(recs, 5),
        devices::tuya::kDefTS0601_air_house_keeper,
        raw, ctx);
    assert(result.any_matched);

    // divisor > 1 -> Float
    const Value* t = result.merged.find("temperature");
    assert(t && t->type == ValueType::Float && approx(t->f, 25.1f, 0.001f));

    const Value* h = result.merged.find("humidity");
    assert(h && h->type == ValueType::Float && approx(h->f, 42.6f, 0.001f));

    // divisor == 1 -> Int (raw pass-through)
    const Value* voc = result.merged.find("voc");
    assert(voc && voc->type == ValueType::Int && voc->i == 100);

    const Value* co2 = result.merged.find("co2");   // DP22 remap
    assert(co2 && co2->type == ValueType::Int && co2->i == 800);

    const Value* pm25 = result.merged.find("pm25");  // DP2 remap
    assert(pm25 && pm25->type == ValueType::Int && pm25->i == 35);

    // DP22/DP2 never yield formaldehyde on this variant; only DP20 does.
    assert(result.merged.find("formaldehyd") == nullptr);
    assert(result.merged.find("formaldehyde") == nullptr);
}

// The device reports one DP per frame; dispatch it the same way so the raw
// `dp_<id>` fallback (fires only when nothing claimed the frame) is exercised.
static DispatchResult dispatch_dwcarsat_dp(std::uint8_t dp,
                                           const std::uint8_t (&be)[4],
                                           RuntimeContext& ctx) {
    const TuyaDpRecord rec{ dp, 0x02, std::span<const std::uint8_t>(be, 4) };

    DecodedMessage msg{};
    msg.family       = FrameFamily::TuyaDp;
    msg.type         = MessageType::Command;
    msg.cluster      = "manuSpecificTuya";
    msg.direction    = Direction::ServerToClient;
    msg.command_id   = 0x02;
    msg.src_endpoint = 1;
    msg.dst_endpoint = 1;

    InboundApsFrame raw{};
    raw.cluster_id   = 0xEF00;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;

    return dispatch_from_zigbee(msg, std::span<const TuyaDpRecord>(&rec, 1),
                                devices::tuya::kDefTS0601_air_house_keeper,
                                raw, ctx);
}

// DP20 is the Housekeeper's formaldehyde reading (z2m tuyaSahkFormaldehyd,
// raw µg/m³). Unmapped, it showed up as a raw `dp_20` row on the device page.
static void test_dwcarsat_dp20_formaldehyd() {
    const std::uint8_t k5[] = { 0x00, 0x00, 0x00, 0x05 };
    RuntimeContext ctx{};
    const auto r = dispatch_dwcarsat_dp(20, k5, ctx);
    const Value* f = r.merged.find("formaldehyd");
    assert(f && f->type == ValueType::Int && f->i == 5);
    assert(r.merged.find("dp_20") == nullptr);
}

// z2m discards DP2 readings above the sensor's 0-1000 µg/m³ range: the device
// sends "strange big values" (zigbee2mqtt#11033). A dropped reading must not
// resurface as a raw `dp_2` row either.
static void test_dwcarsat_pm25_above_range_dropped() {
    const std::uint8_t k1000[] = { 0x00, 0x00, 0x03, 0xE8 };
    const std::uint8_t k1001[] = { 0x00, 0x00, 0x03, 0xE9 };
    {
        RuntimeContext ctx{};
        const auto r = dispatch_dwcarsat_dp(2, k1000, ctx);
        const Value* p = r.merged.find("pm25");
        assert(p && p->type == ValueType::Int && p->i == 1000);
    }
    {
        RuntimeContext ctx{};
        const auto r = dispatch_dwcarsat_dp(2, k1001, ctx);
        assert(r.merged.count == 0);
    }
}

// The hub drops a raw `dp_<id>` value it saved before the definition learnt
// that datapoint; this is the check it asks. Every datapoint map counts.
static void test_definition_decodes_dp() {
    using tuya::definition_decodes_dp;
    assert(definition_decodes_dp(devices::tuya::kDefTS0601_air_house_keeper, 20));
    assert(definition_decodes_dp(devices::tuya::kDefTS0601_air_house_keeper, 2));
    assert(!definition_decodes_dp(devices::tuya::kDefTS0601_air_house_keeper, 99));
    assert(definition_decodes_dp(devices::tuya::kDefTZE200_mja3fuja, 20));      // DP20 is formaldehyd on every manufacturer (lib/legacy.ts:2091)
    assert(!definition_decodes_dp(devices::tuya::kDefGen__TZE200_blfcpsxz, 2)); // no datapoint map
}

static void test_dwcarsat_definition_shape() {
    const auto& def = devices::tuya::kDefTS0601_air_house_keeper;
    // z2m TS0601_smart_air_house_keeper (tuya.ts:4997-5012): legacy fromZigbee, no tuyaBase, no configure; the ConfigureFn sends the
    // magic packet (Task 11), so the definition carries none.
    assert(def.configure == nullptr);
    assert(def.manufacturer_names_count == 2);  // _TZE200 + _TZE204 dwcarsat
}

static void test_mja3fuja_air_quality_dps() {
    // Real frames captured from a _TZE200_mja3fuja (BE u32, Tuya DP type 0x02).
    const std::uint8_t kTemp262[] = { 0x00, 0x00, 0x01, 0x06 }; // 262 -> 26.2 C
    const std::uint8_t kHum460[]  = { 0x00, 0x00, 0x01, 0xCC }; // 460 -> 46.0 %
    const std::uint8_t kVoc1[]    = { 0x00, 0x00, 0x00, 0x01 }; // 1
    const std::uint8_t kCo2_358[] = { 0x00, 0x00, 0x01, 0x66 }; // 358 ppm
    const std::uint8_t kCh2o2[]   = { 0x00, 0x00, 0x00, 0x02 }; // 2

    const TuyaDpRecord recs[] = {
        { 18, 0x02, std::span<const std::uint8_t>(kTemp262, 4) },
        { 19, 0x02, std::span<const std::uint8_t>(kHum460,  4) },
        { 21, 0x02, std::span<const std::uint8_t>(kVoc1,    4) },
        { 22, 0x02, std::span<const std::uint8_t>(kCo2_358, 4) },
        {  2, 0x02, std::span<const std::uint8_t>(kCh2o2,   4) },
    };

    DecodedMessage msg{};
    msg.family       = FrameFamily::TuyaDp;
    msg.type         = MessageType::Command;
    msg.cluster      = "manuSpecificTuya";
    msg.direction    = Direction::ServerToClient;
    msg.command_id   = 0x02;
    msg.src_endpoint = 1;
    msg.dst_endpoint = 1;

    InboundApsFrame raw{};
    raw.cluster_id   = 0xEF00;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;

    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg,
        std::span<const TuyaDpRecord>(recs, 5),
        devices::tuya::kDefTZE200_mja3fuja,
        raw, ctx);
    assert(result.any_matched);

    const Value* t = result.merged.find("temperature");
    assert(t && t->type == ValueType::Float && approx(t->f, 26.2f, 0.001f));

    const Value* h = result.merged.find("humidity");
    assert(h && h->type == ValueType::Float && approx(h->f, 46.0f, 0.001f));

    const Value* voc = result.merged.find("voc");
    assert(voc && voc->type == ValueType::Int && voc->i == 1);

    const Value* co2 = result.merged.find("co2");           // DP22 remap
    assert(co2 && co2->type == ValueType::Int && co2->i == 358);

    const Value* ch2o = result.merged.find("formaldehyd");   // DP2 remap (z2m's key, lib/legacy.ts:2084)
    assert(ch2o && ch2o->type == ValueType::Int && ch2o->i == 2);
    assert(result.merged.find("formaldehyde") == nullptr);

    // This variant carries no pm25 (that is the dwcarsat DP2 mapping).
    assert(result.merged.find("pm25") == nullptr);
}

static void test_air_quality_default_dps() {
    // Default tuya_air_quality branch (e.g. _TZE200_ogkdpgy2 / c2fmom5z):
    // DP2 -> co2, DP22 -> formaldehyd (the opposite of the dwcarsat remap).
    const std::uint8_t kTemp265[] = { 0x00, 0x00, 0x01, 0x09 }; // 265 -> 26.5 C
    const std::uint8_t kHum500[]  = { 0x00, 0x00, 0x01, 0xF4 }; // 500 -> 50.0 %
    const std::uint8_t kVoc5[]    = { 0x00, 0x00, 0x00, 0x05 }; // 5
    const std::uint8_t kCo2_800[] = { 0x00, 0x00, 0x03, 0x20 }; // 800 ppm
    const std::uint8_t kCh2o10[]  = { 0x00, 0x00, 0x00, 0x0A }; // 10

    const TuyaDpRecord recs[] = {
        { 18, 0x02, std::span<const std::uint8_t>(kTemp265, 4) },
        { 19, 0x02, std::span<const std::uint8_t>(kHum500,  4) },
        { 21, 0x02, std::span<const std::uint8_t>(kVoc5,    4) },
        {  2, 0x02, std::span<const std::uint8_t>(kCo2_800, 4) },
        { 22, 0x02, std::span<const std::uint8_t>(kCh2o10,  4) },
    };

    DecodedMessage msg{};
    msg.family       = FrameFamily::TuyaDp;
    msg.type         = MessageType::Command;
    msg.cluster      = "manuSpecificTuya";
    msg.direction    = Direction::ServerToClient;
    msg.command_id   = 0x02;
    msg.src_endpoint = 1;
    msg.dst_endpoint = 1;

    InboundApsFrame raw{};
    raw.cluster_id   = 0xEF00;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;

    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(
        msg,
        std::span<const TuyaDpRecord>(recs, 5),
        devices::tuya::kDefTS0601_air_quality,
        raw, ctx);
    assert(result.any_matched);

    const Value* t = result.merged.find("temperature");
    assert(t && t->type == ValueType::Float && approx(t->f, 26.5f, 0.001f));

    const Value* h = result.merged.find("humidity");
    assert(h && h->type == ValueType::Float && approx(h->f, 50.0f, 0.001f));

    const Value* voc = result.merged.find("voc");
    assert(voc && voc->type == ValueType::Int && voc->i == 5);

    const Value* co2 = result.merged.find("co2");           // DP2 (default)
    assert(co2 && co2->type == ValueType::Int && co2->i == 800);

    const Value* ch2o = result.merged.find("formaldehyd");   // DP22 (default; z2m's key, lib/legacy.ts:2065-2070)
    assert(ch2o && ch2o->type == ValueType::Int && ch2o->i == 10);
    assert(result.merged.find("formaldehyde") == nullptr);

    assert(result.merged.find("pm25") == nullptr);
    // one shared def claims the 5 fingerprints of z2m's TS0601_air_quality_sensor that take the default branch (tuya.ts:4881-4889: 8ygsuhe1, the
    // _TZE200 / _TZE204 pairs of c2fmom5z and yvx5lh6k); ogkdpgy2 / 3ejwxpmu (the CO2 sensors, tuya.ts:5013, :5022) and ryfmq5rl have their own
    // definitions
    assert(devices::tuya::kDefTS0601_air_quality.manufacturer_names_count == 5);
}

int main() {
    test_dwcarsat_air_quality_dps();
    test_dwcarsat_dp20_formaldehyd();
    test_dwcarsat_pm25_above_range_dropped();
    test_definition_decodes_dp();
    test_dwcarsat_definition_shape();
    test_mja3fuja_air_quality_dps();
    test_air_quality_default_dps();
    return 0;
}
