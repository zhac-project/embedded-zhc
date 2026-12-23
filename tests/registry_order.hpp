// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Every definition the hub can pick, in the order it merges them (zhc_adapter.cpp), for the tests that check a rule
// over the whole registry.
#pragma once

#include <cstddef>
#include <span>
#include <vector>
#include "zhc/devices/adeo_registry.hpp"
#include "zhc/devices/adurosmart_registry.hpp"
#include "zhc/devices/aurora_lighting_registry.hpp"
#include "zhc/devices/bitron_registry.hpp"
#include "zhc/devices/bosch_registry.hpp"
#include "zhc/devices/candeo_registry.hpp"
#include "zhc/devices/develco_registry.hpp"
#include "zhc/devices/efekta_registry.hpp"
#include "zhc/devices/ewelink_registry.hpp"
#include "zhc/devices/feibit_registry.hpp"
#include "zhc/devices/gledopto_registry.hpp"
#include "zhc/devices/heiman_registry.hpp"
#include "zhc/devices/hive_registry.hpp"
#include "zhc/devices/ikea_registry.hpp"
#include "zhc/devices/iluminize_registry.hpp"
#include "zhc/devices/immax_registry.hpp"
#include "zhc/devices/innr_registry.hpp"
#include "zhc/devices/ledvance_registry.hpp"
#include "zhc/devices/legrand_registry.hpp"
#include "zhc/devices/lincukoo_registry.hpp"
#include "zhc/devices/lumi_registry.hpp"
#include "zhc/devices/moes_registry.hpp"
#include "zhc/devices/muller_licht_registry.hpp"
#include "zhc/devices/namron_registry.hpp"
#include "zhc/devices/nue_3a_registry.hpp"
#include "zhc/devices/orvibo_registry.hpp"
#include "zhc/devices/osram_registry.hpp"
#include "zhc/devices/owon_registry.hpp"
#include "zhc/devices/paulmann_registry.hpp"
#include "zhc/devices/philips_registry.hpp"
#include "zhc/devices/qa_registry.hpp"
#include "zhc/devices/robb_registry.hpp"
#include "zhc/devices/saswell_registry.hpp"
#include "zhc/devices/schneider_registry.hpp"
#include "zhc/devices/sengled_registry.hpp"
#include "zhc/devices/shelly_registry.hpp"
#include "zhc/devices/shinasystem_registry.hpp"
#include "zhc/devices/sinope_registry.hpp"
#include "zhc/devices/slacky_diy_registry.hpp"
#include "zhc/devices/smartthings_registry.hpp"
#include "zhc/devices/sonoff_registry.hpp"
#include "zhc/devices/sunricher_registry.hpp"
#include "zhc/devices/sylvania_registry.hpp"
#include "zhc/devices/third_reality_registry.hpp"
#include "zhc/devices/tier_e_registries.hpp"
#include "zhc/devices/tuya_registry.hpp"
#include "zhc/devices/yale_registry.hpp"
#include "zhc/devices/yokis_registry.hpp"
#include "zhc/devices/zemismart_registry.hpp"
#include "zhc/runtime/definition.hpp"

