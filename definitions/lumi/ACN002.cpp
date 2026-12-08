// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Aqara ACN002 smart toilet (aqara.toilet.acn002; also lumi.sen_gas.hrcn01, which a toilet reports).
// z2m: lumi.fromZigbee.lumi_toilet / lumi.toZigbee.lumi_toilet — everything rides manuSpecificLumi (0xFCC0)
//   attribute 0xFFF1 (octet string, code 0x115F): [3 header bytes][attribute code u32 BE][length][value BE].
//   Decoded: lid_switch 0x04030055 / seat_switch 0x04040055 (1 OPEN), night_light 0x04200055 (1 ON), seat_temp
//   0x0E2F0055, cleaning_mode 0x0E300055, nozzle_position 0x0E340055, water_pressure 0x0E330055, water_temp
//   0x0E320055, dryer_temp 0x0E350055, nozzle_clean 0x0E270055 (u32 indexes into z2m's lists),
//   occupancy_status 0x03010055, foot_sensor_switch 0x041A0055 / child_seat_mode 0x04240055 / pre_mist_switch
//   0x04250055 / auto_foam_on_sit 0x04420055 / auto_foam_on_leave 0x04430055 (1 ON), auto_flush_after_leave
//   0x041F0055 / beeper_switch 0x04220055 (0 ON). Binary exposes publish true for OPEN / ON.
//   Written the same way: [0x00, 0x02, sequence, code u32 BE, length, value] — 1-byte switches, 4-byte enums;
//   stop_button 0x04010055 = 1, flush_big 0x04070055 = 1, flush_small 0x04020055 = 1, foam_shield 0x04190055 = 0.
//   Configure reads 0xFFF1 (code 0x115F); nothing is bound (Lumi). forcePowerSource mains.
// Deferred: OTA.
// z2m-source: lumi.ts #ACN002 (lib/lumi.ts lumi_toilet)
#include <cctype>
#include <cstring>

