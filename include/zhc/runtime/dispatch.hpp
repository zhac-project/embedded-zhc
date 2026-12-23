// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "zhc/platform.hpp"
#include "zhc/runtime/definition.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/runtime/timer.hpp"
#include "zhc/types.hpp"

namespace zhc {

// Type-erased runtime context passed to every converter and hook.
// Wall-clock comes from `now_ms` — null-safe: converters fall back to 0
// if the platform didn't supply one, making pure-functional tests easy.
//
// Tuya-specific: `tuya_sync_time` is called when the decoder sees a
// `manuSpecificTuya` (0xEF00) cmd 0x24 (`mcuSyncTime`) request. Some
// Tuya devices hang on join until they receive a reply carrying Unix
// epoch seconds. The adapter populates the hook; the core fires it
// via the generic `fz_tuya_mcu_sync_time` converter. Leave null on
// platforms that don't care.
using TuyaSyncTimeReplyFn = void (*)(std::uint16_t device_index,
                                      std::uint8_t trans_seq);

// Platform hook for ZDO_BIND_REQ. `coord_ieee` / `device_ieee` /
// `device_nwk` live platform-side; the zhc core only passes back the
// endpoint + cluster it wants bound. Returns false on transport
// failure — callers treat that as "retry at next join".
using ConfigureBindFn = bool (*)(std::uint16_t device_index,
                                  std::uint8_t  endpoint,
                                  std::uint16_t cluster_id);
// The same to the hub's endpoint `dst_endpoint` (PreparedDefinition::bind_dst_endpoint; W6-H4 fix 1).
using ConfigureBindToFn = bool (*)(std::uint16_t device_index,
                                    std::uint8_t  endpoint,
                                    std::uint16_t cluster_id,
                                    std::uint8_t  dst_endpoint);

// Platform hook for configureReporting. One attribute per call — the
// radio layer coalesces if needed.
using ConfigureReportFn = bool (*)(std::uint16_t device_index,
                                    std::uint8_t  endpoint,
                                    std::uint16_t cluster_id,
                                    std::uint16_t attr_id,
                                    std::uint8_t  attr_type,
                                    std::uint16_t min_interval,
                                    std::uint16_t max_interval,
                                    std::uint32_t reportable_change,
                                    std::uint16_t manufacturer_code);

// Platform hook that sends one ZCL frame to the device: a Cmd configure step, and the reply path — a converter
// (decoder, on_event, config callback) sending what z2m sends from its converters (a commandResponse, a
// readResponse to the device's own read, an ACK). `flags` carries kStepFlag* bits for the frame control:
// disable default response, server to client, profile-wide; kStepFlagReplyTsn sends with `tsn` (the answered
// frame's) instead of the host's next sequence number. `manu_code` 0 = profile-wide frame; non-zero = the
// manufacturer-specific bit plus the code between frame control and TSN. `payload` is the body after the
// command id, written verbatim. Converters call it on the task that runs them: the host must make the send
// safe there (on the radio task it must not block).
using ConfigureCmdFn = bool (*)(std::uint16_t device_index,
                                 std::uint8_t  endpoint,
                                 std::uint16_t cluster_id,
                                 std::uint8_t  cmd_id,
                                 const std::uint8_t* payload,
                                 std::uint8_t  payload_len,
                                 std::uint8_t  flags,
                                 std::uint16_t manu_code,
                                 std::uint8_t  tsn);

// The genTime attributes as herdsman's timeService.getTimeClusterAttributes computes them from the host's clock
// and time zone: Zigbee UTCTime seconds since 2000-01-01 UTC; dst_start / dst_end 0xFFFFFFFF when the zone keeps
// no regular daylight saving time this year; local_time = standard time + dst_shift inside [dst_start, dst_end].
struct TimeAttrs {
    std::uint32_t time{0};
    std::int32_t  time_zone{0};
    std::uint32_t dst_start{0xFFFFFFFF};
    std::uint32_t dst_end{0xFFFFFFFF};
    std::int32_t  dst_shift{0};
    std::uint32_t local_time{0};
};
// Platform hook: the time attributes now; false when the host's clock is not set.
using WallClockFn = bool (*)(TimeAttrs& out);

// Platform hook for ZCL Read Attributes issued during configure.
// `attr_ids` is packed LE (two bytes per id). `manu_code` 0 = profile-
// wide; non-zero = manufacturer-specific frame.
using ConfigureReadFn = bool (*)(std::uint16_t device_index,
                                  std::uint8_t  endpoint,
                                  std::uint16_t cluster_id,
                                  const std::uint8_t* attr_ids_le,
                                  std::uint8_t  attr_id_count,
                                  std::uint16_t manu_code);

// Platform hook for ZCL Write Attributes issued during configure
// (`ConfigStepOp::Write`). Single attribute per call. `value` points at
// the attribute payload encoded LE per `attr_type` (the ZCL data-type
// byte). `manu_code` 0 = profile-wide; non-zero = manufacturer-specific
// frame (lumi 0xFCC0 event-mode, Tuya operation_mode force-write).
// Returns false on transport failure. Null → Write steps are silently
// skipped (the walker treats a missing hook as a no-op, NOT an abort, so
// hosts that never transmit writes still complete configure).
using ConfigureWriteFn = bool (*)(std::uint16_t device_index,
                                   std::uint8_t  endpoint,
                                   std::uint16_t cluster_id,
                                   std::uint16_t attr_id,
                                   std::uint8_t  attr_type,
                                   const std::uint8_t* value,
                                   std::size_t   len,
                                   std::uint16_t manufacturer_code);

// Platform sleep hook used by `ConfigStepOp::Wait`. Null → steps of
// that op type are silently skipped (no-op on tiny hosts without a
// scheduler).
using ConfigureSleepFn = void (*)(std::uint16_t wait_ms);

// Platform hook: the text the host last kept for `key` on this device (its
// persisted state, restored at boot; z2m's meta.state), copied NUL-terminated
// into out[0..cap). False when it keeps none or it does not fit. Converters
// read a device setting through it while the setting has not been reported
// since boot (DeviceRuntimeState starts zeroed). Null → unknown.
using StateTextFn = bool (*)(std::uint16_t device_index, const char* key,
                             char* out, std::size_t cap);

// Sentinel for `RuntimeContext::transition_ds`: no per-command transition was
// given. The unit is tenths of a second otherwise.
inline constexpr std::uint16_t kTransitionUnset = 0xFFFF;

// Attribute reads a Tz converter asks the adapter to issue after its command
// (z2m's `readAfterWriteTime` / state read-backs): read i is attribute
// `attr[i]` of `cluster[i]`; the adapter batches same-cluster reads into one
// frame and sends them `delay_ms` after the command. `count` 0 = none.
// `manu_code` != 0: the reads are manufacturer-specific frames with that code
// (z2m reads a custom cluster defined with a manufacturerCode, e.g. Hue
// manuSpecificPhilips2 0xFC03 with 0x100B). One code for both reads.
struct TzReadBack {
    std::uint16_t cluster[2]{};
    std::uint16_t attr[2]{};
    std::uint8_t  count{0};
    std::uint16_t delay_ms{0};
    std::uint16_t manu_code{0};
};

// Most frames one write may send (the main frame and the extra ones before and
// after it, see RuntimeContext::tz_frame).
inline constexpr std::uint8_t kTzMaxFrames = 4;

struct RuntimeContext {
    NowMsFn              now_ms;
    LogFn                log;
    UnhandledFrameFn     unhandled;
    void*                store;
    StoreGetFn           store_get;
    TimerScheduler*      timers;          // optional — nullable on platforms without timers
    TuyaSyncTimeReplyFn  tuya_sync_time;    // optional — Tuya-only
    ConfigureBindFn      configure_bind;    // optional — join-time bind
    ConfigureReportFn    configure_report;  // optional — join-time report setup
    ConfigureCmdFn       configure_cmd;     // optional — join-time ZCL command
    ConfigureReadFn      configure_read;    // optional — join-time ZCL read
    ConfigureWriteFn     configure_write;   // optional — join-time ZCL write
    ConfigureSleepFn     configure_sleep;   // optional — Wait-op hook
    StateTextFn          state_text;        // optional — persisted settings (see state_index)
    WallClockFn          wall_clock;        // optional — genTime attributes (time sync replies)
    std::uint16_t        device_nwk;        // populated at run_configure time for Callback op
    std::uint16_t        device_index;

