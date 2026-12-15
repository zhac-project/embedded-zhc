// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Tuya converters.
//
// z2m-source: zigbee-herdsman-converters/src/devices/tuya.ts
//             (tuya.modernExtend, fz.tuya_*).

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/plus1.hpp"
#include "definitions/tuya/dp_extra.hpp"   // kTuyaDpFlagText
#include "definitions/tuya/raw_write.hpp"  // the Raw writers (tz_tuya_datapoints)

#include <span>
#include "definitions/_generic/_shared.hpp"  // ZclWriteSpec / tz_zcl_write_attr
#include "definitions/_generic/metering.hpp"  // fz_metering_divisor (TS011F meter)
#include "definitions/lumi/_shared.hpp"     // fz_lumi_power (TS011F meter)

#include <cctype>
#include <string>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/json_text.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::tuya {

const ::zhc::ConfigStep kConfigStepsTuyaMagicPacket[] = {
    { ::zhc::ConfigStepOp::Read, 1, 0x0000, 0x00, 0,
      kTuyaMagicPacketAttrs, sizeof(kTuyaMagicPacketAttrs), 0 },
};
static_assert(kConfigStepsTuyaMagicPacketCount == std::size(kConfigStepsTuyaMagicPacket));

// ── kReportsOnOff_Nep — genOnOff attribute reporting for switch gangs ──
//
// Mirrors z2m's `reporting.onOff(endpoint)` exactly. In
// zigbee-herdsman-converters/src/lib/reporting.ts:
//   onOff = payload("onOff", 0, repInterval.HOUR, 0)
// i.e. minReportInterval=0, maxReportInterval=3600 (repInterval.HOUR),
// reportableChange=0. (Note: change is 0, not 1 — z2m reports onOff on
// any change with a 0..3600s window.)
//
// The generic Tuya switch parents already BIND genOnOff via kAutoBindings
// but set up no Configure Reporting; z2m's `configure:` for these calls
// `reporting.onOff` on each gang's endpoint. These arrays supply the
// matching ReportingSpec set, one per gang count (1..4 endpoints).
//
// Field order: { endpoint, cluster_id, attr_id, attr_type,
//                min_s, max_s, change, mfg }. attr_type 0x10 = bool.
// genOnOff = cluster 0x0006, onOff attr = 0x0000.
const ::zhc::ReportingSpec kReportsOnOff_1ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
};
static_assert(kReportsOnOff_1ep_count == std::size(kReportsOnOff_1ep));

const ::zhc::ReportingSpec kReportsOnOff_2ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
};
static_assert(kReportsOnOff_2ep_count == std::size(kReportsOnOff_2ep));

const ::zhc::ReportingSpec kReportsOnOff_3ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
};
static_assert(kReportsOnOff_3ep_count == std::size(kReportsOnOff_3ep));

const ::zhc::ReportingSpec kReportsOnOff_4ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 2, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 3, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 4, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
};
static_assert(kReportsOnOff_4ep_count == std::size(kReportsOnOff_4ep));

// ── kReportsPlugVIPE_1ep — onOff + electrical (V/I/P) + metering (energy) ──
//
// Single-endpoint smart-plug Configure-Reporting set. onOff + energy
// mirror z2m's lib/reporting.ts defaults; the V/I/P reportable_change
// values mirror z2m's per-device `configure:` for TS011F_plug_1 /
// TS0121_plug, which OVERRIDE the reporting.ts base change of 1 with
// 5 (rmsVoltage) / 50 (rmsCurrent) / 10 (activePower). attr_type bytes:
// 0x10 bool, 0x21 u16, 0x29 s16, 0x25 u48 — per the lumi ZNCZ15LM
// metering-plug precedent.
const ::zhc::ReportingSpec kReportsPlugVIPE_1ep[] = {
    // genOnOff.onOff                        bool  payload("onOff",0,HOUR,0)
    { 1, 0x0006, 0x0000, 0x10, 0, 3600,   0, 0 },
    // haElectricalMeasurement.rmsVoltage   u16   configure: change 5
    { 1, 0x0B04, 0x0505, 0x21, 5, 3600,   5, 0 },
    // haElectricalMeasurement.rmsCurrent   u16   configure: change 50
    { 1, 0x0B04, 0x0508, 0x21, 5, 3600,  50, 0 },
    // haElectricalMeasurement.activePower  s16   configure: change 10
    { 1, 0x0B04, 0x050B, 0x29, 5, 3600,  10, 0 },
    // seMetering.currentSummationDelivered u48   payload("currentSummDelivered",5,HOUR,257)
    { 1, 0x0702, 0x0000, 0x25, 5, 3600, 257, 0 },
};
static_assert(kReportsPlugVIPE_1ep_count == std::size(kReportsPlugVIPE_1ep));

// Cluster-specific command ids on manuSpecificTuya (0xEF00).
namespace {
constexpr std::uint16_t kCmdMcuSyncTime = 0x24;
}  // namespace

bool fz_tuya_mcu_sync_time(const DecodedMessage& msg,
                             const FzConverter&,
                             const PreparedDefinition&,
                             RuntimeContext& ctx,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    if (msg.command_id != kCmdMcuSyncTime) return false;
    if (ctx.tuya_sync_time) {
        ctx.tuya_sync_time(ctx.device_index, msg.transaction_sequence);
    }
    return true;
}

extern const FzConverter kFzTuyaMcuSyncTime{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = kCmdMcuSyncTime,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_tuya_mcu_sync_time },
    .user_config       = nullptr,
};

// ── time_start ─────────────────────────────────────────────────────

namespace {
// z2m v26.125.0 definitions that pass tuyaBase({timeStart}): their fingerprint
// manufacturerNames (and the zigbeeModel of the two that match on one), one
// comment per definition. No name is in both lists, and z2m lists none of
// them in a definition without timeStart. Refresh on a z2m parity catch-up
// (`timeStart: "` in src/devices/*.ts).
constexpr const char* kTimeStart1970[] = {
    // engo EONE
    "_TZE204_djurk6p5",
    // engo EONE-230W (1970 since v26.125.0)
    "_TZE200_awnadkan", "_TZE204_ca3i8m8p",
    // engo EONE-BATB (1970 since v26.125.0)
    "_TZE200_gtouvmvl",
    // engo E40
    "_TZE204_glk6viwg", "_TZE204_lnxdk2ch",
    // essentials _TZE200_i48qyn9s
    "_TZE200_i48qyn9s",
    // giex QT06_1
    "_TZE200_sh1btabb",
    // giex QT06_2
    "_TZE200_7ytb3h8u", "_TZE200_a7sghmms", "_TZE204_7ytb3h8u", "_TZE204_a7sghmms",
    "_TZE284_7ytb3h8u",
    // lidl PSBZS A1
    "_TZE200_htnnfasr",
    // lidl 368308_2010
    "_TZE200_chyvmhay", "_TZE200_uiyqstza",
    // lincukoo SZT04
    "_TZE2841000000_4dosadbh", "_TZE2841000000_mpzuabwk", "_TZE2841000000_rs62zxk8",
    "_TZE284_4dosadbh", "_TZE284_mpzuabwk", "_TZE284_rs62zxk8",
    // lincukoo E02C-Z10T
    "_TZE204_hyt4iucb", "_TZE28C1000000_hyt4iucb",
    // moes ZHT-S03
    "_TZE204_zxkwaztm",
    // moes SFL02-Z-1
    "_TZE200_stvgmdjz", "_TZE200_ydkqbmpt", "_TZE200_z3u99qxt", "_TZE284_stvgmdjz",
    // moes SFL02-Z-2
    "_TZE200_hktk6hze", "_TZE200_tzyy0rtq", "_TZE200_uenof8jd",
    // moes SFL02-Z-3
    "_TZE200_rd8cdssd", "_TZE200_wv9ukqca", "_TZE200_zo0cfekv",
    // moes SFL02-Z-4
    "_TZE200_9dhenr94", "_TZE200_dq8bu0pt", "_TZE200_hmabvy81",
    // moes BHT-002
    "_TZE200_5toc8efa", "_TZE200_aoclfnxz", "_TZE200_u9bfwha0", "_TZE200_ye5jkfsb",
    "_TZE200_ztvwu4nk", "_TZE204_5toc8efa", "_TZE204_aoclfnxz", "_TZE204_u9bfwha0",
    "_TZE284_ye5jkfsb",
    // moes SH4-ZB
    "_TZE200_fhn3negr",
    // moes BRT-100-TRV
    "_TZE200_6y7kyjga", "_TZE200_b6wax7g0", "_TZE200_qsoecqlk",
    // moes ZHT-SR
    "_TZE204_lpedvtvr",
    // moes ZHT-PT01-M-MS
    "_TZE204_x9usygq1",
    // moes ZHT-S01
    "_TZE284_rlytpmij",
    // nedis ZBHTR20WT
    "_TZE200_ne4pikwm", "_TZE284_hcs66axl", "_TZE284_ne4pikwm",
    // neo NAS-WV03B
    "_TZE204_4fblxpma", "_TZE204_nnhwcvbk", "_TZE204_rzrrjkz2", "_TZE204_uab532m0",
    "_TZE204_z7a2jmyy", "_TZE284_4fblxpma", "_TZE284_nnhwcvbk", "_TZE284_rzrrjkz2",
    "_TZE284_uab532m0", "_TZE284_z7a2jmyy",
    // nous SZ-T04
    "_TZE200_c7emyjom", "_TZE200_eanjj2pa", "_TZE200_locansqn", "_TZE200_lve3dvpy",
    "_TZE200_qrztc3ev", "_TZE200_snloy4rw", "_TZE200_ydrdfkim", "_TZE284_locansqn",
    // nous E6
    "_TZE200_nnrfa68v", "_TZE200_wtikaxzs", "_TZE200_zppcgbdj", "_TZE284_wtikaxzs",
    "_TZE2841000000_s4ihi63r",
    // saswell SEA801-Zigbee/SEA802-Zigbee
    "_TYST11_KGbxAXL2", "_TYST11_c88teujp", "_TYST11_caj4jz0i", "_TYST11_yw7cahqs",
    "_TYST11_zuhszj9s", "_TZE200_0dvm9mva", "_TZE200_3yp57tby", "_TZE200_7p8ugv8d",
    "_TZE200_9gvruqf5", "_TZE200_9m4kmbfu", "_TZE200_azqp6ssj", "_TZE200_c88teujp",
    "_TZE200_exfrnlow", "_TZE200_gd4rvykv", "_TZE200_h4cgnbzg", "_TZE200_yw7cahqs",
    "_TZE200_zr9c0day", "_TZE200_zuhszj9s", "_TZE204_3yp57tby", "_TZE2841000000_3yp57tby",
    "_TZE284_0dvm9mva", "_TZE284_3yp57tby", "_TZE284_9m4kmbfu",
    // tech VNTH-T2_v1
    "_TZE204_r7brscr6",
    // tech VNTH-T2_v2
    "_TZE204_p1qrtljn",
    // tuya TS0601_temperature_humidity_sensor_2
    "_TZE200_9yapgbuv", "_TZE200_cirvgep4", "_TZE200_d7lpruvi", "_TZE200_upagmta9",
    "_TZE200_utkemkbs", "_TZE200_yjjdcqsq", "_TZE204_1wnh8bqp", "_TZE204_9yapgbuv",
    "_TZE204_cirvgep4", "_TZE204_d7lpruvi", "_TZE204_jygvp6fk", "_TZE204_ksz749x8",
    "_TZE204_upagmta9", "_TZE204_utkemkbs", "_TZE204_yjjdcqsq", "_TZE284_1wnh8bqp",
    "_TZE284_9yapgbuv", "_TZE284_d7lpruvi", "_TZE284_hdyjyqjm", "_TZE284_ksz749x8",
    "_TZE284_upagmta9", "_TZE284_utkemkbs", "_TZE284_yjjdcqsq",
    // tuya TS0601_temperature_humidity_sensor_3
    "_TZE200_s1xgth2u", "_TZE200_t3xd7l44", "_TZE284_kdqrazmy",
    // tuya ZTH05Z
    "_TZE200_vvmbj46n", "_TZE200_w6n8jeuu", "_TZE2841000000_qf5mzewi", "_TZE284_cwyqwqbf",
    "_TZE284_qf5mzewi", "_TZE284_vvmbj46n",
    // tuya AR331
    "_TZE284_noixx2uz",
    // tuya BHT-209-GCZB
    "_TZE284_4cgmagba",
    // tuya AR331Pro
    "_TZE284_nbv4tdaz",
    // tuya TO-6 W/B
    "_TZE200_rqhnxkqu",
    // tuya TO-WK-1W/B
    "_TZE284_3xnyj4ga",
    // tuya TO-WK-2W/B
    "_TZE284_exfilann",
    // tuya TO-DM-W/B
    "_TZE284_5yah8qx4",
    // tuya BAC-002-ALZB
    "_TZE200_dzuqwsyg", "_TZE204_dzuqwsyg",
    // tuya BAC-001
    "_TZE204_hpkusvom",
    // tuya TS0601_thermostat
    "_TZE200_2atgpdho", "_TZE200_4eeyebrt", "_TZE200_7fqkphoq", "_TZE200_8thwkzxl",
    "_TZE200_8whxpsiw", "_TZE200_9sfg7gm0", "_TZE200_ckud7u2l", "_TZE200_cpmgn2cf",
    "_TZE200_cwnjrr72", "_TZE200_do5qy8zo", "_TZE200_lpwgshtl", "_TZE200_pvvbommb",
    "_TZE200_qjp4ynvi", "_TZE200_rk1wojce", "_TZE200_rndg81sf", "_TZE200_rufdtfyv",
    "_TZE200_xby0s3ta", "_TZE200_ywdxldoj", "_TZE200_znlqjmih", "_TZE284_znlqjmih", "kud7u2l",
    // tuya TV02-Zigbee
    "_TZE200_7yoranx2", "_TZE200_e9ba97vf", "_TZE200_fsow0qsk", "_TZE200_hue3yfsn",
    "_TZE200_husqqvux", "_TZE200_k1tumq4t", "_TZE200_kds0pmmv", "_TZE200_lhzapfg9",
    "_TZE200_lllliz3p", "_TZE200_lnbfnyxd", "_TZE200_mudxchsu", "_TZE200_py4cm3he",
    "_TZE200_sur6q7ko", "_TZE200_wsbfwodu", "_TZE200_x9axofse",
    // tuya TS0601_thermostat_2
    "_TZE200_0hg58wyk",
    // tuya TS0601_thermostat_4
    "_TZE204_pcdmj88b", "_TZE284_pcdmj88b",
    // tuya THAH202001
    "_TZE204_m5r5nlxc",
    // tuya TS0601_thermostat_1
    "_TZE200_a4bpgplm", "_TZE200_bvrlmajk", "_TZE200_dv8abrrz", "_TZE200_z1tyspqw",
    // tuya TRV601
    "_TZE204_cvcu2p6e", "_TZE204_rtrmfadk",
    // tuya TRV602
    "_TZE200_9mjy74mp", "_TZE200_rtrmfadk", "_TZE204_9mjy74mp",
    // tuya TRV603-WZ
    "_TZE284_ymldrmzx",
    // tuya BOT-R15W
    "_TZE284_agcxaw3f",
    // tuya ZWT198/ZWT100-BH
    "_TZE200_viy9ihs7", "_TZE204_gops3slb", "_TZE204_lzriup1j", "_TZE204_oh8y8pv8",
    "_TZE204_xnbkhhdr", "_TZE204_zjhoqbrd", "_TZE284_gops3slb", "_TZE284_xnbkhhdr",
    "_TZE284_zjhoqbrd",
    // tuya TGM50-ZB
    "_TZE204_cvub6xbb", "_TZE204_mwomyz5n", "_TZE284_cvub6xbb", "_TZE28C1000000_cvub6xbb",
    // tuya M8Pro
    "_TZE284_atuj3i0w",
    // tuya JM-TRH-ZGB-V1
    "_TZE200_whkgqxse",
    // tuya TYBAC-006
    "_TZE204_mpbki2zm", "_TZE204_qujphad5",
    // tuya TS0601_floor_thermostat
    "_TZE200_edl8pz1k", "_TZE204_6a4vxfnv", "_TZE204_edl8pz1k",
    // tuya TS0601_thermostat_thermosphere
    "_TZE200_ha0vwoew",
    // tuya TS0601_GTZ10
    "_TZE200_eo6xhfbo", "_TZE200_pbo8cj0z",
    // tuya PO-BOCO-ELEC
    "_TZE204_3q3maeoo", "_TZE204_d6i25bwg",
    // tuya TR-M3Z
    "_TZE204_eekpf0ft", "_TZE284_eekpf0ft",
    // tuya _TZE204_3regm3h6
    "_TZE204_0hcjew5p", "_TZE204_3regm3h6", "_TZE204_6vwfjkcj", "_TZE204_ouy7vpm1",
    "_TZE284_3regm3h6",
    // tuya F3-Pro
    "_TZE284_7zazvlyn", "_TZE284_idn2htgu",
    // tuya TS0601_thermostat_14
    "_TZE204_vjpaih9f", "_TZE284_vjpaih9f",
    // tuya M9Pro
    "_TZE284_iwyqtclw",
    // tuya TS0601_smart_temperature_switch
    "_TZE284_roujjevx",
    // tuya L2-T-F-MF
    "_TZE284_4vbj3fxh",
    // tuya TZE284_aaeasoll
    "_TZE284_aaeasoll",
    // zemismart ZMS-206US-1
    "_TZE204_sa2ueffe", "_TZE204_zuepxzck", "_TZE284_lnyz4a6v",
    // zemismart ZMS-206EU-2
    "_TZE204_3ctwoaip", "_TZE284_3ctwoaip", "_TZE284_dmckrsxg", "_TZE28C1000000_dmckrsxg",
    // zemismart ZMS-206EU-3
    "_TZE204_iyki9kjp", "_TZE204_k7v0eqke", "_TZE284_e4pf6l87", "_TZE284_k7v0eqke",
    "_TZE28C1000000_e4pf6l87",
    // zemismart ZMS-206US-4
    "_TZE204_08qc13ct", "_TZE204_wwaeqnrf", "_TZE204_xibaabmu", "_TZE204_y4jqpry8",
    "_TZE284_wwaeqnrf", "_TZE284_xibaabmu", "_TZE284_y4jqpry8", "_TZE28C1000000_xibaabmu",
    "_TZE28C1000000_y4jqpry8", "_TZE28C1000000_pmbxyf97",
    // tuya TRV602Z (1970 since v26.125.0)
    "_TZE204_ltwbm23f", "_TZE204_qyr2m29i", "_TZE284_ltwbm23f",
    // zemismart ZMZ609-2
    "_TZE284_o409r73p", "_TZE28C1000000_o409r73p",
};
constexpr const char* kTimeStart2000[] = {
    // avatto ME168_AVATTO
    "_TZE200_4aijvczq", "_TZE200_cxakecfo", "_TZE200_r5ksy7qo", "_TZE200_ybsqljjg",
    // avatto TRV26
    "_TZE204_xdtnpp1a", "_TZE284_xdtnpp1a",
    // engo ECB62-ZB
    "_TZE200_oahqgdig", "_TZE200_zaabefnt",
    // evanell EZ200
    "_TZE200_dmfguuli", "_TZE200_rxypyjkw",
    // futurehome TS0601_futurehome_thermostat
    "_TZE200_4hbx5cvx", "_TZE200_e5hpkc6d", "_TZE204_e5hpkc6d",
    // immax 07703L
    "_TZE200_wlosfena", "losfena",
    // mazda TR-M2Z
    "_TZE204_k6rdmisz", "_TZE284_k6rdmisz",
    // moes ZTRV-S01
    "_TZE200_ivdc0kwl",
    // namron 4512752/4512753
    "_TZE204_p3lqqy2r",
    // neo NAS-WV03B2
    "_TZE204_a9ojznj8", "_TZE284_a9ojznj8",
    // rtx ZVG1
    "_TZE200_2wg5qrjy", "_TZE200_81isopgh", "_TZE200_akjefhj5", "_TZE204_qtnjuoae",
    "_TZE284_qtnjuoae", "_TZE284_xuflgcnz",
    // tuya BAB-1413_Pro
    "_TZE204_g2ki0ejr",
    // tuya PO-THCO-EAU
    "_TZE200_tbgecldg", "_TZE204_tbgecldg", "_TZE284_tbgecldg",
    // tuya TS0601_thermostat_3
    "_TZE200_4utwoz2", "_TZE200_4utwozi2", "_TZE200_6rdj8dzm", "_TZE200_9xfjixap",
    "_TZE200_bvu2wnxz", "_TZE200_d3z1ukqw", "_TZE200_jkfbph7l", "_TZE200_ow09xlxm",
    "_TZE200_rv6iuyxb", "_TZE200_rxntag7i", "_TZE200_rxq4iti9", "_TZE200_suxywabt",
    "_TZE200_yqgbrdyo", "_TZE204_o3x45p96", "_TZE204_ogx8u5z6", "_TZE284_c6wv4xyo",
    "_TZE284_o3x45p96", "_TZE284_ogx8u5z6", "_TZE284_p3dbf6qs", "_TZE284_rv6iuyxb",
    // tuya TS0601_thermostat_5
    "_TZE200_hvaxb2tc", "_TZE200_p3dbf6qs",
    // tuya HT-08
    "_TYST11_wv90ladg", "_TZE200_wv90ladg",
    // tuya HT-10
    "_TYST11_2dpplnsn", "_TZE200_2dpplnsn",
    // tuya ZHT-002
    "_TZE204_xalsoe3m",
    // tuya HY08WE
    "_TZE200_znzs7yaw",
    // tuya ZWT07
    "_TZE200_g9a3awaj",
    // tuya X5H-GB-B
    "_TZE200_2ekuz3dz",
    // tuya TE-1Z
    "_TZE284_khah2lkr",
    // tuya PRO-900Z
    "_TZE204_tagezcph",
    // tuya AE-940K
    "_TZE200_wem3gxyx",
    // tuya AE-720K
    "_TZE284_mul9abs3",
    // woox R7067
    "_TZE200_wnvhlcgl",
};

bool listed(std::span<const char* const> names, const char* key) {
    for (const char* n : names) {
        if (std::strcmp(n, key) == 0) return true;
    }
    return false;
}
}  // namespace

