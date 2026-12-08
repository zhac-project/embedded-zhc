// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Orvibo SE21 — Smart emergency button.
// W6-T7a: action as z2m (ssIasZone status change → off / single / double / hold);
// the generated `state` expose + genOnOff state / write converters are gone (z2m has none).
// z2m-source: orvibo.ts #SE21
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::orvibo {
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
// z2m fz.command_status_change_notification_action: zonestatus 0 off / 1 single / 2 double / 3 hold.
bool fz_se21(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.raw_body.size() < 2) return false;
    static constexpr const char* kWords[4] = {"off", "single", "double", "hold"};
    const unsigned zs = static_cast<unsigned>(msg.raw_body[0] | (msg.raw_body[1] << 8));
    if (zs > 3) return false;
    put_action(out, kWords[zs]);
    return true;
}
constexpr FzConverter kFzStatusAction = cvt("ssIasZone", type_bit(MessageType::Command), 0x00,
                                            Direction::ServerToClient, &fz_se21);
const FzConverter* const kFz[] = {
    &kFzStatusAction,
};
constexpr const char* kModels[] = { "72bd56c539ca4c7fba73a9be0ae0d19f" };
constexpr const char* kActions[] = {
    "off", "single", "double", "hold" };
constexpr Expose kExp[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
// z2m configure binds nothing (the remote sends to its group / the coordinator).
}  // namespace

extern const PreparedDefinition kDef_SE21{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SE21", .vendor="Orvibo",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=nullptr, .bindings_count=0,
};

}  // namespace zhc::devices::orvibo
