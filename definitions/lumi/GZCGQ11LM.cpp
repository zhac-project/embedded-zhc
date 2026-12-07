// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara GZCGQ11LM light sensor T1.
// z2m-source: lumi.ts #GZCGQ11LM (lumi.sen_ill.agl01)
// m.illuminance (msIlluminanceMeasurement, lux = 10^((value - 1) / 10000)),
// lumi_specific (0x00F7 heartbeat: battery, voltage; 0xFCC0 0x0000 detection_period
// read back), fz.battery and lumi_detection_period (0x0000 u16, s). configure sets
// manuSpecificLumi mode (0x0009) = 1, "event".
// Not ported: identify (no genIdentify writer in the hub yet).
#include "definitions/_generic/_shared.hpp"
#include "definitions/lumi/_shared.hpp"
namespace zhc::devices::lumi {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::generic::kFzIlluminance,
    &::zhc::lumi::kFzLumiHeartbeatBattery,
    &::zhc::lumi::kFzLumiSettingRead,
    &::zhc::lumi::kFzLumiBatteryVoltage,
};
const TzConverter* const kTz[] = { &::zhc::lumi::kTzLumiDetectionPeriod };
constexpr const char* kModels[] = { "lumi.sen_ill.agl01", "lumi.sen_ill.agl02" };
}
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", nullptr, nullptr, 0},
    {"detection_period", ExposeType::Numeric, Access::StateSet, "s",
     "Time interval in seconds to report after light changes", nullptr, 0, ExposeCategory::State, 1, 59},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", nullptr, nullptr, 0},
    {"device_temperature", ExposeType::Numeric, Access::State, "°C", nullptr, nullptr, 0},
    {"power_outage_count", ExposeType::Numeric, Access::State, nullptr, nullptr, nullptr, 0},
};
extern const PreparedDefinition kDefGZCGQ11LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "GZCGQ11LM", .vendor = "Xiaomi",
    .meta = nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = kTz, .to_zigbee_count = sizeof(kTz)/sizeof(kTz[0]),
    // z2m: manuSpecificLumi mode (0x0009) = 1, "event", at configure.
    .config_steps = ::zhc::lumi::kConfigStepsLumiEventMode,
    .config_steps_count = std::size(::zhc::lumi::kConfigStepsLumiEventMode),
};
}
