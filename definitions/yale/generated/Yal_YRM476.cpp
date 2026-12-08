// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Yale YRM476 — door lock, z2m m.battery() + m.lock({pinCodeCount: 250}) (definitions/_generic/lock.hpp).
// z2m-source: yale.ts #YRM476
#include "definitions/_generic/lock.hpp"

namespace zhc::devices::yale {
namespace {
constexpr const char* kModels_YRM476[] = { "YRM476 TS BLE" };
}  // namespace

extern const PreparedDefinition kDef_YRM476{
    .zigbee_models=kModels_YRM476, .zigbee_models_count=sizeof(kModels_YRM476)/sizeof(kModels_YRM476[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="YRM476", .vendor="Yale",
    .meta=nullptr, .exposes=::zhc::generic::kExposesBatteryLock, .exposes_count=sizeof(::zhc::generic::kExposesBatteryLock)/sizeof(::zhc::generic::kExposesBatteryLock[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=::zhc::generic::kFzLockExtend, .from_zigbee_count=sizeof(::zhc::generic::kFzLockExtend)/sizeof(::zhc::generic::kFzLockExtend[0]),
    .to_zigbee=::zhc::generic::kTzLockExtend, .to_zigbee_count=sizeof(::zhc::generic::kTzLockExtend)/sizeof(::zhc::generic::kTzLockExtend[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=::zhc::generic::kBindLockExtend, .bindings_count=sizeof(::zhc::generic::kBindLockExtend)/sizeof(::zhc::generic::kBindLockExtend[0]),
    .reports=::zhc::generic::kReportBatteryLock, .reports_count=sizeof(::zhc::generic::kReportBatteryLock)/sizeof(::zhc::generic::kReportBatteryLock[0]),
};

}  // namespace zhc::devices::yale
