// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara KQJCMB11LM air monitoring panel S1.
// z2m-source: lumi.ts #KQJCMB11LM (lumi.airm.fhac01)
// fz.temperature, fz.humidity, lumi_pm25 (pm25Measurement measuredValue) and
// lumi_co2 (msCO2 measuredValue, floored — no 1e6 scale, unlike fz.co2). The old
// stub's battery / voltage / device temperature / outage count were not this mains
// panel's (z2m reads no lumi_basic here).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"

#include <cmath>

namespace zhc::devices::lumi {
namespace {
bool fz_co2(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // measuredValue
    if (!v) return false;
    Value o{}; o.type = ValueType::Int;
    if (v->type == ValueType::Float)     o.i = static_cast<std::int64_t>(std::floor(v->f));
    else if (v->type == ValueType::Uint) o.i = static_cast<std::int64_t>(v->u);
    else if (v->type == ValueType::Int)  o.i = v->i;
    else return false;
    return out.put("co2", o);
}
constexpr FzConverter kFzCo2{
    .family            = FrameFamily::Zcl,
    .cluster           = "msCO2",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_co2 },
    .user_config       = nullptr,
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzTemperature,
    &::zhc::generic::kFzHumidity,
    &::zhc::generic::kFzPm25,
    &kFzCo2,
};
constexpr const char* kModels[] = { "lumi.airm.fhac01" };
}
constexpr Expose kExposes[] = {
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"humidity", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"pm25", ExposeType::Numeric, Access::State, "µg/m³", "Measured PM2.5 (particulate matter) concentration", nullptr, 0},
    {"co2", ExposeType::Numeric, Access::State, "ppm", "The measured CO2 (carbon dioxide) value", nullptr, 0},
};
extern const PreparedDefinition kDefKQJCMB11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="KQJCMB11LM",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=nullptr,.on_event=nullptr,
};
}