std::uint8_t time_start(const PreparedDefinition& def,
                        const char* manufacturer_name,
                        const char* model_id) {
    if (def.tuya_time_start) return def.tuya_time_start;
    const char* const keys[] = {manufacturer_name, model_id};
    for (const char* key : keys) {
        if (!key) continue;
        if (listed(kTimeStart1970, key)) return 1;
        if (listed(kTimeStart2000, key)) return 2;
    }
    return 0;
}

namespace {
// Fingerprints of every z2m definition whose tuyaBase({...}) sets
// `forceTimeUpdates: true`: 65 definitions in 14 files of
// zigbee-herdsman-converters v26.139.0 src/devices/ (63 with the flag in
// their own tuyaBase, tuya.ts alone has 32; giex.ts spreads one template
// carrying it into its two). Hand-maintained like the rest of this file: no
// generator feeds it.
// Names are the definition's fingerprint manufacturerNames and whiteLabel
// fingerprints, all `_T...`. The bare zigbeeModel names the script below also
// prints (neo `0yu2xgi`, `1blo2bj`, `lrfgpny`, `q76rtoa9`, `TS0049`) are left
// out: a modelID key would also flag the unflagged definitions that share the
// modelID (TS0049 has three), and those names never match a manufacturerName.
// The one exception is tuya `kud7u2l` (TS0601_thermostat, tuya.ts:11502): no
// other definition has that modelID, so a device that reports it (the old
// `_TYST11_ckud7u2l` firmware) is this definition whatever its manufacturerName
// and z2m pushes its clock hourly (Task 42). Re-collect at the next parity round with (from
// z2m's src/devices; the output has one line per definition):
//
//   node -e '
//   const fs = require("fs");
//   for (const f of fs.readdirSync(".").filter((f) => f.endsWith(".ts")))
//     for (const b of fs.readFileSync(f, "utf8").split(/^    \{$/m)) {
//       // giex.ts keeps the flag in a template its two defs spread
//       if (!/forceTimeUpdates: true|\.\.\.exportTemplates\.giex/.test(b)) continue;
//       const re = /tuya\.fingerprint\("[^"]+", \[([^\]]*)\]|zigbeeModel: \[([^\]]*)\]|manufacturerName: ("[^"]+")|tuya\.whitelabel\([^[]*\[([^\]]*)\]/g;
//       const names = [...b.matchAll(re)].flatMap((m) => m.slice(1).filter(Boolean).join(",").match(/"[^"]+"/g));
//       if (names.length) console.log(f, /model: "([^"]+)"/.exec(b)[1], [...new Set(names)].sort().join(" "));
//     }'
//
// Cross-check: `grep -c 'forceTimeUpdates: true' *.ts` totals 64 (63
// definitions + the giex template). 41 of the 65 set a timeStart; the other
// 24 are listed too, but z2m pushes nothing while timeStart is "off".
constexpr const char* kForceTimeUpdates[] = {
    // avatto TRV26
    "_TZE204_xdtnpp1a", "_TZE284_xdtnpp1a",
    // avatto 1443ZK
    "_TZE284_16m4bgsv",
    // avatto TRV60_thermostat
    "_TZE284_ty5neqqo",
    // avatto ZWT100
    "_TZE204_aaeaifez", "_TZE284_aaeaifez", "_TZE28C1000000_aaeaifez",
    // avatto ZSD20
    "_TZE284_uqzwwjas", "_TZE284_zeeqkb0p",
    // avatto ZOT60
    "_TZ3218_fv20refe", "_TZ3218_o1slgs0r", "_TZ3218_pfnjjx6a",
    // engo EONE
    "_TZE204_djurk6p5",
    // engo E40
    "_TZE204_glk6viwg", "_TZE204_lnxdk2ch",
    // fantem ZB006-X
    "_TZ3210_ebbfkvoy", "_TZ3210_lfbz816s",
    // giex QT06_1
    "_TZE200_sh1btabb",
    // giex QT06_2
    "_TZE200_7ytb3h8u", "_TZE200_a7sghmms", "_TZE204_7ytb3h8u", "_TZE204_a7sghmms",
    "_TZE284_7ytb3h8u",
    // gluon ST001
    "_TZE200_d2nady2a", "_TZE204_d2nady2a",
    // lidl PSBZS
    "_TZE200_htnnfasr",
    // lidl 368308_2010
    "_TZE200_chyvmhay", "_TZE200_uiyqstza",
    // lincukoo SZT04
    "_TZE2841000000_4dosadbh", "_TZE2841000000_mpzuabwk", "_TZE2841000000_rs62zxk8",
    "_TZE284_4dosadbh", "_TZE284_mpzuabwk", "_TZE284_rs62zxk8",
    // lincukoo E02C-Z10T
    "_TZE204_hyt4iucb", "_TZE28C1000000_hyt4iucb",
    // moes BHT-002
    "_TZE200_5toc8efa", "_TZE200_aoclfnxz", "_TZE200_u9bfwha0", "_TZE200_ye5jkfsb",
    "_TZE200_ztvwu4nk", "_TZE204_5toc8efa", "_TZE204_aoclfnxz", "_TZE204_u9bfwha0",
    "_TZE284_ye5jkfsb",
    // moes ZTS-EU_1gang
    "_TZE200_amp6tsvy", "_TZE200_tviaymwx",
    // moes ZTS-EU_2gang
    "_TZE200_g1ib5ldv",
    // moes ZTS-EU_3gang
    "_TZE200_tz32mtza",
    // moes ZTS-EU_4gang
    "_TZE200_1ozguk6x",
    // moes SH4-ZB
    "_TZE200_fhn3negr",
    // moes BRT-100-TRV
    "_TZE200_6y7kyjga", "_TZE200_b6wax7g0", "_TZE200_qsoecqlk",
    // moes ZTS-EUR-C
    "_TZE200_127x7wnl", "_TZE200_nhyj64w2", "_TZE204_5slehgeo", "_TZE284_5slehgeo",
    // moes ZHT-S01
    "_TZE284_rlytpmij",
    // neo NAS-AB02B0
    "_TZE200_d0yu2xgi",
    // neo NAS-AB02B2
    "_TZE200_t1blo2bj", "_TZE204_q76rtoa9", "_TZE204_t1blo2bj",
    // nous SZ-T04
    "_TZE200_c7emyjom", "_TZE200_eanjj2pa", "_TZE200_locansqn", "_TZE200_lve3dvpy",
    "_TZE200_qrztc3ev", "_TZE200_snloy4rw", "_TZE200_ydrdfkim", "_TZE284_locansqn",
    // nous E6
    "_TZE200_nnrfa68v", "_TZE200_wtikaxzs", "_TZE200_zppcgbdj", "_TZE2841000000_s4ihi63r",
    "_TZE284_wtikaxzs",
    // rtx ZVG1
    "_TZE200_2wg5qrjy", "_TZE200_81isopgh", "_TZE200_akjefhj5", "_TZE204_qtnjuoae",
    "_TZE284_qtnjuoae", "_TZE284_xuflgcnz",
    // tech VNTH-T2_v1
    "_TZE204_r7brscr6",
    // tech VNTH-T2_v2
    "_TZE204_p1qrtljn",
    // tuya TS0601_temperature_humidity_sensor_3
    "_TZE200_s1xgth2u", "_TZE200_t3xd7l44", "_TZE284_kdqrazmy",
    // tuya TS0601_temperature_humidity_sensor_4
    "_TZE284_9ern5sfh",
    // tuya ZB-DG03
    "_TZE204_v6iczj35",
    // tuya BHT-209-GCZB
    "_TZE284_4cgmagba",
    // tuya BAC-002-ALZB
    "_TZE200_dzuqwsyg", "_TZE204_dzuqwsyg",
    // tuya BAC-001
    "_TZE204_hpkusvom",
    // tuya TS0601_human_presence
    "_TZE204_debczeci", "_TZE284_1lvln0x6", "_TZE284_debczeci",
    // tuya TS0601_thermostat
    "_TZE200_2atgpdho", "_TZE200_4eeyebrt", "_TZE200_7fqkphoq", "_TZE200_8thwkzxl",
    "_TZE200_8whxpsiw", "_TZE200_9sfg7gm0", "_TZE200_ckud7u2l", "_TZE200_cpmgn2cf",
    "_TZE200_cwnjrr72", "_TZE200_do5qy8zo", "_TZE200_lpwgshtl", "_TZE200_pvvbommb",
    "_TZE200_qjp4ynvi", "_TZE200_rk1wojce", "_TZE200_rndg81sf", "_TZE200_rufdtfyv",
    "_TZE200_xby0s3ta", "_TZE200_ywdxldoj", "_TZE200_znlqjmih", "_TZE284_znlqjmih", "kud7u2l",
    // tuya TV02-Zigbee
    "_TZE200_7yoranx2", "_TZE200_e9ba97vf", "_TZE200_fsow0qsk", "_TZE200_hue3yfsn",
    "_TZE200_husqqvux", "_TZE200_k1tumq4t", "_TZE200_kds0pmmv", "_TZE200_lhzapfg9",
    "_TZE200_lllliz3p", "_TZE200_lnbfnyxd", "_TZE200_mudxchsu", "_TZE200_py4cm3he",
    "_TZE200_sur6q7ko", "_TZE200_wsbfwodu", "_TZE200_x9axofse",
    // tuya TS0601_thermostat_2
    "_TZE200_0hg58wyk",
    // tuya TS0601_thermostat_4
    "_TZE204_pcdmj88b", "_TZE284_pcdmj88b",
    // tuya THAH202001
    "_TZE204_m5r5nlxc",
    // tuya TS0601_thermostat_1
    "_TZE200_a4bpgplm", "_TZE200_bvrlmajk", "_TZE200_dv8abrrz", "_TZE200_z1tyspqw",
    // tuya TRV601
    "_TZE204_cvcu2p6e", "_TZE204_rtrmfadk",
    // tuya TRV602
    "_TZE200_9mjy74mp", "_TZE200_rtrmfadk", "_TZE204_9mjy74mp",
    // tuya TRV603-WZ
    "_TZE284_ymldrmzx",
    // tuya TS0601_smoke_co
    "_TZE2841000000_6ycgarab", "_TZE284_6ycgarab", "_TZE284_aoah6bv8",
    // tuya 119710
    "_TZE284_xr5yfele",
    // tuya YSR-MINI-Z
    "_TZ3000_g9g2xnch", "_TZ3000_pcqjmcud",
    // tuya JM-TRH-ZGB-V1
    "_TZE200_whkgqxse",
    // tuya KCTW1Z
    "_TZ3000_itnrsufe",
    // tuya TS0601_human_presence_sensor
    "_TZE200_0u3bj3rc", "_TZE200_mx6u6l4y", "_TZE200_v6ossqfy",
    // tuya TYBAC-006
    "_TZE204_mpbki2zm", "_TZE204_qujphad5",
    // tuya TS0601_GTZ10
    "_TZE200_eo6xhfbo", "_TZE200_pbo8cj0z",
    // tuya ME201WZ
    "_TZE2841000000_7uqwvoua", "_TZE2841000000_kyyu8rbj", "_TZE284_kyyu8rbj", "_TZE284_mxujdmxo",
    // tuya TLC2206
    "_TZE200_lvkk0hdg",
    // tuya 872WZ
    "_TZE204_7yyuo8sr",
    // tuya TS0601_thermostat_6
    "_TZE284_cgr0rhza",
    // tuya 07P4
    "_TZE284_0or4eirj",
    // tuya F3-Pro
    "_TZE284_7zazvlyn", "_TZE284_idn2htgu",
    // tuya TS0601_thermostat_14
    "_TZE204_vjpaih9f", "_TZE284_vjpaih9f",
    // zemismart ZMZ609-2
    "_TZE284_o409r73p", "_TZE28C1000000_o409r73p",
};
}  // namespace

bool force_time_updates(const PreparedDefinition& /*def*/,
                        const char* manufacturer_name,
                        const char* model_id) {
    const char* const keys[] = {manufacturer_name, model_id};
    for (const char* key : keys) {
        if (key && listed(kForceTimeUpdates, key)) return true;
    }
    return false;
}

// ── fz_tuya_datapoints ─────────────────────────────────────────────

