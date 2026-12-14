// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Atlantic GW003-AS-IN-TE-FC — hand-rewritten 2026-04-29a sweep.
// Interface Naviclim for Takao air conditioners.
//
// z2m-source: atlantic.ts #GW003-AS-IN-TE-FC.
//
// 2026-06-10 parity pass: graduated from generated/ to add a vendor-extras
// Fz decoder. The generic kFzThermostat decodes ONLY hvacThermostat attrs
// 0x0000 (local_temperature), 0x0012 (occupied_heating_setpoint) and 0x001C
// (system_mode). z2m's fz.thermostat additionally decodes
// occupiedCoolingSetpoint (attr 0x0011) -> occupied_cooling_setpoint and
// programingOperMode (attr 0x0025) -> programming_operation_mode, both of
// which this def EXPOSES. The generic kFzThermostat drops the first:
// kFzAtlanticThermostatExtras decodes it (in °C, same convention as
// kFzThermostat); the second is kFzThermostatZ2m's (z2m's words).
//
// Wire format notes:
//   * Default device endpoint is 1 for all hvacFanCtrl/hvacThermostat
//     traffic. z2m additionally binds endpoint 232 → haDiagnostic
//     (a Philips manuSpecificPhilips2 quirk for IRP companion); the
//     ZDO bind is registered, but no Fz on this firmware emits anything
//     interesting from it.
//   * Four manuSpec writes target manufacturerCode = 0x125B
//     (ATLANTIC_GROUP):
//        - hvacFanCtrl  attr 0x1000 (4096) BOOL  → quiet_fan
//        - hvacThermostat attr 0x4273 (17011) ENUM8 → ac_louver_position
//        - hvacThermostat attr 0x4274 (17012) BOOL  → swing_mode
//        - hvacThermostat attr 0x4270 (17008) BOOL  → preset[boost]
//     The full TS `preset` converter coordinates three writes
//     (activity attr 0x4275, programingOperMode std attr, boost attr
//     0x4270). Only the boost leg is wired here — see PARITY doc.

// W6-T4: z2m fz.thermostat names / tz.thermostat_* writers (z2m-source: atlantic.ts #GW003-AS-IN-TE-FC).
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/thermostat_extra.hpp"

