// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "zhc/runtime/dispatch.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "zhc/cluster_names.hpp"
#include "zhc/runtime/attr_store.hpp"   // kStepFlagEveryEndpoint
#include "zhc/runtime/poll.hpp"         // is_poll_step
#include "zhc/runtime/store.hpp"        // already_processed
#include "zhc/runtime/switch_number.hpp"

namespace zhc {

namespace {

// A converter takes frames of its own cluster only. A frame the decoder could
// not label (a vendor id several vendors share, or a vendor label it gives only
// with the vendor's manufacturer code) goes to the converters whose cluster
// name stands for the frame's id — never to every converter of the definition,
// where genOnOff's decoder read Schneider 0xFC04 attribute 0 as `state`.
//
// A frame without a manufacturer code on a manufacturer-range id (>= 0xFC00) that the id table labels as one
// vendor's (0xFF01 Lumi, 0xFC00 Philips) also reaches a converter bound to another vendor's cluster of that id
// (kVendorClusters: Sinope 0xFF01, Niko / Salus 0xFC00): herdsman resolves a device's custom cluster by id, and
// those devices drop the code. Standard-range ids keep their label strictly.
bool vendor_alias(const FzConverter& c, const DecodedMessage& m, std::uint16_t cluster_id) {
    if (m.manufacturer_specific || cluster_id < 0xFC00) return false;
    for (const VendorCluster& v : kVendorClusters)
        if (v.id == cluster_id && std::strcmp(v.name, c.cluster) == 0) return true;
    return false;
}

bool cluster_match(const FzConverter& c, const DecodedMessage& m, std::uint16_t cluster_id) {
    if (c.cluster == nullptr) return true;            // any
    if (m.cluster != nullptr) return std::strcmp(c.cluster, m.cluster) == 0 || vendor_alias(c, m, cluster_id);
    return cluster_name_denotes(cluster_id, c.cluster);
}

bool selector_match(const FzConverter& c,
                    const DecodedMessage& m,
                    const InboundApsFrame& raw) {
    const std::uint8_t raw_endpoint = raw.src_endpoint;
    if (c.family != m.family) return false;
    if (!cluster_match(c, m, raw.cluster_id)) return false;

    const std::uint32_t type_bit_m = type_bit(m.type);
    if ((c.type_mask & type_bit_m) == 0) return false;

    if (c.command_id != WILDCARD_CMD_ID && c.command_id != m.command_id) {
        return false;
    }
    if (c.endpoint != WILDCARD_ENDPOINT && c.endpoint != raw_endpoint) {
        return false;
    }
    if (c.direction != m.direction) return false;

    // attr_id + frame_flags: reserved in v1 — documented in definition.hpp.
    return true;
}

// Merge each KeyValue from `src` into `dst`. On key collision the later
// value wins, mirroring z2m converter output precedence. A key that does not
// fit is counted in dst.dropped and the rest still merge (a later key may
// replace one already there).
void merge_payload(const FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& src,
                   FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& dst) {
    for (std::uint8_t i = 0; i < src.count; ++i) {
        const auto& kv = src.items[i];
        bool replaced = false;
        for (std::uint8_t j = 0; j < dst.count; ++j) {
            const bool same_ptr = dst.items[j].key == kv.key;
            const bool same_str = !same_ptr &&
                std::strcmp(dst.items[j].key, kv.key) == 0;
            if (same_ptr || same_str) {
                dst.items[j].value = kv.value;
                replaced = true;
                break;
            }
        }
        if (!replaced) dst.put(kv.key, kv.value);
    }
}

// ── Multi-endpoint suffix rewrite ────────────────────────────────────
//
// Keys in this list are global to the device — they describe the
// device, not a particular endpoint, so they are NEVER suffixed even
// when the device opts in via `def.endpoint_map`. Rationale per key:
//   * battery / battery_low / voltage — single battery per device.
//   * linkquality — meta-attribute, attached by the radio layer.
//   * device_temperature — single MCU chip-temp sensor.
//   * tamper — IAS Zone status bit, one zone per device.
//   * action — button-press strings encode the EP in the value
//     ("press_l1"), not the key. If a future device wants per-EP
//     `action_l1`/`action_l2`, drop it from this list and add a
//     per-def override.
//   * action_duration — travels with `action` and is meaningless apart
//     from it, so it follows the same rule (z2m's `e.action_duration()`
//     likewise carries no endpoint). Added for the TERNCY WS01 wall
//     switches, the first multi-endpoint device to emit it: without this
//     the key arrived as `action_duration_l2` while the def and z2m both
//     call it `action_duration`, so the value was dropped on the floor.
//     Follows `action` through the `endpoint_action_suffix` opt-in too.
//   * power_outage_count — the device's, from its heartbeat (Aqara
//     0x00F7 / 0xFF01, whichever endpoint sends it); z2m publishes it
//     unsuffixed on multi-endpoint devices too (WP-P09D).
// NOTE: power/energy are deliberately NOT global here — devices that tag
// metering per-endpoint via z2m `e.power().withEndpoint()` need the suffix.
// A device with a single untagged metering surface AND per-load state (e.g.
// Smartenit 4040B / Makegood GPO01) instead ships mapless (bare state + bare
// metering, per-load state-split deferred) until a per-def metering-skip hook
// exists — see those defs.
constexpr const char* kAlwaysGlobalKeys[] = {
    "battery", "battery_low", "voltage", "linkquality",
    "device_temperature", "tamper", "action", "action_duration",
    "power_outage_count",
};

bool is_always_global_key(const char* key, const PreparedDefinition& def) {
    if (!key) return true;  // null is always global (skip rewrite)
    // A def that has z2m's per-endpoint name for one of the keys below.
    if (((def.endpoint_suffix_globals & kEpSuffixVoltage) && std::strcmp(key, "voltage") == 0) ||
        ((def.endpoint_suffix_globals & kEpSuffixBatteryLow) && std::strcmp(key, "battery_low") == 0)) {
        return false;
    }
    for (const char* k : kAlwaysGlobalKeys) {
        if (std::strcmp(k, key) == 0) {
            // Per-device opt-in: multi-EP key fobs / scene remotes set
            // `endpoint_action_suffix` so `action` flows through the
            // suffix rewrite (e.g. `action_l1`, `action_top_left`).
            // `action_duration` rides along so the pair stays consistent.
            if (def.endpoint_action_suffix &&
                (std::strcmp(key, "action") == 0 ||
                 std::strcmp(key, "action_duration") == 0)) {
                return false;
            }
            return true;
        }
    }
    for (std::uint8_t i = 0; i < def.endpoint_skip_keys_count; ++i) {
        if (std::strcmp(def.endpoint_skip_keys[i], key) == 0) return true;
    }
    return false;
}

const EndpointLabel* lookup_endpoint_label(const PreparedDefinition& def,
                                            std::uint8_t endpoint) {
    if (!def.endpoint_map || def.endpoint_map_count == 0) return nullptr;
    for (std::uint8_t i = 0; i < def.endpoint_map_count; ++i) {
        if (def.endpoint_map[i].endpoint == endpoint) {
            return &def.endpoint_map[i];
        }
    }
    return nullptr;
}

// Allocates a `<base>_<label>` string in `ctx.ep_scratch` and returns
// a stable pointer. Returns nullptr (no rewrite) when the arena would
// overflow — caller leaves the original key intact in that case.
const char* alloc_suffixed_key(RuntimeContext& ctx,
                                const char* base,
                                const char* label) {
    if (!base || !label) return nullptr;
    const std::size_t base_len  = std::strlen(base);
    const std::size_t label_len = std::strlen(label);
    const std::size_t need = base_len + 1 + label_len + 1;  // +'_' +'\0'
    if (ctx.ep_scratch_used + need > sizeof(ctx.ep_scratch)) return nullptr;
    char* p = ctx.ep_scratch + ctx.ep_scratch_used;
    std::memcpy(p, base, base_len);
    p[base_len] = '_';
    std::memcpy(p + base_len + 1, label, label_len);
    p[base_len + 1 + label_len] = '\0';
    ctx.ep_scratch_used = static_cast<std::uint16_t>(ctx.ep_scratch_used + need);
    return p;
}

// Returns how many keys stayed unsuffixed because the arena was full.
std::uint8_t rewrite_keys_with_endpoint(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& merged,
                                        const EndpointLabel& lbl,
                                        const PreparedDefinition& def,
                                        RuntimeContext& ctx) {
    std::uint8_t unsuffixed = 0;
    for (std::uint8_t i = 0; i < merged.count; ++i) {
        const char* key = merged.items[i].key;
        Value& val = merged.items[i].value;
        if (def.endpoint_action_value_suffix && key && std::strcmp(key, "action") == 0 &&
            val.type == ValueType::StringRef && val.str) {
            // z2m postfixWithEndpointName on the value: `on` from `l1` -> `on_l1`.
            if (const char* v = alloc_suffixed_key(ctx, val.str, lbl.label)) val.str = v;
        }
        if (is_always_global_key(key, def)) continue;
        const char* new_key = alloc_suffixed_key(ctx, key, lbl.label);
        if (new_key) merged.items[i].key = new_key;
        // Otherwise the arena was full: the key stays unsuffixed (it shows
        // instead of vanishing) and is counted, so the dispatcher reports it.
        // The registry's per-endpoint key sets fit ZHC_EP_SCRATCH_CAP
        // (tests/test_parity_sls_w6.cpp).
        else if (unsuffixed < 0xFF) ++unsuffixed;
    }
    return unsuffixed;
}

// Fallback: surface unmapped Tuya datapoints as `dp_<id>` so a device whose
// matched def carries no DP map (placeholder / un-ported) still shows its raw
// values instead of a silent no-match. Scalar DPs only (Bool/Int/Uint); raw
// byte blobs and strings are skipped in v1. Fires from dispatch_from_zigbee
// ONLY when no converter claimed the frame, so fully-ported devices — which
// emit their mapped keys and set any_matched — are never affected.
bool emit_unmapped_tuya_dps(std::span<const TuyaDpRecord> dps,
                            RuntimeContext& ctx,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (const auto& rec : dps) {
        Value v{};
        // Tuya DP type byte: 0x01 Bool, 0x02 Numeric (s32 BE), 0x04 Enum (u8),
        // 0x05 Bitmap (u8/u16/u32). Raw (0x00) / String (0x03) skipped in v1.
        // Decoded inline (not via the zcl decode_tuya_dp) to keep the runtime
        // layer free of a zcl-lib link dependency.
        if (rec.dp_type == 0x01) {
            if (rec.value.empty()) continue;
            v.type = ValueType::Bool;
            v.b = rec.value[rec.value.size() - 1] != 0;
        } else if ((rec.dp_type == 0x02 || rec.dp_type == 0x04 ||
                    rec.dp_type == 0x05) &&
                   !rec.value.empty() && rec.value.size() <= 4) {
            std::int64_t iv = 0;
            for (const auto x : rec.value) iv = (iv << 8) | x;
            // CODEX: dp_type 0x02 is a SIGNED 32-bit big-endian value. Sign-
            // extend from the actual byte width (same as the foundation signed-
            // integer decoder) so a negative Tuya value — e.g. a sub-zero
            // temperature — isn't surfaced as a large positive. Enum (0x04) and
            // Bitmap (0x05) are unsigned and left as-is.
            if (rec.dp_type == 0x02) {
                const std::size_t bits = rec.value.size() * 8;
                if (bits < 64) {
                    const std::int64_t sign_bit = std::int64_t{1} << (bits - 1);
                    if (iv & sign_bit) iv |= -(std::int64_t{1} << bits);
                }
            }
            v.type = ValueType::Int; v.i = iv;
        } else {
            continue;  // raw blob / string / malformed
        }
        char kb[12];
        const int n = std::snprintf(kb, sizeof(kb), "dp_%u",
                                    static_cast<unsigned>(rec.dp_id));
        if (n <= 0 || static_cast<std::size_t>(n) >= sizeof(kb)) continue;
        const char* key = ctx.alloc_str(kb, static_cast<std::size_t>(n));
        if (!key) continue;
        if (out.put(key, v)) any = true;
    }
    return any;
}

}  // namespace

namespace {
// The clusters of z2m's command converters that call addActionGroup.
bool is_action_group_cluster(std::uint16_t cluster, std::uint16_t cmd) {
    switch (cluster) {
        case 0x0005: case 0x0006: case 0x0008: case 0x0102: case 0x0300: return true;
        case 0x0501: return cmd == 0x02 || cmd == 0x04;   // ssIasAce emergency / panic (not arm)
        default: return false;
    }
}
// An `action` (or, with endpoint_action_suffix, `action_<label>`) among the published keys.
bool has_action(const FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& p, const PreparedDefinition& def) {
    for (std::uint8_t i = 0; i < p.count; ++i) {
        const char* k = p.items[i].key;
        if (!k || std::strncmp(k, "action", 6) != 0) continue;
        if (k[6] == '\0' || (def.endpoint_action_suffix && k[6] == '_')) return true;
    }
    return false;
}
}  // namespace

DispatchResult dispatch_from_zigbee(const DecodedMessage& msg,
                                     std::span<const TuyaDpRecord> tuya_dps,
                                     const PreparedDefinition& def,
                                     const InboundApsFrame& raw_frame,
                                     RuntimeContext& ctx) {
    DispatchResult result{};
    ctx.flush_queue = false;   // a converter of this frame may ask (W6-H4)
    unsigned dropped = 0;   // keys converters could not fit in their own output
    // z2m-source: lib/utils.ts addActionGroup / hasAlreadyProcessedMessage, src/lib/tuya.ts fz.datapoints.
    bool group_action = false;   // an `action` from a converter whose z2m twin calls addActionGroup
    // z2m tuya.fz.datapoints starts with utils.hasAlreadyProcessedMessage: a datapoint frame whose TSN the endpoint
    // sent in the last 10 s (five kept, not re-armed) is dropped whole — checked once per frame here, so the
    // datapoint converters of one definition do not see each other's TSN — unless meta.publishDuplicateTransaction,
    // or the z2m definition reads datapoints with legacy fz converters (no filter there).
    // A device-sent dataRequest (cmd 0x00, def.tuya_accepts_data_request; decode_frame) is read by z2m's own fzLocal converter, which has no such
    // filter; its TSN is the sender's, so it neither starts a window nor is dropped by one, and its datapoints are commands to other devices,
    // not state: never surfaced as a raw `dp_<id>` either.
    // Only on the device side (direction client to server), the way decode_frame produces it: a message built another way is an ordinary report.
    const bool data_request = msg.family == FrameFamily::TuyaDp && msg.command_id == 0x00 &&
                              msg.direction == Direction::ClientToServer;
    bool dp_duplicate = false;
    if (msg.family == FrameFamily::TuyaDp && !data_request && !def.publish_duplicate_transaction && !def.tuya_legacy_datapoints)
        if (DeviceRuntimeState* st = ctx.device_state())
            dp_duplicate = already_processed(*st, msg.src_endpoint, msg.transaction_sequence, ctx.now());
    if (dp_duplicate) result.any_matched = true;   // handled: dropped, as z2m

    for (std::uint8_t i = 0; i < def.from_zigbee_count; ++i) {
        const FzConverter* cvt = def.from_zigbee[i];
        if (!cvt) continue;
        if (!selector_match(*cvt, msg, raw_frame)) continue;
        if (dp_duplicate && cvt->family == FrameFamily::TuyaDp && !cvt->no_duplicate_filter) continue;

        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> scratch{};
        bool emitted = false;
        if (cvt->family == FrameFamily::TuyaDp) {
            if (cvt->fn.tuya_fn) {
                emitted = cvt->fn.tuya_fn(tuya_dps, msg, *cvt, def, ctx, scratch);
            }
        } else {
            if (cvt->fn.zcl_fn) {
                emitted = cvt->fn.zcl_fn(msg, *cvt, def, ctx, scratch);
            }
        }

        if (emitted) {
            result.any_matched = true;
            if (!cvt->no_action_group && has_action(scratch, def)) group_action = true;
            // A full `merged` no longer stops the walk: later converters still
            // run (their keys may replace ones already there), and every key
            // that does not fit is counted below.
            merge_payload(scratch, result.merged);
            dropped += scratch.dropped;
        }
    }

    // No converter claimed this frame. If it carried Tuya datapoints, surface
    // them as `dp_<id>` rather than dropping silently — un-ported / placeholder
    // devices become diagnosable (and usable in rules) instead of invisible.
    if (!result.any_matched && !tuya_dps.empty() && !data_request) {
        FixedPayload<ZHC_FIXED_PAYLOAD_CAP> scratch{};
        if (emit_unmapped_tuya_dps(tuya_dps, ctx, scratch)) {
            result.any_matched = true;
            merge_payload(scratch, result.merged);
        }
    }

    if (!result.any_matched && ctx.unhandled) {
        ctx.unhandled(raw_frame, &def, ctx);
    }
    // Multi-endpoint key suffixing. When the device opts in via
    // `def.endpoint_map`, rewrite every emitted key in `result.merged`
    // to `<key>_<label>` based on `msg.src_endpoint`. Keys in the
    // global blocklist (`battery`, `linkquality`, etc.) stay as-is —
    // they're per-device, not per-endpoint. Single-EP devices (default
    // null map) are unaffected.
    if (def.endpoint_map && def.endpoint_map_count > 0) {
        if (const EndpointLabel* lbl =
                lookup_endpoint_label(def, msg.src_endpoint)) {
            result.unsuffixed_keys = rewrite_keys_with_endpoint(result.merged, *lbl, def, ctx);
        }
    }
    // z2m addActionGroup: a command action the device sent to a group carries `action_group` = the group id
    // (fz.command_* on genScenes / genOnOff / genLevelCtrl / closuresWindowCovering / lightingColorCtrl and
    // ssIasAce panic / emergency; not ssIasAce arm, not IAS zone notifications), unless the definition has
    // meta.disableActionGroup or the action came only from converters marked no_action_group (W6-H2). After the
    // suffixing: z2m never suffixes it.
    if (msg.group_id && !def.disable_action_group && msg.family == FrameFamily::Zcl &&
        msg.type == MessageType::Command && is_action_group_cluster(raw_frame.cluster_id, msg.command_id) &&
        group_action && has_action(result.merged, def)) {
        Value g{};
        g.type = ValueType::Uint;
        g.u = msg.group_id;
        result.merged.put("action_group", g);
    }
    dropped += result.merged.dropped;
    result.dropped_keys = static_cast<std::uint8_t>(dropped < 0xFF ? dropped : 0xFF);
    if ((result.dropped_keys || result.unsuffixed_keys) && ctx.log) {
        char line[112];
        std::snprintf(line, sizeof line, "zhc: %s cluster 0x%04X ep %u: %u keys dropped (cap %u), %u unsuffixed",
                      def.model ? def.model : "?", static_cast<unsigned>(raw_frame.cluster_id),
                      static_cast<unsigned>(msg.src_endpoint), static_cast<unsigned>(result.dropped_keys),
                      static_cast<unsigned>(ZHC_FIXED_PAYLOAD_CAP), static_cast<unsigned>(result.unsuffixed_keys));
        ctx.log(line);
    }
    // Sleep-aware hook: fire `Checkin` after every inbound message so
    // per-device on_event handlers can push pending writes (time
    // sync, reporting reapply, etc.) within the device's wake window.
    // Battery-powered sleepy devices wake → publish → sleep, leaving
    // a narrow window during dispatch where the coordinator can talk
    // back. The handler self-filters by event/condition.
    if (def.on_event) {
        def.on_event(ctx.device_index, EventId::Checkin, ctx);
    }
    result.flush_queue = ctx.flush_queue;
    return result;
}

namespace {

// ── Meter report rows (kReportFlagMeterChange) ──────────────────────
// z2m's genericMeter reads a reading's multiplier / divisor pair, then configures its reporting with
// change × (divisor / multiplier) (modernExtend.ts); herdsman writes the integer part. The rows wait for the
// steps that read the pairs, then go out per endpoint with that endpoint's kept pair.

// haElectricalMeasurement readings and the divisor of the pair each is scaled by (its multiplier is one less),
// as metering.hpp's decoder rows.
struct MeterPairOf { std::uint16_t attr; std::uint16_t divisor; };
constexpr MeterPairOf kElectricalPairs[] = {
    {0x050B, 0x0605}, {0x090B, 0x0605}, {0x0A0B, 0x0605},   // activePower (+ phase B / C)
    {0x050F, 0x0605}, {0x090F, 0x0605}, {0x0A0F, 0x0605},   // apparentPower
    {0x050E, 0x0605}, {0x090E, 0x0605}, {0x0A0E, 0x0605},   // reactivePower
    {0x0508, 0x0603}, {0x0908, 0x0603}, {0x0A08, 0x0603},   // rmsCurrent
    {0x0303, 0x0603},                                       // neutralCurrent
    {0x0505, 0x0601}, {0x0905, 0x0601}, {0x0A05, 0x0601},   // rmsVoltage
    {0x0300, 0x0401},                                       // acFrequency
    {0x0106, 0x0205}, {0x0103, 0x0203}, {0x0100, 0x0201},   // dcPower, dcCurrent, dcVoltage
};

// The divisor of the pair a reading is scaled by; 0 = none (powerFactor).
std::uint16_t meter_divisor_attr(std::uint16_t cluster, std::uint16_t attr) {
    if (cluster == 0x0702) return 0x0302;   // every seMetering reading
    if (cluster != 0x0B04) return 0;
    for (const MeterPairOf& p : kElectricalPairs)
        if (p.attr == attr) return p.divisor;
    return 0;
}

// The endpoints a row goes to: its own, or every one that lists the cluster (none known: endpoint 0, the host's).
std::size_t meter_row_endpoints(const ReportingSpec& r, const RuntimeContext& ctx, std::uint8_t* eps, std::size_t cap) {
    eps[0] = r.endpoint;
    if (r.endpoint != 0 || !g_cluster_attr_store.endpoints) return 1;
    const int n = g_cluster_attr_store.endpoints(ctx.device_index, r.cluster_id, eps, cap);
    if (n > 0) return static_cast<std::size_t>(n) < cap ? static_cast<std::size_t>(n) : cap;
    eps[0] = 0;
    return 1;
}

// The pair kept for the row's reading on `ep`; false when either is unknown or 0.
bool meter_row_pair(const ReportingSpec& r, std::uint16_t idx, std::uint8_t ep, std::uint32_t& mul,
                    std::uint32_t& div) {
    const std::uint16_t d = meter_divisor_attr(r.cluster_id, r.attr_id);
    const auto get = g_cluster_attr_store.get;
    return d && ep && get && get(idx, ep, r.cluster_id, d, &div) && get(idx, ep, r.cluster_id, d - 1, &mul) &&
           mul && div;
}

bool meter_pairs_known(const PreparedDefinition& def, const RuntimeContext& ctx) {
    for (std::uint8_t i = 0; i < def.reports_count; ++i) {
        const ReportingSpec& r = def.reports[i];
        if (!(r.flags & kReportFlagMeterChange) || !meter_divisor_attr(r.cluster_id, r.attr_id)) continue;
        std::uint8_t eps[8];
        const std::size_t n = meter_row_endpoints(r, ctx, eps, sizeof(eps));
        for (std::size_t e = 0; e < n; ++e) {
            std::uint32_t mul = 0, div = 0;
            if (eps[e] && !meter_row_pair(r, ctx.device_index, eps[e], mul, div)) return false;
        }
    }
    return true;
}

// Up to kMeterPairWaitMs for the pair reads to be answered (z2m awaits each read before configuring the reporting).
constexpr std::uint16_t kMeterPairPollMs = 250;
constexpr std::uint16_t kMeterPairWaitMs = 5000;

bool send_meter_reports(const PreparedDefinition& def, RuntimeContext& ctx) {
    bool any = false;
    for (std::uint8_t i = 0; i < def.reports_count && !any; ++i) any = def.reports[i].flags & kReportFlagMeterChange;
    if (!any) return true;
    if (g_cluster_attr_store.get && ctx.configure_sleep)
        for (std::uint16_t w = 0; w < kMeterPairWaitMs && !meter_pairs_known(def, ctx); w += kMeterPairPollMs)
            ctx.configure_sleep(kMeterPairPollMs);
    for (std::uint8_t i = 0; i < def.reports_count; ++i) {
        const ReportingSpec& r = def.reports[i];
        if (!(r.flags & kReportFlagMeterChange)) continue;
        std::uint8_t eps[8];
        const std::size_t n = meter_row_endpoints(r, ctx, eps, sizeof(eps));
        for (std::size_t e = 0; e < n; ++e) {
            const double base = static_cast<double>(r.reportable_change) / 1000.0;
            std::uint32_t mul = 0, div = 0;
            double change = base;                                           // no pair: divisor = multiplier = 1
            if (meter_row_pair(r, ctx.device_index, eps[e], mul, div))
                change = base * (static_cast<double>(div) / static_cast<double>(mul));
            const std::uint32_t raw = change >= 4294967295.0 ? 0xFFFFFFFFu : static_cast<std::uint32_t>(change);
            if (!ctx.configure_report(ctx.device_index, eps[e], r.cluster_id, r.attr_id, r.attr_type, r.min_interval,
                                      r.max_interval, raw, r.manufacturer_code) &&
                !(r.flags & kReportFlagOptional))
                return false;
        }
    }
    return true;
}

}  // namespace

bool answers_read(const PreparedDefinition& def, std::uint16_t cluster_id) {
    for (std::uint8_t i = 0; i < def.from_zigbee_count; ++i) {
        const FzConverter* c = def.from_zigbee[i];
        if (c && c->family == FrameFamily::Zcl && c->cluster && (c->type_mask & type_bit(MessageType::Read)) &&
            cluster_name_denotes(cluster_id, c->cluster))
            return true;
    }
    return false;
}

bool run_configure(const PreparedDefinition& def, RuntimeContext& ctx) {
    bool ok = true;
    if (def.configure_first && def.configure) def.configure(ctx.device_index, ctx);
    // To another hub endpoint when the definition names one and the host can (EER53000: z2m binds to coordinator
    // endpoint 11); else to the host's default endpoint.
    const bool bind_to = def.bind_dst_endpoint && ctx.configure_bind_to;
    if (ctx.configure_bind || bind_to) {
        for (std::uint8_t i = 0; i < def.bindings_count; ++i) {
            const auto& b = def.bindings[i];
            const bool bound = bind_to ? ctx.configure_bind_to(ctx.device_index, b.endpoint, b.cluster_id,
                                                               def.bind_dst_endpoint)
                                       : ctx.configure_bind(ctx.device_index, b.endpoint, b.cluster_id);
            if (!bound) {
                // The trailing optional rows, as kReportFlagOptional below.
                if (i + def.bindings_optional_count >= def.bindings_count) continue;
                ok = false;
                break;
            }
        }
    }
    if (ok && ctx.configure_report) {
        for (std::uint8_t i = 0; i < def.reports_count; ++i) {
            const auto& r = def.reports[i];
            if (r.flags & kReportFlagMeterChange) continue;   // after the steps (send_meter_reports)
            if (!ctx.configure_report(ctx.device_index, r.endpoint,
                                       r.cluster_id, r.attr_id,
                                       r.attr_type, r.min_interval,
                                       r.max_interval,
                                       r.reportable_change,
                                       r.manufacturer_code)) {
                // `kReportFlagOptional` lets a per-report failure stay
                // local — the rest of the report set + config_steps
                // still run. Mandatory failures still abort so quirky
                // mains-powered devices don't end up half-configured.
                if (r.flags & kReportFlagOptional) continue;
                ok = false;
                break;
            }
        }
    }
    // Declarative step pipeline. Runs after bindings + reports so any
    // magic-packet / custom-command walk can assume binds landed. First
    // failing step aborts — the retry loop in
    // `zigbee_configure_queue` handles re-attempts.
    if (ok && def.config_steps && def.config_steps_count > 0) {
        for (std::uint8_t i = 0; i < def.config_steps_count; ++i) {
            const ConfigStep& s = def.config_steps[i];
            if (is_poll_step(s)) continue;   // a definition poll: the hub runs it on its interval (poll.hpp)
            // A Read for every endpoint with the cluster keeps endpoint 0 for the host, and is optional
            // (attr_store.hpp kStepFlagEveryEndpoint). Otherwise endpoint 0 means 1.
            const bool every = s.op == ConfigStepOp::Read && s.endpoint == 0 && (s.flags & kStepFlagEveryEndpoint);
            const std::uint8_t ep = s.endpoint ? s.endpoint : (every ? 0 : 1);
            // Per-step timeout is NOT implemented in v1. Take a local
            // copy of `wait_ms` so Wait sees the device-supplied value
            // but Read/Cmd/Callback always see zero — keeps the contract
            // unambiguous if future device cpps mis-set the field.
            std::uint16_t step_wait_ms =
                (s.op == ConfigStepOp::Wait) ? s.wait_ms : 0;
            bool step_ok = true;

            switch (s.op) {
                case ConfigStepOp::Read:
                    // `payload_len` holds BYTES (2 per attribute, LE).
                    // The platform hook expects an attribute count, so
                    // halve on the way out.
                    step_ok = ctx.configure_read
                        ? ctx.configure_read(ctx.device_index, ep,
                                              s.cluster_id, s.payload,
                                              static_cast<std::uint8_t>(s.payload_len / 2),
                                              s.manu_code)
                        : false;
                    break;
                case ConfigStepOp::Cmd:
                    step_ok = ctx.configure_cmd
                        ? ctx.configure_cmd(ctx.device_index, ep,
                                             s.cluster_id, s.cmd_id,
                                             s.payload, s.payload_len,
                                             s.flags, s.manu_code, 0)
                        : false;
                    break;
                case ConfigStepOp::Write:
                    // Single ZCL Write Attributes. Value bytes ride in
                    // payload/payload_len (LE per s.attr_type). A missing
                    // hook is a SKIP (step_ok stays true), not an abort:
                    // Write is inert until firmware provides configure_write,
                    // so hosts without it must still finish configure. This
                    // differs from Read/Cmd (fail-closed) and matches the
                    // Wait / null-Callback-slot skip semantics.
                    if (ctx.configure_write) {
                        step_ok = ctx.configure_write(
                            ctx.device_index, ep, s.cluster_id, s.attr_id,
                            s.attr_type, s.payload, s.payload_len,
                            s.manu_code);
                    }
                    break;
                case ConfigStepOp::Callback:
                    if (def.config_callbacks &&
                        s.cmd_id < def.config_callbacks_count) {
                        auto cb = def.config_callbacks[s.cmd_id];
                        step_ok = cb
                            ? cb(ctx.device_nwk, ep, ctx)
                            : true;   // null slot = skip
                    } else {
                        step_ok = false;   // bad index
                    }
                    break;
                case ConfigStepOp::Wait:
                    if (ctx.configure_sleep) ctx.configure_sleep(step_wait_ms);
                    step_ok = true;
                    break;
            }

            if (!step_ok && !every) { ok = false; break; }
        }
    }
    if (ok && ctx.configure_report) ok = send_meter_reports(def, ctx);

    // Legacy `def.configure` only runs when the declarative phases
    // succeeded. Devices in the transition period (config_steps + legacy
    // hook) would otherwise double-configure on every transport failure.
    // (`configure_first` defs ran it above.)
    if (ok && def.configure && !def.configure_first) def.configure(ctx.device_index, ctx);
    return ok;
}

bool binary_expose(const PreparedDefinition& def, std::string_view key, std::uint8_t endpoint) {
    for (std::size_t i = 0; def.exposes && i < def.exposes_count; ++i) {
        const Expose& e = def.exposes[i];
        if (e.type != ExposeType::Binary || e.access == Access::State || !e.name) continue;
        const std::string_view n = e.name;
        if (n == key) return true;
        if (n.size() <= key.size() + 1 || n.substr(0, key.size()) != key || n[key.size()] != '_') continue;
        for (std::size_t l = 0; def.endpoint_map && l < def.endpoint_map_count; ++l) {
            const EndpointLabel& m = def.endpoint_map[l];
            if (m.label && n.substr(key.size() + 1) == m.label && (!endpoint || m.endpoint == endpoint)) return true;
        }
    }
    return false;
}

Value binary_input(const Value& in) {
    Value b{};
    b.type = ValueType::Bool;
    if (switch_number(in, b.b)) return b;
    if (in.type != ValueType::StringRef || !in.str || (std::strcmp(in.str, "1") && std::strcmp(in.str, "0"))) return in;
    b.b = in.str[0] == '1';
    return b;
}

TzDispatchResult dispatch_to_zigbee(const PreparedDefinition& def,
                                     std::string_view key,
                                     const Value& input,
                                     RuntimeContext& ctx,
                                     std::span<std::uint8_t> out_frame) {
    TzDispatchResult r{};
    // An on / off switch is written with a Bool, 1 / 0 or "1" / "0": the converters are asked with the Bool. Any other
    // key or value goes through as given.
    const Value value = binary_expose(def, key, ctx.tz_endpoint) ? binary_input(input) : input;
    for (std::uint8_t i = 0; i < def.to_zigbee_count; ++i) {
        const TzConverter* cvt = def.to_zigbee[i];
        if (!cvt || !cvt->fn) continue;
        // Null `cvt->key` means wildcard — the converter's own fn
        // decides which keys to honour. Used by meta-driven encoders
        // like the Tuya DP writer which claims any key in its DP map.
        if (cvt->key && key != cvt->key) continue;
        // An extra frame comes from the converter that made the main one: another converter may claim the key now
        // that the main frame changed kept state.
        if (ctx.tz_frame != 0 && cvt != ctx.tz_converter) continue;
        // A converter that declined must not leak its override or read-back
        // into the next one that claims the key.
        ctx.tz_cluster_override = 0xFFFF;
        ctx.read_back           = TzReadBack{};
        ctx.tz_consumed         = 0;
        ctx.tz_frames_before    = 0;
        ctx.tz_frames_after     = 0;
        ctx.tz_gap_ms           = 0;
        ctx.tz_queue_key        = nullptr;
        std::size_t n = 0;
        if (!cvt->fn(key, value, *cvt, def, ctx, out_frame, n)) continue;
        r.ok         = true;
        r.cluster_id = ctx.tz_cluster_override != 0xFFFF ? ctx.tz_cluster_override
                                                         : cvt->cluster_id;
        r.read_back  = ctx.read_back;
        r.command_id = cvt->command_id;
        r.frame_size = n;
        r.endpoint   = cvt->endpoint;
        r.profile_id = cvt->profile_id;
        r.src_endpoint = cvt->src_endpoint;
        r.gap_ms     = ctx.tz_gap_ms;
        r.queue_key  = ctx.tz_queue_key;
        r.consumed   = ctx.tz_consumed;
        // The extra-frame counts are the main frame's (tz_frame 0) answer; a converter asking for more than the
        // sender may send gets none (its main frame still goes).
        if (ctx.tz_frame == 0) {
            ctx.tz_converter = cvt;
            if (ctx.tz_frames_before + ctx.tz_frames_after < kTzMaxFrames) {
                r.frames_before = ctx.tz_frames_before;
                r.frames_after  = ctx.tz_frames_after;
            }
        }
        return r;
    }
    return r;
}

}  // namespace zhc