namespace {

bool emit_from_entry(const TuyaDpMapEntry& e,
                      const Value& raw,
                      RuntimeContext& ctx,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // A multi-key expander replaces the per-type emit entirely: the datapoints
    // that need one pack several values into a single payload, so there is no
    // single `out_key` for the built-in path to fill. See TuyaDpExpandFn.
    if (e.expand) return e.expand(e, raw, ctx, out);

    switch (e.type) {
        case TuyaDpType::Enum: {
            if (!e.enum_table || e.enum_count == 0) {
                out.put(e.out_key, raw);
                return true;
            }
            if (raw.type != ValueType::Uint) return false;
            // Enum→bool fan-out: emit Bool true when the raw enum value is
            // listed in the table (the "alarm" set), false otherwise. Lets a
            // state enum DP feed a boolean alarm key alongside its string row.
            if (e.flags & kTuyaDpFlagEnumBool) {
                bool hit = false;
                for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                    if (e.enum_table[j].value == raw.u) { hit = true; break; }
                }
                if (e.flags & kTuyaDpFlagInvertBool) hit = !hit;
                Value v{}; v.type = ValueType::Bool; v.b = hit;
                out.put(e.out_key, v);
                return true;
            }
            for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                if (e.enum_table[j].value == raw.u) {
                    Value v{}; v.type = ValueType::StringRef;
                    v.str = e.enum_table[j].label;
                    out.put(e.out_key, v);
                    return true;
                }
            }
            if ((e.flags & kTuyaDpFlagLookupFallback) && e.enum_table && e.enum_count) {   // z2m lookup(..., fallback): the last row's word
                Value v{}; v.type = ValueType::StringRef;
                v.str = e.enum_table[e.enum_count - 1].label;
                out.put(e.out_key, v);
                return true;
            }
            return false;  // unmapped enum value
        }
        case TuyaDpType::Numeric: {
            if (raw.type != ValueType::Int) return false;
            std::int64_t v_int = raw.i;
            if ((e.flags & kTuyaDpFlagNumericLookup) && e.enum_table) {
                for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                    if (static_cast<std::int64_t>(e.enum_table[j].value) == v_int) {
                        Value v{}; v.type = ValueType::StringRef;
                        v.str = e.enum_table[j].label;
                        out.put(e.out_key, v);
                        return true;
                    }
                }
                if ((e.flags & kTuyaDpFlagLookupFallback) && e.enum_table && e.enum_count) {
                    Value v{}; v.type = ValueType::StringRef;
                    v.str = e.enum_table[e.enum_count - 1].label;
                    out.put(e.out_key, v);
                    return true;
                }
                return false;  // unmapped number, as upstream
            }
            if ((e.flags & kTuyaDpFlagSigned8) && v_int >= 128) v_int -= 256;
            if (e.flags & kTuyaDpFlagSigned16) v_int = static_cast<std::int16_t>(v_int & 0xFFFF);
            if (e.flags & kTuyaDpFlagInvertPosition) {
                // F30 (FINDINGS.md): clamp to [0,100] — a malformed cover
                // position must not surface as a negative/garbage percent.
                if (v_int < 0)   v_int = 0;
                if (v_int > 100) v_int = 100;
                v_int = 100 - v_int;
            }
            // Float divisor takes precedence (e.g. ZVG1 fl-oz → L
            // via /33.814). Default 0.0 falls through to int path.
            if (e.divisor_f != 0.0f) {
                Value v{}; v.type = ValueType::Float;
                v.f = static_cast<float>(v_int) / e.divisor_f;
                out.put(e.out_key, v);
                return true;
            }
            const std::int32_t d = e.divisor == 0 ? 1 : e.divisor;
            if (d == 1) {
                Value v{}; v.type = ValueType::Int; v.i = v_int;
                out.put(e.out_key, v);
            } else if (d < 0) {
                Value v{}; v.type = ValueType::Int;
                v.i = v_int * static_cast<std::int64_t>(-d);
                out.put(e.out_key, v);
            } else {
                Value v{}; v.type = ValueType::Float;
                v.f = static_cast<float>(v_int) / static_cast<float>(d);
                out.put(e.out_key, v);
            }
            return true;
        }
        case TuyaDpType::Bool: {
            // Accept a truthy 1-byte payload whatever the device wire-typed it
            // as, not only DP type Bool. Tuya firmwares are inconsistent here:
            // the same logical on/off datapoint ships as BOOL on one batch and
            // ENUM (or a 4-byte VALUE) on another, and `decode_tuya_dp` maps
            // those to Uint / Int rather than Bool. The old strict check
            // dropped every such report on the floor — silently, since an
            // abstaining converter is indistinguishable from "nothing to say".
            //
            // z2m hit the same wall and fixed it upstream in v26.100.0 by
            // switching `alarm_switch` on TRV601 / TRV602 / TS0601_thermostat_1
            // from `valueConverter.onOff` (a strict {ON:true,OFF:false} lookup)
            // to `valueConverter.onOffNotStrict` (`v ? "ON" : "OFF"`). Nine
            // embedded-zhc definitions cover those three models.
            //
            // This also makes the `kTuyaDpFlagBoolEnum` contract true for the
            // first time: its documented purpose is to decode "regardless of
            // the device wire-typing it bool or enum", but the strict check
            // above returned before the flag was ever consulted.
            bool b;
            switch (raw.type) {
                case ValueType::Bool: b = raw.b;      break;
                case ValueType::Uint: b = raw.u != 0; break;
                case ValueType::Int:  b = raw.i != 0; break;
                default: return false;
            }
            if (e.flags & kTuyaDpFlagInvertBool) b = !b;
            // Bool→string fan-out (z2m lookup over a boolean DP): match the
            // boolean (keyed 0/1) against the enum table and emit StringRef.
            if ((e.flags & kTuyaDpFlagBoolEnum) && e.enum_table &&
                e.enum_count != 0) {
                const std::uint64_t key = b ? 1u : 0u;
                for (std::uint8_t j = 0; j < e.enum_count; ++j) {
                    if (e.enum_table[j].value == key) {
                        Value v{}; v.type = ValueType::StringRef;
                        v.str = e.enum_table[j].label;
                        out.put(e.out_key, v);
                        return true;
                    }
                }
                return false;  // unmapped boolean — abstain
            }
            Value v{}; v.type = ValueType::Bool; v.b = b;
            out.put(e.out_key, v);
            return true;
        }
        default:
            // Saswell day schedule (DP 123..129): [mode:1] + 4 × [minutes BE,
            // temp×10 BE]. Same "HH:MM/T.t" string as the other schedule
            // codecs; the tz side turns it back into the DP 109 frame. A day
            // with fewer than four periods is stored padded with its last
            // one, so trailing repeats are printed once: the text then passes
            // the encoder's strictly-ascending check and the encoder pads it
            // back, keeping a decode → encode round trip byte-identical (the
            // temperature is printed from the integer tenths).
            if (e.flags & kTuyaDpFlagSaswellSchedule) {
                if (raw.type != ValueType::BytesRef || raw.bytes.size() < 17) {
                    return false;  // wrong shape — abstain, no partial emit
                }
                const auto* b = raw.bytes.data() + 1;   // skip the mode byte
                int periods = 4;
                while (periods > 1 &&
                       std::memcmp(b + (periods - 1) * 4, b + (periods - 2) * 4, 4) == 0) {
                    --periods;
                }
                char tmp[96];                           // 43 canonical; garbage widens
                int off = 0;
                for (int prd = 0; prd < periods; ++prd) {
                    const unsigned mins = (static_cast<unsigned>(b[prd * 4]) << 8) | b[prd * 4 + 1];
                    const unsigned t10  = (static_cast<unsigned>(b[prd * 4 + 2]) << 8) | b[prd * 4 + 3];
                    const int n = std::snprintf(tmp + off,
                        sizeof(tmp) - static_cast<std::size_t>(off),
                        prd == 0 ? "%02u:%02u/%u.%u" : " %02u:%02u/%u.%u",
                        mins / 60, mins % 60, t10 / 10, t10 % 10);
                    if (n <= 0 || static_cast<std::size_t>(off + n) >= sizeof(tmp)) {
                        return false;
                    }
                    off += n;
                }
                const char* s = ctx.alloc_str(tmp, static_cast<std::size_t>(off));
                if (!s) return false;
                Value v{}; v.type = ValueType::StringRef; v.str = s;
                out.put(e.out_key, v);
                return true;
            }
            // Schedule day, the OLD layout, 4 × [h, m, t*2]: since Task 24 no registered definition carries the
            // flag (z2m's day codecs are the dp::schedule_* rows of raw_write.hpp); kept for the maps of
            // tests/test_tuya_datapoints.cpp. Some devices reuse the same DP
            // for schedule frames and a short non-schedule value (e.g. TRV26
            // DP17 carries either open_window_time or schedule_monday). Use
            // content shape to disambiguate: a schedule-day entry MUST see a
            // 12+ byte BytesRef payload, otherwise it has to abstain so the
            // sibling non-schedule entry on the same DP can claim the value.
            if (e.flags & kTuyaDpFlagScheduleDay) {
                if (raw.type != ValueType::BytesRef ||
                    raw.bytes.size() < 12) {
                    return false;
                }
                // Per-dispatch arena: a 4-period TRV schedule arriving
                // as four back-to-back DP frames previously overwrote
                // earlier slots in a 4-entry static ring. Per-dispatch
                // lifetime is the right shape — the StringRef only
                // needs to outlive the DispatchResult merge.
                char tmp[64];
                const auto* b = raw.bytes.data();
                const int n = std::snprintf(tmp, sizeof(tmp),
                    "%02u:%02u/%.1f %02u:%02u/%.1f "
                    "%02u:%02u/%.1f %02u:%02u/%.1f",
                    b[0], b[1], b[2] / 2.0,
                    b[3], b[4], b[5] / 2.0,
                    b[6], b[7], b[8] / 2.0,
                    b[9], b[10], b[11] / 2.0);
                if (n <= 0) return false;
                const std::size_t slen =
                    static_cast<std::size_t>(n) >= sizeof(tmp)
                        ? sizeof(tmp) - 1
                        : static_cast<std::size_t>(n);
                const char* s = ctx.alloc_str(tmp, slen);
                if (!s) return false;
                Value v{}; v.type = ValueType::StringRef; v.str = s;
                out.put(e.out_key, v);
                return true;
            }
            out.put(e.out_key, raw);
            return true;
    }
}

}  // namespace

bool fz_tuya_datapoints(std::span<const TuyaDpRecord> dps,
                         const DecodedMessage&,
                         const FzConverter& self,
                         const PreparedDefinition&,
                         RuntimeContext& ctx,
                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* map = static_cast<const TuyaDatapointMap*>(self.user_config);
    if (!map || !map->entries || map->count == 0) return false;

    bool emitted = false;
    for (const auto& rec : dps) {
        Value val{};
        bool decoded = false;
        // Multiple entries may share a dp_id (intentional fan-out, e.g.
        // TRV60 DP36 = frost_protection + scale_protection, or content-
        // disjoint pairs like TRV26 DP17 = open_window_time + schedule_monday).
        // Decode the wire payload once, then fire every matching entry —
        // emit_from_entry will return false for entries whose decoder
        // doesn't match the payload shape so they abstain.
        for (std::uint8_t i = 0; i < map->count; ++i) {
            const auto& entry = map->entries[i];
            if (entry.dp_id != rec.dp_id) continue;
            if (!decoded) {
                if (!decode_tuya_dp(rec, val)) break;  // malformed — skip DP
                decoded = true;
            }
            if (emit_from_entry(entry, val, ctx, out)) emitted = true;
        }
    }
    return emitted;
}

extern const FzConverter kFzTuyaDatapoints{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = fz_tuya_datapoints },
    .user_config       = nullptr,
};

bool definition_decodes_dp(const PreparedDefinition& def, std::uint8_t dp_id) {
    for (std::uint8_t i = 0; i < def.from_zigbee_count; ++i) {
        const FzConverter* c = def.from_zigbee[i];
        if (!c || c->family != FrameFamily::TuyaDp || c->fn.tuya_fn != &fz_tuya_datapoints) continue;
        const auto* map = static_cast<const TuyaDatapointMap*>(c->user_config);
        if (!map || !map->entries) continue;
        for (std::uint8_t j = 0; j < map->count; ++j) {
            if (map->entries[j].dp_id == dp_id) return true;
        }
    }
    return false;
}

// ── Non-DP Tuya attribute converters ───────────────────────────────

namespace {

struct EnumAttrConfig {
    std::uint16_t        attr_id;
    const char*          out_key;
    const TuyaEnumEntry* table;
    std::uint8_t         count;
};

bool decode_enum_attr(const DecodedMessage& msg,
                      const EnumAttrConfig& cfg,
                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // Match foundation.cpp's `format_decimal_key` shape exactly — if
    // the parser ever changes how it stringifies unknown attr ids,
    // both sites move together. 5 digits + NUL fits a u16 worst case.
    char buf[8];
    const int n = std::snprintf(buf, sizeof(buf), "%u",
                                  static_cast<unsigned>(cfg.attr_id));
    if (n <= 0 || static_cast<std::size_t>(n) >= sizeof(buf)) return false;

    const Value* found = msg.payload.find(buf);
    if (!found) return false;

    std::uint64_t raw;
    if (found->type == ValueType::Uint)     raw = found->u;
    else if (found->type == ValueType::Int) raw = static_cast<std::uint64_t>(found->i);
    else return false;

    for (std::uint8_t i = 0; i < cfg.count; ++i) {
        if (cfg.table[i].value == raw) {
            Value o{}; o.type = ValueType::StringRef;
            o.str = cfg.table[i].label;
            out.put(cfg.out_key, o);
            return true;
        }
    }
    return false;
}

// z2m tuyaFz.power_on_behavior_1 (genOnOff 0x8002 moesStartUpOnOff).
// There is no "toggle" on this attribute.
static constexpr const auto& kPowerOnBehaviorTable = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;
constexpr EnumAttrConfig kPowerOnBehaviorCfg{
    0x8002, "power_on_behavior", kPowerOnBehaviorTable, 3,
};

// z2m tuyaFz.indicator_mode (genOnOff 0x8001 tuyaBacklightMode).
constexpr TuyaEnumEntry kIndicatorModeTable[] = {
    {0, "off"}, {1, "off/on"}, {2, "on/off"}, {3, "on"},
};
constexpr EnumAttrConfig kIndicatorModeCfg{
    0x8001, "indicator_mode", kIndicatorModeTable, 4,
};

// z2m tuyaFz.backlight_mode_off_normal_inverted — same attr 0x8001 as
// indicator_mode, other labels; a def wires one or the other.
static constexpr const auto& kBacklightModeTable = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d;
constexpr EnumAttrConfig kBacklightModeCfg{
    0x8001, "backlight_mode", kBacklightModeTable, 3,
};

constexpr TuyaEnumEntry kOperationModeTable[] = {
    {0, "command"}, {1, "event"},
};
constexpr EnumAttrConfig kOperationModeCfg{
    0x8004, "operation_mode", kOperationModeTable, 2,
};

}  // namespace

bool fz_tuya_power_on_behavior(const DecodedMessage& msg,
                                 const FzConverter&,
                                 const PreparedDefinition&,
                                 RuntimeContext&,
                                 FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_enum_attr(msg, kPowerOnBehaviorCfg, out);
}

bool fz_tuya_indicator_mode(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_enum_attr(msg, kIndicatorModeCfg, out);
}

bool fz_tuya_backlight_mode(const DecodedMessage& msg,
                             const FzConverter&,
                             const PreparedDefinition&,
                             RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_enum_attr(msg, kBacklightModeCfg, out);
}

bool fz_tuya_operation_mode(const DecodedMessage& msg,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    return decode_enum_attr(msg, kOperationModeCfg, out);
}

// ── Unified Tuya action converter ──────────────────────────────────────
//
// One decode path covering every cmd a Tuya scene switch, button remote
// or bound controller can send on cluster genOnOff:
//
//   cmd 0x00 / 0x01 / 0x02 — off / on / toggle (bound-controller frames)
//   cmd 0xFD `tuyaAction`  — byte 0/1/2 → single / double / hold
//   cmd 0xFC `tuyaAction2` — byte 0/1   → rotate_right / rotate_left
//
// MUTUALLY EXCLUSIVE with `fz_tuya_switch_scene` (which also matches
// cmd 0xFD on genOnOff). Pick one or the other per device, never both.
//
// Output format is selected by `TuyaActionConfig::prefix_with_endpoint`,
// stored in `FzConverter::user_config`:
//
//   flat   — emit `"single"`, `"off"`, `"rotate_right"`, … (no prefix)
//   per-ep — emit `"1_single"`, `"2_off"`, `"3_rotate_right"`, …
//
// Two pre-baked converter symbols are exported (`kFzTuyaActionFlat`,
// `kFzTuyaActionPerEp`). Three legacy symbols
// (`kFzTuyaOnOffAction`, `kFzTuyaMultiAction`, `kFzTuyaButtonAction`)
// are kept as separate FzConverter objects pointing at the same
// underlying function with the historically-correct config so existing
// auto-generated device files compile unchanged.

namespace {

enum class ActKind : std::uint8_t {
    Off = 0, On, Toggle, Single, Double, Hold, RotateRight, RotateLeft,
    Count
};

constexpr const char* const kBareLabels[
    static_cast<std::size_t>(ActKind::Count)] = {
    "off", "on", "toggle", "single", "double", "hold",
    "rotate_right", "rotate_left",
};

// Indexed by [src_endpoint - 1][ActKind]. 8 endpoints × 8 kinds.
// Static rodata, ~512 B; the strings outlive any FixedPayload that
// borrows them via Value::StringRef.
constexpr const char* const kEpLabels[8][
    static_cast<std::size_t>(ActKind::Count)] = {
    {"1_off","1_on","1_toggle","1_single","1_double","1_hold","1_rotate_right","1_rotate_left"},
    {"2_off","2_on","2_toggle","2_single","2_double","2_hold","2_rotate_right","2_rotate_left"},
    {"3_off","3_on","3_toggle","3_single","3_double","3_hold","3_rotate_right","3_rotate_left"},
    {"4_off","4_on","4_toggle","4_single","4_double","4_hold","4_rotate_right","4_rotate_left"},
    {"5_off","5_on","5_toggle","5_single","5_double","5_hold","5_rotate_right","5_rotate_left"},
    {"6_off","6_on","6_toggle","6_single","6_double","6_hold","6_rotate_right","6_rotate_left"},
    {"7_off","7_on","7_toggle","7_single","7_double","7_hold","7_rotate_right","7_rotate_left"},
    {"8_off","8_on","8_toggle","8_single","8_double","8_hold","8_rotate_right","8_rotate_left"},
};

struct TuyaActionConfig {
    bool prefix_with_endpoint;
};

constexpr TuyaActionConfig kCfgActFlat  { /*prefix=*/false };
constexpr TuyaActionConfig kCfgActPerEp { /*prefix=*/true  };

// ── Retransmit dedup ──────────────────────────────────────────────
//
// Tuya scene-switch buttons retransmit each press 2-3× with the SAME
// transaction-sequence byte. Without dedup, rules fire 2-3× per press.
// z2m v26.139.0 drops them with `utils.hasAlreadyProcessedMessage`: the last
// five TSNs per device + endpoint, each for 10 s after it is first seen
// (a duplicate does not re-arm it). The library's already_processed()
// (zhc/runtime/store.hpp) is that filter, per device (DeviceRuntimeState).
// Devices without a backing store (host fixtures with no RuntimeStore wired)
// skip dedup and surface every frame. device_index 0 is a real device
// (the hub gives it to the first device it hears after boot) and dedups
// like any other.
bool is_action_retransmit(RuntimeContext& ctx, std::uint8_t endpoint, std::uint8_t tsn, std::uint32_t now_ms) {
    DeviceRuntimeState* st = ctx.device_state();
    return st && already_processed(*st, endpoint, tsn, now_ms);
}

}  // namespace

// Test-only: per-device state lives on DeviceRuntimeState which the
// test harness already resets between cases — this hook stays as a
// no-op so existing test_ts0044.cpp forward declarations keep
// compiling. Once those tests are updated to call DeviceRuntimeState
// reset directly, this can be removed.
void reset_action_dedup_cache_for_test() {}

namespace {
// The definition lists the generic converter for genOnOff command `cmd` (0x00 off, 0x01 on, 0x02 toggle).
bool lists_generic_onoff_command(const PreparedDefinition& def, std::uint8_t cmd) {
    const FzConverter* want = cmd == 0x00 ? &::zhc::generic::kFzCommandOff
                            : cmd == 0x01 ? &::zhc::generic::kFzCommandOn
                                          : &::zhc::generic::kFzCommandToggle;
    for (std::size_t i = 0; i < def.from_zigbee_count; ++i)
        if (def.from_zigbee[i] == want) return true;
    return false;
}
}  // namespace

bool fz_tuya_action(const DecodedMessage& msg, const FzConverter& self,
                     const PreparedDefinition& def,
                     RuntimeContext& ctx,
                     FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* cfg =
        reinterpret_cast<const TuyaActionConfig*>(self.user_config);
    if (!cfg) return false;

    // z2m tuya.fz.on_off_action reads commandTuyaAction only; a genOnOff on / off / toggle frame belongs to
    // fz.command_on / off / toggle, which filter their own re-sends (Task 19). Where the definition lists them, they
    // keep these frames: both converters taking one frame's transaction number would count it twice and drop the
    // first press, and the bare `on` / `off` of z2m would come out as `<ep>_on`. Without them (TS0041 ... TS0046) this
    // converter still reads the frame, as before.
    if (msg.command_id <= 0x02 && lists_generic_onoff_command(def, static_cast<std::uint8_t>(msg.command_id))) return false;

    // Dedup retx before any decode work — same (device, tsn) within
    // window returns "matched but no output", so the dispatcher won't
    // log it as unhandled and the rules engine sees no `action` field.
    if (is_action_retransmit(ctx, msg.src_endpoint, msg.transaction_sequence, ctx.now())) {
        return true;
    }

    ActKind kind;
    switch (msg.command_id) {
        case 0x00: kind = ActKind::Off;    break;
        case 0x01: kind = ActKind::On;     break;
        case 0x02: kind = ActKind::Toggle; break;
        case 0xFD:
        case 0xFC: {
            // Skip ZCL header: 3 bytes (fc,tsn,cmd) + 2 for manu-code.
            const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
            if (msg.raw_data.size() < hdr + 1) return false;
            const std::uint8_t value = msg.raw_data[hdr];
            if (msg.command_id == 0xFD) {
                switch (value) {
                    case 0: kind = ActKind::Single; break;
                    case 1: kind = ActKind::Double; break;
                    case 2: kind = ActKind::Hold;   break;
                    default: return false;
                }
            } else {  // 0xFC tuyaAction2 — rotary remotes
                switch (value) {
                    case 0: kind = ActKind::RotateRight; break;
                    case 1: kind = ActKind::RotateLeft;  break;
                    default: return false;
                }
            }
            break;
        }
        default: return false;
    }

    const auto idx = static_cast<std::size_t>(kind);
    const char* label = nullptr;
    if (cfg->prefix_with_endpoint) {
        const std::uint8_t ep = msg.src_endpoint;
        if (ep < 1 || ep > 8) return false;
        label = kEpLabels[ep - 1][idx];
    } else {
        label = kBareLabels[idx];
    }

    Value v{}; v.type = ValueType::StringRef; v.str = label;
    out.put("action", v);
    return true;
}

#define ZHC_TUYA_ATTR_CVT(var, cluster_str, fn_ref)                     \
    extern const FzConverter var{                                        \
        .family            = FrameFamily::Zcl,                           \
        .cluster           = cluster_str,                                \
        .type_mask         = type_bit(MessageType::AttributeReport) |    \
                             type_bit(MessageType::ReadResponse),        \
        .command_id        = WILDCARD_CMD_ID,                            \
        .attr_id           = WILDCARD_ATTR_ID,                           \
        .endpoint          = WILDCARD_ENDPOINT,                          \
        .frame_flags_mask  = 0,                                          \
        .frame_flags_value = 0,                                          \
        .direction         = Direction::ServerToClient,                  \
        .fn                = { .zcl_fn = fn_ref },                       \
        .user_config       = nullptr,                                    \
    }