// The registries in zhc_adapter.cpp's order: vendor registries, tier E last.
inline const std::vector<const zhc::PreparedDefinition*>& registries() {
    static std::vector<const zhc::PreparedDefinition*> reg;
    if (!reg.empty()) return reg;
    auto add = [&](const zhc::PreparedDefinition* const* r, std::size_t n) { reg.insert(reg.end(), r, r + n); };
    add(zhc::devices::lumi::kLumiRegistry, zhc::devices::lumi::kLumiRegistryCount);
    add(zhc::devices::tuya::kTuyaRegistry, zhc::devices::tuya::kTuyaRegistryCount);
    add(zhc::devices::moes::kMoesRegistry, zhc::devices::moes::kMoesRegistryCount);
    add(zhc::devices::philips::kPhilipsRegistry, zhc::devices::philips::kPhilipsRegistryCount);
    add(zhc::devices::sonoff::kSonoffRegistry, zhc::devices::sonoff::kSonoffRegistryCount);
    add(zhc::devices::heiman::kHeimanRegistry, zhc::devices::heiman::kHeimanRegistryCount);
    add(zhc::devices::saswell::kSaswellRegistry, zhc::devices::saswell::kSaswellRegistryCount);
    add(zhc::devices::efekta::kEfektaRegistry, zhc::devices::efekta::kEfektaRegistryCount);
    add(zhc::devices::schneider::kSchneiderRegistry, zhc::devices::schneider::kSchneiderRegistryCount);
    add(zhc::devices::ikea::kIkeaRegistry, zhc::devices::ikea::kIkeaRegistryCount);
    add(zhc::devices::innr::kInnrRegistry, zhc::devices::innr::kInnrRegistryCount);
    add(zhc::devices::gledopto::kGledoptoRegistry, zhc::devices::gledopto::kGledoptoRegistryCount);
    add(zhc::devices::sunricher::kSunricherRegistry, zhc::devices::sunricher::kSunricherRegistryCount);
    add(zhc::devices::namron::kNamronRegistry, zhc::devices::namron::kNamronRegistryCount);
    add(zhc::devices::ledvance::kLedvanceRegistry, zhc::devices::ledvance::kLedvanceRegistryCount);
    add(zhc::devices::osram::kOsramRegistry, zhc::devices::osram::kOsramRegistryCount);
    add(zhc::devices::adeo::kAdeoRegistry, zhc::devices::adeo::kAdeoRegistryCount);
    add(zhc::devices::legrand::kLegrandRegistry, zhc::devices::legrand::kLegrandRegistryCount);
    add(zhc::devices::shinasystem::kShinasystemRegistry, zhc::devices::shinasystem::kShinasystemRegistryCount);
    add(zhc::devices::third_reality::kThirdRealityRegistry, zhc::devices::third_reality::kThirdRealityRegistryCount);
    add(zhc::devices::robb::kRobbRegistry, zhc::devices::robb::kRobbRegistryCount);
    add(zhc::devices::paulmann::kPaulmannRegistry, zhc::devices::paulmann::kPaulmannRegistryCount);
    add(zhc::devices::orvibo::kOrviboRegistry, zhc::devices::orvibo::kOrviboRegistryCount);
    add(zhc::devices::slacky_diy::kSlackyDiyRegistry, zhc::devices::slacky_diy::kSlackyDiyRegistryCount);
    add(zhc::devices::nue_3a::kNue3aRegistry, zhc::devices::nue_3a::kNue3aRegistryCount);
    add(zhc::devices::muller_licht::kMullerLichtRegistry, zhc::devices::muller_licht::kMullerLichtRegistryCount);
    add(zhc::devices::develco::kDevelcoRegistry, zhc::devices::develco::kDevelcoRegistryCount);
    add(zhc::devices::iluminize::kIluminizeRegistry, zhc::devices::iluminize::kIluminizeRegistryCount);
    add(zhc::devices::hive::kHiveRegistry, zhc::devices::hive::kHiveRegistryCount);
    add(zhc::devices::feibit::kFeibitRegistry, zhc::devices::feibit::kFeibitRegistryCount);
    add(zhc::devices::yale::kYaleRegistry, zhc::devices::yale::kYaleRegistryCount);
    add(zhc::devices::sengled::kSengledRegistry, zhc::devices::sengled::kSengledRegistryCount);
    add(zhc::devices::smartthings::kSmartthingsRegistry, zhc::devices::smartthings::kSmartthingsRegistryCount);
    add(zhc::devices::yokis::kYokisRegistry, zhc::devices::yokis::kYokisRegistryCount);
    add(zhc::devices::zemismart::kZemismartRegistry, zhc::devices::zemismart::kZemismartRegistryCount);
    add(zhc::devices::ewelink::kEwelinkRegistry, zhc::devices::ewelink::kEwelinkRegistryCount);
    add(zhc::devices::candeo::kCandeoRegistry, zhc::devices::candeo::kCandeoRegistryCount);
    add(zhc::devices::sylvania::kSylvaniaRegistry, zhc::devices::sylvania::kSylvaniaRegistryCount);
    add(zhc::devices::sinope::kSinopeRegistry, zhc::devices::sinope::kSinopeRegistryCount);
    add(zhc::devices::qa::kQaRegistry, zhc::devices::qa::kQaRegistryCount);
    add(zhc::devices::lincukoo::kLincukooRegistry, zhc::devices::lincukoo::kLincukooRegistryCount);
    add(zhc::devices::bitron::kBitronRegistry, zhc::devices::bitron::kBitronRegistryCount);
    add(zhc::devices::aurora_lighting::kAuroraLightingRegistry, zhc::devices::aurora_lighting::kAuroraLightingRegistryCount);
    add(zhc::devices::immax::kImmaxRegistry, zhc::devices::immax::kImmaxRegistryCount);
    add(zhc::devices::bosch::kBoschRegistry, zhc::devices::bosch::kBoschRegistryCount);
    add(zhc::devices::shelly::kShellyRegistry, zhc::devices::shelly::kShellyRegistryCount);
    add(zhc::devices::owon::kOwonRegistry, zhc::devices::owon::kOwonRegistryCount);
    add(zhc::devices::adurosmart::kAdurosmartRegistry, zhc::devices::adurosmart::kAdurosmartRegistryCount);
    for (std::size_t i = 0; i < zhc::devices::tier_e::kTierERegistriesCount; ++i)
        add(zhc::devices::tier_e::kTierERegistries[i].reg, zhc::devices::tier_e::kTierERegistries[i].count);
    return reg;
}
inline std::span<const zhc::PreparedDefinition* const> all() {
    return std::span<const zhc::PreparedDefinition* const>(registries().data(), registries().size());
}
