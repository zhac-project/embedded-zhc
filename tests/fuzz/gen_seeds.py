#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
# SPDX-License-Identifier: Apache-2.0
"""Write the fuzz seeds: tests/fuzz/seeds/<target>/{ok,gen}-*.

ok-*  parsers: one hand-written seed per selector; tuya: one per Tuya fixture
      with datapoints (dp_frame.dps, or a 0xEF00 frame.hex). The replay fails
      if one does not reach the code under test.
gen-* parsers: cut from tests/fixtures/**/*.json (frame.hex), named
      gen-<vendor>-<model>-<stem>[-frame|-frame-dr|-walk|-mi].
      tuya: gen-exp-<NN>-{raw24,raw1,num}, one datapoint through row NN of
      kExpanders; gen-flags-* / gen-alarm-xforms, hand-made maps for the
      enum, flag and alarm paths that no fixture or expander seed reaches.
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
TUYA_DIR = os.path.join(HERE, "..", "..", "definitions", "tuya")
TUYA_TARGET = os.path.join(HERE, "fuzz_tuya.cpp")
RAW, BOOL, NUMERIC, ENUM = 0, 1, 2, 4
ENUM2, ENUM4 = 0x10, 0x20          # b4 bits 4-5: the 2-row and the 4-row table of fuzz_tuya.cpp
DIV_FLOAT, DIV_100, DIV_NEG10 = 0x08, 3, 6   # b4: divisor_f 10.0, divisor 100, divisor -10


def tuya_input(entries, stream):
    return bytes([len(entries) - 1]) + b"".join(entries) + stream


def entry(dp, typ, flags=0, b4=0, expander=0):
    return bytes([dp, typ, flags & 0xFF, flags >> 8, b4, expander])


def record(dp, typ, value):
    return bytes([dp, typ]) + len(value).to_bytes(2, "big") + value


def tuya_expanders():
    """The expanders the headers declare, as fuzz_tuya_covers_expanders reads them."""
    names = set()
    for h in sorted(glob.glob(os.path.join(TUYA_DIR, "*.hpp"))):
        with open(h) as f:
            names.update(re.findall(r"bool (tuya_dp_expand_[a-z0-9_]*)\(", f.read()))
    return sorted(names)


def tuya_rows():
    """The kExpanders rows of fuzz_tuya.cpp, in order: row NN-1 is the expander byte NN."""
    with open(TUYA_TARGET) as f:
        rows = re.findall(r"^\s*\{&(tuya_dp_expand_[a-z0-9_]*),", f.read(), re.M)
    missing = set(tuya_expanders()) - set(rows)
    assert not missing, "no kExpanders row for %s" % sorted(missing)
    return rows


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
        stream = b"".join(record(dp, t, v) for dp, t, v in dps)
        yield name, [(dp, t) for dp, t, _ in dps], stream


# Hand-made maps for the dispatch that no fixture and no expander seed reaches
# (_shared.cpp emit_from_entry): each is a few entries and one record per entry.
def tuya_flag_seeds(rows):
    alarm = rows.index("tuya_dp_expand_alarm_set") + 1
    seeds = {}
    seeds["gen-flags-enum"] = tuya_input(
        [entry(1, ENUM, 0, ENUM4), entry(2, ENUM, 0x400, ENUM4),       # a hit; the fallback word (the last row)
         entry(3, ENUM, 0x10, ENUM4), entry(4, ENUM, 0x11, ENUM4),     # EnumBool; EnumBool + InvertBool on a miss
         entry(5, ENUM, 0, 0), entry(6, ENUM, 0, ENUM4)],              # no table (the value passes); unmapped
        record(1, ENUM, b"\x02") + record(2, ENUM, b"\x09") + record(3, ENUM, b"\x01") +
        record(4, ENUM, b"\x09") + record(5, ENUM, b"\x03") + record(6, ENUM, b"\x07"))
    seeds["gen-flags-numeric"] = tuya_input(
        [entry(1, NUMERIC, 0x40, ENUM4), entry(2, NUMERIC, 0x440, ENUM4),   # NumericLookup: a hit; the fallback
         entry(3, NUMERIC, 0x40, ENUM4), entry(4, NUMERIC, 0x100),          # a miss; Signed8
         entry(5, NUMERIC, 0x200, 2), entry(6, NUMERIC, 0x02, DIV_100),     # Signed16 / 10; InvertPosition / 100
         entry(7, NUMERIC, 0, DIV_FLOAT), entry(8, NUMERIC, 0, DIV_NEG10)], # divisor_f; divisor -10
        record(1, NUMERIC, bytes.fromhex("00000001")) + record(2, NUMERIC, bytes.fromhex("00000063")) +
        record(3, NUMERIC, bytes.fromhex("00000063")) + record(4, NUMERIC, bytes.fromhex("000000F0")) +
        record(5, NUMERIC, bytes.fromhex("0001FFF6")) + record(6, NUMERIC, bytes.fromhex("00000032")) +
        record(7, NUMERIC, bytes.fromhex("00000064")) + record(8, NUMERIC, bytes.fromhex("00000005")))
    seeds["gen-flags-boolenum"] = tuya_input(
        [entry(1, BOOL, 0x08, ENUM2), entry(2, BOOL, 0x09, ENUM2),     # BoolEnum; BoolEnum + InvertBool
         entry(3, BOOL, 0x01), entry(4, BOOL), entry(5, BOOL)],        # InvertBool; a bool sent as an enum / a number
        record(1, BOOL, b"\x01") + record(2, BOOL, b"\x01") + record(3, BOOL, b"\x01") +
        record(4, ENUM, b"\x01") + record(5, NUMERIC, bytes.fromhex("00000001")))
    seeds["gen-flags-saswell"] = tuya_input(      # mode 4, then four periods; the last two are equal, so three print
        [entry(123, RAW, 0x80)],
        record(123, RAW, bytes.fromhex("04" "01E000C8" "025800D2" "032000B4" "032000B4")))
    seeds["gen-flags-schedule-day"] = tuya_input(  # 4 x [hour, minute, temperature * 2]
        [entry(17, RAW, 0x04)],
        record(17, RAW, bytes.fromhex("060028" "0C1E2A" "120024" "161E20")))
    seeds["gen-alarm-xforms"] = tuya_input(        # kAlarms: id 4 BaudExp, 9 DataFormat, 8 Div10, 12 Div2
        [entry(1, RAW, 0, 0, alarm)],
        record(1, RAW, bytes.fromhex("04010002" "09010051" "0801000A" "0C010004")))
    return seeds


def tuya():
    rows = tuya_rows()
    seeds = {}
    for name, dps, stream in tuya_ok_streams():
        distinct = list(dict(dps).items())[:8]     # one map entry per distinct dp, the record's type, the rest zero
        seeds[name] = tuya_input([entry(dp, t) for dp, t in distinct], stream)
    for nn in range(1, len(rows) + 1):
        for tag, t, value in (("raw24", RAW, bytes(range(24))), ("raw1", RAW, b"\x05"),
                              ("num", NUMERIC, bytes.fromhex("0000012C"))):
            seeds["gen-exp-%02d-%s" % (nn, tag)] = tuya_input([entry(1, t, 0, 0, nn)], record(1, t, value))
    seeds.update(tuya_flag_seeds(rows))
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
