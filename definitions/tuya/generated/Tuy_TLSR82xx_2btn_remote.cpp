// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Telink TLSR82xx_2btn_remote — 2 button remote, z2m tuya.ts:28956-28979.
// fzLocal.TLSR82xxAction (tuya.ts:1863-1872): a genOnOff attribute report OR read response carrying onOff is the button press: action on_<endpoint> /
// off_<endpoint> (onOff === 1 is on); fz.battery; binds genOnOff on endpoints 1 and 2, no tuyaBase (no magic packet). The generated `state` expose +
// kTzOnOff and `voltage` are gone (z2m has none).
// MATCH: z2m's fingerprint is {modelID TLSR82xx, manufacturerName TELINK, applicationVersion 0, endpoint 1 {profile 260, device 0, in [0, 3, 1, 6], out
// [4, 5, 4096]}, endpoint 2 {profile 260, device 0, in [0, 3, 6], out []}} (tuya.ts:28957-28966); other TLSR82xx definitions (EGLO 99106, TNCE_CLIMATE, AwoX,
// Aubor) are told apart from it by their endpoints. The hub passes the model id, the manufacturer name and the Basic applicationVersion to find_definition,
// NOT the endpoint list (zhac_adapter.cpp), and a layout that names endpoints never matches without them: so the fingerprint here is the version alone (an
// EndpointLayout without endpoints, as ZXB3-125 and HOBEIAN ZG-101Z/D). What it can tell: a TELINK / TLSR82xx device whose application version is not 0, or that
// the hub has not learned yet, is NOT this remote (it was every TELINK device). What it cannot: another TELINK / TLSR82xx device at version 0 with other endpoints.
// z2m-source: tuya.ts #TLSR82xx_2btn_remote.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {
bool fz_btn(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // onOff (attribute 0, decoded under the key "0") of an attribute report or a read response; z2m: `onOff === 1` is on.
    static constexpr const char* kWords[2][2] = {{"off_1", "on_1"}, {"off_2", "on_2"}};
    if (msg.src_endpoint < 1 || msg.src_endpoint > 2) return false;
    const Value* v = msg.payload.find("0");
    if (!v) return false;
    bool on;
    if (v->type == ValueType::Bool) on = v->b;
    else if (v->type == ValueType::Uint) on = v->u == 1;
    else return false;
    Value w{}; w.type = ValueType::StringRef; w.str = kWords[msg.src_endpoint - 1][on ? 1 : 0];
    out.put("action", w);
    return true;
}
constexpr FzConverter kFzButton{
    .family = FrameFamily::Zcl, .cluster = "genOnOff",
    .type_mask = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = Direction::ServerToClient, .fn = {.zcl_fn = fz_btn}, .user_config = nullptr};
const FzConverter* const kFz_TLSR82xx_2btn_remote[] = {
    &kFzButton,
    &::zhc::generic::kFzBattery,
};
constexpr const char* kActions[] = { "on_1", "off_1", "on_2", "off_2" };
constexpr EndpointLayout kApp0{ nullptr, 0, 0 };
constexpr FingerprintPair kFp_TLSR82xx_2btn_remote[] = { {"TLSR82xx", "TELINK", &kApp0} };

}  // namespace


// z2m's list and order: e.battery(), e.action([...]) (exposes.ts battery 0..100 diagnostic).
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0]), ExposeCategory::Diagnostic},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;

extern const PreparedDefinition kDef_TLSR82xx_2btn_remote{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TLSR82xx_2btn_remote", .vendor="Telink",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TLSR82xx_2btn_remote, .from_zigbee_count=sizeof(kFz_TLSR82xx_2btn_remote)/sizeof(kFz_TLSR82xx_2btn_remote[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .fingerprints=kFp_TLSR82xx_2btn_remote, .fingerprints_count=sizeof(kFp_TLSR82xx_2btn_remote)/sizeof(kFp_TLSR82xx_2btn_remote[0]),
};

}  // namespace zhc::devices::tuya
