// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Tuya TS0601_dimmer_1_gang_2 (TS0601 / _TZE200_whpb9yts), z2m tuya.ts:6853-6876 (tuyaBase({dp: true}), meta.tuyaDatapoints). This
// fingerprint was registered as an illuminance sensor (DP2 illuminance, DP14 battery) although it is a 1 gang dimmer.
//   DP1 state, DP3 brightness and DP5 max_brightness (scale0_254to0_1000: the device counts 0..1000, the hub publishes 0..254), DP4 light_type
//   {led, incandescent, halogen}, DP6 countdown, DP14 power_on_behavior {off, on, previous}, DP21 backlight_mode {off, normal, inverted}.
//   DP4 / DP14 are plain-number lookups in z2m (a value or an enum datapoint): the Enum row writes, a decode-only Numeric twin reads (Q4).
//   max_brightness is decoded and writable but not exposed (z2m lists no expose for it). Binds nothing; the magic packet at configure.
//   z2m's `skip: stateOnAndBrightnessPresent` on DP1 (tuya.ts:6866): a `state` write is dropped (kept, no frame) when the message carries
//   `brightness` and the kept state is already the written one (dp::state_skip_on_brightness, Task 60).
// z2m-source: tuya.ts #TS0601_dimmer_1_gang_2.
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/factories.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::tuya {
namespace {
static constexpr const auto& kLightType = ::zhc::shared_tables::kTbl_TuyaEnumEntry_5cfc600e1e25;   // led, incandescent, halogen
static constexpr const auto& kPowerOn   = ::zhc::shared_tables::kTbl_TuyaEnumEntry_e6908795ae10;   // off, on, previous
static constexpr const auto& kBacklight = ::zhc::shared_tables::kTbl_TuyaEnumEntry_ec86f05e977d;   // off, normal, inverted
constexpr std::uint8_t kN3 = 3;
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        ::zhc::tuya::dp::state_skip_on_brightness(1, "state"),
        ::zhc::tuya::dp::scale_0_254(3, "brightness"),
        ::zhc::tuya::dp::enum_lookup(4, "light_type", kLightType, kN3),
        ::zhc::tuya::dp::lookup_twin(4, "light_type", kLightType, kN3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::scale_0_254(5, "max_brightness"),
        ::zhc::tuya::dp::numeric(6, "countdown", 1),
        ::zhc::tuya::dp::enum_lookup(14, "power_on_behavior", kPowerOn, kN3),
        ::zhc::tuya::dp::lookup_twin(14, "power_on_behavior", kPowerOn, kN3, ::zhc::TuyaDpType::Numeric),
        ::zhc::tuya::dp::enum_lookup(21, "backlight_mode", kBacklight, kN3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e)/sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr const char* kOptsLightType[] = { "led", "incandescent", "halogen" };
constexpr const char* kOptsPowerOn[]   = { "off", "previous", "on" };       // e.power_on_behavior() lists them in this order
constexpr const char* kOptsBacklight[] = { "off", "normal", "inverted" };
// z2m's own list, order and descriptions (tuya.ts:6858-6864; lib/tuya.ts lightBrightness / countdown / lightType / backlightModeOffNormalInverted,
// lib/exposes.ts power_on_behavior): lightBrightness (state + brightness 0..254), countdown 0..43200 s, light_type, power_on_behavior, backlight_mode.
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of this light", nullptr, 0},
    {"brightness", ExposeType::Numeric, Access::StateSet, nullptr, "Brightness of this light", nullptr, 0, ExposeCategory::State, 0, 254, 0},
    {"countdown", ExposeType::Numeric, Access::StateSet, "s", "Toggle the device after a set duration (one time action)", nullptr, 0, ExposeCategory::State, 0, 43200, 1},
    {"light_type", ExposeType::Enum, Access::StateSet, nullptr, "Type of light attached to the device", kOptsLightType, 3},
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, "Controls the behavior when the device is powered on after power loss", kOptsPowerOn, 3, ExposeCategory::Config},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the backlight", kOptsBacklight, 3, ExposeCategory::Config},
};
constexpr const char* kM[] = { "TS0601" };
constexpr const char* kN[] = { "_TZE200_whpb9yts" };
}  // namespace

extern const PreparedDefinition kDefTS0601_dimmer_1_gang_2{
    .zigbee_models=kM, .zigbee_models_count=1,
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN, .manufacturer_names_count=1,
    .model="TS0601_dimmer_1_gang_2", .vendor="Tuya",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
};

}  // namespace zhc::devices::tuya
