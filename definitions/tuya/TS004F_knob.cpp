// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS004F smart knob (z2m ERS-10TZBVK-AA) — manu-specific override.
//
// Covers the `_TZ3000_*` variants z2m groups under `ERS-10TZBVK-AA`.
// Wins over the generic model-only `kDefTS004F` via manu disambiguation
// (the registry's collision audit treats a model+manu match as the
// disambiguator for a bare-model fallback).
//
// Supersedes the former generated hand-port
// `generated/Gen__TZ3000_abrsvsou.cpp` (deleted). A manual override in the
// parent vendor dir is hand-editable; files under `generated/` are blocked
// by the tools hook and overwritten by the zhac-tools sweep. The 8 manu
// names remain in `zhac-tools ::HAND_PORTED_MANUS`, so the generator keeps
// skipping per-manu stubs for them.
//
// Full z2m expose parity — see extra/docs/TS004F_KNOB_PARITY_TICKET.md. W6-T7c2: z2m's 6 manufacturers (the three
// HOBEIAN ids → ZG-101ZD below, same surface), action_color_temperature_delta, configure = z2m (binds genPowerCfg /
// genOnOff, battery % report, operation_mode + battery read-backs), voltage expose dropped (z2m has none).
// Not ported: action_brightness_delta (z2m publishes it only with the simulated_brightness option), the 0xE001 0xD011 read.
// Task 19 (tuya parity): fzLocal.command_stop_move_raw (lightingColorCtrl 0x47 without parameters → hue_stop, tuya.ts:2460) is
// kFzCommandStopMoveRaw; the kFzCommand* converters here drop a re-sent frame (same transaction number, 10 s), as z2m's do. The same
// list serves the HOBEIAN ZG-101ZD below (hobeian.ts:1879 lists the same converters).
// z2m-source: tuya.ts #ERS-10TZBVK-AA; hobeian.ts #ZG-101ZD
//
// Actions:
//   - single / double / hold            (genOnOff cmd 0xFD tuyaAction)
//   - rotate_right / rotate_left        (genOnOff cmd 0xFC tuyaAction2)
//   - toggle                            (genOnOff cmd 0x02)
//   - brightness_step_up/_down          (genLevelCtrl cmd 0x02)
//   - color_temperature_step_up/_down   (lightingColorCtrl cmd 0x4C)
//   - hue_move / hue_stop + action_rate (lightingColorCtrl cmd 0x01)
//   - hue_stop                          (lightingColorCtrl cmd 0x47, no payload)
//
// operation_mode (command/event): read+write expose on genOnOff attr
//   0x8004 — kFzTuyaOperationMode (report) + kTzTuyaOperationMode (write).
//
// Declared-only (z2m superset, no emitting converter for this device — the
// same as z2m, which lists it in `e.action()` but wires no producer here):
//   - saturation_move
//
// operation_mode is force-written to "event" (1) at configure time via a
// `ConfigStepOp::Write` step — genOnOff attr 0x8004 (tuyaOperationMode),
// enum8 0x30, value 0x01. This mirrors z2m's ERS-10TZBVK-AA `configure`
// (`endpoint.write("genOnOff", {tuyaOperationMode: 1})` in tuya.ts), which
// puts the knob into per-click "event" reporting. The tz converter still
// lets the user switch to "command" (group control) from the UI afterward.
// (Previously deferred because `ConfigStepOp` lacked a Write op — now done.)

