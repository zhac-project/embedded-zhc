// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0502B tunable-white v2. z2m-source: tuya.ts #TS0502B.
//
// z2m = fzLocal.FUT035ZrfColorTemp + tuyaLight({colorTemp: [153, 500], configureReporting: true}) + configure
// (colorCapabilities cache, tuya.configureMagicPacket). Exposes state, brightness, color_temp 153..500, effect (the
// six identify effects, no colorloop), do_not_disturb; brightness also from genLevelCtrl 0xF000 (tuyaFz.brightness);
// binds and reporting as m.light (below).
//
// Two registrations:
//   - kDefTS0502B      — primary, matches any device reporting
//                        zigbeeModel="TS0502B" regardless of manu.
//   - kDefTS0502B_v2   — fingerprint variant for the MiBoxer FUT035Z+
//                        / E2-ZR / PZ2 family that reports zigbeeModel
//                        ="TS0503B" but is actually a CT light. Without
//                        this variant the device matches `tuya/TS0503B.cpp`
//                        (RGB light) and loses color_temp.
//   - kDefTS0502B_rf   — z2m v26.99.0 added `fzLocal.FUT035ZrfColorTemp`
//                        to the shared TS0502B entry, guarded at RUNTIME by
//                        `meta.device.manufacturerName !== "_TZB210_ue01a0s2"`.
//                        ZHC's DecodedMessage carries the manufacturer CODE,
//                        not the name, so that guard cannot live inside the
//                        converter. Expressed instead the way the matcher
//                        already works: a third registration fingerprinted on
//                        modelID TS0502B + that manufacturer name, carrying
//                        the extra converter. Manufacturer-specific
//                        candidates win over the bare-model one, so only the
//                        MiBoxer RF variant picks it up — same effect,
//                        resolved at match time instead of decode time.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/light_configure.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/light_rows.hpp"
#include "zhc/runtime/dispatch.hpp"
namespace zhc::devices::tuya {
namespace {
// The shared CT tables (kTbl_*_22407487ab11 / _30adc471e3bd / _8929f9dc232e) serve other lights too; these three
// definitions carry their own, as z2m's list differs (0xF000 brightness, effect, 153..500, no shared description).
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness, &::zhc::generic::kFzColorTemperature,
    &::zhc::tuya::kFzTuyaBrightness };
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff, &::zhc::generic::kTzBrightness, &::zhc::generic::kTzColorTemp,
    &::zhc::generic::kTzEffect, &::zhc::tuya::kTzTuyaDoNotDisturb };
constexpr Expose kExposes[] = {
    ::zhc::tuya::kExposeLightState,
    ::zhc::tuya::kExposeLightBrightness,
    {"color_temp", ExposeType::Numeric, Access::StateSet, "mired", "Color temperature of this light", nullptr, 0,
     ExposeCategory::State, 153, 500, 0},
    ::zhc::tuya::kExposeLightEffect,
    ::zhc::tuya::kExposeDoNotDisturb,
};

constexpr const char* kModels[]    = { "TS0502B" };
constexpr const char* kModels_v2[] = { "TS0503B" };
// z2m: tuya.fingerprint("TS0503B", ["_TZB210_lmqquxus"]).
constexpr const char* kManus_v2[]  = { "_TZB210_lmqquxus" };

// z2m: fzLocal.FUT035ZrfColorTemp — the MiBoxer FUT035Z RF variant
// answers colour-temperature queries with a RAW lightingColorCtrl frame
// instead of an attribute report. The last two body bytes are a
// little-endian 0..1000 position on the lamp's own scale, which z2m maps
// onto mireds as `round(500 - raw * 347 / 1000)` — i.e. 500 mired at 0
// down to 153 mired at 1000. Values outside 0..1000 are rejected.
// z2m's `raw` is a frame herdsman could not parse (controller.ts:1120: no parsed ZclFrame). It parses every
// foundation command 0x00..0x16 (Default / Write / Configure Reporting responses among them) and no cluster-specific
// server-to-client command of lightingColorCtrl, so those frames never reach the converter there; here the decoder
// files every foundation command that is not read / read response / write / report as Raw, and the function drops
// the ones herdsman parses. Only cluster-specific frames (type Command, server to client) and unknown foundation
// ids (above 0x16) are left.
constexpr const char* kManus_rf[]  = { "_TZB210_ue01a0s2" };
constexpr std::uint16_t kHerdsmanLastFoundationCmd = 0x16;   // discoverExtRsp, foundation.ts

