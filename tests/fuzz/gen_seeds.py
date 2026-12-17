#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
# SPDX-License-Identifier: Apache-2.0
"""Write the fuzz seeds: tests/fuzz/seeds/<target>/{ok,gen}-*.

ok-*  one hand-written seed per selector; the replay fails if one does not
      reach the code under test.
gen-* cut from tests/fixtures/**/*.json (frame.hex), named
      gen-<vendor>-<model>-<stem>[-frame|-frame-dr|-walk|-mi].
regress-* (a fuzz finding, committed by hand) is never touched.

Standard library only. Run from anywhere:  python3 tests/fuzz/gen_seeds.py
"""
import glob
import json
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
FIXTURES = os.path.join(HERE, "..", "fixtures")
SEEDS = os.path.join(HERE, "seeds")

# fuzz_parsers selector (first byte): see fuzz_parsers.cpp.
PARSERS_OK = {
    "ok-report": "00 00 00 10 01",
    "ok-read": "01 00 00 00 10 01",
    "ok-mi-struct": "02 01 21 A8 0B 03 28 1D 05 21 12 00",
    "ok-tuya-stream": "03 01 01 00 01 01",
    "ok-decode": "04 06 00 18 01 0A 00 00 10 01",
    "ok-decode-tuya": "05 00 EF 09 01 02 00 01 01 02 00 04 00 00 00 FE",
}


def fixtures():
    """Yield (name stem, cluster, frame bytes) for every fixture with frame.hex."""
    for path in sorted(glob.glob(os.path.join(FIXTURES, "**", "*.json"), recursive=True)):
        with open(path) as f:
            frame = json.load(f).get("frame") or {}
        if "hex" not in frame:
            continue
        rel = os.path.relpath(path, FIXTURES)[: -len(".json")]
        stem = re.sub(r"[^A-Za-z0-9]", "-", "gen-" + rel.replace(os.sep, "-"))
        yield stem, int(frame["cluster"], 16), bytes.fromhex(frame["hex"])


def parsers():
    seeds = {n: bytes.fromhex(h) for n, h in PARSERS_OK.items()}
    for stem, cluster, frame in fixtures():
        hlen = 5 if frame[0] & 0x04 else 3          # manufacturer code adds 2 bytes
        cmd = frame[hlen - 1]
        payload = frame[hlen:]
        foundation = not frame[0] & 0x03            # frame type bits: 0 = profile-wide
        seeds[stem + "-frame"] = b"\x04" + cluster.to_bytes(2, "little") + frame
        if cluster == 0xEF00:
            seeds[stem + "-frame-dr"] = b"\x05" + cluster.to_bytes(2, "little") + frame
        if foundation and cmd == 0x0A:                 # AttributeReport
            seeds[stem + "-walk"] = b"\x00" + payload
            if payload[:3] == b"\x01\xff\x42" and len(payload) > 3:   # attr 0xFF01, octet string
                seeds[stem + "-mi"] = b"\x02" + payload[4:4 + payload[3]]
        elif cluster == 0xEF00 and cmd in (0x01, 0x02):  # Tuya DP list after 2 sequence bytes
            seeds[stem + "-walk"] = b"\x03" + payload[2:]
    return seeds


TARGETS = {"parsers": parsers}


def main():
    for t, make in TARGETS.items():
        d = os.path.join(SEEDS, t)
        os.makedirs(d, exist_ok=True)
        for old in glob.glob(os.path.join(d, "ok-*")) + glob.glob(os.path.join(d, "gen-*")):
            os.remove(old)
        seeds = make()
        for name, data in seeds.items():
            with open(os.path.join(d, name), "wb") as f:
                f.write(data)
        print("%s: %d seeds, %d bytes" % (t, len(seeds), sum(map(len, seeds.values()))))


if __name__ == "__main__":
    main()
