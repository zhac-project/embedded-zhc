# ONBOARDING — embedded-zhc

You are an AI agent arriving on **embedded-zhc**, the static-memory
C++20 Zigbee device library that powers ZHAC's device coverage. Read
this top-to-bottom before making changes.

---

## 1. Platform context (ZHAC in one page)

**ZHAC** = a Zigbee hub on one ESP32 board: `zhac-wired-core` on an
ESP32-S31, or on an ESP32-P4 with an ESP32-C6 as the radio. That one chip
runs the Zigbee stack, this library, rules and Lua, the REST / WebSocket /
MQTT gateway and a Preact web UI (`www-spa`).

`embedded-zhc` is the **device knowledge base**: it tells the firmware how
to recognise a newly-joined Zigbee device, what attributes it
exposes, and how to encode/decode its ZCL traffic.

The repos:

| Repo | Role |
|------|------|
| **`embedded-zhc`** *(this)* | Apache-2.0 ZCL device library |
| `zhac-components` | Shared ESP-IDF components (incl. `zhc_adapter`) |
| `zhac-wired-core` | The hub firmware (AGPL) |
| `www-spa` | Preact Web UI (AGPL) |
| `zhac-docs` | Public docs, issues and Discussions |

The first, two-chip build (ESP32-P4 `zhac-main-core` + ESP32-S3
`zhac-net-core`, meta-repo `zhac-platform`) and the single-chip
`zhac-mono-core` are archived.

---

## 2. What this library gives you

- **`zhc::PreparedDefinition`** — static-memory device record.
  Everything needed to match + drive a Zigbee device.
  - `zigbee_models[]` + `manufacturer_names[]` / `manufacturer_name_prefix`
    → fingerprint matching
  - `exposes[]` → surface the UI binds to
  - `from_zigbee[]` / `to_zigbee[]` → ZCL ↔ `ZclAttribute` converters
  - `bindings[]` → clusters to `bind` during commissioning
  - `reports[]` → `configureReporting` specs
  - `config_steps[]` → initial reads after bind

- **`zhc::DefinitionRegistry`** — O(1) lookup by ZCL model +
  manufacturer. Two-pass: Pass 1 matches definitions with
  manufacturer filter, Pass 2 falls back to model-only matches.

- **`zhc::FzConverter` / `zhc::TzConverter`** — decode / encode
  pipeline for ZCL attributes. Generic converters
  (`kFzOnOff`, `kFzBrightness`, `kFzColorTemperature`, `kFzColor`,
  `kFzPowerOnBehavior`, `kTzOnOff`, `kTzBrightness`, `kTzColorTemp`,
  `kTzPob1`, `kTzLock`, `kTzCoverState`, `kTzCoverPosition`, …) live
  under `definitions/_generic/`.

- **`zhc::Expose`** — the attribute-surface record, with
  `ExposeType` (Binary, Numeric, Enum, List), `Access` bitmask
  (bit0=STATE, bit1=SET, bit2=GET), optional unit/enum-values, and a
  trailing `ExposeCategory` (`State` / `Config` / `Diagnostic`) that
  the UI uses to route between States and Options tabs.

- **Exposes-bindings JSON generator** — builds JSON descriptions of a
  device's controllable surface. Consumed by `zhc_adapter_build_exposes_json`.

- **Zero dynamic allocation, no exceptions, no RTTI.** Fits on MCU.

---

## 3. Layout

```
embedded-zhc/
├── include/zhc/
│   ├── types.hpp              (PreparedDefinition, Expose, ZclAttribute, …)
│   ├── config.hpp             (size limits, compile-time knobs)
│   ├── platform.hpp           (zero-alloc endian helpers, span, optional)
│   ├── modern_extend.hpp      (z2m modernExtend() equivalents)
│   ├── cluster_names.hpp      (ZCL cluster ID ↔ canonical name)
│   ├── runtime/               (DefinitionRegistry, match logic)
│   ├── zcl/                   (frame encode/decode helpers)
│   └── devices/               (public device-iteration API)
├── src/
│   ├── runtime/               (registry impl)
│   └── zcl/                   (frame impl)
├── definitions/
│   ├── _generic/              (kFz* / kTz* generic converters)
│   ├── _tier_e/               (experimental / staged-in)
│   └── <vendor>/              (one dir per z2m vendor — 373 dirs)
│       ├── <vendor>.cpp       (hand-tuned entry points)
│       └── generated/         (first imported from z2m, now edited by hand)
├── tests/                     (host-runnable GoogleTest or doctest)
├── third_party/               (vendored deps if any)
└── CMakeLists.txt
```

### `generated/` is ordinary C++ too

Edit the file where it is; one device, one file.

---

## 4. Building

### Standalone (host tests)

```bash
cd embedded-zhc
cmake -S . -B build -DZHC_BUILD_TESTS=ON
cmake --build build -j
./build/tests/zhc_tests
```

Warnings-as-errors are enforced (`-Werror`). Library is currently
header-heavy; `CMakeLists.txt` will switch to `STATIC` once more code
moves out of headers.

### As an ESP-IDF component (from firmware)

zhac-wired-core takes `embedded-zhc` from `$EMBEDDED_ZHC_PATH`, or else
from the sibling checkout `../embedded-zhc`; its `release-manifest.json`
pins the commit that CI and releases build:

```bash
export ZHAC_PATH=${ZHAC_PATH:-$HOME/zhac}   # dir holding the cloned ZHAC repos
cd "$ZHAC_PATH/zhac-wired-core"
EMBEDDED_ZHC_PATH=$ZHAC_PATH/embedded-zhc idf.py build
```

