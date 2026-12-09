// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Schneider Electric converters.
//
// z2m-source: zigbee-herdsman-converters/src/devices/schneider_electric.ts
// (helpers in `schneiderElectricExtend.*`)

#include "definitions/schneider/_shared.hpp"
#include "definitions/_generic/_shared.hpp"   // ZclWriteSpec / tz_zcl_write_attr

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string_view>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/zcl/foundation.hpp"

namespace zhc::schneider {

// ── Generic manuSpecific decoder ──────────────────────────────────
//
// Same structural pattern as `fz_lumi_manu_specific`: walk the
// `SchneiderAttrMap` from `user_config`, look up the numeric attr id
// in `msg.payload` (keyed by the decimal attr id as a string), coerce
// per `SchneiderAttrType`, emit into `out`.
namespace {

bool decode_one(const SchneiderAttrEntry& e,
                 const Value& v,
                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value o{};
    switch (e.type) {
        case SchneiderAttrType::Raw:
            o = v;
            break;
        case SchneiderAttrType::Bool: {
            bool b = false;
            if      (v.type == ValueType::Bool) b = v.b;
            else if (v.type == ValueType::Uint) b = v.u != 0;
            else if (v.type == ValueType::Int)  b = v.i != 0;
            else return false;
            o.type = ValueType::Bool; o.b = b;
            break;
        }
        case SchneiderAttrType::UintU: {
            std::uint64_t u = 0;
            if      (v.type == ValueType::Uint) u = v.u;
            else if (v.type == ValueType::Int)  u = static_cast<std::uint64_t>(v.i);
            else return false;
            o.type = ValueType::Uint; o.u = u;
            break;
        }
        case SchneiderAttrType::Enum: {
            if (!e.enum_table) return false;
            std::uint64_t raw = 0;
            if      (v.type == ValueType::Uint) raw = v.u;
            else if (v.type == ValueType::Int)  raw = static_cast<std::uint64_t>(v.i);
            else return false;
            const char* label = nullptr;
            for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                if (e.enum_table[j].value == raw) {
                    label = e.enum_table[j].label; break;
                }
            }
            if (!label) return false;
            o.type = ValueType::StringRef; o.str = label;
            break;
        }
    }
    out.put(e.out_key, o);
    return true;
}

bool decode_with_map(const DecodedMessage& msg,
                      const SchneiderAttrMap* map,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!map || !map->entries || map->count == 0) return false;
    bool emitted = false;
    for (std::uint8_t i = 0; i < map->count; ++i) {
        const auto& e = map->entries[i];
        char keybuf[8];
        std::snprintf(keybuf, sizeof(keybuf), "%u",
                      static_cast<unsigned>(e.attr_id));
        const Value* v = msg.payload.find(keybuf);
        if (!v) continue;
        if (decode_one(e, *v, out)) emitted = true;
    }
    return emitted;
}

}  // namespace

bool fz_schneider_visa_attrs(const DecodedMessage& msg,
                              const FzConverter& self,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_with_map(msg,
        static_cast<const SchneiderAttrMap*>(self.user_config), out);
}

bool fz_schneider_thermostat_attrs(const DecodedMessage& msg,
                                    const FzConverter& self,
                                    const PreparedDefinition&,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_with_map(msg,
        static_cast<const SchneiderAttrMap*>(self.user_config), out);
}

bool fz_schneider_ballast_attrs(const DecodedMessage& msg,
                                 const FzConverter& self,
                                 const PreparedDefinition&,
                                 RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_with_map(msg,
        static_cast<const SchneiderAttrMap*>(self.user_config), out);
}

// ── Shared enum tables ────────────────────────────────────────────
//
// Z2m source: `schneiderElectricExtend.{visaConfigIndicatorLuminanceLevel,
//   visaConfigIndicatorColor, visaIndicatorMode, visaConfigCurtainStatus}`.

