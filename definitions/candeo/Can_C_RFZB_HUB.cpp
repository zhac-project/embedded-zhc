// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Candeo C-RFZB-HUB Kinetic RF to Zigbee gateway.
// z2m: fingerprint C-RFZB-HUB / Candeo; fzLocal.kinetic_rf_button_multi_press on genOnOff onOff reports: with its
//   default option (actions "single") every report publishes button_<endpoint>_single_pressed at once; the action
//   expose lists buttons 1-10 x single / double / triple / quadruple / quintuple. No configure.
// Deferred: the multi-press counting z2m does when the device option `actions` enables double..quintuple — it needs
//   per-device options and a timer to publish from; the hub has neither, so the default (single) applies.
// z2m-source: candeo.ts #C-RFZB-HUB
#include <cstdio>

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/dispatch.hpp"

namespace zhc::devices::candeo {
namespace {
bool fz_kinetic(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext& ctx,
                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!msg.payload.find("0")) return false;   // onOff
    char buf[32];
    const int n = std::snprintf(buf, sizeof(buf), "button_%u_single_pressed", unsigned(msg.src_endpoint));
    const char* s = ctx.alloc_str(buf, static_cast<std::size_t>(n));
    if (!s) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = s;
    return out.put("action", v);
}
constexpr FzConverter kFzKinetic{
    .family = FrameFamily::Zcl, .cluster = "genOnOff",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .zcl_fn = fz_kinetic }, .user_config = nullptr };
const FzConverter* const kFz[] = { &kFzKinetic };
#define B(n) "button_" #n "_single_pressed", "button_" #n "_double_pressed", "button_" #n "_triple_pressed", \
    "button_" #n "_quadruple_pressed", "button_" #n "_quintuple_pressed"
constexpr const char* kActions[] = { B(1), B(2), B(3), B(4), B(5), B(6), B(7), B(8), B(9), B(10) };
#undef B
constexpr Expose kExp[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr FingerprintPair kFp[] = { {"C-RFZB-HUB", "Candeo"} };
}  // namespace

extern const PreparedDefinition kDef_C_RFZB_HUB{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="C-RFZB-HUB", .vendor="Candeo",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .fingerprints=kFp, .fingerprints_count=sizeof(kFp)/sizeof(kFp[0]),
};

}  // namespace zhc::devices::candeo
