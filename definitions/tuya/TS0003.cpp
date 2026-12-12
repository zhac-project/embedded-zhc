// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0003 3-gang switch — the fallback for every TS0003 manufacturer no
// fingerprint-specific definition lists.
// z2m-source: tuya.ts #TS0003  (zigbeeModel ["TS0003"], z2m's default TS0003 definition)
//   m.deviceEndpoints({left: 1, center: 2, right: 3}), m.onOff({endpointNames, powerOnBehavior: false})
//   configure: tuya.configureMagicPacket; m.onOff binds genOnOff and reports onOff {0, MAX, 1} on each
//   endpoint (setupAttributes). meta.disableDefaultResponse: no hub equivalent.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"   // magic packet
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kFz = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTz = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels[] = { "TS0003" };
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_cf64c38ebd0f;
static constexpr const auto& kExposes = ::zhc::shared_tables::kTbl_Expose_0f6e49f3a57d;
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_924463528152;
}  // namespace

constexpr WhiteLabel kWhiteLabels_TS0003[] = {
    {"Tuya","TS0003_1"},
    {"Zemismart","TB26-3"},
    {"BSEED","TS0003"},
};
extern const PreparedDefinition kDefTS0003{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0003",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0003, .white_labels_count=sizeof(kWhiteLabels_TS0003)/sizeof(kWhiteLabels_TS0003[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints,.endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .power_source_when_unknown=0x01,
};
}  // namespace zhc::devices::tuya