namespace {

constexpr SchneiderEnumEntry kEnumIndicatorLuminance[] = {
    {0, "100"}, {1, "80"}, {2, "60"}, {3, "40"}, {4, "20"}, {5, "0"},
};
constexpr SchneiderEnumEntry kEnumIndicatorColor[] = {
    {0, "white"}, {1, "blue"},
};
// visaIndicatorMode([reverseWithLoad, consistentWithLoad, alwaysOff, alwaysOn])
// is per device: [0, 1, 2, 3] on the UINT8 visa devices, [2, 0, 3, 1] on
// E8332DST350ZB (ENUM8 cluster, kEnumIndicatorModeEnum8).
constexpr SchneiderEnumEntry kEnumIndicatorMode[] = {
    {0, "reverse_with_load"},
    {1, "consistent_with_load"},
    {2, "always_off"},
    {3, "always_on"},
};
constexpr SchneiderEnumEntry kEnumIndicatorModeEnum8[] = {
    {2, "reverse_with_load"},
    {0, "consistent_with_load"},
    {3, "always_off"},
    {1, "always_on"},
};
constexpr SchneiderEnumEntry kEnumCurtainStatus[] = {
    {0, "stop"}, {1, "opening"}, {2, "closing"},
};

// Wiser fipLookup (used with wiserSmartZoneMode tx; we only need the
// inverse map for fz_xxx attrs that emit a label).
constexpr SchneiderEnumEntry kEnumWiserZoneMode[] = {
    {1, "manual"}, {2, "schedule"}, {3, "energy_saver"}, {6, "holiday"},
};

// lightingBallastCfg wiserControlMode (0xE000): fzLocal.wiser_lighting_ballast_configuration
// (constants.wiserDimmerControlMode), and the LK FUGA dimmer's own
// fzLocal.schneider_lighting_ballast_configuration {1: RC, 2: RL}.
constexpr SchneiderEnumEntry kEnumDimmerMode[] = {
    {0, "auto"}, {1, "rc"}, {2, "rl"}, {3, "rl_led"},
};
constexpr SchneiderEnumEntry kEnumDimmerModeLk[] = {
    {1, "RC"}, {2, "RL"},
};

// ── Per-cluster attribute maps ────────────────────────────────────

constexpr SchneiderAttrEntry kVisaSwitchEntries[] = {
    {0x0000, "indicator_luminance_level", SchneiderAttrType::Enum,
        kEnumIndicatorLuminance,
        sizeof(kEnumIndicatorLuminance) / sizeof(kEnumIndicatorLuminance[0])},
    {0x0001, "indicator_color", SchneiderAttrType::Enum,
        kEnumIndicatorColor,
        sizeof(kEnumIndicatorColor) / sizeof(kEnumIndicatorColor[0])},
    {0x0002, "indicator_mode", SchneiderAttrType::Enum,
        kEnumIndicatorMode,
        sizeof(kEnumIndicatorMode) / sizeof(kEnumIndicatorMode[0])},
};
// The _NEW AvatarOn switches: visaIndicatorMode only (no luminance / colour in z2m).
constexpr SchneiderAttrEntry kVisaModeEntries[] = {
    {0x0002, "indicator_mode", SchneiderAttrType::Enum,
        kEnumIndicatorMode,
        sizeof(kEnumIndicatorMode) / sizeof(kEnumIndicatorMode[0])},
};
constexpr SchneiderAttrEntry kVisaSwitchEnum8Entries[] = {
    {0x0000, "indicator_luminance_level", SchneiderAttrType::Enum,
        kEnumIndicatorLuminance,
        sizeof(kEnumIndicatorLuminance) / sizeof(kEnumIndicatorLuminance[0])},
    {0x0001, "indicator_color", SchneiderAttrType::Enum,
        kEnumIndicatorColor,
        sizeof(kEnumIndicatorColor) / sizeof(kEnumIndicatorColor[0])},
    {0x0002, "indicator_mode", SchneiderAttrType::Enum,
        kEnumIndicatorModeEnum8,
        sizeof(kEnumIndicatorModeEnum8) / sizeof(kEnumIndicatorModeEnum8[0])},
};

// Curtain (1ch) extends switch with motorTypeChannel1 + curtainStatusChannel1.
constexpr SchneiderEnumEntry kEnumMotorType[] = {
    {0, "ac_motor"}, {1, "pulse_motor"},
};
constexpr SchneiderAttrEntry kVisaCurtain1Entries[] = {
    {0x0000, "indicator_luminance_level", SchneiderAttrType::Enum,
        kEnumIndicatorLuminance,
        sizeof(kEnumIndicatorLuminance) / sizeof(kEnumIndicatorLuminance[0])},
    {0x0001, "indicator_color", SchneiderAttrType::Enum,
        kEnumIndicatorColor,
        sizeof(kEnumIndicatorColor) / sizeof(kEnumIndicatorColor[0])},
    {0x0002, "indicator_mode", SchneiderAttrType::Enum,
        kEnumIndicatorMode,
        sizeof(kEnumIndicatorMode) / sizeof(kEnumIndicatorMode[0])},
    {0x0003, "motor_type_1",     SchneiderAttrType::Enum,
        kEnumMotorType,
        sizeof(kEnumMotorType) / sizeof(kEnumMotorType[0])},
    {0x0005, "curtain_status_1", SchneiderAttrType::Enum,
        kEnumCurtainStatus,
        sizeof(kEnumCurtainStatus) / sizeof(kEnumCurtainStatus[0])},
};

constexpr SchneiderAttrEntry kVisaCurtain2Entries[] = {
    {0x0000, "indicator_luminance_level", SchneiderAttrType::Enum,
        kEnumIndicatorLuminance,
        sizeof(kEnumIndicatorLuminance) / sizeof(kEnumIndicatorLuminance[0])},
    {0x0001, "indicator_color", SchneiderAttrType::Enum,
        kEnumIndicatorColor,
        sizeof(kEnumIndicatorColor) / sizeof(kEnumIndicatorColor[0])},
    {0x0002, "indicator_mode", SchneiderAttrType::Enum,
        kEnumIndicatorMode,
        sizeof(kEnumIndicatorMode) / sizeof(kEnumIndicatorMode[0])},
    {0x0003, "motor_type_1",     SchneiderAttrType::Enum,
        kEnumMotorType,
        sizeof(kEnumMotorType) / sizeof(kEnumMotorType[0])},
    {0x0004, "motor_type_2",     SchneiderAttrType::Enum,
        kEnumMotorType,
        sizeof(kEnumMotorType) / sizeof(kEnumMotorType[0])},
    {0x0005, "curtain_status_1", SchneiderAttrType::Enum,
        kEnumCurtainStatus,
        sizeof(kEnumCurtainStatus) / sizeof(kEnumCurtainStatus[0])},
    {0x0006, "curtain_status_2", SchneiderAttrType::Enum,
        kEnumCurtainStatus,
        sizeof(kEnumCurtainStatus) / sizeof(kEnumCurtainStatus[0])},
};

// Wiser thermostat custom attrs (read-side). We pass through the most
// common ones as raw uints since z2m's per-device per-attr enum maps
// vary a lot; downstream consumers can interpret as needed.
constexpr SchneiderAttrEntry kThermostatEntries[] = {
    {0xE010, "wiser_zone_mode", SchneiderAttrType::Enum,
        kEnumWiserZoneMode,
        sizeof(kEnumWiserZoneMode) / sizeof(kEnumWiserZoneMode[0])},
    {0xE011, "wiser_hact_config",          SchneiderAttrType::UintU, nullptr, 0},
    {0xE012, "window_open",                SchneiderAttrType::Bool,  nullptr, 0},
    {0xE110, "wiser_specific",             SchneiderAttrType::UintU, nullptr, 0},
    {0xE211, "control_status",             SchneiderAttrType::UintU, nullptr, 0},
    {0xE212, "local_temperature_source",   SchneiderAttrType::UintU, nullptr, 0},
    {0xE213, "control_type",               SchneiderAttrType::UintU, nullptr, 0},
    {0xE216, "thermostat_application",     SchneiderAttrType::UintU, nullptr, 0},
    {0xE217, "heating_fuel",               SchneiderAttrType::UintU, nullptr, 0},
    {0xE218, "heat_transfer_medium",       SchneiderAttrType::UintU, nullptr, 0},
    {0xE21A, "heating_emitter",            SchneiderAttrType::UintU, nullptr, 0},
};

// fz.lighting_ballast_configuration minLevel / maxLevel + the dimmer mode.
constexpr SchneiderAttrEntry kBallastEntries[] = {
    {0x0010, "ballast_minimum_level", SchneiderAttrType::UintU, nullptr, 0},
    {0x0011, "ballast_maximum_level", SchneiderAttrType::UintU, nullptr, 0},
    {0xE000, "dimmer_mode", SchneiderAttrType::Enum,
        kEnumDimmerMode,
        sizeof(kEnumDimmerMode) / sizeof(kEnumDimmerMode[0])},
};
constexpr SchneiderAttrEntry kBallastLkEntries[] = {
    {0x0010, "ballast_minimum_level", SchneiderAttrType::UintU, nullptr, 0},
    {0x0011, "ballast_maximum_level", SchneiderAttrType::UintU, nullptr, 0},
    {0xE000, "dimmer_mode", SchneiderAttrType::Enum,
        kEnumDimmerModeLk,
        sizeof(kEnumDimmerModeLk) / sizeof(kEnumDimmerModeLk[0])},
};

}  // namespace

