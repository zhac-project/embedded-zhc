// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE204_jcwbwckh).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m ZBN-JT-63 (tuya.ts:26446-26493), Task 50. DP18 meter_id: the first four bytes of a raw payload as an unsigned big-endian number, any number as it
// is (z2m `from`). DP10 fault and DP23 power_outage_memory are plain-number lookups: read from a value or an enum datapoint (Task 16 twins), written
// as an enum datapoint (Task 39 house rule; z2m writes a value one).
bool expand_meter_id_jcwbwckh(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value v{}; v.type = ValueType::Int;
    if (raw.type == ValueType::BytesRef && raw.bytes.size() >= 4) {
        v.i = (static_cast<std::int64_t>(raw.bytes[0]) << 24) | (raw.bytes[1] << 16) | (raw.bytes[2] << 8) | raw.bytes[3];
    } else if (raw.type == ValueType::Int) {
        v.i = raw.i;
    } else if (raw.type == ValueType::Uint) {
        v.i = static_cast<std::int64_t>(raw.u);
    } else {
        return false;
    }
    out.put(e.out_key, v);
    return true;
}
constexpr ::zhc::tuya::TuyaEnumEntry kFault_jcwbwckh[] = {
    {0, "clear"}, {1, "ov_cr"}, {2, "unbalance_alarm"}, {4, "ov_vol"}, {8, "undervoltage_alarm"}, {16, "miss_phase_alarm"}, {32, "outage_alarm"},
    {64, "magnetism_alarm"}, {128, "terminal_alarm"}, {256, "cover_alarm"}, {512, "credit_alarm"}, {1024, "no_balance_alarm"}, {2048, "battery_alarm"},
    {4096, "meter_hardware_alarm"},
};
constexpr ::zhc::tuya::TuyaEnumEntry kOutage_jcwbwckh[] = { {0, "on"}, {1, "off"}, {2, "restore"} };

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE204_jcwbwckh[] = {
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 16, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    ::zhc::tuya::dp::ignored(3),   // z2m `[3, null, null]` (tuya.ts:26448, ZBN-JT-63)
    ::zhc::tuya::dp::ignored(4),   // z2m `[4, null, null]` (tuya.ts:26449, ZBN-JT-63)
    ::zhc::tuya::dp::phase_variant3(6, &::zhc::tuya::kTuyaPhaseKeysPlain),   // z2m phaseVariant3 (voltage u16 /10, current u24 /1000, power u24)
    ::zhc::tuya::dp::enum_lookup(10, "fault", kFault_jcwbwckh, sizeof(kFault_jcwbwckh)/sizeof(kFault_jcwbwckh[0])),
    ::zhc::tuya::dp::lookup_twin(10, "fault", kFault_jcwbwckh, sizeof(kFault_jcwbwckh)/sizeof(kFault_jcwbwckh[0]), ::zhc::TuyaDpType::Numeric),
    { 18, "meter_id", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_meter_id_jcwbwckh, nullptr },
    ::zhc::tuya::dp::enum_lookup(23, "power_outage_memory", kOutage_jcwbwckh, 3),
    ::zhc::tuya::dp::lookup_twin(23, "power_outage_memory", kOutage_jcwbwckh, 3, ::zhc::TuyaDpType::Numeric),
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE204_jcwbwckh{ kEntries__TZE204_jcwbwckh, sizeof(kEntries__TZE204_jcwbwckh)/sizeof(kEntries__TZE204_jcwbwckh[0]) };
constexpr FzConverter kFzDp__TZE204_jcwbwckh{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE204_jcwbwckh,
};
const FzConverter* const kFz__TZE204_jcwbwckh[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE204_jcwbwckh,
};
constexpr TzConverter kTzDp__TZE204_jcwbwckh{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE204_jcwbwckh,
};
const TzConverter* const kTz__TZE204_jcwbwckh[] = { &kTzDp__TZE204_jcwbwckh };
constexpr const char* kM__TZE204_jcwbwckh[] = { "TS0601" };
constexpr const char* kN__TZE204_jcwbwckh[] = { "_TZE204_jcwbwckh" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr const char* kAutoOpts__TZE204_jcwbwckh_5[] = {"on", "off", "restore"};
constexpr const char* kAutoOpts__TZE204_jcwbwckh_6[] = {"clear", "short_circuit_alarm", "surge_alarm", "overload_alarm", "leakagecurr_alarm", "temp_dif_fault", "fire_alarm", "high_power_alarm", "self_test_alarm", "ov_cr", "unbalance_alarm", "ov_vol", "undervoltage_alarm", "miss_phase_alarm", "outage_alarm", "magnetism_alarm", "credit_alarm", "no_balance_alarm"};
constexpr Expose kAutoExposes__TZE204_jcwbwckh[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"power_outage_memory", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoOpts__TZE204_jcwbwckh_5, 3},
    {"fault", ExposeType::Enum, Access::State, nullptr, nullptr, kAutoOpts__TZE204_jcwbwckh_6, 18},
    {"meter_id", ExposeType::String, Access::State, nullptr, nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace
extern const PreparedDefinition kDefGen__TZE204_jcwbwckh{
    .zigbee_models=kM__TZE204_jcwbwckh,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE204_jcwbwckh,.manufacturer_names_count=1,
    .model="ZBN-JT-63",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE204_jcwbwckh,.exposes_count=sizeof(kAutoExposes__TZE204_jcwbwckh)/sizeof(kAutoExposes__TZE204_jcwbwckh[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE204_jcwbwckh,
    .from_zigbee_count=sizeof(kFz__TZE204_jcwbwckh)/sizeof(kFz__TZE204_jcwbwckh[0]),
    .to_zigbee=kTz__TZE204_jcwbwckh,
    .to_zigbee_count=sizeof(kTz__TZE204_jcwbwckh)/sizeof(kTz__TZE204_jcwbwckh[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
