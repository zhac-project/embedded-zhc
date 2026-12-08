// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// manhot registry.
#include "zhc/devices/manhot_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::manhot {

extern const PreparedDefinition kDef_BL82_TYZ1;
extern const PreparedDefinition kDef_MH03_1Z_OLED;
extern const PreparedDefinition kDef_MH03_2Z_OLED;
extern const PreparedDefinition kDef_MH03_3Z_OLED;
extern const PreparedDefinition kDef_MH03_4Z_OLED;
extern const PreparedDefinition kDef_MH03_6Z_OLED;
extern const PreparedDefinition kDef_MH03_8Z_OLED;

const PreparedDefinition* const kManhotRegistry[] = {
    &kDef_BL82_TYZ1,
    &kDef_MH03_1Z_OLED,
    &kDef_MH03_2Z_OLED,
    &kDef_MH03_3Z_OLED,
    &kDef_MH03_4Z_OLED,
    &kDef_MH03_6Z_OLED,
    &kDef_MH03_8Z_OLED,
};
const std::size_t kManhotRegistryCount = sizeof(kManhotRegistry) / sizeof(kManhotRegistry[0]);

}  // namespace zhc::devices::manhot
