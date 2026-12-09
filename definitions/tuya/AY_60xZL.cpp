// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: AOYAN AY-601ZL / AY-602ZL / AY-603ZL switch modules, no neutral
// wire, 1/2/3 gang (z2m v26.139.0 parity).
// z2m-source: tuya.ts #AY-601ZL / #AY-602ZL / #AY-603ZL
//   tuya.modernExtend.tuyaBase()                      -> magic packet at configure
//   m.deviceEndpoints({left: 1, (center: 2,) right: N})  (2 and 3 gang)
//   tuya.modernExtend.tuyaOnOff({backlightModeOffNormalInverted: true, onOffCountdown: true,
//                                endpoints: [...]})
//   m.forcePowerSource({powerSource: "Mains (single phase)"})
//
// These are NOT Tuya-DP devices: on/off rides standard genOnOff, one endpoint per gang.
// tuyaOnOff adds per gang `countdown_<label>` (genOnOff onTime / offWaitTime, set by
// onWithTimedOff) and, for the device, `power_on_behavior` (genOnOff 0x8002, off / on /
// previous) and `backlight_mode` (0x8001, off / normal / inverted). z2m exposes both bare.
// Its backlight fz publishes bare too; its power_on_behavior_1 fz postfixes the endpoint
// (`power_on_behavior_left`), a name it never exposes. Ruling (W2-T1): decode under the name
// z2m exposes, so both stay bare here (endpoint_skip_keys); a write goes to the default
// endpoint, 1.
//
// Each entry carries a second zigbeeModel — upstream folds the AY-8xxZL
// white-label into the AY-6xxZL definition, so both model ids must match.
// power_source_override = 0x01: these modules misreport Basic 0x0007.
// The onOff reporting rows predate this port (z2m configures none) and stay.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"   // kReportsOnOff_*, magic packet, Tuya genOnOff attrs
#include "definitions/_shared_tables/tables.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::generic::kFzOnOff,
    &::zhc::generic::kFzOnOffCountdown,
    &::zhc::tuya::kFzTuyaPowerOnBehavior,
    &::zhc::tuya::kFzTuyaBacklightMode,
};
const TzConverter* const kTz[] = {
    &::zhc::generic::kTzOnOff,
    &::zhc::generic::kTzOnWithTimedOff,
    &::zhc::tuya::kTzTuyaPowerOnBehavior,
    &::zhc::tuya::kTzTuyaBacklightMode,
};

constexpr const char* kModels601[] = { "AY-601ZL", "AY-801ZL" };
constexpr const char* kModels602[] = { "AY-602ZL", "AY-802ZL" };
constexpr const char* kModels603[] = { "AY-603ZL", "AY-803ZL" };

static constexpr const auto& kEp602 = ::zhc::shared_tables::kTbl_EndpointLabel_280d541ee5c0;
static constexpr const auto& kEp603 = ::zhc::shared_tables::kTbl_EndpointLabel_cf64c38ebd0f;
constexpr const char* kSkipKeys[] = { "power_on_behavior", "backlight_mode" };

constexpr auto& kPob = ::zhc::generic::kPowerOnBehaviorValuesNoToggle;
constexpr const char* kBacklight[] = { "off", "normal", "inverted" };

// tuyaExposes.countdown(): 0 … 43200 s, step 1.
#define AY_COUNTDOWN(name) \
    {name, ExposeType::Numeric, Access::StateSet, "s", nullptr, nullptr, 0, ExposeCategory::State, 0, 43200, 1}
#define AY_SETTINGS \
    {"power_on_behavior", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kPob, \
     sizeof(kPob) / sizeof(kPob[0]), ExposeCategory::Config}, \
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kBacklight, \
     sizeof(kBacklight) / sizeof(kBacklight[0]), ExposeCategory::Config}

