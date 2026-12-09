// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Shelly BLU DoorWindow Mini ZB (SBDW-203C) and Outdoor ZB (SBDW-302C)
// (z2m v26.125.0 window). Fingerprints: modelID "BLU DoorWindow Mini ZB" /
// "BLU DoorWindow Outdoor ZB", manufacturerName "Shelly".
// fzLocal.blu_door_window reads ssIasZone zoneStatus (zone type 0x0016, door/
// window handle) from the status-change command and from attribute reports:
// alarm1=0 alarm2=0 closed, alarm1=1 alarm2=0 tilted, alarm1=1 alarm2=1 open;
// contact = closed; battery_low = bit3. Plus m.battery and identify.
// The Mini adds shellyLightLevel: Shelly cluster 0xFC21 (manufacturer code
// 0x1490), lightLevel 0x0000 u8 dark/twilight/bright, reported every 60-900 s.
// Its dark/bright_threshold attributes are UINT24 writes, which ZclWriteSpec
// cannot encode; deferred.
// z2m-source: shelly.ts #SBDW-203C #SBDW-302C + fzLocal.blu_door_window.
// W5-T1 adds SBDW-103C (fingerprint "BLU DoorWindow ZB" / Shelly) and SBMO-103Z ("BLU Motion ZB" / Shelly) with
// shellyLightLevel complete: light_level (0xFC21 0x0000) plus dark_threshold / bright_threshold (0x0001 /
// 0x0002, u24 lx, Shelly code 0x1490); binds genPowerCfg + 0xFC21, reports battery {1 h, MAX, 10} and
// lightLevel {60, 900, 0}. SBMO-103Z: iasZoneAlarm occupancy alarm_1 + battery_low, motion_sensitivity =
// ssIasZone currentZoneSensitivityLevel (low 1 / medium 2 / high 3). Deferred: identify; configure reads.
// z2m-source: shelly.ts #SBDW-103C #SBMO-103Z
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/ias_zone_alarm.hpp"
#include "definitions/_generic/zcl_extend.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::shelly {
namespace {

constexpr std::uint16_t kShellyManufacturerCode = 0x1490;

bool fz_blu_door_window(const DecodedMessage& msg, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::uint32_t status = 0;
    if (msg.type == MessageType::Command) {
        if (msg.command_id != 0x00) return false;   // statusChangeNotification
        const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
        if (msg.raw_data.size() < hdr + 2) return false;
        status = static_cast<std::uint32_t>(msg.raw_data[hdr]) |
                 (static_cast<std::uint32_t>(msg.raw_data[hdr + 1]) << 8);
    } else {
        const Value* v = msg.payload.find("2");     // attr 0x0002 zoneStatus
        if (!v || v->type != ValueType::Uint) return false;
        status = static_cast<std::uint32_t>(v->u);
    }
    const bool alarm1 = (status & 0x01u) != 0;
    const bool alarm2 = (status & 0x02u) != 0;
    const char* position = !alarm1 && !alarm2 ? "closed"
                         : alarm1 && !alarm2  ? "tilted"
                                              : "open";
    Value b{}; b.type = ValueType::Bool;
    b.b = !alarm1 && !alarm2;          out.put("contact", b);
    Value s{}; s.type = ValueType::StringRef; s.str = position;
    out.put("handle_position", s);
    b.b = (status & 0x08u) != 0;       out.put("battery_low", b);
    return true;
}

constexpr FzConverter kFzBluDoorWindow{
    .family            = FrameFamily::Zcl,
    .cluster           = "ssIasZone",
    .type_mask         = type_bit(MessageType::Command) |
                         type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_blu_door_window },
    .user_config       = nullptr,
};

constexpr ::zhc::generic::ZclWriteLookup kLightLevels[] = {
    {"dark", 0}, {"twilight", 1}, {"bright", 2} };
// shellyLightLevel with its two thresholds (SBDW-103C, SBMO-103Z, SBDW-203C, SBHT-103C).
constexpr ::zhc::generic::ZclAttrRow kRowsLightLevelFull[] = {
    {0x0000, "light_level", 1, kLightLevels, sizeof(kLightLevels) / sizeof(kLightLevels[0])},
    {0x0001, "dark_threshold"},
    {0x0002, "bright_threshold"},
};
// W6-T6b: z2m decodes the custom cluster's attributes with or without the code (herdsman resolves the custom
// cluster by id), so the map is not gated; 0xFC21 is named now (cluster_names.hpp shellyLightLevel). Shared with
// SBHT-103C and SBDW-203C.
constexpr ::zhc::generic::ZclAttrMap kMapLightLevelFull{
    kRowsLightLevelFull, sizeof(kRowsLightLevelFull)/sizeof(kRowsLightLevelFull[0]), 0x0000 };
