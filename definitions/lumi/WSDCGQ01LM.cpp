// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Xiaomi WSDCGQ01LM temperature/humidity sensor (gen 1 — no
// pressure).
// z2m-source: lumi.ts #WSDCGQ01LM (lumi.sens).

#include "definitions/lumi/_shared.hpp"
#include "zhc/modern_extend.hpp"

namespace zhc::devices::lumi {
namespace {

struct temp_opts {
    static constexpr const char*   name    = "temperature";
    static constexpr const char*   unit    = "°C";
    static constexpr const char*   cluster = "msTemperatureMeasurement";
    static constexpr std::uint16_t attr    = 0x0000;
    static constexpr std::uint32_t divisor = 100;
};
struct humidity_opts {
    static constexpr const char*   name    = "humidity";
    static constexpr const char*   unit    = "%";
    static constexpr const char*   cluster = "msRelativeHumidity";
    static constexpr std::uint16_t attr    = 0x0000;
    static constexpr std::uint32_t divisor = 100;
};
using Temp     = ::zhc::m::Numeric<temp_opts>;
using Humidity = ::zhc::m::Numeric<humidity_opts>;

constexpr ::zhc::lumi::LumiTagEntry kTagEntries[] = {
    { ::zhc::lumi::kLumiTagVoltage,    "voltage",     1   },
    { ::zhc::lumi::kLumiTagState,      "temperature", 100 },
    { ::zhc::lumi::kLumiTagHumidity,   "humidity",    100 },
};
constexpr ::zhc::lumi::LumiTagMap kTagMap{ kTagEntries, 3 };

const FzConverter* const kFz[] = {
    &::zhc::lumi::kFzLumiBasic,
    &::zhc::lumi::kFzLumiSpecific,
    &Temp::converter,
    &Humidity::converter,
};
constexpr const char* kModels[] = { "lumi.sens", "lumi.sensor_ht" };
}

static constexpr const auto& kAutoExposes = ::zhc::lumi::kExposesLumiClimate;


extern const PreparedDefinition kDefWSDCGQ01LM{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .model = "WSDCGQ01LM", .vendor = "Xiaomi",
    .meta = &kTagMap,
    .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz, .from_zigbee_count = sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee = nullptr, .to_zigbee_count = 0,
    .configure = nullptr, .on_event = nullptr,
};
}