ZHC_TUYA_ATTR_CVT(kFzTuyaPowerOnBehavior, "genOnOff", fz_tuya_power_on_behavior);
ZHC_TUYA_ATTR_CVT(kFzTuyaIndicatorMode,   "genOnOff", fz_tuya_indicator_mode);
ZHC_TUYA_ATTR_CVT(kFzTuyaBacklightMode,   "genOnOff", fz_tuya_backlight_mode);
ZHC_TUYA_ATTR_CVT(kFzTuyaOperationMode,   "genOnOff", fz_tuya_operation_mode);

#define ZHC_TUYA_ACTION_CVT(var, cfg_ptr)                                 \
    extern const FzConverter var{                                          \
        .family            = FrameFamily::Zcl,                             \
        .no_action_group   = true,                                  \
        .cluster           = "genOnOff",                                   \
        .type_mask         = type_bit(MessageType::Command),               \
        .command_id        = WILDCARD_CMD_ID,                              \
        .attr_id           = WILDCARD_ATTR_ID,                             \
        .endpoint          = WILDCARD_ENDPOINT,                            \
        .frame_flags_mask  = 0,                                            \
        .frame_flags_value = 0,                                            \
        .direction         = Direction::ClientToServer,                    \
        .fn                = { .zcl_fn = fz_tuya_action },                 \
        .user_config       = cfg_ptr,                                      \
    }

// Canonical names — preferred for new defs.
ZHC_TUYA_ACTION_CVT(kFzTuyaActionFlat,   &kCfgActFlat);
ZHC_TUYA_ACTION_CVT(kFzTuyaActionPerEp,  &kCfgActPerEp);

// Legacy names — kept as separate FzConverter instances pointing at the
// same unified function with the config each name historically implied:
//   kFzTuyaOnOffAction  was bare on/off/toggle  → flat
//   kFzTuyaMultiAction  was bare single/double  → flat
//   kFzTuyaButtonAction was "<ep>_<click>"      → per-ep
// Auto-generated device files still reference these by name.
ZHC_TUYA_ACTION_CVT(kFzTuyaOnOffAction,  &kCfgActFlat);
ZHC_TUYA_ACTION_CVT(kFzTuyaMultiAction,  &kCfgActFlat);
ZHC_TUYA_ACTION_CVT(kFzTuyaButtonAction, &kCfgActPerEp);

// MUTUALLY EXCLUSIVE with `fz_tuya_action` (which also matches cmd
// 0xFD on genOnOff). Wire only one of these per device:
//   * scene pickers (e.g. TS0601 scene switches) → `kFzTuyaSwitchScene`
//   * button presses (single/double/hold) → `kFzTuyaAction*`
// Wiring both produces conflicting `action` keys (last-writer-wins via
// the dispatcher merge, but the device's intent is ambiguous).
bool fz_tuya_switch_scene(const DecodedMessage& msg,
                           const FzConverter&,
                           const PreparedDefinition&,
                           RuntimeContext& ctx,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.command_id != 0xFD) return false;
    // z2m tuya.fz.switch_scene starts with hasAlreadyProcessedMessage (W6-H2, review M3).
    if (is_action_retransmit(ctx, msg.src_endpoint, msg.transaction_sequence, ctx.now())) return true;
    // Skip ZCL header: 3 bytes (fc,tsn,cmd) + 2 for manu-code when set.
    const std::size_t hdr = msg.manufacturer_specific ? 5 : 3;
    if (msg.raw_data.size() < hdr + 1) return false;
    const std::uint8_t value = msg.raw_data[hdr];

    Value a{}; a.type = ValueType::StringRef; a.str = "switch_scene";
    out.put("action", a);

    Value n{}; n.type = ValueType::Uint; n.u = value;
    out.put("action_scene", n);
    return true;
}

extern const FzConverter kFzTuyaSwitchScene{
    .family            = FrameFamily::Zcl,
    .no_action_group   = true,
    .cluster           = "genOnOff",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0xFD,                 // tuyaAction
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ClientToServer,
    .fn                = { .zcl_fn = fz_tuya_switch_scene },
    .user_config       = nullptr,
};

// ── kFzIgnoreTuyaSetTime ───────────────────────────────────────────

namespace {
bool fz_ignore_tuya_set_time(const DecodedMessage&,
                              const FzConverter&,
                              const PreparedDefinition&,
                              RuntimeContext&,
                              FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    return true;
}
}  // namespace

extern const FzConverter kFzIgnoreTuyaSetTime{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = 0x24,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_ignore_tuya_set_time },
    .user_config       = nullptr,
};

#undef ZHC_TUYA_ATTR_CVT

// ── Tuya DP writer ────────────────────────────────────────────────

namespace {

const TuyaDpMapEntry* find_entry_by_key(const TuyaDatapointMap& map,
                                         std::string_view key) {
    for (std::uint8_t i = 0; i < map.count; ++i) {
        // A decode-only row (the twin of a plain-number lookup, dp::lookup_twin) never takes a write.
        if (map.entries[i].out_key && !(map.entries[i].flags & kTuyaDpFlagDecodeOnly) &&
            key == map.entries[i].out_key) {
            return &map.entries[i];
        }
    }
    return nullptr;
}

// z2m `valueConverterBasic.lookup({celsius: 0, fahrenheit: 1})` with plain numbers (no tuya.enum()) returns a JS number, and tz.datapoints sends a number as a VALUE
// datapoint (type 2, four bytes; lib/tuya.ts:3290-3333 sendDataPointValue), not an enum (type 4). The twin of such a lookup (dp::lookup_twin(..., Numeric): the same table
// on the value wire type, decode-only) is what marks it: an Enum row that has one writes a value datapoint, a report of either type still decodes (Enum row + twin).
// Owner 2026-12-15 (answer to the Tuya round's question 5): Tuya writes follow z2m's DP type; the Task 39 house rule (plain-number lookups write an enum) is gone.
bool has_value_twin(const TuyaDatapointMap& map, const TuyaDpMapEntry& e) {
    if (!e.out_key) return false;
    for (std::uint8_t i = 0; i < map.count; ++i) {
        const TuyaDpMapEntry& t = map.entries[i];
        if (&t != &e && t.dp_id == e.dp_id && t.type == TuyaDpType::Numeric && (t.flags & kTuyaDpFlagNumericLookup) && (t.flags & kTuyaDpFlagDecodeOnly) &&
            !(t.flags & kTuyaDpFlagTwinEnumWire) && t.out_key && std::strcmp(t.out_key, e.out_key) == 0) {
            return true;
        }
    }
    return false;
}

// `key` equals `label` once folded: form 0 as given, 1 lower-cased,
// 2 upper-cased (ASCII, as the tables).
bool same_in_form(const char* key, const char* label, int form) {
    for (;; ++key, ++label) {
        const auto c = static_cast<unsigned char>(*key);
        const int f = form == 1 ? std::tolower(c) : form == 2 ? std::toupper(c) : c;
        if (f != static_cast<unsigned char>(*label)) return false;
        if (c == 0) return true;
    }
}

// The table entry whose label is `key`. `forms` 3 is z2m `utils.getFromLookup`
// with a string key: the key as given, then lower-cased, then upper-cased, the
// first form found winning. `forms` 1 takes the key as given only.
const TuyaEnumEntry* lookup_label(const TuyaEnumEntry* table, std::uint8_t count,
                                  const char* key, int forms) {
    for (int form = 0; form < forms; ++form) {
        for (std::uint8_t i = 0; i < count; ++i) {
            if (table[i].label && same_in_form(key, table[i].label, form)) return &table[i];
        }
    }
    return nullptr;
}

// z2m's words for a boolean datapoint: `valueConverter.onOff`, behind nearly
// every writable Tuya boolean, and `valueConverter.lockUnlock`, which z2m puts
// on most child_lock datapoints (onOff on the rest). Both are lookups, so
// getFromLookup's case rules apply.
// ponytail: every row without a table takes onOff's words and child_lock takes
// both pairs, because the generated map drops z2m's converter; the generator
// recording each datapoint's own words makes it exact.
constexpr TuyaEnumEntry kOnOffWords[]      = { {1, "ON"},   {0, "OFF"} };
constexpr TuyaEnumEntry kLockUnlockWords[] = { {1, "LOCK"}, {0, "UNLOCK"} };

// A word gives the feature's value; kTuyaDpFlagInvertBool then maps it to the
// wire, as on decode. A kTuyaDpFlagBoolEnum row takes its own labels, as
// written: those rows are hand ports, mostly of z2m legacy converters that
// compare the word exactly (`value === "LOCK"`).
bool encode_bool(const TuyaDpMapEntry& e, const Value& in,
                  std::uint8_t out_val[1]) {
    bool b = false;
    // Any non-zero number is on here, as it always was; value_as_bool takes 0 and 1 only.
    if      (in.type == ValueType::Uint) b = in.u != 0;
    else if (in.type == ValueType::Int)  b = in.i != 0;
    else if (in.type == ValueType::StringRef && in.str) {
        const TuyaEnumEntry* w = nullptr;
        if ((e.flags & kTuyaDpFlagBoolEnum) && e.enum_table) {
            w = lookup_label(e.enum_table, e.enum_count, in.str, 1);
        } else {
            w = lookup_label(kOnOffWords, 2, in.str, 3);
            if (!w && e.out_key && std::strcmp(e.out_key, "child_lock") == 0) {
                w = lookup_label(kLockUnlockWords, 2, in.str, 3);
            }
        }
        if (!w) return false;
        b = w->value != 0;
    }
    else if (!value_as_bool(in, b)) return false;   // a Bool (anything else is refused)
    if (e.flags & kTuyaDpFlagInvertBool) b = !b;
    out_val[0] = b ? 1 : 0;
    return true;
}

// z2m frames a number with Math.round (convertDecimalValueTo4ByteHexArray, lib/tuya.ts:589): a half goes UP, towards +infinity (-0.5 -> 0,
// -1.5 -> -1, 2.5 -> 3), which is floor(x + 0.5). Rounding away from zero would send -2.5 as -3. Task 35 (M1 of the Task 15 review).
// NaN is refused; a product outside the 32-bit value is clamped (F30 guard: the cast would otherwise be UB / wrap).
bool round_half_up(float prod, std::int64_t& raw) {
    const float r = std::floor(prod + 0.5f);
    if (r != r) return false;                                 // NaN
    if      (r >= static_cast<float>(INT32_MAX)) raw = INT32_MAX;
    else if (r <= static_cast<float>(INT32_MIN)) raw = INT32_MIN;
    else raw = static_cast<std::int64_t>(r);
    return true;
}

bool encode_numeric(const TuyaDpMapEntry& e, const Value& in,
                     std::uint8_t out_val[4]) {
    std::int64_t raw = 0;
    // Float divisor: input is Float → multiply by divisor_f and round.
    // Reverse of decode `raw / divisor_f`.
    if (e.divisor_f != 0.0f) {
        float in_f = 0.0f;
        if      (in.type == ValueType::Float) in_f = in.f;
        else if (in.type == ValueType::Int)   in_f = static_cast<float>(in.i);
        else if (in.type == ValueType::Uint)  in_f = static_cast<float>(in.u);
        else return false;
        if (!round_half_up(in_f * e.divisor_f, raw)) return false;
    } else {
        const std::int32_t d = e.divisor == 0 ? 1 : e.divisor;
        if (in.type == ValueType::Float) {
            // A decimal write (21.5 °C on a divisor-10 DP) scales BEFORE it is
            // rounded: 21.5 × 10 = 215, not int(21.5) × 10 = 210.
            float prod = in.f;
            if      (d > 1) prod = in.f * static_cast<float>(d);
            else if (d < 0) prod = in.f / static_cast<float>(-d);
            if (!round_half_up(prod, raw)) return false;
        } else {
            if      (in.type == ValueType::Int)   raw = in.i;
            else if (in.type == ValueType::Uint)  raw = static_cast<std::int64_t>(in.u);
            else return false;
            if      (d > 1) raw = raw * d;                            // reverse fz divide
            else if (d < 0) raw = raw / static_cast<std::int64_t>(-d); // reverse fz multiply
        }
    }
    if ((e.flags & kTuyaDpFlagSigned8) && raw < 0) raw += 256;   // z2m scaled + 2^8
    if (e.flags & kTuyaDpFlagInvertPosition) {
        // F30: position percent — clamp to [0,100] so a malformed input can't
        // emit a garbage datapoint.
        if (raw < 0)   raw = 0;
        if (raw > 100) raw = 100;
        raw = 100 - raw;                                         // reverse fz `100 - raw`
    }
    // F30: clamp to int32 range before narrowing — value × divisor would
    // otherwise wrap and send a wrong datapoint to the device.
    if      (raw > INT32_MAX) raw = INT32_MAX;
    else if (raw < INT32_MIN) raw = INT32_MIN;
    const std::int32_t v = static_cast<std::int32_t>(raw);
    out_val[0] = static_cast<std::uint8_t>((v >> 24) & 0xFF);
    out_val[1] = static_cast<std::uint8_t>((v >> 16) & 0xFF);
    out_val[2] = static_cast<std::uint8_t>((v >>  8) & 0xFF);
    out_val[3] = static_cast<std::uint8_t>( v        & 0xFF);
    return true;
}

// A label that is a plain integer ("60", "-1", "0"; no sign but '-', no leading zero: the key a JS number's decimal text names).
bool label_as_int(const char* s, std::int64_t& out) {
    if (!s || !*s) return false;
    const bool neg = *s == '-';
    if (neg) ++s;
    if (!*s || (*s == '0' && (s[1] || neg))) return false;
    std::int64_t v = 0;
    for (; *s; ++s) {
        if (*s < '0' || *s > '9' || v > 100000000000LL) return false;
        v = v * 10 + (*s - '0');
    }
    out = neg ? -v : v;
    return true;
}

bool encode_enum(const TuyaDpMapEntry& e, const Value& in,
                  std::uint8_t out_val[1]) {
    // kTuyaDpFlagEnumBool (W6-T7a): a Binary expose writes its boolean; the table lists the true raw value of a
    // 0 / 1 enum, false is the other one. The boolean arrives as Bool (SPA, MQTT), Int / Uint 1 / 0 (HA switch
    // payload, rules, Lua), "1" / "0" / "true" / "false", or the words the key used to publish (the table's true
    // word, or a known on / off pair word). ponytail: 0 / 1 enums only — a wider enum needs the false value.
    if (e.flags & kTuyaDpFlagEnumBool) {
        if (!e.enum_table || e.enum_count != 1 || e.enum_table[0].value > 1) return false;
        bool b = false;
        if (in.type == ValueType::Bool) b = in.b;
        else if (in.type == ValueType::Uint && in.u <= 1) b = in.u == 1;
        else if (in.type == ValueType::Int && (in.i == 0 || in.i == 1)) b = in.i == 1;
        else if (in.type == ValueType::StringRef && in.str) {
            static constexpr TuyaEnumEntry kWords[] = {
                {1, "1"}, {0, "0"}, {1, "true"}, {0, "false"}, {1, "ON"}, {0, "OFF"}, {1, "LOCK"}, {0, "UNLOCK"},
                {1, "OPEN"}, {0, "CLOSE"}, {0, "CLOSED"} };
            const TuyaEnumEntry* w = lookup_label(e.enum_table, 1, in.str, 3);
            if (!w) w = lookup_label(kWords, static_cast<std::uint8_t>(sizeof(kWords) / sizeof(kWords[0])), in.str, 3);
            else w = &kWords[0];   // the table's own (true) word
            if (!w) return false;
            b = w->value != 0;
        } else {
            return false;
        }
        if (e.flags & kTuyaDpFlagInvertBool) b = !b;
        const std::uint8_t on = static_cast<std::uint8_t>(e.enum_table[0].value);
        out_val[0] = b ? on : static_cast<std::uint8_t>(1 - on);
        return true;
    }
    // A number. z2m getFromLookup(number, lookup) (lib/utils.ts:723-726) reads it as the key with its decimal text: lookup({"1": enum(0), ...
    // "5": enum(4)}) takes 3 -> enum(2), and a number no key names sends nothing. A table with a numeric label reads a number that way
    // (fan_switch fan_speed, the hold / keep time tables, MW836P relay_delay); any other table keeps the number as the raw enum value, as
    // before (a rule or script that wrote the index keeps working; z2m would send nothing).
    if (in.type == ValueType::Uint || in.type == ValueType::Int) {
        const bool huge = in.type == ValueType::Uint && in.u > static_cast<std::uint64_t>(INT64_MAX);
        const std::int64_t n = in.type == ValueType::Int ? in.i : static_cast<std::int64_t>(in.u);
        bool numeric_labels = false;
        for (std::uint8_t i = 0; e.enum_table && i < e.enum_count; ++i) {
            std::int64_t label = 0;
            if (!label_as_int(e.enum_table[i].label, label)) continue;
            numeric_labels = true;
            if (!huge && label == n) {
                out_val[0] = static_cast<std::uint8_t>(e.enum_table[i].value);
                return true;
            }
        }
        if (numeric_labels) return false;
        out_val[0] = static_cast<std::uint8_t>(in.type == ValueType::Uint ? in.u : static_cast<std::uint64_t>(in.i));
        return true;
    }
    if (in.type == ValueType::StringRef && in.str && e.enum_table) {
        for (std::uint8_t i = 0; i < e.enum_count; ++i) {
            if (e.enum_table[i].label &&
                std::strcmp(e.enum_table[i].label, in.str) == 0) {
                out_val[0] = static_cast<std::uint8_t>(e.enum_table[i].value);
                return true;
            }
        }
    }
    return false;
}

// Parse an unsigned decimal integer of 1+ digits at p; advance p; cap the
// accumulator so a long run of digits can't overflow (callers range-check).
bool take_uint(const char*& p, std::uint32_t& v) {
    if (*p < '0' || *p > '9') return false;
    std::uint32_t acc = 0;
    while (*p >= '0' && *p <= '9') {
        if (acc < 100000U) acc = acc * 10U + static_cast<std::uint32_t>(*p - '0');
        ++p;
    }
    v = acc;
    return true;
}

bool take_char(const char*& p, char c) {
    if (*p != c) return false;
    ++p;
    return true;
}

// One schedule period "HH:MM/T[.t…]" at p (advances p). The temperature comes
// back multiplied by `scale` (10 for Saswell's tenths) with exact integer nearest-rounding and no locale / atof, so a
// canonical decode → encode round trip is byte-identical. False on bad syntax
// or hour > 23 / minute > 59; the caller range-checks the temperature.
bool take_period(const char*& p, std::uint32_t scale,
                 std::uint32_t& hour, std::uint32_t& minute, std::uint64_t& temp_scaled) {
    std::uint32_t whole = 0;
    if (!take_uint(p, hour) || !take_char(p, ':')) return false;
    if (!take_uint(p, minute) || !take_char(p, '/')) return false;
    if (!take_uint(p, whole)) return false;

    // Optional fractional part "<digits>"; decode emits exactly one decimal
    // but accept N digits and round exactly.
    std::uint32_t frac_num = 0, frac_den = 1;
    if (*p == '.') {
        ++p;
        if (*p < '0' || *p > '9') return false;  // "." with no digits
        while (*p >= '0' && *p <= '9') {
            if (frac_den < 1000000U) {
                frac_num = frac_num * 10U + static_cast<std::uint32_t>(*p - '0');
                frac_den *= 10U;
            }
            ++p;
        }
    }
    if (hour > 23 || minute > 59) return false;

    // temp*scale = round((whole + frac_num/frac_den) * scale). Exact integer
    // nearest-rounding of A/B with A=(whole*frac_den+frac_num)*scale, B=frac_den.
    const std::uint64_t a =
        (static_cast<std::uint64_t>(whole) * frac_den + frac_num) * scale;
    temp_scaled = (a + frac_den / 2ULL) / frac_den;
    return true;
}

// Saswell day program "HH:MM/T.t[ HH:MM/T.t …]" (1..4 periods, single spaces)
// → the 16 period bytes of the DP 109 frame: 4 × [minutes BE][temp×10 BE].
// Start times must strictly ascend and temperatures sit in the TRV's 5..30 °C
// setpoint range; fewer than four periods are padded with the last one, as
// z2m does. False (writing nothing) on anything else.
bool parse_saswell_day(const char* s, std::uint8_t out[16]) {
    if (!s) return false;
    const char* p = s;
    std::uint16_t mins[4] = {}, t10[4] = {};
    int n = 0;
    while (true) {
        if (n == 4) return false;                          // a fifth period
        std::uint32_t hour = 0, minute = 0;
        std::uint64_t t = 0;
        if (!take_period(p, 10, hour, minute, t)) return false;
        if (t < 50 || t > 300) return false;               // 5.0 .. 30.0 °C
        const std::uint16_t m = static_cast<std::uint16_t>(hour * 60 + minute);
        if (n > 0 && m <= mins[n - 1]) return false;       // must ascend
        mins[n] = m;
        t10[n]  = static_cast<std::uint16_t>(t);
        ++n;
        if (*p == '\0') break;
        if (!take_char(p, ' ')) return false;              // single space between
    }
    for (int i = 0; i < 4; ++i) {
        const int src = i < n ? i : n - 1;                 // pad with the last
        out[i * 4]     = static_cast<std::uint8_t>(mins[src] >> 8);
        out[i * 4 + 1] = static_cast<std::uint8_t>(mins[src]);
        out[i * 4 + 2] = static_cast<std::uint8_t>(t10[src] >> 8);
        out[i * 4 + 3] = static_cast<std::uint8_t>(t10[src]);
    }
    return true;
}

// Saswell schedule datapoints (z2m legacy dataPoints).
constexpr std::uint8_t kSaswellScheduleSetDp  = 109;  // takes a day's program
constexpr std::uint8_t kSaswellFirstDayDp     = 123;  // Sunday; 129 = Saturday
constexpr std::uint8_t kSaswellModeSevenDay   = 4;

}  // namespace