constexpr FzConverter kFzLightLevelFull = ::zhc::generic::zcl_attr_fz("shellyLightLevel", &kMapLightLevelFull);

const FzConverter* const kFz_SBDW_203C[] = {
    &kFzBluDoorWindow,
    &::zhc::generic::kFzBattery,
    &kFzLightLevelFull,   // W6-T6b: + dark / bright thresholds (z2m shellyLightLevel)
};
const FzConverter* const kFz_SBDW_302C[] = {
    &kFzBluDoorWindow,
    &::zhc::generic::kFzBattery,
};



constexpr ::zhc::generic::ZclWriteSpec kDarkSpec{ "dark_threshold", 0x0001, 0x22, kShellyManufacturerCode, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kBrightSpec{ "bright_threshold", 0x0002, 0x22, kShellyManufacturerCode, nullptr, 0 };
// UINT24: herdsman refuses above 16777215 (type_range_write_tz).
constexpr TzConverter kTzDark = ::zhc::generic::type_range_write_tz("shellyLightLevel", 0xFC21, &kDarkSpec);
constexpr TzConverter kTzBright = ::zhc::generic::type_range_write_tz("shellyLightLevel", 0xFC21, &kBrightSpec);
constexpr ::zhc::generic::IasZoneAlarmCfg kMotion{
    "occupancy", "occupancy", ::zhc::generic::kIasAlarm1 | ::zhc::generic::kIasBatteryLow, false };
constexpr FzConverter kFzMotion = ::zhc::generic::ias_zone_alarm_fz(&kMotion);
constexpr ::zhc::generic::ZclWriteLookup kSensitivity[] = { {"low", 1}, {"medium", 2}, {"high", 3} };
constexpr ::zhc::generic::ZclAttrRow kSensRows[] = {
    {0x0013, "motion_sensitivity", 1, kSensitivity, sizeof(kSensitivity) / sizeof(kSensitivity[0])} };
constexpr ::zhc::generic::ZclAttrMap kSensMap{ kSensRows, 1 };
constexpr FzConverter kFzSensitivity = ::zhc::generic::zcl_attr_fz("ssIasZone", &kSensMap);
constexpr ::zhc::generic::ZclWriteSpec kSensSpec{ "motion_sensitivity", 0x0013, 0x20, 0, kSensitivity,
                                                  sizeof(kSensitivity) / sizeof(kSensitivity[0]) };
constexpr TzConverter kTzSensitivity = ::zhc::generic::zcl_write_tz("ssIasZone", 0x0500, &kSensSpec);
const FzConverter* const kFz_SBDW_103C[] = { &kFzBluDoorWindow, &::zhc::generic::kFzBattery, &kFzLightLevelFull };
const FzConverter* const kFz_SBMO_103Z[] = {
    &kFzMotion, &::zhc::generic::kFzBattery, &kFzLightLevelFull, &kFzSensitivity };
const TzConverter* const kTz_SBDW_103C[] = { &kTzDark, &kTzBright };
const TzConverter* const kTz_SBMO_103Z[] = { &kTzDark, &kTzBright, &kTzSensitivity };
constexpr const char* kHandlePositions[] = { "closed", "tilted", "open" };
constexpr const char* kLightLevelOpts[] = { "dark", "twilight", "bright" };
constexpr Expose kExp_SBDW_203C[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"handle_position", ExposeType::Enum, Access::State, nullptr,
     "Handle position: closed, tilted (partly open), or open", kHandlePositions, 3},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
    {"light_level", ExposeType::Enum, Access::State, nullptr, "Coarse light level", kLightLevelOpts, 3},
    {"dark_threshold", ExposeType::Numeric, Access::StateSet, "lx", "Lux threshold below which light level is dark", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
    {"bright_threshold", ExposeType::Numeric, Access::StateSet, "lx", "Lux threshold above which light level is bright", nullptr, 0, ExposeCategory::State, 0, 65535, 0},
};
constexpr Expose kExp_SBDW_302C[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"handle_position", ExposeType::Enum, Access::State, nullptr,
     "Handle position: closed, tilted (partly open), or open", kHandlePositions, 3},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    {"battery", ExposeType::Numeric, Access::State, "%", nullptr, nullptr, 0},
};


