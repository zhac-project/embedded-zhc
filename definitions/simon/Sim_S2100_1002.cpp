// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: SIMON i7 2-gang smart switches (z2m v26.125.0 window): the
// pairing modelID S2100-1002, the neutral 70E839TY and the no-neutral 70E851TY.
// All three are m.onOff without power-on behaviour on the endpoints below; the
// 70E8xx models add tuya.modernExtend.tuyaLedIndicator() (genOnOff 0x8001
// backlight_mode off/normal/inverted).
// Upstream's S2100-1002 configure rewrites device.modelID to 70E839TY/70E851TY from the
// power source; that modelID remap is not portable, so S2100-1002 keeps plain
// relay control. The 70E8xx manufacturer-only fingerprints (_TZ2000_*) can't
// be expressed without a modelID: they are matched on S2100-1002 here, the
// pairing modelID those units report before the remap.
// z2m-source: simon.ts #S2100-1002 #70E839TY #70E851TY.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::simon {
namespace {
static constexpr const auto& kFzPlain = ::zhc::shared_tables::kTbl_FzPtr_02104c5f0369;
static constexpr const auto& kTzPlain = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
static constexpr const auto& kFzLed = ::zhc::shared_tables::kTbl_FzPtr_49914abba6b4;
static constexpr const auto& kTzLed = ::zhc::shared_tables::kTbl_TzPtr_32bc2369a979;
constexpr const char* kBacklightValues[] = { "off", "normal", "inverted" };
static constexpr const auto& kExposesPlain = ::zhc::shared_tables::kTbl_Expose_f987070a55c7;
constexpr Expose kExposesLed[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"backlight_mode", ExposeType::Enum, Access::StateSet, nullptr, "Mode of the backlight",
     kBacklightValues, 3, ExposeCategory::Config},
};
static constexpr const auto& kEndpoints = ::zhc::shared_tables::kTbl_EndpointLabel_280d541ee5c0;
static constexpr const auto& kBindings = ::zhc::shared_tables::kTbl_BindingSpec_53b49a1430f6;

constexpr const char* kModels_S2100_1002[] = { "S2100-1002" };
}  // namespace

extern const PreparedDefinition kDef_S2100_1002{
    .zigbee_models=kModels_S2100_1002, .zigbee_models_count=sizeof(kModels_S2100_1002)/sizeof(kModels_S2100_1002[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="S2100-1002", .vendor="SIMON",
    .meta=nullptr, .exposes=kExposesPlain, .exposes_count=sizeof(kExposesPlain)/sizeof(kExposesPlain[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzPlain, .from_zigbee_count=sizeof(kFzPlain)/sizeof(kFzPlain[0]),
    .to_zigbee=kTzPlain, .to_zigbee_count=sizeof(kTzPlain)/sizeof(kTzPlain[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .endpoint_map       = kEndpoints,
    .endpoint_map_count = sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

namespace {
constexpr const char* kModels_D70E839TY[] = { "70E839TY" };
}  // namespace

extern const PreparedDefinition kDef_D70E839TY{
    .zigbee_models=kModels_D70E839TY, .zigbee_models_count=sizeof(kModels_D70E839TY)/sizeof(kModels_D70E839TY[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="70E839TY", .vendor="SIMON",
    .meta=nullptr, .exposes=kExposesLed, .exposes_count=sizeof(kExposesLed)/sizeof(kExposesLed[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLed, .from_zigbee_count=sizeof(kFzLed)/sizeof(kFzLed[0]),
    .to_zigbee=kTzLed, .to_zigbee_count=sizeof(kTzLed)/sizeof(kTzLed[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .endpoint_map       = kEndpoints,
    .endpoint_map_count = sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

namespace {
constexpr const char* kModels_D70E839TY_manu[] = { "S2100-1002" };
constexpr const char* kManus_D70E839TY_manu[] = { "_TZ2000_vvxwtxzf96vvarzj", "_TZ2000_mqovtiqe8m6av6po" };
}  // namespace

extern const PreparedDefinition kDef_D70E839TY_manu{
    .zigbee_models=kModels_D70E839TY_manu, .zigbee_models_count=sizeof(kModels_D70E839TY_manu)/sizeof(kModels_D70E839TY_manu[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_D70E839TY_manu, .manufacturer_names_count=sizeof(kManus_D70E839TY_manu)/sizeof(kManus_D70E839TY_manu[0]),
    .model="70E839TY", .vendor="SIMON",
    .meta=nullptr, .exposes=kExposesLed, .exposes_count=sizeof(kExposesLed)/sizeof(kExposesLed[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLed, .from_zigbee_count=sizeof(kFzLed)/sizeof(kFzLed[0]),
    .to_zigbee=kTzLed, .to_zigbee_count=sizeof(kTzLed)/sizeof(kTzLed[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .endpoint_map       = kEndpoints,
    .endpoint_map_count = sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

namespace {
constexpr const char* kModels_D70E851TY[] = { "70E851TY" };
}  // namespace

extern const PreparedDefinition kDef_D70E851TY{
    .zigbee_models=kModels_D70E851TY, .zigbee_models_count=sizeof(kModels_D70E851TY)/sizeof(kModels_D70E851TY[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="70E851TY", .vendor="SIMON",
    .meta=nullptr, .exposes=kExposesLed, .exposes_count=sizeof(kExposesLed)/sizeof(kExposesLed[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLed, .from_zigbee_count=sizeof(kFzLed)/sizeof(kFzLed[0]),
    .to_zigbee=kTzLed, .to_zigbee_count=sizeof(kTzLed)/sizeof(kTzLed[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .endpoint_map       = kEndpoints,
    .endpoint_map_count = sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

namespace {
constexpr const char* kModels_D70E851TY_manu[] = { "S2100-1002" };
constexpr const char* kManus_D70E851TY_manu[] = { "_TZ2000_zzk5p7jx29mq7nym" };
}  // namespace

extern const PreparedDefinition kDef_D70E851TY_manu{
    .zigbee_models=kModels_D70E851TY_manu, .zigbee_models_count=sizeof(kModels_D70E851TY_manu)/sizeof(kModels_D70E851TY_manu[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_D70E851TY_manu, .manufacturer_names_count=sizeof(kManus_D70E851TY_manu)/sizeof(kManus_D70E851TY_manu[0]),
    .model="70E851TY", .vendor="SIMON",
    .meta=nullptr, .exposes=kExposesLed, .exposes_count=sizeof(kExposesLed)/sizeof(kExposesLed[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFzLed, .from_zigbee_count=sizeof(kFzLed)/sizeof(kFzLed[0]),
    .to_zigbee=kTzLed, .to_zigbee_count=sizeof(kTzLed)/sizeof(kTzLed[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings, .bindings_count=sizeof(kBindings)/sizeof(kBindings[0]),
    .endpoint_map       = kEndpoints,
    .endpoint_map_count = sizeof(kEndpoints)/sizeof(kEndpoints[0]),
};

}  // namespace zhc::devices::simon
