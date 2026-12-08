#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
# SPDX-License-Identifier: Apache-2.0
"""
Fingerprint-collision audit for the ZHAC registry.

Walks every `definitions/<ns>/[generated/]*.cpp`, extracts
(zigbee_models, manufacturer_names, fz/tz/cfg/exposes axes), and
reports any case where two cpps claim the same matcher key without a
manu-name disambiguator — or where the first-found cpp for a
collision has fewer wired axes than a later candidate.

Exits non-zero when any real collision is found (same key, no manu
disambiguation). Soft warnings go to stderr but don't fail.

Cross-vendor plain modelIDs also fail: a modelID listed in `zigbee_models`
of defs (no manufacturer gating) of different `.vendor` strings must be in
tools/collision_allowlist.txt (`modelID<TAB>reason`, `#` comments), with
the upstream reason. Allowlist lines without a reason and entries that no
longer collide fail too. A modelID held only as a `FingerprintPair`, or on
a manufacturer-gated def, is never a plain claim.

Probe-diff mode (--probe-diff REF): resolve every z2m probe (the oracle's
zigbeeModels with no manufacturer and its fingerprint pairs) through the
hub's full match order (find_definition passes 0, 1, 1b, 2, 2b, 2c, 3 incl.
the substring fallback) on this tree and on `git archive REF`, and list every
probe whose resolved definition changed. Definitions built by a macro are
read after running the preprocessor on their file (g++ -E). Moves between
two definitions are what owners notice (keys / binds change); they exit
non-zero unless --report-only.

Run:
    python3 embedded/zhc/tools/audit_collisions.py [--root DIR] [--allowlist FILE]
    python3 embedded/zhc/tools/audit_collisions.py --probe-diff BASE_REF [--report-only]
"""
from __future__ import annotations
import argparse
import json
import os
import re
import subprocess
import sys
import tarfile
import tempfile
from pathlib import Path
from collections import defaultdict

ROOT = Path(__file__).resolve().parent.parent / "definitions"
ALLOWLIST = Path(__file__).resolve().parent / "collision_allowlist.txt"

STR_LIT = r'"(?:[^"\\]|\\.)*"'     # one C string literal, escapes kept raw
ARR_RE = re.compile(
    r"(?:constexpr\s+)?const\s+char\s*\*(?:\s+const)?\s+"
    rf"(\w+)\s*\[\s*\]\s*=\s*\{{((?:{STR_LIT}|[^}}\"])*)\}}",
)
ELEM_RE = re.compile(rf"(?:{STR_LIT}\s*)+")   # adjacent literals = one element
PAIR_ARR_RE = re.compile(
    r"(?:constexpr\s+)?(?:const\s+)?FingerprintPair\s+(\w+)\s*\[\s*\]\s*=\s*"
    r"\{(.*?)\}\s*;", re.DOTALL)
# A FingerprintPair row: {"model", "manufacturer"}, {"model", nullptr} (any manufacturer) or either with a third
# member `&layout` (endpoint layout: matches only with the device's endpoints, which probes never carry).
PAIR_RE = re.compile(
    rf'\{{\s*"((?:[^"\\]|\\.)*)"\s*,\s*(?:"((?:[^"\\]|\\.)*)"|(nullptr))\s*(,\s*&\s*\w+\s*)?\}}')
FIELD_PTR_RE = re.compile(r"\.(\w+)\s*=\s*([A-Za-z_][A-Za-z0-9_]*)")
MODEL_RE     = re.compile(r'\.model\s*=\s*"([^"]+)"')
VENDOR_RE    = re.compile(r'\.vendor\s*=\s*"([^"]*)"')
DEF_RE       = re.compile(r"extern const PreparedDefinition (kDef\w+)")


