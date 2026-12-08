// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yale YRD256HA20BP — door lock, z2m lockExtend() (definitions/_generic/lock.hpp).
// z2m-source: yale.ts #YRD256HA20BP
#include "definitions/_generic/lock.hpp"

namespace zhc::devices::yale {
namespace {
constexpr const char* kModels_YRD256HA20BP[] = { "YRD256 TSDB", "YRD256L TSDB" };
}  // namespace

extern const PreparedDefinition kDef_YRD256HA20BP{
    .zigbee_models=kModels_YRD256HA20BP, .zigbee_models_count=sizeof(kModels_YRD256HA20BP)/sizeof(kModels_YRD256HA20BP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YRD256HA20BP", .vendor="Yale",
    .meta=nullptr, .exposes=::zhc::generic::kExposesLockExtend, .exposes_count=sizeof(::zhc::generic::kExposesLockExtend)/sizeof(::zhc::generic::kExposesLockExtend[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=::zhc::generic::kFzLockExtend, .from_zigbee_count=sizeof(::zhc::generic::kFzLockExtend)/sizeof(::zhc::generic::kFzLockExtend[0]),
    .to_zigbee=::zhc::generic::kTzLockExtend, .to_zigbee_count=sizeof(::zhc::generic::kTzLockExtend)/sizeof(::zhc::generic::kTzLockExtend[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=::zhc::generic::kBindLockExtend, .bindings_count=sizeof(::zhc::generic::kBindLockExtend)/sizeof(::zhc::generic::kBindLockExtend[0]),
    .reports=::zhc::generic::kReportLockExtend, .reports_count=sizeof(::zhc::generic::kReportLockExtend)/sizeof(::zhc::generic::kReportLockExtend[0]),
};

}  // namespace zhc::devices::yale