#define LIGHT_LEVEL_EXPOSES \
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0, \
     ExposeCategory::Diagnostic, 0, 100, 0}, \
    {"light_level", ExposeType::Enum, Access::State, nullptr, "Coarse light level", kLightLevelOpts, \
     sizeof(kLightLevelOpts) / sizeof(kLightLevelOpts[0])}, \
    {"dark_threshold", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 65535, 0}, \
    {"bright_threshold", ExposeType::Numeric, Access::StateSet, "lx", nullptr, nullptr, 0, ExposeCategory::State, 0, 65535, 0}
constexpr Expose kExp_SBDW_103C[] = {
    {"contact", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"handle_position", ExposeType::Enum, Access::State, nullptr,
     "Handle position: closed, tilted (partly open), or open", kHandlePositions,
     sizeof(kHandlePositions) / sizeof(kHandlePositions[0])},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    LIGHT_LEVEL_EXPOSES,
};
constexpr const char* kSensitivityOpts[] = { "low", "medium", "high" };
constexpr Expose kExp_SBMO_103Z[] = {
    {"occupancy", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0},
    {"battery_low", ExposeType::Binary, Access::State, nullptr, nullptr, nullptr, 0, ExposeCategory::Diagnostic},
    LIGHT_LEVEL_EXPOSES,
    {"motion_sensitivity", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kSensitivityOpts,
     sizeof(kSensitivityOpts) / sizeof(kSensitivityOpts[0]), ExposeCategory::Config},
};
#undef LIGHT_LEVEL_EXPOSES
static constexpr const auto& kBindings_BLU_LightLevel = ::zhc::shared_tables::kTbl_BindingSpec_ae5f7402dec2;
constexpr ReportingSpec kReports_BLU_LightLevel[] = {
    {1, 0x0001, 0x0021, 0x20, 3600, 65000, 10, 0},
    {1, 0xFC21, 0x0000, 0x20, 60, 900, 0, kShellyManufacturerCode},
};
constexpr FingerprintPair kFp_SBDW_103C[] = { {"BLU DoorWindow ZB", "Shelly"} };
constexpr FingerprintPair kFp_SBMO_103Z[] = { {"BLU Motion ZB", "Shelly"} };

static constexpr const auto& kBindings_SBDW_203C = ::zhc::shared_tables::kTbl_BindingSpec_ae5f7402dec2;
static constexpr const auto& kBindings_SBDW_302C = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
constexpr ReportingSpec kReports_SBDW_203C[] = {
    {1, 0xFC21, 0x0000, 0x20, 60, 900, 0, kShellyManufacturerCode},
};

// z2m configure: battery read, the IAS zoneStatus read (0x0002), the light level (code 0x1490).
constexpr std::uint8_t kReadBat_SBDW_203C[] = { 0x21, 0x00 };
constexpr std::uint8_t kReadZone_SBDW_203C[] = { 0x02, 0x00 };
constexpr std::uint8_t kReadLevel_SBDW_203C[] = { 0x00, 0x00 };
constexpr ConfigStep kSteps_SBDW_203C[] = {
    {ConfigStepOp::Read, 1, 0x0500, 0x00, 0, kReadZone_SBDW_203C, sizeof(kReadZone_SBDW_203C), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBat_SBDW_203C, sizeof(kReadBat_SBDW_203C), 0, 0x0000},
    {ConfigStepOp::Read, 1, 0xFC21, 0x00, 0, kReadLevel_SBDW_203C, sizeof(kReadLevel_SBDW_203C), 0, 0x1490},
};
constexpr const char* kModels_SBDW_203C[] = { "BLU DoorWindow Mini ZB" };
constexpr const char* kModels_SBDW_302C[] = { "BLU DoorWindow Outdoor ZB" };
constexpr const char* kManus_Shelly[] = { "Shelly" };

}  // namespace

