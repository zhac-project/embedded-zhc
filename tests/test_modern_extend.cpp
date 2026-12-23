// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// The modernExtend helper `m::Numeric`, on a synthetic definition that
// references only it.

#include <cassert>
#include <cstdint>
#include <cstring>

#include "zhc/modern_extend.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/decoder.hpp"

using namespace zhc;

namespace {

InboundApsFrame build_frame(std::uint16_t cluster,
                             std::span<const std::uint8_t> bytes) {
    InboundApsFrame f{};
    f.cluster_id   = cluster;
    f.src_endpoint = 1;
    f.dst_endpoint = 1;
    f.linkquality  = 0xC8;
    f.data         = bytes;
    return f;
}

// msTemperatureMeasurement (0x0402) attr 0x0000 int16 = 2595 (25.95°C).
constexpr std::uint8_t kTempFrame[] = {
    0x18, 0x01, 0x0A,          // header
    0x00, 0x00, 0x29, 0x23, 0x0A,  // attr 0x0000, type 0x29 int16, value 2595 LE
};

PreparedDefinition make_def(const FzConverter* const* fz, std::uint8_t n,
                             const char* model, const char* cluster_name) {
    PreparedDefinition def{};
    static const char* models[] = { "SYNTH" };
    def.zigbee_models       = models;
    def.zigbee_models_count = 1;
    def.model               = model;
    def.vendor              = "Test";
    def.from_zigbee         = fz;
    def.from_zigbee_count   = n;
    (void)cluster_name;
    return def;
}

}  // namespace

// ── Numeric ────────────────────────────────────────────────────────

struct temperature_opts {
    static constexpr const char*   name    = "temperature";
    static constexpr const char*   unit    = "°C";
    static constexpr const char*   cluster = "msTemperatureMeasurement";
    static constexpr std::uint16_t attr    = 0x0000;
    static constexpr std::uint32_t divisor = 100;
};
using TempHelper = m::Numeric<temperature_opts>;

static void test_numeric_decodes_scaled_temperature() {
    auto raw = build_frame(0x0402, kTempFrame);
    DecodedMessage msg{};
    assert(decode_frame(raw, {}, msg));
    msg.cluster = "msTemperatureMeasurement";

    const FzConverter* const fz_list[] = { &TempHelper::converter };
    auto def = make_def(fz_list, 1, "GEN_TEMP", "msTemperatureMeasurement");

    RuntimeContext ctx{};
    const auto result = dispatch_from_zigbee(msg, {}, def, raw, ctx);
    assert(result.any_matched);

    const Value* t = result.merged.find("temperature");
    assert(t && t->type == ValueType::Float);
    // 2595 / 100 = 25.95 ± rounding.
    const float diff = t->f - 25.95f;
    assert(diff < 0.001f && diff > -0.001f);
}

int main() {
    test_numeric_decodes_scaled_temperature();
    return 0;
}
