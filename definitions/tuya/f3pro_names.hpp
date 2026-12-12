// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// z2m-source: tuya.ts #F3-Pro (tuya.ts:28308-28335): the 20 name datapoints of the F3-Pro (_TZE284_7zazvlyn, _TZE284_idn2htgu) are UTF-16BE hex strings
// (lib/tuya.ts:2987-3002 utf16BEHexString). Rows of kTbl_TuyaDpMapEntry_21daab62825d point here; the two defs list the same table for the write converter.
#pragma once
#include "definitions/tuya/text_codecs.hpp"
namespace zhc::tuya {
inline constexpr TextRow kF3ProNames[20] = {
    { 125, "led_switch_name_l1", TextCodec::Utf16BeHex },
    { 126, "led_switch_name_l2", TextCodec::Utf16BeHex },
    { 127, "led_switch_name_l3", TextCodec::Utf16BeHex },
    { 128, "led_switch_name_l4", TextCodec::Utf16BeHex },
    { 129, "cover_name_l1", TextCodec::Utf16BeHex },
    { 130, "cover_name_l2", TextCodec::Utf16BeHex },
    { 131, "cover_name_l3", TextCodec::Utf16BeHex },
    { 132, "cover_name_l4", TextCodec::Utf16BeHex },
    { 137, "switch_name_l1", TextCodec::Utf16BeHex },
    { 138, "switch_name_l2", TextCodec::Utf16BeHex },
    { 139, "switch_name_l3", TextCodec::Utf16BeHex },
    { 140, "switch_name_l4", TextCodec::Utf16BeHex },
    { 141, "scene_name_l1", TextCodec::Utf16BeHex },
    { 142, "scene_name_l2", TextCodec::Utf16BeHex },
    { 143, "scene_name_l3", TextCodec::Utf16BeHex },
    { 144, "scene_name_l4", TextCodec::Utf16BeHex },
    { 145, "scene_name_l5", TextCodec::Utf16BeHex },
    { 146, "scene_name_l6", TextCodec::Utf16BeHex },
    { 147, "scene_name_l7", TextCodec::Utf16BeHex },
    { 148, "scene_name_l8", TextCodec::Utf16BeHex },
};
inline constexpr TextTable kF3ProNameTable{ kF3ProNames, 20 };
}  // namespace zhc::tuya
