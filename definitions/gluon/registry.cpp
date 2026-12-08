// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// gluon registry.
#include "zhc/devices/gluon_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::gluon {

extern const PreparedDefinition kDef_ST001;

const PreparedDefinition* const kGluonRegistry[] = {
    &kDef_ST001,
};
const std::size_t kGluonRegistryCount = sizeof(kGluonRegistry) / sizeof(kGluonRegistry[0]);

}  // namespace zhc::devices::gluon
