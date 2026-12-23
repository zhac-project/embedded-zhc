// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// The melodies of the NEO sirens NAS-AB02B0 and NAS-AB02B2: z2m writes an enum datapoint (sendDataPointEnum(…,
// parseInt(value))) whose raw value is the melody's number, 1..18.
#pragma once

#include "definitions/tuya/_shared.hpp"

namespace zhc::devices::neo {

inline constexpr ::zhc::tuya::TuyaEnumEntry kMelodies[] = {
    {1, "1"},   {2, "2"},   {3, "3"},   {4, "4"},   {5, "5"},   {6, "6"},   {7, "7"},   {8, "8"},   {9, "9"},
    {10, "10"}, {11, "11"}, {12, "12"}, {13, "13"}, {14, "14"}, {15, "15"}, {16, "16"}, {17, "17"}, {18, "18"},
};
inline constexpr const char* kMelodyValues[] = {"1",  "2",  "3",  "4",  "5",  "6",  "7",  "8",  "9",
                                                "10", "11", "12", "13", "14", "15", "16", "17", "18"};

}  // namespace zhc::devices::neo
