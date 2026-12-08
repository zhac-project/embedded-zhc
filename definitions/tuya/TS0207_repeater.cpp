// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya TS0207_repeater — Zigbee repeater (TS0207 and four TS0001 ids).
// z2m-source: tuya.ts #TS0207_repeater
//   fz linkquality_from_basic (the hub reports linkquality itself), no tz, no exposes, no configure.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
constexpr const char* kModels[] = { "TS0207" };
constexpr const char* kManus[] = {
    "_TZ3000_m0vaazab", "_TZ3000_ufttklsz", "_TZ3000_nkkl7uzv", "_TZ3000_misw04hq", "_TZ3000_nlsszmzl",
    "_TZ3000_gszjt2xx", "_TZ3000_wlquqiiz", "_TZ3000_5k5vh43t", "_TZ3000_kxlmv9ag", "_TZ3000_wmlc9p9z",
    "_TZ3000_shopg9ss", "_TZ3000_r80pzsb9", "_TZ3000_sgpbz53b",
};
constexpr const char* kModels1[] = { "TS0001", "TS0207" };
constexpr const char* kManus_v2[] = {
    "_TZ3000_n0lphcok",
};
constexpr const char* kModels2[] = { "TS0001" };
constexpr const char* kManus_v3[] = {
    "_TZ3000_wn65ixz9", "_TZ3000_trdx8uxs", "_TZ3000_gdsvhfao",
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Tuya", "TS0001_repeater"},
};
}  // namespace

extern const PreparedDefinition kDef_TS0207_repeater{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="TS0207_repeater", .vendor="Tuya",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};
extern const PreparedDefinition kDef_TS0207_repeater_v2{
    .zigbee_models=kModels1, .zigbee_models_count=sizeof(kModels1)/sizeof(kModels1[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v2, .manufacturer_names_count=sizeof(kManus_v2)/sizeof(kManus_v2[0]),
    .model="TS0207_repeater", .vendor="Tuya",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};
extern const PreparedDefinition kDef_TS0207_repeater_v3{
    .zigbee_models=kModels2, .zigbee_models_count=sizeof(kModels2)/sizeof(kModels2[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_v3, .manufacturer_names_count=sizeof(kManus_v3)/sizeof(kManus_v3[0]),
    .model="TS0207_repeater", .vendor="Tuya",
    .meta=nullptr, .exposes=nullptr, .exposes_count=0,
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=nullptr, .from_zigbee_count=0,
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
};
}  // namespace zhc::devices::tuya
