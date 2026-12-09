// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Lidl HG06338 — per-gang hand port (z2m v26.139.0 parity).
// Silvercrest 3 gang switch, with 4 USB (EU, FR, CZ, BS)
// z2m-source: lidl.ts #HG06338
//   tuya.modernExtend.tuyaBase(), tuya.modernExtend.tuyaOnOff({endpoints: ["l1", "l2", "l3"]})
//   meta.multiEndpoint, endpoint {l1: 1, l2: 2, l3: 3}
//   configure: tuya.configureMagicPacket; bind genOnOff on 1, 2, 3
//
// state_l1 … state_l3 per gang. tuyaOnOff's default power_on_behavior (genOnOff 0x8002
// moesStartUpOnOff, off / on / previous) is exposed bare and decoded under that name (ruling
// W2-T1: z2m's fz postfixes the endpoint). No reporting (z2m configures none). The hub sends the
// magic packet after the binds.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::lidl {
namespace {
static constexpr const auto& kFz_HG06338 = ::zhc::shared_tables::kTbl_FzPtr_a51815a2c725;
static constexpr const auto& kTz_HG06338 = ::zhc::shared_tables::kTbl_TzPtr_e28200c0662f;
constexpr const char* kModels_HG06338[] = { "TS011F" };
constexpr const char* kManus_HG06338[] = { "_TZ3000_wzauvbcs", "_TZ3000_oznonj5q", "_TZ3000_1obwwnmq", "_TZ3000_4uf3d0ax", "_TZ3000_vzopcetz", "_TZ3000_vmpbygs5" };

static constexpr const auto& kEndpoints_HG06338 = ::zhc::shared_tables::kTbl_EndpointLabel_987a836e801f;
constexpr const char* kSkip_HG06338[] = { "power_on_behavior" };
constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr Expose kExposes_HG06338[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l3", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob,
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config},
};
static constexpr const auto& kBindings_HG06338 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;
}  // namespace

extern const PreparedDefinition kDef_HG06338{
    .zigbee_models=kModels_HG06338, .zigbee_models_count=sizeof(kModels_HG06338)/sizeof(kModels_HG06338[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_HG06338, .manufacturer_names_count=sizeof(kManus_HG06338)/sizeof(kManus_HG06338[0]),
    .model="HG06338", .vendor="Lidl",
    .meta=nullptr, .exposes=kExposes_HG06338, .exposes_count=sizeof(kExposes_HG06338)/sizeof(kExposes_HG06338[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_HG06338, .from_zigbee_count=sizeof(kFz_HG06338)/sizeof(kFz_HG06338[0]),
    .to_zigbee=kTz_HG06338, .to_zigbee_count=sizeof(kTz_HG06338)/sizeof(kTz_HG06338[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_HG06338, .bindings_count=sizeof(kBindings_HG06338)/sizeof(kBindings_HG06338[0]),
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEndpoints_HG06338, .endpoint_map_count=sizeof(kEndpoints_HG06338)/sizeof(kEndpoints_HG06338[0]),
    .endpoint_skip_keys=kSkip_HG06338, .endpoint_skip_keys_count=sizeof(kSkip_HG06338)/sizeof(kSkip_HG06338[0]),
};

}  // namespace zhc::devices::lidl
