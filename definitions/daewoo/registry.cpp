// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// daewoo registry.
#include "zhc/devices/daewoo_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::daewoo {

extern const PreparedDefinition kDef_WKE502Z;

const PreparedDefinition* const kDaewooRegistry[] = {
    &kDef_WKE502Z,
};
const std::size_t kDaewooRegistryCount = sizeof(kDaewooRegistry) / sizeof(kDaewooRegistry[0]);

}  // namespace zhc::devices::daewoo
