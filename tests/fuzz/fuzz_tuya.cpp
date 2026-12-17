// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// fuzz_tuya.cpp — fuzz target for the Tuya datapoint decoder: fz_tuya_datapoints
// against a TuyaDatapointMap built from the input, with every expander function
// (the tuya_dp_expand family) declared in definitions/tuya/*.hpp reachable. The
// device-local expand functions of single device files, named otherwise, are not. The decoder must
// be total over whatever the radio delivers, for any datapoint type x flags x
// divisor x enum table x expander, each expander with the cfg a definition gives
// it (see tests/fuzz/README.md for the input layout).
//
// Links only what definitions/tuya/_shared.cpp needs (CMake: ZHC_TUYA_FUZZ_SRCS),
// not the 6000-source definitions library. Build + run: see fuzz_parsers.cpp;
// the gcc replay is `ctest -R fuzz_replay_tuya`.
//
//   input = [n-1] [n x 6-byte entry] [DP stream],  n = data[0] % 8 + 1
//   entry = dp_id | type (b % 6) | flags LE16 | b4 | expander
//   b4    = bits 0-2 divisor {0,1,10,100,1000,-1,-10,-100}, bit 3 divisor_f 10.0,
//           bits 4-5 enum table {none, 2 rows, 4 rows, none}
//   expander byte: 0 = none, else kExpanders[(b - 1) % kExpanderCount]
//
// The expander table below must name every such expander; the ctest
// fuzz_tuya_covers_expanders fails when one is missing. New rows go at the END:
// a regress-* seed names a row by its position.
#include "fuzz.h"

#include "zhc/runtime/dispatch.hpp"
#include "zhc/runtime/store.hpp"
#include "zhc/zcl/foundation.hpp"

#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/pj1203a.hpp"
#include "definitions/tuya/plus1.hpp"
#include "definitions/tuya/radar_rows.hpp"
#include "definitions/tuya/raw_write.hpp"
#include "definitions/tuya/water_quality.hpp"
#include "definitions/tuya/zy_m100.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

