// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// The alarm sets of the Nous DIN-rail meters (z2m lib/tuya.ts alarmSet*ThresholdDefinitions with the valueConverter that reads and writes them), one table per
// converter. Decode, write and the post-processing steps: definitions/tuya/raw_write.hpp (`tuya_dp_expand_alarm_set`, writer kTuyaRawWriterAlarmSet).
//   threshold_4  D1Z / D5Z DP17   leakage current + device temperature
//   threshold_5  D1Z / D5Z DP18   over current (/10) .. device locating
//   threshold_6  D1Z / D5Z DP126  lost flow (/10)
//   threshold_7  D4Z / D4Z-M DP17 RS485 settings + high power (baud rate 1200 * 2^raw, data format 81 .. 84)
//   threshold_8  D4Z / D4Z-M DP18 over current .. device locating, data_reporting_interval halved
#include "definitions/tuya/raw_write.hpp"

namespace zhc::devices::nous {

using ::zhc::tuya::TuyaAlarmDef;
using ::zhc::tuya::TuyaAlarmTable;
using ::zhc::tuya::TuyaAlarmXform;

inline constexpr TuyaAlarmDef kAlarmDefsThreshold4[] = {
    { 4, "leakage_current_alarm",    "leakage_current_threshold"    },
    { 5, "device_temperature_alarm", "device_temperature_threshold" },
};
inline constexpr TuyaAlarmTable kAlarmThreshold4{ kAlarmDefsThreshold4, 2 };

inline constexpr TuyaAlarmDef kAlarmDefsThreshold5[] = {
    { 1, "over_current_alarm",             "over_current_threshold",    TuyaAlarmXform::Div10 },
    { 2, "unbalanced_load_alarm",          "unbalanced_load_threshold"  },
    { 3, "over_voltage_alarm",             "over_voltage_threshold"     },
    { 4, "under_voltage_alarm",            "under_voltage_threshold"    },
    { 5, "phase_loss_alarm",               nullptr                      },
    { 7, "negative_active_power_alarm",    nullptr                      },
    { 8, "custom_data_reporting_interval", "data_reporting_interval"    },
    { 9, "device_locating",                "device_locating_threshold"  },
};
inline constexpr TuyaAlarmTable kAlarmThreshold5{ kAlarmDefsThreshold5, 8 };

inline constexpr TuyaAlarmDef kAlarmDefsThreshold6[] = {
    { 3, "lost_flow_alarm", "lost_flow_threshold", TuyaAlarmXform::Div10 },
};
inline constexpr TuyaAlarmTable kAlarmThreshold6{ kAlarmDefsThreshold6, 1 };

inline constexpr TuyaAlarmDef kAlarmDefsThreshold7[] = {
    { 3, "rs485_baud_rate_enabled",   "rs485_baud_rate",      TuyaAlarmXform::BaudExp    },
    { 4, "rs485_address_enabled",     "rs485_address"         },
    { 5, "rs485_data_format_enabled", "rs485_data_format",    TuyaAlarmXform::DataFormat },
    { 7, "high_power_alarm",          "high_power_threshold"  },
};
inline constexpr TuyaAlarmTable kAlarmThreshold7{ kAlarmDefsThreshold7, 4 };

inline constexpr TuyaAlarmDef kAlarmDefsThreshold8[] = {
    { 1, "over_current_alarm",             "over_current_threshold"     },
    { 2, "unbalanced_load_alarm",          "unbalanced_load_threshold"  },
    { 3, "over_voltage_alarm",             "over_voltage_threshold"     },
    { 4, "under_voltage_alarm",            "under_voltage_threshold"    },
    { 5, "phase_loss_alarm",               nullptr                      },
    { 7, "negative_active_power_alarm",    nullptr                      },
    { 8, "custom_data_reporting_interval", "data_reporting_interval",   TuyaAlarmXform::Div2 },
    { 9, "device_locating",                "device_locating_threshold"  },
};
inline constexpr TuyaAlarmTable kAlarmThreshold8{ kAlarmDefsThreshold8, 8 };

}  // namespace zhc::devices::nous