// The words besides onOff's ON / OFF that value_as_bool takes (lookup_label folds the case).
static constexpr TuyaEnumEntry kTrueFalseWords[] = { {1, "true"}, {0, "false"}, {1, "1"}, {0, "0"} };

bool value_as_bool(const Value& in, bool& out) {
    switch (in.type) {
        case ValueType::Bool: out = in.b; return true;
        case ValueType::Uint: if (in.u > 1) return false; out = in.u == 1; return true;
        case ValueType::Int:  if (in.i < 0 || in.i > 1) return false; out = in.i == 1; return true;
        case ValueType::StringRef: {
            if (!in.str) return false;
            const TuyaEnumEntry* w = lookup_label(kOnOffWords, 2, in.str, 3);
            if (!w) w = lookup_label(kTrueFalseWords, static_cast<std::uint8_t>(std::size(kTrueFalseWords)), in.str, 3);
            if (!w) return false;
            out = w->value != 0;
            return true;
        }
        default: return false;
    }
}

bool send_data_query(RuntimeContext& ctx, std::uint8_t endpoint) {
    return ctx.configure_cmd && ctx.configure_cmd(ctx.device_index, endpoint, 0xEF00, 0x03, nullptr, 0, 0, 0, 0);
}

void on_event_query_on_announce(std::uint16_t, EventId event_id, RuntimeContext& ctx) {
    if (event_id == EventId::Announce) (void)send_data_query(ctx);
}

bool config_cb_data_query(std::uint16_t, std::uint8_t endpoint, RuntimeContext& ctx) {
    return send_data_query(ctx, endpoint);
}

// z2m tuya.skip.stateOnAndBrightnessPresent: `meta.message.brightness != null && meta.state.state === meta.message.state`. The message is
// ctx.tz_message (brightness is only looked at, never taken: it is written on its own); the kept state is the shadow's text of `key`
// ("1" / "0" for a Bool, a word as it is). Nothing kept, no message or a state word that is no on / off: not skipped.
static bool tuya_state_matches_kept_with_brightness(std::string_view key, const Value& written, RuntimeContext& ctx) {
    bool has_brightness = false;
    for (std::uint8_t i = 0; ctx.tz_message && i < ctx.tz_message_count && i < 32; ++i) {
        const KeyValue& kv = ctx.tz_message[i];
        if (kv.key && std::strcmp(kv.key, "brightness") == 0) { has_brightness = true; break; }
    }
    if (!has_brightness || !ctx.state_text) return false;
    char kept[48], k[40];
    if (key.size() >= sizeof k) return false;
    std::memcpy(k, key.data(), key.size());
    k[key.size()] = '\0';
    if (!ctx.state_text(ctx.device_index, k, kept, sizeof kept)) return false;
    kept[sizeof kept - 1] = '\0';
    Value kv{};
    kv.type = ValueType::StringRef;
    kv.str = kept;
    bool a = false, b = false;
    return value_as_bool(kv, a) && value_as_bool(written, b) && a == b;
}

bool tz_tuya_datapoints(std::string_view key,
                         const Value& input,
                         const TzConverter& self,
                         const PreparedDefinition& def,
                         RuntimeContext& ctx,
                         std::span<std::uint8_t> out,
                         std::size_t& out_size) {
    out_size = 0;
    const auto* map = static_cast<const TuyaDatapointMap*>(self.user_config);
    if (!map) return false;
    // Registered as the definition's catch-all (key nullptr, this fn), it leaves a key to the definition's own
    // converter of that key: never a value that converter refused, nor ahead of it (W6-H3 fix 2; z2m uses the
    // first converter listing the key). A wrapper that calls this with its own converter is not the catch-all.
    if (!self.key && self.fn == &tz_tuya_datapoints) {
        bool registered = false, owned = false;
        for (std::uint8_t i = 0; i < def.to_zigbee_count; ++i) {
            const TzConverter* c = def.to_zigbee[i];
            registered |= c == &self;
            owned |= c && c->key && key == c->key;
        }
        if (registered && owned) return false;
    }
    const TuyaDpMapEntry* entry = find_entry_by_key(*map, key);
    // A key no row names, but the writer of a Raw row's expander does (breaker thresholds: raw_write.hpp).
    if (!entry) entry = tuya_raw_row_for_key(*map, key);
    if (!entry) return false;
    // dp::static_label: z2m valueConverter.static has only `from`, so the key is decode only.
    if (entry->expand == &tuya_dp_expand_static_label) return false;
    // dp::system_mode_mode: the power + mode pair, written as two frames (dp_extra.hpp).
    if (entry->expand == &tuya_dp_expand_system_mode_mode) return tz_tuya_system_mode(*entry, input, ctx, out, out_size);

    std::uint8_t val[4];
    std::uint16_t val_len = 0;
    TuyaDpType wire_type = entry->type;
    switch (entry->type) {
        case TuyaDpType::Bool:
            if (!encode_bool(*entry, input, val)) return false;
            // z2m skip: tuya.skip.stateOnAndBrightnessPresent (lib/tuya.ts:1338-1343): `brightness` in the message and the kept state
            // already the written one -> no state frame (the write is kept: frame size 0; the brightness frame goes on its own).
            if ((entry->flags & kTuyaDpFlagSkipOnBrightness) && tuya_state_matches_kept_with_brightness(key, input, ctx)) {
                out_size = 0;
                return true;
            }
            val_len = 1;
            // z2m `to: v => v ? 1 : 0` returns a number, and tz.datapoints sends a number as a VALUE datapoint (type 2): a Bool row beside a value twin writes the
            // s32 of its 0 / 1, as an Enum row with a twin does (F3b, WKE502Z `armed` / `tamper`; the twin also decodes a value report).
            if (has_value_twin(*map, *entry)) {
                val[3] = val[0]; val[0] = val[1] = val[2] = 0;
                val_len = 4;
                wire_type = TuyaDpType::Numeric;
            }
            break;
        case TuyaDpType::Numeric:
            if (entry->expand == &tuya_dp_expand_brightness_steps) {
                // dp::brightness_steps (z2m tuya.ts:18489-18509): the five-step value for a brightness.
                double b = 0.0;
                if      (input.type == ValueType::Float) b = static_cast<double>(input.f);
                else if (input.type == ValueType::Int)   b = static_cast<double>(input.i);
                else if (input.type == ValueType::Uint)  b = static_cast<double>(input.u);
                else return false;
                if (b != b) return false;   // NaN
                const std::int64_t n = tuya_brightness_steps_to_device(b);
                val[0] = static_cast<std::uint8_t>(n >> 24);
                val[1] = static_cast<std::uint8_t>(n >> 16);
                val[2] = static_cast<std::uint8_t>(n >> 8);
                val[3] = static_cast<std::uint8_t>(n);
            } else if (entry->expand == &tuya_dp_expand_plus1) {
                // dp::plus1 (z2m valueConverter.plus1 `to: v => v - 1`, MIR-HE200-TY tumble_switch): a number, one less, as the s32 the device expects.
                double b = 0.0;
                if      (input.type == ValueType::Float) b = static_cast<double>(input.f);
                else if (input.type == ValueType::Int)   b = static_cast<double>(input.i);
                else if (input.type == ValueType::Uint)  b = static_cast<double>(input.u);
                else return false;
                if (b != b) return false;   // NaN
                const std::uint32_t u = static_cast<std::uint32_t>(static_cast<std::int32_t>(std::llround(b) - 1));
                val[0] = static_cast<std::uint8_t>(u >> 24);
                val[1] = static_cast<std::uint8_t>(u >> 16);
                val[2] = static_cast<std::uint8_t>(u >> 8);
                val[3] = static_cast<std::uint8_t>(u);
            } else if (entry->expand == &tuya_dp_expand_minutes) {
                // dp::minutes (z2m AR331Pro `to: v => Math.round(v) * 60`): the minutes rounded first, then seconds.
                std::int64_t secs = 0;
                if (!tuya_minutes_to_seconds(input, secs)) return false;
                const std::uint32_t u = static_cast<std::uint32_t>(static_cast<std::int32_t>(secs));
                val[0] = static_cast<std::uint8_t>(u >> 24);
                val[1] = static_cast<std::uint8_t>(u >> 16);
                val[2] = static_cast<std::uint8_t>(u >> 8);
                val[3] = static_cast<std::uint8_t>(u);
            } else if ((entry->flags & kTuyaDpFlagNumericLookup) && entry->enum_table) {
                // Label -> number, sent as the s32 the device expects.
                if (input.type != ValueType::StringRef || !input.str) return false;
                bool hit = false;
                std::uint32_t n = 0;
                for (std::uint8_t j = 0; j < entry->enum_count; ++j) {
                    if (std::strcmp(entry->enum_table[j].label, input.str) == 0) {
                        n = static_cast<std::uint32_t>(entry->enum_table[j].value); hit = true; break;
                    }
                }
                if (!hit) return false;
                val[0] = static_cast<std::uint8_t>(n >> 24);
                val[1] = static_cast<std::uint8_t>(n >> 16);
                val[2] = static_cast<std::uint8_t>(n >> 8);
                val[3] = static_cast<std::uint8_t>(n);
            } else if (!encode_numeric(*entry, input, val)) {
                return false;
            }
            val_len = 4;
            break;
        case TuyaDpType::Enum:
            if (!encode_enum(*entry, input, val)) return false;
            val_len = 1;
            // A plain-number lookup (an Enum row with a value twin) writes the s32 of its number, as z2m (has_value_twin).
            if (has_value_twin(*map, *entry)) {
                val[3] = val[0]; val[0] = val[1] = val[2] = 0;
                val_len = 4;
                wire_type = TuyaDpType::Numeric;
            }
            break;
        case TuyaDpType::Raw:
            // Saswell day program: the entry is the day's REPORT datapoint
            // (123..129 = Sunday..Saturday); the write goes to DP 109 as
            // [day bitmap][mode 4] + 4 periods. Built here directly
            // (18 bytes do not fit val[4]).
            if (entry->flags & kTuyaDpFlagSaswellSchedule) {
                if (input.type != ValueType::StringRef || !input.str) return false;
                if (entry->dp_id < kSaswellFirstDayDp || entry->dp_id > kSaswellFirstDayDp + 6) {
                    return false;  // flag on a non-day entry — refuse, send nothing
                }
                std::uint8_t periods[16];
                if (!parse_saswell_day(input.str, periods)) return false;
                constexpr std::size_t kLen   = 2 + 16;     // bitmap + mode + periods
                constexpr std::size_t kTotal = 9 + kLen;
                if (out.size() < kTotal) return false;
                out[0] = 0x01;                             // fc: cluster-specific c→s
                out[1] = 0x00;                             // tsn — platform patches
                out[2] = 0x00;                             // cmd: setData
                out[3] = 0x00; out[4] = 0x01;              // tuya seq (big-endian, 1)
                out[5] = kSaswellScheduleSetDp;
                out[6] = static_cast<std::uint8_t>(TuyaDpType::Raw);
                out[7] = 0x00;                             // len_be high
                out[8] = static_cast<std::uint8_t>(kLen);  // len_be low
                out[9]  = static_cast<std::uint8_t>(1u << (entry->dp_id - kSaswellFirstDayDp));
                out[10] = kSaswellModeSevenDay;
                for (std::size_t i = 0; i < 16; ++i) out[11 + i] = periods[i];
                out_size = kTotal;
                return true;
            }
            // Any other Raw row writes only through the writer of its expander (raw_write.hpp); none registered = refused.
            {
                const TuyaRawWriter* w = tuya_raw_writer(*entry);
                if (!w || out.size() <= 9) return false;
                const std::size_t room = out.size() - 9;
                std::uint16_t len = 0;
                if (!w->encode(*entry, key, input, ctx, out.data() + 9,
                               static_cast<std::uint16_t>(room > 0xFFFFu ? 0xFFFFu : room), len) ||
                    len > room) {
                    return false;
                }
                out[0] = 0x01;                             // fc: cluster-specific c→s
                out[1] = 0x00;                             // tsn — platform patches
                out[2] = 0x00;                             // cmd: setData
                out[3] = 0x00; out[4] = 0x01;              // tuya seq (big-endian, 1)
                out[5] = entry->dp_id;
                out[6] = w->wire_type ? w->wire_type : static_cast<std::uint8_t>(TuyaDpType::Raw);   // a string datapoint (TV02 holiday, the switch's schedules) is type 3
                out[7] = static_cast<std::uint8_t>(len >> 8);
                out[8] = static_cast<std::uint8_t>(len);
                out_size = 9 + len;
                return true;
            }
        case TuyaDpType::String: {
            // dp::text: the string as one byte per character (z2m dpValueFromString),
            // built here directly like the Raw frames above (val[4] is too small).
            if (!(entry->flags & kTuyaDpFlagText)) return false;
            if (input.type != ValueType::StringRef || !input.str) return false;
            const std::size_t len = std::strlen(input.str);
            if (len > kTuyaTextMax || out.size() < 9 + len) return false;
            out[0] = 0x01;                             // fc: cluster-specific c→s
            out[1] = 0x00;                             // tsn — platform patches
            out[2] = 0x00;                             // cmd: setData
            out[3] = 0x00; out[4] = 0x01;              // tuya seq (big-endian, 1)
            out[5] = entry->dp_id;
            out[6] = static_cast<std::uint8_t>(TuyaDpType::String);
            out[7] = 0x00;                             // len_be high
            out[8] = static_cast<std::uint8_t>(len);   // len_be low
            std::memcpy(out.data() + 9, input.str, len);
            out_size = 9 + len;
            return true;
        }
        default:
            return false;   // Bitmap — not yet
    }

    // Total size: 3 ZCL header + 2 tuya seq + 1 dp_id + 1 dp_type +
    //             2 len_be + val_len.
    const std::size_t total = 3 + 2 + 1 + 1 + 2 + val_len;
    if (out.size() < total) return false;

    out[0] = 0x01;                               // fc: cluster-specific c→s
    out[1] = 0x00;                               // tsn — platform patches
    out[2] = 0x00;                               // cmd: setData
    out[3] = 0x00; out[4] = 0x01;                // tuya seq (big-endian, 1)
    out[5] = entry->dp_id;
    out[6] = static_cast<std::uint8_t>(wire_type);
    out[7] = 0x00;                               // len_be high
    out[8] = static_cast<std::uint8_t>(val_len); // len_be low
    for (std::uint16_t i = 0; i < val_len; ++i) out[9 + i] = val[i];

    out_size = total;
    return true;
}

// Prototype TzConverter — device cpps copy the shape and point
// `user_config` at the device's TuyaDatapointMap (same instance used
// by the fz side).
extern const TzConverter kTzTuyaDatapointsProto{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,                   // setData
    .fn          = &tz_tuya_datapoints,
    .user_config = nullptr,
};

