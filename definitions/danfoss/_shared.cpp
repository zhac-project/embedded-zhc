// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Danfoss Icon / Icon2 converters (z2m fzLocal / tzLocal in src/devices/danfoss.ts). Manufacturer code 0x1246
// (Zcl.ManufacturerCode.DANFOSS_A_S). The Ally TRV's converters live in its definition (Dan_D014G2461.cpp).
// z2m-source: danfoss.ts #Icon #Icon2.
#include "definitions/danfoss/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

#include <cstdint>

namespace zhc::devices::danfoss {

using ::zhc::FzConverter;
using ::zhc::TzConverter;
using ::zhc::FrameFamily;
using ::zhc::MessageType;
using ::zhc::Direction;
using ::zhc::Value;
using ::zhc::ValueType;
using ::zhc::FixedPayload;
using ::zhc::DecodedMessage;
using ::zhc::PreparedDefinition;
using ::zhc::RuntimeContext;
using ::zhc::type_bit;

namespace {
constexpr std::uint16_t kDanfossMfg = 0x1246;
}  // namespace


// ── Icon / Icon2 ──────────────────────────────────────────────────
namespace {

struct Lk { std::uint32_t raw; const char* label; };
// constants.danfossRoomStatusCode … danfossIconForcedHeatingCooling (z2m lib/constants.ts).
constexpr Lk kRoomStatus[] = { {0, "no_error"}, {257, "missing_rt"}, {513, "rt_touch_error"},
                               {1025, "floor_sensor_short_circuit"}, {2049, "floor_sensor_disconnected"} };
constexpr Lk kFloorSensorMode[] = { {0, "comfort"}, {1, "floor_only"}, {2, "dual_mode"} };
constexpr Lk kScheduleTypeUsed[] = { {0, "regular_schedule_selected"}, {1, "vacation_schedule_selected"} };
constexpr Lk kDisableEnable[] = { {0, "disable"}, {1, "enable"} };
constexpr Lk kSystemStatusCode[] = { {0, "no_error"}, {257, "missing_expansion_board"}, {513, "missing_radio_module"},
                                     {1025, "missing_command_module"}, {2049, "missing_master_rail"},
                                     {4097, "missing_slave_rail_no_1"}, {8193, "missing_slave_rail_no_2"},
                                     {16385, "pt1000_input_short_circuit"}, {32769, "pt1000_input_open_circuit"},
                                     {258, "error_on_one_or_more_output"} };
constexpr Lk kHeatSupplyRequest[] = { {0, "none"}, {1, "heat_supply_request"} };
constexpr Lk kSystemStatusWater[] = { {0, "hot_water_flow_in_pipes"}, {1, "cool_water_flow_in_pipes"} };
constexpr Lk kMultimasterRole[] = { {0, "invalid_unused"}, {1, "master"}, {2, "slave_1"}, {3, "slave_2"} };
constexpr Lk kIconApplication[] = { {0, "0"}, {1, "1"}, {2, "2"}, {3, "3"}, {4, "4"}, {5, "5"}, {6, "6"}, {7, "7"},
                                    {8, "8"}, {9, "9"}, {10, "10"}, {11, "11"}, {12, "12"}, {13, "13"}, {14, "14"},
                                    {15, "15"}, {16, "16"}, {17, "17"}, {18, "18"}, {19, "19"}, {20, "20"} };
constexpr Lk kForcedHeatingCooling[] = { {0, "force_heating"}, {1, "force_cooling"}, {2, "none"} };

bool danfoss_coded(const DecodedMessage& msg) {
    return msg.manufacturer_specific && msg.manufacturer_code == kDanfossMfg;
}

// z2m `lookup[raw] !== undefined ? lookup[raw] : raw`.
template <std::size_t N>
bool put_lookup_or_raw(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const DecodedMessage& msg, const char* attr,
                       const char* key, const Lk (&lk)[N]) {
    const Value* v = msg.payload.find(attr);
    if (!v || (v->type != ValueType::Uint && v->type != ValueType::Int)) return false;
    const std::int64_t raw = v->type == ValueType::Uint ? static_cast<std::int64_t>(v->u) : v->i;
    for (const Lk& e : lk) {
        if (static_cast<std::int64_t>(e.raw) == raw) {
            Value o{}; o.type = ValueType::StringRef; o.str = e.label;
            return out.put(key, o);
        }
    }
    return out.put(key, *v);
}

bool fz_danfoss_icon_thermostat(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                                RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!danfoss_coded(msg)) return false;
    bool any = put_lookup_or_raw(out, msg, "16640", "room_status_code", kRoomStatus);
    if (const Value* v = msg.payload.find("16656"); v && (v->type == ValueType::Uint || v->type == ValueType::Int)) {
        const bool on = v->type == ValueType::Uint ? v->u == 1 : v->i == 1;
        Value o{}; o.type = ValueType::StringRef;
        o.str = on ? "active" : "inactive";
        any |= out.put("output_status", o);
        o.str = on ? "heat" : "idle";
        any |= out.put("running_state", o);
    }
    any |= put_lookup_or_raw(out, msg, "16672", "room_floor_sensor_mode", kFloorSensorMode);
    any |= ::zhc::generic::put_thermostat_celsius(out, "floor_min_setpoint", msg.payload.find("16673"), 100, true);
    any |= ::zhc::generic::put_thermostat_celsius(out, "floor_max_setpoint", msg.payload.find("16674"), 100, true);
    any |= put_lookup_or_raw(out, msg, "16688", "schedule_type_used", kScheduleTypeUsed);
    any |= put_lookup_or_raw(out, msg, "16689", "icon2_pre_heat", kDisableEnable);
    any |= put_lookup_or_raw(out, msg, "16719", "icon2_pre_heat_status", kDisableEnable);
    return any;
}

bool fz_danfoss_icon_regulator(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                               RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!danfoss_coded(msg)) return false;
    bool any = put_lookup_or_raw(out, msg, "16384", "system_status_code", kSystemStatusCode);
    any |= put_lookup_or_raw(out, msg, "16433", "heat_supply_request", kHeatSupplyRequest);
    any |= put_lookup_or_raw(out, msg, "16896", "system_status_water", kSystemStatusWater);
    any |= put_lookup_or_raw(out, msg, "16897", "multimaster_role", kMultimasterRole);
    any |= put_lookup_or_raw(out, msg, "16912", "icon_application", kIconApplication);
    any |= put_lookup_or_raw(out, msg, "16928", "icon_forced_heating_cooling", kForcedHeatingCooling);
    return any;
}

