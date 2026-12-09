// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// W6-H3 — every "dangerous" / "visible" W6-H2 exclusion brought to z2m v26.139.0 (included by test_parity_sls_w6.cpp
// after the W6-H2 rows): each probe the W6-H2 library wrote differently from z2m, the house rule audited against
// z2m's own value_on / value_off words, a valid and an invalid row per changed safety key.

const H2Write kW6H3Rows[] = {
#include "test_parity_sls_w6_h3_rows.inc"
};

void w6_h3_rows() {
    const int m = w6_h2_rows(kW6H3Rows, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]), "w6_h3", 40);
    std::printf("w6_h3: %d of %zu rows differ from z2m\n", m, sizeof(kW6H3Rows) / sizeof(kW6H3Rows[0]));
    check(m == 0, "w6_h3: dangerous / visible probes write (or refuse) as z2m; house rule = z2m's on / off words");
}
