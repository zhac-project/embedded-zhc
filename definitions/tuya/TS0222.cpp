// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 1: Tuya TS0222 light intensity sensor.
// z2m-source: tuya.ts #TS0222 — fz.battery + legacy.fromZigbee.TS0222 (dp 2 illuminance, dp 4 battery) +
// m.illuminance() (msIlluminanceMeasurement, lux = 10^((v - 1) / 10000); reporting 10 s / 1 h / 5).
// The whitelabel HOBEIAN ZG-106Z fingerprint matches via the zigbeeModel "ZG-106Z" alias.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries[] = {
    { 2, "illuminance", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0 },
    { 4, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0 },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap{ kEntries, sizeof(kEntries) / sizeof(kEntries[0]) };
constexpr FzConverter kFzDp{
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
    .user_config       = &kMap,
};
const FzConverter* const kFz[] = { &::zhc::generic::kFzBattery, &kFzDp, &::zhc::generic::kFzIlluminance };
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance. 0 = too low to be measured", nullptr, 0},
};
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_d4ef35758688;
// ZG-106Z / HS106Z: z2m v26.139.0 (#13953), plain zigbeeModel of hobeian/ZG-106Z. TS0222 itself is
// gated by manufacturerName (tuya.ts:16264), see kFp_TS0222.
constexpr const char* kModels[] = { "ZG-106Z", "HS106Z" };
}

// z2m TS0222 configure: m.illuminance() binds msIlluminanceMeasurement (0x0400).
constexpr BindingSpec kAutoBindings[] = {
    {1, 0x0400},
};

constexpr WhiteLabel kWhiteLabels_TS0222[] = {
    {"HOBEIAN", "ZG-106Z"},
    {"HYSYIOT", "HS106Z"},
};

// tuya.ts:16264 tuya.fingerprint("TS0222", [...]). Exact pairs, not manufacturer_names: that gates the
// whole def and would drop the ZG-106Z / HS106Z models above for every other manufacturer.
constexpr FingerprintPair kFp_TS0222[] = {
    {"TS0222", "_TYZB01_4mdqxxnn"},
    {"TS0222", "_TYZB01_m6ec2pgj"},
    {"TS0222", "_TZ3000_do6txrcw"},
    {"TS0222", "_TZ3000_7kscdesh"},
    {"TS0222", "_TZ3000_hy6ncvmw"},
    {"TS0222", "_TZ3000_7y90pany"},
    {"HS106Z", "HYSYIOT"},  // upstream hobeian/ZG-106Z not ported
};

extern const PreparedDefinition kDefTS0222{
    .zigbee_models=kModels,.zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0222",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0222,
    .white_labels_count=sizeof(kWhiteLabels_TS0222)/sizeof(kWhiteLabels_TS0222[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr,.to_zigbee_count=0,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr,
    .bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kReports,.reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .fingerprints=kFp_TS0222, .fingerprints_count=sizeof(kFp_TS0222)/sizeof(kFp_TS0222[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}