#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::lumi {
namespace {

constexpr std::uint16_t kLumiCode = 0x115F;
constexpr const char* kTemps[] = { "Off", "Temp_31C", "Temp_33C", "Temp_35C", "Temp_37C", "Temp_39C" };
constexpr const char* kCleaning[] = { "Stop", "Rear", "Rear_Moving", "Female", "Female_Moving", "Child" };
constexpr const char* kPressure[] = { "Weak", "Slightly_Weak", "Middle", "Slightly_Strong", "Strong" };
constexpr const char* kNozzle[] = { "Back", "Slightly_Back", "Middle", "Slightly_Front", "Front" };
constexpr const char* kDryer[] = { "Off", "Normal", "Low", "Mid_Low", "Middle", "Mid_High", "High" };
constexpr const char* kNozzleClean[] = { "Off", "Auto", "Manual" };
constexpr const char* kStop[] = { "STOP" };
constexpr const char* kFlush[] = { "FLUSH" };
constexpr const char* kRelease[] = { "RELEASE" };

enum class Kind : std::uint8_t { Switch, SwitchInverted, Enum, Button };
struct Field {
    const char* key; std::uint32_t code; Kind kind; const char* const* values; std::uint8_t count; std::uint8_t button_value;
};
#define VALUES(a) a, sizeof(a) / sizeof(a[0])
constexpr Field kFields[] = {
    {"lid_switch", 0x04030055, Kind::Switch, nullptr, 0, 0},
    {"seat_switch", 0x04040055, Kind::Switch, nullptr, 0, 0},
    {"night_light", 0x04200055, Kind::Switch, nullptr, 0, 0},
    {"seat_temp", 0x0E2F0055, Kind::Enum, VALUES(kTemps), 0},
    {"cleaning_mode", 0x0E300055, Kind::Enum, VALUES(kCleaning), 0},
    {"water_temp", 0x0E320055, Kind::Enum, VALUES(kTemps), 0},
    {"water_pressure", 0x0E330055, Kind::Enum, VALUES(kPressure), 0},
    {"nozzle_position", 0x0E340055, Kind::Enum, VALUES(kNozzle), 0},
    {"dryer_temp", 0x0E350055, Kind::Enum, VALUES(kDryer), 0},
    {"nozzle_clean", 0x0E270055, Kind::Enum, VALUES(kNozzleClean), 0},
    {"occupancy_status", 0x03010055, Kind::Switch, nullptr, 0, 0},
    {"stop_button", 0x04010055, Kind::Button, VALUES(kStop), 1},
    {"flush_big", 0x04070055, Kind::Button, VALUES(kFlush), 1},
    {"flush_small", 0x04020055, Kind::Button, VALUES(kFlush), 1},
    {"foam_shield", 0x04190055, Kind::Button, VALUES(kRelease), 0},
    {"pre_mist_switch", 0x04250055, Kind::Switch, nullptr, 0, 0},
    {"auto_foam_on_sit", 0x04420055, Kind::Switch, nullptr, 0, 0},
    {"auto_foam_on_leave", 0x04430055, Kind::Switch, nullptr, 0, 0},
    {"child_seat_mode", 0x04240055, Kind::Switch, nullptr, 0, 0},
    {"foot_sensor_switch", 0x041A0055, Kind::Switch, nullptr, 0, 0},
    {"auto_flush_after_leave", 0x041F0055, Kind::SwitchInverted, nullptr, 0, 0},
    {"beeper_switch", 0x04220055, Kind::SwitchInverted, nullptr, 0, 0},
};
#undef VALUES

bool fz_lumi_toilet(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("65521");   // 0xFFF1
    if (!v || v->type != ValueType::BytesRef || v->bytes.size() < 8) return false;
    const auto b = v->bytes;
    const std::uint32_t code = (std::uint32_t(b[3]) << 24) | (std::uint32_t(b[4]) << 16) | (std::uint32_t(b[5]) << 8) | b[6];
    const std::size_t len = b[7];
    if (b.size() < 8 + len || len == 0) return false;
    std::uint32_t val = 0;
    for (std::size_t i = 0; i < len && i < 4; ++i) val = (val << 8) | b[8 + i];
    for (const Field& f : kFields) {
        if (f.code != code || f.kind == Kind::Button) continue;
        Value o{};
        if (f.kind == Kind::Enum) {
            if (val >= f.count) return false;
            o.type = ValueType::StringRef; o.str = f.values[val];
        } else {
            o.type = ValueType::Bool;
            const std::uint8_t first = b[8];   // readUInt8 of the value
            o.b = f.kind == Kind::Switch ? first == 1 : first == 0;
        }
        return out.put(f.key, o);
    }
    return false;
}
constexpr FzConverter kFzToilet{
    .family = FrameFamily::Zcl, .cluster = "manuSpecificLumi",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_lumi_toilet }, .user_config = nullptr };

bool ieq(const char* a, const char* b) {
    for (; *a && *b; ++a, ++b)
        if (std::tolower(static_cast<unsigned char>(*a)) != std::tolower(static_cast<unsigned char>(*b))) return false;
    return *a == *b;
}
// z2m getFromLookup accepts any letter case ("temp_31c" for "Temp_31C").
bool tz_lumi_toilet(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    const Field* f = nullptr;
    for (const Field& x : kFields) if (key == x.key) f = &x;
    if (!f || f->code == 0x03010055) return false;   // occupancy_status is read-only
    std::uint32_t val = 0;
    std::uint8_t len = 1;
    if (f->kind == Kind::Switch || f->kind == Kind::SwitchInverted) {
        bool on = false;
        if (input.type == ValueType::Bool) on = input.b;
        else if (input.type == ValueType::StringRef && input.str &&
                 (ieq(input.str, "ON") || ieq(input.str, "OPEN"))) on = true;
        else if (!(input.type == ValueType::StringRef && input.str &&
                   (ieq(input.str, "OFF") || ieq(input.str, "CLOSE")))) return false;
        val = f->kind == Kind::Switch ? (on ? 1 : 0) : (on ? 0 : 1);
    } else if (f->kind == Kind::Enum) {
        if (input.type != ValueType::StringRef || !input.str) return false;
        bool found = false;
        for (std::uint8_t i = 0; i < f->count; ++i)
            if (ieq(input.str, f->values[i])) { val = i; found = true; }
        if (!found) return false;
        len = 4;
    } else {   // a button: its one value
        if (input.type != ValueType::StringRef || !input.str || !ieq(input.str, f->values[0])) return false;
        val = f->button_value;
    }
    static std::uint8_t seq = 0;   // z2m's per-endpoint sendSeq: +1 before the frame, +1 after
    seq = static_cast<std::uint8_t>(seq + 1);
    const std::uint8_t this_seq = seq;
    seq = static_cast<std::uint8_t>(seq + 1);
    const std::size_t n = 8 + len;
    // [fc 0x04 manu lo hi, tsn, 0x02 write, attr 0xFFF1, type 0x41, length, payload]
    if (out.size() < 9 + n) return false;
    out[0] = 0x04; out[1] = kLumiCode & 0xFF; out[2] = kLumiCode >> 8; out[3] = 0x00; out[4] = 0x02;
    out[5] = 0xF1; out[6] = 0xFF; out[7] = 0x41; out[8] = static_cast<std::uint8_t>(n);
    std::uint8_t* p = out.data() + 9;
    p[0] = 0x00; p[1] = 0x02; p[2] = this_seq;
    p[3] = static_cast<std::uint8_t>(f->code >> 24); p[4] = static_cast<std::uint8_t>(f->code >> 16);
    p[5] = static_cast<std::uint8_t>(f->code >> 8); p[6] = static_cast<std::uint8_t>(f->code); p[7] = len;
    for (std::uint8_t i = 0; i < len; ++i) p[8 + i] = static_cast<std::uint8_t>(val >> (8 * (len - 1 - i)));
    out_size = 9 + n;
    return true;
}
constexpr TzConverter kTzToilet{
    .key = nullptr, .cluster = "manuSpecificLumi", .cluster_id = 0xFCC0, .command_id = 0x02, .fn = tz_lumi_toilet,
    .user_config = nullptr };

