// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Xiaomi JTQJ-BF-01LM/BW Mijia Honeywell gas leak detector.
// z2m-source: lumi.ts #JTQJ-BF-01LM/BW (lumi.sensor_natgas)
// fz.ias_gas_alarm_1 (gas, tamper, battery_low), lumi_gas_density (genBasic MI
// struct tag 100), lumi_gas_sensitivity (ssIasZone 0xFFF0 "0x020<n>…" → {1 low,
// 2 medium, 3 high}); lumi_sensitivity / lumi_selftest (ssIasZone 0xFFF1, shared
// with JTYJ-GD-01LM/BW). A mains-powered router: the old battery / voltage /
// device temperature / outage count / water_leak exposes (a leak converter on a
// gas detector) were not this device's.
// Not ported: m.forceDeviceType / forcePowerSource (no hub field).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"

#include <cstdio>
#include <cstring>

namespace zhc::devices::lumi {
namespace {
// z2m lumi_gas_density: genBasic 0xFF01 tag 100.
constexpr ::zhc::lumi::LumiBasicOpts kBasicOpts{ .energy = false, .tag100_key = "gas_density" };
constexpr FzConverter kFzGasDensity{
    .family            = FrameFamily::Zcl,
    .cluster           = "genBasic",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &::zhc::lumi::fz_lumi_basic },
    .user_config       = &kBasicOpts,
};
// z2m lumi_gas_sensitivity: the value as text "0x020<n>…", n = 1 low, 2 medium, 3 high.
// A char string is read as sent; a number as z2m would print it, 0x%08x.
bool fz_gas_sensitivity(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("65520");   // 0xFFF0
    if (!v) return false;
    char text[16] = {};
    if (v->type == ValueType::Uint) {
        std::snprintf(text, sizeof(text), "0x%08x", static_cast<unsigned>(v->u));
    } else if (v->type == ValueType::StringRef && v->str) {
        std::snprintf(text, sizeof(text), "%s", v->str);
    } else if (v->type == ValueType::BytesRef) {
        const std::size_t n = v->bytes.size() < sizeof(text) - 1 ? v->bytes.size() : sizeof(text) - 1;
        std::memcpy(text, v->bytes.data(), n);
    } else {
        return false;
    }
    if (std::strncmp(text, "0x020", 5) != 0) return false;
    const char* level = text[5] == '1' ? "low" : text[5] == '2' ? "medium" : text[5] == '3' ? "high" : nullptr;
    if (!level) return false;
    Value s{}; s.type = ValueType::StringRef; s.str = level;
    return out.put("sensitivity", s);
}
constexpr FzConverter kFzGasSensitivity{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_gas_sensitivity },
    .user_config       = nullptr,
};
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasGasAlarm,
    &kFzGasSensitivity,
    &kFzGasDensity,
};
const TzConverter* const kTz[] = { &::zhc::lumi::kTzLumiIasSensitivity, &::zhc::lumi::kTzLumiIasSelftest };
constexpr const char* kModels[] = { "lumi.sensor_natgas" };
}
constexpr Expose kExposes[] = {
    {"gas", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"tamper", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, ::zhc::lumi::kLumiIasSensitivityValues,
     std::size(::zhc::lumi::kLumiIasSensitivityValues)},
    {"gas_density", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
    {"selftest", ExposeType::Enum, Access::Set, nullptr, nullptr, ::zhc::lumi::kLumiSelftestValues,
     std::size(::zhc::lumi::kLumiSelftestValues)},
};
constexpr WhiteLabel kWhiteLabels_JTQJ_BF_01LM_BW[] = {
    {"Xiaomi","YTC4019RT"},
};
extern const PreparedDefinition kDefJTQJ_BF_01LM_BW{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="JTQJ-BF-01LM/BW",.vendor="Xiaomi",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_JTQJ_BF_01LM_BW, .white_labels_count=sizeof(kWhiteLabels_JTQJ_BF_01LM_BW)/sizeof(kWhiteLabels_JTQJ_BF_01LM_BW[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
};
}
