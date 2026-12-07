// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Parity tests for the MakeGood (Tuya-OEM) device family.
// z2m-source: makegood.ts.
//
// Bug fixed (gap class b — MISSING decoder/channel): MG-AUZG01
// (_TZ3000_dd8wwzcy, TS011F) is a metering double power point. In z2m it
// uses tuya.modernExtend.tuyaOnOff({endpoints:["l1","l2"],
// electricalMeasurements:true}); the electricalMeasurements branch adds
// fz.electrical_measurement + fz.metering and exposes power/current/
// voltage/energy. The auto-port did not expand that modernExtend, so the
// generated def carried on/off ONLY — the entire metering surface (0x0702
// energy + 0x0B04 power/voltage/current) was dropped. The def was graduated
// to a Tier-2 parent override wiring the generic seMetering +
// haElectricalMeasurement decoders, the 4 exposes, and the 0x0702/0x0B04
// (+EP2 genOnOff) bindings z2m configure() establishes.
//
// SLS parity round W2-T3 (2026-12-07): both plugs now split the sockets as
// z2m does — endpoint_map (MG-AUZG01 l1/l2, MG-GPO01 right/left) with the
// meter (meta.multiEndpointSkip) and the device-wide Tuya settings kept bare
// through endpoint_skip_keys; the meter decodes through the TS011F plug
// decoders (current / 1000, energy / 100, as z2m's configure saves them).
// Per-socket checks live in tests/test_parity_sls_w2.cpp.

#include <cassert>
#include <cstddef>
#include <cstring>

#include "zhc/devices/makegood_registry.hpp"
#include "zhc/runtime/definition.hpp"
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::makegood {
extern const PreparedDefinition kDef_MG_AUZG01;   // metering plug (FIX)
extern const PreparedDefinition kDef_MG_GPO01;    // dual-outlet metering plug
}  // namespace zhc::devices::makegood

using namespace zhc;

namespace {

bool def_exposes(const PreparedDefinition& def, const char* key) {
    for (std::size_t i = 0; i < def.exposes_count; ++i)
        if (def.exposes[i].name && std::strcmp(def.exposes[i].name, key) == 0) return true;
    return false;
}

bool def_has_fz(const PreparedDefinition& def, const FzConverter* conv) {
    for (std::size_t i = 0; i < def.from_zigbee_count; ++i)
        if (def.from_zigbee[i] == conv) return true;
    return false;
}

bool def_binds_on(const PreparedDefinition& def, std::uint16_t cluster, std::uint8_t ep) {
    for (std::size_t i = 0; i < def.bindings_count; ++i)
        if (def.bindings[i].cluster_id == cluster && def.bindings[i].endpoint == ep) return true;
    return false;
}

bool registry_has_model(const char* model) {
    for (std::size_t i = 0; i < devices::makegood::kMakegoodRegistryCount; ++i) {
        const auto* d = devices::makegood::kMakegoodRegistry[i];
        if (d && d->model && std::strcmp(d->model, model) == 0) return true;
    }
    return false;
}

}  // namespace

// ── MG-AUZG01 — metering surface restored (was on/off-only) ───────────
static void test_auzg01_metering_surface() {
    const auto& def = devices::makegood::kDef_MG_AUZG01;
    // Metering exposes added by the electricalMeasurements branch.
    assert(def_exposes(def, "state_l1") && def_exposes(def, "state_l2") && !def_exposes(def, "state"));
    assert(def_exposes(def, "power") && "power was dropped before the fix");
    assert(def_exposes(def, "energy") && "energy was dropped before the fix");
    assert(def_exposes(def, "voltage") && "voltage was dropped before the fix");
    assert(def_exposes(def, "current") && "current was dropped before the fix");
    // seMetering + haElectricalMeasurement decoders are wired (TS011F divisors).
    assert(def_has_fz(def, &::zhc::tuya::kFzTuyaPlugMetering) && "seMetering decoder missing");
    assert(def_has_fz(def, &::zhc::tuya::kFzTuyaPlugElectrical) &&
           "haElectricalMeasurement decoder missing");
    // Bindings: genOnOff + seMetering(0x0702) + haElectricalMeasurement(0x0B04)
    // on EP1 (z2m configure), plus genOnOff on EP2 (second outlet).
    assert(def_binds_on(def, 0x0006, 1));
    assert(def_binds_on(def, 0x0702, 1) && "seMetering bind was missing before the fix");
    assert(def_binds_on(def, 0x0B04, 1) && "haElectricalMeasurement bind was missing before the fix");
    assert(def_binds_on(def, 0x0006, 2) && "EP2 genOnOff was missing before the fix");
    // Sockets split per endpoint; the meter stays bare (endpoint_skip_keys).
    assert(def.endpoint_map_count == 2 && def.endpoint_skip_keys_count > 0);
}

// ── MG-GPO01 — dual-outlet metering plug, endpoint_map dropped ────────
static void test_gpo01_full_surface() {
    const auto& def = devices::makegood::kDef_MG_GPO01;
    assert(def_exposes(def, "state_right") && def_exposes(def, "state_left") && !def_exposes(def, "state"));
    assert(def_exposes(def, "power"));
    assert(def_exposes(def, "energy"));
    assert(def_exposes(def, "voltage"));
    assert(def_exposes(def, "current"));
    assert(def_has_fz(def, &::zhc::tuya::kFzTuyaPlugMetering));
    assert(def_has_fz(def, &::zhc::tuya::kFzTuyaPlugElectrical));
    assert(def_binds_on(def, 0x0006, 1));
    assert(def_binds_on(def, 0x0702, 1));
    assert(def_binds_on(def, 0x0B04, 1));
    assert(def_binds_on(def, 0x0006, 2));
    // Sockets split per endpoint (right / left); the meter stays bare.
    assert(def.endpoint_map_count == 2 && def.endpoint_skip_keys_count > 0);
}

// ── registry sanity — both models resolve ─────────────────────────────
static void test_registry_models_present() {
    assert(registry_has_model("MG-AUZG01"));
    assert(registry_has_model("MG-GPO01"));
}

int main() {
    test_auzg01_metering_surface();
    test_gpo01_full_surface();
    test_registry_models_present();
    return 0;
}
