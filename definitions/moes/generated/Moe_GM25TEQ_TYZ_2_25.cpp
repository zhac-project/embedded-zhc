// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Moes GM25TEQ-TYZ-2/25 — auto-generated.
// Roller Shade Blinds Motor for 38mm Tube
// z2m-source: moes.ts #GM25TEQ-TYZ-2/25.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/extend.hpp"
#include "zhc/runtime/dispatch.hpp"

#include <cmath>
#include <cstring>
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

// HAND-EDITED (W6-H3 fix 5): z2m moes.ts is tuyaBase({dp: true}) with tuyaDatapoints [1 state coverAction
// {OPEN 0, STOP 1, CLOSE 2, CONTINUE 3}], [9 / 8 position coverPositionInverted (100 - v)], [11 motor_direction];
// the generator had given it the ZCL window-covering converters a Tuya motor never answers. Owner ruling: state
// 0 / 1 / 2 = open / close / stop. Fix 6: motor_direction (tubularMotorDirection) read and write; the read side is
// z2m's tuya.fz.datapoints, checked against z2m's own converter (fzoracle.js).
namespace zhc::devices::moes {
namespace {
namespace t = ::zhc::tuya;
static constexpr const auto& kGmState = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7a3beb063c72;
static constexpr const auto& kGmDirection = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f;
constexpr t::TuyaDpMapEntry kGmDp[] = {
    t::dp::enum_lookup(1, "state", kGmState, 4),
    t::dp::position_inv(9, "position"),
    t::dp::position_inv(8, "position"),
    t::dp::enum_lookup(11, "motor_direction", kGmDirection, 2),
};
constexpr t::TuyaDatapointMap kGmDpMap{ kGmDp, sizeof(kGmDp) / sizeof(kGmDp[0]) };
// tuya.fz.datapoints with z2m's converters, per datapoint: DP1 coverAction lookup (0..3, else nothing); DP9 / DP8
// coverPositionInverted.from = 100 - v (signed, unclamped) plus state CLOSE at 0 else OPEN; DP11
// tubularMotorDirection.from: a number by the lookup (0 normal, 1 reversed, else nothing), a string "back" →
// reversed, any other string → normal.
bool fz_gm_dp(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
              RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    for (const TuyaDpRecord& r : dps) {
        std::uint32_t v = 0;
        for (std::uint8_t b : r.value) v = (v << 8) | b;
        Value x{};
        if (r.dp_id == 1 && r.dp_type != 3) {
            if (v > 3) continue;
            x.type = ValueType::StringRef; x.str = kGmState[v].label;
            out.put("state", x);
        } else if ((r.dp_id == 9 || r.dp_id == 8) && r.dp_type != 3) {
            const std::int64_t pos = 100 - static_cast<std::int64_t>(static_cast<std::int32_t>(v));
            x.type = ValueType::StringRef; x.str = pos == 0 ? "CLOSE" : "OPEN";
            out.put("state", x);
            Value p{}; p.type = ValueType::Int; p.i = pos;
            out.put("position", p);
        } else if (r.dp_id == 11) {
            x.type = ValueType::StringRef;
            if (r.dp_type == 3) {
                x.str = r.value.size() == 4 && std::memcmp(r.value.data(), "back", 4) == 0 ? "reversed" : "normal";
            } else {
                if (v > 1) continue;
                x.str = kGmDirection[v].label;
            }
            out.put("motor_direction", x);
        }
    }
    return true;   // z2m's datapoint converter took the message, whatever it published (no dp_N diagnostic key)
}
constexpr FzConverter kFzGmDp{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_gm_dp }, .user_config = nullptr };
// tuya.tz.datapoints on DP9 (the first `position` datapoint): coverPositionInverted.to = 100 - value (JS: Bool 1 /
// 0, a string by Number), then convertDecimalValueTo4ByteHexArray: Math.round, a negative as 2^32 + value, hex
// chunks. No range check (W6-H3 fix 5).
bool tz_gm_position(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&, RuntimeContext&,
                    std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const double x = 100.0 - ::zhc::generic::js_coerce_decimal(in);
    std::uint8_t b[4] = {0, 0, 0, 0x0a};   // NaN: "NaN".padStart(8, "0") → chunks 00 00 "0N" "aN" → 0 0 0 10
    if (!std::isnan(x)) {
        double r = std::floor(x + 0.5);
        if (r < 0) r += 4294967296.0;
        if (!t::legacy_dp_value_bytes(r, b)) return false;
    }
    const std::uint8_t f[] = {0x01, 0x00, 0x00, 0x00, 0x01, 9, static_cast<std::uint8_t>(TuyaDpType::Numeric), 0x00, 0x04,
                              b[0], b[1], b[2], b[3]};
    if (out.size() < sizeof f) return false;
    std::memcpy(out.data(), f, sizeof f);
    n = sizeof f;
    return true;
}
constexpr TzConverter kTzGmPosition{ .key = "position", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                                     .command_id = 0x00, .fn = &tz_gm_position, .user_config = nullptr };
constexpr TzConverter kTzGmState{ .key = "state", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                                  .command_id = 0x00, .fn = &t::tz_tuya_cover_state_ruling, .user_config = &kGmDpMap };
// motor_direction: tubularMotorDirection.to = getFromLookup (word as given / lower / upper; anything else throws).
constexpr TzConverter kTzGmDirection{ .key = "motor_direction", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                                      .command_id = 0x00, .fn = &t::tz_tuya_cover_state_ruling, .user_config = &kGmDpMap };
constexpr TzConverter kTzGmDp{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                               .command_id = 0x00, .fn = &t::tz_tuya_datapoints, .user_config = &kGmDpMap };
const FzConverter* const kFz_GM25TEQ_TYZ_2_25[] = {
    &kFzGmDp,
};
const TzConverter* const kTz_GM25TEQ_TYZ_2_25[] = {
    &kTzGmPosition, &kTzGmState, &kTzGmDirection, &kTzGmDp,
};
constexpr const char* kModels_GM25TEQ_TYZ_2_25[] = { "TS0601" };
constexpr const char* kManus_GM25TEQ_TYZ_2_25[] = { "_TZE204_xtrnjaoz", "_TZE200_xtrnjaoz", "_TZE284_8whfphjv" };
}  // namespace


