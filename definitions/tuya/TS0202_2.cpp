// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0202_2 — motion sensor with scene switch.
// z2m-source: tuya.ts #TS0202_2
//   tuyaBase({dp}) + fz ias_occupancy_alarm_1 / battery; DP 102 light {dark: false, bright: true}, DP 101 action
//   {single 0, double 1, hold 2}. configure: magic packet; battery % + voltage {1 h, MAX, 0}, each read back (no bind, = z2m).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/battery.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kActions = ::zhc::shared_tables::kTbl_TuyaEnumEntry_320fb48cab48;
// DP 102 is a bool DP (valueConverterBasic.lookup({dark: false, bright: true})); the map's enum lookup takes
// enum / value DPs only, so this one is decoded here.
bool fz_light(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
              RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (const TuyaDpRecord& r : dps) {
        if (r.dp_id != 102 || r.value.empty()) continue;
        Value v{}; v.type = ValueType::StringRef; v.str = r.value[0] ? "bright" : "dark";
        out.put("light", v);
        any = true;
    }
    return any;
}
constexpr FzConverter kFzLight{ .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
    .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID,
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_light }, .user_config = nullptr };
static constexpr const auto& kDpEntries = ::zhc::shared_tables::kTbl_TuyaDpMapEntry_d3831ee794b4;
constexpr ::zhc::tuya::TuyaDatapointMap kDpMap{kDpEntries, sizeof(kDpEntries) / sizeof(kDpEntries[0])};
constexpr FzConverter kFzDp{ .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya",
    .type_mask = type_bit(MessageType::Command), .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID,
    .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints }, .user_config = &kDpMap };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzIasMotionAlarm,
    &::zhc::generic::kFzBattery,
    &kFzDp,
    &kFzLight,
};
constexpr const char* kEnum0[] = { "dark", "bright" };
constexpr const char* kEnum1[] = { "single", "double", "hold" };
constexpr const char* kModels[] = { "TS0202" };
constexpr const char* kManus[] = {
    "_TZ3210_cwamkvua",
};
constexpr Expose kExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Voltage of the battery in millivolts", nullptr, 0, ExposeCategory::Diagnostic},
    {"occupancy", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected occupancy", nullptr, 0, ExposeCategory::State},
    {"light", ExposeType::Enum, Access::State, nullptr, nullptr, kEnum0, sizeof(kEnum0) / sizeof(kEnum0[0]), ExposeCategory::State},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kEnum1, sizeof(kEnum1) / sizeof(kEnum1[0]), ExposeCategory::Diagnostic},
};
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_8df786d27378;
// The magic packet (tuyaBase, a Read step as kConfigStepsTuyaMagicPacket) and the read of each battery attribute after its report
// (reporting.batteryPercentageRemaining / batteryVoltage, reporting.ts:60-69).
constexpr ConfigStep kConfigSteps[] = {
    {ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs, sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0},
    ::zhc::generic::kConfigReadBatteryPctVolt[0],
    ::zhc::generic::kConfigReadBatteryPctVolt[1],
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Linkoze", "LKMSZ001"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0202_2{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0202_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kConfigSteps,
    .config_steps_count=sizeof(kConfigSteps)/sizeof(kConfigSteps[0]),
};
}  // namespace zhc::devices::tuya
