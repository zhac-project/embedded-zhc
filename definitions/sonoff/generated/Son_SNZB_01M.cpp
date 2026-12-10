// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF SNZB-01M four-way wireless button — hand-kept since the SONOFF/MiBoxer parity round (2026-12-10).
// z2m: fzLocal.key_action_event on the custom cluster customSonoffSnzb01m (0xFC12, no manufacturer code): attribute
// keyActionEvent 0x0000 (UINT8) of a report or read response, 1 single / 2 double / 3 long / 4 triple, published as
// `action` = `<event>_button_<source endpoint>` (the four buttons are endpoints 1-4); m.battery({percentage: true,
// percentageReporting: true}): the percentage reported {1 h, MAX, 10} and read, no voltage.
// z2m-source: sonoff.ts #SNZB-01M.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/sonoff/ewelink.hpp"

namespace zhc::devices::sonoff {
namespace {
// Index (button - 1) * 4 + (event - 1): the expose's values and the converter's output (z2m's order).
constexpr const char* kActions[16] = {
    "single_button_1", "double_button_1", "long_button_1", "triple_button_1",
    "single_button_2", "double_button_2", "long_button_2", "triple_button_2",
    "single_button_3", "double_button_3", "long_button_3", "triple_button_3",
    "single_button_4", "double_button_4", "long_button_4", "triple_button_4",
};

bool fz_key_action_event(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("0");   // keyActionEvent
    if (!v || v->type != ValueType::Uint || v->u < 1 || v->u > 4 || msg.src_endpoint < 1 || msg.src_endpoint > 4)
        return false;   // z2m's getFromLookup throws on an unknown event; a fifth endpoint does not exist
    Value o{};
    o.type = ValueType::StringRef;
    o.str = kActions[(msg.src_endpoint - 1) * 4 + (v->u - 1)];
    return out.put("action", o);
}

constexpr FzConverter kFzKeyAction{
    .family            = FrameFamily::Zcl,
    .cluster           = "customSonoffSnzb01m",   // 0xFC12 (cluster_names.hpp kVendorClusters)
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_key_action_event },
    .user_config       = nullptr,
};
const FzConverter* const kFz_SNZB_01M[] = { &kFzKeyAction, &::zhc::generic::kFzBattery };

constexpr const char* kModels_SNZB_01M[] = { "SNZB-01M" };

constexpr Expose kAutoExposes[] = {
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions)/sizeof(kActions[0]), ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};

constexpr ReportingSpec kReports[] = { {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0} };
constexpr ConfigStep kReads[] = { ::zhc::sonoff::kEwReadPctStep };
}  // namespace

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;   // genPowerCfg

extern const PreparedDefinition kDef_SNZB_01M{
    .zigbee_models=kModels_SNZB_01M, .zigbee_models_count=sizeof(kModels_SNZB_01M)/sizeof(kModels_SNZB_01M[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SNZB-01M", .vendor="SONOFF",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SNZB_01M, .from_zigbee_count=sizeof(kFz_SNZB_01M)/sizeof(kFz_SNZB_01M[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kReads, .config_steps_count=sizeof(kReads)/sizeof(kReads[0]),
};

}  // namespace zhc::devices::sonoff
