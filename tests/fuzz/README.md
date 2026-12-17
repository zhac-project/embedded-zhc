<!--
SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
SPDX-License-Identifier: Apache-2.0
-->
# Fuzzing the wire-frame parsers and the Tuya decoder (FINDINGS.md F31)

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

## `fuzz_tuya.cpp`: the Tuya datapoint decoder

Builds a `TuyaDatapointMap` from the input and runs `fz_tuya_datapoints` over the
datapoint stream that follows, so every expander function declared in
`definitions/tuya/*.hpp` (the `tuya_dp_expand_*` family, 62 of them) is reached
with the type, flags, divisor and enum table the input picks. The device-local
expand functions of single device files and of a few helper headers (about 20,
named otherwise) are not part of the target. It links only what
`definitions/tuya/_shared.cpp` needs (`ZHC_TUYA_FUZZ_SRCS` in `CMakeLists.txt`),
not the definitions library.

```
[n-1] [n x 6-byte entry] [DP stream]          n = data[0] % 8 + 1; too short: no run
entry = dp_id | type | flags LE16 | b4 | expander
```

| entry byte | meaning |
|---|---|
| 0 | `dp_id` |
| 1 | `type` = `TuyaDpType(b % 6)` |
| 2-3 | `flags`, any bits |
| 4, bits 0-2 | `divisor` = `{0, 1, 10, 100, 1000, -1, -10, -100}` |
| 4, bit 3 | `divisor_f` = 10.0 |
| 4, bits 4-5 | enum table: none, 2 rows, 4 rows, none |
| 5 | 0 = no expander, else `kExpanders[(b - 1) % kExpanderCount]` |

`kExpanders` pairs each expander with the cfg a definition gives it (a valid
table, key triple, spec ...). It has a row for every expander declared in
`definitions/tuya/*.hpp` (`pj1203a` has four, one per kind); the ctest
`fuzz_tuya_covers_expanders` fails, naming it, when one has no row. New rows go
at the end: a `regress-*` seed names a row by its position. The stream
is the input's tail; each record's value is copied into its own exact-size block
before the decoder sees it. The input reaches the code when `fz_tuya_datapoints`
returns true.

A crash that needs an expander paired with a cfg or table no definition gives it
is a bug in the target: fix `fuzz_tuya.cpp`. Any other type x flags x divisor x
expander combination is in scope, since the decoder must be total over the radio
bytes: that one is a bug in the decoder.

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

A failure in the host tests reproduces with `ctest -R fuzz_replay`
(deterministic) and the saved `crash-replay-*` file (`<exe> FILE`).

The replay targets are built only where the toolchain can link
`-fsanitize=address,undefined` (not MSVC); otherwise configure prints
`fuzz replay: skipped` and the ctest tests do not exist.

## Seeds

`seeds/<t>/` is written by `python3 tests/fuzz/gen_seeds.py` (standard
library only; it rewrites `ok-*` and `gen-*` and never touches `regress-*`).
Every `ok-*` seed must reach the code. `seeds/parsers/`:

- `ok-*`: one hand-written seed per selector (selector 5 twice: a Tuya frame
  from the server, and a device-sent data request, command 0 with the direction
  bit clear).
- `gen-<vendor>-<model>-<fixture>-{frame,frame-dr,walk,mi}`: cut from the
  `frame.hex` of each `tests/fixtures/**/*.json` (`frame`: whole frame for
  selector 4, `frame-dr` the same for selector 5 on a Tuya frame, `walk`: the
  payload for selector 0 or 3, `mi`: the 0xFF01 struct for selector 2).

`seeds/tuya/`:

- `ok-<fixture>` (the datapoints of each Tuya fixture with
  `dp_frame.dps` or a 0xEF00 `frame.hex`, behind a map of one entry per distinct
  dp with the record's type, flags and divisor 0);
- `gen-exp-<NN>-{raw24,raw1,num}` (one datapoint through expander NN: 24 raw
  bytes `00..17`, 1 raw byte `05`, the number 300);
- `gen-flags-{enum,numeric,boolenum,saswell,schedule-day}`: hand-made maps for the
  enum table, the Enum / Numeric / Bool flags, the divisors, the Saswell and the
  old schedule-day codecs, which no fixture reaches; `gen-alarm-xforms`: one
  alarm table record per xform.

In either directory, `regress-*` is a fuzz finding, committed by hand.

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
cmake --build build-fuzz --target zhc_fuzz_parsers zhc_fuzz_tuya
mkdir -p corpus/parsers
./build-fuzz/zhc_fuzz_parsers -max_total_time=300 -timeout=10 -max_len=4096 \
    corpus/parsers tests/fuzz/seeds/parsers
```

The same for `zhc_fuzz_tuya` (its definition sources are compiled with the
sanitizers too):

```sh
mkdir -p corpus/tuya
./build-fuzz/zhc_fuzz_tuya -max_total_time=300 -timeout=10 -max_len=4096 \
    corpus/tuya tests/fuzz/seeds/tuya
```

A crash drops a `crash-*` reproducer in the cwd (`-artifact_prefix=` moves it);
run it through `zhc_fuzz_replay_<t> FILE` with gcc to triage.

CI's job `fuzz-smoke` (`.github/workflows/ci.yml`) checks that every object of
`libzhc_parser.a` and of `zhc_fuzz_tuya`'s definition sources is instrumented,
runs each target for 60 s from the seeds (a failing target does not stop
the others; the job fails at the end), and uploads any crashing, leaking or
hanging input as the artifact `fuzz-smoke-artifacts`. Long campaigns run
out-of-band.

## Findings

A replay or CI failure on unmodified code is a bug: copy the saved input to
`seeds/<t>/regress-<short-name>`, fix the root cause, and add a test.
