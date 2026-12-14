// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #TS0601_cover_1
// Tier 3: Tuya TS0601/TS0105 curtain / roller-blind motor (legacy tuya_cover),
// NON-inverted-position variants:
//   DP1 state {open,stop,close} — open/stop/close control (+ best-effort read;
//        z2m treats DP1 state-read as less reliable than position),
//   DP2 position 0-100 — read + set.
// READ + WRITE via factory::TuyaRw. Inverted-position variants live in
// TS0601_cover_inv.cpp. DP3 (coverArrived) position echo not mapped (DP2 is the
// primary). On-device control UNVERIFIED (no hardware).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "zhc/runtime/dispatch.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
#include "definitions/tuya/white_labels_z2m.hpp"
namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kCovSt = ::zhc::shared_tables::kTbl_TuyaEnumEntry_a2292f6757ab;
struct cfg { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"state",kCovSt,3),  // DP1 open/stop/close
    ::zhc::tuya::dp::numeric(2,"position",1)};         // DP2 0-100
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,2}; };
using FX=::zhc::tuya::factory::TuyaRw<cfg>;
// z2m TS0601_cover_1 / TS0601_cover_2 / M3TYW-2.0-13 (option off) write position and state with
// legacy.tz.tuya_cover_control (W6-H3 fix 5): keyed ahead of the datapoint catch-all, which still writes the rest.
// z2m reads them with legacy.fz.tuya_cover (W6-H5): DP2 / DP3 position, running, OPEN / CLOSE from the position;
// DP1 (the echoed command) is ignored.
static constexpr const auto& kFzCover = ::zhc::shared_tables::kTbl_FzPtr_f537961e0d25;
const TzConverter* const kTzCover[] = {
    &::zhc::tuya::kTzLegacyTuyaCoverPosition, &::zhc::tuya::kTzLegacyTuyaCoverState,
    &::zhc::tuya::kTzLegacyTuyaCoverOptions,   // TS0601_cover_1 / M3TYW: tuya_cover_options (W6-H5 fix 1)
    FX::tz_list[0],
};
// TS0601_cover_2 (eegnwoyw / fu14oapz / ogyg1y6b) has no tuya_cover_options in z2m: its own definition below.
const TzConverter* const kTzCover2[] = {
    &::zhc::tuya::kTzLegacyTuyaCoverPosition, &::zhc::tuya::kTzLegacyTuyaCoverState, FX::tz_list[0],
};
constexpr const char* kM[]={"TS0601","TS0105"};
constexpr const char* kN[]={
    "_TZE200_4vobcgd3","_TZE284_4vobcgd3","_TZE200_5zbp6j0u",
    "_TZE200_nkoabg8w","_TZE204_xu4a5rhj",
    // Zemismart ZMS1-TYZ, upstream TS0601_cover_1; v26.111.0 added the _TZE284_
    // spelling (#13222). The generated per-manufacturer copy for _TZE204_ was a
    // genOnOff placeholder that decoded nothing for this motor — retired.
    "_TZE204_zuq5xxib","_TZE284_zuq5xxib",
    // 1fuxihti: upstream TS0601_cover_1 (z2m v26.103.0 added the _TZE28C1000000_
    // batch). Until this window three generated per-manufacturer stubs claimed
    // these names and decoded the motor as a genOnOff switch — retired.
    "_TZE200_1fuxihti","_TZE204_1fuxihti","_TZE284_1fuxihti","_TZE28C1000000_1fuxihti", "_TZE200_m6lwazh9", "_TZE200_swlgvdlh", "_TZE200_2jwrgrro" };