extern const SchneiderAttrMap kVisaMapSwitch{
    kVisaSwitchEntries,
    sizeof(kVisaSwitchEntries) / sizeof(kVisaSwitchEntries[0]),
};
extern const SchneiderAttrMap kVisaMapMode{
    kVisaModeEntries,
    sizeof(kVisaModeEntries) / sizeof(kVisaModeEntries[0]),
};
extern const SchneiderAttrMap kVisaMapSwitchEnum8{
    kVisaSwitchEnum8Entries,
    sizeof(kVisaSwitchEnum8Entries) / sizeof(kVisaSwitchEnum8Entries[0]),
};
extern const SchneiderAttrMap kVisaMapCurtain1{
    kVisaCurtain1Entries,
    sizeof(kVisaCurtain1Entries) / sizeof(kVisaCurtain1Entries[0]),
};
extern const SchneiderAttrMap kVisaMapCurtain2{
    kVisaCurtain2Entries,
    sizeof(kVisaCurtain2Entries) / sizeof(kVisaCurtain2Entries[0]),
};
extern const SchneiderAttrMap kThermostatMap{
    kThermostatEntries,
    sizeof(kThermostatEntries) / sizeof(kThermostatEntries[0]),
};
extern const SchneiderAttrMap kBallastMap{
    kBallastEntries,
    sizeof(kBallastEntries) / sizeof(kBallastEntries[0]),
};
extern const SchneiderAttrMap kBallastMapLk{
    kBallastLkEntries,
    sizeof(kBallastLkEntries) / sizeof(kBallastLkEntries[0]),
};

// ── Canonical FzConverters ────────────────────────────────────────