namespace {

using namespace zhc;
using namespace zhc::tuya;

const TuyaEnumEntry kEnum2[] = {{0, "off"}, {1, "on"}};
const TuyaEnumEntry kEnum4[] = {{0, "a"}, {1, "b"}, {2, "c"}, {255, "z"}};

// The cfgs the expanders cast `expand_cfg` to: small, valid (pointers non-null,
// counts matching their arrays), shaped like what the definitions give them.
const std::int32_t kInt1000 = 1000;
const char*        kLabel   = "label";
const TuyaRawU32Spec    kRawU32{4, 8, 1000};
const TuyaClampCfg      kClamp{0, 35};
const TuyaFirstByteCfg  kFirstByte{kEnum4, 4};
const TuyaSystemModeCfg kSystemMode{1, 2, kTuyaFcuSystemModes, 3, "cool", true};
const TuyaSdm01V2       kSdm01V2{"v2_key", 10};
// Record ids sit where a 24-byte seed has them (records at 0, 4, 8, ...).
const TuyaThresholdDef  kThresholdDefs[] = {{4, "t4_on", "t4"}, {8, nullptr, "t8"}};
const TuyaThresholdTable kThresholds{kThresholdDefs, 2};
// One row per xform: BaudExp and DataFormat read a word table, Div2 sets the
// interval flag in the device scratch, Div10 is plain arithmetic. DataFormat's id (9) is not in the 24-byte seed: a record it matches refuses the
// whole datapoint unless its value is 81..84 (gen-alarm-xforms has one).
const TuyaAlarmDef kAlarmDefs[] = {{4, "a4_on", "a4", TuyaAlarmXform::BaudExp},
                                   {9, "a9_on", "a9", TuyaAlarmXform::DataFormat},
                                   {8, "a8_on", "a8", TuyaAlarmXform::Div10},
                                   {12, "a12_on", "a12", TuyaAlarmXform::Div2}};
const TuyaAlarmTable kAlarms{kAlarmDefs, 4};
const TuyaScheduleDayCfg kScheduleDay{1, 5, 35, true};

struct Expander {
    TuyaDpExpandFn fn;
    const void*    cfg;
};

// One row per expander declared in definitions/tuya/*.hpp (pj1203a has four: one per kind).
// nullptr: the expander never reads its cfg (or falls back when it is null).
const Expander kExpanders[] = {
    // _shared.hpp
    {&tuya_dp_expand_temperature_unit, nullptr},
    {&tuya_dp_expand_temperature_in_unit, nullptr},
    {&tuya_dp_expand_phase_variant2, &kTuyaPhaseKeysPlain},
    {&tuya_dp_expand_phase_variant2_phase, &kTuyaPhaseKeysPlain},
    {&tuya_dp_expand_phase_variant1, &kTuyaPhaseKeysPlain},
    {&tuya_dp_expand_phase_variant3, &kTuyaPhaseKeysPlain},
    {&tuya_dp_expand_thresholds, &kThresholds},
    {&tuya_dp_expand_threshold8, nullptr},
    {&tuya_dp_expand_fault_bitmap, &kTuyaCircuitBreakerFaultTable},
    {&tuya_dp_expand_position_overflow, nullptr},
    {&tuya_dp_expand_drop_above, &kInt1000},
    {&tuya_dp_expand_ignore, nullptr},
    {&tuya_dp_expand_raw_u32, &kRawU32},
    // dp_extra.hpp
    {&tuya_dp_expand_round_scaled, nullptr},
    {&tuya_dp_expand_brightness_steps, nullptr},
    {&tuya_dp_expand_cover_position, nullptr},
    {&tuya_dp_expand_cover_position_inv, nullptr},
    {&tuya_dp_expand_text, nullptr},
    {&tuya_dp_expand_value_is, nullptr},
    {&tuya_dp_expand_static_label, kLabel},
    {&tuya_dp_expand_error_or_battery_low, nullptr},
    {&tuya_dp_expand_none_presence_move, nullptr},
    {&tuya_dp_expand_first_byte_lookup, &kFirstByte},
    {&tuya_dp_expand_system_mode_power, &kSystemMode},
    {&tuya_dp_expand_system_mode_mode, &kSystemMode},
    {&tuya_dp_expand_power_signed, nullptr},
    {&tuya_dp_expand_minutes, nullptr},
    {&tuya_dp_expand_battery_minus_50, nullptr},
    {&tuya_dp_expand_clamped, &kClamp},
    {&tuya_dp_expand_div10_above, nullptr},
    {&tuya_dp_expand_override_temperature, nullptr},
    {&tuya_dp_expand_legacy_sign, nullptr},
    {&tuya_dp_expand_sdm01_variant, &kSdm01V2},
    {&tuya_dp_expand_sdm01_v2_only, nullptr},
    // raw_write.hpp
    {&tuya_dp_expand_threshold_2, &kThresholds},
    {&tuya_dp_expand_threshold_3, &kThresholds},
    {&tuya_dp_expand_threshold_blocks, &kThresholds},
    {&tuya_dp_expand_alarm_set, &kAlarms},
    {&tuya_dp_expand_meter_block, &kThresholds},
    {&tuya_dp_expand_rcbo, nullptr},
    {&tuya_dp_expand_schedule_day, &kScheduleDay},
    {&tuya_dp_expand_schedule_zwt198, nullptr},
    {&tuya_dp_expand_schedule_x5h, nullptr},
    {&tuya_dp_expand_schedule_trv602z, nullptr},
    {&tuya_dp_expand_schedule_trv603wz, nullptr},
    {&tuya_dp_expand_holiday_unix_ts, nullptr},
    {&tuya_dp_expand_holiday_ar331pro, nullptr},
    {&tuya_dp_expand_schedule_single, nullptr},
    {&tuya_dp_expand_holiday_tv02, nullptr},
    {&tuya_dp_expand_schedule_legacy, nullptr},
    {&tuya_dp_expand_window_detection_legacy, nullptr},
    {&tuya_dp_expand_schedule_bac002, nullptr},
    {&tuya_dp_expand_schedule_boco, nullptr},
    {&tuya_dp_expand_holiday_boco, nullptr},
    {&tuya_dp_expand_schedules_list, nullptr},
    {&tuya_dp_expand_thermosphere, nullptr},
    // the header-only expanders of the other definitions/tuya/*.hpp
    {&tuya_dp_expand_plus1, nullptr},
    {&tuya_dp_expand_div10_read, nullptr},
    {&tuya_dp_expand_drop_zero, nullptr},
    {&tuya_dp_expand_presence_ne0, nullptr},
    {&tuya_dp_expand_ph_ble_yl01, nullptr},
    // PJ-1203A, channel a: the four kinds assemble one set in the device scratch
    {&tuya_dp_expand_pj1203a, &kPj1203aFlowA},
    {&tuya_dp_expand_pj1203a, &kPj1203aPowerA},
    {&tuya_dp_expand_pj1203a, &kPj1203aCurrentA},
    {&tuya_dp_expand_pj1203a, &kPj1203aPfA},
};
constexpr std::size_t kExpanderCount = sizeof(kExpanders) / sizeof(kExpanders[0]);

constexpr std::size_t kEntryBytes = 6;
constexpr std::size_t kMaxEntries = 8;
constexpr std::size_t kMaxRecords = 16;
const std::int32_t    kDivisors[] = {0, 1, 10, 100, 1000, -1, -10, -100};
const char* const     kKeys[]     = {"k0", "k1", "k2", "k3", "k4", "k5", "k6", "k7"};

}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size < 1) return 0;
    const std::size_t n = data[0] % kMaxEntries + 1;
    if (size < 1 + n * kEntryBytes) return 0;   // too short for the map entries

    TuyaDpMapEntry entries[kMaxEntries]{};
    for (std::size_t i = 0; i < n; ++i) {
        const std::uint8_t* b = data + 1 + i * kEntryBytes;
        TuyaDpMapEntry& e = entries[i];
        e.dp_id    = b[0];
        e.out_key  = kKeys[i];
        e.type     = static_cast<TuyaDpType>(b[1] % 6);
        e.flags    = static_cast<std::uint16_t>(b[2] | (b[3] << 8));
        e.divisor  = kDivisors[b[4] & 7];
        e.divisor_f = (b[4] & 8) ? 10.0f : 0.0f;
        switch ((b[4] >> 4) & 3) {
            case 1: e.enum_table = kEnum2; e.enum_count = 2; break;
            case 2: e.enum_table = kEnum4; e.enum_count = 4; break;
            default: break;
        }
        if (b[5] != 0) {
            const Expander& x = kExpanders[(b[5] - 1) % kExpanderCount];
            e.expand     = x.fn;
            e.expand_cfg = x.cfg;
        }
    }
    const TuyaDatapointMap map{entries, static_cast<std::uint8_t>(n)};

    // The DP stream is the input's tail, so it ends where the input's heap block
    // ends. Its count is used whatever the parse returns, as zhc_adapter does.
    const std::span<const std::uint8_t> stream(data + 1 + n * kEntryBytes, size - 1 - n * kEntryBytes);
    TuyaDpRecord parsed[kMaxRecords];
    std::size_t count = 0;
    (void)parse_tuya_dp_stream(stream, std::span<TuyaDpRecord>(parsed, kMaxRecords), count);

    // Each value in its own block, exactly its size: a decoder that reads past a
    // value must hit ASan, not the next datapoint's bytes.
    std::unique_ptr<std::uint8_t[]> own[kMaxRecords];
    TuyaDpRecord records[kMaxRecords];
    for (std::size_t i = 0; i < count; ++i) {
        const std::size_t len = parsed[i].value.size();
        own[i].reset(new std::uint8_t[len]);
        for (std::size_t j = 0; j < len; ++j) own[i][j] = parsed[i].value[j];
        records[i] = TuyaDpRecord{parsed[i].dp_id, parsed[i].dp_type,
                                  std::span<const std::uint8_t>(own[i].get(), len)};
    }

    RuntimeStore<4> store{};
    RuntimeContext ctx{};
    ctx.store     = &store;
    ctx.store_get = &RuntimeStore<4>::get;   // state_text stays null: "unknown"
    FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
    FzConverter cvt = kFzTuyaDatapoints;
    cvt.user_config = &map;

    if (fz_tuya_datapoints(std::span<const TuyaDpRecord>(records, count), DecodedMessage{}, cvt,
                           PreparedDefinition{}, ctx, out))
        fuzz_reached();
    return 0;
}