def extract_cpp(cpp: Path) -> list[dict]:
    """One info dict per `extern const PreparedDefinition kDef*` in the file
    (some cpps hold several). Arrays are file-wide; fields are read from the
    def's own initializer only."""
    t = cpp.read_text(errors="replace")
    arrays = {}
    for m in ARR_RE.finditer(t):
        # C joins adjacent literals: "a" "\xBD" "b" is the single string a\xBDb.
        vals = ["".join(re.findall(r'"((?:[^"\\]|\\.)*)"', e))
                for e in ELEM_RE.findall(m.group(2))]
        vals = [v for v in vals if v]
        if vals:
            arrays[m.group(1)] = vals

    pair_arrays = {m.group(1): PAIR_RE.findall(m.group(2))
                   for m in PAIR_ARR_RE.finditer(t)}
    # Plain pairs (Pass 0) and any-manufacturer model rows (the plain-model passes); layout rows dropped.
    any_manu_arrays = {k: [r[0] for r in v if r[2] and not r[3]] for k, v in pair_arrays.items()}
    pair_arrays = {k: [(r[0], r[1]) for r in v if not r[2] and not r[3]] for k, v in pair_arrays.items()}

    starts = list(DEF_RE.finditer(t))
    out = []
    for i, dm in enumerate(starts):
        seg = t[dm.start(): starts[i + 1].start() if i + 1 < len(starts)
                else len(t)]
        info = _extract_def(cpp, dm.group(1), seg, arrays, pair_arrays)
        m = re.search(r"\.fingerprints\s*=\s*([A-Za-z_]\w*)", seg)
        info["any_manu"] = any_manu_arrays.get(m.group(1), []) if m else []
        out.append(info)
    return out


def _extract_def(cpp: Path, sym: str, t: str, arrays: dict,
                 pair_arrays: dict) -> dict:
    def arr(field: str, table=arrays) -> list:
        for m in FIELD_PTR_RE.finditer(t):
            if m.group(1) == field:
                return table.get(m.group(2), [])
        return []

    def has(field: str) -> bool:
        m = re.search(rf"\.{field}\s*=\s*[^n0]", t)
        return bool(m)

    def nullptr(field: str) -> bool:
        return bool(re.search(rf"\.{field}\s*=\s*nullptr", t))

    axes = {
        "fz":       has("from_zigbee") and not nullptr("from_zigbee"),
        "tz":       has("to_zigbee")   and not nullptr("to_zigbee"),
        "cfg":      (has("configure")  and not nullptr("configure"))
                    or ("bindings_count" in t and
                        not re.search(r"bindings_count\s*=\s*0\b", t))
                    or ("reports_count"  in t and
                        not re.search(r"reports_count\s*=\s*0\b",  t)),
        "exposes":  (has("exposes") and not nullptr("exposes") and
                     not re.search(r"exposes_count\s*=\s*0\b", t)),
    }
    model_m = MODEL_RE.search(t)
    vendor_m = VENDOR_RE.search(t)
    prefix_m = re.search(
        r"\.manufacturer_name_prefix\s*=\s*(?!nullptr\b|NULL\b|0\b)[^\s,}]", t)
    manu = arr("manufacturer_names")
    return {
        "path":              cpp,
        "sym":               sym,
        "zigbee_models":     arr("zigbee_models"),
        "manufacturer_names": manu,
        "gated":             bool(manu or prefix_m),
        "fingerprints":      arr("fingerprints", pair_arrays),
        "vendor_name":       vendor_m.group(1) if vendor_m else "",
        "model":             model_m.group(1) if model_m else "",
        "axes":              axes,
        "axes_count":        sum(axes.values()),
    }


def _registry_symbol_order(ns_dir: Path) -> list[str]:
    """Return kDef* symbols in the order they appear in the vendor's
    registry.cpp — this matches runtime `find_definition` traversal."""
    reg = ns_dir / "registry.cpp"
    if not reg.exists(): return []
    txt = reg.read_text(errors="replace")
    # Match `    &kDefXXX,` lines within the registry array body.
    return re.findall(r"&(kDef\w+)\s*,", txt)