#define ZHC_SCHNEIDER_FZ(var, cluster_str, fn_ptr, map_ref)            \
    extern const FzConverter var{                                       \
        .family            = FrameFamily::Zcl,                          \
        .cluster           = cluster_str,                               \
        .type_mask         = type_bit(MessageType::AttributeReport) |   \
                             type_bit(MessageType::ReadResponse),       \
        .command_id        = WILDCARD_CMD_ID,                           \
        .attr_id           = WILDCARD_ATTR_ID,                          \
        .endpoint          = WILDCARD_ENDPOINT,                         \
        .frame_flags_mask  = 0, .frame_flags_value = 0,                 \
        .direction         = Direction::ServerToClient,                 \
        .fn                = { .zcl_fn = &fn_ptr },                     \
        .user_config       = &map_ref,                                  \
    }

ZHC_SCHNEIDER_FZ(kFzSchneiderVisaSwitch,   "visaConfiguration",
                 fz_schneider_visa_attrs,  kVisaMapSwitch);
ZHC_SCHNEIDER_FZ(kFzSchneiderVisaMode,     "visaConfiguration",
                 fz_schneider_visa_attrs,  kVisaMapMode);
ZHC_SCHNEIDER_FZ(kFzSchneiderVisaSwitchEnum8, "visaConfiguration",
                 fz_schneider_visa_attrs,  kVisaMapSwitchEnum8);
ZHC_SCHNEIDER_FZ(kFzSchneiderVisaCurtain1, "visaConfiguration",
                 fz_schneider_visa_attrs,  kVisaMapCurtain1);
ZHC_SCHNEIDER_FZ(kFzSchneiderVisaCurtain2, "visaConfiguration",
                 fz_schneider_visa_attrs,  kVisaMapCurtain2);
ZHC_SCHNEIDER_FZ(kFzSchneiderThermostat,   "hvacThermostat",
                 fz_schneider_thermostat_attrs, kThermostatMap);
ZHC_SCHNEIDER_FZ(kFzSchneiderBallast,      "lightingBallastCfg",
                 fz_schneider_ballast_attrs, kBallastMap);
ZHC_SCHNEIDER_FZ(kFzSchneiderBallastLk,    "lightingBallastCfg",
                 fz_schneider_ballast_attrs, kBallastMapLk);

// addSchneiderLightSwitchConfigurationCluster (0xFF17): the file-local
// indicatorMode() (ledIndication 0x0000, flashOnClick default) and
// switchActions() (0x0001) enumLookups, per button endpoint where a def names one.
namespace {
constexpr SchneiderEnumEntry kEnumLsIndicatorMode[] = {
    {2, "reverse_with_load"}, {0, "consistent_with_load"},
    {3, "always_off"},        {1, "always_on"},
    {4, "flash_on_click"},
};
constexpr SchneiderEnumEntry kEnumSwitchActions[] = {
    {0, "light"},              {254, "light_opposite"},
    {1, "dimmer"},             {253, "dimmer_opposite"},
    {2, "standard_shutter"},   {252, "standard_shutter_opposite"},
    {3, "schneider_shutter"},  {251, "schneider_shutter_opposite"},
    {4, "scene"},              {5, "toggle_light"},
    {6, "toggle_dimmer"},      {7, "alternate_light"},
    {8, "alternate_dimmer"},   {127, "not_used"},
};
constexpr SchneiderAttrEntry kLightSwitchCfgEntries[] = {
    {0x0000, "indicator_mode", SchneiderAttrType::Enum,
        kEnumLsIndicatorMode,
        sizeof(kEnumLsIndicatorMode) / sizeof(kEnumLsIndicatorMode[0])},
    {0x0001, "switch_actions", SchneiderAttrType::Enum,
        kEnumSwitchActions,
        sizeof(kEnumSwitchActions) / sizeof(kEnumSwitchActions[0])},
};
}  // namespace
extern const SchneiderAttrMap kLightSwitchCfgMap{
    kLightSwitchCfgEntries,
    sizeof(kLightSwitchCfgEntries) / sizeof(kLightSwitchCfgEntries[0]),
};
ZHC_SCHNEIDER_FZ(kFzSchneiderLightSwitchConfig,
                 "manuSpecificSchneiderLightSwitchConfiguration",
                 fz_schneider_visa_attrs, kLightSwitchCfgMap);

#undef ZHC_SCHNEIDER_FZ

// ── ZclWriteSpec table + TzConverters ─────────────────────────────
//
// Wire format is identical to Lumi's manu-specific writeAttributes —
// `tz_zcl_write_attr` already encodes fc=0x14 (manu + DDR) when
// `manufacturer_code != 0` and emits `mfg_code_LE` after fc.
//
// Per-device cpps just reference these and let the dispatcher pick
// based on the payload key.