// ── Canonical Tuya non-DP writes ────────────────────────────────
namespace {

// z2m tuyaTz.power_on_behavior_1 — same values as the fz table above.
constexpr ::zhc::generic::ZclWriteLookup kPowerOnLut[] = {
    {"off", 0}, {"on", 1}, {"previous", 2},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecPowerOnBehavior{
    "power_on_behavior", 0x8002, 0x30, 0, kPowerOnLut, 3,
};

// z2m tuya.tz.operation_mode (TS004F-class remotes): genOnOff tuyaOperationMode, {command: 0, event: 1} — the
// values kFzTuyaOperationMode decodes. (Was control_relay / decoupled, which z2m's converter does not accept.)
constexpr ::zhc::generic::ZclWriteLookup kOpModeLut[] = {
    {"command", 0}, {"event", 1},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecOperationMode{
    "operation_mode", 0x8004, 0x30, 0, kOpModeLut, 2,
};

// z2m tuyaTz.backlight_indicator_mode_1, indicator_mode branch.
constexpr ::zhc::generic::ZclWriteLookup kIndicatorLut[] = {
    {"off", 0}, {"off/on", 1}, {"on/off", 2}, {"on", 3},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecIndicatorMode{
    "indicator_mode", 0x8001, 0x30, 0, kIndicatorLut, 4,
};

// z2m tuyaTz.backlight_indicator_mode_1, backlight_mode branch: off/normal/inverted
// and low/medium/high (backlightModeLowMediumHigh) on the same values.
constexpr ::zhc::generic::ZclWriteLookup kBacklightLut[] = {
    {"off", 0}, {"normal", 1}, {"inverted", 2}, {"low", 0}, {"medium", 1}, {"high", 2},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecBacklightMode{
    "backlight_mode", 0x8001, 0x30, 0, kBacklightLut, sizeof(kBacklightLut) / sizeof(kBacklightLut[0]),
};

// z2m tuyaTz.child_lock: getFromLookup(value, {lock: true, unlock: false}), which
// also takes the upper-case words the expose publishes (LOCK / UNLOCK).
constexpr ::zhc::generic::ZclWriteLookup kChildLockLut[] = {
    {"LOCK", 1}, {"UNLOCK", 0}, {"lock", 1}, {"unlock", 0},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecChildLock{
    "child_lock", 0x8000, 0x10, 0, kChildLockLut, sizeof(kChildLockLut) / sizeof(kChildLockLut[0]),
};

// manuSpecificTuya3 (0xE001) switchType: ENUM8 attr 0xD030.
constexpr ::zhc::generic::ZclWriteLookup kSwitchTypeLut[] = {
    {"toggle", 0}, {"state", 1}, {"momentary", 2},
};
constexpr ::zhc::generic::ZclWriteSpec kSpecTuyaSwitchType{
    "switch_type", 0xD030, 0x30, 0, kSwitchTypeLut, 3,
};

// manuSpecificTuya3 (0xE001) powerOnBehavior: ENUM8 attr 0xD010, the same
// {off: 0, on: 1, previous: 2} as genOnOff 0x8002.
constexpr ::zhc::generic::ZclWriteSpec kSpecTuyaPowerOnBehavior2{
    "power_on_behavior", 0xD010, 0x30, 0, kPowerOnLut, 3,
};
constexpr ::zhc::generic::ZclAttrRow kRowsTuyaPowerOnBehavior2[] = {
    {0xD010, "power_on_behavior", 1, kPowerOnLut, 3},
};
constexpr ::zhc::generic::ZclAttrMap kMapTuyaPowerOnBehavior2{kRowsTuyaPowerOnBehavior2, 1};

// fz: manuSpecificTuya3 (0xE001) attr 0xD030 (53296) attribute report
// → emit `switch_type` as StringRef. Mirrors the tuyaTz lookup
// (toggle=0/state=1/momentary=2).
bool fz_tuya_switch_type(const DecodedMessage& msg, const FzConverter&,
                          const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("53296");  // 0xD030
    if (!v || v->type != ValueType::Uint) return false;
    const char* label = nullptr;
    switch (v->u) {
        case 0: label = "toggle"; break;
        case 1: label = "state"; break;
        case 2: label = "momentary"; break;
        default: return false;
    }
    Value o{}; o.type = ValueType::StringRef; o.str = label;
    out.put("switch_type", o);
    return true;
}

}  // namespace

#define ZHC_TUYA_TZ(var, spec_ref, key_str)                           \
    extern const TzConverter var{                                     \
        .key         = key_str,                                       \
        .cluster     = "genOnOff",                                    \
        .cluster_id  = 0x0006,                                        \
        .command_id  = 0x02,                                          \
        .fn          = &::zhc::generic::tz_zcl_write_attr,            \
        .user_config = &spec_ref,                                     \
    };
ZHC_TUYA_TZ(kTzTuyaPowerOnBehavior, kSpecPowerOnBehavior, "power_on_behavior")
ZHC_TUYA_TZ(kTzTuyaOperationMode,   kSpecOperationMode,   "operation_mode")
ZHC_TUYA_TZ(kTzTuyaIndicatorMode,   kSpecIndicatorMode,   "indicator_mode")
ZHC_TUYA_TZ(kTzTuyaBacklightMode,   kSpecBacklightMode,   "backlight_mode")
ZHC_TUYA_TZ(kTzTuyaChildLock,       kSpecChildLock,       "child_lock")
#undef ZHC_TUYA_TZ

// manuSpecificTuya3 (cluster 0xE001) switchType write.
extern const TzConverter kTzTuyaSwitchType{
    .key         = "switch_type",
    .cluster     = "manuSpecificTuya3",
    .cluster_id  = 0xE001,
    .command_id  = 0x02,                    // Write Attributes
    .fn          = &::zhc::generic::tz_zcl_write_attr,
    .user_config = &kSpecTuyaSwitchType,
};

extern const FzConverter kFzTuyaSwitchType{
    .family            = FrameFamily::Zcl,
    .cluster           = "manuSpecificTuya3",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_tuya_switch_type },
    .user_config       = nullptr,
};

extern const TzConverter kTzTuyaPowerOnBehavior2 =
    ::zhc::generic::zcl_write_tz("manuSpecificTuya3", 0xE001, &kSpecTuyaPowerOnBehavior2);
extern const FzConverter kFzTuyaPowerOnBehavior2 =
    ::zhc::generic::zcl_attr_fz("manuSpecificTuya3", &kMapTuyaPowerOnBehavior2);

// ── tuyaLight extras (see _shared.hpp) ────────────────────────────────

namespace {

bool fz_tuya_brightness(const DecodedMessage& msg, const FzConverter&,
                        const PreparedDefinition&, RuntimeContext&,
                        FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("61440");  // 0xF000, 0-1000
    if (!v || v->type != ValueType::Uint) return false;
    // 0-1000 -> 0-254, rounded as z2m does. z2m decodes 1000 to 255; this clamps
    // it on purpose: the light's brightness range is 0..254.
    const std::uint64_t level = (v->u * 255 + 500) / 1000;
    Value o{}; o.type = ValueType::Uint; o.u = level > 254 ? 254 : level;
    out.put("brightness", o);
    return true;
}

// 0xFC00 = min << 8 | max. z2m reads the first two hex digits of the value,
// which is the high byte only for a minimum of 16 and up; the high byte here.
bool fz_tuya_min_brightness(const DecodedMessage& msg, const FzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const Value* v = msg.payload.find("64512");  // 0xFC00
    if (!v || v->type != ValueType::Uint) return false;
    Value o{}; o.type = ValueType::Uint; o.u = (v->u >> 8) & 0xFF;
    out.put("min_brightness", o);
    return true;
}

// Write Attributes 0xFC00 (uint16, LE) = min << 8 | 0xFF, no default response.
bool tz_tuya_min_brightness(std::string_view key, const Value& input, const TzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "min_brightness") return false;
    std::uint64_t min = 0;
    if (input.type == ValueType::Uint) min = input.u;
    else if (input.type == ValueType::Int && input.i > 0) min = static_cast<std::uint64_t>(input.i);
    else if (input.type == ValueType::Float && input.f >= 0.0f && input.f < 255.5f)   // not NaN
        min = static_cast<std::uint64_t>(input.f + 0.5f);   // rounds, as tz_brightness
    if (min < 1 || min > 255 || out.size() < 8) return false;
    const std::uint8_t frame[] = {0x10, 0x00, 0x02, 0x00, 0xFC, 0x21,
                                  0xFF, static_cast<std::uint8_t>(min)};
    std::memcpy(out.data(), frame, sizeof(frame));
    out_size = sizeof(frame);
    return true;
}

// Cluster-specific command header, default response suppressed; the
// platform patches the TSN.
bool light_cmd_header(std::span<std::uint8_t> out, std::uint8_t cmd,
                      std::size_t payload_len, std::size_t& out_size) {
    if (out.size() < 3 + payload_len) return false;
    out[0] = 0x11;
    out[1] = 0x00;
    out[2] = cmd;
    out_size = 3 + payload_len;
    return true;
}

bool tz_tuya_do_not_disturb(std::string_view key, const Value& input, const TzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "do_not_disturb") return false;
    std::uint8_t enable;
    if (input.type == ValueType::Bool) {
        enable = input.b ? 0x01 : 0x00;
    } else if (input.type == ValueType::Uint) {
        enable = input.u ? 0x01 : 0x00;
    } else if (input.type == ValueType::Int) {
        enable = (input.i != 0) ? 0x01 : 0x00;
    } else if (input.type == ValueType::StringRef && input.str) {
        if      (std::strcmp(input.str, "ON")  == 0 || std::strcmp(input.str, "true")  == 0) enable = 0x01;
        else if (std::strcmp(input.str, "OFF") == 0 || std::strcmp(input.str, "false") == 0) enable = 0x00;
        else return false;
    } else {
        return false;
    }
    if (!light_cmd_header(out, 0xFA, 1, out_size)) return false;
    out[3] = enable;
    return true;
}

constexpr const char* kColorPowerOnLabels[] = { "initial", "previous", "customized" };

bool tz_tuya_color_power_on(std::string_view key, const Value& input, const TzConverter&,
                            const PreparedDefinition&, RuntimeContext&,
                            std::span<std::uint8_t> out, std::size_t& out_size) {
    out_size = 0;
    if (key != "color_power_on_behavior") return false;
    std::uint64_t idx = 3;   // out of range until matched
    if (input.type == ValueType::Uint) {
        idx = input.u;
    } else if (input.type == ValueType::Int && input.i >= 0) {
        idx = static_cast<std::uint64_t>(input.i);
    } else if (input.type == ValueType::StringRef && input.str) {
        for (std::uint64_t i = 0; i < 3; ++i)
            if (std::strcmp(input.str, kColorPowerOnLabels[i]) == 0) idx = i;
    }
    if (idx >= 3) return false;
    // mode (u16 LE) = value × 256, then 10 zero bytes.
    if (!light_cmd_header(out, 0xF9, 12, out_size)) return false;
    out[3] = 0x00;
    out[4] = static_cast<std::uint8_t>(idx);
    for (std::size_t i = 5; i < 15; ++i) out[i] = 0x00;
    return true;
}

}  // namespace

extern const FzConverter kFzTuyaBrightness{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_tuya_brightness },
    .user_config       = nullptr,
};

extern const FzConverter kFzTuyaMinBrightness{
    .family            = FrameFamily::Zcl,
    .cluster           = "genLevelCtrl",
    .type_mask         = type_bit(MessageType::AttributeReport) |
                         type_bit(MessageType::ReadResponse),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .zcl_fn = fz_tuya_min_brightness },
    .user_config       = nullptr,
};

extern const TzConverter kTzTuyaMinBrightness{
    .key         = "min_brightness",
    .cluster     = "genLevelCtrl",
    .cluster_id  = 0x0008,
    .command_id  = 0x02,        // Write Attributes
    .fn          = tz_tuya_min_brightness,
    .user_config = nullptr,
};

extern const TzConverter kTzTuyaDoNotDisturb{
    .key         = "do_not_disturb",
    .cluster     = "lightingColorCtrl",
    .cluster_id  = 0x0300,
    .command_id  = 0xFA,        // tuyaDoNotDisturb
    .fn          = tz_tuya_do_not_disturb,
    .user_config = nullptr,
};

extern const TzConverter kTzTuyaColorPowerOnBehavior{
    .key         = "color_power_on_behavior",
    .cluster     = "lightingColorCtrl",
    .cluster_id  = 0x0300,
    .command_id  = 0xF9,        // tuyaOnStartUp
    .fn          = tz_tuya_color_power_on,
    .user_config = nullptr,
};

// ── Generic ZCL-light Configure-Reporting sets (single-endpoint) ──────
//
// Shared reporting arrays for standard-ZCL Tuya lights. Values mirror
// z2m EXACTLY (see _shared.hpp for the full per-attribute provenance):
//   onOff            reporting.ts `onOff`              min=0  max=3600 change=0
//   currentLevel     reporting.ts `brightness`        min=1  max=3600 change=1
//   colorTemperature reporting.ts `colorTemperature`  min=0  max=3600 change=1
//   currentX/Y       modernExtend light() color block min=10 max=65535 change=1
// colorMode is intentionally NOT reported (z2m only reads it).
// Field order: { endpoint, cluster_id, attr_id, attr_type,
//                min_s, max_s, change, mfg }.
// genOnOff = 0x0006, genLevelCtrl = 0x0008, lightingColorCtrl = 0x0300.

// onOff + currentLevel — plain dimmers (no colour).
const ::zhc::ReportingSpec kReportsDimmer_1ep[] = {
    // genOnOff       onOff             bool   0..3600s   change 0
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    // genLevelCtrl   currentLevel      u8     1..3600s   change 1
    { 1, 0x0008, 0x0000, 0x20, 1, 3600, 1, 0 },
};
static_assert(kReportsDimmer_1ep_count == std::size(kReportsDimmer_1ep));

// onOff + currentLevel + colorTemperature — tunable-white (CCT) lights.
const ::zhc::ReportingSpec kReportsLightCCT_1ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0, 3600, 0, 0 },
    { 1, 0x0008, 0x0000, 0x20, 1, 3600, 1, 0 },
    // lightingColorCtrl colorTemperature u16  0..3600s   change 1 (mired)
    { 1, 0x0300, 0x0007, 0x21, 0, 3600, 1, 0 },
};
static_assert(kReportsLightCCT_1ep_count == std::size(kReportsLightCCT_1ep));

// onOff + currentLevel + colorTemperature + currentX + currentY —
// full-colour RGB+CCT lights.
const ::zhc::ReportingSpec kReportsLightRGBCCT_1ep[] = {
    { 1, 0x0006, 0x0000, 0x10, 0,  3600, 0, 0 },
    { 1, 0x0008, 0x0000, 0x20, 1,  3600, 1, 0 },
    { 1, 0x0300, 0x0007, 0x21, 0,  3600, 1, 0 },
    // lightingColorCtrl currentX        u16   10..65535s change 1
    { 1, 0x0300, 0x0003, 0x21, 10, 65535, 1, 0 },
    // lightingColorCtrl currentY        u16   10..65535s change 1
    { 1, 0x0300, 0x0004, 0x21, 10, 65535, 1, 0 },
};
static_assert(kReportsLightRGBCCT_1ep_count == std::size(kReportsLightRGBCCT_1ep));

// ── packed-payload expanders ─────────────────────────────────────────

extern const TuyaPhaseKeys kTuyaPhaseKeysPlain{ "voltage", "current", "power" };
extern const TuyaPhaseKeys kTuyaPhaseKeysA{ "voltage_a", "current_a", "power_a" };
extern const TuyaPhaseKeys kTuyaPhaseKeysB{ "voltage_b", "current_b", "power_b" };
extern const TuyaPhaseKeys kTuyaPhaseKeysC{ "voltage_c", "current_c", "power_c" };
extern const TuyaPhaseKeys kTuyaPhaseKeysL1{ "voltage_l1", "current_l1", "power_l1" };
extern const TuyaPhaseKeys kTuyaPhaseKeysL2{ "voltage_l2", "current_l2", "power_l2" };

namespace {

// A Raw datapoint surfaces as BytesRef; every expander below wants those
// bytes and a minimum length.
bool raw_bytes(const Value& raw, std::size_t need, std::span<const std::uint8_t>& out) {
    if (raw.type != ValueType::BytesRef) return false;
    if (raw.bytes.size() < need) return false;
    out = raw.bytes;
    return true;
}

void put_float(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, float v) {
    if (!key) return;
    Value x{}; x.type = ValueType::Float; x.f = v;
    out.put(key, x);
}

void put_int(FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out, const char* key, std::int64_t v) {
    if (!key) return;
    Value x{}; x.type = ValueType::Int; x.i = v;
    out.put(key, x);
}

}  // namespace

bool tuya_dp_expand_phase_variant2(const TuyaDpMapEntry& e, const Value& raw,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 8, b)) return false;
    const auto* k = static_cast<const TuyaPhaseKeys*>(e.expand_cfg);
    if (!k) k = &kTuyaPhaseKeysPlain;

    const std::uint32_t voltage = (static_cast<std::uint32_t>(b[0]) << 8) | b[1];
    // Upstream reads only b[3..4] / b[6..7] for this variant — see the header.
    const std::uint32_t current = (static_cast<std::uint32_t>(b[3]) << 8) | b[4];
    const std::uint32_t power   = (static_cast<std::uint32_t>(b[6]) << 8) | b[7];

    put_float(out, k->voltage, static_cast<float>(voltage) / 10.0f);
    put_float(out, k->current, static_cast<float>(current) / 1000.0f);
    put_int  (out, k->power,   static_cast<std::int64_t>(power));
    return true;
}

bool tuya_dp_expand_phase_variant2_phase(const TuyaDpMapEntry& e, const Value& raw,
                                          RuntimeContext&,
                                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 8, b)) return false;
    const auto* k = static_cast<const TuyaPhaseKeys*>(e.expand_cfg);
    if (!k) return false;

    // 24-bit current and power (z2m v26.111.0, #13203 -- the second time:
    // v26.97.0 widened, v26.105.0 reverted). Negative power comes in two
    // non-overlapping encodings (v26.125.0): 0x800000..0x99999A is offset-
    // encoded, `power - 0x99999A` (-100 W arrives as 0x999936); above
    // 0x99999A it is plain 24-bit two's complement (0xFFFFF7 = -9 W).
    constexpr std::int64_t kNegativePowerOffset    = 0x99999A;
    constexpr std::int64_t kNegativePowerThreshold = 0x800000;
    constexpr std::int64_t kTwosComplementModulus  = 0x1000000;

    const std::uint32_t voltage = (static_cast<std::uint32_t>(b[0]) << 8) | b[1];
    const std::uint32_t current = (static_cast<std::uint32_t>(b[2]) << 16) |
                                  (static_cast<std::uint32_t>(b[3]) << 8) | b[4];
    std::int64_t power = (static_cast<std::int64_t>(b[5]) << 16) |
                         (static_cast<std::int64_t>(b[6]) << 8) | b[7];
    if (power > kNegativePowerOffset)            power -= kTwosComplementModulus;
    else if (power >= kNegativePowerThreshold)  power -= kNegativePowerOffset;

    put_float(out, k->voltage, static_cast<float>(voltage) / 10.0f);
    put_float(out, k->current, static_cast<float>(current) / 1000.0f);
    put_int  (out, k->power,   power);
    return true;
}

bool tuya_dp_expand_phase_variant1(const TuyaDpMapEntry& e, const Value& raw,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 15, b)) return false;
    const auto* k = static_cast<const TuyaPhaseKeys*>(e.expand_cfg);
    if (!k) k = &kTuyaPhaseKeysPlain;

    // z2m lib/tuya.ts:1791-1796: voltage = (b[14] | b[13] << 8) / 10, current = (b[12] | b[11] << 8) / 1000.
    const std::uint32_t voltage = (static_cast<std::uint32_t>(b[13]) << 8) | b[14];
    const std::uint32_t current = (static_cast<std::uint32_t>(b[11]) << 8) | b[12];

    put_float(out, k->voltage, static_cast<float>(voltage) / 10.0f);
    put_float(out, k->current, static_cast<float>(current) / 1000.0f);
    return true;
}

bool tuya_dp_expand_phase_variant3(const TuyaDpMapEntry& e, const Value& raw,
                                    RuntimeContext&,
                                    FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 8, b)) return false;
    const auto* k = static_cast<const TuyaPhaseKeys*>(e.expand_cfg);
    if (!k) k = &kTuyaPhaseKeysPlain;

    // z2m lib/tuya.ts:1843-1852: all three fields unsigned, 24-bit current and power, no negative-power rule.
    const std::uint32_t voltage = (static_cast<std::uint32_t>(b[0]) << 8) | b[1];
    const std::uint32_t current = (static_cast<std::uint32_t>(b[2]) << 16) |
                                  (static_cast<std::uint32_t>(b[3]) << 8) | b[4];
    const std::uint32_t power   = (static_cast<std::uint32_t>(b[5]) << 16) |
                                  (static_cast<std::uint32_t>(b[6]) << 8) | b[7];

    put_float(out, k->voltage, static_cast<float>(voltage) / 10.0f);
    put_float(out, k->current, static_cast<float>(current) / 1000.0f);
    put_int  (out, k->power,   static_cast<std::int64_t>(power));
    return true;
}

bool tuya_dp_expand_thresholds(const TuyaDpMapEntry& e, const Value& raw,
                                RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 4, b)) return false;
    const auto* tbl = static_cast<const TuyaThresholdTable*>(e.expand_cfg);
    if (!tbl || !tbl->defs || tbl->count == 0) return false;

    bool emitted = false;
    for (std::size_t i = 0; i + 4 <= b.size(); i += 4) {
        const std::uint8_t id = b[i];
        const TuyaThresholdDef* def = nullptr;
        for (std::uint8_t j = 0; j < tbl->count; ++j) {
            if (tbl->defs[j].id == id) { def = &tbl->defs[j]; break; }
        }
        if (!def) continue;              // unknown record id — skip, as upstream does

        if (def->enabled_key) {          // null for a value-only record (SPM01V2.5 id 8)
            Value flag{}; flag.type = ValueType::Bool; flag.b = (b[i + 1] != 0);
            out.put(def->enabled_key, flag);
        }
        emitted = true;

        if (def->value_key) {
            const std::int64_t v = (static_cast<std::int64_t>(b[i + 2]) << 8) | b[i + 3];
            put_int(out, def->value_key, v);
        }
    }
    return emitted;
}

