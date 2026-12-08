// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Profalux MAI-ZTP20F cover remote. z2m gives it its own definition (MAI-ZTP20 keeps
// MAI-ZTP20C / MAI-ZTP22C) because it sends its cover commands as genLevelCtrl groupcasts:
//   fzLocal.cover_remote_move (commandMove / MoveWithOnOff: movemode 1 -> "down", else "up"),
//   fzLocal.cover_remote_stop (commandStop / StopWithOnOff -> "stop").
// m.battery({voltage: true, voltageToPercentage: {min: 2200, max: 3100}, percentageReporting: false}) —
//   battery from batteryVoltage, no reporting; m.forcePowerSource({powerSource: "Battery"}).
// Deferred: mLocal.pollBatteryVoltage (a daily genPowerCfg batteryVoltage read — the hub has no generic
// poll); without it the battery shows when the remote reports or answers a read.
// z2m-source: profalux.ts #MAI-ZTP20F
#include "definitions/_generic/_shared.hpp"

namespace zhc::devices::profalux {
namespace {
namespace g = ::zhc::generic;

bool fz_cover_remote_move(const DecodedMessage& msg, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    const std::size_t off = msg.manufacturer_specific ? 5u : 3u;
    if (msg.raw_data.size() < off + 1) return false;
    Value v{}; v.type = ValueType::StringRef; v.str = msg.raw_data[off] == 1 ? "down" : "up";
    out.put("action", v);
    return true;
}
bool fz_cover_remote_stop(const DecodedMessage&, const FzConverter&, const PreparedDefinition&, RuntimeContext&,
                          FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    Value v{}; v.type = ValueType::StringRef; v.str = "stop";
    out.put("action", v);
    return true;
}
constexpr FzConverter level_cmd(std::uint16_t cmd, FromZigbeeFn fn) {
    return FzConverter{
        .family = FrameFamily::Zcl, .cluster = "genLevelCtrl", .type_mask = type_bit(MessageType::Command),
        .command_id = cmd, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT, .frame_flags_mask = 0,
        .frame_flags_value = 0, .direction = Direction::ClientToServer, .fn = { .zcl_fn = fn }, .user_config = nullptr,
    };
}
constexpr FzConverter kFzMove = level_cmd(0x01, fz_cover_remote_move);
constexpr FzConverter kFzMoveWithOnOff = level_cmd(0x05, fz_cover_remote_move);
constexpr FzConverter kFzStop = level_cmd(0x03, fz_cover_remote_stop);
constexpr FzConverter kFzStopWithOnOff = level_cmd(0x07, fz_cover_remote_stop);
constexpr g::BatteryVoltageRange kRange{ 2200, 3100 };
constexpr FzConverter kFzBatteryVoltage = g::battery_voltage_pct_fz(&kRange);

const FzConverter* const kFz[] = {
    &kFzMove, &kFzMoveWithOnOff, &kFzStop, &kFzStopWithOnOff, &g::kFzBattery, &kFzBatteryVoltage };
constexpr const char* kActions[] = { "up", "down", "stop" };
constexpr Expose kExp[] = {
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
    {"voltage", ExposeType::Numeric, Access::State, "mV", "Reported battery voltage in millivolts", nullptr, 0,
     ExposeCategory::Diagnostic},
    {"action", ExposeType::Enum, Access::State, nullptr, "Triggered action (e.g. a button click)", kActions,
     sizeof(kActions) / sizeof(kActions[0])},
};
constexpr const char* kModels[] = { "MAI-ZTP20F" };
}  // namespace

extern const PreparedDefinition kDef_MAI_ZTP20F{
    .zigbee_models=kModels, .zigbee_models_count=sizeof(kModels)/sizeof(kModels[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="MAI-ZTP20F", .vendor="Profalux",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=nullptr, .to_zigbee_count=0,
    .configure=nullptr, .on_event=nullptr,
    .power_source_override=0x03,   // m.forcePowerSource Battery
};

}  // namespace zhc::devices::profalux
