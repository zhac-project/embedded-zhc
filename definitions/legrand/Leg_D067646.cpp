// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Legrand 067646 — battery shutter remote, not an on/off switch.
//
// Wireless wall shutter remote, no local relay. The generated def wired
// kFzOnOff + an on/off TZ (both dead). The device emits
// closuresWindowCovering client->server commands (upOpen/downClose/stop).
// Re-wired to the generic cover-command action decoders so the button
// events surface as action open/close/stop.
//
// Note: z2m additionally emits action "moving"/"stopped" via
// fz.legrand_binary_input_moving (a Legrand genBinaryInput presentValue
// remap). No generic decoder maps a binary-input present-value to those
// action labels, so the moving/stopped sub-actions are not surfaced here
// (open/close/stop — the primary button stream — are).
//
// z2m-source: legrand.ts #067646 —
//   fromZigbee: [fz.identify, fz.command_cover_open, fz.command_cover_close,
//                fz.command_cover_stop, fz.battery,
//                fz.legrand_binary_input_moving, fzLegrand.stop_poll_on_checkin]
//   exposes: e.action(["identify","open","close","stop","moving","stopped"]),
//            e.battery()
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::legrand {
namespace {
static constexpr const auto& kFz_D067646 = ::zhc::shared_tables::kTbl_FzPtr_95210dd8174c;
constexpr const char* kModels_D067646[] = { " Shutters central remote switch" };

static constexpr const auto& kAutoExposes = ::zhc::shared_tables::kTbl_Expose_b9683c27ad18;

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_276ba25732f1;

}  // namespace

extern const PreparedDefinition kDef_D067646{
    .zigbee_models=kModels_D067646, .zigbee_models_count=sizeof(kModels_D067646)/sizeof(kModels_D067646[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="067646", .vendor="Legrand",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_D067646, .from_zigbee_count=sizeof(kFz_D067646)/sizeof(kFz_D067646[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .publish_duplicate_transaction=true,   // z2m meta.publishDuplicateTransaction: a repeated transaction number publishes again
};

}  // namespace zhc::devices::legrand