constexpr const char* kGmStateValues[] = {"OPEN", "CLOSE", "STOP"};
constexpr const char* kGmDirectionValues[] = {"normal", "reversed"};
constexpr Expose kAutoExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kGmStateValues, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, "Motor rotation direction", kGmDirectionValues, 2,
     ExposeCategory::Config},
};



constexpr WhiteLabel kWhiteLabels_GM25TEQ_TYZ_2_25[] = {
    {"Tuya","GM35TEQ-TYZ-2/25"},
};
extern const PreparedDefinition kDef_GM25TEQ_TYZ_2_25{
    .zigbee_models=kModels_GM25TEQ_TYZ_2_25, .zigbee_models_count=sizeof(kModels_GM25TEQ_TYZ_2_25)/sizeof(kModels_GM25TEQ_TYZ_2_25[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_GM25TEQ_TYZ_2_25, .manufacturer_names_count=sizeof(kManus_GM25TEQ_TYZ_2_25)/sizeof(kManus_GM25TEQ_TYZ_2_25[0]),
    .model="GM25TEQ-TYZ-2/25", .vendor="Moes",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_GM25TEQ_TYZ_2_25, .white_labels_count=sizeof(kWhiteLabels_GM25TEQ_TYZ_2_25)/sizeof(kWhiteLabels_GM25TEQ_TYZ_2_25[0]),
    .from_zigbee=kFz_GM25TEQ_TYZ_2_25, .from_zigbee_count=sizeof(kFz_GM25TEQ_TYZ_2_25)/sizeof(kFz_GM25TEQ_TYZ_2_25[0]),
    .to_zigbee=kTz_GM25TEQ_TYZ_2_25, .to_zigbee_count=sizeof(kTz_GM25TEQ_TYZ_2_25)/sizeof(kTz_GM25TEQ_TYZ_2_25[0]),
    // z2m tuyaBase(): the magic packet, and no binds.
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::moes
