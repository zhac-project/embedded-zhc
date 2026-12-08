// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Manhot MH03-1Z / 2Z / 3Z / 4Z / 6Z / 8Z-OLED screen switches (TS0601, Tuya datapoints).
// z2m: tuyaBase({dp: true}) (magic packet at configure), m.deviceEndpoints({l1 … lN: 1}) — every channel
//   is a datapoint on endpoint 1, so the keys carry the channel and no endpoint map is needed here.
//   Layout in manhot/_shared.hpp; switch names are text datapoints (read and written as text).
// Deferred: the mcuVersionRequest tuyaBase sends at configure.
// z2m-source: manhot.ts #MH03-1Z-OLED, #MH03-2Z-OLED, #MH03-3Z-OLED, #MH03-4Z-OLED, #MH03-6Z-OLED,
// #MH03-8Z-OLED
#include "definitions/manhot/_shared.hpp"

namespace zhc::devices::manhot {
namespace {
constexpr const char* kTs0601[] = { "TS0601" };
}  // namespace

namespace mh03_1z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_COMMON,
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_COMMON,
};
constexpr const char* kManus[] = { "_TZE284_ncc7uahd", "_TZE28C1000000_ncc7uahd" };
}  // namespace mh03_1z
MANHOT_SWITCH_DEF(kDef_MH03_1Z_OLED, "MH03-1Z-OLED", mh03_1z);

namespace mh03_2z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_GANG(2, 2, 8),
        MANHOT_DP_COMMON,
        MANHOT_DP_PRESS(2),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_GANG(2),
    MANHOT_EXP_COMMON,
    MANHOT_EXP_PRESS(2),
};
constexpr const char* kManus[] = { "_TZE284_dnhhp8ew", "_TZE28C1000000_dnhhp8ew" };
}  // namespace mh03_2z
MANHOT_SWITCH_DEF(kDef_MH03_2Z_OLED, "MH03-2Z-OLED", mh03_2z);

namespace mh03_3z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_GANG(2, 2, 8),
        MANHOT_DP_GANG(3, 3, 9),
        MANHOT_DP_COMMON,
        MANHOT_DP_PRESS(3),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_GANG(2),
    MANHOT_EXP_GANG(3),
    MANHOT_EXP_COMMON,
    MANHOT_EXP_PRESS(3),
};
constexpr const char* kManus[] = { "_TZE284_59dz7ioi", "_TZE28C1000000_59dz7ioi" };
}  // namespace mh03_3z
MANHOT_SWITCH_DEF(kDef_MH03_3Z_OLED, "MH03-3Z-OLED", mh03_3z);

namespace mh03_4z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_GANG(2, 2, 8),
        MANHOT_DP_GANG(3, 3, 9),
        MANHOT_DP_GANG(4, 4, 10),
        MANHOT_DP_COMMON,
        MANHOT_DP_PRESS(4),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_GANG(2),
    MANHOT_EXP_GANG(3),
    MANHOT_EXP_GANG(4),
    MANHOT_EXP_COMMON,
    MANHOT_EXP_PRESS(4),
};
constexpr const char* kManus[] = { "_TZE284_esnu2jxv", "_TZE28C1000000_esnu2jxv" };
}  // namespace mh03_4z
MANHOT_SWITCH_DEF(kDef_MH03_4Z_OLED, "MH03-4Z-OLED", mh03_4z);

namespace mh03_6z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_GANG(2, 2, 8),
        MANHOT_DP_GANG(3, 3, 9),
        MANHOT_DP_GANG(4, 4, 10),
        MANHOT_DP_GANG(5, 5, 11),
        MANHOT_DP_GANG(6, 6, 12),
        MANHOT_DP_COMMON,
        MANHOT_DP_PRESS(6),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_GANG(2),
    MANHOT_EXP_GANG(3),
    MANHOT_EXP_GANG(4),
    MANHOT_EXP_GANG(5),
    MANHOT_EXP_GANG(6),
    MANHOT_EXP_COMMON,
    MANHOT_EXP_PRESS(6),
};
constexpr const char* kManus[] = { "_TZE284_zykra2yj", "_TZE28C1000000_zykra2yj", "_TZE284_wkvfb2ld", "_TZE28C1000000_wkvfb2ld" };
}  // namespace mh03_6z
MANHOT_SWITCH_DEF(kDef_MH03_6Z_OLED, "MH03-6Z-OLED", mh03_6z);

namespace mh03_8z {
struct cfg {
    static constexpr ::zhc::tuya::TuyaDpMapEntry e[] = {
        MANHOT_DP_GANG(1, 1, 7),
        MANHOT_DP_GANG(2, 2, 8),
        MANHOT_DP_GANG(3, 3, 9),
        MANHOT_DP_GANG(4, 4, 10),
        MANHOT_DP_GANG(5, 5, 11),
        MANHOT_DP_GANG(6, 6, 12),
        MANHOT_DP_GANG(7, 114, 116),
        MANHOT_DP_GANG(8, 115, 117),
        MANHOT_DP_COMMON,
        MANHOT_DP_PRESS(8),
    };
    static constexpr ::zhc::tuya::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = ::zhc::tuya::factory::TuyaRw<cfg>;
constexpr Expose kExp[] = {
    MANHOT_EXP_GANG(1),
    MANHOT_EXP_GANG(2),
    MANHOT_EXP_GANG(3),
    MANHOT_EXP_GANG(4),
    MANHOT_EXP_GANG(5),
    MANHOT_EXP_GANG(6),
    MANHOT_EXP_GANG(7),
    MANHOT_EXP_GANG(8),
    MANHOT_EXP_COMMON,
    MANHOT_EXP_PRESS(8),
};
constexpr const char* kManus[] = { "_TZE284_hwv3by9k", "_TZE28C1000000_hwv3by9k", "_TZE284_4ngwn2pj", "_TZE28C1000000_4ngwn2pj" };
}  // namespace mh03_8z
MANHOT_SWITCH_DEF(kDef_MH03_8Z_OLED, "MH03-8Z-OLED", mh03_8z);

}  // namespace zhc::devices::manhot