bool tuya_dp_expand_threshold8(const TuyaDpMapEntry&, const Value& raw, RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::span<const std::uint8_t> b;
    if (!raw_bytes(raw, 8, b)) return false;
    static constexpr const char* kThresholdKeys[2][3] = {
        { "threshold_1", "threshold_1_protection", "threshold_1_value" },
        { "threshold_2", "threshold_2_protection", "threshold_2_value" },
    };
    for (int i = 0; i < 2; ++i) {
        const std::uint8_t* r = b.data() + 4 * i;
        const char* state = r[0] == 0 ? "not_set" : r[0] == 1 ? "over_current_threshold" : r[0] == 3 ? "over_voltage_threshold" : nullptr;
        if (state) { Value v{}; v.type = ValueType::StringRef; v.str = state; out.put(kThresholdKeys[i][0], v); }
        if (r[1] <= 1) { Value v{}; v.type = ValueType::Bool; v.b = r[1] == 1; out.put(kThresholdKeys[i][1], v); }
        put_int(out, kThresholdKeys[i][2], (static_cast<std::int64_t>(r[2]) << 8) | r[3]);
    }
    return true;
}

bool tuya_dp_expand_fault_bitmap(const TuyaDpMapEntry& e, const Value& raw,
                                  RuntimeContext& ctx,
                                  FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* tbl = static_cast<const TuyaFaultTable*>(e.expand_cfg);
    if (!tbl || !tbl->names || tbl->count == 0) return false;

    // The fault datapoint is declared Bitmap, so it arrives as Uint.
    std::uint64_t bits = 0;
    if      (raw.type == ValueType::Uint) bits = raw.u;
    else if (raw.type == ValueType::Int)  bits = static_cast<std::uint64_t>(raw.i);
    else return false;

    if (bits == 0 && tbl->none) {
        Value v{}; v.type = ValueType::StringRef; v.str = tbl->none;
        out.put(e.out_key, v);
        return true;
    }
    const char* sep = tbl->separator ? tbl->separator : ",";
    const std::size_t sep_len = std::strlen(sep);
    char   joined[192];
    std::size_t used = 0;
    for (std::uint8_t i = 0; i < tbl->count && i < 64; ++i) {
        if (((bits >> i) & 1u) == 0) continue;
        const char* name = tbl->names[i];
        if (!name) continue;                       // documented gap in the table
        const std::size_t n = std::strlen(name);
        const std::size_t need = n + (used ? sep_len : 0);
        if (used + need + 1 > sizeof(joined)) break;   // keep what fits
        if (used) { std::memcpy(joined + used, sep, sep_len); used += sep_len; }
        std::memcpy(joined + used, name, n);
        used += n;
    }
    joined[used] = '\0';

    const char* stable = ctx.alloc_str(joined, used);
    if (!stable) return false;                     // arena exhausted this dispatch
    Value v{}; v.type = ValueType::StringRef; v.str = stable;
    out.put(e.out_key, v);
    return true;
}


bool tuya_dp_expand_position_overflow(const TuyaDpMapEntry& e, const Value& raw,
                                       RuntimeContext&,
                                       FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    std::int64_t v = 0;
    if (raw.type == ValueType::Int)       v = raw.i;
    else if (raw.type == ValueType::Uint) v = static_cast<std::int64_t>(raw.u);
    else return false;
    if (v > 100) v = v > 150 ? 0 : 100;
    Value o{}; o.type = ValueType::Int; o.i = v;
    out.put(e.out_key, o);
    return true;
}

bool tuya_dp_expand_drop_above(const TuyaDpMapEntry& e, const Value& raw,
                                RuntimeContext&,
                                FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* max = static_cast<const std::int32_t*>(e.expand_cfg);
    std::int64_t v = 0;
    if (raw.type == ValueType::Int)       v = raw.i;
    else if (raw.type == ValueType::Uint) v = static_cast<std::int64_t>(raw.u);
    else return false;
    if (max && v > *max) return true;   // claimed, nothing published
    Value o{}; o.type = ValueType::Int; o.i = v;
    out.put(e.out_key, o);
    return true;
}

bool tuya_dp_expand_ignore(const TuyaDpMapEntry&, const Value&, RuntimeContext&,
                           FixedPayload<ZHC_FIXED_PAYLOAD_CAP>&) {
    return true;  // claimed, nothing published
}

bool tuya_dp_expand_raw_u32(const TuyaDpMapEntry& e, const Value& raw,
                             RuntimeContext&,
                             FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const auto* spec = static_cast<const TuyaRawU32Spec*>(e.expand_cfg);
    if (!spec || raw.type != ValueType::BytesRef) return false;
    float f = 0.0f;
    const auto b = raw.bytes;
    if (b.size() >= spec->min_len && b.size() >= static_cast<std::size_t>(spec->offset) + 4) {
        const std::uint32_t u = (static_cast<std::uint32_t>(b[spec->offset]) << 24) |
                                (static_cast<std::uint32_t>(b[spec->offset + 1]) << 16) |
                                (static_cast<std::uint32_t>(b[spec->offset + 2]) << 8) |
                                 static_cast<std::uint32_t>(b[spec->offset + 3]);
        f = static_cast<float>(u) / static_cast<float>(spec->divisor ? spec->divisor : 1);
    }
    Value v{}; v.type = ValueType::Float; v.f = f;
    out.put(e.out_key, v);
    return true;
}

// ── exposes_from_dp_map ──────────────────────────────────────────────────
namespace {
struct KeyUnit { const char* key; const char* unit; };
// Keys a Tuya device reports and nobody writes, with the unit HA expects.
constexpr KeyUnit kReadOnlyKeys[] = {
    {"temperature", "°C"}, {"local_temperature", "°C"}, {"device_temperature", "°C"},
    {"humidity", "%"}, {"soil_moisture", "%"}, {"battery", "%"},
    {"illuminance", "lx"}, {"illuminance_lux", "lx"}, {"co2", "ppm"}, {"pm25", "µg/m³"},
    {"pm10", "µg/m³"}, {"pm1", "µg/m³"}, {"voc", "ppb"}, {"tvoc", "µg/m³"},
    {"formaldehyde", "mg/m³"}, {"formaldehyd", "mg/m³"}, {"co", "ppm"}, {"power", "W"}, {"energy", "kWh"}, {"produced_energy", "kWh"},
    {"voltage", "V"}, {"current", "A"}, {"power_factor", "%"}, {"pressure", "hPa"},
    {"target_distance", "m"}, {"distance", "m"}, {"water_consumed", "L"}, {"flow", "L/min"},
    {"noise", "dB"}, {"luminance", "lx"},
    {"battery_low", nullptr}, {"battery_state", nullptr}, {"battery_level", nullptr}, {"presence", nullptr},
    {"occupancy", nullptr}, {"contact", nullptr}, {"water_leak", nullptr}, {"smoke", nullptr},
    {"gas", nullptr}, {"carbon_monoxide", nullptr}, {"tamper", nullptr}, {"vibration", nullptr},
    {"action", nullptr}, {"running_state", nullptr}, {"linkquality", nullptr},
    {"air_quality", nullptr}, {"fault", nullptr}, {"error", nullptr}, {"warning", nullptr},
    {"motion_state", nullptr}, {"status", nullptr}, {"alarm_state", nullptr}, {"fire", nullptr},
};
// Suffixes of reported-only keys (temperature_alarm, soil_temperature, ...).
constexpr const char* kReadOnlySuffixes[] = {"_temperature", "_humidity", "_alarm", "_leak", "_detected"};

bool ends_with(const char* s, const char* suf) {
    const std::size_t n = std::strlen(s), m = std::strlen(suf);
    return n >= m && std::strcmp(s + n - m, suf) == 0;
}

const KeyUnit* read_only_key(const char* key) {
    for (const auto& k : kReadOnlyKeys) if (std::strcmp(k.key, key) == 0) return &k;
    return nullptr;
}
bool read_only_suffix(const char* key) {
    if (ends_with(key, "_setpoint")) return false;
    for (const char* suf : kReadOnlySuffixes) if (ends_with(key, suf)) return true;
    return false;
}
const char* unit_for(const char* key) {
    if (const KeyUnit* k = read_only_key(key)) return k->unit;
    if (ends_with(key, "_temperature") || ends_with(key, "_setpoint")) return "°C";
    if (ends_with(key, "_humidity")) return "%";
    return nullptr;
}
}  // namespace

std::size_t exposes_from_dp_map(const TuyaDatapointMap& map, Expose* out, std::size_t cap,
                                const char** labels, std::size_t labels_cap) {
    std::size_t n = 0, l = 0;
    for (std::uint8_t i = 0; i < map.count && n < cap; i++) {
        const TuyaDpMapEntry& e = map.entries[i];
        if (!e.out_key || !e.out_key[0]) continue;
        bool seen = false;   // a key mapped from several datapoints is one expose
        for (std::size_t j = 0; j < n && !seen; j++) seen = std::strcmp(out[j].name, e.out_key) == 0;
        if (seen) continue;

        Expose x{};
        x.name = e.out_key;
        const bool as_enum = e.type == TuyaDpType::Enum
                             ? !(e.flags & kTuyaDpFlagEnumBool)
                             : (e.type == TuyaDpType::Bool && (e.flags & kTuyaDpFlagBoolEnum));
        if (as_enum) {
            x.type = ExposeType::Enum;
            if (e.enum_table && e.enum_count && l + e.enum_count <= labels_cap) {
                x.enum_values = labels + l;
                for (std::uint8_t k = 0; k < e.enum_count; k++) labels[l++] = e.enum_table[k].label;
                x.enum_count = e.enum_count;
            }
        } else if (e.type == TuyaDpType::Bool || e.type == TuyaDpType::Enum) {
            x.type = ExposeType::Binary;
        } else if (e.type == TuyaDpType::Numeric) {
            x.type = ExposeType::Numeric;
            x.unit = unit_for(e.out_key);
        } else if (e.type == TuyaDpType::String) {
            x.type = ExposeType::String;
        } else if (const char* desc = tuya_schedule_description(e)) {
            // A schedule row, named by the writer id it carries (never by its expander's address): a day program as z2m exposes it, a text, STATE_SET,
            // with z2m's description (raw_write.hpp).
            x.type = ExposeType::String;
            x.access = Access::StateSet;
            x.description = desc;
            out[n++] = x;
            continue;
        } else {
            continue;   // Raw / Bitmap: nothing a UI can show or set
        }
        const bool ro = read_only_key(e.out_key) != nullptr || read_only_suffix(e.out_key);
        x.access = ro ? Access::State : Access::StateSet;
        if (std::strcmp(e.out_key, "battery") == 0 || std::strcmp(e.out_key, "linkquality") == 0)
            x.category = ExposeCategory::Diagnostic;
        out[n++] = x;
    }
    return n;
}

namespace {
constexpr std::size_t  kTempUnitSlot   = 0;   // DeviceRuntimeState::scratch index
// scratch holds the unit DP's wire value + 1 (0 = not reported since boot);
// until then the host's persisted temperature_unit decides, as z2m's
// meta.state does across a restart (security review 2026-11-03 F-04).
constexpr std::uint8_t kUnitFahrenheit = 1;
constexpr const char*  kUnitLabels[]   = { "celsius", "fahrenheit" };
}  // namespace

bool tuya_dp_expand_temperature_unit(const TuyaDpMapEntry& e, const Value& raw,
                                      RuntimeContext& ctx,
                                      FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // An enum report (Uint) or, from the value twin of the lookup (z2m reads either wire type, F3), a value report (Int).
    std::uint64_t unit = 0;
    if (raw.type == ValueType::Uint) unit = raw.u;
    else if (raw.type == ValueType::Int && raw.i >= 0) unit = static_cast<std::uint64_t>(raw.i);
    else return false;
    if (unit > kUnitFahrenheit || e.enum_count <= unit) return false;
    if (auto* st = ctx.device_state()) st->scratch[kTempUnitSlot] = static_cast<std::uint8_t>(unit + 1);
    Value v{};
    v.type = ValueType::StringRef;
    v.str  = e.enum_table[unit].label;
    out.put(e.out_key, v);
    return true;
}

bool tuya_dp_expand_temperature_in_unit(const TuyaDpMapEntry& e, const Value& raw,
                                         RuntimeContext& ctx,
                                         FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (raw.type != ValueType::Int) return false;
    float t = static_cast<float>(raw.i) / 10.0f;
    auto* st = ctx.device_state();
    // Neither reported nor kept: Celsius, as upstream with an unset unit. Not
    // cached, so a value the host restores after this frame still counts.
    const int unit = st && st->scratch[kTempUnitSlot] ? st->scratch[kTempUnitSlot] - 1
                                                      : ctx.state_index("temperature_unit", kUnitLabels, 2);
    if (st && unit >= 0) st->scratch[kTempUnitSlot] = static_cast<std::uint8_t>(unit + 1);
    if (unit == kUnitFahrenheit) t = (t - 32.0f) * 5.0f / 9.0f;
    Value v{};
    v.type = ValueType::Float;
    v.f    = t;
    out.put(e.out_key, v);
    return true;
}

// ── tuyaOnOff power outage memory / child lock, TS011F meter, ZCL covers ──
// (see _shared.hpp)

namespace {
using ::zhc::generic::ZclAttrMap;
using ::zhc::generic::ZclAttrRow;
using ::zhc::generic::ZclWriteLookup;
using ::zhc::generic::ZclWriteSpec;

constexpr ZclWriteLookup kPomLut[] = { {"off", 0}, {"on", 1}, {"restore", 2} };
constexpr ZclAttrRow kPomRows[] = { {0x8002, "power_outage_memory", 1, kPomLut, 3} };
constexpr ZclAttrMap kPomMap{kPomRows, 1};
constexpr ZclWriteSpec kPomSpec{"power_outage_memory", 0x8002, 0x30, 0, kPomLut, 3};
constexpr ZclAttrRow kChildLockRows[] = { {0x8000, "child_lock", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool} };
constexpr ZclAttrMap kChildLockMap{kChildLockRows, 1};

constexpr ::zhc::lumi::LumiPowerCalibration kPlugPower{1, 1000, 1};
// seMetering divisor 100 (pinned, never read): energy kWh / 100 and (z2m fz.metering) instantaneousDemand →
// power × 1000 / 100.
constexpr ::zhc::generic::MeterPin kPlugMeterPin[] = { {0x0302, 1, 100, 0} };
constexpr ::zhc::generic::MeterPins kPlugMeter{kPlugMeterPin, sizeof(kPlugMeterPin) / sizeof(kPlugMeterPin[0])};

constexpr ZclWriteLookup kMovingLut[] = { {"UP", 0}, {"STOP", 1}, {"DOWN", 2} };
constexpr ZclAttrRow kCoverOptionRows[] = {
    {0xF000, "moving", 1, kMovingLut, 3},
    {0xF001, "calibration", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool | ::zhc::generic::kZclAttrFlagInvert},
    {0xF002, "motor_reversal", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
    {0xF003, "calibration_time", 10},
};
constexpr ZclAttrMap kCoverOptionMap{kCoverOptionRows, sizeof(kCoverOptionRows) / sizeof(kCoverOptionRows[0])};
// tuya.tz.cover_calibration {ON: 0, OFF: 1} (true = ON), tuya.tz.cover_reversal {ON: 1, OFF: 0}.
constexpr ZclWriteLookup kCalibrationLut[] = { {"ON", 0}, {"OFF", 1}, {"on", 0}, {"off", 1} };
constexpr ZclWriteSpec kCalibrationSpec{"calibration", 0xF001, 0x30, 0, kCalibrationLut,
                                        sizeof(kCalibrationLut) / sizeof(kCalibrationLut[0]),
                                        ::zhc::generic::kZclWriteFlagInvertBool};
constexpr ZclWriteLookup kReversalLut[] = { {"ON", 1}, {"OFF", 0}, {"on", 1}, {"off", 0} };
constexpr ZclWriteSpec kReversalSpec{"motor_reversal", 0xF002, 0x30, 0, kReversalLut,
                                     sizeof(kReversalLut) / sizeof(kReversalLut[0])};
constexpr ZclWriteSpec kCalibrationTimeSpec{"calibration_time", 0xF003, 0x21, 0, nullptr, 0, ::zhc::generic::kZclWriteNumRaw, 10, 0, 65535};
// tuya.fz.cover_options_2 (TS030F, lib/tuya.ts:4171-4189): only motor_reversal and calibration_time, and the time is / 100 here (cover_options: / 10).
constexpr ZclAttrRow kCoverOptions2Rows[] = {
    {0xF002, "motor_reversal", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool},
    {0xF003, "calibration_time", 100},
};
constexpr ZclAttrMap kCoverOptions2Map{kCoverOptions2Rows, sizeof(kCoverOptions2Rows) / sizeof(kCoverOptions2Rows[0])};
constexpr ZclWriteLookup kCoverSwitchTypeLut[] = { {"momentary", 0}, {"toggle", 1} };
constexpr ZclAttrRow kCoverSwitchTypeRows[] = { {0x8000, "switch_type", 1, kCoverSwitchTypeLut, 2} };
constexpr ZclAttrMap kCoverSwitchTypeMap{kCoverSwitchTypeRows, 1};
constexpr ZclWriteSpec kCoverSwitchTypeSpec{"switch_type", 0x8000, 0x30, 0, kCoverSwitchTypeLut, 2};

// tuyaOnOff extras (see _shared.hpp): backlight low / medium / high, the backlight switch,
// the button switch type, and the TS110E dimmer's switch type.
constexpr ZclWriteLookup kBacklightLmhLut[] = { {"low", 0}, {"medium", 1}, {"high", 2} };
constexpr ZclAttrRow kBacklightLmhRows[] = { {0x8001, "backlight_mode", 1, kBacklightLmhLut, 3} };
constexpr ZclAttrMap kBacklightLmhMap{kBacklightLmhRows, 1};
constexpr ZclWriteLookup kBacklightSwitchLut[] = { {"ON", 1}, {"OFF", 0}, {"on", 1}, {"off", 0} };
constexpr ZclAttrRow kBacklightSwitchRows[] = {
    {0x5000, "backlight_mode", 1, nullptr, 0, ::zhc::generic::kZclAttrFlagBool} };
constexpr ZclAttrMap kBacklightSwitchMap{kBacklightSwitchRows, 1};
constexpr ZclWriteSpec kBacklightSwitchSpec{"backlight_mode", 0x5000, 0x30, 0, kBacklightSwitchLut,
                                            sizeof(kBacklightSwitchLut) / sizeof(kBacklightSwitchLut[0])};
constexpr ZclWriteLookup kSwitchTypeButtonLut[] = { {"release", 0}, {"press", 1} };
constexpr ZclAttrRow kSwitchTypeButtonRows[] = { {0xD030, "switch_type_button", 1, kSwitchTypeButtonLut, 2} };
constexpr ZclAttrMap kSwitchTypeButtonMap{kSwitchTypeButtonRows, 1};
constexpr ZclWriteSpec kSwitchTypeButtonSpec{"switch_type_button", 0xD030, 0x30, 0, kSwitchTypeButtonLut, 2};
// tuya.fz / tuya.tz switch_type_curtain (TS130F): manuSpecificTuya3 0xD030 {flip-switch 0, sync-switch 1, button-switch 2, button2-switch 3} (lib/tuya.ts:3186,
// :3930; the same attribute as switch_type_button, other words: a definition wires one of the two).
constexpr ZclWriteLookup kSwitchTypeCurtainLut[] = { {"flip-switch", 0}, {"sync-switch", 1}, {"button-switch", 2}, {"button2-switch", 3} };
constexpr ZclAttrRow kSwitchTypeCurtainRows[] = { {0xD030, "switch_type_curtain", 1, kSwitchTypeCurtainLut, 4} };
constexpr ZclAttrMap kSwitchTypeCurtainMap{kSwitchTypeCurtainRows, 1};
constexpr ZclWriteSpec kSwitchTypeCurtainSpec{"switch_type_curtain", 0xD030, 0x30, 0, kSwitchTypeCurtainLut, 4};
constexpr ZclWriteLookup kTs110eSwitchTypeLut[] = { {"momentary", 0}, {"toggle", 1}, {"state", 2} };
constexpr ZclAttrRow kTs110eSwitchTypeRows[] = { {0xFC02, "switch_type", 1, kTs110eSwitchTypeLut, 3} };
constexpr ZclAttrMap kTs110eSwitchTypeMap{kTs110eSwitchTypeRows, 1};
constexpr ZclWriteSpec kTs110eSwitchTypeSpec{"switch_type", 0xFC02, 0x20, 0, kTs110eSwitchTypeLut, 3, ::zhc::generic::kZclWriteParseInt};

constexpr FzConverter meter_fz(const char* cluster, FromZigbeeFn fn, const void* cal) {
    return FzConverter{
        .family            = FrameFamily::Zcl,
        .cluster           = cluster,
        .type_mask         = type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
        .command_id        = WILDCARD_CMD_ID,
        .attr_id           = WILDCARD_ATTR_ID,
        .endpoint          = WILDCARD_ENDPOINT,
        .frame_flags_mask  = 0,
        .frame_flags_value = 0,
        .direction         = Direction::ServerToClient,
        .fn                = { .zcl_fn = fn },
        .user_config       = cal,
    };
}
}  // namespace

extern const FzConverter kFzTuyaPowerOutageMemory = ::zhc::generic::zcl_attr_fz("genOnOff", &kPomMap);
extern const TzConverter kTzTuyaPowerOutageMemory = ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kPomSpec);
extern const FzConverter kFzTuyaChildLock = ::zhc::generic::zcl_attr_fz("genOnOff", &kChildLockMap);
extern const FzConverter kFzTuyaPlugElectrical =
    meter_fz("haElectricalMeasurement", &::zhc::lumi::fz_lumi_power, &kPlugPower);