    // Multi-endpoint suffix arena. Used by `dispatch_from_zigbee` to
    // build per-EP-suffixed keys (e.g. `state_l2`) for devices whose
    // PreparedDefinition opts in via `endpoint_map`. Also reused by
    // converters that need to back a `Value::StringRef` with storage
    // that outlives the converter call but doesn't survive past the
    // dispatch — via `alloc_str()` below. The arena keeps emitted-key
    // strings alive for the lifetime of the returned `DispatchResult`.
    // `ep_scratch_used` is reset implicitly because RuntimeContext is
    // constructed fresh per inbound dispatch.
    // Size: ZHC_EP_SCRATCH_CAP (config.hpp, 512). z2m's largest per-endpoint
    // key set is 373 B (Danfoss Icon); the registry's is checked against the
    // arena by tests/test_parity_sls_w6.cpp. A key that does not fit stays
    // unsuffixed and is counted (DispatchResult::unsuffixed_keys). The arena
    // is on the caller's stack (RuntimeContext is), so a bump is stack.
    char                  ep_scratch[ZHC_EP_SCRATCH_CAP]{};
    std::uint16_t         ep_scratch_used = 0;

    // Tz path inputs/outputs (see dispatch_to_zigbee).
    // `transition_ds`: the command's `transition` in tenths of a second, set
    // by the sender; kTransitionUnset = none.
    std::uint16_t         transition_ds = kTransitionUnset;
    // A converter sets this to send its frame on another cluster than its
    // TzConverter::cluster_id (an on/off fade goes through genLevelCtrl).
    // 0xFFFF = keep the converter's. Reset before every converter call.
    std::uint16_t         tz_cluster_override = 0xFFFF;
    // The endpoint the sender sends the write to (an endpoint_map label's, the
    // default_endpoint or its own pick), set by the sender; 0 = not known. For
    // a key z2m routes by endpoint (Bosch BMCT-SLZ `state`: the shutter on 1,
    // the relays on 2 / 3).
    std::uint8_t          tz_endpoint = 0;
    // A converter fills this to request a read-back after the command. Reset
    // before every converter call; copied into TzDispatchResult on success.
    TzReadBack            read_back{};

