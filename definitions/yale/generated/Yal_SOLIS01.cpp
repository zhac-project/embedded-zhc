// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yale SOLIS01 — door lock, z2m lockExtend({battery: {dontDividePercentage: true}}) (definitions/_generic/lock.hpp).
// z2m fzLocal.solis_action (raw frames) not ported: the generic operation event gives `action`.
// z2m-source: yale.ts #SOLIS01
#include "definitions/_generic/lock.hpp"

namespace zhc::devices::yale {
namespace {
constexpr const char* kModels_SOLIS01[] = { "SOLIS01" };
}  // namespace

extern const PreparedDefinition kDef_SOLIS01{
    .zigbee_models=kModels_SOLIS01, .zigbee_models_count=sizeof(kModels_SOLIS01)/sizeof(kModels_SOLIS01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SOLIS01", .vendor="Yale",
    .meta=nullptr, .exposes=::zhc::generic::kExposesLockExtend, .exposes_count=sizeof(::zhc::generic::kExposesLockExtend)/sizeof(::zhc::generic::kExposesLockExtend[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=::zhc::generic::kFzLockExtendNoDivide, .from_zigbee_count=sizeof(::zhc::generic::kFzLockExtendNoDivide)/sizeof(::zhc::generic::kFzLockExtendNoDivide[0]),
    .to_zigbee=::zhc::generic::kTzLockExtend, .to_zigbee_count=sizeof(::zhc::generic::kTzLockExtend)/sizeof(::zhc::generic::kTzLockExtend[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=::zhc::generic::kBindLockExtend, .bindings_count=sizeof(::zhc::generic::kBindLockExtend)/sizeof(::zhc::generic::kBindLockExtend[0]),
    .reports=::zhc::generic::kReportLockExtend, .reports_count=sizeof(::zhc::generic::kReportLockExtend)/sizeof(::zhc::generic::kReportLockExtend[0]),
};

}  // namespace zhc::devices::yale
