<!--
SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
SPDX-License-Identifier: Apache-2.0
-->
# Fuzzing the wire-frame parsers (FINDINGS.md F31)

`fuzz_parsers.cpp` fuzzes the hand-rolled walkers in `src/zcl/foundation.cpp`
and the frame orchestrator `decode_frame` (`src/zcl/decoder.cpp`). These decode
attacker-influenced bytes straight off the radio, so they are the highest-value
fuzz target.

The first input byte, modulo 6, selects what runs; the rest (`body`) is the raw
payload. An input "reaches the code" when the parser accepted it and produced
something.

| sel | call | `body` |
|---|---|---|
| 0 | `parse_report_attributes` | the attribute records |
| 1 | `parse_read_attr_response` | the attribute records |
| 2 | `parse_mi_struct` | the Xiaomi `0xFF01` TLV bytes |
| 3 | `parse_tuya_dp_stream` | the Tuya DP list |
| 4 | `decode_frame` | cluster id (LE16) + the ZCL frame |
| 5 | `decode_frame`, `accept_tuya_data_request = true` | cluster id (LE16) + the ZCL frame |

For 4 and 5, a Tuya frame is also walked with `parse_tuya_dp_stream` after the
ZCL header and 2 sequence bytes, as `tools/fixture_runner.cpp` does.

## The gcc replay (every host build)

Each target is also linked with `replay_driver.cpp` into
`zhc_fuzz_replay_<t>`, built with gcc under ASan + UBSan, and runs as the ctest
test `fuzz_replay_<t>`:

```sh
cmake --build build --target zhc_fuzz_replay_parsers
ctest --test-dir build -R fuzz_replay            # seeds + 200 fixed mutations of each
./build/zhc_fuzz_replay_parsers tests/fuzz/seeds/parsers [MUTANTS_PER_SEED=200] [MAX_LEN=65536]
./build/zhc_fuzz_replay_parsers FILE             # one input, once: reproduce a crash
```

It runs every seed, then mutates each one with a PRNG seeded from the seed's
file name, so a run is the same every time. It fails (exit 1, `FAIL: <why>`) on
a missing or empty seed directory, seeds over 64 KB in all, a seed over
`MAX_LEN`, no `ok-*` seed, or an `ok-*` seed that does not reach the code, so a
broken selector or seed path cannot pass quietly. A crashing input is saved to
`$FUZZ_OUT` (default `.`) as `crash-replay-<exe>-<seed>-<k>`.

## Seeds

`seeds/parsers/` is written by `python3 tests/fuzz/gen_seeds.py` (standard
library only; it rewrites `ok-*` and `gen-*` and never touches `regress-*`):

- `ok-*`: one hand-written seed per selector. Each must reach the code.
- `gen-<vendor>-<model>-<fixture>-{frame,frame-dr,walk,mi}`: cut from the
  `frame.hex` of each `tests/fixtures/**/*.json` (`frame`: whole frame for
  selector 4, `frame-dr` the same for selector 5 on a Tuya frame, `walk`: the
  payload for selector 0 or 3, `mi`: the 0xFF01 struct for selector 2).
- `regress-*`: a fuzz finding, committed by hand.

Keep a target's seeds under 64 KB in all.

## libFuzzer (CI, clang)

`-DZHC_FUZZ=ON` builds the libFuzzer targets and compiles `zhc_parser` itself
with `-fsanitize=fuzzer-no-link,address,undefined`, so the code under test
carries the coverage counters and the ASan/UBSan checks. That tree is
clang-only and drops `-Werror` (clang has never compiled the definition
sources); the gcc trees keep it.

```sh
cmake -B build-fuzz -DZHC_FUZZ=ON \
      -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ .
cmake --build build-fuzz --target zhc_fuzz_parsers
mkdir -p corpus/parsers
./build-fuzz/zhc_fuzz_parsers -max_total_time=300 -timeout=10 -max_len=4096 \
    corpus/parsers tests/fuzz/seeds/parsers
```

A crash drops a `crash-*` reproducer in the cwd (`-artifact_prefix=` moves it);
run it through `zhc_fuzz_replay_parsers FILE` with gcc to triage.

CI's job `fuzz-smoke` (`.github/workflows/ci.yml`) checks that every object of
`libzhc_parser.a` is instrumented, runs each target for 60 s from the seeds,
and uploads any crashing, leaking or hanging input as the artifact
`fuzz-smoke-artifacts`. Long campaigns run out-of-band.

## Findings

A replay or CI failure on unmodified code is a bug: copy the saved input to
`seeds/<t>/regress-<short-name>`, fix the root cause, and add a test.
