// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Tuya ZS06 — universal smart IR remote control (z2m zigbeeModel TS1201 + fingerprints).
// z2m-source: tuya.ts #ZS06
//   zosung IR transmit / control clusters; fz zosung_send_ir_code_00 … _05; tz zosung_ir_code_to_send /
//   zosung_learn_ir_code (library zosung, as WMUN ZS05 / Moes UFO-R11). No configure (= z2m).
// `_TZ3290_gnl5a6a5xvql7c2a` (white label Tuya UFO-R4Z, tuya.ts:17544) reaches this definition through the model id, like the other ZS06 ids: it was listed on
// the Moes UFO-R11 (moes/generated/Moe_UFO_R11.cpp), which z2m does not do (moes.ts:1873-1880) and which adds a battery and a genPowerCfg bind the device has not.
// Deferred: learned_ir_timings and ir_emitter (the library's Zosung converters have neither: z2m decodes the learned
// code into timings with its Tuya IR codec and routes ir_emitter; Zosung class item) — ZS06 keeps z2m's other 3.
#include "definitions/_generic/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/zosung/_shared.hpp"
namespace zhc::devices::tuya {
namespace {
const FzConverter* const kFz[] = {
    &::zhc::zosung::kFzZosungSendIrCode_00,
    &::zhc::zosung::kFzZosungSendIrCode_01,
    &::zhc::zosung::kFzZosungSendIrCode_02,
    &::zhc::zosung::kFzZosungSendIrCode_03,
    &::zhc::zosung::kFzZosungSendIrCode_04,
    &::zhc::zosung::kFzZosungSendIrCode_05,
};
const TzConverter* const kTz[] = {
    &::zhc::zosung::kTzZosungIrCodeToSend,
    &::zhc::zosung::kTzZosungLearnIrCode,
};
constexpr const char* kModels[] = { "TS1201" };
constexpr Expose kExposes[] = {
    {"learn_ir_code", ExposeType::Binary, Access::Set, nullptr, "Turn on to learn a new IR code, turn off to stop learning", nullptr, 0, ExposeCategory::State},
    {"learned_ir_code", ExposeType::String, Access::State, nullptr, "The IR code learned by device", nullptr, 0, ExposeCategory::State},
    {"ir_code_to_send", ExposeType::String, Access::Set, nullptr, "The IR code or timings to send by device", nullptr, 0, ExposeCategory::State},
};
constexpr WhiteLabel kWhiteLabels[] = {
    {"Tuya", "UFO-R4Z"},
    {"QA", "QAIRZPRO"},
    {"QA", "QAIRZM2"},
    {"Zemismart", "ZM-18-USB"},
    {"Zemismart", "ZXMIR-02"},
    {"Ekaza", "EKAT-T304Z"},
    {"Aubess", "ZXZIR-02"},
};
}  // namespace

extern const PreparedDefinition kDef_ZS06{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,   // z2m zigbeeModel TS1201: every TS1201 not matched by WMUN ZS05
    .model="ZS06", .vendor="Tuya",
    .meta=nullptr, .exposes=kExposes, .exposes_count=sizeof(kExposes)/sizeof(kExposes[0]),
    .white_labels=kWhiteLabels, .white_labels_count=sizeof(kWhiteLabels)/sizeof(kWhiteLabels[0]),
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
};
}  // namespace zhc::devices::tuya