namespace {

// visaConfiguration (0xFC04) — mfg 0x105E
constexpr ::zhc::generic::ZclWriteLookup kLookupIndicatorLuminance[] = {
    {"100", 0}, {"80", 1}, {"60", 2}, {"40", 3}, {"20", 4}, {"0", 5},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupIndicatorColor[] = {
    {"white", 0}, {"blue", 1},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupIndicatorMode[] = {
    {"reverse_with_load", 0}, {"consistent_with_load", 1},
    {"always_off", 2},        {"always_on", 3},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupIndicatorModeEnum8[] = {
    {"reverse_with_load", 2}, {"consistent_with_load", 0},
    {"always_off", 3},        {"always_on", 1},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupCurtainStatus[] = {
    {"stop", 0}, {"opening", 1}, {"closing", 2},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupMotorType[] = {
    {"ac_motor", 0}, {"pulse_motor", 1},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupDimmerMode[] = {
    {"auto", 0}, {"rc", 1}, {"rl", 2}, {"rl_led", 3},
};
constexpr ::zhc::generic::ZclWriteLookup kLookupDimmerModeLk[] = {
    {"RC", 1}, {"RL", 2},
};

// addVisaConfigurationCluster(UINT8): the indicator attributes are written as uint8;
// addVisaConfigurationCluster(ENUM8) (E8332DST350ZB) as enum8.
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorLuminance{
    "indicator_luminance_level", 0x0000, 0x20, kSchneiderMfgCode,
    kLookupIndicatorLuminance,
    sizeof(kLookupIndicatorLuminance) / sizeof(kLookupIndicatorLuminance[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorColor{
    "indicator_color", 0x0001, 0x20, kSchneiderMfgCode,
    kLookupIndicatorColor,
    sizeof(kLookupIndicatorColor) / sizeof(kLookupIndicatorColor[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorMode{
    "indicator_mode", 0x0002, 0x20, kSchneiderMfgCode,
    kLookupIndicatorMode,
    sizeof(kLookupIndicatorMode) / sizeof(kLookupIndicatorMode[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorLuminanceEnum8{
    "indicator_luminance_level", 0x0000, 0x30, kSchneiderMfgCode,
    kLookupIndicatorLuminance,
    sizeof(kLookupIndicatorLuminance) / sizeof(kLookupIndicatorLuminance[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorColorEnum8{
    "indicator_color", 0x0001, 0x30, kSchneiderMfgCode,
    kLookupIndicatorColor,
    sizeof(kLookupIndicatorColor) / sizeof(kLookupIndicatorColor[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorModeEnum8{
    "indicator_mode", 0x0002, 0x30, kSchneiderMfgCode,
    kLookupIndicatorModeEnum8,
    sizeof(kLookupIndicatorModeEnum8) / sizeof(kLookupIndicatorModeEnum8[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecMotorTypeCh1{
    "motor_type_1", 0x0003, 0x20, kSchneiderMfgCode,
    kLookupMotorType,
    sizeof(kLookupMotorType) / sizeof(kLookupMotorType[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecMotorTypeCh2{
    "motor_type_2", 0x0004, 0x20, kSchneiderMfgCode,
    kLookupMotorType,
    sizeof(kLookupMotorType) / sizeof(kLookupMotorType[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecCurtainStatusCh1{
    "curtain_status_1", 0x0005, 0x20, kSchneiderMfgCode,
    kLookupCurtainStatus,
    sizeof(kLookupCurtainStatus) / sizeof(kLookupCurtainStatus[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecCurtainStatusCh2{
    "curtain_status_2", 0x0006, 0x20, kSchneiderMfgCode,
    kLookupCurtainStatus,
    sizeof(kLookupCurtainStatus) / sizeof(kLookupCurtainStatus[0]),
};

// manuSpecificSchneiderLightSwitchConfiguration (0xFF17) — mfg 0x105E
constexpr ::zhc::generic::ZclWriteLookup kLookupLsIndicatorMode[] = {
    {"reverse_with_load", 2}, {"consistent_with_load", 0},
    {"always_off", 3},        {"always_on", 1},
    {"flash_on_click", 4},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecLsIndicatorMode{
    "indicator_mode", 0x0000, 0x30, kSchneiderMfgCode,
    kLookupLsIndicatorMode,
    sizeof(kLookupLsIndicatorMode) / sizeof(kLookupLsIndicatorMode[0]),
};
constexpr ::zhc::generic::ZclWriteLookup kLookupSwitchActions[] = {
    {"light", 0},              {"light_opposite", 254},
    {"dimmer", 1},             {"dimmer_opposite", 253},
    {"standard_shutter", 2},   {"standard_shutter_opposite", 252},
    {"schneider_shutter", 3},  {"schneider_shutter_opposite", 251},
    {"scene", 4},              {"toggle_light", 5},
    {"toggle_dimmer", 6},      {"alternate_light", 7},
    {"alternate_dimmer", 8},   {"not_used", 127},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecSwitchActions{
    "switch_actions", 0x0001, 0x30, kSchneiderMfgCode,
    kLookupSwitchActions,
    sizeof(kLookupSwitchActions) / sizeof(kLookupSwitchActions[0]),
};
constexpr ::zhc::generic::ZclWriteSpec kSpecUpSceneId{
    "up_scene_id", 0x0010, 0x20, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecUpGroupId{
    "up_group_id", 0x0011, 0x21, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecDownSceneId{
    "down_scene_id", 0x0020, 0x20, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecDownGroupId{
    "down_group_id", 0x0021, 0x21, kSchneiderMfgCode, nullptr, 0,
};

// hvacThermostat (0x0201) — mfg 0x105E (Wiser custom attrs)
constexpr ::zhc::generic::ZclWriteSpec kSpecWiserSpecific{
    "wiser_specific", 0xE110, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecLocalTempSrcSelect{
    "local_temperature_source", 0xE212, 0x20, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecControlType{
    "control_type", 0xE213, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecThermoApplication{
    "thermostat_application", 0xE216, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecHeatingFuel{
    "heating_fuel", 0xE217, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecHeatTransferMedium{
    "heat_transfer_medium", 0xE218, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecHeatingEmitter{
    "heating_emitter", 0xE21A, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecWiserZoneMode{
    "wiser_zone_mode", 0xE010, 0x30, kSchneiderMfgCode, nullptr, 0,
};
constexpr ::zhc::generic::ZclWriteSpec kSpecWiserHactConfig{
    "wiser_hact_config", 0xE011, 0x30, kSchneiderMfgCode, nullptr, 0,
};

// lightingBallastCfg (0x0301) — mfg 0x105E
constexpr ::zhc::generic::ZclWriteSpec kSpecDimmerMode{"dimmer_mode", 0xE000, 0x30, kSchneiderMfgCode, kLookupDimmerMode, sizeof(kLookupDimmerMode) / sizeof(kLookupDimmerMode[0]), ::zhc::generic::kZclWriteGetKey};
constexpr ::zhc::generic::ZclWriteSpec kSpecDimmerModeLk{
    "dimmer_mode", 0xE000, 0x30, kSchneiderMfgCode,
    kLookupDimmerModeLk,
    sizeof(kLookupDimmerModeLk) / sizeof(kLookupDimmerModeLk[0]),
};
// tz.ballast_config: minLevel / maxLevel (uint8, profile-wide).
constexpr ::zhc::generic::ZclWriteSpec kSpecBallastMin{"ballast_minimum_level", 0x0010, 0x20, 0, nullptr, 0, ::zhc::generic::kZclWriteRaw, 1, 1, 254};
constexpr ::zhc::generic::ZclWriteSpec kSpecBallastMax{"ballast_maximum_level", 0x0011, 0x20, 0, nullptr, 0, ::zhc::generic::kZclWriteRaw, 1, 1, 254};
// visaWiserCurtain: transition writes onOffTransitionTime = value * 10.
constexpr ::zhc::generic::ZclWriteSpec kSpecWiserCurtainTransition{"transition", 0x0010, 0x21, 0, nullptr, 0, ::zhc::generic::kZclWriteRaw, 10};

}  // namespace

#define ZHC_SCHNEIDER_TZ(var, spec_ref, key_str, cluster_str, cluster_id_v) \
    extern const TzConverter var{                                            \
        .key         = key_str,                                              \
        .cluster     = cluster_str,                                          \
        .cluster_id  = cluster_id_v,                                         \
        .command_id  = 0x02,                                                 \
        .fn          = &::zhc::generic::tz_zcl_write_attr,                   \
        .user_config = &spec_ref,                                            \
    }

// visaConfiguration (0xFC04)
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorLuminance, kSpecIndicatorLuminance,
                 "indicator_luminance_level", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorColor, kSpecIndicatorColor,
                 "indicator_color", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorMode, kSpecIndicatorMode,
                 "indicator_mode", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderMotorTypeCh1, kSpecMotorTypeCh1,
                 "motor_type_1", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderMotorTypeCh2, kSpecMotorTypeCh2,
                 "motor_type_2", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderCurtainStatusCh1, kSpecCurtainStatusCh1,
                 "curtain_status_1", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderCurtainStatusCh2, kSpecCurtainStatusCh2,
                 "curtain_status_2", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorLuminanceEnum8, kSpecIndicatorLuminanceEnum8,
                 "indicator_luminance_level", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorColorEnum8, kSpecIndicatorColorEnum8,
                 "indicator_color", "visaConfiguration", 0xFC04);
ZHC_SCHNEIDER_TZ(kTzSchneiderIndicatorModeEnum8, kSpecIndicatorModeEnum8,
                 "indicator_mode", "visaConfiguration", 0xFC04);

// manuSpecificSchneiderLightSwitchConfiguration (0xFF17)
ZHC_SCHNEIDER_TZ(kTzSchneiderLsIndicatorMode, kSpecLsIndicatorMode,
                 "indicator_mode",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);
ZHC_SCHNEIDER_TZ(kTzSchneiderSwitchActions, kSpecSwitchActions,
                 "switch_actions",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);
ZHC_SCHNEIDER_TZ(kTzSchneiderUpSceneId, kSpecUpSceneId,
                 "up_scene_id",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);
ZHC_SCHNEIDER_TZ(kTzSchneiderUpGroupId, kSpecUpGroupId,
                 "up_group_id",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);
ZHC_SCHNEIDER_TZ(kTzSchneiderDownSceneId, kSpecDownSceneId,
                 "down_scene_id",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);
ZHC_SCHNEIDER_TZ(kTzSchneiderDownGroupId, kSpecDownGroupId,
                 "down_group_id",
                 "manuSpecificSchneiderLightSwitchConfiguration", 0xFF17);

// hvacThermostat (0x0201)
ZHC_SCHNEIDER_TZ(kTzSchneiderWiserSpecific, kSpecWiserSpecific,
                 "wiser_specific", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderLocalTempSrcSelect, kSpecLocalTempSrcSelect,
                 "local_temperature_source", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderControlType, kSpecControlType,
                 "control_type", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderThermoApplication, kSpecThermoApplication,
                 "thermostat_application", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderHeatingFuel, kSpecHeatingFuel,
                 "heating_fuel", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderHeatTransferMedium, kSpecHeatTransferMedium,
                 "heat_transfer_medium", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderHeatingEmitter, kSpecHeatingEmitter,
                 "heating_emitter", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderWiserZoneMode, kSpecWiserZoneMode,
                 "wiser_zone_mode", "hvacThermostat", 0x0201);
ZHC_SCHNEIDER_TZ(kTzSchneiderWiserHactConfig, kSpecWiserHactConfig,
                 "wiser_hact_config", "hvacThermostat", 0x0201);

// lightingBallastCfg (0x0301)
ZHC_SCHNEIDER_TZ(kTzSchneiderDimmerMode, kSpecDimmerMode,
                 "dimmer_mode", "lightingBallastCfg", 0x0301);
ZHC_SCHNEIDER_TZ(kTzSchneiderDimmerModeLk, kSpecDimmerModeLk,
                 "dimmer_mode", "lightingBallastCfg", 0x0301);
ZHC_SCHNEIDER_TZ(kTzSchneiderBallastMin, kSpecBallastMin,
                 "ballast_minimum_level", "lightingBallastCfg", 0x0301);
ZHC_SCHNEIDER_TZ(kTzSchneiderBallastMax, kSpecBallastMax,
                 "ballast_maximum_level", "lightingBallastCfg", 0x0301);
ZHC_SCHNEIDER_TZ(kTzSchneiderWiserCurtainTransition, kSpecWiserCurtainTransition,
                 "transition", "genLevelCtrl", 0x0008);

#undef ZHC_SCHNEIDER_TZ

// ── visaWiserCurtain: a curtain driven through genLevelCtrl ───────
//
// fromZigbee: currentLevel 0-255 → position 0-100 (mapNumberRange, rounded),
// onOffTransitionTime → transition (/ 10 s). toZigbee: position → moveToLevelWithOnOff
// {level 0-255, transtime 0, optionsMask 0, optionsOverride 0}; state OPEN / CLOSE →
// genOnOff on / off, STOP → genLevelCtrl stop {0, 0}. The decoder takes genLevelCtrl
// frames only: an unlabelled custom cluster (visaConfiguration) fails open into every
// converter, and its attribute 0 is not a level.
namespace {

bool fz_wiser_curtain(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&,
                      RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (!msg.cluster || std::strcmp(msg.cluster, "genLevelCtrl") != 0) return false;
    bool emitted = false;
    if (const Value* v = msg.payload.find("0"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Uint;
        o.u = (v->u * 100 + 127) / 255;   // Math.round(v * 100 / 255)
        out.put("position", o);
        emitted = true;
    }
    if (const Value* v = msg.payload.find("16"); v && v->type == ValueType::Uint) {
        Value o{}; o.type = ValueType::Float; o.f = static_cast<float>(v->u) / 10.0f;
        out.put("transition", o);
        emitted = true;
    }
    return emitted;
}

// [0x11 tsn cmd payload…], as the generic command writers.
bool cmd_frame(std::span<std::uint8_t> out, std::uint8_t cmd, std::initializer_list<std::uint8_t> payload,
               std::size_t& out_size) {
    if (out.size() < 3 + payload.size()) return false;
    out[0] = 0x11; out[1] = 0x00; out[2] = cmd;
    std::size_t i = 3;
    for (std::uint8_t b : payload) out[i++] = b;
    out_size = i;
    return true;
}

bool tz_wiser_curtain_position(std::string_view key, const Value& input, const TzConverter&,
                               const PreparedDefinition&, RuntimeContext&,
                               std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "position") return false;
    double pos = 0.0;
    if      (input.type == ValueType::Uint)  pos = static_cast<double>(input.u);
    else if (input.type == ValueType::Int)   pos = static_cast<double>(input.i);
    else if (input.type == ValueType::Float) pos = static_cast<double>(input.f);
    else return false;
    if (!(pos >= 0.0 && pos <= 100.0)) return false;
    const auto level = static_cast<std::uint8_t>(std::floor(pos * 255.0 / 100.0 + 0.5));   // Math.round
    return cmd_frame(out, 0x04, {level, 0x00, 0x00, 0x00, 0x00}, out_size);
}

bool tz_wiser_curtain_state(std::string_view key, const Value& input, const TzConverter&,
                            const PreparedDefinition&, RuntimeContext& ctx,
                            std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "state" || input.type != ValueType::StringRef || !input.str) return false;
    if (std::strcmp(input.str, "OPEN") == 0)  return cmd_frame(out, 0x01, {}, out_size);
    if (std::strcmp(input.str, "CLOSE") == 0) return cmd_frame(out, 0x00, {}, out_size);
    if (std::strcmp(input.str, "STOP") == 0) {
        ctx.tz_cluster_override = 0x0008;   // genLevelCtrl stop
        return cmd_frame(out, 0x03, {0x00, 0x00}, out_size);
    }
    return false;
}

}  // namespace

extern const FzConverter kFzSchneiderWiserCurtain{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = &fz_wiser_curtain },
    .user_config       = nullptr,
};
extern const TzConverter kTzSchneiderWiserCurtainPosition{
    .key = "position", .cluster = "genLevelCtrl", .cluster_id = 0x0008, .command_id = 0x04,
    .fn = tz_wiser_curtain_position, .user_config = nullptr,
};
extern const TzConverter kTzSchneiderWiserCurtainState{
    .key = "state", .cluster = "genOnOff", .cluster_id = 0x0006, .command_id = 0x00,
    .fn = tz_wiser_curtain_state, .user_config = nullptr,
};

// ── Long-tail helpers intentionally NOT ported ────────────────────
//
// The following entries from `schneiderElectricExtend` in z2m are
// not represented here. Each costs ~5 ZclWriteSpec + 1 small enum map
// to land — leave for a follow-up PR.
//
//   * addWiserDeviceInfoCluster                  — Wiser zone/floor
//                                                  metadata cluster.
//   * customFanSwitchConfigurationCluster        — fan-speed labels;
//                                                  z2m generates 4
//                                                  attrs on a custom
//                                                  cluster ID.
//   * dimmingMode                                — `dimmer_mode`
//                                                  toggle on a
//                                                  *different* cluster
//                                                  than `wiserControlMode`.
//   * addHeatingCoolingOutputClusterServer       — Wiser thermostat
//                                                  output config.
//   * visaKeyEventNotification                   — Visa key-press
//                                                  notification (used
//                                                  by E8332RWMZB,
//                                                  E8334RWMZB Freelocate
//                                                  remotes).
//   * addOccupancyConfiguration                  — Wiser PIR-config
//                                                  cluster.
//   * Schneider GreenPower / 0x0B05 PowerTag     — out of scope; needs
//                                                  ZHC core support
//                                                  for unidirectional
//                                                  encrypted GP frames.

// ── Wiser AvatarOn Freelocate keys (W6-T7a, see _shared.hpp) ─────────
namespace {
constexpr const char* kVisaScenes[4] = {"scene_1", "scene_2", "scene_3", "scene_4"};
// Report records: attr u16, type u8, value (fixed-size integer types only here; the key attributes are uint8).
std::size_t fixed_len(std::uint8_t t) {
    switch (t) {
        case 0x08: case 0x10: case 0x18: case 0x20: case 0x28: case 0x30: return 1;
        case 0x09: case 0x19: case 0x21: case 0x29: case 0x31: return 2;
        case 0x0B: case 0x1B: case 0x23: case 0x2B: return 4;
        default: return 0;
    }
}
bool fz_visa_key(const ::zhc::DecodedMessage& msg, const ::zhc::FzConverter&, const ::zhc::PreparedDefinition&,
                 ::zhc::RuntimeContext&, ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto b = msg.raw_body;
    int found = -1;
    for (std::size_t i = 0; i + 3 <= b.size();) {
        const std::uint16_t attr = static_cast<std::uint16_t>(b[i] | (b[i + 1] << 8));
        const std::size_t len = fixed_len(b[i + 2]);
        if (attr >= 0x0020 && attr <= 0x0023 && (found < 0 || int(attr - 0x0020) < found)) found = attr - 0x0020;
        if (len == 0 || i + 3 + len > b.size()) break;
        i += 3 + len;
    }
    if (found < 0) return false;
    ::zhc::Value v{}; v.type = ::zhc::ValueType::StringRef; v.str = kVisaScenes[found];
    out.put("action", v);
    return true;
}
}  // namespace
extern const ::zhc::FzConverter kFzVisaKeyEvent{
    .family = ::zhc::FrameFamily::Zcl, .cluster = "visaConfiguration",
    .type_mask = ::zhc::type_bit(::zhc::MessageType::AttributeReport), .command_id = ::zhc::WILDCARD_CMD_ID,
    .attr_id = ::zhc::WILDCARD_ATTR_ID, .endpoint = ::zhc::WILDCARD_ENDPOINT, .frame_flags_mask = 0,
    .frame_flags_value = 0, .direction = ::zhc::Direction::ServerToClient, .fn = {.zcl_fn = fz_visa_key},
    .user_config = nullptr};

}  // namespace zhc::schneider