def _adapter_vendor_order() -> list[str]:
    """Parse zhc_adapter.cpp's merge_registries() so the audit
    mirrors the exact order used at runtime. Falls back to filesystem
    alpha order when the file cannot be parsed.

    Post-split layout: zhc_adapter lives in the sibling `zhac-components`
    repo. From `embedded-zhc/tools/audit_collisions.py`, the sibling
    sits at `../../../zhac-components/components/zhc_adapter/src/`. The
    env var `ZHC_ADAPTER_CPP` overrides for users with non-standard
    workspace layouts."""
    env_override = os.environ.get("ZHC_ADAPTER_CPP")
    if env_override:
        adapter = Path(env_override)
    else:
        adapter = (Path(__file__).resolve().parent.parent.parent
                    / "zhac-components" / "components" / "zhc_adapter"
                    / "src" / "zhc_adapter.cpp")
    if not adapter.exists():
        return sorted(d.name for d in ROOT.iterdir()
                       if d.is_dir() and not d.name.startswith("_"))
    txt = adapter.read_text(errors="replace")
    # Match `add(zhc::devices::<ns>::k<Name>Registry,`
    order = re.findall(r"add\(\s*zhc::devices::(\w+)::", txt)
    # Keep first occurrence order, drop duplicates.
    seen, out = set(), []
    for ns in order:
        if ns in seen: continue
        seen.add(ns); out.append(ns)
    # Tier E aggregator — include the remaining vendors alphabetically.
    tail = sorted(d.name for d in ROOT.iterdir()
                   if d.is_dir() and not d.name.startswith("_") and
                   d.name not in seen)
    return out + tail


def scan() -> tuple[list[dict], dict[str, str]]:
    """Enumerate every cpp and return (ordered_infos, sym→vendor)."""
    sym_to_info: dict[str, dict] = {}
    sym_to_vendor: dict[str, str] = {}
    for cpp in ROOT.rglob("*.cpp"):
        name = cpp.name
        if name in ("registry.cpp", "_shared.cpp"): continue
        if name.startswith("_"): continue
        for info in extract_cpp(cpp):
            if not (info["zigbee_models"] or info["manufacturer_names"]
                    or info["fingerprints"] or info["any_manu"]):
                continue
            sym_to_info[info["sym"]] = info
            sym_to_vendor[info["sym"]] = cpp.relative_to(ROOT).parts[0]

    vendor_order = _adapter_vendor_order()
    ordered = []
    for ns in vendor_order:
        ns_dir = ROOT / ns
        if not ns_dir.is_dir(): continue
        for sym in _registry_symbol_order(ns_dir):
            info = sym_to_info.get(sym)
            if info:
                info["vendor"] = ns
                ordered.append(info)
    return ordered, sym_to_vendor


# ── probe-diff mode ─────────────────────────────────────────────────
ORACLE = (Path(__file__).resolve().parent.parent.parent / "zhac-tools" / "parity"
          / "z2m_oracle" / "z2m_exposes.json")
PREFIX_RE = re.compile(r'\.manufacturer_name_prefix\s*=\s*"((?:[^"\\]|\\.)*)"')


def _macro_built(t: str) -> bool:
    """A #define whose body (with continuation lines) names PreparedDefinition."""
    lines = t.split("\n")
    i = 0
    while i < len(lines):
        if lines[i].lstrip().startswith("#define"):
            body = [lines[i]]
            while body[-1].endswith("\\") and i + 1 < len(lines):
                i += 1
                body.append(lines[i])
            if "PreparedDefinition" in "\n".join(body):
                return True
        i += 1
    return False


def _expanded(cpp: Path, repo: Path) -> str | None:
    """The file's own lines after the preprocessor (headers dropped)."""
    r = subprocess.run(["g++", "-E", "-x", "c++", "-std=c++20", "-I", str(repo), "-I", str(repo / "include"),
                        str(cpp)], capture_output=True, text=True, errors="replace")
    if r.returncode != 0:
        return None
    keep, cur = [], None
    for line in r.stdout.split("\n"):
        m = re.match(r'# \d+ "([^"]*)"', line)
        if m:
            cur = m.group(1)
            continue
        if cur == str(cpp):
            keep.append(line)
    return "\n".join(keep)


def _unescape(raw: str) -> str:
    try:
        return raw.encode("latin-1", "backslashreplace").decode("unicode_escape").encode("latin-1").decode(
            "utf-8", "replace")
    except Exception:
        return raw


