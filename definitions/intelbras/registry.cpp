// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// intelbras registry.
#include "zhc/devices/intelbras_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::intelbras {

extern const PreparedDefinition kDef_IFR_7001;

const PreparedDefinition* const kIntelbrasRegistry[] = {
    &kDef_IFR_7001,
};
const std::size_t kIntelbrasRegistryCount = sizeof(kIntelbrasRegistry) / sizeof(kIntelbrasRegistry[0]);

}  // namespace zhc::devices::intelbras
