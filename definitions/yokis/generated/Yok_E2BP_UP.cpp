// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Yokis E2BP-UP — parity-extended 2026-04-28.
// Flush-mounted independent 2-channel transmitter (battery)
// z2m-source: yokis.ts #E2BP-UP.
//
// z2m extend list:
//   m.deviceEndpoints({endpoints: {ep1:1, ep2:2}})
//   m.identify()
//   m.commandsOnOff(), m.commandsLevelCtrl(), m.commandsWindowCovering()
//   YokisDeviceExtend, YokisInputExtend, YokisChannelExtend
//
// Runtime gap (manuSpec yokis clusters not yet implemented in ZHC):
//   manuSpecificYokisDevice (0xFC01) — ConfigurationChanged attr, reset/openNet cmds
//   manuSpecificYokisInput (0xFC02) — InputMode/ContactMode/sendPress/sendRelease
//   manuSpecificYokisChannel (0xFC0B) — onOffClusterMode, channel routing
// → these are config/diagnostic surfaces; the device still behaves as a button
//   transmitter without them. Hardware testing required before claiming parity.
// TODO 2026-04-28: wire manuSpecificYokis* converters from
//   definitions/yokis/_shared.hpp (kFzYokis{Input,Entry,Channel,LightControl,
//   Dimmer,SubSystem,PilotWire} + matching kTz*) — see Yok_MTR500E_UP.cpp /
//   Yok_TLC2_UP.cpp / Yok_MFP_UP.cpp for canonical wiring patterns.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::yokis {
namespace {
static constexpr const auto& kFz_E2BP_UP = ::zhc::shared_tables::kTbl_FzPtr_e46048aecd4e;
static constexpr const auto& kTz_E2BP_UP = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_E2BP_UP[] = { "E2BP-UP" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_d869c6d7c670;

// Bind on/off, level, window-covering on both endpoints for command actions.
static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_b14bbd607c90;
}  // namespace

extern const PreparedDefinition kDef_E2BP_UP{
    .zigbee_models=kModels_E2BP_UP, .zigbee_models_count=sizeof(kModels_E2BP_UP)/sizeof(kModels_E2BP_UP[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="E2BP-UP", .vendor="Yokis",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_E2BP_UP, .from_zigbee_count=sizeof(kFz_E2BP_UP)/sizeof(kFz_E2BP_UP[0]),
    .to_zigbee=kTz_E2BP_UP, .to_zigbee_count=sizeof(kTz_E2BP_UP)/sizeof(kTz_E2BP_UP[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::yokis