constexpr Expose kExp601[] = {
    { "state", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    AY_COUNTDOWN("countdown"),
    AY_SETTINGS,
};
constexpr Expose kExp602[] = {
    { "state_left", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    { "state_right", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    AY_COUNTDOWN("countdown_left"),
    AY_COUNTDOWN("countdown_right"),
    AY_SETTINGS,
};
constexpr Expose kExp603[] = {
    { "state_left", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    { "state_center", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    { "state_right", ExposeType::Binary, ::zhc::Access::StateSet, nullptr, "Switch state", nullptr, 0 },
    AY_COUNTDOWN("countdown_left"),
    AY_COUNTDOWN("countdown_center"),
    AY_COUNTDOWN("countdown_right"),
    AY_SETTINGS,
};
#undef AY_COUNTDOWN
#undef AY_SETTINGS

static constexpr const auto& kBind1 = ::zhc::shared_tables::kTbl_BindingSpec_0d40f059ad9f;
static constexpr const auto& kBind2 = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;
static constexpr const auto& kBind3 = ::zhc::shared_tables::kTbl_BindingSpec_a32d78b5ca2c;

constexpr WhiteLabel kWL601[] = { {"AOYAN", "AY-801ZL"} };
constexpr WhiteLabel kWL602[] = { {"AOYAN", "AY-802ZL"} };
constexpr WhiteLabel kWL603[] = { {"AOYAN", "AY-803ZL"} };
}  // namespace

extern const PreparedDefinition kDef_AY_601ZL{
    .zigbee_models=kModels601,.zigbee_models_count=sizeof(kModels601)/sizeof(kModels601[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="AY-601ZL",.vendor="AOYAN",
    .meta=nullptr,.exposes=kExp601,.exposes_count=sizeof(kExp601)/sizeof(kExp601[0]),
    .white_labels=kWL601,.white_labels_count=sizeof(kWL601)/sizeof(kWL601[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBind1,.bindings_count=sizeof(kBind1)/sizeof(kBind1[0]),
    .reports=::zhc::tuya::kReportsOnOff_1ep,.reports_count=::zhc::tuya::kReportsOnOff_1ep_count,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .power_source_override=0x01,  // ZCL Basic 0x0007 = Mains (single phase)
};

extern const PreparedDefinition kDef_AY_602ZL{
    .zigbee_models=kModels602,.zigbee_models_count=sizeof(kModels602)/sizeof(kModels602[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="AY-602ZL",.vendor="AOYAN",
    .meta=nullptr,.exposes=kExp602,.exposes_count=sizeof(kExp602)/sizeof(kExp602[0]),
    .white_labels=kWL602,.white_labels_count=sizeof(kWL602)/sizeof(kWL602[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBind2,.bindings_count=sizeof(kBind2)/sizeof(kBind2[0]),
    .reports=::zhc::tuya::kReportsOnOff_2ep,.reports_count=::zhc::tuya::kReportsOnOff_2ep_count,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEp602,.endpoint_map_count=sizeof(kEp602)/sizeof(kEp602[0]),
    .endpoint_skip_keys=kSkipKeys,.endpoint_skip_keys_count=sizeof(kSkipKeys)/sizeof(kSkipKeys[0]),
    .power_source_override=0x01,
};

extern const PreparedDefinition kDef_AY_603ZL{
    .zigbee_models=kModels603,.zigbee_models_count=sizeof(kModels603)/sizeof(kModels603[0]),
    .manufacturer_name_prefix=nullptr,.manufacturer_names=nullptr,.manufacturer_names_count=0,
    .model="AY-603ZL",.vendor="AOYAN",
    .meta=nullptr,.exposes=kExp603,.exposes_count=sizeof(kExp603)/sizeof(kExp603[0]),
    .white_labels=kWL603,.white_labels_count=sizeof(kWL603)/sizeof(kWL603[0]),
    .from_zigbee=kFz,.from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz,.to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr,.on_event=nullptr,
    .bindings=kBind3,.bindings_count=sizeof(kBind3)/sizeof(kBind3[0]),
    .reports=::zhc::tuya::kReportsOnOff_3ep,.reports_count=::zhc::tuya::kReportsOnOff_3ep_count,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
    .endpoint_map=kEp603,.endpoint_map_count=sizeof(kEp603)/sizeof(kEp603[0]),
    .endpoint_skip_keys=kSkipKeys,.endpoint_skip_keys_count=sizeof(kSkipKeys)/sizeof(kSkipKeys[0]),
    .power_source_override=0x01,
};

}  // namespace zhc::devices::tuya
