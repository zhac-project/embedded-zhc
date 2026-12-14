// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: MultIR HE300_ZB human presence sensor. New upstream in
// z2m v26.97.0.
//
// A radar occupancy sensor whose occupancy attribute is NOT the plain
// IAS/occupancy boolean: msOccupancySensing 0x0000 carries a bitmap
// where bit0 = active motion and bit1 = static presence, which z2m's
// `fzhe300Local.HE300` lowers into two keys —
//   occupancy          bool   (either bit set)
//   human_motion_state enum   none / active / static
// Generic kFzOccupancy would emit occupancy=true for value 2 as well,
// but would drop the active-vs-static distinction the sensor exists to
// report, so a device codec replaces it.
//
// Alongside sit three vendor config attributes on the same cluster,
// decoded here and exposed under the Config category:
//   0xA205 u8   occupancy_distance  motion range, 2..6 m
//   0xA206 u16  unmanned_duration   occupied->unoccupied delay, 0..65535 s
//   0xA203 e8   sensitivity         low / medium / high
//
// The three config attributes are writable (access round 2026-12-14): z2m's
// m.numeric / m.enumLookup (access ALL) write 0x0406 0xA205 u8, 0xA206 u16 and
// 0xA203 enum8 (low 0 / medium 1 / high 2), through the generic attribute writer.
//
// z2m-source: multir.ts #HE300_ZB.
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::multir {
namespace {

// msOccupancySensing attribute ids in the decimal-string form the
// parser uses for non-standard ids.
constexpr const char* kOccupancyKey  = "0";       // 0x0000
constexpr const char* kSensitivity   = "41475";   // 0xA203
constexpr const char* kDistance      = "41477";   // 0xA205
constexpr const char* kUnmannedDelay = "41478";   // 0xA206

bool as_int(const Value* v, std::int64_t& out) {
    if (!v) return false;
    if      (v->type == ValueType::Uint) out = static_cast<std::int64_t>(v->u);
    else if (v->type == ValueType::Int)  out = v->i;
    else if (v->type == ValueType::Bool) out = v->b ? 1 : 0;
    else return false;
    return true;
}

bool fz_he300(const DecodedMessage& msg,
               const FzConverter&,
               const PreparedDefinition&,
               RuntimeContext&,
               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;
    std::int64_t raw = 0;

    if (as_int(msg.payload.find(kOccupancyKey), raw)) {
        // z2m special-cases 0/1/2 then falls through to the same bit
        // test for anything else, so the bit test alone is equivalent.
        const bool active = (raw & 0x01) != 0;
        const bool statik = (raw & 0x02) != 0;

        Value occ{}; occ.type = ValueType::Bool;
        occ.b = active || statik;
        out.put("occupancy", occ);

        Value state{}; state.type = ValueType::StringRef;
        state.str = statik ? "static" : (active ? "active" : "none");
        out.put("human_motion_state", state);
        emitted = true;
    }

    if (as_int(msg.payload.find(kDistance), raw)) {
        Value d{}; d.type = ValueType::Uint;
        d.u = static_cast<std::uint64_t>(raw);
        out.put("occupancy_distance", d);
        emitted = true;
    }

    if (as_int(msg.payload.find(kUnmannedDelay), raw)) {
        Value d{}; d.type = ValueType::Uint;
        d.u = static_cast<std::uint64_t>(raw);
        out.put("unmanned_duration", d);
        emitted = true;
    }

    if (as_int(msg.payload.find(kSensitivity), raw)) {
        const char* label = nullptr;
        switch (raw) {
            case 0: label = "low";    break;
            case 1: label = "medium"; break;
            case 2: label = "high";   break;
            default: label = nullptr; break;
        }
        if (label) {
            Value s{}; s.type = ValueType::StringRef;
            s.str = label;
            out.put("sensitivity", s);
            emitted = true;
        }
    }

    return emitted;
}

const FzConverter kFzHe300{
    .family            = FrameFamily::Zcl,
    .cluster           = "msOccupancySensing",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_he300 },
    .user_config       = nullptr,
};

const FzConverter* const kFz_HE300_ZB[] = {
    &kFzHe300,
    &::zhc::generic::kFzIlluminance,
};

// z2m m.numeric({cluster: 0x0406, attribute: {ID: 0xa205, type: 0x20}}) / {0xa206, 0x21} / m.enumLookup({0xa203, 0x30}).
constexpr ::zhc::generic::ZclWriteLookup kSensitivityLut_HE300_ZB[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
constexpr ::zhc::generic::ZclWriteSpec kDistanceSpec_HE300_ZB{ "occupancy_distance", 0xA205, 0x20, 0, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kUnmannedSpec_HE300_ZB{ "unmanned_duration", 0xA206, 0x21, 0, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSensitivitySpec_HE300_ZB{
    "sensitivity", 0xA203, 0x30, 0, kSensitivityLut_HE300_ZB, sizeof(kSensitivityLut_HE300_ZB)/sizeof(kSensitivityLut_HE300_ZB[0]) };
constexpr TzConverter kTzDistance_HE300_ZB  = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kDistanceSpec_HE300_ZB);
constexpr TzConverter kTzUnmanned_HE300_ZB  = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kUnmannedSpec_HE300_ZB);
constexpr TzConverter kTzSensitivity_HE300_ZB = ::zhc::generic::zcl_write_tz("msOccupancySensing", 0x0406, &kSensitivitySpec_HE300_ZB);
const TzConverter* const kTz_HE300_ZB[] = { &kTzDistance_HE300_ZB, &kTzUnmanned_HE300_ZB, &kTzSensitivity_HE300_ZB };

constexpr const char* kModels_HE300_ZB[] = { "HE300_ZB" };

constexpr const char* kMotionStateValues[] = { "none", "active", "static" };
constexpr const char* kSensitivityValues[] = { "low", "medium", "high" };

constexpr Expose kExposes_HE300_ZB[] = {
    {"occupancy",   ExposeType::Binary,  Access::State, nullptr, nullptr, nullptr, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx",    nullptr, nullptr, 0},
    {"human_motion_state", ExposeType::Enum, Access::State, nullptr,
     "Human Motion State", kMotionStateValues,
     sizeof(kMotionStateValues)/sizeof(kMotionStateValues[0])},
    // z2m multir.ts #HE300_ZB: the three config keys are access ALL, without the unit / step the placeholder rows carried.
    {"occupancy_distance", ExposeType::Numeric, Access::StateSet, nullptr, "Motion Range Detection (meter)", nullptr, 0, ExposeCategory::Config, 2, 6},
    {"unmanned_duration", ExposeType::Numeric, Access::StateSet, nullptr, "Ultrasonic occupied to unoccupied delay (seconds)", nullptr, 0, ExposeCategory::Config, 0, 65535},
    {"sensitivity", ExposeType::Enum, Access::StateSet, nullptr, "Sensitivity of human presence detection", kSensitivityValues,
     sizeof(kSensitivityValues)/sizeof(kSensitivityValues[0]), ExposeCategory::Config},
};

constexpr BindingSpec kBindings_HE300_ZB[] = {
    {1, 0x0400},   // msIlluminanceMeasurement
    {1, 0x0406},   // msOccupancySensing
};

}  // namespace

extern const PreparedDefinition kDef_HE300_ZB{
    .zigbee_models=kModels_HE300_ZB,
    .zigbee_models_count=sizeof(kModels_HE300_ZB)/sizeof(kModels_HE300_ZB[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="HE300_ZB", .vendor="MultIR",
    .meta=nullptr,
    .exposes=kExposes_HE300_ZB,
    .exposes_count=sizeof(kExposes_HE300_ZB)/sizeof(kExposes_HE300_ZB[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HE300_ZB, .from_zigbee_count=sizeof(kFz_HE300_ZB)/sizeof(kFz_HE300_ZB[0]),
    .to_zigbee=kTz_HE300_ZB, .to_zigbee_count=sizeof(kTz_HE300_ZB)/sizeof(kTz_HE300_ZB[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HE300_ZB,
    .bindings_count=sizeof(kBindings_HE300_ZB)/sizeof(kBindings_HE300_ZB[0]),
};

}  // namespace zhc::devices::multir
