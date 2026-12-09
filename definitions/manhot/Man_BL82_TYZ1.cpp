// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Manhot BL82-TYZ1 cover motor LPD (TS0601 _TZE284_7qc2wlqr / _TZE2841000000_7qc2wlqr).
// z2m: tuyaBase({dp: true}); DP1 state (coverAction OPEN 0 / STOP 1 / CLOSE 2 / CONTINUE 3), DP2 position
//   (coverPosition: also publishes state CLOSE at 0 else OPEN), DP3 position (raw), DP5 motor_direction
//   (normal 0 / reversed 1), DP13 battery (raw), DP6 auto_power (onOff). A position write goes to DP2, the
//   first datapoint z2m finds for the key.
// Deferred: the mcuVersionRequest tuyaBase sends at configure.
// z2m-source: manhot.ts #BL82-TYZ1
#include "definitions/manhot/_shared.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::manhot {
namespace {
namespace t = ::zhc::tuya;
static constexpr const auto& kAction = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7a3beb063c72;
static constexpr const auto& kDirection = ::zhc::shared_tables::kTbl_TuyaEnumEntry_7632ffaebe7f;
struct cfg {
    static constexpr t::TuyaDpMapEntry e[] = {
        t::dp::enum_lookup(1, "state", kAction, sizeof(kAction) / sizeof(kAction[0])),
        t::dp::cover_position(2, "position"),
        t::dp::numeric(3, "position"),
        t::dp::enum_lookup(5, "motor_direction", kDirection, sizeof(kDirection) / sizeof(kDirection[0])),
        t::dp::numeric(13, "battery"),
        t::dp::binary(6, "auto_power"),
    };
    static constexpr t::TuyaDatapointMap dp_map{ e, sizeof(e) / sizeof(e[0]) };
};
using FX = t::factory::TuyaRw<cfg>;
constexpr const char* kStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kDirections[] = { "normal", "reversed" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kStates, sizeof(kStates) / sizeof(kStates[0])},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, "Motor rotation direction", kDirections,
     sizeof(kDirections) / sizeof(kDirections[0]), ExposeCategory::Config},
    {"auto_power", ExposeType::Binary, Access::StateSet, nullptr, "Manual pull, automatic run", nullptr, 0},
};
constexpr const char* kModels[] = { "TS0601" };
constexpr const char* kManus[] = { "_TZE284_7qc2wlqr", "_TZE2841000000_7qc2wlqr" };
}  // namespace

extern const PreparedDefinition kDef_BL82_TYZ1{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus, .manufacturer_names_count=sizeof(kManus)/sizeof(kManus[0]),
    .model="BL82-TYZ1", .vendor="Manhot",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=FX::fz_list, .from_zigbee_count=FX::fz_count,
    .to_zigbee=FX::tz_list, .to_zigbee_count=FX::tz_count,
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};

}  // namespace zhc::devices::manhot
