// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: TERNCY WS01 wall-switch family — uses shared terncy converters (z2m v26.139.0 parity).
//
// All one shape: N relay endpoints (l1..lN on ZCL endpoints 1..N) plus the button actions and the
// per-gang switch configuration on the AduroSmart manufacturer cluster 0xFCCC.
//
//   TERNCY-WS01-D1..D4  neutral-wire switches, 1..4 gang
//   TERNCY-WS01-S1..S4  no-neutral switches, 1..4 gang (S4 = kDef_TERNCY_WS01; it was a generated
//                       copy named "TERNCY-WS01" with the relays only)
//
// z2m-source: terncy.ts #TERNCY-WS01-S1 .. #TERNCY-WS01-D4 #TERNCY-WS07-D3
//   fromZigbee [fzLocal.ws01_action, fzLocal.ws01_switch_config],
//   toZigbee [tzLocal.ws01_operation_mode, ws01_wireless_led_status, ws01_led_feedback_mode],
//   exposes ws01Exposes(N), extend [addClusterAduroSmart, m.deviceEndpoints(WS01_ENDPOINTS),
//   m.onOff({endpointNames: ["l1" … "lN"]})], meta {multiEndpoint}
//
// Per gang: state_lN, power_on_behavior_lN (m.onOff), operation_mode_lN, wireless_led_status_lN,
// led_feedback_mode_lN (decoded; written from the hub's coordinator endpoint 110 — needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110); see terncy/_shared.hpp). Buttons: `action`
// (single_l1 … release_l4 — z2m lists and decodes endpoints 1-4 whatever the gang count) and
// action_duration.
// Configure: m.onOff binds genOnOff and reports onOff {0, 65000, 1} on every gang.
#include "definitions/_generic/_shared.hpp"
#include "definitions/terncy/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::terncy {
namespace {
namespace t = ::zhc::terncy;

const FzConverter* const kFz_WS01[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzPowerOnBehavior1,
    &t::kFzTerncyWs01Action,
    &t::kFzTerncyWs01Config,
};
const TzConverter* const kTz_WS01[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzPowerOnBehavior1,
    &t::kTzTerncyWs01OperationMode,
    &t::kTzTerncyWs01WirelessLedStatus,
    &t::kTzTerncyWs01LedFeedbackMode,   // cfgButtonLedPolarity, from source endpoint 110: needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110)
};

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValues;   // off / on / toggle / previous
#define GANG(l) \
    {"state_" l, ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0}, \
    {"power_on_behavior_" l, ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"operation_mode_" l, ExposeType::Enum, Access::StateSet, nullptr, "Control relay or act as wireless switch", \
     t::kTerncyWs01OperationModeValues, \
     sizeof(t::kTerncyWs01OperationModeValues) / sizeof(t::kTerncyWs01OperationModeValues[0]), ExposeCategory::Config}, \
    {"wireless_led_status_" l, ExposeType::Enum, Access::StateSet, nullptr, "LED state while in wireless switch mode", \
     t::kTerncyWs01LedStatusValues, \
     sizeof(t::kTerncyWs01LedStatusValues) / sizeof(t::kTerncyWs01LedStatusValues[0]), ExposeCategory::Config}, \
    {"led_feedback_mode_" l, ExposeType::Enum, Access::StateSet, nullptr, "Relay-mode LED feedback relation", \
     t::kTerncyWs01LedFeedbackValues, \
     sizeof(t::kTerncyWs01LedFeedbackValues) / sizeof(t::kTerncyWs01LedFeedbackValues[0]), ExposeCategory::Config}
#define BUTTONS \
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", \
     t::kTerncyWs01Actions, sizeof(t::kTerncyWs01Actions) / sizeof(t::kTerncyWs01Actions[0])}, \
    {"action_duration", ExposeType::Numeric, Access::State, "s", "Triggered action duration in seconds", nullptr, 0}
#define ONOFF_REPORT(ep) {ep, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0}

static constexpr const auto& kEndpoints1 = ::zhc::shared_tables::kTbl_EndpointLabel_6f975611f8bf;
static constexpr const auto& kEndpoints2 = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
static constexpr const auto& kEndpoints3 = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
static constexpr const auto& kEndpoints4 = ::zhc::shared_tables::kTbl_EndpointLabel_9a8d3146e983;
constexpr Expose kExposes1[] = { GANG("l1"), BUTTONS };
constexpr Expose kExposes2[] = { GANG("l1"), GANG("l2"), BUTTONS };
constexpr Expose kExposes3[] = { GANG("l1"), GANG("l2"), GANG("l3"), BUTTONS };
constexpr Expose kExposes4[] = { GANG("l1"), GANG("l2"), GANG("l3"), GANG("l4"), BUTTONS };
// TERNCY-WS07-D3 (3 gangs): ws07_action decodes endpoints 1-3 only, so its action list stops at l3.
constexpr const char* kWs07Actions[] = {
    "single_l1", "double_l1", "triple_l1", "quadruple_l1", "5_click_l1", "6_click_l1", "7_click_l1", "hold_l1",
    "release_l1",
    "single_l2", "double_l2", "triple_l2", "quadruple_l2", "5_click_l2", "6_click_l2", "7_click_l2", "hold_l2",
    "release_l2",
    "single_l3", "double_l3", "triple_l3", "quadruple_l3", "5_click_l3", "6_click_l3", "7_click_l3", "hold_l3",
    "release_l3",
};
constexpr Expose kExposesWs07[] = {
    GANG("l1"), GANG("l2"), GANG("l3"),
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kWs07Actions,
     sizeof(kWs07Actions) / sizeof(kWs07Actions[0])},
    {"action_duration", ExposeType::Numeric, Access::State, "s", "Triggered action duration in seconds", nullptr, 0} };
