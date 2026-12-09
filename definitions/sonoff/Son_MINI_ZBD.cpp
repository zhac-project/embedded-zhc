// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: SONOFF MINI-ZBD (ZBMINIR2) relay, graduated from the generated on/off
// copy. z2m v26.133.0 (externalSwitchActions, gate zbminir2 fw >= 1.1.0): the
// external switch's `toggle` command plus double_click / long_press /
// switch_on / switch_off through eWeLink 0xFC11 attribute 0x0028
// (detachRelayActionEvent 2/3/4/5; 4 and 5 are new since v26.125.0). The
// firmware gate needs no port: older firmware never sends the attribute.
// Binds genOnOff and 0xFC11, onOff reported 1 s .. 30 min.
// z2m-source: sonoff.ts #MINI-ZBD.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::sonoff {
namespace {
constexpr ::zhc::generic::ZclWriteLookup kRelayActions[] = {
    {"double_click", 2}, {"long_press", 3}, {"switch_on", 4}, {"switch_off", 5},
};
constexpr ::zhc::generic::ZclAttrRow kActionRows[] = { { 0x0028, "action", 1, kRelayActions,
    sizeof(kRelayActions)/sizeof(kRelayActions[0]) } };
constexpr ::zhc::generic::ZclAttrMap kActionMap{ kActionRows, 1 };
constexpr FzConverter kFzRelayAction = ::zhc::generic::zcl_attr_fz("manuSpecificWoolley", &kActionMap);   // 0xFC11
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzCommandToggle,
    &kFzRelayAction,
};
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kOpts1[] = { "toggle", "double_click", "long_press", "switch_on", "switch_off" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kOpts1,
     sizeof(kOpts1)/sizeof(kOpts1[0])},
};
constexpr const char* kM[] = { "ZBMINIR2", "MINI-ZBD" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_dba5db3b4377;
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 1, 1800, 0, 0},
};
}  // namespace

extern const PreparedDefinition kDefSonoff_MINI_ZBD{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MINI-ZBD", .vendor="SONOFF",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::sonoff