    // ── One message, several keys (z2m meta.message) ──
    // The sender sets `tz_message` to every key/value of the message that goes
    // to the same endpoint (endpoint suffix removed, as the converter sees its
    // own key), in message order; null / 0 = only the key at hand (a host
    // that sends one key per call). A converter reads a sibling key with
    // tz_take(), which also marks it consumed: bit i of `tz_consumed` = entry
    // i. The sender then sends no frame of its own for a consumed key (z2m
    // runs a converter once per message: gradient + gradient_style is one
    // frame). Reset before every converter call; copied into
    // TzDispatchResult::consumed on success.
    const KeyValue*       tz_message       = nullptr;
    std::uint8_t          tz_message_count = 0;    // at most 32 (bits of tz_consumed)
    std::uint32_t         tz_consumed      = 0;

    // ── One write, several frames (z2m convertSet awaiting several commands) ──
    // `tz_frame` (set by the sender) = which frame to encode: 0 the main one —
    // the frame a host that sends one frame per write sends, so a write still
    // works there —, 1..before the extra frames sent BEFORE it in that order,
    // before+1..before+after those sent AFTER it. On the tz_frame 0 call the
    // converter sets `tz_frames_before` / `tz_frames_after` (sum < kTzMaxFrames)
    // and the sender calls again with the same ctx, key, value and message for
    // each extra index; dispatch_to_zigbee then asks the converter that made
    // the main frame (`tz_converter`, which it keeps) and no other. A converter
    // changes kept state on frame 0 only. The counts are reset before every
    // converter call and count on frame 0 only.
    std::uint8_t          tz_frame         = 0;
    std::uint8_t          tz_frames_before = 0;
    std::uint8_t          tz_frames_after  = 0;
    const TzConverter*    tz_converter     = nullptr;   // dispatch_to_zigbee's own: the main frame's converter
    // The pause z2m makes before this frame (utils.sleep between two commands of one convertSet: Immax 07703L's
    // 500 ms between its datapoints), in ms; set by the converter for the frame it encodes, reset before every
    // converter call, copied into TzDispatchResult::gap_ms (W6-H4).
    std::uint16_t         tz_gap_ms        = 0;

    // ── Writes z2m queues until the device next reports (Schneider EER53000, wiserVactQueue; W6-H4) ──
    // A converter that sends nothing now sets `tz_queue_key` (a static text: z2m's queue key) on its set and makes
    // no frame: the host keeps (key, value) under that key for the device, a newer entry with the same queue key
    // replacing the older one in its place, and sends them in order when a from-zigbee dispatch of the device says
    // `flush_queue`. For that send the host calls dispatch_to_zigbee again with the same key and value and
    // `tz_flush` set: the converter then builds the frame from what it kept, as z2m builds it when it sends.
    // tz_queue_key is reset before every converter call and copied into TzDispatchResult::queue_key.
    const char*           tz_queue_key     = nullptr;
    bool                  tz_flush         = false;   // set by the sender
    // Set by a from-zigbee converter: the device just reported and listens now, send its queued writes. Copied into
    // DispatchResult::flush_queue.
    bool                  flush_queue      = false;

