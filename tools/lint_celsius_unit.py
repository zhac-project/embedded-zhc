#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
# SPDX-License-Identifier: Apache-2.0
"""Guard: a Celsius unit is spelled "°C", never the bare ASCII "C".

Why this exists
---------------
Half the temperature exposes (827 units in 543 definitions, 2026-10-03) were
declared with unit "C" while the other half used "°C", as z2m's
`e.temperature()` does. The hub's web UI and the cloud print the unit as
given, so an air-quality sensor read "25.4 C", and the Home Assistant bridge
passes it on as `unit_of_measurement`, which Home Assistant does not accept
for a temperature sensor.

Three shapes carry the unit:

    {"temperature", ExposeType::Numeric, Access::State, "C", nullptr, ...}
    {"local_temperature", ExposeType::Numeric, Access::State,
      "C", nullptr, ...}                       (continuation line)
    static constexpr const char* unit = "C";   (modern-extend option struct)

`"\\xC2\\xB0""C"` and a literal "°C" both pass.

Since W6-T6b fix round 1 also:
  * any double-encoded UTF-8 ("Â°C", "Ã©" …: U+00C2 / U+00C3 followed by a
    U+0080..U+00BF character) anywhere in a definition fails — HS2WL shipped
    "Â°C";
  * a Numeric expose whose name holds "temperature" fails when its unit
    spells Celsius any other way than "°C" / "℃" (e.g. "  C", z2m's own typo
    on five Tuya thermostats).

    python3 tools/lint_celsius_unit.py [definitions_dir]

Exit 0 when no definition uses the bare "C".
"""
import pathlib
import re
import sys

ACCESS = r'(?:::zhc::)?Access::\w+(?:\s*\|\s*(?:::zhc::)?Access::\w+)*'
EXPOSE = re.compile(r'ExposeType::\w+,\s*' + ACCESS + r',\s*"C",')
CONT_PREV = re.compile(r'ExposeType::\w+,\s*' + ACCESS + r',\s*$')
CONT = re.compile(r'^\s*"C",')
OPTS = re.compile(r'\bunit\s*=\s*"C"')
MOJIBAKE = re.compile('[\u00c2\u00c3][\u0080-\u00bf]')
TEMP_UNIT = re.compile(r'\{\s*"[a-z0-9_]*temperature[a-z0-9_]*",\s*(?:::zhc::)?ExposeType::Numeric,\s*' + ACCESS +
                       r',\s*"([^"]*)"')
# The escaped spellings of the degree sign, as written in definitions.
DEGREE = re.compile(r'"\\x[cC]2\\x[bB]0""C"|"\\u00[bB]0C"')


def bad_line(line):
    """Why this definition line is wrong, or None."""
    if MOJIBAKE.search(line):
        return 'double-encoded UTF-8'
    if EXPOSE.search(line) or OPTS.search(line):
        return 'bare "C"'
    m = TEMP_UNIT.search(DEGREE.sub('"°C"', line))
    if m and 'C' in m.group(1) and m.group(1) not in ('°C', '℃'):
        return 'Celsius not spelled "°C"'
    return None


def _selftest():
    ok = '{"temperature", ExposeType::Numeric, Access::State, "°C", nullptr},'
    assert bad_line(ok) is None
    assert bad_line(ok.replace('"°C"', '"\\xC2\\xB0""C"')) is None
    assert bad_line(ok.replace('"°C"', '"℃"')) is None
    assert bad_line(ok.replace('"°C"', '"°F"')) is None
    assert bad_line(ok.replace('"°C"', '"C"')) == 'bare "C"'
    assert bad_line(ok.replace('"°C"', '"  C"')) == 'Celsius not spelled "°C"'
    assert bad_line(ok.replace('"°C"', '"\u00c2\u00b0C"')) == 'double-encoded UTF-8'
    assert bad_line('{"unit", ExposeType::Enum, Access::State, nullptr, "sans unité"},') is None


def main():
    _selftest()
    root = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else
                        pathlib.Path(__file__).resolve().parent.parent / 'definitions')
    bad = []
    for path in sorted(root.rglob('*.[ch]pp')):
        lines = path.read_text(encoding='utf-8').split('\n')
        for i, line in enumerate(lines):
            cont = i > 0 and CONT.match(line) and CONT_PREV.search(lines[i - 1])
            why = 'bare "C"' if cont else bad_line(line)
            if why:
                bad.append(f'{path.relative_to(root.parent)}:{i + 1}: {why}: {line.strip()}')
    for b in bad[:40]:
        print(b)
    if bad:
        print(f'\n{len(bad)} wrong unit string(s); spell Celsius "°C".')
        return 1
    print('every Celsius unit is "°C"')
    return 0


if __name__ == '__main__':
    sys.exit(main())
