#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
# SPDX-License-Identifier: Apache-2.0
"""Write the fuzz seeds: tests/fuzz/seeds/<target>/{ok,gen}-*.

ok-*  parsers: one hand-written seed per selector; tuya: one per Tuya fixture
      with datapoints (dp_frame.dps, or a 0xEF00 frame.hex). The replay fails
      if one does not reach the code under test.
gen-* parsers: cut from tests/fixtures/**/*.json (frame.hex), named
      gen-<vendor>-<model>-<stem>[-frame|-frame-dr|-walk|-mi].
      tuya: gen-exp-<NN>-{raw24,raw1,num}, one datapoint through expander NN.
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
    # Selector 5's data-request path: Tuya cmd 0x00 with the direction bit clear
    # (frame control 0x01), which decode_frame reads as a DP frame only here.
    "ok-decode-tuya-data-request": "05 00 EF 01 05 00 00 01 01 01 00 01 01",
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


# fuzz_tuya input: [n-1] [n x entry] [DP stream], entry = dp, type, flags LE16,
# b4 (divisor / divisor_f / enum table), expander (0 = none). See fuzz_tuya.cpp.
TUYA_HEADERS = [os.path.join(HERE, "..", "..", "definitions", "tuya", h + ".hpp")
                for h in ("_shared", "dp_extra", "raw_write")]
RAW, NUMERIC = 0, 2


def tuya_input(entries, stream):
    return bytes([len(entries) - 1]) + b"".join(entries) + stream


def tuya_expanders():
    """The expanders the three headers declare, as fuzz_tuya_covers_expanders reads them."""
    names = set()
    for h in TUYA_HEADERS:
        with open(h) as f:
            names.update(re.findall(r"bool (tuya_dp_expand_[a-z0-9_]*)\(", f.read()))
    return sorted(names)


def tuya_ok_streams():
    """Yield (name, [(dp, type)], stream) for each Tuya fixture with datapoints."""
    for path in sorted(glob.glob(os.path.join(FIXTURES, "**", "*.json"), recursive=True)):
        with open(path) as f:
            doc = json.load(f)
        frame = doc.get("frame") or {}
        rel = os.path.relpath(path, FIXTURES)[: -len(".json")]
        name = re.sub(r"[^A-Za-z0-9]", "-", "ok-" + rel.replace(os.sep, "-"))
        if "dp_frame" in doc:
            dps = [(d["dp"], d["type"], bytes.fromhex(d["value_hex"])) for d in doc["dp_frame"]["dps"]]
        elif frame.get("hex") and int(frame["cluster"], 16) == 0xEF00:
            raw = bytes.fromhex(frame["hex"])
            body = raw[(5 if raw[0] & 0x04 else 3):][2:]       # after the ZCL header and 2 sequence bytes
            dps = []
            while len(body) >= 4:
                n = int.from_bytes(body[2:4], "big")
                dps.append((body[0], body[1], body[4:4 + n]))
                body = body[4 + n:]
        else:
            continue
        stream = b"".join(bytes([dp, t]) + len(v).to_bytes(2, "big") + v for dp, t, v in dps)
        yield name, [(dp, t) for dp, t, _ in dps], stream


def tuya():
    seeds = {}
    for name, dps, stream in tuya_ok_streams():
        distinct = list(dict(dps).items())[:8]     # one map entry per distinct dp, the record's type, the rest zero
        seeds[name] = tuya_input([bytes([dp, t, 0, 0, 0, 0]) for dp, t in distinct], stream)
    for nn in range(1, len(tuya_expanders()) + 1):
        for tag, t, value in (("raw24", RAW, bytes(range(24))), ("raw1", RAW, b"\x05"),
                              ("num", NUMERIC, bytes.fromhex("0000012C"))):
            stream = bytes([1, t]) + len(value).to_bytes(2, "big") + value
            seeds["gen-exp-%02d-%s" % (nn, tag)] = tuya_input([bytes([1, t, 0, 0, 0, nn])], stream)
    return seeds


TARGETS = {"parsers": parsers, "tuya": tuya}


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
