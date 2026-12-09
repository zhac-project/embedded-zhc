// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H3 — every "dangerous" / "visible" W6-H2 exclusion brought to z2m v26.139.0 (included by test_parity_sls_w6.cpp
// after the W6-H2 rows): each probe the W6-H2 library wrote differently from z2m, the house rule audited against
// z2m's own value_on / value_off words, a valid and an invalid row per changed safety key.

const H2Write kW6H3Rows[] = {
#include "test_parity_sls_w6_h3_rows.inc"
};

const H2Write kW6H3Fix1[] = {
#include "test_parity_sls_w6_h3_fix1.inc"
};

void w6_h3_rows() {
    const int m = w6_h2_rows(kW6H3Rows, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]), "w6_h3", 40);
    std::printf("w6_h3: %d of %zu rows differ from z2m\n", m, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]));
    const int f = w6_h2_rows(kW6H3Fix1, sizeof(kW6H3Fix1) / sizeof(kW6H3Fix1[0]), "w6_h3 fix1", 40);
    std::printf("w6_h3 fix1: %d of %zu explicit rows wrong\n", f, sizeof(kW6H3Fix1) / sizeof(kW6H3Fix1[0]));
    check(f == 0, "w6_h3 fix1: full z2m tables, no wildcard behind a refused system_mode, \"true\" is no Bool");
    std::printf("w6 rows: %d shadowed by an earlier converter of the key on the dispatch path (z2m\'s order)\n",
                g_w6_shadowed);
    // W6-H3 fix 3 (N-4): the shadowed rows are known (CTM MBD-S / CTM_MBD_Dim state behind kTzOnOff and the like); a
    // reordered converter list that hides more rows from the dispatch check fails here.
    check(g_w6_shadowed == 33, "w6 rows: exactly the 33 known rows are won by an earlier converter of the key");
    check(m == 0, "w6_h3: dangerous / visible probes write (or refuse) as z2m; house rule = z2m's on / off words");
}
