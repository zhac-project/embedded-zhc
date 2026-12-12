// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya ZY-ZHPS01-24G 24 GHz mmWave human presence sensor (TS0601 / _TZE204_bvfld3xc), z2m tuya.ts:16685-16762
// (tuyaBase({dp: true}) + m.poll). It had MIR-HE200-TY's nine rows (SYNTHESIS S4 #29), so DP102 / DP103 / DP105 / DP117 published
// occupancy / illuminance / tumble_switch / static_dwell_alarm for what are dis_current / presence_delay / movesensitivity /
// restore_factory_setting, and DP101 (presence), DP12 (illuminance) and DP107..DP112, DP116 had no row at all. Its own list:
//   DP101 presence (inverted: the number 0 or a raw byte 0 = presence; a boolean datapoint is never presence, `v === 0` in z2m),
//   DP12 illuminance, DP102 dis_current (cm; a number or the first four bytes of a raw payload, big endian; read only), DP103 presence_delay,
//   DP105 movesensitivity, DP107 breathsensitivity, DP109 / DP110 movedistance_max / _min, DP111 / DP112 breathdistance_max / _min (cm),
//   DP116 self_learning {start 0, stop 1}, DP117 restore_factory_setting (bool).
// The device reports dis_current only when asked, so z2m polls it: a dataQuery to endpoint 1 every 60 s (m.poll, tuya.ts:16692-16700).
// The hub runs that poll for a device that stays awake (power source mains or a router); one that never reported its power source is not polled.
// z2m's measurement_poll_interval option is not offered (60 s fixed). z2m sends no query on announce, and binds nothing.
// z2m-source: tuya.ts #ZY-ZHPS01-24G.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaEnumEntry kSelfLearning[] = { {0, "start"}, {1, "stop"} };

// z2m: `from: (v) => Buffer.isBuffer(v) ? v[0] === 0 : v === 0`. A raw datapoint is read at its first byte (an empty one is no presence), an enum or a value
// datapoint at its number; a boolean is neither (`false === 0` is false), so it publishes `false`. Read only (a Raw row with no writer refuses a set).
bool expand_presence_zero(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool present;
    switch (raw.type) {
        case ValueType::Uint:     present = raw.u == 0; break;
        case ValueType::Int:      present = raw.i == 0; break;
        case ValueType::BytesRef: present = !raw.bytes.empty() && raw.bytes[0] == 0; break;
        case ValueType::Bool:     present = false; break;
        default: return false;
    }
    Value v{}; v.type = ValueType::Bool; v.b = present;
    return out.put(e.out_key, v);
}

// z2m: `from: (v) => Buffer.isBuffer(v) ? v.readUInt32BE(0) : v` (a Buffer shorter than four bytes throws: nothing is published). Read only.
bool expand_dis_current(const ::zhc::tuya::TuyaDpMapEntry& e, const Value& raw, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t n;
    switch (raw.type) {
        case ValueType::Uint: n = static_cast<std::int64_t>(raw.u); break;
        case ValueType::Int:  n = raw.i; break;
        case ValueType::BytesRef:
            if (raw.bytes.size() < 4) return false;
            n = (static_cast<std::int64_t>(raw.bytes[0]) << 24) | (static_cast<std::int64_t>(raw.bytes[1]) << 16) |
                (static_cast<std::int64_t>(raw.bytes[2]) << 8) | static_cast<std::int64_t>(raw.bytes[3]);
            break;
        default: return false;
    }
    Value v{}; v.type = ValueType::Int; v.i = n;
    return out.put(e.out_key, v);
}

struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        { 101, "presence", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_presence_zero, nullptr },
        ::zhc::tuya::dp::numeric(12, "illuminance", 1),
        { 102, "dis_current", ::zhc::TuyaDpType::Raw, 1, nullptr, 0, 0, 0.0f, &expand_dis_current, nullptr },
        ::zhc::tuya::dp::numeric(103, "presence_delay", 1),
        ::zhc::tuya::dp::numeric(105, "movesensitivity", 1),
        ::zhc::tuya::dp::numeric(107, "breathsensitivity", 1),
        ::zhc::tuya::dp::numeric(109, "movedistance_max", 1),
        ::zhc::tuya::dp::numeric(110, "movedistance_min", 1),
        ::zhc::tuya::dp::numeric(111, "breathdistance_max", 1),
        ::zhc::tuya::dp::numeric(112, "breathdistance_min", 1),
        ::zhc::tuya::dp::enum_lookup(116, "self_learning", kSelfLearning, sizeof(kSelfLearning)/sizeof(kSelfLearning[0])),
        ::zhc::tuya::dp::binary(117, "restore_factory_setting"),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE204_bvfld3xc" };

// z2m's own list and wording (tuya.ts:16702-16735).
constexpr const char* kOptsLearning[] = { "start", "stop" };
constexpr Expose kExp[] = {
    {"presence", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected presence", nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"dis_current", ExposeType::Numeric, Access::State, "cm", "Current detection distance", nullptr, 0},
    {"presence_delay", ExposeType::Numeric, Access::StateSet, "s", "Presence delay", nullptr, 0, ExposeCategory::State, 1, 600, 0},
    {"movesensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Move sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 0},
    {"breathsensitivity", ExposeType::Numeric, Access::StateSet, nullptr, "Breath sensitivity", nullptr, 0, ExposeCategory::State, 0, 10, 0},
    {"movedistance_max", ExposeType::Numeric, Access::StateSet, "cm", "Move detection max distance", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"movedistance_min", ExposeType::Numeric, Access::StateSet, "cm", "Move detection min distance", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"breathdistance_max", ExposeType::Numeric, Access::StateSet, "cm", "Breath detection max distance", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"breathdistance_min", ExposeType::Numeric, Access::StateSet, "cm", "Breath detection min distance", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"self_learning", ExposeType::Enum, Access::StateSet, nullptr, "Self learning mode", kOptsLearning, 2},
    {"restore_factory_setting", ExposeType::Binary, Access::StateSet, nullptr, "Factory reset (behavior depends on firmware)", nullptr, 0},
};
}  // namespace

extern const PreparedDefinition kDefGen__TZE204_bvfld3xc{
    .zigbee_models=kM,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=1,
    .model="ZY-ZHPS01-24G",.vendor="Tuya",
    .meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FX::fz_list,.from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list,.to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaPoll60,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaPollCount,
    .config_callbacks=::zhc::tuya::kConfigCallbacksTuyaDataQuery,
    .config_callbacks_count=::zhc::tuya::kConfigCallbacksTuyaDataQueryCount };
}  // namespace zhc::devices::tuya
