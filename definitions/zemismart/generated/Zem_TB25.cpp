// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Zemismart TB25 smart light switch and socket, 2 gang with neutral — hand port of the
// generated copy.
// z2m-source: zemismart.ts #TB25  (fingerprint TS0003 / _TZ3000_vjhcenzo, _TZ3000_f09j9qjb)
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["left", "center", "right"]})
//   endpoint {left: 1, center: 2, right: 3}, meta {multiEndpoint}
//   configure: tuya.configureMagicPacket; bind genOnOff + reporting.onOff {0, 1 h, 0} on 1-3
//
// state_left / _center / _right; power_on_behavior (genOnOff moesStartUpOnOff 0x8002) bare, as z2m
// exposes it (ruling W2-T1).
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::zemismart {
namespace {
static constexpr const auto& kFz_TB25 = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTz_TB25 = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kModels_TB25[] = { "TS0003" };
constexpr const char* kManus_TB25[] = { "_TZ3000_vjhcenzo", "_TZ3000_f09j9qjb" };
static constexpr const auto& kEndpoints_TB25 = ::zhc::shared_tables::kTbl_EndpointLabel_cf64c38ebd0f;
constexpr const char* kSkip_TB25[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes_TB25[] = {
    {"state_left", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_center", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_right", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_TB25 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
static constexpr const auto& kReports_TB25 = ::zhc::shared_tables::kTbl_ReportingSpec_36cbdd4d71b2;
}  // namespace

extern const PreparedDefinition kDef_TB25{
    .zigbee_models=kModels_TB25, .zigbee_models_count=sizeof(kModels_TB25)/sizeof(kModels_TB25[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TB25, .manufacturer_names_count=sizeof(kManus_TB25)/sizeof(kManus_TB25[0]),
    .model="TB25", .vendor="Zemismart",
    .meta=nullptr, .exposes=kExposes_TB25, .exposes_count=sizeof(kExposes_TB25)/sizeof(kExposes_TB25[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_TB25, .from_zigbee_count=sizeof(kFz_TB25)/sizeof(kFz_TB25[0]),
    .to_zigbee=kTz_TB25, .to_zigbee_count=sizeof(kTz_TB25)/sizeof(kTz_TB25[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_TB25, .bindings_count=sizeof(kBindings_TB25)/sizeof(kBindings_TB25[0]),
    .reports=kReports_TB25, .reports_count=sizeof(kReports_TB25)/sizeof(kReports_TB25[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_TB25, .endpoint_map_count=sizeof(kEndpoints_TB25)/sizeof(kEndpoints_TB25[0]),
    .endpoint_skip_keys=kSkip_TB25, .endpoint_skip_keys_count=sizeof(kSkip_TB25)/sizeof(kSkip_TB25[0]),
};

}  // namespace zhc::devices::zemismart