extern const PreparedDefinition kDef_SBDW_203C{
    .zigbee_models=kModels_SBDW_203C, .zigbee_models_count=sizeof(kModels_SBDW_203C)/sizeof(kModels_SBDW_203C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_Shelly, .manufacturer_names_count=sizeof(kManus_Shelly)/sizeof(kManus_Shelly[0]),
    .model="SBDW-203C", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_SBDW_203C, .exposes_count=sizeof(kExp_SBDW_203C)/sizeof(kExp_SBDW_203C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SBDW_203C, .from_zigbee_count=sizeof(kFz_SBDW_203C)/sizeof(kFz_SBDW_203C[0]),
    .to_zigbee=kTz_SBDW_103C, .to_zigbee_count=sizeof(kTz_SBDW_103C)/sizeof(kTz_SBDW_103C[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SBDW_203C, .bindings_count=sizeof(kBindings_SBDW_203C)/sizeof(kBindings_SBDW_203C[0]),
    .reports=kReports_SBDW_203C, .reports_count=sizeof(kReports_SBDW_203C)/sizeof(kReports_SBDW_203C[0]),
    .config_steps=kSteps_SBDW_203C, .config_steps_count=sizeof(kSteps_SBDW_203C)/sizeof(kSteps_SBDW_203C[0]),
};

extern const PreparedDefinition kDef_SBDW_302C{
    .zigbee_models=kModels_SBDW_302C, .zigbee_models_count=sizeof(kModels_SBDW_302C)/sizeof(kModels_SBDW_302C[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_Shelly, .manufacturer_names_count=sizeof(kManus_Shelly)/sizeof(kManus_Shelly[0]),
    .model="SBDW-302C", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_SBDW_302C, .exposes_count=sizeof(kExp_SBDW_302C)/sizeof(kExp_SBDW_302C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SBDW_302C, .from_zigbee_count=sizeof(kFz_SBDW_302C)/sizeof(kFz_SBDW_302C[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_SBDW_302C, .bindings_count=sizeof(kBindings_SBDW_302C)/sizeof(kBindings_SBDW_302C[0]),
};

extern const PreparedDefinition kDef_SBDW_103C{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBDW-103C", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_SBDW_103C, .exposes_count=sizeof(kExp_SBDW_103C)/sizeof(kExp_SBDW_103C[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SBDW_103C, .from_zigbee_count=sizeof(kFz_SBDW_103C)/sizeof(kFz_SBDW_103C[0]),
    .to_zigbee=kTz_SBDW_103C, .to_zigbee_count=sizeof(kTz_SBDW_103C)/sizeof(kTz_SBDW_103C[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_BLU_LightLevel, .bindings_count=sizeof(kBindings_BLU_LightLevel)/sizeof(kBindings_BLU_LightLevel[0]),
    .reports=kReports_BLU_LightLevel, .reports_count=sizeof(kReports_BLU_LightLevel)/sizeof(kReports_BLU_LightLevel[0]),
    .fingerprints=kFp_SBDW_103C, .fingerprints_count=sizeof(kFp_SBDW_103C)/sizeof(kFp_SBDW_103C[0]),
};

extern const PreparedDefinition kDef_SBMO_103Z{
    .zigbee_models=nullptr, .zigbee_models_count=0,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="SBMO-103Z", .vendor="Shelly",
    .meta=nullptr, .exposes=kExp_SBMO_103Z, .exposes_count=sizeof(kExp_SBMO_103Z)/sizeof(kExp_SBMO_103Z[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_SBMO_103Z, .from_zigbee_count=sizeof(kFz_SBMO_103Z)/sizeof(kFz_SBMO_103Z[0]),
    .to_zigbee=kTz_SBMO_103Z, .to_zigbee_count=sizeof(kTz_SBMO_103Z)/sizeof(kTz_SBMO_103Z[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_BLU_LightLevel, .bindings_count=sizeof(kBindings_BLU_LightLevel)/sizeof(kBindings_BLU_LightLevel[0]),
    .reports=kReports_BLU_LightLevel, .reports_count=sizeof(kReports_BLU_LightLevel)/sizeof(kReports_BLU_LightLevel[0]),
    .fingerprints=kFp_SBMO_103Z, .fingerprints_count=sizeof(kFp_SBMO_103Z)/sizeof(kFp_SBMO_103Z[0]),
};

// W6-T6b: the shellyLightLevel converters for SBHT-103C (She_SBHT_103C.cpp).
extern const FzConverter kFzShellyLightLevel{kFzLightLevelFull};
extern const TzConverter kTzShellyDarkThreshold{kTzDark};
extern const TzConverter kTzShellyBrightThreshold{kTzBright};

}  // namespace zhc::devices::shelly
