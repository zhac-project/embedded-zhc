// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Aqara WSDCGQ24LM temp/humidity/pressure sensor (E1).
// z2m-source: lumi.ts #WSDCGQ24LM (lumi.weather.acn001).
#include "definitions/lumi/_shared.hpp"
#include "zhc/modern_extend.hpp"
namespace zhc::devices::lumi {
namespace {
struct t_opts { static constexpr const char* name="temperature", *unit="°C", *cluster="msTemperatureMeasurement"; static constexpr std::uint16_t attr=0x0000; static constexpr std::uint32_t divisor=100; };
struct h_opts { static constexpr const char* name="humidity",    *unit="%", *cluster="msRelativeHumidity";     static constexpr std::uint16_t attr=0x0000; static constexpr std::uint32_t divisor=100; };
struct p_opts { static constexpr const char* name="pressure",    *unit="hPa", *cluster="msPressureMeasurement";  static constexpr std::uint16_t attr=0x0000; static constexpr std::uint32_t divisor=1; };
using T = ::zhc::m::Numeric<t_opts>;
using H = ::zhc::m::Numeric<h_opts>;
using P = ::zhc::m::Numeric<p_opts>;
constexpr ::zhc::lumi::LumiTagEntry kTagE[] = {
    {::zhc::lumi::kLumiTagVoltage,  "voltage", 1},
    {::zhc::lumi::kLumiTagState,    "temperature", 100},
    {::zhc::lumi::kLumiTagHumidity, "humidity",    100},
    {::zhc::lumi::kLumiTagPressure, "pressure",    100},
};
constexpr ::zhc::lumi::LumiTagMap kTagMap{kTagE, 4};
const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic, &::zhc::lumi::kFzLumiSpecific,
    &T::converter, &H::converter, &P::converter,
};
constexpr const char* kModels[] = { "lumi.weather.acn001" };
}

static constexpr const auto& kAutoExposes = ::zhc::lumi::kExposesLumiClimatePressure;


extern const PreparedDefinition kDefWSDCGQ24LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WSDCGQ24LM", .vendor = "Xiaomi",
    .meta = &kTagMap, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}