#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/command_actions.hpp"   // kFzCommandStopMoveRaw
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::tuya {
namespace {

constexpr const char* kModels_TS004F_knob[] = { "TS004F" };

constexpr const char* kManus_TS004F_knob[] = {
    "_TZ3000_4fjiwweb",
    "_TZ3000_uri7ongn",
    "_TZ3000_ixla93vd",
    "_TZ3000_qja6nq5z",
    "_TZ3000_ugi8ky6u",
    "_TZ3000_1fqpj6qz",   // z2m v26.139.0 (Moes SYT-ZB01)
};

constexpr const char* kActions_TS004F_knob[] = {
    "single",
    "double",
    "hold",
    "rotate_left",
    "rotate_right",
    "toggle",
    "brightness_step_up",
    "brightness_step_down",
    "color_temperature_step_up",
    "color_temperature_step_down",
    "hue_move",
    "hue_stop",
    "saturation_move",
};

constexpr const char* kOperationModes_TS004F_knob[] = {
    "command",
    "event",
};

constexpr Expose kExposes_TS004F_knob[] = {
    { "action",                 ExposeType::Enum,    Access::State,
      nullptr, nullptr,
      kActions_TS004F_knob,
      sizeof(kActions_TS004F_knob)/sizeof(kActions_TS004F_knob[0]) },
    { "action_step_size",       ExposeType::Numeric, Access::State,
      nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 255, 0 },
    { "action_color_temperature_delta", ExposeType::Numeric, Access::State,
      nullptr, nullptr, nullptr, 0, ExposeCategory::State, -65535, 65535, 0 },
    { "action_transition_time", ExposeType::Numeric, Access::State,
      "s",     nullptr, nullptr, 0 },
    { "action_rate",            ExposeType::Numeric, Access::State,
      nullptr, nullptr, nullptr, 0, ExposeCategory::State, 0, 255, 0 },
    { "battery", ExposeType::Numeric, Access::State,
      "%",  nullptr, nullptr, 0 },
    { "operation_mode", ExposeType::Enum, Access::StateSet,
      nullptr, "command = group control, event = clicks",
      kOperationModes_TS004F_knob,
      sizeof(kOperationModes_TS004F_knob)/sizeof(kOperationModes_TS004F_knob[0]),
      ExposeCategory::Config },
};

const FzConverter* const kFz_TS004F_knob[] = {
    &::zhc::tuya::kFzTuyaActionFlat,          // genOnOff 0xFD/0xFC (+0x00-02) → single/double/hold/rotate/toggle
    &::zhc::generic::kFzCommandToggle,        // genOnOff cmd 0x02 → toggle (explicit, z2m parity)
    &::zhc::generic::kFzCommandStep, &::zhc::generic::kFzCommandStepWithOnOff,         // genLevelCtrl cmd 0x02 → brightness_step_up/_down
    &::zhc::generic::kFzCommandStepColorTemp, // lightingColorCtrl cmd 0x4C → color_temperature_step_up/_down
    &::zhc::generic::kFzCommandMoveHue,        // lightingColorCtrl cmd 0x01 → hue_move / hue_stop + action_rate
    &::zhc::generic::kFzCommandStopMoveRaw,    // lightingColorCtrl cmd 0x47 (commandStopMove, no payload) → hue_stop
    &::zhc::tuya::kFzTuyaOperationMode,        // genOnOff attr 0x8004 → operation_mode {command,event}
    &::zhc::generic::kFzBattery,              // genPowerCfg 0x0020 + 0x0021
};

static constexpr const auto& kTz_TS004F_knob = ::zhc::shared_tables::kTbl_TzPtr_f4a64f1dcd88;

constexpr WhiteLabel kWhiteLabels_TS004F_knob[] = {
    { "Immax", "07768L"      },
    { "Moes",  "SYT-ZB01"    },
};

// z2m configure: bind genPowerCfg + genOnOff, reporting.batteryPercentageRemaining (1 h, MAX, 0).
static constexpr const auto& kBindings_TS004F_knob = ::zhc::shared_tables::kTbl_BindingSpec_9786c9267033;
static constexpr const auto& kReports_TS004F_knob = ::zhc::shared_tables::kTbl_ReportingSpec_e6bf04130131;

// Tuya magic-packet attrs (genBasic).
constexpr std::uint8_t kMagicAttrs_TS004F_knob[] = {
    0x04, 0x00,  0x00, 0x00,  0x01, 0x00,
    0x05, 0x00,  0x07, 0x00,  0xFE, 0xFF,
};

// operation_mode = "event" (1). genOnOff attr 0x8004 (tuyaOperationMode),
// enum8 0x30 — see kSpecOperationMode in tuya/_shared.cpp.
constexpr std::uint8_t kOpModeEvent_TS004F_knob[] = { 0x01 };
constexpr std::uint8_t kReadOpMode_TS004F_knob[] = { 0x04, 0x80 };
constexpr std::uint8_t kReadBattery_TS004F_knob[] = { 0x20, 0x00, 0x21, 0x00 };

// Configure pipeline — bind-settle, magic packet, then force operation_mode
// to "event" (z2m ERS-10TZBVK-AA: write tuyaOperationMode:1 then read back).
// Field order: op, endpoint, cluster_id, cmd_id, flags, payload, payload_len,
//              wait_ms, manu_code, attr_id, attr_type.
constexpr ConfigStep kConfigSteps_TS004F_knob[] = {
    { ConfigStepOp::Wait, 0, 0,      0,    0, nullptr, 0, 600 },
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0,
      kMagicAttrs_TS004F_knob, sizeof(kMagicAttrs_TS004F_knob), 2000 },
    { ConfigStepOp::Write, 1, 0x0006, 0, 0,
      kOpModeEvent_TS004F_knob, sizeof(kOpModeEvent_TS004F_knob),
      0, /*manu_code=*/0, /*attr_id=*/0x8004, /*attr_type=*/0x30 },
    // Read-backs (z2m: tuyaOperationMode, then genPowerCfg batteryVoltage + batteryPercentageRemaining).
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0, kReadOpMode_TS004F_knob, sizeof(kReadOpMode_TS004F_knob), 0 },
    { ConfigStepOp::Read, 1, 0x0001, 0x00, 0, kReadBattery_TS004F_knob, sizeof(kReadBattery_TS004F_knob), 0 },
};

