// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// z2m slacky_diy.ts localActionExtend: genMultistateInput presentValue 0 hold / 1 single / 2 double / 3 triple /
// 4 quadruple / 5 quintuple / 255 release -> `action` (postfixWithEndpointName: a definition with an endpoint map
// sets endpoint_action_value_suffix). presentValue 300 (z2m: an unsuffixed "N/A", not an exposed value) is not
// published. One converter for every Slacky-DIY button / relay definition (W6-T7b).
// z2m-source: slacky_diy.ts localActionExtend
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::slacky_diy {

inline constexpr ::zhc::generic::ZclWriteLookup kLocalActionWords[] = {
    {"hold", 0}, {"single", 1}, {"double", 2}, {"triple", 3}, {"quadruple", 4}, {"quintuple", 5}, {"release", 255} };
inline constexpr ::zhc::generic::ZclAttrRow kLocalActionRows[] = {
    {0x0055, "action", 1, kLocalActionWords, sizeof(kLocalActionWords) / sizeof(kLocalActionWords[0])} };
inline constexpr ::zhc::generic::ZclAttrMap kLocalActionMap{
    kLocalActionRows, sizeof(kLocalActionRows) / sizeof(kLocalActionRows[0])};
inline constexpr FzConverter kFzSlackyLocalAction = ::zhc::generic::zcl_attr_fz("genMultistateInput", &kLocalActionMap);

}  // namespace zhc::devices::slacky_diy