namespace zhc::devices::atlantic {

namespace {

using ::zhc::Access;
using ::zhc::BindingSpec;
using ::zhc::Expose;
using ::zhc::ExposeType;
using ::zhc::FzConverter;
using ::zhc::PreparedDefinition;
using ::zhc::TzConverter;
using ::zhc::generic::ZclWriteSpec;

constexpr std::uint16_t kAtlanticMfgCode = 0x125B;

// hvacThermostat attribute ids (manuSpec, ATLANTIC_GROUP).
constexpr std::uint16_t kAttrPresetBoost   = 0x4270;  // 17008
constexpr std::uint16_t kAttrLouverPos     = 0x4273;  // 17011
constexpr std::uint16_t kAttrSwingMode     = 0x4274;  // 17012
// hvacFanCtrl attribute id (manuSpec, ATLANTIC_GROUP).
constexpr std::uint16_t kAttrQuietFan      = 0x1000;  // 4096

// ── enum / lookup tables ───────────────────────────────────────────

// ac_louver_position (TS thermostatPositions): 1..4.
// SPA-friendly labels also accepted; SPA may submit either label or u8.
constexpr ::zhc::generic::ZclWriteLookup kLookupLouverPos[] = {
    {"quarter_open",        1},
    {"half_open",            2},
    {"three_quarters_open",  3},
    {"fully_open",           4},
};

// ── ZclWriteSpec table ──────────────────────────────────────────────

constexpr ZclWriteSpec kSpecQuietFan{"quiet_fan", kAttrQuietFan, 0x10, kAtlanticMfgCode, nullptr, 0, ::zhc::generic::kZclWriteBoolOnly};
constexpr ZclWriteSpec kSpecLouverPos{"ac_louver_position", kAttrLouverPos, 0x30, kAtlanticMfgCode, kLookupLouverPos, sizeof(kLookupLouverPos)/sizeof(kLookupLouverPos[0]), ::zhc::generic::kZclWriteExact};
constexpr ::zhc::generic::ZclWriteLookup kH3Lk_kSpecSwingMode_0[] = {{"on", 1}, {"off", 0}};   // W6-H3: z2m's words / values
constexpr ZclWriteSpec kSpecSwingMode{"swing_mode", kAttrSwingMode, 0x10, kAtlanticMfgCode, kH3Lk_kSpecSwingMode_0, sizeof(kH3Lk_kSpecSwingMode_0) / sizeof(kH3Lk_kSpecSwingMode_0[0])};
constexpr ZclWriteSpec kSpecPresetBoost{
    "preset_boost",      kAttrPresetBoost, 0x10, kAtlanticMfgCode, nullptr, 0,
};
// 2026-04-29c: 2nd + 3rd legs of z2m's `preset` Tz now wired
// (was BLOCKED on multi-frame Tz). Activity is mfg ENUM8 attr
// 0x4275; eco rides standard programingOperMode (attr 0x0025).
// Caller toggles each leg independently — atomic preset
// switching (which clears other legs) requires runtime
// multi-frame Tz support (deferred).
constexpr std::uint16_t kAttrPresetActivity     = 0x4275;
constexpr std::uint16_t kAttrProgramingOperMode = 0x0025;
constexpr ZclWriteSpec kSpecPresetActivity{
    "preset_activity",   kAttrPresetActivity, 0x30 /* ENUM8 */, kAtlanticMfgCode,
    nullptr, 0,
};
constexpr ZclWriteSpec kSpecPresetEcoOper{
    "preset_eco_oper_mode", kAttrProgramingOperMode, 0x30 /* ENUM8 */, 0,
    nullptr, 0,
};

// ── per-attribute Tz converters ─────────────────────────────────────

extern const TzConverter kTzAtlanticQuietFan{
    .key         = "quiet_fan",
    .cluster     = "hvacFanCtrl",
    .cluster_id  = 0x0202,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecQuietFan,
};

extern const TzConverter kTzAtlanticLouverPos{
    .key         = "ac_louver_position",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecLouverPos,
};

extern const TzConverter kTzAtlanticSwingMode{
    .key         = "swing_mode",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecSwingMode,
};

extern const TzConverter kTzAtlanticPresetBoost{
    .key         = "preset_boost",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecPresetBoost,
};

extern const TzConverter kTzAtlanticPresetActivity{
    .key         = "preset_activity",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecPresetActivity,
};

extern const TzConverter kTzAtlanticPresetEcoOper{
    .key         = "preset_eco_oper_mode",
    .cluster     = "hvacThermostat",
    .cluster_id  = 0x0201,
    .command_id  = 0x02,
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecPresetEcoOper,
};

// ── vendor-extras Fz: cooling setpoint + programming_operation_mode ──
//
// Mirrors the two legs of z2m fz.thermostat that the generic
// kFzThermostat omits. Standard hvacThermostat attrs (NOT manuSpec):
//   * 0x0011 OccupiedCoolingSetpoint (s16) → occupied_cooling_setpoint
//   * 0x0025 ProgrammingOperationMode (u8 map) → programming_operation_mode
// The cooling setpoint is °C (s16 / 100) like kFzThermostat's setpoint;
// programming_operation_mode is decoded by kFzThermostatZ2m (z2m
// thermostatProgrammingOperationModes: 0 setpoint / 1 schedule /
// 3 schedule_with_preheat / 4 eco).
bool fz_atlantic_thermostat_extras(
        const ::zhc::DecodedMessage& msg,
        const FzConverter&,
        const PreparedDefinition&,
        ::zhc::RuntimeContext&,
        ::zhc::FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool emitted = false;
    // attr 0x0011 (decimal 17) — OccupiedCoolingSetpoint (s16 / 100, °C).
    if (::zhc::generic::put_thermostat_celsius(out, "occupied_cooling_setpoint",
                                               msg.payload.find("17"), 100, false))
        emitted = true;
    // attr 0x0025 (ProgrammingOperationMode) is kFzThermostatZ2m's: z2m's fz.thermostat publishes the word (setpoint / schedule /
    // schedule_with_preheat / eco), the expose lists them and the writer takes them (access round 2026-12-14).
    return emitted;
}

extern const FzConverter kFzAtlanticThermostatExtras{
    .family            = ::zhc::FrameFamily::Zcl,
    .cluster           = "hvacThermostat",
    .type_mask         = ::zhc::type_bit(::zhc::MessageType::AttributeReport) |
                         ::zhc::type_bit(::zhc::MessageType::ReadResponse),
    .command_id        = ::zhc::WILDCARD_CMD_ID,
    .attr_id           = ::zhc::WILDCARD_ATTR_ID,
    .endpoint          = ::zhc::WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = ::zhc::Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_atlantic_thermostat_extras },
    .user_config       = nullptr,
};

// ── enum value strings for exposes ──────────────────────────────────

constexpr const char* kSystemModeValues[] = {
    "off", "heat", "cool", "auto", "dry", "fan_only",
};
constexpr const char* kFanModeValues[] = {
    "off", "low", "medium", "high", "auto",
};
constexpr const char* kSwingModeValues[] = {
    "on", "off",
};
constexpr const char* kPresetBoostValues[] = {
    "true", "false",
};
constexpr const char* kLouverPosValues[] = {
    "quarter_open", "half_open", "three_quarters_open", "fully_open",
};
// z2m thermostatProgrammingOperationModes (raw map): 0/1/3/4.
constexpr const char* kProgOperModeValues[] = {
    "setpoint", "schedule", "schedule_with_preheat", "eco",
};

// ── converter tables ────────────────────────────────────────────────

const FzConverter* const kFz_GW003_AS_IN_TE_FC[] = {
    &::zhc::generic::kFzThermostatZ2m,
    &::zhc::generic::kFzFanMode,
    // Adds occupied_cooling_setpoint (attr 0x0011), which kFzThermostat drops
    // (programming_operation_mode, attr 0x0025, is kFzThermostatZ2m's).
    &kFzAtlanticThermostatExtras,
};
const TzConverter* const kTz_GW003_AS_IN_TE_FC[] = {
    &::zhc::generic::kTzThermostatSystemModeZ2m,
    &::zhc::generic::kTzThermostatOccupiedHeatingSetpoint,
    // kTzThermostat covers occupied_heating_setpoint +
    // current_heating_setpoint + system_mode (off/auto/cool/heat).
    // Cool setpoint, dry/fan_only modes and tz.fan_mode are not yet
    // covered by generic Tz — see PARITY doc for the gap list
    // (programming_operation_mode is written by the last entry below).
    &::zhc::generic::kTzThermostat,
    &kTzAtlanticQuietFan,
    &kTzAtlanticLouverPos,
    &kTzAtlanticSwingMode,
    &kTzAtlanticPresetBoost,
    &kTzAtlanticPresetActivity,
    &kTzAtlanticPresetEcoOper,
    &::zhc::generic::kTzThermostatProgrammingOperationMode,   // tz.thermostat_programming_operation_mode: 0x0025 bitmap8, z2m's words
};
constexpr const char* kModels_GW003_AS_IN_TE_FC[] = { "Adapter Zigbee FUJITSU" };

// ── exposes — hand-aligned to z2m ──────────────────────────────────

constexpr Expose kAutoExposes[] = {
    {"local_temperature",          ExposeType::Numeric, Access::State,    "°C",
        nullptr, nullptr, 0},
    {"occupied_heating_setpoint",   ExposeType::Numeric, Access::StateSet, "°C",
        nullptr, nullptr, 0},
    {"occupied_cooling_setpoint",  ExposeType::Numeric, Access::StateSet, "°C",
        "z2m: setpoint 18..30 step 0.5 — INBOUND read now decoded (attr 0x0011 via "
        "kFzAtlanticThermostatExtras); outbound write not yet wired (kTzThermostat is heat-only)",
        nullptr, 0},
    {"system_mode",                ExposeType::Enum,    Access::StateSet, nullptr,
        "off / heat / cool / auto / dry / fan_only — kTzThermostat covers off/heat/cool/auto only",
        kSystemModeValues, sizeof(kSystemModeValues)/sizeof(kSystemModeValues[0])},
    {"fan_mode",                   ExposeType::Enum,    Access::StateSet, nullptr,
        "low/medium/high/on/auto — outbound tz.fan_mode (hvacFanCtrl::fanMode write) not yet generic; only kFzFanMode reads",
        kFanModeValues, sizeof(kFanModeValues)/sizeof(kFanModeValues[0])},
    {"swing_mode",                 ExposeType::Enum,    Access::StateSet, nullptr,
        "Atlantic manuSpec attr 0x4274 (BOOL on/off)",
        kSwingModeValues, sizeof(kSwingModeValues)/sizeof(kSwingModeValues[0])},
    {"ac_louver_position",         ExposeType::Enum,    Access::StateSet, nullptr,
        "Atlantic manuSpec attr 0x4273 (ENUM8 1..4)",
        kLouverPosValues, sizeof(kLouverPosValues)/sizeof(kLouverPosValues[0])},
    {"quiet_fan",                  ExposeType::Binary,  Access::StateSet, nullptr,
        "Fan quiet mode — Atlantic manuSpec attr 0x1000 on hvacFanCtrl",
        nullptr, 0},
    {"preset_boost",               ExposeType::Binary,  Access::StateSet, nullptr,
        "Boost leg of TS preset (attr 0x4270). Activity (attr 0x4275) + eco (programingOperMode) legs not wired",
        nullptr, 0},
    {"programming_operation_mode", ExposeType::Enum,    Access::StateSet, nullptr,
        "Controls how programming affects the thermostat. Possible values: setpoint (only use specified setpoint), schedule (follow programmed setpoint schedule), "
        "schedule_with_preheat (follow programmed setpoint schedule with pre-heating). Changing this value does not clear programmed schedules.",
        kProgOperModeValues, sizeof(kProgOperModeValues)/sizeof(kProgOperModeValues[0])},
};

// ── bindings ────────────────────────────────────────────────────────
//
// ep1: hvacFanCtrl + genIdentify + hvacThermostat — the standard ZCL
// reporting set z2m configures with reporting.bind().
// ep232: haDiagnostic — Philips IRP companion endpoint that ships with
// firmwares that include manuSpecificPhilips2. The bind is preserved so
// downstream firmware mirrors z2m, even though no decoder uses the
// reports yet.
//
// `manuSpecificPhilips2` (extend-only) is intentionally NOT bound on
// ep1 — z2m's `philips.m.addManuSpecificPhilips2Cluster()` only adds
// the cluster definition for discovery; no exposes/converters depend
// on it in the GW003 path.
constexpr BindingSpec kAutoBindings[] = {
    {1,   0x0201},   // hvacThermostat
    {1,   0x0202},   // hvacFanCtrl
    {1,   0x0003},   // genIdentify (z2m bind list)
    {232, 0x0B05},   // haDiagnostic on companion ep
};

}  // namespace

extern const PreparedDefinition kDef_GW003_AS_IN_TE_FC{
    .zigbee_models=kModels_GW003_AS_IN_TE_FC, .zigbee_models_count=sizeof(kModels_GW003_AS_IN_TE_FC)/sizeof(kModels_GW003_AS_IN_TE_FC[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="GW003-AS-IN-TE-FC", .vendor="Atlantic",
    .meta=nullptr, .exposes=kAutoExposes, .exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_GW003_AS_IN_TE_FC, .from_zigbee_count=sizeof(kFz_GW003_AS_IN_TE_FC)/sizeof(kFz_GW003_AS_IN_TE_FC[0]),
    .to_zigbee=kTz_GW003_AS_IN_TE_FC, .to_zigbee_count=sizeof(kTz_GW003_AS_IN_TE_FC)/sizeof(kTz_GW003_AS_IN_TE_FC[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kAutoBindings, .bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};

}  // namespace zhc::devices::atlantic
