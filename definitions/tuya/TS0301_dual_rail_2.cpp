// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0301_dual_rail_2 — dual-rail (day / night) blind motor.
// z2m-source: tuya.ts #TS0301_dual_rail_2
//   m.deviceEndpoints({bottom: 1, top: 1}) + m.battery() + fzLocal / tzLocal TS0301_dual_rail_2.
//   configure: bind closuresWindowCovering + reporting currentPositionLiftPercentage {1, MAX, 1}; m.battery: bind
//   genPowerCfg + batteryPercentageRemaining {1 h, MAX, 10}.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include <cctype>
#include <cmath>
#include <cstring>
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
// z2m fzLocal / tzLocal TS0301_dual_rail_2: one lift position N (0-100) drives two rails on endpoint 1 — bottom
// rail on 50-100, top rail on 0-50. z2m's endpoint map names both rails endpoint 1, so the keys are literal here
// (state_bottom / position_bottom / state_top / position_top), not endpoint-suffixed.
// Deferred: option invert_top_rail (definition options are a hub class item; z2m's default false is ported).
long map_range(double v, double from_lo, double from_hi, double to_lo, double to_hi) {
    return std::lround(to_lo + (v - from_lo) * (to_hi - to_lo) / (from_hi - from_lo));   // utils.mapNumberRange, precision 0
}
Value text(const char* s) { Value v{}; v.type = ValueType::StringRef; v.str = s; return v; }
Value pct(long n) { Value v{}; v.type = ValueType::Uint; v.u = static_cast<std::uint64_t>(n); return v; }
bool fz_rail(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* p = msg.payload.find("8");   // currentPositionLiftPercentage 0x0008
    if (!p || p->type != ValueType::Uint || p->u > 100) return false;
    const long n = static_cast<long>(p->u);
    const long bottom = n < 50 ? 0 : map_range(n, 50, 100, 0, 100);
    const long top = n > 50 ? 0 : map_range(n, 0, 50, 0, 100);
    out.put("position", pct(n));
    out.put("state", text(n == 0 ? "CLOSE" : "OPEN"));
    out.put("position_bottom", pct(bottom));
    out.put("state_bottom", text(bottom == 0 ? "CLOSE" : "OPEN"));
    out.put("position_top", pct(top));
    out.put("state_top", text(top == 0 ? "CLOSE" : "OPEN"));
    return true;
}
constexpr FzConverter kFzRail{ .family = FrameFamily::Zcl, .cluster = "closuresWindowCovering",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = &fz_rail }, .user_config = nullptr };
enum class Rail : std::uint8_t { Both, Bottom, Top };
constexpr Rail kRails[] = { Rail::Both, Rail::Bottom, Rail::Top };
bool frame(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t cmd, int lift) {
    if (out.size() < 4) return false;
    out[0] = 0x01; out[1] = 0x00; out[2] = cmd;   // cluster-specific, client to server
    n = 3;
    if (lift >= 0) { out[3] = static_cast<std::uint8_t>(lift < 0 ? 0 : lift > 100 ? 100 : lift); n = 4; }
    return true;
}
bool tz_rail(std::string_view key, const Value& v, const TzConverter& self, const PreparedDefinition&, RuntimeContext&,
             std::span<std::uint8_t> out, std::size_t& n) {
    const Rail r = *static_cast<const Rail*>(self.user_config);
    if (key.substr(0, 8) == "position") {
        double d = 0;
        if (v.type == ValueType::Uint) d = static_cast<double>(v.u);
        else if (v.type == ValueType::Int) d = static_cast<double>(v.i);
        else if (v.type == ValueType::Float) d = v.f;
        else return false;
        long lift = std::lround(d);
        if (r == Rail::Bottom) lift = d == 0 ? 0 : map_range(d, 0, 100, 50, 100);
        else if (r == Rail::Top) lift = map_range(d, 0, 100, 0, 50);
        return frame(out, n, 0x05, static_cast<int>(lift));   // goToLiftPercentage
    }
    if (v.type != ValueType::StringRef || !v.str) return false;
    char up[8] = {};
    for (std::size_t i = 0; i + 1 < sizeof up && v.str[i]; ++i) up[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(v.str[i])));
    if (!std::strcmp(up, "STOP")) return frame(out, n, 0x02, -1);
    const bool open = !std::strcmp(up, "OPEN");
    if (r == Rail::Bottom) return frame(out, n, 0x05, open ? 100 : 0);
    if (r == Rail::Top) return frame(out, n, 0x05, static_cast<int>(map_range(open ? 100 : 0, 0, 100, 0, 50)));
    return frame(out, n, open ? 0x00 : 0x01, -1);   // upOpen / downClose (any other word: downClose, as z2m)
}
constexpr TzConverter rail_tz(const char* key, const Rail* r) {
    return TzConverter{ .key = key, .cluster = "closuresWindowCovering", .cluster_id = 0x0102, .command_id = 0x05,
                        .fn = &tz_rail, .user_config = r };
}
constexpr TzConverter kTzRail[] = {
    rail_tz("state", &kRails[0]), rail_tz("position", &kRails[0]),
    rail_tz("state_bottom", &kRails[1]), rail_tz("position_bottom", &kRails[1]),
    rail_tz("state_top", &kRails[2]), rail_tz("position_top", &kRails[2]),
};
const FzConverter* const kFz[] = {
    &kFzRail,
    &::zhc::generic::kFzBattery,
};
const TzConverter* const kTz[] = {
    &kTzRail[0],
    &kTzRail[1],
    &kTzRail[2],
    &kTzRail[3],
    &kTzRail[4],
    &kTzRail[5],
};
constexpr const char* kEnum0[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kModels[] = { "TS0301" };
constexpr const char* kManus[] = {
    "_TZE200_eatmkx5j",
};
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"state_bottom", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"position_bottom", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"state_top", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"position_top", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_276ba25732f1;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_73ed82e06528;
constexpr WhiteLabel kWhiteLabels[] = {
    {"Yoolax", "Day-Night Shade"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0301_dual_rail_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0301_dual_rail_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .power_source_when_unknown=0x03,
};
}  // namespace zhc::devices::tuya
