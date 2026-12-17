// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// fuzz_parsers.cpp — libFuzzer harness for the hand-rolled ZCL/Tuya wire
// walkers in src/zcl/foundation.cpp (FINDINGS.md F31) and the frame
// orchestrator decode_frame. These decode attacker-influenced bytes off the
// radio, so they are the highest-value fuzz target: the first byte, modulo 6,
// selects what runs; the remainder is the raw payload (see the table below).
// Build + run (host, clang):
//
//   cmake -B build-fuzz -DZHC_FUZZ=ON -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ .
//   cmake --build build-fuzz --target zhc_fuzz_parsers
//   ./build-fuzz/zhc_fuzz_parsers -max_total_time=120 corpus/ tests/fuzz/seeds/parsers
//
// Without clang, the gcc replay (committed seeds + fixed mutations, ASan/UBSan)
// runs in ctest, or by hand:
//
//   cmake --build build --target zhc_fuzz_replay_parsers
//   ./build/zhc_fuzz_replay_parsers tests/fuzz/seeds/parsers [MUTANTS] [MAX_LEN]
//   ./build/zhc_fuzz_replay_parsers FILE        # one input, e.g. a crash file
//
// See tests/fuzz/README.md.
#include "fuzz.h"
#include "zhc/zcl/decoder.hpp"
#include "zhc/zcl/foundation.hpp"
#include "zhc/zcl/header.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

// Selector (data[0] % 6) and what each one calls on `body` = data + 1 .. end.
// An input "reaches the code" (fuzz_reached) when the parser accepted it and
// produced something; the replay driver fails an ok-* seed that does not.
//   0  parse_report_attributes      body is the attribute records
//   1  parse_read_attr_response     body is the attribute records
//   2  parse_mi_struct              body is the Xiaomi 0xFF01 TLV bytes
//   3  parse_tuya_dp_stream         body is the Tuya DP list
//   4  decode_frame                 body = cluster LE16 + ZCL frame
//   5  decode_frame, accept_tuya_data_request = true
// Every buffer handed to a parser is the tail of the input, so it ends where
// the input's heap block ends and ASan sees one byte past.
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    using namespace zhc;
    if (size < 1) return 0;

    const unsigned selector = data[0] % 6;
    std::span<const std::uint8_t> body(data + 1, size - 1);

    // Bounded scratch mirrors the on-device callers; ASan/UBSan catch any
    // OOB write or signed/overflow UB regardless of the (small) sizes here.
    char scratch[256];

    switch (selector) {
        case 0: {
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
            if (parse_report_attributes(body, {}, scratch, sizeof(scratch), out) && out.count > 0)
                fuzz_reached();
            break;
        }
        case 1: {
            FixedPayload<ZHC_FIXED_PAYLOAD_CAP> out{};
            if (parse_read_attr_response(body, {}, scratch, sizeof(scratch), out) && out.count > 0)
                fuzz_reached();
            break;
        }
        case 2: {
            FixedPayload<ZHC_MI_STRUCT_CAP> arena{};
            if (parse_mi_struct(body, scratch, sizeof(scratch), arena)) fuzz_reached();
            break;
        }
        case 3: {
            TuyaDpRecord recs[16];
            std::size_t count = 0;
            (void)parse_tuya_dp_stream(body, std::span<TuyaDpRecord>(recs, 16), count);
            if (count > 0) fuzz_reached();
            break;
        }
        case 4:
        case 5: {
            if (body.size() < 2) break;  // no room for the cluster id
            InboundApsFrame frame{};
            frame.cluster_id = static_cast<std::uint16_t>(body[0] | (body[1] << 8));
            frame.src_endpoint = 1;
            frame.dst_endpoint = 1;
            frame.linkquality = 0xC8;
            frame.data = body.subspan(2);
            DecodedMessage msg{};
            if (!decode_frame(frame, {}, msg, selector == 5)) break;
            fuzz_reached();
            // As tools/fixture_runner.cpp does for a Tuya frame: the DP list
            // sits after the ZCL header and 2 sequence bytes.
            if (msg.family == FrameFamily::TuyaDp) {
                ZclHeader hdr{};
                std::size_t hlen = 0;
                if (parse_zcl_header(frame.data, hdr, hlen) && frame.data.size() >= hlen + 2) {
                    TuyaDpRecord recs[16];
                    std::size_t count = 0;
                    (void)parse_tuya_dp_stream(frame.data.subspan(hlen + 2),
                                               std::span<TuyaDpRecord>(recs, 16), count);
                }
            }
            break;
        }
    }
    return 0;
}
