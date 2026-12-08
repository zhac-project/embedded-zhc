// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yale YAYRD256HA2619 — door lock, z2m lockExtend({}, false) (definitions/_generic/lock.hpp).
// z2m fzLocal.c4_lock_operation_event (genAlarms alarm codes) not ported.
// z2m-source: yale.ts #YAYRD256HA2619
#include "definitions/_generic/lock.hpp"

namespace zhc::devices::yale {
namespace {
constexpr const char* kModels_YAYRD256HA2619[] = { "YRD256-TSDB" };
// lockExtend({}, false): no lockState report.
constexpr ReportingSpec kReports[] = {
    ::zhc::generic::kReportLockExtend[1], ::zhc::generic::kReportLockExtend[2]};
}  // namespace

extern const PreparedDefinition kDef_YAYRD256HA2619{
    .zigbee_models=kModels_YAYRD256HA2619, .zigbee_models_count=sizeof(kModels_YAYRD256HA2619)/sizeof(kModels_YAYRD256HA2619[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YAYRD256HA2619", .vendor="Yale",
    .meta=nullptr, .exposes=::zhc::generic::kExposesLockExtend, .exposes_count=sizeof(::zhc::generic::kExposesLockExtend)/sizeof(::zhc::generic::kExposesLockExtend[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=::zhc::generic::kFzLockExtend, .from_zigbee_count=sizeof(::zhc::generic::kFzLockExtend)/sizeof(::zhc::generic::kFzLockExtend[0]),
    .to_zigbee=::zhc::generic::kTzLockExtend, .to_zigbee_count=sizeof(::zhc::generic::kTzLockExtend)/sizeof(::zhc::generic::kTzLockExtend[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=::zhc::generic::kBindLockExtend, .bindings_count=sizeof(::zhc::generic::kBindLockExtend)/sizeof(::zhc::generic::kBindLockExtend[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};

}  // namespace zhc::devices::yale