// ZG-101ZD (hobeian.ts): the same knob surface under HOBEIAN's model; z2m puts _TZ3000_abrsvsou / _402vrq2i /
// _gwkzibhs here (they sat on ERS-10TZBVK-AA before W6-T7c2). An abrsvsou knob with applicationVersion 145 is
// z2m's ZG-101Z/D (priority 1, below) when the host passes the version (W6-H).
constexpr const char* kModels_ZG_101ZD[] = { "ZG-101ZD", "HS101ZD", "HS101Z_D_1" };
constexpr FingerprintPair kFp_ZG_101ZD[] = {
    {"TS004F", "_TZ3000_abrsvsou"}, {"TS004F", "_TZ3000_402vrq2i"}, {"TS004F", "_TZ3000_gwkzibhs"},
    {"HS101ZD", nullptr}, {"HS101ZD", "HYSYIOT"}, {"HS101Z_D_1", nullptr}, {"HS101Z_D_1", "HYSYIOT"},
};
constexpr WhiteLabel kWhiteLabels_ZG_101ZD[] = {
    { "HOBEIAN", "ZG-101Z_D_1" }, { "HYSYIOT", "HS101ZD" }, { "HYSYIOT", "HS101Z_D_1" },
};

}  // namespace

extern const PreparedDefinition kDefGen_ZG_101ZD{
    .zigbee_models            = kModels_ZG_101ZD,
    .zigbee_models_count      = sizeof(kModels_ZG_101ZD)/sizeof(kModels_ZG_101ZD[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = nullptr,
    .manufacturer_names_count = 0,
    .model                    = "ZG-101ZD",
    .vendor                   = "HOBEIAN",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS004F_knob,
    .exposes_count            = sizeof(kExposes_TS004F_knob)/sizeof(kExposes_TS004F_knob[0]),
    .white_labels             = kWhiteLabels_ZG_101ZD,
    .white_labels_count       = sizeof(kWhiteLabels_ZG_101ZD)/sizeof(kWhiteLabels_ZG_101ZD[0]),
    .from_zigbee              = kFz_TS004F_knob,
    .from_zigbee_count        = sizeof(kFz_TS004F_knob)/sizeof(kFz_TS004F_knob[0]),
    .to_zigbee                = kTz_TS004F_knob,
    .to_zigbee_count          = sizeof(kTz_TS004F_knob)/sizeof(kTz_TS004F_knob[0]),
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS004F_knob,
    .bindings_count           = sizeof(kBindings_TS004F_knob)/sizeof(kBindings_TS004F_knob[0]),
    .reports                  = kReports_TS004F_knob,
    .reports_count            = sizeof(kReports_TS004F_knob)/sizeof(kReports_TS004F_knob[0]),
    .config_steps             = kConfigSteps_TS004F_knob,
    .config_steps_count       = sizeof(kConfigSteps_TS004F_knob)/sizeof(kConfigSteps_TS004F_knob[0]),
    .fingerprints             = kFp_ZG_101ZD,
    .fingerprints_count       = sizeof(kFp_ZG_101ZD)/sizeof(kFp_ZG_101ZD[0]),
};

// ZG-101Z/D (hobeian.ts, W6-H): only `TS004F` / `_TZ3000_abrsvsou` with applicationVersion 145 (z2m issue 25053:
// version 66 is ERS-10TZBVK-AA's surface, here ZG-101ZD). tuya.fz.multi_action (genOnOff 0xFD single / double / hold,
// 0xFC rotate), fz.battery, tuya.fz.operation_mode; tuyaBase, m.battery (bind genPowerCfg, batteryPercentageRemaining
// {1 h, MAX, 10}), tuyaMagicPacket. ponytail: kFzTuyaActionFlat also names genOnOff on / off / toggle, which z2m's
// multi_action leaves to no converter here.
constexpr const char* kActions_ZG_101Z_D[] = { "rotate_left", "rotate_right" };
constexpr Expose kExposes_ZG_101Z_D[] = {
    { "action", ExposeType::Enum, Access::State, nullptr, nullptr, kActions_ZG_101Z_D,
      sizeof(kActions_ZG_101Z_D)/sizeof(kActions_ZG_101Z_D[0]) },
    { "operation_mode", ExposeType::Enum, Access::StateSet, nullptr,
      "Operation mode: \"command\" - for group control, \"event\" - for clicks", kOperationModes_TS004F_knob,
      sizeof(kOperationModes_TS004F_knob)/sizeof(kOperationModes_TS004F_knob[0]) },
    { "battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
      ExposeCategory::Diagnostic, 0, 100, 0 },
};
const FzConverter* const kFz_ZG_101Z_D[] = {
    &::zhc::tuya::kFzTuyaActionFlat, &::zhc::generic::kFzBattery, &::zhc::tuya::kFzTuyaOperationMode,
};
static constexpr const auto& kBindings_ZG_101Z_D = ::zhc::shared_tables::kTbl_BindingSpec_64b585109fe5;
static constexpr const auto& kReports_ZG_101Z_D = ::zhc::shared_tables::kTbl_ReportingSpec_36b2afb441a4;
constexpr ConfigStep kConfigSteps_ZG_101Z_D[] = {
    { ConfigStepOp::Read, 1, 0x0000, 0x00, 0, kMagicAttrs_TS004F_knob, sizeof(kMagicAttrs_TS004F_knob), 0 },
};
constexpr EndpointLayout kAppVersion145{ nullptr, 0, 145 };
constexpr FingerprintPair kFp_ZG_101Z_D[] = { {"TS004F", "_TZ3000_abrsvsou", &kAppVersion145} };

extern const PreparedDefinition kDefGen_ZG_101Z_D{
    .zigbee_models = nullptr, .zigbee_models_count = 0,
    .manufacturer_name_prefix = nullptr, .manufacturer_names = nullptr, .manufacturer_names_count = 0,
    .model = "ZG-101Z/D", .vendor = "HOBEIAN", .meta = nullptr,
    .exposes = kExposes_ZG_101Z_D, .exposes_count = sizeof(kExposes_ZG_101Z_D)/sizeof(kExposes_ZG_101Z_D[0]),
    .white_labels = nullptr, .white_labels_count = 0,
    .from_zigbee = kFz_ZG_101Z_D, .from_zigbee_count = sizeof(kFz_ZG_101Z_D)/sizeof(kFz_ZG_101Z_D[0]),
    .to_zigbee = kTz_TS004F_knob, .to_zigbee_count = sizeof(kTz_TS004F_knob)/sizeof(kTz_TS004F_knob[0]),
    .configure = nullptr, .on_event = nullptr,
    .bindings = kBindings_ZG_101Z_D, .bindings_count = sizeof(kBindings_ZG_101Z_D)/sizeof(kBindings_ZG_101Z_D[0]),
    .reports = kReports_ZG_101Z_D, .reports_count = sizeof(kReports_ZG_101Z_D)/sizeof(kReports_ZG_101Z_D[0]),
    .config_steps = kConfigSteps_ZG_101Z_D,
    .config_steps_count = sizeof(kConfigSteps_ZG_101Z_D)/sizeof(kConfigSteps_ZG_101Z_D[0]),
    .fingerprints = kFp_ZG_101Z_D, .fingerprints_count = sizeof(kFp_ZG_101Z_D)/sizeof(kFp_ZG_101Z_D[0]),
};

extern const PreparedDefinition kDef_TS004F_knob{
    .zigbee_models            = kModels_TS004F_knob,
    .zigbee_models_count      = sizeof(kModels_TS004F_knob)/sizeof(kModels_TS004F_knob[0]),
    .manufacturer_name_prefix = nullptr,
    .manufacturer_names       = kManus_TS004F_knob,
    .manufacturer_names_count = sizeof(kManus_TS004F_knob)/sizeof(kManus_TS004F_knob[0]),
    .model                    = "ERS-10TZBVK-AA",
    .vendor                   = "Tuya",
    .meta                     = nullptr,
    .exposes                  = kExposes_TS004F_knob,
    .exposes_count            = sizeof(kExposes_TS004F_knob)/sizeof(kExposes_TS004F_knob[0]),
    .white_labels             = kWhiteLabels_TS004F_knob,
    .white_labels_count       = sizeof(kWhiteLabels_TS004F_knob)/sizeof(kWhiteLabels_TS004F_knob[0]),
    .from_zigbee              = kFz_TS004F_knob,
    .from_zigbee_count        = sizeof(kFz_TS004F_knob)/sizeof(kFz_TS004F_knob[0]),
    .to_zigbee                = kTz_TS004F_knob,
    .to_zigbee_count          = sizeof(kTz_TS004F_knob)/sizeof(kTz_TS004F_knob[0]),
    .configure                = nullptr,
    .on_event                 = nullptr,
    .bindings                 = kBindings_TS004F_knob,
    .bindings_count           = sizeof(kBindings_TS004F_knob)/sizeof(kBindings_TS004F_knob[0]),
    .reports                  = kReports_TS004F_knob,
    .reports_count            = sizeof(kReports_TS004F_knob)/sizeof(kReports_TS004F_knob[0]),
    .config_steps             = kConfigSteps_TS004F_knob,
    .config_steps_count       = sizeof(kConfigSteps_TS004F_knob)/sizeof(kConfigSteps_TS004F_knob[0]),
};

}  // namespace zhc::devices::tuya