    // Copy `len` bytes from `src` into the per-dispatch arena and NUL-
    // terminate. Returns a stable C-string pointer valid until the
    // RuntimeContext goes out of scope (end of dispatch). Returns null
    // when the arena would overflow — callers must check before stashing
    // the result into a `Value::StringRef`. Per-dispatch lifetime means
    // bursts within one frame are safe (unlike the previous static ring
    // buffer which a 4th frame would overwrite); cross-dispatch refs
    // would dangle, but converters never retain pointers past return.
    const char* alloc_str(const char* src, std::size_t len) {
        if (!src) return nullptr;
        const std::size_t need = len + 1;  // +'\0'
        if (ep_scratch_used + need > sizeof(ep_scratch)) return nullptr;
        char* p = ep_scratch + ep_scratch_used;
        std::memcpy(p, src, len);
        p[len] = '\0';
        ep_scratch_used =
            static_cast<std::uint16_t>(ep_scratch_used + need);
        return p;
    }

    DeviceRuntimeState* device_state() {
        return (store && store_get) ? store_get(store, device_index) : nullptr;
    }

    // optional -- join-time bind to another hub endpoint than its default (def.bind_dst_endpoint; W6-H4 fix 1)
    ConfigureBindToFn     configure_bind_to = nullptr;

    std::uint32_t now() const { return now_ms ? now_ms() : 0; }

    // Index of the host's persisted text of `key` in labels[0..n); -1 when
    // unknown (no hook, nothing kept, or a text not in the list).
    int state_index(const char* key, const char* const* labels, std::size_t n) const {
        char b[48];   // the hub keeps up to 47 bytes of text (device_shadow)
        if (!state_text || !state_text(device_index, key, b, sizeof b)) return -1;
        b[sizeof b - 1] = '\0';
        for (std::size_t i = 0; i < n; ++i)
            if (std::strcmp(b, labels[i]) == 0) return static_cast<int>(i);
        return -1;
    }
};

// Tz helpers: was a per-command transition given, and its length in tenths
// of a second (0 when unset, so an encoder can send it unconditionally).
inline bool transition_specified(const RuntimeContext& ctx) {
    return ctx.transition_ds != kTransitionUnset;
}
inline std::uint16_t transition_time(const RuntimeContext& ctx) {
    return transition_specified(ctx) ? ctx.transition_ds : std::uint16_t{0};
}

// The value of sibling key `key` in the message being written (z2m
// meta.message[key]), nullptr when the message does not carry it. Marks it
// consumed, so the sender does not send it on its own as well.
inline const Value* tz_take(RuntimeContext& ctx, const char* key) {
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i) {
        const KeyValue& kv = ctx.tz_message[i];
        if (kv.key && std::strcmp(kv.key, key) == 0) {
            ctx.tz_consumed |= std::uint32_t{1} << i;
            return &kv.value;
        }
    }
    return nullptr;
}

// `dropped_keys`: keys converters produced that did not fit `merged`
// (ZHC_FIXED_PAYLOAD_CAP); `unsuffixed_keys`: keys published without their
// endpoint suffix because the arena was full. Both 0 normally; the dispatcher
// also logs them through ctx.log. A host should log a non-zero count.
struct DispatchResult {
    bool any_matched{false};
    std::uint8_t dropped_keys{0};
    std::uint8_t unsuffixed_keys{0};
    bool flush_queue{false};   // RuntimeContext::flush_queue: send the device's queued writes now (W6-H4)
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> merged{};
};

// Walk every `FzConverter` in `def.from_zigbee` in array order. On match,
// invoke the converter; merge its output into `result.merged` in call
// order (last-writer-wins on key collision). If zero converters match
// and `ctx.unhandled` is set, fire the unhandled-frame hook.
//
// `tuya_dps` is consulted only when `msg.family == FrameFamily::TuyaDp`;
// callers that never see Tuya frames can pass an empty span.
DispatchResult dispatch_from_zigbee(const DecodedMessage& msg,
                                     std::span<const TuyaDpRecord> tuya_dps,
                                     const PreparedDefinition& def,
                                     const InboundApsFrame& raw_frame,
                                     RuntimeContext& ctx);