// z2m TS0601_cover_2 (#13208, v26.111.0): split off in W6-H5 fix 1 — same reader / writers, no options.
constexpr const char* kN2[]={"_TZE200_eegnwoyw","_TZE600_ogyg1y6b","_TZE200_fu14oapz"};
constexpr const char* kStateOpts[]={"OPEN","CLOSE","STOP"};   // z2m Cover; what the reader publishes (W6-H5 fix 1)
constexpr Expose kExp[]={
    {"state",    ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kStateOpts, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%",     nullptr, nullptr,    0},
    {"options",  ExposeType::String,  Access::StateSet, nullptr, "{\"motor_speed\": 0..255, \"reverse_direction\": true / false}", nullptr, 0}};
constexpr Expose kExp2[]={
    {"state",    ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kStateOpts, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%",     nullptr, nullptr,    0}};
}
// zigbeeModel owvfni3 (old _TYST11_cowvfni3 modules) lives on TZE200_cover.cpp, with that maker's state enums
// (W6-H5 fix 1, I2).
constexpr FingerprintPair kFp_TS0601_cover[] = { {"zo2pocs", "_TYST11_fzo2pocs"}, {"dank5zs", "_TYST11_udank5zs"}, {"u1rkty3", nullptr}, {"aabybja", nullptr}, {"mcdj3aq", nullptr} };
static constexpr const auto& kWL_kDefTS0601_cover = ::zhc::tuya::z2m_white_labels::kTS0601_cover_1;
extern const PreparedDefinition kDefTS0601_cover{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN,.manufacturer_names_count=sizeof(kN)/sizeof(kN[0]),.model="TS0601_cover",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp,.exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=kWL_kDefTS0601_cover, .white_labels_count=sizeof(kWL_kDefTS0601_cover)/sizeof(kWL_kDefTS0601_cover[0]),
    .from_zigbee=kFzCover,.from_zigbee_count=sizeof(kFzCover)/sizeof(kFzCover[0]),
    .to_zigbee=kTzCover,.to_zigbee_count=sizeof(kTzCover)/sizeof(kTzCover[0]),
    .configure=nullptr,.on_event=nullptr,
    .fingerprints=kFp_TS0601_cover, .fingerprints_count=sizeof(kFp_TS0601_cover)/sizeof(kFp_TS0601_cover[0]),
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
static constexpr const auto& kWL_kDefTS0601_cover_2 = ::zhc::tuya::z2m_white_labels::kTS0601_cover_2;
extern const PreparedDefinition kDefTS0601_cover_2{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN2,.manufacturer_names_count=sizeof(kN2)/sizeof(kN2[0]),.model="TS0601_cover_2",
    .vendor="Tuya",.meta=nullptr,.exposes=kExp2,.exposes_count=sizeof(kExp2)/sizeof(kExp2[0]),
    .white_labels=kWL_kDefTS0601_cover_2, .white_labels_count=sizeof(kWL_kDefTS0601_cover_2)/sizeof(kWL_kDefTS0601_cover_2[0]),
    .from_zigbee=kFzCover,.from_zigbee_count=sizeof(kFzCover)/sizeof(kFzCover[0]),
    .to_zigbee=kTzCover2,.to_zigbee_count=sizeof(kTzCover2)/sizeof(kTzCover2[0]),
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};

// RINNconnect WSER40 roller controller (`_TZE200_pk0sfzvr`). z2m v26.113.0
// (#13302, "fix not controllable") moved it off TS0601_cover_1's legacy
// tuya_cover onto its own datapoints: DP1 {OPEN: 0, CLOSE: 1, STOP: 2} and the
// position on DP102 (set) / DP103 (report). It was listed above with the
// legacy DP1/DP2 layout, which this firmware does not use.
namespace {
static constexpr const auto& kWser40St = ::zhc::shared_tables::kTbl_TuyaEnumEntry_795fd82540aa;
struct cfg_wser40 { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"state",kWser40St,3),
    ::zhc::tuya::dp::cover_position(102,"position"),
    ::zhc::tuya::dp::cover_position(103,"position")};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FXWser40=::zhc::tuya::factory::TuyaRw<cfg_wser40>;
constexpr const char* kWser40N[]={"_TZE200_pk0sfzvr"};
constexpr const char* kWser40StOpts[]={"OPEN","CLOSE","STOP"};
constexpr Expose kWser40Exp[]={
    {"state",    ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kWser40StOpts, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%",     nullptr, nullptr,       0}};
constexpr const char* kWser40M[]={"TS0601"};
}
extern const PreparedDefinition kDef_WSER40{
    .zigbee_models=kWser40M,.zigbee_models_count=sizeof(kWser40M)/sizeof(kWser40M[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kWser40N,.manufacturer_names_count=sizeof(kWser40N)/sizeof(kWser40N[0]),.model="WSER40",
    .vendor="RINNconnect",.meta=nullptr,.exposes=kWser40Exp,.exposes_count=sizeof(kWser40Exp)/sizeof(kWser40Exp[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=FXWser40::fz_list,.from_zigbee_count=FXWser40::fz_count,
    .to_zigbee=FXWser40::tz_list,.to_zigbee_count=FXWser40::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(),.on_event=nullptr };
// `_TZE204_wzre8hu2` (upstream TS0601_cover_1): the legacy DP1 / DP2 cover plus,
// from z2m v26.115.0, slat tilt on DP21 — an angle 0..180 published as `tilt`
// (0..100 %) and `flip_angle` (degrees); both write DP21. Its generated
// per-manufacturer copy decoded the motor as a battery + genOnOff device.
namespace {
struct cfg_tilt { static constexpr ::zhc::tuya::TuyaDpMapEntry e[]={
    ::zhc::tuya::dp::enum_lookup(1,"state",kCovSt,3),
    ::zhc::tuya::dp::numeric(2,"position",1),
    { 21, "tilt", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0, 1.8f },
    ::zhc::tuya::dp::numeric(21,"flip_angle",1)};
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{e,sizeof(e)/sizeof(e[0])}; };
using FXTilt=::zhc::tuya::factory::TuyaRw<cfg_tilt>;
// z2m TS0601_cover_1: legacy.tz.tuya_cover_control for position / state (W6-H3 fix 5); tilt stays a datapoint.
const TzConverter* const kTzTiltCover[] = {
    &::zhc::tuya::kTzLegacyTuyaCoverPosition, &::zhc::tuya::kTzLegacyTuyaCoverState,
    &::zhc::tuya::kTzLegacyTuyaCoverOptions,   // tuya_cover_options (W6-H5 fix 1)
    FXTilt::tz_list[0],
};
// fzLocal.TS0601_cover_1_tilt: DP21 (1..4 bytes) → angle = min(180, value), tilt = round(angle × 100 / 180),
// flip_angle = angle; next to legacy.fz.tuya_cover (W6-H5).
bool fz_cover_1_tilt(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&,
                     const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    for (const TuyaDpRecord& r : dps) {
        if (r.dp_id != 21) continue;
        if (r.value.empty() || r.value.size() > 4) return false;
        std::uint64_t a = 0;
        for (std::uint8_t b : r.value) a = (a << 8) | b;
        if (a > 180) a = 180;
        Value t{}; t.type = ValueType::Int; t.i = static_cast<std::int64_t>((a * 100 + 90) / 180);   // Math.round, a >= 0
        Value f{}; f.type = ValueType::Int; f.i = static_cast<std::int64_t>(a);
        out.put("tilt", t);
        out.put("flip_angle", f);
        return true;
    }
    return false;
}
constexpr FzConverter kFzCover1Tilt{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_cover_1_tilt }, .user_config = nullptr };
const FzConverter* const kFzTiltCover[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime, &::zhc::tuya::kFzLegacyTuyaCover, &kFzCover1Tilt,
};
constexpr const char* kTiltN[]={"_TZE204_wzre8hu2"};
constexpr Expose kTiltExp[]={
    {"state",      ExposeType::Enum,    Access::StateSet, nullptr, nullptr, kStateOpts, 3},
    // z2m tuya.ts:10517-10530 (te.coverPosition().withTilt() + flip_angle, only for _TZE204_wzre8hu2): the bounds and descriptions are z2m's (access round 2026-12-14).
    {"position",   ExposeType::Numeric, Access::StateSet, "%",     "Position of this cover", nullptr, 0, ExposeCategory::State, 0, 100},
    {"tilt",       ExposeType::Numeric, Access::StateSet, "%",     "Tilt of this cover", nullptr, 0, ExposeCategory::State, 0, 100},
    {"options",    ExposeType::String,  Access::StateSet, nullptr, "{\"motor_speed\": 0..255, \"reverse_direction\": true / false}", nullptr, 0},
    {"flip_angle", ExposeType::Numeric, Access::StateSet, "\xC2\xB0", "Slat angle in degrees, same as tilt (0-100 %) on a 0-180\xC2\xB0"" scale (only _TZE204_wzre8hu2)",
     nullptr, 0, ExposeCategory::State, 0, 180, 1}};
}
static constexpr const auto& kWL_kDef_TS0601_cover_1_tilt = ::zhc::tuya::z2m_white_labels::kTS0601_cover_1;
extern const PreparedDefinition kDef_TS0601_cover_1_tilt{
    .zigbee_models=kM,.zigbee_models_count=sizeof(kM)/sizeof(kM[0]),.manufacturer_name_prefix=nullptr,
    .manufacturer_names=kTiltN,.manufacturer_names_count=sizeof(kTiltN)/sizeof(kTiltN[0]),.model="TS0601_cover_1",
    .vendor="Tuya",.meta=nullptr,.exposes=kTiltExp,.exposes_count=sizeof(kTiltExp)/sizeof(kTiltExp[0]),
    .white_labels=kWL_kDef_TS0601_cover_1_tilt, .white_labels_count=sizeof(kWL_kDef_TS0601_cover_1_tilt)/sizeof(kWL_kDef_TS0601_cover_1_tilt[0]),
    .from_zigbee=kFzTiltCover,.from_zigbee_count=sizeof(kFzTiltCover)/sizeof(kFzTiltCover[0]),
    .to_zigbee=kTzTiltCover,.to_zigbee_count=sizeof(kTzTiltCover)/sizeof(kTzTiltCover[0]),
    .configure=nullptr,.on_event=nullptr,
    .tuya_legacy_datapoints = true,   // z2m: legacy Tuya fz, no datapoint retransmit filter (W6-H2)
};
}  // namespace zhc::devices::tuya
