// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Regression test for the shared Tuya genOnOff attribute tables:
//   0x8002 moesStartUpOnOff → power_on_behavior {0 off, 1 on, 2 previous}
//   0x8001 tuyaBacklightMode → indicator_mode {0 off, 1 "off/on", 2 "on/off", 3 on}
// The shared tables had 2 = "toggle", 3 = "previous" and the indicator tz
// accepted off/on_when_off/on_when_on → 0..2, disagreeing with its own fz.
// Every def wired to kFz/kTzTuyaPowerOnBehavior or kFz/kTzTuyaIndicatorMode
// is pinned here, fz and tz.
//
// z2m-source: zigbee-herdsman-converters/src/lib/tuya.ts
//             tuyaFz.power_on_behavior_1 / tuyaTz.power_on_behavior_1,
//             tuyaFz.indicator_mode / tuyaTz.backlight_indicator_mode_1.
//   z2m counterparts: TS0001 tuyaOnOff(); TS011F_plug_1 (tuyaOnOff, generic
//   + _TZ3000_okaz9tjs); TS0001 _TZ3000_bzzgvet0
//   tuyaOnOff({powerOnBehavior2 …}) (the def keeps genOnOff 0x8002);
//   girier JR-ZDS01 tuyaOnOff({switchType}); moes ZP-LZ-FR2U
//   tuyaOnOff({powerOutageMemory, indicatorMode}) — power_outage_memory
//   {off, on, restore} on the same 0..2 values; TS0726 power_on_behavior_2
//   {off, on, previous} (same values, other cluster — see note in the def).

#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <span>
#include <vector>

#include "zhc/cluster_names.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/types.hpp"
#include "zhc/zcl/decoder.hpp"

namespace zhc::devices::tuya {
extern const PreparedDefinition kDefTS0001;
extern const PreparedDefinition kDef_TS0001_bzzgvet0;
extern const PreparedDefinition kDef_TS0726;
extern const PreparedDefinition kDefTS011F;
extern const PreparedDefinition kDefTS011F_okaz9tjs;
}  // namespace zhc::devices::tuya
namespace zhc::devices::girier {
extern const PreparedDefinition kDef_JR_ZDS01;
}  // namespace zhc::devices::girier
namespace zhc::devices::moes {
extern const PreparedDefinition kDefMoes__TZ3000_2xlvlnez;
extern const PreparedDefinition kDefMoes__TZ3000_cymsnfvf;
extern const PreparedDefinition kDefMoes__TZ3210_2uk4z8ce;
extern const PreparedDefinition kDef_ZP_LZ_FR2U;
}  // namespace zhc::devices::moes

using namespace zhc;

namespace {

const char* decode_attr(const PreparedDefinition& def, std::uint16_t attr,
                        std::uint8_t value, const char* key, std::uint16_t cluster = 0x0006) {
    const std::uint8_t bytes[] = {0x18, 0x42, 0x0A,
                                  static_cast<std::uint8_t>(attr & 0xFF),
                                  static_cast<std::uint8_t>(attr >> 8),
                                  0x30, value};   // enum8
    InboundApsFrame raw{};
    raw.cluster_id   = cluster;
    raw.src_endpoint = 1;
    raw.dst_endpoint = 1;
    raw.linkquality  = 0xC8;
    raw.data         = bytes;
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = cluster_id_to_name(cluster);
    RuntimeContext ctx{};
    static DispatchResult r;   // keep StringRef storage alive past return
    r = dispatch_from_zigbee(msg, {}, def, raw, ctx);
    const Value* v = r.merged.find(key);
    return (v && v->type == ValueType::StringRef) ? v->str : nullptr;
}

bool is(const char* got, const char* want) {
    return got && std::strcmp(got, want) == 0;
}

// Returns the written enum8 byte, or -1 if the key/label is refused.
// TS0001 (z2m v26.139.0 tuyaOnOff with powerOnBehavior2): tuyaTz.power_on_behavior_2 is registered first for
// every manufacturer of the definition and the first converter wins, so power_on_behavior goes out on
// manuSpecificTuya3 (0xE001) attribute 0xD010 (W6-H3).
int encode(const PreparedDefinition& def, const char* key, const char* label, std::uint16_t cluster = 0x0006) {
    RuntimeContext ctx{};
    std::uint8_t frame[32]{};
    Value v{}; v.type = ValueType::StringRef; v.str = label;
    const auto r = dispatch_to_zigbee(def, key, v, ctx, frame);
    if (!r.ok) return -1;
    assert(r.cluster_id == cluster);
    // fc tsn cmd attr_lo attr_hi type value
    assert(r.frame_size == 7 && frame[2] == 0x02 && frame[5] == 0x30);
    return frame[6];
}

}  // namespace

