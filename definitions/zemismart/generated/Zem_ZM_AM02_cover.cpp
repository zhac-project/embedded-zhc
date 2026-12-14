// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Zemismart ZM-AM02_cover — auto-generated.
// Zigbee/RF curtain converter
// z2m-source: zemismart.ts #ZM-AM02_cover.
#include "definitions/_generic/_shared.hpp"
// Hand-fixed (z2m v26.139.0): the exposes are z2m's list for the keys this definition decodes (access, unit, bounds, description, category), without the generator's
// placeholder `state` / `action` rows; kept as they are: motor_speed; z2m also lists options, which no datapoint here decodes (not exposed).
#include "definitions/tuya/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cstring>
#include "definitions/_shared_tables/tables.hpp"

// HAND-EDITED (W6-H3 fix 5): z2m writes position / state with legacy.tz.ZMAM02_cover (datapoint 2 position, datapoint
// 1 state enum {open 0, stop 1, close 2}; same code as tuya_cover_control) and reads legacy.fz.ZMAM02_cover; the
// generator had given it the ZCL window-covering converters the motor never answers. Fix 6: motor_speed, mode,
// motor_direction, border and motor_working_mode as z2m, read and write (fz checked with fzoracle.js).
namespace zhc::devices::zemismart {
namespace {
// legacy.fz.ZMAM02_cover, first datapoint of the message: DP2 (moving to) / DP3 (arrived) → running = DP2,
// position = value & 0xFF; 1..100 → state OPEN, 0 → CLOSE, else running only. No listed manufacturer inverts.
// legacy ZMLookups (lib/legacy.ts:350): datapoint, key, labels by enum value.
struct Am02Enum { std::uint8_t dp; const char* key; const char* labels[3]; std::uint8_t count; };
constexpr Am02Enum kAm02Enums[] = {
    {4, "mode", {"morning", "night"}, 2},
    {5, "motor_direction", {"forward", "back"}, 2},
    {16, "border", {"up", "down", "down_delete"}, 3},
    {20, "motor_working_mode", {"continuous", "intermittently"}, 2},
};
bool fz_zmam02_cover(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (dps.empty()) return false;
    std::uint64_t v = 0;
    for (std::uint8_t b : dps[0].value) v = (v << 8) | b;
    // DP105 coverSpeed → motor_speed; DP4 / 16 / 20 by the lookup, an unknown value nothing. DP5 (AM02Direction)
    // is never read: z2m's switch takes dataPoints.coverChange (5) first and ignores it.
    if (dps[0].dp_id == 105) { Value m{}; m.type = ValueType::Uint; m.u = v; return out.put("motor_speed", m); }
    for (const Am02Enum& e : kAm02Enums) {
        if (e.dp != dps[0].dp_id || e.dp == 5) continue;
        if (v >= e.count) return true;   // z2m logs it, publishes nothing
        Value w{}; w.type = ValueType::StringRef; w.str = e.labels[v];
        return out.put(e.key, w);
    }
    if (dps[0].dp_id != 2 && dps[0].dp_id != 3) return true;   // ignored by z2m: claimed, no dp_N key
    const std::uint64_t pos = v & 0xFF;
    Value r{}; r.type = ValueType::Bool; r.b = dps[0].dp_id == 2;
    out.put("running", r);
    if (pos > 100) return true;
    Value p{}; p.type = ValueType::Uint; p.u = pos;
    out.put("position", p);
    Value st{}; st.type = ValueType::StringRef; st.str = pos == 0 ? "CLOSE" : "OPEN";
    out.put("state", st);
    return true;
}
// legacy.tz.ZMAM02_cover mode / motor_direction / border / motor_working_mode: utils.getKey (exact ===) gives the
// enum, and no match sends Buffer.from([undefined]) = enum 0.
bool tz_zmam02_enum(std::string_view key, const Value& in, const TzConverter&, const PreparedDefinition&,
                    RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    for (const Am02Enum& e : kAm02Enums) {
        if (key != e.key) continue;
        std::uint8_t idx = 0;
        for (std::uint8_t i = 0; i < e.count; ++i)
            if (in.type == ValueType::StringRef && in.str && std::strcmp(in.str, e.labels[i]) == 0) idx = i;
        const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, e.dp, static_cast<std::uint8_t>(TuyaDpType::Enum), 0x00, 0x01, idx};
        if (out.size() < sizeof f) return false;
        std::memcpy(out.data(), f, sizeof f);
        n = sizeof f;
        return true;
    }
    return false;
}
constexpr TzConverter am02_tz(const char* key) {
    return TzConverter{ .key = key, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                        .fn = &tz_zmam02_enum, .user_config = nullptr };
}
constexpr TzConverter kTzAm02Mode = am02_tz("mode"), kTzAm02Direction = am02_tz("motor_direction"),
                      kTzAm02Border = am02_tz("border"), kTzAm02WorkingMode = am02_tz("motor_working_mode");
constexpr FzConverter kFzZmam02Cover{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_zmam02_cover }, .user_config = nullptr };
const FzConverter* const kFz_ZM_AM02_cover[] = {
    &kFzZmam02Cover,
};
const TzConverter* const kTz_ZM_AM02_cover[] = {
    &::zhc::tuya::kTzLegacyTuyaCoverPosition, &::zhc::tuya::kTzLegacyTuyaCoverState,
    &kTzAm02Mode, &kTzAm02Direction, &kTzAm02Border, &kTzAm02WorkingMode,
};
constexpr const char* kModels_ZM_AM02_cover[] = { "TS0601" };
constexpr const char* kManus_ZM_AM02_cover[] = { "_TZE200_iossyxra", "_TZE200_cxu0jkjk" };
}  // namespace


// --- auto-generated by emit_expose_bindings.py ---
// z2m zemismart.ts exposes (fix 6): motor_speed (inside z2m's options composite), percent_state, the four enums.
constexpr const char* kEnum_TZE200_iossyxra_state[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kEnum_TZE200_iossyxra_motor_working_mode[] = { "continuous", "intermittently" };
constexpr const char* kEnum_TZE200_iossyxra_mode[] = { "morning", "night" };
constexpr const char* kEnum_TZE200_iossyxra_motor_direction[] = { "forward", "back" };
constexpr const char* kEnum_TZE200_iossyxra_border[] = { "up", "down", "down_delete" };
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_TZE200_iossyxra_state, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_TZE200_iossyxra_motor_working_mode, 2},
    {"percent_state", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 1},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_TZE200_iossyxra_mode, 2},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_TZE200_iossyxra_motor_direction, 2},
    {"border", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum_TZE200_iossyxra_border, 3},
    {"motor_speed", ExposeType::Numeric, Access::State, nullptr, "Motor speed", nullptr, 0},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_90d30210627a;
// --- end auto-generated block ---

extern const PreparedDefinition kDef_ZM_AM02_cover{
    .zigbee_models=kModels_ZM_AM02_cover, .zigbee_models_count=sizeof(kModels_ZM_AM02_cover)/sizeof(kModels_ZM_AM02_cover[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZM_AM02_cover, .manufacturer_names_count=sizeof(kManus_ZM_AM02_cover)/sizeof(kManus_ZM_AM02_cover[0]),
    .model="ZM-AM02_cover", .vendor="Zemismart",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ZM_AM02_cover, .from_zigbee_count=sizeof(kFz_ZM_AM02_cover)/sizeof(kFz_ZM_AM02_cover[0]),
    .to_zigbee=kTz_ZM_AM02_cover, .to_zigbee_count=sizeof(kTz_ZM_AM02_cover)/sizeof(kTz_ZM_AM02_cover[0]),
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::zemismart
