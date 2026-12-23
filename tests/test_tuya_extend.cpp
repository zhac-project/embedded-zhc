// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// T1.2/T1.3: smoke tests for the Tuya extend helpers.

#include <cassert>
#include <cstdint>
#include <cstring>

#include "definitions/tuya/extend.hpp"
#include "zhc/runtime/dispatch.hpp"

using namespace zhc;

static void test_configure_hooks_unique() {
    auto a = tuya::extend::tuya_base_configure();
    auto b = tuya::extend::magic_packet();
    assert(a && b && a != b);
}

static void test_configure_is_callable() {
    RuntimeContext ctx{};
    tuya::extend::tuya_base_configure()(0, ctx);
    tuya::extend::magic_packet()(0, ctx);
}

int main() {
    test_configure_hooks_unique();
    test_configure_is_callable();
    return 0;
}