constexpr FingerprintPair kFpWs07[] = { {"TERNCY-WS07-D3", "Xiaoyan"} };
static constexpr const auto& kBindings1 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kBindings2 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kBindings3 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kBindings4 = ::zhc::shared_tables::kTbl_BindingSpec_226d2c4285c2;
constexpr ReportingSpec kReports1[] = { ONOFF_REPORT(1) };
constexpr ReportingSpec kReports2[] = { ONOFF_REPORT(1), ONOFF_REPORT(2) };
constexpr ReportingSpec kReports3[] = { ONOFF_REPORT(1), ONOFF_REPORT(2), ONOFF_REPORT(3) };
constexpr ReportingSpec kReports4[] = { ONOFF_REPORT(1), ONOFF_REPORT(2), ONOFF_REPORT(3), ONOFF_REPORT(4) };
#undef GANG
#undef BUTTONS
#undef ONOFF_REPORT

constexpr const char* kModels_D1[] = { "TERNCY-WS01-D1" };
constexpr const char* kModels_D2[] = { "TERNCY-WS01-D2" };
constexpr const char* kModels_D3[] = { "TERNCY-WS01-D3" };
constexpr const char* kModels_D4[] = { "TERNCY-WS01-D4" };
constexpr const char* kModels_S1[] = { "TERNCY-WS01-S1" };
constexpr const char* kModels_S2[] = { "TERNCY-WS01-S2" };
constexpr const char* kModels_S3[] = { "TERNCY-WS01-S3" };
constexpr const char* kModels_S4[] = { "TERNCY-WS01-S4" };
}  // namespace

// One WS01 definition: zigbeeModel `models`, z2m model `name`, `n` gangs.
#define WS01_DEF(sym, models, name, n) \
    extern const PreparedDefinition sym{ \
        .zigbee_models=models, .zigbee_models_count=sizeof(models)/sizeof(models[0]), \
        .manufacturer_name_prefix=nullptr, \
        .manufacturer_names=nullptr, .manufacturer_names_count=0, \
        .model=name, .vendor="TERNCY", \
        .meta=nullptr, .exposes=kExposes##n, .exposes_count=sizeof(kExposes##n)/sizeof(kExposes##n[0]), \
        .white_labels=nullptr, .white_labels_count=0, \
        .from_zigbee=kFz_WS01, .from_zigbee_count=sizeof(kFz_WS01)/sizeof(kFz_WS01[0]), \
        .to_zigbee=kTz_WS01, .to_zigbee_count=sizeof(kTz_WS01)/sizeof(kTz_WS01[0]), \
        .configure=nullptr, .on_event=nullptr, \
        .bindings=kBindings##n, .bindings_count=sizeof(kBindings##n)/sizeof(kBindings##n[0]), \
        .reports=kReports##n, .reports_count=sizeof(kReports##n)/sizeof(kReports##n[0]), \
        .endpoint_map=kEndpoints##n, .endpoint_map_count=sizeof(kEndpoints##n)/sizeof(kEndpoints##n[0]), \
    };
WS01_DEF(kDef_TERNCY_WS01_D1, kModels_D1, "TERNCY-WS01-D1", 1)
WS01_DEF(kDef_TERNCY_WS01_D2, kModels_D2, "TERNCY-WS01-D2", 2)
WS01_DEF(kDef_TERNCY_WS01_D3, kModels_D3, "TERNCY-WS01-D3", 3)
WS01_DEF(kDef_TERNCY_WS01_D4, kModels_D4, "TERNCY-WS01-D4", 4)
WS01_DEF(kDef_TERNCY_WS01_S1, kModels_S1, "TERNCY-WS01-S1", 1)
WS01_DEF(kDef_TERNCY_WS01_S2, kModels_S2, "TERNCY-WS01-S2", 2)
WS01_DEF(kDef_TERNCY_WS01_S3, kModels_S3, "TERNCY-WS01-S3", 3)
WS01_DEF(kDef_TERNCY_WS01, kModels_S4, "TERNCY-WS01-S4", 4)
#undef WS01_DEF

// TERNCY-WS07-D3 (z2m: fingerprint TERNCY-WS07-D3 / Xiaoyan; fzLocal.ws07_action = ws01_action over endpoints
// 1-3; tzLocal.ws07_* = the ws01 writers; m.onOff l1..l3). z2m decodes no switch-configuration report for it
// (the settings' state comes from the writes); the ws01 decoder of the same attributes is kept so a report or
// read keeps them right. led_feedback_mode_lN is written from the hub's coordinator endpoint 110 — needs hub firmware that registers it (zhac-wired-core feat/coordinator-ep110) (z2m srcEndpoint: 110; access round 2026-12-14, owner follow-up 2026-12-15).
extern const PreparedDefinition kDef_TERNCY_WS07_D3{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="TERNCY-WS07-D3", .vendor="TERNCY",
    .meta=nullptr, .exposes=kExposesWs07, .exposes_count=sizeof(kExposesWs07)/sizeof(kExposesWs07[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_WS01, .from_zigbee_count=sizeof(kFz_WS01)/sizeof(kFz_WS01[0]),
    .to_zigbee=kTz_WS01, .to_zigbee_count=sizeof(kTz_WS01)/sizeof(kTz_WS01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings3, .bindings_count=sizeof(kBindings3)/sizeof(kBindings3[0]),
    .reports=kReports3, .reports_count=sizeof(kReports3)/sizeof(kReports3[0]),
    .endpoint_map=kEndpoints3, .endpoint_map_count=sizeof(kEndpoints3)/sizeof(kEndpoints3[0]),
    .fingerprints=kFpWs07, .fingerprints_count=sizeof(kFpWs07)/sizeof(kFpWs07[0]),
};

}  // namespace zhc::devices::terncy