extern const FzConverter kFzTuyaPlugMetering = ::zhc::generic::metering_fz(&kPlugMeter);
extern const FzConverter kFzTuyaCoverOptions =
    ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCoverOptionMap);
extern const TzConverter kTzTuyaCoverCalibration =
    ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCalibrationSpec);
extern const TzConverter kTzTuyaCoverCalibrationTime =
    ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCalibrationTimeSpec);
extern const TzConverter kTzTuyaCoverReversal =
    ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kReversalSpec);
extern const FzConverter kFzTuyaCoverOptions2 =
    ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCoverOptions2Map);
extern const FzConverter kFzTuyaCoverSwitchType =
    ::zhc::generic::zcl_attr_fz("closuresWindowCovering", &kCoverSwitchTypeMap);
extern const TzConverter kTzTuyaCoverSwitchType =
    ::zhc::generic::zcl_write_tz("closuresWindowCovering", 0x0102, &kCoverSwitchTypeSpec);
extern const FzConverter kFzTuyaBacklightModeLmh = ::zhc::generic::zcl_attr_fz("genOnOff", &kBacklightLmhMap);
extern const FzConverter kFzTuyaBacklightSwitch = ::zhc::generic::zcl_attr_fz("genOnOff", &kBacklightSwitchMap);
extern const TzConverter kTzTuyaBacklightSwitch =
    ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kBacklightSwitchSpec);
extern const FzConverter kFzTuyaSwitchTypeButton =
    ::zhc::generic::zcl_attr_fz("manuSpecificTuya3", &kSwitchTypeButtonMap);
extern const TzConverter kTzTuyaSwitchTypeButton =
    ::zhc::generic::zcl_write_tz("manuSpecificTuya3", 0xE001, &kSwitchTypeButtonSpec);
extern const FzConverter kFzTuyaSwitchTypeCurtain =
    ::zhc::generic::zcl_attr_fz("manuSpecificTuya3", &kSwitchTypeCurtainMap);
extern const TzConverter kTzTuyaSwitchTypeCurtain =
    ::zhc::generic::zcl_write_tz("manuSpecificTuya3", 0xE001, &kSwitchTypeCurtainSpec);
extern const FzConverter kFzTuyaTs110eSwitchType = ::zhc::generic::zcl_attr_fz("genLevelCtrl", &kTs110eSwitchTypeMap);
extern const TzConverter kTzTuyaTs110eSwitchType =
    ::zhc::generic::zcl_write_tz("genLevelCtrl", 0x0008, &kTs110eSwitchTypeSpec);

namespace {
// V8 DoubleToRadixCString (radix 16) for a finite double: the integer digits, then the fraction digits until the
// remainder is under half the gap to the next double, rounding the last digit as V8 does.
std::string js_hex_string(double value) {
    static constexpr char kChars[] = "0123456789abcdef";
    const bool neg = value < 0;
    if (neg) value = -value;
    double integer = std::floor(value);
    double fraction = value - integer;
    double delta = 0.5 * (std::nextafter(value, INFINITY) - value);
    delta = std::max(std::nextafter(0.0, 1.0), delta);
    std::string frac;
    if (fraction >= delta) {
        frac += '.';
        do {
            fraction *= 16;
            delta *= 16;
            const int digit = static_cast<int>(fraction);
            frac += kChars[digit];
            fraction -= digit;
            if (fraction > 0.5 || (fraction == 0.5 && (digit & 1))) {
                if (fraction + delta > 1) {
                    std::size_t cur = frac.size();
                    while (true) {
                        --cur;
                        if (cur == 0) { integer += 1; frac.clear(); break; }
                        const char c = frac[cur];
                        const int d = c > '9' ? (c - 'a' + 10) : (c - '0');
                        if (d + 1 < 16) { frac[cur] = kChars[d + 1]; frac.resize(cur + 1); break; }
                    }
                    break;
                }
            }
        } while (fraction >= delta);
    }
    std::string ip;
    do {
        const double rem = std::fmod(integer, 16.0);
        ip.insert(ip.begin(), kChars[static_cast<int>(rem)]);
        integer = (integer - rem) / 16;
    } while (integer > 0);
    return (neg ? "-" : "") + ip + frac;
}
std::uint8_t legacy_hex_chunk(const std::string& c) {
    char* end = nullptr;
    const long long v = std::strtoll(c.c_str(), &end, 16);   // parseInt: sign and leading hex digits; none → NaN → 0
    return end == c.c_str() ? 0 : static_cast<std::uint8_t>(static_cast<unsigned long long>(v) & 0xFF);
}
bool put_legacy_dp(std::span<std::uint8_t> out, std::size_t& n, std::uint8_t dp, TuyaDpType type, const std::uint8_t* d,
            std::uint8_t len) {
    if (out.size() < 9u + len) return false;
    const std::uint8_t h[] = {0x01, 0x00, 0x00, 0x00, 0x01, dp, static_cast<std::uint8_t>(type), 0x00, len};
    std::memcpy(out.data(), h, sizeof h);
    std::memcpy(out.data() + sizeof h, d, len);
    n = sizeof h + len;
    return true;
}
}  // namespace

bool tz_legacy_tuya_cover(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                          RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    static constexpr LegacyTuyaCoverCfg kDefault{false, 0, 1, 2};
    const LegacyTuyaCoverCfg& cfg = self.user_config ? *static_cast<const LegacyTuyaCoverCfg*>(self.user_config) : kDefault;
    if (key == "position") {
        const double v = ::zhc::generic::js_coerce_decimal(in);   // `value >= 0`: ToNumber; NaN fails both
        if (!(v >= 0 && v <= 100)) return false;
        std::uint8_t b[4];
        return legacy_dp_value_bytes(cfg.invert ? 100 - v : v, b) && put_legacy_dp(out, n, 2, TuyaDpType::Numeric, b, 4);
    }
    if (key != "state") return false;
    const char* w = nullptr;
    if (in.type == ValueType::Uint && in.u <= 2) w = in.u == 0 ? "open" : in.u == 1 ? "close" : "stop";
    else if (in.type == ValueType::StringRef && in.str) w = in.str;
    else return false;
    char low[8] = {};
    const std::size_t len = std::strlen(w);
    if (len >= sizeof low) return false;
    for (std::size_t i = 0; i < len; ++i) low[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(w[i])));
    std::uint8_t e = 0;
    if (!std::strcmp(low, "close")) e = cfg.close;
    else if (!std::strcmp(low, "open")) e = cfg.open;
    else if (!std::strcmp(low, "stop")) e = cfg.stop;
    else return false;
    return put_legacy_dp(out, n, 1, TuyaDpType::Enum, &e, 1);
}

bool fz_legacy_tuya_cover(std::span<const TuyaDpRecord> dps, const DecodedMessage& msg, const FzConverter& self,
                          const PreparedDefinition&, RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    // type: ["commandDataReport", "commandDataResponse"]: an activeStatusReport (0x06) / 0x0A frame is not read.
    if (msg.command_id != 0x01 && msg.command_id != 0x02) return true;
    const bool invert = self.user_config && static_cast<const LegacyTuyaCoverCfg*>(self.user_config)->invert;
    bool has_pos = false, has_running = false, running = false, has_speed = false;
    std::int64_t pos = 0;
    double speed = 0;
    Value speed_v{};   // getDataValue as z2m publishes it: Bool for a bool datapoint, text for a string one
    const char* state = nullptr;
    for (const TuyaDpRecord& r : dps) {
        // getDataValue: bool data[0] === 1; enum data[0]; value / bitmap: JS `value << 8` + byte (int32 shifts);
        // raw / string: not a number (& 0xFF → 0).
        double v = 0;
        if (r.dp_type == 0x01) v = (!r.value.empty() && r.value[0] == 1) ? 1 : 0;
        else if (r.dp_type == 0x04) v = r.value.empty() ? 0 : r.value[0];
        else if (r.dp_type == 0x02 || r.dp_type == 0x05) {
            for (std::uint8_t b : r.value) {
                const std::int32_t sh = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int64_t>(v)) << 8);
                v = static_cast<double>(sh) + b;
            }
        } else {
            // raw / string: `value & 0xff` turns the Buffer / text into a number through its text (JS Number()).
            const char* t = ctx.alloc_str(reinterpret_cast<const char*>(r.value.data()), r.value.size());
            Value x{}; x.type = ValueType::StringRef; x.str = t ? t : "";
            v = ::zhc::generic::js_coerce_decimal(x);
        }
        if (r.dp_id == 2 || r.dp_id == 3) {
            // ToInt32, then & 0xFF (NaN / ±Infinity → 0).
            const double tr = std::isfinite(v) ? std::trunc(v) : 0;
            const double m = std::fmod(tr, 4294967296.0);
            const std::int64_t low = static_cast<std::int64_t>(m < 0 ? m + 4294967296.0 : m) & 0xFF;
            const std::int64_t p = invert ? 100 - low : low;
            running = r.dp_id == 2; has_running = true;
            if (p >= 0 && p <= 100) { pos = p; has_pos = true; state = p == 0 ? "CLOSE" : "OPEN"; }
        } else if (r.dp_id == 105) {
            speed = v; has_speed = true;
            speed_v = Value{};
            if (r.dp_type == 0x01) { speed_v.type = ValueType::Bool; speed_v.b = v != 0; }
            else if (r.dp_type == 0x03) {
                const char* t = ctx.alloc_str(reinterpret_cast<const char*>(r.value.data()), r.value.size());
                if (t) { speed_v.type = ValueType::StringRef; speed_v.str = t; } else has_speed = false;
            } else if (r.dp_type == 0x00) has_speed = false;   // ponytail: raw → z2m publishes the Buffer; skipped
        }
    }
    if (has_running) { Value x{}; x.type = ValueType::Bool; x.b = running; out.put("running", x); }
    if (has_pos) {
        Value p{}; p.type = ValueType::Int; p.i = pos; out.put("position", p);
        Value st{}; st.type = ValueType::StringRef; st.str = state; out.put("state", st);
    }
    if (has_speed) {
        Value m = speed_v;
        if (m.type == ValueType::None) { m.type = ValueType::Int; m.i = static_cast<std::int64_t>(speed); }
        out.put("motor_speed", m);
    }
    return true;
}
extern const FzConverter kFzLegacyTuyaCover = legacy_tuya_cover_fz(nullptr);
namespace {
// JS ToNumber of a JSON member (Number(x)): number as written, true / false 1 / 0, a string by JS rules, null 0,
// [] 0, [x] Number(x) for a number / string x, anything else NaN.
double js_number_of(JsonSpan v) {
    double d = 0;
    bool b = false;
    if (json_number(v, d)) return d;
    if (json_bool(v, b)) return b ? 1 : 0;
    if (json_is_null(v)) return 0;
    if (v.kind() == '"') {
        char buf[64];
        if (!json_string(v, buf, sizeof buf)) return std::nan("");
        Value x{}; x.type = ValueType::StringRef; x.str = buf;
        return ::zhc::generic::js_coerce_decimal(x);
    }
    if (v.kind() == '[') {
        if (json_count(v) == 0) return 0;
        JsonSpan e{};
        if (json_count(v) == 1 && json_at(v, 0, e) && (e.kind() == '"' || json_number(e, d))) return js_number_of(e);
    }
    return std::nan("");
}
bool js_truthy_of(JsonSpan v) {
    double d = 0;
    bool b = false;
    if (json_bool(v, b)) return b;
    if (json_number(v, d)) return d != 0 && !std::isnan(d);
    if (v.kind() == '"') return v.n > 2;   // "" is falsy
    return v.kind() == '{' || v.kind() == '[';
}
bool tz_legacy_tuya_cover_options(std::string_view, const Value& in, const TzConverter&, const PreparedDefinition&,
                                  RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    if (in.type != ValueType::StringRef || !in.str) return false;
    const char* t = in.str[0] == kJsonTextMark ? in.str + 1 : in.str;
    JsonSpan obj{};
    if (!json_parse(t, kTextMax + 1, obj) || obj.kind() != '{') return false;   // value.x of a non-object: nothing
    JsonSpan rd{}, ms{};
    const bool has_rd = json_member(obj, "reverse_direction", rd) && !json_is_null(rd);
    const bool has_ms = json_member(obj, "motor_speed", ms) && !json_is_null(ms);
    std::uint8_t speed[4] = {0, 0, 0, 0x0a};   // NaN: "NaN".padStart(8, "0") → 00 00 0N aN → 0 0 0 10
    bool speed_ok = false;
    if (has_ms) {
        const double v = js_number_of(ms);
        speed_ok = !(v < 0 || v > 255) && (std::isnan(v) || legacy_dp_value_bytes(v, speed));
    }
    // Frame order as z2m: the direction, then the speed.
    const int frames = (has_rd ? 1 : 0) + (speed_ok ? 1 : 0);
    if (frames == 0 || ctx.tz_frame >= frames) return false;
    if (ctx.tz_frame == 0 && frames == 2) ctx.tz_frames_after = 1;
    if (has_rd && ctx.tz_frame == 0) {
        const std::uint8_t e = js_truthy_of(rd) ? 1 : 0;
        return put_legacy_dp(out, n, 5, TuyaDpType::Enum, &e, 1);
    }
    return put_legacy_dp(out, n, 105, TuyaDpType::Numeric, speed, 4);
}
}  // namespace
extern const TzConverter kTzLegacyTuyaCoverOptions{
    .key = "options", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_legacy_tuya_cover_options, .user_config = nullptr };

bool fz_tuya_tubular_motor_direction(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter& self,
                                     const PreparedDefinition&, RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::uint8_t want = self.user_config ? *static_cast<const std::uint8_t*>(self.user_config) : 0;
    bool any = false;
    for (const TuyaDpRecord& r : dps) {
        if (r.dp_id != want) continue;
        Value x{}; x.type = ValueType::StringRef;
        if (r.dp_type == 0x02 || r.dp_type == 0x04 || r.dp_type == 0x05) {
            std::uint64_t v = 0;
            for (std::uint8_t b : r.value) v = (v << 8) | b;
            if (v > 1) continue;
            x.str = v ? "reversed" : "normal";
        } else {
            x.str = r.dp_type == 0x03 && r.value.size() == 4 && std::memcmp(r.value.data(), "back", 4) == 0 ? "reversed" : "normal";
        }
        any |= out.put("motor_direction", x);
    }
    return any;
}
// z2m e.cover_position() = new Cover(): state OPEN / CLOSE / STOP — what the reader publishes (fix 1, I1).
namespace { constexpr const char* kLegacyCoverStates[] = {"OPEN", "CLOSE", "STOP"}; }
extern const Expose kLegacyTuyaCoverExposes[2] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kLegacyCoverStates, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
};
extern const Expose kLegacyTuyaCoverOptionsExposes[3] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kLegacyCoverStates, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"options", ExposeType::String, Access::StateSet, nullptr,
     "{\"motor_speed\": 0..255, \"reverse_direction\": true / false}", nullptr, 0},
};

bool legacy_dp_value_bytes(double v, std::uint8_t out[4]) {
    if (!std::isfinite(v)) return false;
    std::string h = js_hex_string(v);
    if (h.size() < 8) h.insert(0, 8 - h.size(), '0');
    out[0] = legacy_hex_chunk(h.substr(0, 2));
    out[1] = legacy_hex_chunk(h.substr(2, 2));
    out[2] = legacy_hex_chunk(h.substr(4, 2));
    out[3] = legacy_hex_chunk(h.substr(6));
    return true;
}
extern const TzConverter kTzLegacyTuyaCoverPosition{
    .key = "position", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_legacy_tuya_cover, .user_config = nullptr };
extern const TzConverter kTzLegacyTuyaCoverState{
    .key = "state", .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
    .fn = &tz_legacy_tuya_cover, .user_config = nullptr };

bool tz_tuya_cover_state_ruling(std::string_view key, const Value& in, const TzConverter& self,
                                const PreparedDefinition& def, RuntimeContext& ctx, std::span<std::uint8_t> out,
                                std::size_t& n) {
    TzConverter inner = self;
    inner.key = nullptr;
    inner.fn = &tz_tuya_datapoints;
    Value word = in;
    if (key == "state" && in.type == ValueType::Uint && in.u <= 2) {
        word = Value{}; word.type = ValueType::StringRef; word.str = in.u == 0 ? "open" : in.u == 1 ? "close" : "stop";
    }
    if (word.type != ValueType::StringRef || !word.str) return false;   // getFromLookup: a number names no label
    // getFromLookup tries the word as given, lower-cased, upper-cased.
    if (tz_tuya_datapoints(key, word, inner, def, ctx, out, n)) return true;
    char buf[2][24] = {};
    const std::size_t len = std::strlen(word.str);
    if (len >= sizeof buf[0]) return false;
    for (std::size_t i = 0; i < len; ++i) {
        buf[0][i] = static_cast<char>(std::tolower(static_cast<unsigned char>(word.str[i])));
        buf[1][i] = static_cast<char>(std::toupper(static_cast<unsigned char>(word.str[i])));
    }
    for (const char* w : {buf[0], buf[1]}) {
        Value x{}; x.type = ValueType::StringRef; x.str = w;
        if (tz_tuya_datapoints(key, x, inner, def, ctx, out, n)) return true;
    }
    return false;
}

}  // namespace zhc::tuya
