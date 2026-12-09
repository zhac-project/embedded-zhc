// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: easyiot ZB-WC02 Dooya curtain motor controller (new in z2m v26.139.0, fingerprint
// ZB-WC02 + easyiot). m.windowCovering lift: position from currentPositionLiftPercentage,
// open / close / stop and go-to-position; lift reported 1 s .. MAX on change 1.
// The Dooya serial pass-through over seTunneling (W6-T7b5, easyiot/_shared.cpp): last_received_command (the device's
// transferData as hex) and send_command (hex text, tunnel 0). Not exposed (z2m has the converter in toZigbee but no
// expose): rs485_config.
// z2m-source: easyiot.ts #ZB-WC02.
#include "definitions/easyiot/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::easyiot {
namespace {
const FzConverter* const kFz[] = { &::zhc::generic::kFzCoverPositionTiltZ2m, &kFzEasyiotTunnelReceived,
                                   &kFzEasyiotTunnelReceivedC2S };
const TzConverter* const kTz[] = { &::zhc::generic::kTzCoverPositionZ2m, &::zhc::generic::kTzCoverState,
                                   &kTzEasyiotSendCommand };
constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kCoverStates,   // z2m e.cover_position(): state + set
     sizeof(kCoverStates) / sizeof(kCoverStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"last_received_command", ExposeType::String, Access::State, nullptr, "Received dooya curtain command", nullptr, 0},
    {"send_command", ExposeType::String, Access::Set, nullptr,
     "Send the Dooya unified serial protocol to set non-standard functions, such as travel limits, etc. This protocol "
     "is provided by Dooya.", nullptr, 0},
};
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_90d30210627a;
static constexpr const auto& kRep = ::zhc::shared_tables::kTbl_ReportingSpec_fb2cf34c514e;
constexpr const char* kModels[] = { "ZB-WC02" };
constexpr const char* kManus[] = { "easyiot" };
}  // namespace

extern const PreparedDefinition kDef_ZB_WC02{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="ZB-WC02", .vendor="Easyiot",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::easyiot