def scan_registry(root: Path) -> list[dict]:
    """Every registered definition in the hub's order, macro-built ones included."""
    repo = root.parent
    by_key: dict[tuple, dict] = {}
    for cpp in root.rglob("*.cpp"):
        if cpp.name in ("registry.cpp", "_shared.cpp") or cpp.name.startswith("_"):
            continue
        t = cpp.read_text(errors="replace")
        if _macro_built(t):
            x = _expanded(cpp, repo)
            if x is not None:
                tmp = Path(tempfile.mkstemp(suffix=".cpp")[1])
                tmp.write_text(x)
                infos = extract_cpp(tmp)
                tmp.unlink()
                for info in infos:
                    info["path"] = cpp
                t = None
            else:
                print(f"warn: preprocessor failed on {cpp}", file=sys.stderr)
        infos = extract_cpp(cpp) if t is not None else infos
        ns = cpp.relative_to(root).parts[0]
        src = cpp.read_text(errors="replace") if t is None else t
        for info in infos:
            pm = PREFIX_RE.search(src)
            info["prefix"] = _unescape(pm.group(1)) if pm and info["gated"] and not info["manufacturer_names"] else None
            info["zigbee_models"] = [_unescape(z) for z in info["zigbee_models"]]
            info["manufacturer_names"] = [_unescape(z) for z in info["manufacturer_names"]]
            info["fingerprints"] = [(_unescape(a), _unescape(b)) for a, b in info["fingerprints"]]
            info["any_manu"] = [_unescape(z) for z in info["any_manu"]]
            by_key[(ns, info["sym"])] = info
    global ROOT
    saved, ROOT = ROOT, root
    try:
        order = _adapter_vendor_order()
    finally:
        ROOT = saved
    out = []
    for ns in order:
        for sym in _registry_symbol_order(root / ns):
            info = by_key.get((ns, sym))
            if info:
                info["vendor"] = ns
                out.append(info)
    return out


TWIN = ("_TZE2841000000_", "_TZE28C1000000_")
LEGACY = ("_TZE284_", "_TZE204_", "_TZE200_")


def resolve(defs: list[dict], model: str, manu: str | None) -> dict | None:
    """find_definition (src/runtime/definition_runtime.cpp), pass for pass."""
    def tuya(d): return bool(d["gated"])
    def exact(d): return model in d["zigbee_models"]
    def ci(d): return model.lower() in (z.lower() for z in d["zigbee_models"])
    def manu_ok(d, m):
        if not d["gated"]: return True
        if not m: return False
        if d["manufacturer_names"]: return m in d["manufacturer_names"]
        return bool(d["prefix"]) and m.startswith(d["prefix"])
    if manu:
        for d in defs:
            if (model, manu) in d["fingerprints"]: return d
    for d in defs:
        if tuya(d) and exact(d) and manu_ok(d, manu): return d
    if manu:
        for tp in TWIN:
            if manu.startswith(tp):
                sfx = manu[len(tp):]
                for lp in LEGACY:
                    for d in defs:
                        if tuya(d) and exact(d) and manu_ok(d, lp + sfx): return d
                break
    for d in defs:
        if (not tuya(d) and exact(d)) or model in d["any_manu"]: return d
    if model != "TS0601":
        for d in defs:
            if tuya(d) and exact(d) and manu_ok(d, manu): return d
    for d in defs:
        if (not tuya(d) and ci(d)) or model.lower() in (z.lower() for z in d["any_manu"]): return d
    for d in defs:
        if tuya(d) and ci(d) and manu_ok(d, manu): return d
    best, score = None, 0
    for d in defs:
        for z in ([] if tuya(d) else d["zigbee_models"]) + d["any_manu"]:
            if len(z.encode()) < 5 or "�" in z or z not in model: continue
            if len(z.encode()) > score: best, score = d, len(z.encode())
    return best