// Result of encoding a write-path value into an outbound APS frame.
struct TzDispatchResult {
    bool          ok{false};
    std::uint16_t cluster_id{0};
    std::uint16_t command_id{0};
    std::size_t   frame_size{0};
    std::uint8_t  endpoint{0};   // the converter's TzConverter::endpoint; 0 = caller's
    TzReadBack    read_back{};   // the converter's read-back request; count 0 = none
    std::uint32_t consumed{0};       // RuntimeContext::tz_consumed: message keys this frame carries too
    std::uint8_t  frames_before{0};  // extra frames to send before this one (tz_frame 0 call only)
    std::uint8_t  frames_after{0};   // extra frames to send after it
    std::uint16_t profile_id{0};     // the converter's TzConverter::profile_id: APS profile, 0 = host default (HA)
    std::uint8_t  src_endpoint{0};   // the converter's TzConverter::src_endpoint: the hub's endpoint, 0 = host default
    std::uint16_t gap_ms{0};         // RuntimeContext::tz_gap_ms: wait this long before sending this frame
    const char*   queue_key{nullptr};  // RuntimeContext::tz_queue_key: keep it for the device's next report
};

// Is `key` shown as an on / off switch: a writable Binary expose of that name, or of `key` + "_" + the label of the
// endpoint the write goes to (0 = not known: any label).
bool binary_expose(const PreparedDefinition& def, std::string_view key, std::uint8_t endpoint);

// What an on / off switch is written with, as a Bool: true / false, the numbers 1 / 0 and the texts "1" / "0" (Home
// Assistant's payload "1", a rule's `set … on`, the cloud's rules). Any other value comes back as given.
Value binary_input(const Value& in);

// Walk `def.to_zigbee` looking for a TzConverter that claims `key`.
// On match, invoke the converter's encoder which writes a ZCL header +
// payload into `out_frame`. Returns the cluster/command ids caller uses
// to build the APS wrapper. Returns `ok=false` if no converter claims
// the key or the encoder fails.
//
// On a key shown as an on / off switch (binary_expose) the forms of on / off (binary_input) are all one: a converter
// is asked with the Bool, so it must take one. Its own words, and every value of any other key, reach it as given.
//
// Sender contract (several keys, several frames):
//   1. For one message, set ctx.tz_message / tz_message_count to its keys for
//      this endpoint and walk them in order, skipping a key whose bit is set
//      in an earlier result's `consumed`.
//   2. Per key: ctx.tz_frame = 0 → the main frame and frames_before / _after.
//      Then ctx.tz_frame = 1..frames_before → send each, then the main frame,
//      then tz_frame = frames_before+1 .. +frames_after → send each. Same key,
//      value and message on every call. An extra frame may name another
//      cluster (r.cluster_id); the endpoint is the main frame's.
//   3. Read-back (r.read_back, with manu_code) after the main frame.
//   4. Every frame of the key goes out with APS profile r.profile_id when it is non-zero (Shelly RPC 0xC001).
//   5. ... and from the hub's endpoint r.src_endpoint when it is non-zero (Schneider EER53000: 11).
//   6. A frame with r.gap_ms waits that long after the frame before it (also when the host sends it again later).
//   7. r.queue_key non-null (frame_size 0): nothing goes now; keep (key, value) for the device under that queue key
//      and send it when its from-zigbee dispatch sets DispatchResult::flush_queue, re-encoded with ctx.tz_flush.
// A host that ignores all this sends the main frame of each key: what it did
// before the hooks existed.
TzDispatchResult dispatch_to_zigbee(const PreparedDefinition& def,
                                     std::string_view key,
                                     const Value& input,
                                     RuntimeContext& ctx,
                                     std::span<std::uint8_t> out_frame);

// Does `def` answer the device's own Read Attributes on `cluster` (a converter for that cluster that takes a Read,
// as z2m's customReadResponse)? The host then sends no answer of its own (SWV-ZF2's genTime).
bool answers_read(const PreparedDefinition& def, std::uint16_t cluster_id);

// Walk `def.bindings[]` + `def.reports[]` and fire the matching
// platform hooks. Invoked by the adapter at device join. Stops at
// first transport failure so subsequent attempts don't pile up.
// Returns true when every spec was accepted.
bool run_configure(const PreparedDefinition& def, RuntimeContext& ctx);

}  // namespace zhc