`embedded-zhc` is **not** an ESP Component Manager component — it
ships its own CMake tree and is pulled in at the root-CMake level by
zhac-wired-core.

---

## 5. The device-definition recipe

A typical definition file (e.g.
`definitions/ysrsai/generated/Ysr_YSR_MINI_01_rgbcct.cpp`) wires up:

1. `zigbee_models[]` — ZCL Basic cluster `modelId` strings.
2. `manufacturer_names[]` or `manufacturer_name_prefix` — optional
   manufacturer filter (required when two vendors share a `modelId`).
3. `exposes[]` — UI surface, with `ExposeType`, `Access`,
   `ExposeCategory`.
4. `from_zigbee[]` — pointers to `FzConverter` (typically generic
   ones under `_generic/`).
5. `to_zigbee[]` — pointers to `TzConverter` for each writable
   expose.
6. `bindings[]` — clusters to bind after pairing.
7. `reports[]` — `configureReporting` specs so the device emits
   change reports (critical for Tuya LED drivers that stay silent
   otherwise).
8. `config_steps[]` — initial reads after bind, so the States tab
   isn't empty until the user physically toggles the device.

Then the definition is registered via an `extern const
PreparedDefinition kDef_*` instance — the registry walks these at
startup.

---

## 6. Conventions

- **C++20**, zero allocation, no exceptions, no RTTI, no TLS.
- **All arrays are `constexpr`** — definitions live in flash, not
  RAM.
- **`static_assert` on struct sizes** — `ZclAttribute` must stay at
  52 bytes; bumping it requires bumping `NVS_SHADOW_VERSION` in
  `device_shadow`.
- **String keys ≤ 20 chars, string values ≤ 24 chars.** If you need
  more, either shorten the expose name or widen the union (requires
  schema bump everywhere).
- **Use generic converters whenever possible.** If the device is a
  stock Zigbee light, `kFzOnOff + kFzBrightness + kFzColorTemperature
  + kFzColor + kFzPowerOnBehavior` + their TZ counterparts covers
  ~95 % of lights. Custom converters are a last resort.
- **Match z2m behaviour** when in doubt — check the cited
  `z2m-source:` comment in each definition and cross-check against
  `zigbee-herdsman-converters` upstream.

### kFzBattery scaling (memorise)

- `voltage` = `v->u * 100` (raw attr is in units of 100 mV → store mV)
- `battery` = `v->u / 2` (raw attr is half-percent → store %)

This trips up almost every new converter.

---

## 7. Licensing

- **Apache-2.0** for everything in this repo.
- Every source file starts with:
  ```
  // SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
  // SPDX-License-Identifier: Apache-2.0
  ```
- `LICENSE` at repo root points to `LICENSES/Apache-2.0.txt`.
- CLA via `CLA.md` — sign by adding yourself to
  `CONTRIBUTORS.md` in your first PR (covers all ZHAC repos).

### Why Apache specifically?

So the library can be vendored into closed-source products without
AGPL reach. Firmware is AGPL, but the library that describes device
behaviour isn't copyleft.

---

## 8. Gotchas

- **Device coverage expectation**: 98.9 % full parity with
  zigbee-herdsman-converters (4 167 / 4 213 devices). The bindings
  JSON and the parity stats are refreshed with each import from z2m;
  a pull request does not need to touch them.
- **Fingerprint collisions**: `ZB-CL01` is shared by Kurvia, Lonsonho,
  and Ysrsai. The manufacturer-filtered variants sit in Pass 1; the
  naked `Kurvia` falls through in Pass 2. Order matters.
- **TZ type union**: when implementing a new TZ converter, accept
  `Bool`, `Uint`, `Int`, and `StringRef` — UI paths send `Uint` via
  `zhac_adapter_send_uint`, older converters that only accepted
  `Bool`/`StringRef` silently rejected valid input.
- **Expose categorisation**: set `ExposeCategory::Config` for things
  like `power_on_behavior` that belong on the Options tab, not the
  States tab. `State` is default. `Diagnostic` for read-only
  housekeeping (link quality, battery).
- **`configureReporting` + `config_steps` are mandatory for lights.**
  Without them, Tuya-style LED drivers never send attribute reports
  and the UI stays stuck on the last pre-toggle value.

---

## 9. User preferences (persistent)

- **User builds firmware themselves.** Don't run `idf.py build`.
- **Early-dev stance.** Breaking ABI changes are fine; bump
  `NVS_SHADOW_VERSION` and ship.
- **Prefer hook registration** when a library consumer needs
  behaviour injection — see `zhac_adapter_register_shadow_hook` in
  `zhac-components` for the canonical pattern.

---

## 10. Where to go next

- **Cross-repo API/WS reference**: `zhac-docs/WS_API.md`,
  `REST_API.md`.
- **Device porting guide**: `zhac-docs/PORTING_DEVICES.md`.
- **Parity status**: `zhac-docs/VENDOR_PORTING_STATUS.md`,
  `FINGERPRINT_STUBS.md`, `LUMI_UNPORTED_TRIAGE.md`.
- **ZCL adapter consumer**:
  `zhac-components/components/zhc_adapter/` (especially
  `zhac_adapter_try_decode`, `zhac_adapter_send_{bool,uint,string}`,
  `zhac_adapter_has_def`, `zhac_adapter_configure`,
  `zhac_adapter_build_exposes_json`).

---

*Tag on first split: `v2026042301` · 2026-04-23.*
*License: Apache-2.0 · Maintainer: Evgenij Cjura.*