// Room endpoint n (1..15) → its battery key.
struct BatteryKeys { const char* key[16]; };
constexpr BatteryKeys kIconBatteryKeys{{nullptr, "battery_l1", "battery_l2", "battery_l3", "battery_l4", "battery_l5",
                                        "battery_l6", "battery_l7", "battery_l8", "battery_l9", "battery_l10",
                                        "battery_l11", "battery_l12", "battery_l13", "battery_l14", "battery_l15"}};
constexpr BatteryKeys kIcon2BatteryKeys{{nullptr, "battery_1", "battery_2", "battery_3", "battery_4", "battery_5",
                                         "battery_6", "battery_7", "battery_8", "battery_9", "battery_10", "battery_11",
                                         "battery_12", "battery_13", "battery_14", "battery_15"}};

// danfoss_icon_battery: precisionRound(batteryPercentageRemaining / 2, 2) (no dontDividePercentage on Icon).
bool fz_danfoss_icon_battery(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition&,
                             RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* keys = static_cast<const BatteryKeys*>(self.user_config);
    const Value* v = msg.payload.find("33");
    if (!keys || !v || v->type != ValueType::Uint || msg.src_endpoint < 1 || msg.src_endpoint > 15) return false;
    Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v->u) / 2.0f;
    return out.put(keys->key[msg.src_endpoint], o);
}

constexpr FzConverter danfoss_fz(const char* cluster,
                                 bool (*fn)(const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
                                            RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&),
                                 const void* cfg = nullptr) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = cluster,
        .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id = ::zhc::WILDCARD_CMD_ID, .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT,
        .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
        .fn = {.zcl_fn = fn}, .user_config = cfg};
}

constexpr ::zhc::generic::ZclWriteSpec kSpecFloorMinSetpoint =
    ::zhc::generic::thermostat_celsius_spec("floor_min_setpoint", 0x4121, kDanfossMfg);
constexpr ::zhc::generic::ZclWriteSpec kSpecFloorMaxSetpoint =
    ::zhc::generic::thermostat_celsius_spec("floor_max_setpoint", 0x4122, kDanfossMfg);

}  // namespace

extern const FzConverter kFzDanfossIconThermostat = danfoss_fz("hvacThermostat", fz_danfoss_icon_thermostat);
extern const FzConverter kFzDanfossIconRegulator = danfoss_fz("haDiagnostic", fz_danfoss_icon_regulator);
extern const FzConverter kFzDanfossIconBattery = danfoss_fz("genPowerCfg", fz_danfoss_icon_battery, &kIconBatteryKeys);
extern const FzConverter kFzDanfossIcon2Battery = danfoss_fz("genPowerCfg", fz_danfoss_icon_battery, &kIcon2BatteryKeys);
extern const TzConverter kTzDanfossFloorMinSetpoint{
    .key = "floor_min_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = ::zhc::generic::tz_thermostat_half_degree, .user_config = &kSpecFloorMinSetpoint};
extern const TzConverter kTzDanfossFloorMaxSetpoint{
    .key = "floor_max_setpoint", .cluster = "hvacThermostat", .cluster_id = 0x0201, .command_id = 0x02,
    .fn = ::zhc::generic::tz_thermostat_half_degree, .user_config = &kSpecFloorMaxSetpoint};

}  // namespace zhc::devices::danfoss
