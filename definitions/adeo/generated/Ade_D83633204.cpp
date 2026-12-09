// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Adeo 83633204 — 1-key remote control.
// W6-T7a: action as z2m (the raw 0xFE00 click frame, local decoder);
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// z2m-source: adeo.ts #83633204
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::adeo {
namespace {
namespace g = ::zhc::generic;
constexpr FzConverter cvt(const char* cluster, std::uint32_t types, std::uint16_t cmd, Direction dir, FromZigbeeFn fn) {
    return FzConverter{.family = FrameFamily::Zcl, .cluster = cluster, .type_mask = types, .command_id = cmd,
                       .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
                       .frame_flags_value = 0, .direction = dir, .fn = {.zcl_fn = fn}, .user_config = nullptr};
}
void put_action(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* s) {
    Value v{}; v.type = ValueType::StringRef; v.str = s; out.put("action", v);
}
// z2m adeo.ts: the raw 65024 frame, data[6] 1 single / 2 double / 3 hold.
bool fz_adeo_click(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_data.size() < 7) return false;
    static constexpr const char* kClicks[4] = {nullptr, "single", "double", "hold"};
    const std::uint8_t c = msg.raw_data[6];
    if (c < 1 || c > 3) return false;
    put_action(out, kClicks[c]);
    return true;
}
constexpr FzConverter kFzClick = cvt("adeo65024", type_bit(MessageType::Command), WILDCARD_CMD_ID,
                                     Direction::ClientToServer, &fz_adeo_click);
const FzConverter* const kFz[] = {
    &kFzClick,
    &g::kFzBattery,
};
constexpr const char* kModels[] = { "ZB-Remote-D0001" };
constexpr const char* kActions[] = {
    "single", "double", "hold" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure (c5rev dump).
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
}  // namespace

extern const PreparedDefinition kDef_D83633204{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="83633204", .vendor="Adeo",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
};

}  // namespace zhc::devices::adeo
