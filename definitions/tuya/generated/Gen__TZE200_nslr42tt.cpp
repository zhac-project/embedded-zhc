// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/tuya.ts (fingerprint TS0601 / _TZE200_nslr42tt).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/dp.hpp"
namespace zhc::devices::tuya {
namespace {

// z2m phaseVariant2WithPhase on DP6/7/8 (the generator dropped these rows).
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseA{ "voltage_a", "current_a", "power_a" };
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseB{ "voltage_b", "current_b", "power_b" };
constexpr ::zhc::tuya::TuyaPhaseKeys kPhaseC{ "voltage_c", "current_c", "power_c" };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_nslr42tt[] = {
    ::zhc::tuya::dp::phase_variant2_with_phase(6, &kPhaseA),
    ::zhc::tuya::dp::phase_variant2_with_phase(7, &kPhaseB),
    ::zhc::tuya::dp::phase_variant2_with_phase(8, &kPhaseC),
    { 132, "ac_frequency", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 133, "temperature", ::zhc::TuyaDpType::Numeric, 10, nullptr, 0, 0 },
    { 1, "energy", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
    { 101, "energy_a", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 111, "energy_b", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 121, "energy_c", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    { 131, "current", ::zhc::TuyaDpType::Numeric, 1000, nullptr, 0, 0 },
    ::zhc::tuya::dp::power_signed(9, "power"),   // z2m valueConverter.power (tuya.ts:18154)
    { 102, "power_factor_a", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 112, "power_factor_b", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 122, "power_factor_c", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 134, "device_status", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 135, "ac_frequency_high_precision", ::zhc::TuyaDpType::Numeric, 100, nullptr, 0, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_nslr42tt{ kEntries__TZE200_nslr42tt, sizeof(kEntries__TZE200_nslr42tt)/sizeof(kEntries__TZE200_nslr42tt[0]) };
constexpr FzConverter kFzDp__TZE200_nslr42tt{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE200_nslr42tt,
};
const FzConverter* const kFz__TZE200_nslr42tt[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_nslr42tt,
};
constexpr TzConverter kTzDp__TZE200_nslr42tt{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_nslr42tt,
};
const TzConverter* const kTz__TZE200_nslr42tt[] = { &kTzDp__TZE200_nslr42tt };
constexpr const char* kM__TZE200_nslr42tt[] = { "TS0601" };
constexpr const char* kN__TZE200_nslr42tt[] = { "_TZE200_nslr42tt" };
// --- auto-generated exposes by zhac-tools/emit/emit_exposes.py (26.105.0) ---
constexpr Expose kAutoExposes__TZE200_nslr42tt[] = {
    {"ac_frequency", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0},
    // z2m tuya.ts:18136-18138 (shown when applicationVersion >= 132; the key is only ever published by a device that sends DP135)
    {"ac_frequency_high_precision", ExposeType::Numeric, Access::State, "Hz", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_a", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_b", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"energy_c", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"voltage_a", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_b", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"voltage_c", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"power_a", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_b", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"power_c", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current_a", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_b", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"current_c", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"power_factor_a", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_b", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"power_factor_c", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};
// --- end auto-generated exposes ---
}  // namespace

constexpr WhiteLabel kWhiteLabels_Gen_TZE200_nslr42tt[] = {
    {"MatSee Plus","PC321-Z-TY"},
    {"OWON","PC321-Z-TY"},
};
extern const PreparedDefinition kDefGen__TZE200_nslr42tt{
    .zigbee_models=kM__TZE200_nslr42tt,.zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_nslr42tt,.manufacturer_names_count=1,
    .model="TS0601_3_phase_clamp_meter",.vendor="Tuya",
    .meta=nullptr,.exposes=kAutoExposes__TZE200_nslr42tt,.exposes_count=sizeof(kAutoExposes__TZE200_nslr42tt)/sizeof(kAutoExposes__TZE200_nslr42tt[0]),
    .white_labels=kWhiteLabels_Gen_TZE200_nslr42tt, .white_labels_count=sizeof(kWhiteLabels_Gen_TZE200_nslr42tt)/sizeof(kWhiteLabels_Gen_TZE200_nslr42tt[0]),
    .from_zigbee=kFz__TZE200_nslr42tt,
    .from_zigbee_count=sizeof(kFz__TZE200_nslr42tt)/sizeof(kFz__TZE200_nslr42tt[0]),
    .to_zigbee=kTz__TZE200_nslr42tt,
    .to_zigbee_count=sizeof(kTz__TZE200_nslr42tt)/sizeof(kTz__TZE200_nslr42tt[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr };
}  // namespace zhc::devices::tuya
