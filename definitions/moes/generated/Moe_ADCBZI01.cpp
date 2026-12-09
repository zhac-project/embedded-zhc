// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes ADCBZI01 curtain robot, TS030F (W6-T7c2: z2m's datapoints + calibration; was cover only).
// z2m: fromZigbee [fz.cover_position_tilt, fzLocal.adcbzi_calibration, tuya.fz.datapoints],
//      toZigbee [tz.cover_position_tilt, tz.cover_state, tzLocal.adcbzi_calibration, tuya.tz.datapoints] —
//      state / position are written over closuresWindowCovering (first in the list), the rest as datapoints.
//   DP1 state {open 0, stop 1, close 2}, DP2 position (coverPosition), DP3 position (coverPositionInverted),
//   DP7 work_state, DP10 total_time, DP11 situation_set, DP12 fault, DP13 battery, DP101 charging_status,
//   DP107 illuminance, DP108 / 109 open / close_threshold, DP110 curtain_status, DP111 factory_test,
//   DP112 total_distance. The plain-number lookups are value datapoints (type 2) both ways; an enum-typed report
//   also decodes. calibration = closuresWindowCovering tuyaMotorReversal 0xF002 (enum8) {stop 0, calibrate 1,
//   calibrate_reverse 2}.
// Configure as z2m: bind closuresWindowCovering, report currentPositionLiftPercentage {1, MAX, 1}, magic packet.
// Not ported: custom_week_prog_1..4 as text / writable (valueConverter.raw on DP 103..106: z2m publishes the raw
// Buffer and takes any value — no defined text form; kept read-only numbers as before), DP3's state publish (the
// ZCL cover report gives state). The registered generated stub TS030F__TZ3210_sxtfesc6 is unregistered: both ids
// resolve here.
// z2m-source: moes.ts #ADCBZI01
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {
namespace t = ::zhc::tuya;
#define N(a) a, sizeof(a) / sizeof(a[0])
static constexpr const auto& kDpState = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab;
static constexpr const auto& kWork = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b1a8b1f89cd0;
static constexpr const auto& kSituation = ::zhc::shared_tables::kTbl_TuyaEnumEntry_eefb41ae62c1;
constexpr t::TuyaEnumEntry kFault[] = { {0, "none"} };
constexpr t::TuyaEnumEntry kCharging[] = { {0, "none"}, {1, "uncharged"}, {2, "charging"}, {3, "charged"} };
constexpr t::TuyaDpMapEntry kDp[] = {
    t::dp::numeric_lookup(1, "state", N(kDpState)), t::dp::enum_lookup(1, "state", N(kDpState)),
    t::dp::cover_position(2, "position"),
    { 3, "position", TuyaDpType::Numeric, 1, nullptr, 0, t::kTuyaDpFlagInvertPosition },
    t::dp::numeric_lookup(7, "work_state", N(kWork)), t::dp::enum_lookup(7, "work_state", N(kWork)),
    t::dp::numeric(10, "total_time"),
    t::dp::numeric_lookup(11, "situation_set", N(kSituation)), t::dp::enum_lookup(11, "situation_set", N(kSituation)),
    t::dp::numeric_lookup(12, "fault", N(kFault)), t::dp::enum_lookup(12, "fault", N(kFault)),
    t::dp::numeric(13, "battery"),
    t::dp::numeric_lookup(101, "charging_status", N(kCharging)), t::dp::enum_lookup(101, "charging_status", N(kCharging)),
    // custom_week_prog_1..4: kept as the registered stub decoded them (value datapoints); z2m's valueConverter.raw
    // publishes whatever arrives, and a text form is not defined.
    t::dp::numeric(103, "custom_week_prog_1"), t::dp::numeric(104, "custom_week_prog_2"),
    t::dp::numeric(105, "custom_week_prog_3"), t::dp::numeric(106, "custom_week_prog_4"),
    t::dp::numeric(107, "illuminance"),
    t::dp::numeric(108, "open_threshold"),
    t::dp::numeric(109, "close_threshold"),
    t::dp::numeric(110, "curtain_status"),
    t::dp::numeric(111, "factory_test"),
    t::dp::numeric(112, "total_distance"),
};
constexpr t::TuyaDatapointMap kDpMap{ kDp, sizeof(kDp) / sizeof(kDp[0]) };
constexpr FzConverter kFzDp{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &t::fz_tuya_datapoints }, .user_config = &kDpMap };
constexpr TzConverter kTzDp{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                             .command_id = 0x00, .fn = &t::tz_tuya_datapoints, .user_config = &kDpMap };

constexpr ::zhc::generic::ZclWriteLookup kCalibrationLut[] = { {"stop", 0}, {"calibrate", 1}, {"calibrate_reverse", 2} };
constexpr ::zhc::generic::ZclAttrRow kCalibrationRows[] = {
    {0xF002, "calibration", 1, kCalibrationLut, sizeof(kCalibrationLut) / sizeof(kCalibrationLut[0])} };