int main() {
    const PreparedDefinition* pob_defs[] = {
        &devices::tuya::kDefTS0001,
        &devices::tuya::kDef_TS0001_bzzgvet0,
        &devices::tuya::kDef_TS0726,
        &devices::tuya::kDefTS011F,
        &devices::tuya::kDefTS011F_okaz9tjs,
        &devices::girier::kDef_JR_ZDS01,
        &devices::moes::kDefMoes__TZ3000_2xlvlnez,
        &devices::moes::kDefMoes__TZ3000_cymsnfvf,
        &devices::moes::kDefMoes__TZ3210_2uk4z8ce,
        &devices::moes::kDef_ZP_LZ_FR2U,
    };
    for (const auto* def : pob_defs) {
        const bool ts0001 = def == &devices::tuya::kDef_TS0001_bzzgvet0;   // the generic TS0001 keeps 0x8002 (W6-H3 fix 1 ruling)
        // bzzgvet0 / p26flek3 read it where they write it: manuSpecificTuya3 0xD010 (z2m tuyaFz.power_on_behavior_2,
        // W6-H3 fix 3 N-1); z2m has no 0x8002 reader there.
        const auto attr = static_cast<std::uint16_t>(ts0001 ? 0xD010 : 0x8002);
        const auto cl = static_cast<std::uint16_t>(ts0001 ? 0xE001 : 0x0006);
        // Task 27: z2m's TS011F_plug_1 (tuya.ts:13582-13587, powerOutageMemory) reads 0x8002 with tuyaFz.power_outage_memory (lib/tuya.ts:3908-3917):
        // key power_outage_memory, {0 off, 1 on, 2 restore}, never power_on_behavior. Its power_on_behavior_1 writer still answers power_on_behavior.
        const bool pom = def == &devices::tuya::kDefTS011F || def == &devices::tuya::kDefTS011F_okaz9tjs;
        if (pom) {
            assert(is(decode_attr(*def, attr, 0, "power_outage_memory", cl), "off"));
            assert(is(decode_attr(*def, attr, 1, "power_outage_memory", cl), "on"));
            assert(is(decode_attr(*def, attr, 2, "power_outage_memory", cl), "restore"));
            assert(decode_attr(*def, attr, 3, "power_outage_memory", cl) == nullptr);
            assert(decode_attr(*def, attr, 2, "power_on_behavior", cl) == nullptr);
        } else {
            assert(is(decode_attr(*def, attr, 0, "power_on_behavior", cl), "off"));
            assert(is(decode_attr(*def, attr, 1, "power_on_behavior", cl), "on"));
            assert(is(decode_attr(*def, attr, 2, "power_on_behavior", cl), "previous"));
            assert(decode_attr(*def, attr, 3, "power_on_behavior", cl) == nullptr);
        }
        if (ts0001) assert(decode_attr(*def, 0x8002, 0, "power_on_behavior") == nullptr);
        assert(encode(*def, "power_on_behavior", "off", static_cast<std::uint16_t>(ts0001 ? 0xE001 : 0x0006)) == 0);
        assert(encode(*def, "power_on_behavior", "on", static_cast<std::uint16_t>(ts0001 ? 0xE001 : 0x0006)) == 1);
        assert(encode(*def, "power_on_behavior", "previous", static_cast<std::uint16_t>(ts0001 ? 0xE001 : 0x0006)) == 2);
        assert(encode(*def, "power_on_behavior", "toggle", static_cast<std::uint16_t>(ts0001 ? 0xE001 : 0x0006)) == -1);
    }

    const PreparedDefinition* ind_defs[] = {
        &devices::moes::kDefMoes__TZ3000_2xlvlnez,
        &devices::moes::kDefMoes__TZ3000_cymsnfvf,
        &devices::moes::kDefMoes__TZ3210_2uk4z8ce,
        &devices::moes::kDef_ZP_LZ_FR2U,
    };
    const char* ind_labels[] = {"off", "off/on", "on/off", "on"};
    for (const auto* def : ind_defs) {
        for (std::uint8_t raw = 0; raw < 4; ++raw) {
            assert(is(decode_attr(*def, 0x8001, raw, "indicator_mode"), ind_labels[raw]));
            assert(encode(*def, "indicator_mode", ind_labels[raw]) == raw);
        }
    }

    // TS0001 (z2m tuyaOnOff()): power_on_behavior is an enum the UI can offer.
    const auto& ts0001 = devices::tuya::kDefTS0001;
    bool found = false;
    for (std::size_t i = 0; i < ts0001.exposes_count; ++i) {
        const Expose& e = ts0001.exposes[i];
        if (std::strcmp(e.name, "power_on_behavior") != 0) continue;
        found = true;
        assert(e.type == ExposeType::Enum && e.enum_count == 3);
    }
    assert(found);
    return 0;
}
