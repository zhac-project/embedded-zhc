// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Tuya on/off relay settings on genOnOff 0x8001 that _shared.hpp does not carry:
//   kFz/kTzTuyaRelayDinIndicator — tuya.fz.relay_din_led_indicator / tuya.tz.relay_din_led_indicator (z2m
//       TS011F_din_smart_relay, TS011F_din_smart_relay_polling, ATMS1601Z): enum8 {off: 0, on_off: 1, off_on: 2}
//       as `indicator_mode`.
//   kFz/kTzTuyaSwitchType1141 — the m.enumLookup of z2m ZRM01, ZRM02 and QS-Zigbee-SEC01-DC: `switch_type`
//       enum8 {momentary: 0, toggle: 1, state: 2}, written (and read at configure) with manufacturer code 0x1141;
//       z2m decodes the attribute whatever code the report carries.
// Header-only, as tuya/scene_button.hpp: its users do not rebuild every includer of tuya/_shared.hpp.
// z2m-source: lib/tuya.ts relay_din_led_indicator; tuya.ts #ZRM01 (m.enumLookup switch_type).

#include "definitions/_generic/_shared.hpp"
#include "zhc/runtime/definition.hpp"

namespace zhc::tuya {

inline constexpr ::zhc::generic::ZclWriteLookup kRelayDinIndicatorLut[] = { {"off", 0}, {"on_off", 1}, {"off_on", 2} };
inline constexpr ::zhc::generic::ZclAttrRow kRelayDinIndicatorRows[] = {
    {0x8001, "indicator_mode", 1, kRelayDinIndicatorLut, 3} };
inline constexpr ::zhc::generic::ZclAttrMap kRelayDinIndicatorMap{kRelayDinIndicatorRows, 1};
inline constexpr ::zhc::generic::ZclWriteSpec kRelayDinIndicatorSpec{"indicator_mode", 0x8001, 0x30, 0,
                                                                    kRelayDinIndicatorLut, 3};
inline constexpr FzConverter kFzTuyaRelayDinIndicator =
    ::zhc::generic::zcl_attr_fz("genOnOff", &kRelayDinIndicatorMap);
inline constexpr TzConverter kTzTuyaRelayDinIndicator =
    ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kRelayDinIndicatorSpec);

inline constexpr ::zhc::generic::ZclWriteLookup kSwitchType1141Lut[] = { {"momentary", 0}, {"toggle", 1}, {"state", 2} };
inline constexpr ::zhc::generic::ZclAttrRow kSwitchType1141Rows[] = { {0x8001, "switch_type", 1, kSwitchType1141Lut, 3} };
inline constexpr ::zhc::generic::ZclAttrMap kSwitchType1141Map{kSwitchType1141Rows, 1};
inline constexpr ::zhc::generic::ZclWriteSpec kSwitchType1141Spec{"switch_type", 0x8001, 0x30, 0x1141, kSwitchType1141Lut, 3};
inline constexpr FzConverter kFzTuyaSwitchType1141 = ::zhc::generic::zcl_attr_fz("genOnOff", &kSwitchType1141Map);
inline constexpr TzConverter kTzTuyaSwitchType1141 = ::zhc::generic::zcl_write_tz("genOnOff", 0x0006, &kSwitchType1141Spec);
// enumLookup's configure read of the attribute (manufacturer code 0x1141).
inline constexpr std::uint8_t kSwitchType1141Attr[] = { 0x01, 0x80 };

}  // namespace zhc::tuya
