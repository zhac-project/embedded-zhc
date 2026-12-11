// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart ZM-RM02 — Smart 6 key scene switch.
// W6-T7a: action / battery as z2m (legacy.ZMRM02 datapoints, local decoder) + the Tuya time sync;
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// z2m-source: zemismart.ts #ZM-RM02
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"

namespace zhc::devices::zemismart {
namespace {
namespace g = ::zhc::generic;
// z2m legacy.ZMRM02: the first datapoint — dp 10 battery, dp 1..6 button_<dp>_ + 0 single / 1 double / 2 hold.
bool fz_rm02(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
             RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    static constexpr const char* kWords[6][3] = {
        {"button_1_single", "button_1_double", "button_1_hold"}, {"button_2_single", "button_2_double", "button_2_hold"},
        {"button_3_single", "button_3_double", "button_3_hold"}, {"button_4_single", "button_4_double", "button_4_hold"},
        {"button_5_single", "button_5_double", "button_5_hold"}, {"button_6_single", "button_6_double", "button_6_hold"}};
    if (dps.empty() || dps[0].value.empty()) return false;
    const TuyaDpRecord& d = dps[0];
    std::uint32_t v = 0;   // getDataValue: value (4 bytes) / enum / bool (1 byte), big-endian
    for (std::size_t i = 0; i < d.value.size() && i < 4; ++i) v = (v << 8) | d.value[i];
    if (d.dp_id == 10) {
        Value b{}; b.type = ValueType::Uint; b.u = v;
        out.put("battery", b);
        return true;
    }
    if (d.dp_id < 1 || d.dp_id > 6 || v > 2) return false;
    Value a{}; a.type = ValueType::StringRef; a.str = kWords[d.dp_id - 1][v];
    out.put("action", a);
    return true;
}
constexpr FzConverter kFzRm02{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.tuya_fn = &fz_rm02}, .user_config = nullptr};
const FzConverter* const kFz[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime, &kFzRm02,
};
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE200_zqtiam4u" };
constexpr const char* kActions[] = {
    "button_1_hold", "button_1_single", "button_1_double", "button_2_hold",
    "button_2_single", "button_2_double", "button_3_hold", "button_3_single",
    "button_3_double", "button_4_hold", "button_4_single", "button_4_double",
    "button_5_hold", "button_5_single", "button_5_double", "button_6_hold",
    "button_6_single", "button_6_double" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure binds nothing (the remote sends to its group / the coordinator).
}  // namespace

extern const PreparedDefinition kDef_ZM_RM02{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZM-RM02", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

}  // namespace zhc::devices::zemismart
