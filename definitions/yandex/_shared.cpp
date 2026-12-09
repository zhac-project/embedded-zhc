// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: shared Yandex (Alice ecosystem) converters.
//
// z2m-source: zigbee-herdsman-converters/src/devices/yandex.ts

#include <cstring>

#include "definitions/yandex/_shared.hpp"
#include "definitions/_generic/_shared.hpp"   // ZclWriteSpec / tz_zcl_write_attr

namespace zhc::yandex {

namespace {

// ZCL data-type bytes used by Yandex's mfg-specific attributes.
constexpr std::uint8_t kZclEnum8 = 0x30;
constexpr std::uint8_t kZclBool  = 0x10;

// One ZclWriteSpec per writable manuSpecificYandex attribute. The
// macros below wrap them into TzConverters that run on cluster 0xFC03
// (manuSpecificYandex) using `writeAttribute` (cmd 0x02) with the
// "Old" manufacturer code 0x140A — that's what every switch / dimmer
// in z2m emits. The "New" 0x132F code is only used by the TRV (518)
// and cover (591); per-device ports for those declare their own
// ZclWriteSpec inline (see e.g. Yan_YNDX_00591.cpp).

constexpr ::zhc::generic::ZclWriteSpec kSpecSwitchMode      { "operation_mode",  0x0001, kZclEnum8, kManuOld, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecSwitchType      { "switch_type",     0x0002, kZclEnum8, kManuOld, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecPowerType       { "power_type",      0x0003, kZclEnum8, kManuOld, nullptr, 0 };
// m.binary led_indicator: valueOn ["ON", 1] / valueOff ["OFF", 0] (a Bool still writes 1 / 0).
constexpr ::zhc::generic::ZclWriteLookup kOnOffWords[] = { {"ON", 1}, {"OFF", 0} };
constexpr ::zhc::generic::ZclWriteSpec kSpecLedIndicator    {"led_indicator", 0x0005, kZclBool, kManuOld, kOnOffWords, 2, ::zhc::generic::kZclWriteBinary};
constexpr ::zhc::generic::ZclWriteSpec kSpecInterlock       { "interlock",       0x0007, kZclBool,  kManuOld, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecButtonMode      { "button_mode",     0x0008, kZclEnum8, kManuOld, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecDisplayFlip     { "display_flip",    0x0009, kZclBool,  kManuNew, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecWindowDetection { "window_detection",0x000A, kZclBool,  kManuNew, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecFrostProtection { "frost_protection",0x000D, kZclBool,  kManuNew, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecScaleProtection { "scale_protection",0x000E, kZclBool,  kManuNew, nullptr, 0 };
constexpr ::zhc::generic::ZclWriteSpec kSpecAutoCalibration { "auto_calibration",0x000F, kZclBool,  kManuNew, nullptr, 0 };

}  // namespace

#define ZHC_YANDEX_TZ(var, spec_ref, key_str)                                  \
    extern const ::zhc::TzConverter var{                                       \
        .key         = key_str,                                                \
        .cluster     = "manuSpecificYandex",                                   \
        .cluster_id  = kClusterYandex,                                         \
        .command_id  = 0x02,  /* writeAttribute */                             \
        .fn          = &::zhc::generic::tz_zcl_write_attr,                     \
        .user_config = &spec_ref,                                              \
    };

ZHC_YANDEX_TZ(kTzYxSwitchMode,      kSpecSwitchMode,      "operation_mode")
ZHC_YANDEX_TZ(kTzYxSwitchType,      kSpecSwitchType,      "switch_type")
ZHC_YANDEX_TZ(kTzYxPowerType,       kSpecPowerType,       "power_type")
ZHC_YANDEX_TZ(kTzYxLedIndicator,    kSpecLedIndicator,    "led_indicator")
ZHC_YANDEX_TZ(kTzYxInterlock,       kSpecInterlock,       "interlock")
ZHC_YANDEX_TZ(kTzYxButtonMode,      kSpecButtonMode,      "button_mode")
ZHC_YANDEX_TZ(kTzYxDisplayFlip,     kSpecDisplayFlip,     "display_flip")
ZHC_YANDEX_TZ(kTzYxWindowDetection, kSpecWindowDetection, "window_detection")
ZHC_YANDEX_TZ(kTzYxFrostProtection, kSpecFrostProtection, "frost_protection")
ZHC_YANDEX_TZ(kTzYxScaleProtection, kSpecScaleProtection, "scale_protection")
ZHC_YANDEX_TZ(kTzYxAutoCalibration, kSpecAutoCalibration, "auto_calibration")

#undef ZHC_YANDEX_TZ

// ── Relay / switch settings: reports and the cluster's set commands ──
namespace {
namespace g = ::zhc::generic;
constexpr g::ZclWriteLookup kSwitchModes[] = {
    {"control_relay", 0}, {"up_decoupled", 1}, {"decoupled", 2}, {"down_decoupled", 3} };
constexpr g::ZclWriteLookup kSwitchTypes[] = { {"rocker", 0}, {"button", 1}, {"decoupled", 2} };
constexpr g::ZclWriteLookup kPowerTypesFull[] = { {"full", 3}, {"low", 2}, {"medium", 1}, {"high", 0} };
constexpr g::ZclWriteLookup kPowerTypes[] = { {"low", 2}, {"medium", 1}, {"high", 0} };
constexpr g::ZclAttrRow kSwitchRows[] = {
    { 0x0001, "operation_mode", 1, kSwitchModes, sizeof(kSwitchModes) / sizeof(kSwitchModes[0]) },
    { 0x0002, "switch_type", 1, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]) },
    { 0x0003, "power_type", 1, kPowerTypesFull, sizeof(kPowerTypesFull) / sizeof(kPowerTypesFull[0]) },
    { 0x0005, "led_indicator", 1, nullptr, 0, g::kZclAttrFlagBool },
    { 0x0007, "interlock", 1, nullptr, 0, g::kZclAttrFlagBool },
};
constexpr g::ZclAttrMap kSwitchMap{ kSwitchRows, sizeof(kSwitchRows) / sizeof(kSwitchRows[0]), kManuOld };

struct SetCommand { std::uint8_t cmd; const g::ZclWriteLookup* lookup; std::uint8_t count; };
constexpr SetCommand kSetSwitchMode{ 0x01, kSwitchModes, sizeof(kSwitchModes) / sizeof(kSwitchModes[0]) };
constexpr SetCommand kSetSwitchType{ 0x02, kSwitchTypes, sizeof(kSwitchTypes) / sizeof(kSwitchTypes[0]) };
constexpr SetCommand kSetPowerTypeFull{ 0x03, kPowerTypesFull, sizeof(kPowerTypesFull) / sizeof(kPowerTypesFull[0]) };
constexpr SetCommand kSetPowerType{ 0x03, kPowerTypes, sizeof(kPowerTypes) / sizeof(kPowerTypes[0]) };
constexpr SetCommand kSetInterlock{ 0x07, kOnOffWords, sizeof(kOnOffWords) / sizeof(kOnOffWords[0]) };

// enumLookupWithSetCommand / binaryWithSetCommand: the cluster command {value: uint8} with manufacturer
// code 0x140A (default response on). z2m reads the attribute back afterwards; the device's report covers it
// here.
bool tz_yandex_set_command(std::string_view key, const Value& in, const TzConverter& self, const PreparedDefinition&,
                           RuntimeContext&, std::span<std::uint8_t> out, std::size_t& n) {
    n = 0;
    const auto* c = static_cast<const SetCommand*>(self.user_config);
    if (!c || key != self.key || out.size() < 6) return false;
    const char* label = in.type == ValueType::StringRef ? in.str
                      : in.type == ValueType::Bool      ? (in.b ? "ON" : "OFF")
                                                        : nullptr;
    for (std::uint8_t i = 0; label && i < c->count; ++i) {
        if (std::strcmp(c->lookup[i].label, label) != 0) continue;
        out[0] = 0x05;   // cluster-specific, manufacturer-specific, client to server
        out[1] = static_cast<std::uint8_t>(kManuOld & 0xFF);
        out[2] = static_cast<std::uint8_t>(kManuOld >> 8);
        out[3] = 0x00;   // tsn
        out[4] = c->cmd;
        out[5] = static_cast<std::uint8_t>(c->lookup[i].value);
        n = 6;
        return true;
    }
    return false;
}
}  // namespace

extern const ::zhc::FzConverter kFzYxSwitchConfig = g::zcl_attr_fz("manuSpecificYandex", &kSwitchMap);

#define ZHC_YANDEX_SET_TZ(var, key_str, cfg)                                    \
    extern const ::zhc::TzConverter var{                                        \
        .key = key_str, .cluster = "manuSpecificYandex", .cluster_id = kClusterYandex, \
        .command_id = (cfg).cmd, .fn = &tz_yandex_set_command, .user_config = &(cfg), \
    };
ZHC_YANDEX_SET_TZ(kTzYxSetSwitchMode,    "operation_mode", kSetSwitchMode)
ZHC_YANDEX_SET_TZ(kTzYxSetSwitchType,    "switch_type",    kSetSwitchType)
ZHC_YANDEX_SET_TZ(kTzYxSetPowerTypeFull, "power_type",     kSetPowerTypeFull)
ZHC_YANDEX_SET_TZ(kTzYxSetPowerType,     "power_type",     kSetPowerType)
ZHC_YANDEX_SET_TZ(kTzYxSetInterlock,     "interlock",      kSetInterlock)
#undef ZHC_YANDEX_SET_TZ

}  // namespace zhc::yandex
