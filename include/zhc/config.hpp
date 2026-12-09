// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Compile-time default capacities. Every value is overridable from the
// outside build (e.g. `-DZHC_FIXED_PAYLOAD_CAP=32`). These are defaults,
// not ABI promises — bumping a cap doesn't change the public API.

// Keys one inbound frame may publish (dispatch's merged result, each
// converter's own output, the decoder's attribute list). 32 = the hub's
// shadow report batch (zhc_shadow_bridge kReportMax) and room for a 16-DP
// Tuya frame whose datapoints fan out (tests/test_parity_sls_w6.cpp checks the
// registry against it). Cost per step of 1: sizeof(KeyValue) (24 B on the
// 32-bit targets) per FixedPayload; a decode holds three of them on its stack.
// Flash tables: thousands of rows per type (~32k Expose rows, ~5.5k
// PreparedDefinitions). `packed` drops the padding between members;
// `aligned(4)` keeps every object and array element 4-aligned. Members then sit
// at unaligned offsets: GCC reads them with a misaligned load unless the code is
// built with -mstrict-align, which makes it assemble them from aligned loads.
// The firmware builds zhc_adapter (the only component reading these structs)
// with -mstrict-align on RISC-V; a host build may load misaligned (x86 allows it).
// W6-S (2026-12-09): ~0.38 MB of the P4 image was padding.
// GCC defines __riscv_misaligned_avoid exactly when -mstrict-align is on (esp-14.2 and esp-15.2): a RISC-V
// TU without it would read these tables with misaligned loads again (W6-S fix 2).
#if defined(__riscv) && !defined(__riscv_misaligned_avoid)
#error "zhc: packed ZHC tables need -mstrict-align on RISC-V (see zhac_adapter's CMakeLists.txt)"
#endif
#if defined(__GNUC__) || defined(__clang__)
#define ZHC_PACKED_TABLE __attribute__((packed, aligned(4)))
#else
#define ZHC_PACKED_TABLE
#endif

// A converter's static scratch buffer (a text it renders, a kept value): PSRAM on the hub, through ESP-IDF's
// EXT_RAM_BSS_ATTR (empty unless the firmware lets .bss live in PSRAM); plain .bss on a host. The hub's linker
// fragment for zhc_adapter's .bss never took effect on the P4, so without this they sat in internal RAM (W6 HW 1:
// ~13 KB). Task-context buffers only: nothing an ISR or a flash operation touches, no atomics.
#if defined(ESP_PLATFORM) && __has_include("esp_attr.h")
#include "esp_attr.h"
#define ZHC_PSRAM_BSS EXT_RAM_BSS_ATTR
#else
#define ZHC_PSRAM_BSS
#endif

#ifndef ZHC_FIXED_PAYLOAD_CAP
#define ZHC_FIXED_PAYLOAD_CAP 32
#endif

// Bytes of RuntimeContext's per-dispatch arena: endpoint-suffixed keys
// (`state_l2`) plus converters' alloc_str() texts. The registry's largest
// per-endpoint key set is checked against it (tests/test_parity_sls_w6.cpp).
// RuntimeContext lives on the caller's stack, so every byte here is stack.
#ifndef ZHC_EP_SCRATCH_CAP
#define ZHC_EP_SCRATCH_CAP 512
#endif

#ifndef ZHC_MAX_DEVICES
#define ZHC_MAX_DEVICES 200
#endif

#ifndef ZHC_MI_STRUCT_CAP
#define ZHC_MI_STRUCT_CAP 24
#endif

#ifndef ZHC_MAX_FZ_PER_DEF
#define ZHC_MAX_FZ_PER_DEF 8
#endif

#ifndef ZHC_MAX_TZ_PER_DEF
#define ZHC_MAX_TZ_PER_DEF 8
#endif

#ifndef ZHC_MAX_ENDPOINTS_PER_DEVICE
#define ZHC_MAX_ENDPOINTS_PER_DEVICE 8
#endif
