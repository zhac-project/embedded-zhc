// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Diyruz DIYRuZ_Zintercom — Matrix intercom auto opener.
// W6-T5b: written from z2m v26.139.0 run on this model (w6t5b/run.js + gen_full.py): every expose with z2m's
// name / type / access, decoded by the library converter z2m's key maps to or by an attribute row inferred from
// z2m's own fromZigbee (raw sweep), written with the frame z2m's convertSet sends per value; configure = z2m's
// configure (endpoint 0 = every endpoint with the cluster).
// z2m-source: diyruz.ts #DIYRuZ_Zintercom.
#include "definitions/_generic/zcl_extend.hpp"

namespace zhc::devices::diyruz {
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

constexpr ZclWriteLookup kLk_0[] = { {"idle", 0}, {"ring", 1}, {"talk", 2}, {"open", 3}, {"drop", 4} };
constexpr ZclWriteLookup kLk_1[] = { {"never", 0}, {"once", 1}, {"always", 2}, {"drop", 3} };
constexpr ZclWriteLookup kLk_3[] = { {"ON", 1}, {"OFF", 0} };
constexpr ZclAttrRow kRows0[] = { {0x0050, "state", 1, kLk_0, sizeof(kLk_0) / sizeof(kLk_0[0])}, {0x0051, "mode", 1, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0])}, {0x0052, "sound", 1, nullptr, 0, kZclAttrFlagBool}, {0x0053, "time_ring"}, {0x0054, "time_talk"}, {0x0055, "time_open"}, {0x0057, "time_bell"}, {0x0056, "time_report"} };
constexpr ZclAttrMap kMap0{kRows0, sizeof(kRows0) / sizeof(kRows0[0]), 0x0000};
constexpr FzConverter kFzA0 = zcl_attr_fz("closuresDoorLock", &kMap0);
constexpr ZclWriteSpec kSpec0{"mode", 0x0051, 0x30, 0x0000, kLk_1, sizeof(kLk_1) / sizeof(kLk_1[0]), ::zhc::generic::kZclWriteLookupElseNumber};
constexpr TzConverter kTzA0 = zcl_write_tz("closuresDoorLock", 0x0101, &kSpec0);
constexpr ZclWriteSpec kSpec1{"sound", 0x0052, 0x10, 0x0000, kLk_3, sizeof(kLk_3) / sizeof(kLk_3[0]), ::zhc::generic::kZclWriteGetKey};
constexpr TzConverter kTzA1 = zcl_write_tz("closuresDoorLock", 0x0101, &kSpec1);
// time_* / time_report are UINT8 under z2m's 0..600 / 0..1440 exposes: herdsman throws above 255, so they are refused.
constexpr ZclWriteSpec kSpec2{"time_ring", 0x0053, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA2 = type_range_write_tz("closuresDoorLock", 0x0101, &kSpec2);
constexpr ZclWriteSpec kSpec3{"time_talk", 0x0054, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA3 = type_range_write_tz("closuresDoorLock", 0x0101, &kSpec3);
constexpr ZclWriteSpec kSpec4{"time_open", 0x0055, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA4 = type_range_write_tz("closuresDoorLock", 0x0101, &kSpec4);
constexpr ZclWriteSpec kSpec5{"time_bell", 0x0057, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA5 = type_range_write_tz("closuresDoorLock", 0x0101, &kSpec5);
constexpr ZclWriteSpec kSpec6{"time_report", 0x0056, 0x20, 0x0000, nullptr, 0};
constexpr TzConverter kTzA6 = type_range_write_tz("closuresDoorLock", 0x0101, &kSpec6);
constexpr const char* kV_state[] = { "idle", "ring", "talk", "open", "drop" };
constexpr const char* kV_mode[] = { "never", "once", "always", "drop" };
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzBattery,
    &kFzA0,
};
const TzConverter* const kTz[] = {
    &kTzA0,
    &kTzA1,
    &kTzA2,
    &kTzA3,
    &kTzA4,
    &kTzA5,
    &kTzA6,
};
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::State, nullptr, "Current state", kV_state, sizeof(kV_state) / sizeof(kV_state[0]), ExposeCategory::State},
    {"mode", ExposeType::Enum, Access::StateSet, nullptr, "Select open mode", kV_mode, sizeof(kV_mode) / sizeof(kV_mode[0]), ExposeCategory::State},
    {"sound", ExposeType::Binary, Access::StateSet, nullptr, "Enable or disable sound", nullptr, 0, ExposeCategory::State},
    {"time_ring", ExposeType::Numeric, Access::StateSet, "sec", "Time to ring before answer", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"time_talk", ExposeType::Numeric, Access::StateSet, "sec", "Time to hold before open", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"time_open", ExposeType::Numeric, Access::StateSet, "sec", "Time to open before end", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"time_bell", ExposeType::Numeric, Access::StateSet, "sec", "Time after last bell to finish ring", nullptr, 0, ExposeCategory::State, 0, 600, 0},
    {"time_report", ExposeType::Numeric, Access::StateSet, "min", "Reporting interval", nullptr, 0, ExposeCategory::State, 0, 1440, 0},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100, 0},
};
constexpr BindingSpec kBind[] = { {1, 0x0101}, {1, 0x0001} };
constexpr ReportingSpec kRep[] = {
    {1, 0x0001, 0x0021, 0x20, 0, 3600, 0, 0x0000},
    {1, 0x0001, 0x0020, 0x20, 0, 3600, 0, 0x0000},
    {1, 0x0101, 0x0050, 0x30, 0, 3600, 0, 0x0000},
};
constexpr const char* kModels[] = { "DIY_Zintercom" };

}  // namespace

extern const PreparedDefinition kDef_DIYRuZ_Zintercom{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="DIYRuZ_Zintercom", .vendor="Diyruz",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
};

}  // namespace zhc::devices::diyruz