constexpr ::zhc::generic::ZclAttrMap kCalibrationMap{ kCalibrationRows, 1 };
constexpr FzConverter kFzCalibration = ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCalibrationMap);
constexpr ::zhc::generic::ZclWriteSpec kCalibrationSpec{"calibration", 0xF002, 0x30, 0, kCalibrationLut, sizeof(kCalibrationLut) / sizeof(kCalibrationLut[0]), ::zhc::generic::kZclWriteExact};
constexpr TzConverter kTzCalibration = ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCalibrationSpec);

const FzConverter* const kFz_ADCBZI01[] = {
    &::zhc::generic::kFzCoverPositionTiltZ2m, &kFzCalibration, &kFzDp,
};
const TzConverter* const kTz_ADCBZI01[] = {
    &::zhc::generic::kTzCoverPositionZ2m, &::zhc::generic::kTzCoverState, &kTzCalibration, &kTzDp,
};
constexpr const char* kModels_ADCBZI01[] = { "TS030F" };
constexpr const char* kManus_ADCBZI01[] = { "_TZ3210_sxtfesc6", "_TZ3210_rundhkxp" };

constexpr const char* kCoverStates[] = { "OPEN", "CLOSE", "STOP" };   // z2m cover state (C3 fix round 1)
constexpr const char* kWorkOpts[] = { "standby", "opening", "closing" };
constexpr const char* kSituationOpts[] = { "fully_open", "fully_close" };
constexpr const char* kFaultOpts[] = { "none" };
constexpr const char* kChargingOpts[] = { "none", "uncharged", "charging", "charged" };
constexpr const char* kCalibrationOpts[] = { "stop", "calibrate", "calibrate_reverse" };
constexpr Expose kExposes[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kCoverStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0, ExposeCategory::State, 0, 100, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"illuminance", ExposeType::Numeric, Access::State, "lx", "Measured illuminance", nullptr, 0},
    {"work_state", ExposeType::Enum, Access::State, nullptr, "Current work state", N(kWorkOpts)},
    {"total_time", ExposeType::Numeric, Access::State, "s", "Total operation time", nullptr, 0},
    {"situation_set", ExposeType::Enum, Access::StateSet, nullptr, "Situation control", N(kSituationOpts)},
    {"fault", ExposeType::Enum, Access::State, nullptr, "Fault status", N(kFaultOpts)},
    {"charging_status", ExposeType::Enum, Access::State, nullptr, "Charging status", N(kChargingOpts)},
    {"open_threshold", ExposeType::Numeric, Access::StateSet, nullptr, "Light threshold for opening", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"close_threshold", ExposeType::Numeric, Access::StateSet, nullptr, "Light threshold for closing", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"curtain_status", ExposeType::Numeric, Access::StateSet, nullptr, "Curtain status", nullptr, 0,
     ExposeCategory::State, 0, 255, 0},
    {"total_distance", ExposeType::Numeric, Access::State, "m", "Total distance traveled", nullptr, 0},
    {"factory_test", ExposeType::Numeric, Access::State, nullptr, "Factory test feedback", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"custom_week_prog_1", ExposeType::Numeric, Access::State, nullptr, "Custom week program 1", nullptr, 0},
    {"custom_week_prog_2", ExposeType::Numeric, Access::State, nullptr, "Custom week program 2", nullptr, 0},
    {"custom_week_prog_3", ExposeType::Numeric, Access::State, nullptr, "Custom week program 3", nullptr, 0},
    {"custom_week_prog_4", ExposeType::Numeric, Access::State, nullptr, "Custom week program 4", nullptr, 0},
    {"calibration", ExposeType::Enum, Access::StateSet, nullptr, "Travel-range calibration", N(kCalibrationOpts)},
};
#undef N
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_90d30210627a;
static constexpr const auto& kReports = ::zhc::shared_tables::kTbl_ReportingSpec_fb2cf34c514e;
static constexpr const auto& kSteps = ::zhc::shared_tables::kTbl_ConfigStep_d01601b64a52;
}  // namespace

extern const PreparedDefinition kDef_ADCBZI01{
    .zigbee_models=kModels_ADCBZI01, .zigbee_models_count=sizeof(kModels_ADCBZI01)/sizeof(kModels_ADCBZI01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ADCBZI01, .manufacturer_names_count=sizeof(kManus_ADCBZI01)/sizeof(kManus_ADCBZI01[0]),
    .model="ADCBZI01", .vendor="Moes",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_ADCBZI01, .from_zigbee_count=sizeof(kFz_ADCBZI01)/sizeof(kFz_ADCBZI01[0]),
    .to_zigbee=kTz_ADCBZI01, .to_zigbee_count=sizeof(kTz_ADCBZI01)/sizeof(kTz_ADCBZI01[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports, .reports_count=sizeof(kReports)/sizeof(kReports[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
};

}  // namespace zhc::devices::moes