def probes() -> list[tuple[str, str | None, str]]:
    o = json.loads(ORACLE.read_text())
    rows = o if isinstance(o, list) else list(o.values())
    out = []
    for r in rows:
        for z in r.get("zigbeeModel") or []:
            out.append((z, None, r["model"]))
        for fp in r.get("fingerprint") or []:
            if fp and fp[0]:
                out.append((fp[0], fp[1] if len(fp) > 1 else None, r["model"]))
    return sorted(set(out), key=lambda p: (p[0], p[1] or "", p[2]))


def probe_diff(base_ref: str, report_only: bool) -> int:
    repo = ROOT.parent
    head_defs = scan_registry(ROOT)
    with tempfile.TemporaryDirectory() as tmp:
        arch = subprocess.run(["git", "-C", str(repo), "archive", base_ref, "definitions", "include"],
                              capture_output=True, check=True).stdout
        tar_path = Path(tmp) / "base.tar"
        tar_path.write_bytes(arch)
        with tarfile.open(tar_path) as tf:
            tf.extractall(tmp)
        base_defs = scan_registry(Path(tmp) / "definitions")
    def name(d): return f"{d['model']} ({d['vendor']}/{d['sym']})" if d else "-"
    moved, lost, gained = [], [], []
    for model, manu, z2m_model in probes():
        b, h = resolve(base_defs, model, manu), resolve(head_defs, model, manu)
        bk = (b["vendor"], b["sym"]) if b else None
        hk = (h["vendor"], h["sym"]) if h else None
        if bk == hk: continue
        row = (model, manu or "", z2m_model, name(b), name(h))
        (gained if b is None else lost if h is None else moved).append(row)
    print(f"probe-diff {base_ref}..worktree: {len(base_defs)} -> {len(head_defs)} registered definitions; "
          f"{len(moved)} moved, {len(lost)} lost, {len(gained)} newly resolved")
    for title, rows in (("MOVED", moved), ("LOST", lost), ("NEWLY RESOLVED", gained)):
        for m, mn, z, b, h in rows:
            print(f"{title}\t{m!r}\t{mn!r}\tz2m {z}\t{b} -> {h}")
    return 0 if report_only or not (moved or lost) else 1


