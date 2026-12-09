// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Bacchus Water_Station — 6-endpoint irrigation / water-station controller.
// W6-T7b: rewritten to z2m v26.139.0 (settings rows / writes / configure from z2m's run, gen_full; the rest by hand):
//   pump_1 / pump_2 / pump_3 / pump_all / beeper (endpoints 1-5): binaryWithOnOffCommand — state from genOnOff onOff
//     per endpoint, set with the on / off / toggle command + an onOff read-back (bacchus/_onoff_command.hpp);
//     z2m names them with the endpoint (`pump_1_1`, `beeper_5`);
//   pump_1_duration (ep 1) / pump_3_duration (eps 2 and 3, z2m's own name for both) genOnOff 0xF003 uint16,
//   beeper_on_leak (ep 1) 0xF005 bool;
//   m.iasZoneAlarm water_leak (alarm_1) + manufacturer bit 1 `full`, bare names (endpoint 6).
// The old port's keys without a decoder or writer (unsuffixed pump_*, pump_2_duration, pump_all_duration, tamper,
// battery_low) are gone: z2m has none of them.
// z2m-source: bacchus.ts #Water_Station
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/bacchus/_onoff_command.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::bacchus {
namespace {

using ::zhc::generic::kZclAttrFlagBool;
using ::zhc::generic::kZclAttrFlagInvert;
using ::zhc::generic::on_endpoint;
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;
using ::zhc::generic::zcl_attr_fz;
using ::zhc::generic::type_range_write_tz;
using ::zhc::generic::zcl_write_tz;

constexpr ZclWriteLookup kLk_0[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclAttrRow kRows0[] = { {0xF003, "pump_1_duration"}, {0xF005, "beeper_on_leak", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = on_endpoint(zcl_attr_fz("genOnOff", &kMap0), 1);
constexpr ZclAttrRow kRows1[] = { {0xF003, "pump_3_duration"} };
constexpr ZclAttrMap kMap1{kRows1, sizeof(kRows1) / sizeof(kRows1[0]), 0x0000};
constexpr FzConverter kFzA1 = on_endpoint(zcl_attr_fz("genOnOff", &kMap1), 2);
constexpr ZclAttrRow kRows2[] = { {0xF003, "pump_3_duration"} };
constexpr ZclAttrMap kMap2{kRows2, sizeof(kRows2) / sizeof(kRows2[0]), 0x0000};
constexpr FzConverter kFzA2 = on_endpoint(zcl_attr_fz("genOnOff", &kMap2), 3);
constexpr ZclWriteSpec kSpec0{"pump_1_duration", 0xF003, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA0 = type_range_write_tz("genOnOff", 0x0006, &kSpec0);
constexpr ZclWriteSpec kSpec1{"pump_3_duration", 0xF003, 0x21, 0x0000, nullptr, 0};
constexpr TzConverter kTzA1 = type_range_write_tz("genOnOff", 0x0006, &kSpec1);
constexpr ZclWriteSpec kSpec2{"beeper_on_leak", 0xF005, 0x10, 0x0000, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0]), ::zhc::generic::kZclWriteBinary};
constexpr TzConverter kTzA2 = zcl_write_tz("genOnOff", 0x0006, &kSpec2);
constexpr ZclAttrRow kPumpRows1[] = { {0x0000, "pump_1", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrRow kPumpRows2[] = { {0x0000, "pump_2", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrRow kPumpRows3[] = { {0x0000, "pump_3", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrRow kPumpRows4[] = { {0x0000, "pump_all", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrRow kPumpRows5[] = { {0x0000, "beeper", 1, nullptr, 0, kZclAttrFlagBool} };
constexpr ZclAttrMap kPumpMap1{kPumpRows1, 1}, kPumpMap2{kPumpRows2, 1}, kPumpMap3{kPumpRows3, 1}, kPumpMap4{kPumpRows4, 1},
    kPumpMap5{kPumpRows5, 1};
constexpr FzConverter kFzPump1 = on_endpoint(zcl_attr_fz("genOnOff", &kPumpMap1), 1);
constexpr FzConverter kFzPump2 = on_endpoint(zcl_attr_fz("genOnOff", &kPumpMap2), 2);
constexpr FzConverter kFzPump3 = on_endpoint(zcl_attr_fz("genOnOff", &kPumpMap3), 3);
constexpr FzConverter kFzPumpAll = on_endpoint(zcl_attr_fz("genOnOff", &kPumpMap4), 4);
constexpr FzConverter kFzBeeper = on_endpoint(zcl_attr_fz("genOnOff", &kPumpMap5), 5);
constexpr ::zhc::generic::IasZoneAlarmCfg kIas{"water_leak", "full", ::zhc::generic::kIasAlarm1 | ::zhc::generic::kIasAlarm2, false};
constexpr FzConverter kFzIas = ::zhc::generic::ias_zone_alarm_fz(&kIas);
constexpr TzConverter kTzPump1 = onoff_command_tz("pump_1");
constexpr TzConverter kTzPump2 = onoff_command_tz("pump_2");
constexpr TzConverter kTzPump3 = onoff_command_tz("pump_3");
constexpr TzConverter kTzPumpAll = onoff_command_tz("pump_all");
constexpr TzConverter kTzBeeper = onoff_command_tz("beeper");
const FzConverter* const kFz[] = {
    &kFzPump1, &kFzPump2, &kFzPump3, &kFzPumpAll, &kFzBeeper, &kFzIas,
    &kFzA0,
    &kFzA1,
    &kFzA2,
};
const TzConverter* const kTz[] = {
    &kTzPump1, &kTzPump2, &kTzPump3, &kTzPumpAll, &kTzBeeper,
    &kTzA0,
    &kTzA1,
    &kTzA2,
};
constexpr Expose kExp[] = {
    {"pump_1_1", ExposeType::Binary, Access::StateSet, nullptr, "Enable first pump", nullptr, 0, ExposeCategory::State},
    {"pump_1_duration_1", ExposeType::Numeric, Access::StateSet, "sec", "Duration of pump 1", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"pump_2_2", ExposeType::Binary, Access::StateSet, nullptr, "Enable second pump", nullptr, 0, ExposeCategory::State},
    {"pump_3_duration_2", ExposeType::Numeric, Access::StateSet, "sec", "Duration of pump 2", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"pump_3_3", ExposeType::Binary, Access::StateSet, nullptr, "Enable third pump", nullptr, 0, ExposeCategory::State},
    {"pump_3_duration_3", ExposeType::Numeric, Access::StateSet, "sec", "Duration of pump 3", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"pump_all_4", ExposeType::Binary, Access::StateSet, nullptr, "Enable all pumps", nullptr, 0, ExposeCategory::State},
    {"beeper_5", ExposeType::Binary, Access::StateSet, nullptr, "Beeper", nullptr, 0, ExposeCategory::State},
    {"beeper_on_leak_1", ExposeType::Binary, Access::StateSet, nullptr, "Beeper", nullptr, 0, ExposeCategory::State},
    {"water_leak", ExposeType::Binary, Access::State, nullptr, "Indicates whether the device detected a water leak", nullptr, 0},
    {"full", ExposeType::Binary, Access::State, nullptr, "Indicates whether the water tank is full", nullptr, 0},
};
constexpr BindingSpec kBind[] = { {6, 0x0500}, {1, 0x0006}, {2, 0x0006}, {3, 0x0006}, {4, 0x0006}, {5, 0x0006} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
    {5, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0x0000},
};
constexpr std::uint8_t kRead0[] = { 0x00, 0x00, 0x03, 0xF0, 0x05, 0xF0 };
constexpr std::uint8_t kRead1[] = { 0x00, 0x00, 0x03, 0xF0 };
constexpr std::uint8_t kRead2[] = { 0x00, 0x00, 0x03, 0xF0 };
constexpr std::uint8_t kRead3[] = { 0x00, 0x00 };
constexpr std::uint8_t kRead4[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps[] = {
    {ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kRead0, sizeof(kRead0), 0, 0x0000},
    {ConfigStepOp::Read, 2, 0x0006, 0x00, 0, kRead1, sizeof(kRead1), 0, 0x0000},
    {ConfigStepOp::Read, 3, 0x0006, 0x00, 0, kRead2, sizeof(kRead2), 0, 0x0000},
    {ConfigStepOp::Read, 4, 0x0006, 0x00, 0, kRead3, sizeof(kRead3), 0, 0x0000},
    {ConfigStepOp::Read, 5, 0x0006, 0x00, 0, kRead4, sizeof(kRead4), 0, 0x0000},
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_5738882a5639;
constexpr const char* kSkip[] = { "water_leak", "full" };

}  // namespace
constexpr FingerprintPair kFp_Water_Station[] = {
    {"Water_Station", "Bacchus"},
    {"Water_Station.Modkam", "Bacchus"},
};

extern const PreparedDefinition kDef_Water_Station{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="Water_Station", .vendor="Bacchus",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kSteps, .config_steps_count=sizeof(kSteps)/sizeof(kSteps[0]),
    .endpoint_map=kEndpoints, .endpoint_map_count=sizeof(kEndpoints)/sizeof(kEndpoints[0]),
    .endpoint_skip_keys=kSkip, .endpoint_skip_keys_count=sizeof(kSkip)/sizeof(kSkip[0]),
    .fingerprints=kFp_Water_Station, .fingerprints_count=sizeof(kFp_Water_Station)/sizeof(kFp_Water_Station[0]),
};

}  // namespace zhc::devices::bacchus