bool fz_fut035z_rf_color_temp(const DecodedMessage& msg,
                               const FzConverter&,
                               const PreparedDefinition&,
                               RuntimeContext&,
                               FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.type == MessageType::Raw && msg.command_id <= kHerdsmanLastFoundationCmd) return false;
    // z2m reads the tail of the WHOLE frame buffer (msg.data), so use
    // raw_data rather than the header-stripped raw_body.
    const auto data = msg.raw_data;
    if (data.size() < 2) return false;

    const std::uint16_t raw =
        static_cast<std::uint16_t>(data[data.size() - 2]) |
        static_cast<std::uint16_t>(static_cast<std::uint16_t>(data[data.size() - 1]) << 8);
    if (raw > 1000) return false;

    // Math.round(500 - raw * 347 / 1000): the whole sum is rounded (half up), not the product — raw 500 is
    // 326.5 -> 327. 500500 - raw * 347 is positive for every raw <= 1000.
    Value ct{}; ct.type = ValueType::Int;
    ct.i = (500500 - static_cast<std::int32_t>(raw) * 347) / 1000;
    out.put("color_temp", ct);
    return true;
}

const FzConverter kFzFut035zRfColorTemp{
    .family            = FrameFamily::Zcl,
    .cluster           = "lightingColorCtrl",
    .type_mask         = type_bit(MessageType::Raw) |
                         type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_fut035z_rf_color_temp },
    .user_config       = nullptr,
};

const FzConverter* const kFz_rf[] = {
    &::zhc::generic::kFzOnOff, &::zhc::generic::kFzBrightness,
    &::zhc::generic::kFzColorTemperature, &::zhc::tuya::kFzTuyaBrightness, &kFzFut035zRfColorTemp };
}

static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_b07a6cd342c4;

// z2m TS0502B configure. index.ts:296 runs the definition's own configure first (saveClusterAttributeKeyValue
// colorCapabilities, tuya.configureMagicPacket), then each extend's: tuyaLight -> m.light({configureReporting: true})
// = lightConfigure (read colorCapabilities, colorTempPhysicalMin / Max on every endpoint with lightingColorCtrl),
// then per cluster bind + Configure Reporting + read (setupAttributes). The library runs bindings, reports, then the
// steps, so the magic packet goes in a `configure_first` callback (before any bind, as z2m sends it before the
// reporting) and the colour reads and per-cluster reads are steps after the reporting. (z2m reads the colour
// attributes before it reports; that order is not kept, the reads are of static attributes.)
//
// The cache write primes herdsman's attribute cache so it stops asking for colorCapabilities — host-side, no
// over-air traffic. Not ported: configureSetPowerSourceWhenUnknown (host bookkeeping).
//
// Magic-packet attrs (genBasic, cluster 0x0000), little-endian attr ids:
//   manufacturerName(0x0004) zclVersion(0x0000) appVersion(0x0001)
//   modelId(0x0005) powerSource(0x0007) 0xFFFE
constexpr std::uint8_t kMagicAttrs_TS0502B[] = {
    0x04, 0x00,  0x00, 0x00,  0x01, 0x00,
    0x05, 0x00,  0x07, 0x00,  0xFE, 0xFF,
};

// Settle, then the genBasic read. Not a step: it must go out before the binds and the reporting. z2m's
// ignoreUnsupportedAttribute only swallows an "unsupported attribute" answer; a ConfigureFn cannot abort the
// configure, so a send failure here is not retried (the reporting and the steps still run).
static void configure_magic_packet(std::uint16_t device_index, RuntimeContext& ctx) {
    if (ctx.configure_sleep) ctx.configure_sleep(300);
    if (ctx.configure_read)
        ctx.configure_read(device_index, 1, 0x0000, kMagicAttrs_TS0502B,
                           static_cast<std::uint8_t>(sizeof(kMagicAttrs_TS0502B) / 2), 0);
}

// modernExtend.ts:1473-1481 (MIN = 0, MAX = 65000): onOff {0, MAX, 1}, currentLevel {5 s, MAX, 1},
// colorTemperature {10 s, MAX, 1}. Not kReportsLightCCT_1ep (0 / 3600 s there). No other configure reports these
// attributes afterwards, so these are the values the device ends with.
constexpr ReportingSpec kReports_TS0502B[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,  65000, 1, 0 },
    { 1, 0x0008, 0x0000, 0x20, 5,  65000, 1, 0 },
    { 1, 0x0300, 0x0007, 0x21, 10, 65000, 1, 0 },
};

