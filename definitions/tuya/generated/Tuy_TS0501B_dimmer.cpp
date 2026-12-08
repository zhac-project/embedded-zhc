// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0501B_dimmer — auto-generated.
// Zigbee dimmer
// z2m-source: tuya.ts #TS0501B_dimmer.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::tuya {
namespace {


constexpr const char* kModels_TS0501B_dimmer[] = { "TS0501B" };
constexpr const char* kManus_TS0501B_dimmer[] = { "_TZB210_rkgngb5o" };
}  // namespace

namespace {
const FzConverter* const kFz_min_TS0501B_dimmer_Tuy_TS0501B_dimmer[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::generic::kFzBattery, &::zhc::generic::kFzOnOff,
};
constexpr Expose kExp_min_TS0501B_dimmer_Tuy_TS0501B_dimmer[] = {
    { "state",   ExposeType::Binary,  ::zhc::Access::StateSet, nullptr, nullptr, nullptr, 0 },
    { "battery", ExposeType::Numeric, ::zhc::Access::State, "%",  nullptr, nullptr, 0 },
    { "voltage", ExposeType::Numeric, ::zhc::Access::State, "mV", nullptr, nullptr, 0 },
    {"do_not_disturb", ExposeType::Binary, Access::StateSet, nullptr, "Do not disturb mode, when enabled this function will keep the light OFF after a power outage", nullptr, 0, ExposeCategory::Config},
};
constexpr BindingSpec kBind_min_TS0501B_dimmer_Tuy_TS0501B_dimmer[] = { { 1, 0x0001 }, { 1, 0x0006 } };
}  // namespace

// z2m tuyaLight({configureReporting: true}): genOnOff bind + onOff {MIN, MAX, 1}. genLevelCtrl / colour stay
// with the hub supplement: this def neither binds, decodes nor exposes them.
constexpr BindingSpec kZ2mBinds[] = { {1, 0x0006} };
constexpr ReportingSpec kZ2mReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},
};

constexpr WhiteLabel kWhiteLabels_TS0501B_dimmer[] = {
    {"Tuya","L1(ZW)"},
};
// z2m configure reads (W6-T3; the hub supplement did these before C5D).
constexpr std::uint8_t kZ2mRead0[] = {0x00, 0x00};
constexpr ConfigStep kZ2mReads[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0, 0, kZ2mRead0, sizeof(kZ2mRead0), 0},
};

const TzConverter* const kTzW6_TS0501B_dimmer[] = {
    &::zhc::tuya::kTzTuyaDoNotDisturb,
};

extern const PreparedDefinition kDef_TS0501B_dimmer{
    .zigbee_models=kModels_TS0501B_dimmer, .zigbee_models_count=sizeof(kModels_TS0501B_dimmer)/sizeof(kModels_TS0501B_dimmer[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_TS0501B_dimmer, .manufacturer_names_count=sizeof(kManus_TS0501B_dimmer)/sizeof(kManus_TS0501B_dimmer[0]),
    .model="TS0501B_dimmer", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp_min_TS0501B_dimmer_Tuy_TS0501B_dimmer, .exposes_count=sizeof(kExp_min_TS0501B_dimmer_Tuy_TS0501B_dimmer)/sizeof(kExp_min_TS0501B_dimmer_Tuy_TS0501B_dimmer[0]),
    .white_labels=kWhiteLabels_TS0501B_dimmer, .white_labels_count=sizeof(kWhiteLabels_TS0501B_dimmer)/sizeof(kWhiteLabels_TS0501B_dimmer[0]),
    .from_zigbee=kFz_min_TS0501B_dimmer_Tuy_TS0501B_dimmer, .from_zigbee_count=sizeof(kFz_min_TS0501B_dimmer_Tuy_TS0501B_dimmer)/sizeof(kFz_min_TS0501B_dimmer_Tuy_TS0501B_dimmer[0]),
    .to_zigbee=kTzW6_TS0501B_dimmer, .to_zigbee_count=sizeof(kTzW6_TS0501B_dimmer)/sizeof(kTzW6_TS0501B_dimmer[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kZ2mBinds,
    .bindings_count=sizeof(kZ2mBinds)/sizeof(kZ2mBinds[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
    .config_steps=kZ2mReads, .config_steps_count=sizeof(kZ2mReads)/sizeof(kZ2mReads[0]),
};

}  // namespace zhc::devices::tuya
