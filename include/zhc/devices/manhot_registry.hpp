// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstddef>
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::manhot {

extern const PreparedDefinition* const kManhotRegistry[];
extern const std::size_t              kManhotRegistryCount;

}  // namespace zhc::devices::manhot