const FzConverter* const kFz[] = { &kFzToilet };
const TzConverter* const kTz[] = { &kTzToilet };
#define BIN(key, desc) {key, ExposeType::Binary, Access::StateSet, nullptr, desc, nullptr, 0}
#define CFG(key, desc) {key, ExposeType::Binary, Access::StateSet, nullptr, desc, nullptr, 0, ExposeCategory::Config}
#define ENUM(key, values, desc) {key, ExposeType::Enum, Access::StateSet, nullptr, desc, values, sizeof(values) / sizeof(values[0])}
#define BUTTON(key, values, desc) {key, ExposeType::Enum, Access::Set, nullptr, desc, values, sizeof(values) / sizeof(values[0])}
constexpr Expose kExp[] = {
    BIN("lid_switch", "Lid status"), BIN("seat_switch", "Seat status"), BIN("night_light", "Night light"),
    ENUM("seat_temp", kTemps, "Seat heating temperature"), ENUM("cleaning_mode", kCleaning, "Cleaning mode"),
    ENUM("water_temp", kTemps, "Cleaning water temperature"), ENUM("water_pressure", kPressure, "Water pressure"),
    ENUM("nozzle_position", kNozzle, "Nozzle position"), ENUM("dryer_temp", kDryer, "Dryer wind temperature"),
    ENUM("nozzle_clean", kNozzleClean, "Nozzle self-cleaning"),
    {"occupancy_status", ExposeType::Binary, Access::State, nullptr, "Occupancy status", nullptr, 0},
    BUTTON("stop_button", kStop, "Stop operation"), BUTTON("flush_big", kFlush, "Full flush"),
    BUTTON("flush_small", kFlush, "Small flush"), BUTTON("foam_shield", kRelease, "Release splash-proof foam"),
    CFG("pre_mist_switch", "Pre-mist when sitting"), CFG("auto_foam_on_sit", "Automatic foam when sitting"),
    CFG("auto_foam_on_leave", "Automatic foam when leaving"), CFG("child_seat_mode", "Child seat mode"),
    CFG("foot_sensor_switch", "Foot sensor"), CFG("auto_flush_after_leave", "Auto flush after leaving"),
    CFG("beeper_switch", "Beeper sound"),
};
#undef BIN
#undef CFG
#undef ENUM
#undef BUTTON
constexpr std::uint8_t kReadFff1[] = { 0xF1, 0xFF };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0xFCC0, 0, kStepFlagManuSpecific, kReadFff1, sizeof(kReadFff1), 0, kLumiCode} };
constexpr const char* kModels[] = { "aqara.toilet.acn002", "lumi.sen_gas.hrcn01" };
}  // namespace

extern const PreparedDefinition kDef_ACN002{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="ACN002", .vendor="Aqara",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .power_source_override=1,   // forcePowerSource Mains (single phase)
};

}  // namespace zhc::devices::lumi
