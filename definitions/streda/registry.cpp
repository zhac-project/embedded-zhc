// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// streda registry.
#include "zhc/devices/streda_registry.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::devices::streda {

extern const PreparedDefinition kDef_BN0_S_03_PW;
extern const PreparedDefinition kDef_BN0_T_03_PW;
extern const PreparedDefinition kDef_BN1_1_03_PW;
extern const PreparedDefinition kDef_BN3_110_03_PW;
extern const PreparedDefinition kDef_DF3_11R_03_PW;
extern const PreparedDefinition kDef_BN1_C_03_PW;
extern const PreparedDefinition kDef_SN2_E_03_PW;
extern const PreparedDefinition kDef_SN3_1TB5_03_PW;
extern const PreparedDefinition kDef_SN3_1TB5K_03_PW;

const PreparedDefinition* const kStredaRegistry[] = {
    &kDef_BN0_S_03_PW,
    &kDef_BN0_T_03_PW,
    &kDef_BN1_1_03_PW,
    &kDef_BN3_110_03_PW,
    &kDef_DF3_11R_03_PW,
    &kDef_BN1_C_03_PW,
    &kDef_SN2_E_03_PW,
    &kDef_SN3_1TB5_03_PW,
    &kDef_SN3_1TB5K_03_PW,
};
const std::size_t kStredaRegistryCount = sizeof(kStredaRegistry) / sizeof(kStredaRegistry[0]);

}  // namespace zhc::devices::streda