def load_allowlist(path: Path) -> tuple[dict[str, str], list[str]]:
    """Parse `modelID<TAB>reason` lines (`#` comments and blanks skipped).
    Returns ({modelID: reason}, errors). A missing file is an empty list."""
    allow: dict[str, str] = {}
    errs: list[str] = []
    if not path.exists():
        return allow, errs
    for n, line in enumerate(path.read_text().splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        model, _, reason = line.partition("\t")
        if not reason.strip():
            errs.append(f"allowlist line {n}: {model!r} has no reason")
        elif model in allow:
            errs.append(f"allowlist line {n}: {model!r} listed twice")
        else:
            allow[model] = reason.strip()
    return allow, errs


def main(argv=None):
    global ROOT
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[1])
    ap.add_argument("--root", type=Path, default=ROOT,
                    help="definitions/ directory to scan")
    ap.add_argument("--allowlist", type=Path, default=ALLOWLIST,
                    help="cross-vendor plain modelID allowlist")
    ap.add_argument("--probe-diff", metavar="REF",
                    help="list z2m probes whose resolved definition differs from git REF")
    ap.add_argument("--report-only", action="store_true",
                    help="with --probe-diff: exit 0 even when probes moved")
    args = ap.parse_args(argv)
    ROOT = args.root.resolve()
    if args.probe_diff:
        return probe_diff(args.probe_diff, args.report_only)

    defs, sym_to_vendor = scan()
    print(f"scanned {len(defs)} device cpps", file=sys.stderr)

    # Bucket by (zigbee_model) for non-Tuya, (zigbee_model, manu) for Tuya.
    tuya_buckets = defaultdict(list)
    plain_buckets = defaultdict(list)
    for d in defs:
        if d["manufacturer_names"]:
            for zm in d["zigbee_models"] or [""]:
                for mn in d["manufacturer_names"]:
                    tuya_buckets[(zm, mn)].append(d)
        elif not d["gated"]:   # prefix-only defs are gated, not plain
            for zm in d["zigbee_models"]:
                plain_buckets[zm].append(d)
        for zm in d.get("any_manu", []):   # any-manufacturer rows match like plain models
            plain_buckets[zm].append(d)

    hard = []   # real collisions — same matcher key, no disambiguator
    weak_hard = []   # first-found has fewer axes, same vendor (bug)
    weak_soft = []   # first-found worse, cross vendor (inherent)

    def same_vendor(group):
        vs = {g.get("vendor") for g in group}
        return len(vs) == 1

    for key, group in tuya_buckets.items():
        if len(group) < 2: continue
        best_axes = max(g["axes_count"] for g in group)
        first = group[0]
        hard.append(("tuya", key, group))
        if first["axes_count"] < best_axes:
            bucket = weak_hard if same_vendor(group) else weak_soft
            bucket.append(("tuya", key, group))

    for key, group in plain_buckets.items():
        if len(group) < 2: continue
        best_axes = max(g["axes_count"] for g in group)
        first = group[0]
        hard.append(("plain", key, group))
        if first["axes_count"] < best_axes:
            bucket = weak_hard if same_vendor(group) else weak_soft
            bucket.append(("plain", key, group))
    weak = weak_hard

    print(f"\n== Collision summary ==", file=sys.stderr)
    print(f"  Tuya  (zigbeeModel + manuName) collisions: "
          f"{sum(1 for k in hard if k[0]=='tuya')}", file=sys.stderr)
    print(f"  Plain (zigbeeModel)          collisions: "
          f"{sum(1 for k in hard if k[0]=='plain')}", file=sys.stderr)
    print(f"  Weak picks — same vendor    (FAIL)     : "
          f"{len(weak_hard)}", file=sys.stderr)
    print(f"  Weak picks — cross vendor   (warn)     : "
          f"{len(weak_soft)}", file=sys.stderr)

    # Verbose detail for weak picks — these risk wrong-dispatch regressions.
    if weak:
        print(f"\n== Weak first-pick entries ==", file=sys.stderr)
        for kind, key, group in weak[:20]:
            print(f"  {kind} {key}", file=sys.stderr)
            for g in group:
                rel = g["path"].relative_to(ROOT)
                ax = g["axes"]
                sym = (f"fz={int(ax['fz'])} tz={int(ax['tz'])} "
                        f"cfg={int(ax['cfg'])} expo={int(ax['exposes'])}")
                mark = "  [FIRST-PICK]" if g is group[0] else ""
                print(f"    {rel}   {sym}{mark}", file=sys.stderr)

    if weak_soft:
        print(f"\n== Cross-vendor weak picks (informational) ==",
              file=sys.stderr)
        for kind, key, group in weak_soft[:10]:
            vendors = "/".join(g.get("vendor", "?") for g in group)
            print(f"  {kind} {key} — vendors: {vendors}",
                  file=sys.stderr)

    # Cross-vendor plain modelIDs: each must be allowlisted with a reason.
    def vendor_of(d):
        return d["vendor_name"] or d["vendor"]

    cross = {k: g for k, g in plain_buckets.items()
             if len({vendor_of(d) for d in g}) > 1}
    allow, errs = load_allowlist(args.allowlist)
    print(f"  Plain cross-vendor modelIDs (allowlist): "
          f"{len(cross)} ({len(allow)} allowlisted)", file=sys.stderr)
    for key in sorted(cross.keys() - allow.keys()):
        who = ", ".join(sorted({f"{vendor_of(d)} ({d['path'].name})"
                                for d in cross[key]}))
        errs.append(f"cross-vendor plain modelID {key!r} is not allowlisted: "
                    f"{who}")
    for key in sorted(allow.keys() - cross.keys()):
        errs.append(f"stale allowlist entry {key!r}: no longer a "
                    f"cross-vendor plain collision")

    # Fail on same-vendor weak picks (dispatch bugs) and allowlist errors.
    fail = len(weak_hard) > 0 or bool(errs)

    if errs:
        print("\n== Collision allowlist ==", file=sys.stderr)
        for e in errs:
            print(f"  {e}", file=sys.stderr)
    if fail:
        print("\n[FAIL] fingerprint-collision audit", file=sys.stderr)
        return 1
    print("[PASS] fingerprint-collision audit", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
