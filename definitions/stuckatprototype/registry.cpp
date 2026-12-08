// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// stuckatprototype registry.
#include "zhc/devices/stuckatprototype_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::stuckatprototype {

extern const PreparedDefinition kDef_AirCube;

const PreparedDefinition* const kStuckatprototypeRegistry[] = {
    &kDef_AirCube,
};
const std::size_t kStuckatprototypeRegistryCount = sizeof(kStuckatprototypeRegistry) / sizeof(kStuckatprototypeRegistry[0]);

}  // namespace zhc::devices::stuckatprototype