// setupAttributes' read after each Configure Reporting: onOff (0x0006 attr 0x0000), currentLevel (0x0008 attr
// 0x0000), colorTemperature (0x0300 attr 0x0007).
constexpr std::uint8_t kReadOnOff_TS0502B[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadLevel_TS0502B[] = { 0x00, 0x00 };
constexpr std::uint8_t kReadColor_TS0502B[] = { 0x07, 0x00 };  // colorTemperature

// lightConfigure's colour reads, then the per-cluster reads.
constexpr ConfigStep kConfigSteps_TS0502B[] = {
    ::zhc::generic::kConfigReadLightColor[0],
    ::zhc::generic::kConfigReadLightColor[1],
    { ConfigStepOp::Read, 1, 0x0006, 0x00, 0,
      kReadOnOff_TS0502B, sizeof(kReadOnOff_TS0502B), 0 },
    { ConfigStepOp::Read, 1, 0x0008, 0x00, 0,
      kReadLevel_TS0502B, sizeof(kReadLevel_TS0502B), 0 },
    { ConfigStepOp::Read, 1, 0x0300, 0x00, 0,
      kReadColor_TS0502B, sizeof(kReadColor_TS0502B), 0 },
};

// z2m whiteLabel entries — UI metadata, runtime ignores. Manus from
// the per-label tuya.whitelabel(...) calls are NOT folded into the
// primary def's manus[] because the primary already matches any manu
// via zigbeeModel="TS0502B" — the labels are pure cosmetic display.
constexpr WhiteLabel kWhiteLabels_TS0502B[] = {
    {"Mercator Ikuü", "SMI7040"},        // Ford Batten Light
    {"Mercator Ikuü", "SMD9300"},        // Donovan Panel Light
    {"Aldi",          "F122SB62H22A4.5W"},
    {"Sibling",       "Light-ZSLL"},
    {"MiBoxer",       "FUT035Z+"},
    {"MiBoxer",       "E2-ZR"},
    {"MiBoxer",       "PZ2"},
    {"Lidl",          "14156408L"},
    {"EcoDim",        "ED-10032"},
    {"ECODO",         "ECD-48V-MGT"},
    {"Mercator Ikuü", "SMCL01-ZB"},
    {"LUUMR",         "10024773"},
    {"LUUMR",         "10010339"},
    {"ECODO",         "ECD-SS12"},
    {"ECODO",         "DR-MW-2436"},
};

extern const PreparedDefinition kDefTS0502B{
    .zigbee_models=kModels,
    .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="TS0502B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0502B,
    .white_labels_count=sizeof(kWhiteLabels_TS0502B)/sizeof(kWhiteLabels_TS0502B[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=&configure_magic_packet,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports_TS0502B,.reports_count=sizeof(kReports_TS0502B)/sizeof(kReports_TS0502B[0]),
    .config_steps=kConfigSteps_TS0502B,
    .config_steps_count=sizeof(kConfigSteps_TS0502B)/sizeof(kConfigSteps_TS0502B[0]),
    .power_source_when_unknown=0x01,
    .configure_first=true,
};

extern const PreparedDefinition kDefTS0502B_v2{
    .zigbee_models=kModels_v2,
    .zigbee_models_count=sizeof(kModels_v2)/sizeof(kModels_v2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2,
    .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS0502B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0502B,
    .white_labels_count=sizeof(kWhiteLabels_TS0502B)/sizeof(kWhiteLabels_TS0502B[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=&configure_magic_packet,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports_TS0502B,.reports_count=sizeof(kReports_TS0502B)/sizeof(kReports_TS0502B[0]),
    .config_steps=kConfigSteps_TS0502B,
    .config_steps_count=sizeof(kConfigSteps_TS0502B)/sizeof(kConfigSteps_TS0502B[0]),
    .power_source_when_unknown=0x01,
    .configure_first=true,
};

extern const PreparedDefinition kDefTS0502B_rf{
    .zigbee_models=kModels,
    .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_rf,
    .manufacturer_names_count=sizeof(kManus_rf)/sizeof(kManus_rf[0]),
    .model="TS0502B",.vendor="Tuya",
    .meta=nullptr,.exposes=kExposes,.exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels_TS0502B,
    .white_labels_count=sizeof(kWhiteLabels_TS0502B)/sizeof(kWhiteLabels_TS0502B[0]),
    .from_zigbee=kFz_rf,.from_zigbee_count=sizeof(kFz_rf)/sizeof(kFz_rf[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=&configure_magic_packet,.on_event=nullptr,
    .bindings=kBindings,.bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .reports=kReports_TS0502B,.reports_count=sizeof(kReports_TS0502B)/sizeof(kReports_TS0502B[0]),
    .config_steps=kConfigSteps_TS0502B,
    .config_steps_count=sizeof(kConfigSteps_TS0502B)/sizeof(kConfigSteps_TS0502B[0]),
    .power_source_when_unknown=0x01,
    .configure_first=true,
};
}
