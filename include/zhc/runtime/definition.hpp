// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstdint>
#include <string_view>

#include "zhc/config.hpp"
#include "zhc/platform.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/types.hpp"

namespace zhc {

struct RuntimeContext;
struct PreparedDefinition;
struct FzConverter;

// ── Event ids (v1 minimum) ───────────────────────────────────────────
// Typed to keep `OnEventFn` call-sites unambiguous.
enum class EventId : std::uint16_t {
    FirstSeen = 0,
    Checkin   = 1,
    // The device sent a Device Announce (z2m onEvent "deviceAnnounce"): fired by the host for a device whose
    // identity it already has, with the send hooks set (ctx.configure_cmd & co.), so on_event can send what z2m
    // sends then (a lost setting the device forgets on a power cycle, a time sync).
    Announce  = 2,
};

// ── Converter function-pointer signatures ────────────────────────────
//
// `FromZigbeeFn`   — called for ZCL-family frames.
// `FromTuyaDpFn`   — called for Tuya-family frames; receives the parsed
//                    DP record list so each Tuya converter avoids having
//                    to walk the byte stream itself.
// `ToZigbeeFn`     — outbound encoder; API landed in v1 even though most
//                    Task-5 work is decode-first.
// `ConfigureFn`    — per-device configure callback (bind + reporting).
// `OnEventFn`      — FirstSeen / Checkin hooks.

using FromZigbeeFn = bool (*)(const DecodedMessage& msg,
                               const FzConverter& self,
                               const PreparedDefinition& def,
                               RuntimeContext& ctx,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

using FromTuyaDpFn = bool (*)(std::span<const TuyaDpRecord> dps,
                               const DecodedMessage& msg,
                               const FzConverter& self,
                               const PreparedDefinition& def,
                               RuntimeContext& ctx,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out);

struct TzConverter;

using ToZigbeeFn = bool (*)(std::string_view key,
                             const Value& input,
                             const TzConverter& self,
                             const PreparedDefinition& def,
                             RuntimeContext& ctx,
                             std::span<std::uint8_t> out_frame,
                             std::size_t& out_size);

using ConfigureFn = void (*)(std::uint16_t device_index, RuntimeContext& ctx);

// One ZDO_BIND target that fires at device join. `endpoint` is the
// source endpoint on the device; coordinator is always the
// destination. `cluster_id` is the cluster to bind.
struct BindingSpec {
    std::uint8_t  endpoint;
    std::uint16_t cluster_id;
};

// `PreparedDefinition::endpoint_suffix_globals` bits.
inline constexpr std::uint8_t kEpSuffixVoltage    = 0x01;   // "voltage"
inline constexpr std::uint8_t kEpSuffixBatteryLow = 0x02;   // "battery_low"

// Multi-endpoint label → endpoint mapping. Used by `PreparedDefinition::
// endpoint_map` to drive Fz key suffixing and Tz outbound routing.
// `label` is the user-facing key suffix after `<base>_` (e.g. `"l2"`
// produces `state_l2`). A label may itself contain '_' (`"top_left"` →
// `state_top_left`): the hub's send path routes a key to the longest label
// it ends with as `_<label>` after a non-empty base, as z2m routes by the
// full endpoint name (zhac-components d9956bd). `endpoint` is the actual
// ZCL endpoint id the device exposes.
struct EndpointLabel {
    const char*   label;     // "l1" / "l2" / "left" / "ch1"
    std::uint8_t  endpoint;  // 1 / 2 / 3
};

// One configureReporting entry — per z2m's
// `endpoint.configureReporting(cluster, [{attribute, minReportInterval,
// maxReportInterval, reportableChange}])`. `manufacturer_code` is
// non-zero only for manu-specific reports (Philips, Lumi 0xFCC0).
// `flags` bits:
//   kReportFlagOptional — failure of this specific report does NOT
//     abort `run_configure`. Default 0 = mandatory (matches z2m).
//     Use for redundant / quirky-firmware reports where the device
//     may legitimately reject the spec (e.g. cheap Tuya clones
//     refusing Configure Reporting on certain manuf-spec attrs).
inline constexpr std::uint8_t kReportFlagOptional = 0x01;

struct ReportingSpec {
    std::uint8_t  endpoint;
    std::uint16_t cluster_id;
    std::uint16_t attr_id;
    std::uint8_t  attr_type;    // ZCL data-type byte (u8=0x20, u16=0x21, …)
    std::uint16_t min_interval;
    std::uint16_t max_interval;
    std::uint32_t reportable_change;   // encoded per data type
    std::uint16_t manufacturer_code;   // 0 = not manu-specific
    std::uint8_t  flags = 0;           // see kReportFlag* above
};
using OnEventFn   = void (*)(std::uint16_t device_index, EventId event_id,
                              RuntimeContext& ctx);

// ── Declarative configure-step pipeline ─────────────────────────────
//
// Shape intentionally minimal: each step produces one over-the-air
// ZCL transaction (or a C++ escape hatch / wait). The adapter walks
// `def.config_steps` in order after `bindings` and `reports`. First
// failing step aborts the configure cycle; the outer retry loop in
// `zigbee_configure_queue` handles re-attempts.
//
// z2m-source: each `configure:` step in z2m converter files maps to
// one of `Read` / `Cmd` / `Write` / `Callback`. `Wait` is a ZHC addition
// for Tuya firmwares that need settle time between probes.
enum class ConfigStepOp : std::uint8_t {
    Read     = 0,   // ZCL Read Attributes — payload = attr-id list (2 B each, LE)
    Cmd      = 1,   // Cluster-specific command — payload = body after CmdID
    Callback = 2,   // C++ hook in def.config_callbacks[cmd_id]
    Wait     = 3,   // Sleep `wait_ms` milliseconds (no radio traffic)
    Write    = 4,   // ZCL Write Attributes (single attr) — see Write field
                    //   mapping on `ConfigStep` below. Routes through
                    //   ctx.configure_write. z2m `endpoint.write(cluster,
                    //   {attr: value}, {manufacturerCode})`.
};

// Flag bits for `ConfigStep::flags`.
inline constexpr std::uint8_t kStepFlagDisableDefaultResponse = 0x01;
inline constexpr std::uint8_t kStepFlagManuSpecific           = 0x02;
// 0x04 is kStepFlagEveryEndpoint (attr_store.hpp, Read steps). The bits below shape a frame sent through
// ctx.configure_cmd (a Cmd step, or a converter's reply); the manufacturer code rides in its own argument.
// Server to client (ZCL frame control bit 3): herdsman's commandResponse / readResponse.
inline constexpr std::uint8_t kStepFlagServerToClient         = 0x08;
// Send with the hook's `tsn` argument (the TSN of the frame answered) instead of the host's next one.
inline constexpr std::uint8_t kStepFlagReplyTsn               = 0x10;
// A profile-wide (foundation) command, e.g. Read Attributes Response 0x01; without it the frame is
// cluster-specific (frame control bit 0).
inline constexpr std::uint8_t kStepFlagProfileWide            = 0x20;
// Send from the hub's endpoint 11 instead of its default one (z2m srcEndpoint: 11: the Schneider Wiser devices answer
// and are answered there; W6-H4 fix 1). Its own bit: 0x40 is kStepFlagPoll (poll.hpp; W6-H4 fix 2).
inline constexpr std::uint8_t kStepFlagSrcEndpoint11          = 0x80;

struct ZHC_PACKED_TABLE ConfigStep {
    ConfigStepOp   op;
    std::uint8_t   endpoint;       // 0 → coerced to 1 by the walker
    std::uint16_t  cluster_id;     // unused for Callback/Wait
    std::uint8_t   cmd_id;         // Cmd: ZCL command id; Callback: index
    std::uint8_t   flags;          // see kStepFlag* above
    const std::uint8_t* payload;   // Read: attr-id list; Cmd: command body
    std::uint8_t   payload_len;
    // Sleep duration in ms for Wait ops only. Not consumed by the
    // dispatcher for Read/Cmd/Callback — leave zero on those steps; the
    // walker force-zeros it before any platform hook fires.
    std::uint16_t  wait_ms;
    // ZCL manufacturer code for Read/Cmd/Write. 0 = profile-wide frame
    // (default). When non-zero the platform sets FC bit 2 (manu-specific)
    // and inserts the LE manu code between FC and TSN per ZCL spec. Lumi
    // 0xFCC0 "event-mode" writes and Tuya operation_mode force-writes are
    // the motivating manu-specific Write callers.
    std::uint16_t  manu_code;
    // ── Write-op fields (ConfigStepOp::Write only) ───────────────────
    // Additive with defaults so the ~hundreds of positional ConfigStep
    // initializers (Read/Cmd/Callback/Wait) stay valid — they simply omit
    // these and get the zero defaults. Ignored by every non-Write op.
    //
    // Write field mapping:
    //   endpoint    → target endpoint (0 coerced to 1 by the walker)
    //   cluster_id  → ZCL cluster holding the attribute
    //   attr_id     → 16-bit attribute id to write (this field)
    //   attr_type   → ZCL data-type byte of the value (u8=0x20, u16=0x21,
    //                 bool=0x10, enum8=0x30, …) — this field
    //   payload     → value bytes, encoded LE per `attr_type`
    //   payload_len → length of the value in bytes
    //   manu_code   → manufacturer code (0 = profile-wide)
    //   flags       → kStepFlag* bits (e.g. disable-default-response)
    std::uint16_t  attr_id   = 0;   // Write: attribute id
    std::uint8_t   attr_type = 0;   // Write: ZCL data-type byte of the value
};

// Per-device callback signature invoked for `ConfigStepOp::Callback`.
// Returning `false` aborts the configure cycle.
using ConfigCallbackFn =
    bool (*)(std::uint16_t device_nwk, std::uint8_t endpoint,
             RuntimeContext& ctx);

// ── Selector sentinels ───────────────────────────────────────────────
constexpr std::uint16_t WILDCARD_CMD_ID  = 0xFFFF;
constexpr std::uint16_t WILDCARD_ATTR_ID = 0xFFFF;
constexpr std::uint8_t  WILDCARD_ENDPOINT = 0xFF;

// Bit positions for `FzConverter::type_mask` (bit N = MessageType N).
constexpr std::uint32_t type_bit(MessageType t) {
    return 1u << static_cast<std::uint32_t>(t);
}

// ── FzConverter ──────────────────────────────────────────────────────
//
// `family` selects which member of the function-pointer union is active:
//   FrameFamily::Zcl     → fn.zcl_fn
//   FrameFamily::TuyaDp  → fn.tuya_fn
// Mismatching the two is a porter bug and caught by CI via the tier
// comment check (Task 6).
//
// Selector enforcement in v1 dispatch (Task 4):
//   - family, cluster (null = any, else strcmp; a frame with no cluster
//     label matches by id, cluster_name_denotes), type_mask, command_id
//     (0xFFFF = any), endpoint (0xFF = any), direction — all enforced.
//   - attr_id and frame_flags_{mask,value} are reserved fields; v1
//     dispatch does NOT enforce them. Per-converter logic may read
//     them via `user_config` and filter internally. v2 will promote
//     them to first-class selectors.
struct FzConverter {
    FrameFamily   family;
    // The z2m converter this one stands for never calls addActionGroup (Tuya on_off_action / multi_action /
    // switch_scene, ikeaArrow*, styrbarCommandOn, ewelink_action, vendor handlers): an action it publishes for a
    // frame sent to a group carries no `action_group`. Sits in the padding after `family` (W6-H2).
    bool          no_action_group = false;
    // A legacy Tuya converter in a definition that also reads tuya.fz.datapoints (Zemismart ZM25R1): z2m's
    // duplicate-TSN filter is inside fz.datapoints only, so this one still sees a repeated TSN (W6-H5). In padding.
    bool          no_duplicate_filter = false;
    // The `running` this converter publishes goes back to false this many seconds after its last `running` = true,
    // unless a newer `running` comes first (legacy.fz.tuya_cover's 3 s timer). The host's timer does it; 0 = none.
    // In padding (W6-H4).
    std::uint8_t  running_reset_s = 0;
    const char*   cluster;              // nullptr = any cluster
    std::uint32_t type_mask;            // type_bit(MessageType::…) | …
    std::uint16_t command_id;           // WILDCARD_CMD_ID for any
    std::uint16_t attr_id;              // WILDCARD_ATTR_ID — reserved in v1
    std::uint8_t  endpoint;             // WILDCARD_ENDPOINT for any
    std::uint8_t  frame_flags_mask;     // reserved in v1
    std::uint8_t  frame_flags_value;    // reserved in v1
    Direction     direction;
    union {
        FromZigbeeFn zcl_fn;
        FromTuyaDpFn tuya_fn;
    } fn;
    const void* user_config;            // per-converter opaque config
};

struct TzConverter {
    const char*   key;          // input key the converter claims (e.g. "state")
    const char*   cluster;      // ZCL cluster name — debug / parity with Fz
    std::uint16_t cluster_id;   // ZCL cluster id — used by the adapter to route
    std::uint16_t command_id;   // ZCL command id encoded into the frame
    ToZigbeeFn    fn;
    const void*   user_config;
    // The endpoint the frame must go to, for a write z2m makes on a fixed
    // endpoint (a button's own endpoint, genBasic on endpoint 1). 0 = the
    // endpoint the caller asked for. Non-zero wins over the endpoint the
    // adapter would take from an endpoint_map suffix or default_endpoint.
    std::uint8_t  endpoint = 0;
    // The hub's own endpoint the frame goes out from, for a write z2m sends with `srcEndpoint` (Schneider EER53000:
    // 11). 0 = the host's default (1). Sits in padding: no size change (W6-H4).
    std::uint8_t  src_endpoint = 0;
    // The APS profile the frame goes out with, for a write z2m sends with `profileId` (Shelly RPC: 0xC001 on
    // endpoint 239). 0 = the host's default (Home Automation 0x0104). Sits in padding: no size change.
    std::uint16_t profile_id = 0;
};

// Bits for `PreparedDefinition::meter_poll` (z2m
// `tuya.modernExtend.electricityMeasurementPoll`).
//   Electrical: read haElectricalMeasurement 0x0B04
//               [rmsVoltage 0x0505, rmsCurrent 0x0508, activePower 0x050B]
//   Metering:   read seMetering 0x0702 [currentSummDelivered 0x0000]
inline constexpr std::uint8_t kMeterPollElectrical = 0x01;
inline constexpr std::uint8_t kMeterPollMetering   = 0x02;

// One endpoint of a z2m fingerprint's `endpoints: [{ID, profileID, deviceID,
// inputClusters, outputClusters}]`. A null cluster list = not checked (z2m:
// field absent); an empty list that must be empty = a non-null pointer with
// count 0 (kNoClusters). Lists compare as sets of the same size.
struct EndpointFingerprint {
    std::uint8_t         id;
    std::uint16_t        profile_id;
    std::uint16_t        device_id;
    const std::uint16_t* in_clusters  = nullptr;
    std::uint8_t         in_count     = 0;
    const std::uint16_t* out_clusters = nullptr;
    std::uint8_t         out_count    = 0;
};
inline constexpr std::uint16_t kNoClusters[1] = {0};

// The whole endpoint list a fingerprint requires: the device has exactly these
// endpoint ids, each as described (z2m isFingerprintMatch).
// `app_version` >= 0: z2m's fingerprint `applicationVersion` too (Basic 0x0001): matches only when the host passes
// the device's application version and it is this one (HOBEIAN ZG-101Z/D: 145). A layout with `endpoints` null
// checks the version alone. Sits in padding: no size change.
struct EndpointLayout {
    const EndpointFingerprint* endpoints;
    std::uint8_t               count;
    std::int16_t               app_version = -1;
};

// One z2m `fingerprint: [{modelID, manufacturerName}]` entry. Matched
// exactly (strcmp on both strings, case-sensitive) by find_definition Pass 0.
// Strings are stored the way the hub keeps Basic text (control bytes as '?',
// at most 33 bytes).
//   manufacturer == nullptr: the model id with ANY manufacturer — z2m's plain
//     `zigbeeModel` on a definition that is otherwise gated by manufacturer
//     names (matched in the plain-model passes, after the gated ones, as an
//     ungated sibling right after this definition would be).
//   layout != nullptr: z2m's `endpoints` and / or `applicationVersion` too (see EndpointLayout; a layout
//     with endpoints null checks the version alone, and vetoes nothing). Endpoints: matches only when the host
//     passes the device's endpoints (find_definition's endpoint overload) and
//     they fit; with endpoints known and no layout fitting, this definition
//     cannot take the model id in any later pass either.
// The third member sits in a third pointer slot: +4 B per row on the 32-bit
// targets, flash only.
struct FingerprintPair {
    const char* model;
    const char* manufacturer;
    const EndpointLayout* layout = nullptr;
};

struct ZHC_PACKED_TABLE PreparedDefinition {
    // zigbeeModels as they appear in z2m (a device can carry multiple —
    // e.g. a model and its `.aq2` revision — and each must match). Use
    // the ZHC_ZIGBEE_MODELS(...) helper in the device cpp to avoid
    // boilerplate for the common single-model case.
    const char* const* zigbee_models;
    std::uint8_t       zigbee_models_count;
    // Tuya-style discriminator: ~300 Tuya devices share `modelId =
    // "TS0601"` and the only differentiator is `manufacturerName`
    // (e.g. `_TZE200_abcd1234`). When non-null, a candidate frame's
    // manufacturer name must either start with `manufacturer_name_prefix`
    // OR appear in the `manufacturer_names` set. Both null → match on
    // zigbee_models alone (lumi-style).
    const char*        manufacturer_name_prefix;
    const char* const* manufacturer_names;
    std::uint8_t       manufacturer_names_count;
    const char*  model;
    const char*  vendor;
    const void*  meta;                   // typed per-device, left opaque here
    const Expose* exposes;
    // 16-bit: Danfoss Icon2 exposes 276. Loop over it with a std::size_t / uint16_t index (an 8-bit one never
    // ends). Same struct size as the old 8-bit field (it takes the padding after it).
    std::uint16_t exposes_count;
    const WhiteLabel* white_labels;
    std::uint8_t      white_labels_count;
    const FzConverter* const* from_zigbee;
    std::uint8_t              from_zigbee_count;
    const TzConverter* const* to_zigbee;
    std::uint8_t              to_zigbee_count;
    ConfigureFn configure;
    OnEventFn   on_event;
    // Declarative bind + report setup fired at join. Platforms call
    // `ctx.configure_bind_fn` / `ctx.configure_report_fn` per entry.
    // Kept first-class (not in `meta`) so the adapter can walk them
    // without knowing the device's meta type. Defaults make this
    // field optional for every existing device cpp.
    const BindingSpec*   bindings       = nullptr;
    std::uint8_t         bindings_count = 0;
    // The last `bindings_optional_count` rows of `bindings` are optional: a
    // failed one does not abort `run_configure` (z2m binds endpoints it finds
    // at run time; a row for one the device may lack is optional, as
    // kReportFlagOptional on a report). A count, not a per-row flag, so it
    // sits in padding and no BindingSpec grows. Default 0 = all mandatory.
    std::uint8_t         bindings_optional_count = 0;
    const ReportingSpec* reports        = nullptr;
    std::uint8_t         reports_count  = 0;
    // Declarative configure pipeline (v2). Fires after bindings +
    // reports. Cmd/Read ops route through ctx.configure_cmd_fn /
    // configure_read_fn; Callback dispatches to
    // config_callbacks[step.cmd_id]. All default to null so device
    // cpps without steps keep compiling.
    const ConfigStep*       config_steps            = nullptr;
    std::uint8_t            config_steps_count      = 0;
    const ConfigCallbackFn* config_callbacks        = nullptr;
    std::uint8_t            config_callbacks_count  = 0;
    // Multi-endpoint demux. When non-null, the dispatcher suffixes
    // every emitted Fz key with `_<label>` (e.g. `state` → `state_l2`)
    // for the source endpoint, and the adapter strips matching
    // suffixes from outbound Tz keys to route the frame to the right
    // endpoint. Keys in `_generic/_shared.cpp::kAlwaysGlobalKeys[]`
    // (battery / linkquality / etc.) are never suffixed. Default null
    // = single-EP behaviour preserved (the vast majority of ports).
    const EndpointLabel* endpoint_map         = nullptr;
    std::uint8_t         endpoint_map_count   = 0;

    // When set, `action` is suffixed per-endpoint just like `state`.
    // Default (false) keeps `action` in the always-global blocklist
    // because most devices report a single composite action regardless
    // of which endpoint it originated from. Multi-EP key fobs / scene
    // remotes (e.g. iris 3450-L, rgb_genie ZB-3008/3009/5004) opt in
    // here so each button surfaces as `action_<label>`.
    bool                 endpoint_action_suffix = false;

    // Keys an `endpoint_map` def publishes bare from every endpoint, like
    // kAlwaysGlobalKeys: z2m `meta.multiEndpointSkip`, and modern-extend
    // keys declared without `endpointNames` next to per-endpoint ones
    // (EFEKTA iAQ `co2` beside `temperature_1`). Default empty: every
    // non-global key is suffixed, as before.
    const char* const*   endpoint_skip_keys       = nullptr;
    std::uint8_t         endpoint_skip_keys_count = 0;

    // The opposite: kEpSuffix* bits naming keys of kAlwaysGlobalKeys this def
    // suffixes per endpoint like any other, because z2m does (a two-channel
    // meter's `voltage_1`, a `battery_low_1` read on endpoint 1). Bits, not a
    // key list, so the field fits in padding. Default 0 = none.
    std::uint8_t         endpoint_suffix_globals = 0;

    // z2m postfixWithEndpointName on the action VALUE (fz.command_on & co.,
    // m.commandsOnOff({endpointNames})): `action` stays the key and its value
    // gets `_<label>` (`on_l1`, `release_left`). Unlike endpoint_action_suffix,
    // which suffixes the key.
    bool                 endpoint_action_value_suffix = false;

    // Outbound Tz default endpoint. When non-zero AND the outbound key
    // doesn't match any `endpoint_map` suffix, the adapter routes the
    // frame to this endpoint instead of the caller-supplied `dst_ep`.
    // Mirrors z2m's `endpoint: () => ({default: 2})` for devices whose
    // root cluster (genOnOff / genLevelCtrl / lightingColorCtrl) lives
    // on a non-1 endpoint. Default 0 = no override (caller's dst_ep
    // wins, preserving single-EP behaviour for most ports).
    std::uint8_t         default_endpoint = 0;

    // ZCL Basic 0x0007 powerSource override (z2m `m.forcePowerSource`).
    // Some `_TZ3000_*` and similar devices misreport their power source
    // on Basic. When non-zero, the interview path skips the cluster
    // read and uses this value directly. Spec values:
    //   0x01 Mains (single phase), 0x02 Mains (3 phase), 0x03 Battery,
    //   0x04 DC, 0x05 Emergency mains constantly powered,
    //   0x06 Emergency mains and transfer switch.
    // Default 0 = no override → trust the cluster read.
    std::uint8_t         power_source_override = 0;

    // z2m `tuyaBase({timeStart})`. The Tuya MCU asks the coordinator for
    // the time (0xEF00 cmd 0x24, "mcuSyncTime") and expects UTC + local
    // seconds back in one of two epochs; a def that never passes timeStart
    // in z2m gets no answer there either. 0 = do not answer, 1 = seconds
    // since 1970, 2 = seconds since 2000. Hand-set on ported defs; the
    // generator does not emit it yet.
    std::uint8_t         tuya_time_start = 0;

    // z2m `tuyaBase({queryOnConfigure: true})`: the configure ends with a Tuya
    // dataQuery (0xEF00 cmd 0x03) so the MCU reports every DP at once. Set
    // from z2m per def, never inferred from `bindings` (z2m binds no 0xEF00).
    // Sits in the padding byte before `occupancy_timeout` (host and 32-bit).
    // A one-bit field, like `tuya_accepts_data_request` after it: the two share
    // that byte, so the 5,500 tables do not grow (on the packed 32-bit layout
    // there is no tail padding left: one more byte costs 4 per definition).
    bool                 tuya_query_on_configure : 1 = false;

    // z2m fromZigbee converters on manuSpecificTuya `commandDataRequest`
    // (0xEF00 cmd 0x00 sent BY the device, direction client to server as
    // herdsman parses it: fzLocal.TS0601_smart_thermostat_command, the smart
    // scene knob's curtain command). decode_frame() classifies such a frame as a
    // Tuya DP frame only when its caller passes this flag (the hub: the
    // matched definition's); without it cmd 0x00 stays a plain ZCL command and
    // nothing of the definition reads it. Default false: every other definition
    // ignores cmd 0x00. Shares the byte of `tuya_query_on_configure`.
    bool                 tuya_accepts_data_request : 1 = false;

    // z2m `configureSetPowerSourceWhenUnknown(powerSource)` (lib/utils.ts:761), reached through m.battery() with
    // reporting, m.onOff() with configureReporting, m.light(), tuya.modernExtend.tuyaLight / tuyaOnOff: the configure
    // gives the device this power source only when it has none. The hub applies it after a successful configure and only
    // while the device reported none (Basic 0x0007 unread or 0); a reported value, and a def's always-wins
    // `power_source_override`, are never touched. ZCL powerSource code: 0 = none, 0x01 mains (single phase), 0x03
    // battery. Two bits, in the byte of the two flags above: sizeof(PreparedDefinition) is unchanged (108 on the
    // 32-bit layout, 184 on a 64-bit host), where a plain byte would cost 4 per definition. Not 0x02 / 0x04..: tuya.ts
    // never sets those, and the field cannot hold them.
    std::uint8_t         power_source_when_unknown : 2 = 0;

    // Hub-side meter polling for devices that never report their meter
    // (z2m `electricityMeasurementPoll`). OR of kMeterPoll* bits; 0 = no
    // polling. The hub owns the interval (z2m default 60 s), polls devices
    // that stay awake only, and reads each polled cluster on the first
    // endpoint the device's descriptors list it on (Ubisys S2: endpoint 5).
    // Other periodic reads are definition polls (config steps, poll.hpp).
    // Replies arrive as ReadResponse, so the def's Fz converters must accept
    // that message type.
    std::uint8_t         meter_poll = 0;

    // Hub-side "no motion" interval in seconds: z2m's per-device option
    // `occupancy_timeout`, offered by the host-timer occupancy converters
    // (fz.occupancy_with_timeout, fz.ias_occupancy_alarm_1_with_timeout,
    // fz.ias_ace_occupancy_with_timeout, lumi.fz.lumi_occupancy[_illuminance])
    // for sensors that report motion but never "no motion". The value is z2m's
    // default for the def (90 s; Lumi: detection_interval + 2); the hub clears
    // `occupancy` that long after the last `occupancy = true` unless the user
    // chose another interval (0 = never). 0 here = no such option: the device
    // reports "no motion" itself, or keeps a device-side delay.
    std::uint16_t        occupancy_timeout = 0;

    // Hub-side vibration reset in seconds: z2m's option `vibration_timeout`
    // (lumi.fz.lumi_vibration_analog, fz.ias_vibration_alarm_1_with_timeout) for
    // sensors that report vibration but never its end. The hub publishes
    // `vibration` = false that long after the last `vibration` = true. 0 = none.
    std::uint16_t        vibration_timeout = 0;

    // Exact (modelID, manufacturerName) pairs from z2m `fingerprint:`
    // entries that carry both. Matched by find_definition Pass 0, before any
    // `zigbee_models` pass, in registry order. A def may list only pairs:
    // `zigbee_models` is then nullptr with count 0 (every reader copes).
    const FingerprintPair* fingerprints = nullptr;
    std::uint8_t           fingerprints_count = 0;

    // z2m `meta.disableActionGroup`: no `action_group` on a command action sent to a group (dispatch adds it for
    // every other definition, as z2m's addActionGroup). Sits in the tail padding.
    bool                   disable_action_group = false;
    // z2m `meta.publishDuplicateTransaction`: the retransmit filter (5 TSNs / 10 s, already_processed) lets every
    // frame through (Tuya BAC-002-ALZB, TYBAC-006, TS0601_thermostat_thermosphere). Tail padding too.
    bool                   publish_duplicate_transaction = false;
    // The z2m definition reads its datapoints with legacy fz converters, not tuya.fz.datapoints, so z2m never
    // drops a repeated TSN on them: dispatch skips its datapoint retransmit filter (W6-H2 fix 1; list derived from
    // z2m v26.139.0 in zhac-tools/parity/sls_2026_12_07/w6_h2_oracle/tuya_legacy_fz.tsv). Tail padding.
    bool                   tuya_legacy_datapoints = false;
    // The hub endpoint every `bindings` row binds the device to (z2m reporting.bind(endpoint, coordinator endpoint
    // 11, ...): Schneider EER53000); 0 = the hub's default endpoint. Through RuntimeContext::configure_bind_to; a host
    // without that hook binds to its default endpoint. Sits in the tail padding (W6-H4 fix 1).
    std::uint8_t           bind_dst_endpoint = 0;
    // `configure` runs first, before any bind or frame, and whatever the rest of the configure does: z2m keeps
    // values at the top of its configure, before the first await (EER53000's defaults). Default false: `configure`
    // runs last and only when the declarative phases succeeded. Tail padding (W6-H4 fix 3).
    bool                   configure_first = false;
};

// The 32-bit layout (every firmware target) is packed with no tail padding: one more plain byte makes the struct 112 bytes,
// 4 more per definition (~22 KB over ~5,500). A new field goes into a bit of the flags byte or a padding hole, or this stops the
// build (Task 34: power_source_when_unknown shares the byte of the two Tuya flags). 184 is the same struct on a 64-bit host.
static_assert(sizeof(void*) != 4 || sizeof(PreparedDefinition) == 108, "PreparedDefinition grew on a 32-bit target: the 32-bit layout has no tail padding left");

}  // namespace zhc
