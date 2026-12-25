// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WSDCGQ23LM temp/humidity sensor (slim, no pressure).
// z2m-source: lumi.ts #WSDCGQ23LM (lumi.weather.agl03).
#include "definitions/lumi/_shared.hpp"
#include "zhc/modern_extend.hpp"
namespace zhc::devices::lumi {
namespace {
struct t_opts { static constexpr const char* name="temperature", *unit="°C", *cluster="msTemperatureMeasurement"; static constexpr std::uint16_t attr=0x0000; static constexpr std::uint32_t divisor=100; };
struct h_opts { static constexpr const char* name="humidity",    *unit="%", *cluster="msRelativeHumidity";     static constexpr std::uint16_t attr=0x0000; static constexpr std::uint32_t divisor=100; };
using T = ::zhc::m::Numeric<t_opts>;
using H = ::zhc::m::Numeric<h_opts>;
constexpr ::zhc::lumi::LumiTagEntry kTagE[] = {
    {::zhc::lumi::kLumiTagVoltage,  "voltage", 1},
    {::zhc::lumi::kLumiTagState,    "temperature", 100},
    {::zhc::lumi::kLumiTagHumidity, "humidity",    100},
};
constexpr ::zhc::lumi::LumiTagMap kTagMap{kTagE, 3};
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic, &::zhc::lumi::kFzLumiSpecific,
    &T::converter, &H::converter,
};
constexpr const char* kModels[] = { "lumi.weather.agl03" };
}

static constexpr const auto& kAutoExposes = ::zhc::lumi::kExposesLumiClimate;


extern const PreparedDefinition kDefWSDCGQ23LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WSDCGQ23LM", .vendor = "Xiaomi",
    .meta = &kTagMap, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}
