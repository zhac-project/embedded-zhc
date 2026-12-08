// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yale YDF40 — door lock, z2m lockExtend({battery: {dontDividePercentage: true}}, {max: 900}, ["closuresDoorLock"]) (definitions/_generic/lock.hpp).
// z2m-source: yale.ts #YDF40
#include "definitions/_generic/lock.hpp"

namespace zhc::devices::yale {
namespace {
constexpr const char* kModels_YDF40[] = { "c700000202", "06ffff2029" };
// lockExtend(…, {max: 900}, ["closuresDoorLock"]): lockState max 900 s, closuresDoorLock bound alone.
constexpr ReportingSpec kReports[] = {
    {1, 0x0101, 0x0000, 0x30, 0, 900, 0, 0},
    ::zhc::generic::kReportLockExtend[1], ::zhc::generic::kReportLockExtend[2]};
constexpr BindingSpec kBindings[] = {{1, 0x0101}};
}  // namespace

extern const PreparedDefinition kDef_YDF40{
    .zigbee_models=kModels_YDF40, .zigbee_models_count=sizeof(kModels_YDF40)/sizeof(kModels_YDF40[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YDF40", .vendor="Yale",
    .meta=nullptr, .exposes=::zhc::generic::kExposesLockExtend, .exposes_count=sizeof(::zhc::generic::kExposesLockExtend)/sizeof(::zhc::generic::kExposesLockExtend[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=::zhc::generic::kFzLockExtendNoDivide, .from_zigbee_count=sizeof(::zhc::generic::kFzLockExtendNoDivide)/sizeof(::zhc::generic::kFzLockExtendNoDivide[0]),
    .to_zigbee=::zhc::generic::kTzLockExtend, .to_zigbee_count=sizeof(::zhc::generic::kTzLockExtend)/sizeof(::zhc::generic::kTzLockExtend[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
};

}  // namespace zhc::devices::yale
