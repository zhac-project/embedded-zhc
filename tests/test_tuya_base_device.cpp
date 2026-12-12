// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// T1.2: prove a real device using tuyaBase + a DP map decodes cleanly.

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <span>

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::tuya {
extern const PreparedDefinition kDefTS0601_th_sensor_zl;
extern const PreparedDefinition kDefGen__TZE204_v6iczj35;
}

using namespace zhc;

static bool approx(float a, float b, float eps) {
    return std::fabs(a - b) <= eps;
}

static void test_tze200_bjawzodf_dp_report() {
    // _TZE200_bjawzodf is z2m's TS0601_temperature_humidity_sensor_1 (tuya.ts:4449; legacy.ts:3110-3135), not the metering plug this test pinned:
    // two DPs: temperature 25.1 (dp1 = 251) + humidity 65.2 (dp2 = 652, /10 for this manufacturer, legacy.ts:3121).
    const std::uint8_t kNum251[]  = { 0x00, 0x00, 0x00, 0xFB };
    const std::uint8_t kNum652[]  = { 0x00, 0x00, 0x02, 0x8C };

    const TuyaDpRecord recs[] = {
        { 1, 0x02, std::span<const std::uint8_t>(kNum251, 4) },
        { 2, 0x02, std::span<const std::uint8_t>(kNum652, 4) },
    };

    // Build a minimal DecodedMessage + InboundApsFrame.
    DecodedMessage msg{};
    msg.family  = FrameFamily::TuyaDp;
    msg.type    = MessageType::Command;
    msg.cluster = "manuSpecificTuya";
    msg.direction = Direction::ServerToClient;
    msg.command_id = 0x02;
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
        std::span<const TuyaDpRecord>(recs, 2),
        devices::tuya::kDefTS0601_th_sensor_zl,
        raw, ctx);
    assert(result.any_matched);

    const Value* t = result.merged.find("temperature");
    assert(t && t->type == ValueType::Float);
    assert(approx(t->f, 25.1f, 0.001f));

    const Value* h = result.merged.find("humidity");
    assert(h && h->type == ValueType::Float);
    assert(approx(h->f, 65.2f, 0.001f));
}

static void test_configure_hook_identity() {
    // tuyaBase-style ConfigureFn is wired on a device whose z2m definition has tuyaBase (ZB-DG03, tuya.ts:5247-5250).
    assert(devices::tuya::kDefGen__TZE204_v6iczj35.configure == ::zhc::tuya::extend::tuya_base_configure());
    // _TZE200_bjawzodf is TS0601_temperature_humidity_sensor_1 in z2m (tuya.ts:4456-4472: legacy fromZigbee, no extend,
    // no configure): since the ConfigureFn sends the magic packet (Task 11) it carries none.
    const auto& def = devices::tuya::kDefTS0601_th_sensor_zl;
    assert(def.configure == nullptr);
}

int main() {
    test_tze200_bjawzodf_dp_report();
    test_configure_hook_identity();
    return 0;
}
