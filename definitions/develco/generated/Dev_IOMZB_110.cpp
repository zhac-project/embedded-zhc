// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Develco IOMZB-110 — per-channel hand port (z2m v26.139.0 parity).
// IO module
// z2m-source: develco.ts #IOMZB-110
//   m.deviceEndpoints({endpoints: {l1: 112, l2: 113, l3: 114, l4: 115, l11: 116, l12: 117}})
//   m.binary({name: "input", cluster: "genBinaryInput", attribute: "presentValue",
//             access: "STATE_GET", endpointName: l1 .. l4, reporting: {min: 0, max: "1_HOUR"}})
//   m.onOff({powerOnBehavior: false, endpointNames: ["l11", "l12"]})
//   develcoModernExtend.customPulseTrigger({endpointNames: ["l11", "l12"]})
//
// Inputs input_l1 .. input_l4 (endpoints 112-115), relays state_l11 / state_l12 (116 / 117)
// and the pulse `trigger_l11` / `trigger_l12`: onWithTimedOff with ontime in tenths of a
// second and offwaittime 0. z2m takes the pulse length from `duration_lN`, a setting it
// keeps in its own state and never sends; the hub has no store for such a setting, so
// duration_lN is not ported and a pulse lasts z2m's default, 1 s.
// Configure: bind genBinaryInput + report presentValue {0, 3600, 0} on the inputs, bind
// genOnOff + report onOff {0, 65000, 1} on the relays (the port bound endpoint 1, which this
// module has not got).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::develco {
namespace {
bool tz_pulse_trigger(std::string_view key, const Value& input, const TzConverter&, const PreparedDefinition&,
                      RuntimeContext&, std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "trigger" || input.type != ValueType::StringRef || !input.str ||
        std::strcmp(input.str, "press") != 0 || out.size() < 8) return false;
    constexpr std::uint16_t kTenths = 10;   // no duration known: z2m's 1.0 s
    // onWithTimedOff (0x42): ctrlbits, ontime (LE, 1/10 s), offwaittime 0.
    const std::uint8_t frame[] = {0x11, 0x00, 0x42, 0x00, kTenths & 0xFF, kTenths >> 8, 0x00, 0x00};
    std::memcpy(out.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}
constexpr TzConverter kTzPulseTrigger{
    .key = "trigger", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x42,
    .fn = tz_pulse_trigger, .user_config = nullptr,
};

static constexpr const auto& kFz_IOMZB_110 = ::zhc::shared_tables::kTbl_FzPtr_8b219f2b04fa;
const TzConverter* const kTz_IOMZB_110[] = {
    &::zhc::generic::kTzOnOff,
    &kTzPulseTrigger,
};
constexpr const char* kModels_IOMZB_110[] = { "IOMZB-110" };

constexpr ::zhc::EndpointLabel kEndpoints_IOMZB_110[] = { {"l1", 112}, {"l2", 113}, {"l3", 114}, {"l4", 115}, {"l11", 116}, {"l12", 117} };

constexpr const char* kTrigger[] = { "press" };
constexpr Expose kExposes_IOMZB_110[] = {
    {"input_l1", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"input_l2", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"input_l3", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"input_l4", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"state_l11", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l12", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"trigger_l11", ExposeType::Enum, Access::Set, nullptr, nullptr, kTrigger, sizeof(kTrigger) / sizeof(kTrigger[0])},
    {"trigger_l12", ExposeType::Enum, Access::Set, nullptr, nullptr, kTrigger, sizeof(kTrigger) / sizeof(kTrigger[0])},
};

constexpr BindingSpec kBindings_IOMZB_110[] = {
    {112, 0x000F}, {113, 0x000F}, {114, 0x000F}, {115, 0x000F},
    {116, 0x0006}, {117, 0x0006},
};
constexpr ReportingSpec kReports_IOMZB_110[] = {
    {112, 0x000F, 0x0055, 0x10, 0, 3600, 0, 0},
    {113, 0x000F, 0x0055, 0x10, 0, 3600, 0, 0},
    {114, 0x000F, 0x0055, 0x10, 0, 3600, 0, 0},
    {115, 0x000F, 0x0055, 0x10, 0, 3600, 0, 0},
    {116, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
    {117, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};

}  // namespace

extern const PreparedDefinition kDef_IOMZB_110{
    .zigbee_models=kModels_IOMZB_110, .zigbee_models_count=sizeof(kModels_IOMZB_110)/sizeof(kModels_IOMZB_110[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="IOMZB-110", .vendor="Develco",
    .meta=nullptr, .exposes=kExposes_IOMZB_110, .exposes_count=sizeof(kExposes_IOMZB_110)/sizeof(kExposes_IOMZB_110[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_IOMZB_110, .from_zigbee_count=sizeof(kFz_IOMZB_110)/sizeof(kFz_IOMZB_110[0]),
    .to_zigbee=kTz_IOMZB_110, .to_zigbee_count=sizeof(kTz_IOMZB_110)/sizeof(kTz_IOMZB_110[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_IOMZB_110, .bindings_count=sizeof(kBindings_IOMZB_110)/sizeof(kBindings_IOMZB_110[0]),
    .reports=kReports_IOMZB_110, .reports_count=sizeof(kReports_IOMZB_110)/sizeof(kReports_IOMZB_110[0]),
    .endpoint_map       = kEndpoints_IOMZB_110,
    .endpoint_map_count = sizeof(kEndpoints_IOMZB_110)/sizeof(kEndpoints_IOMZB_110[0]),
};

}  // namespace zhc::devices::develco
