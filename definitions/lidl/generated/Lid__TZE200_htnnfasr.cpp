// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Auto-generated from z2m devices/lidl.ts (fingerprint TS0601 / _TZE200_htnnfasr).
// z2m-source: lidl.ts #PSBZS A1 (C5D: genOnOff bind, reporting.onOff {max: 0xffff}).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/_shared_tables/tables.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"
namespace zhc::devices::lidl {
namespace {

static constexpr const auto& kEnum__TZE200_htnnfasr_reset_frost_lock_dp109 = ::zhc::shared_tables::kTbl_TuyaEnumEntry_b9b9bac5abd2;

constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE200_htnnfasr[] = {
    { 1, "state", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 5, "timer", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 6, "time_left", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 11, "battery", ::zhc::TuyaDpType::Numeric, 1, nullptr, 0, 0 },
    { 108, "frost_lock", ::zhc::TuyaDpType::Bool, 1, nullptr, 0, 0 },
    { 109, "reset_frost_lock", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE200_htnnfasr_reset_frost_lock_dp109, sizeof(kEnum__TZE200_htnnfasr_reset_frost_lock_dp109)/sizeof(kEnum__TZE200_htnnfasr_reset_frost_lock_dp109[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE200_htnnfasr{ kEntries__TZE200_htnnfasr, 6 };
constexpr FzConverter kFzDp__TZE200_htnnfasr{
    .family            = FrameFamily::TuyaDp,
    .cluster           = "manuSpecificTuya",
    .type_mask         = type_bit(MessageType::Command),
    .command_id        = WILDCARD_CMD_ID,
    .attr_id           = WILDCARD_ATTR_ID,
    .endpoint          = WILDCARD_ENDPOINT,
    .frame_flags_mask  = 0,
    .frame_flags_value = 0,
    .direction         = Direction::ServerToClient,
    .fn                = { .tuya_fn = &::zhc::tuya::fz_tuya_datapoints },
    .user_config       = &kMap__TZE200_htnnfasr,
};
const FzConverter* const kFz__TZE200_htnnfasr[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &kFzDp__TZE200_htnnfasr,
};
constexpr TzConverter kTzDp__TZE200_htnnfasr{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE200_htnnfasr,
};
const TzConverter* const kTz__TZE200_htnnfasr[] = { &kTzDp__TZE200_htnnfasr };
constexpr const char* kM__TZE200_htnnfasr[] = { "TS0601" };
constexpr const char* kN__TZE200_htnnfasr[] = { "_TZE200_htnnfasr" };
}  // namespace

// Exposes: z2m's list for the keys this definition decodes (access round 2026-12-14): `timer` writable, `frost_lock` read-only, the placeholder `action` row gone.
constexpr const char* kEnum_lidl_reset_frost_lock[] = { "RESET" };
constexpr Expose kAutoExposes[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %, can take up to 24 hours before reported", nullptr, 0, ExposeCategory::Diagnostic, 0, 100},
    {"state", ExposeType::Binary, Access::StateSet, nullptr, "On/off state of the switch", nullptr, 0},
    {"timer", ExposeType::Numeric, Access::StateSet, "min", "Auto off after specific time for manual watering.", nullptr, 0, ExposeCategory::State, 1, 599},
    {"time_left", ExposeType::Numeric, Access::State, "min", "Remaining time until the watering turns off.", nullptr, 0},
    {"frost_lock", ExposeType::Binary, Access::State, nullptr, "Indicates if the frost guard is currently active. If the temperature drops below 5\xc2\xb0"" C, device activates frost guard and disables irrigation. You need to reset the frost guard to activate irrigation again. Note: There is no way to enable frost guard manually.", nullptr, 0},
    {"reset_frost_lock", ExposeType::Enum, Access::Set, nullptr, "Resets frost lock to make the device workable again.", kEnum_lidl_reset_frost_lock, 1},
};

static constexpr const auto& kAutoBindings = ::zhc::shared_tables::kTbl_BindingSpec_4d448fc26748;
// --- end auto-generated block ---

// z2m binds genOnOff only to throttle its report (fz.ignore_onoff_report; the DPs carry state).
constexpr ReportingSpec kZ2mReports[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65535, 0, 0},
};

extern const PreparedDefinition kDefLid__TZE200_htnnfasr{
    .zigbee_models=kM__TZE200_htnnfasr,.zigbee_models_count=sizeof(kM__TZE200_htnnfasr)/sizeof(kM__TZE200_htnnfasr[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE200_htnnfasr,.manufacturer_names_count=1,
    .model="PSBZS A1",.vendor="Lidl",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=nullptr,.white_labels_count=0,
    .from_zigbee=kFz__TZE200_htnnfasr,
    .from_zigbee_count=sizeof(kFz__TZE200_htnnfasr)/sizeof(kFz__TZE200_htnnfasr[0]),
    .to_zigbee=kTz__TZE200_htnnfasr,
    .to_zigbee_count=sizeof(kTz__TZE200_htnnfasr)/sizeof(kTz__TZE200_htnnfasr[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
    .reports=kZ2mReports,
    .reports_count=sizeof(kZ2mReports)/sizeof(kZ2mReports[0]),
};
}  // namespace zhc::devices::lidl
