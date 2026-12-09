// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Moes ZC-LP01 smart sliding window pusher, TS0601 `_TZ3210_5rta89nj` (W6-T7c2 port; the generated stub
// drove a ZCL cover the device does not have).
// z2m: tuyaBase({dp: true}) + dpBattery({dp: 4}), meta tuyaSendCommand "sendData" (every write is command 0x04):
//   DP102 state lookup {OPEN 0, STOP 2, CLOSE 1}, DP104 position (coverPosition), DP105 charging (trueFalse1),
//   DP106 automatic_mode {ON 1, OFF 0}, DP110 slow_mode (onOffEnumOn1), DP112 button_position {UP 1, DOWN 0}.
//   The plain-number lookups are value datapoints (type 2) both ways; a report of the enum type also decodes
//   (as EPJ-ZB, the same pusher under the Nova Digital name). Binary keys publish Bool (house rule).
// Deferred: the invert_cover option (hub has no definition options), tuyaBase's mcuVersionRequest.
// z2m-source: moes.ts #ZC-LP01
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/dp.hpp"
#include "definitions/tuya/dp_extra.hpp"
#include "definitions/tuya/extend.hpp"
#include "definitions/tuya/send_data.hpp"
#include "definitions/_shared_tables/tables_tuya.hpp"

namespace zhc::devices::moes {
namespace {
namespace t = ::zhc::tuya;
#define N(a) a, sizeof(a) / sizeof(a[0])
static constexpr const auto& kState = ::zhc::shared_tables::kTbl_TuyaEnumEntry_795fd82540aa;
static constexpr const auto& kOnOff = ::zhc::shared_tables::kTbl_TuyaEnumEntry_64c830a7c845;
constexpr t::TuyaEnumEntry kButton[] = { {1, "UP"}, {0, "DOWN"} };
static constexpr const auto& kOne = ::zhc::shared_tables::kTbl_TuyaEnumEntry_3d9ef1024912;
static constexpr const auto& kOn = ::zhc::shared_tables::kTbl_TuyaEnumEntry_df7101932ca2;
constexpr t::TuyaDpMapEntry kRead[] = {
    t::dp::numeric(4, "battery"),
    t::dp::numeric_lookup(102, "state", N(kState)), t::dp::enum_lookup(102, "state", N(kState)),
    t::dp::cover_position(104, "position"),
    { 105, "charging", TuyaDpType::Enum, 1, N(kOne), t::kTuyaDpFlagEnumBool }, t::dp::value_is(105, "charging", N(kOne)),
    { 106, "automatic_mode", TuyaDpType::Enum, 1, N(kOn), t::kTuyaDpFlagEnumBool },
    t::dp::value_is(106, "automatic_mode", N(kOn)),
    { 110, "slow_mode", TuyaDpType::Enum, 1, N(kOn), t::kTuyaDpFlagEnumBool }, t::dp::value_is(110, "slow_mode", N(kOn)),
    t::dp::numeric_lookup(112, "button_position", N(kButton)), t::dp::enum_lookup(112, "button_position", N(kButton)),
};
constexpr t::TuyaDpMapEntry kWrite[] = {
    t::dp::numeric_lookup(102, "state", N(kState)),
    t::dp::numeric(104, "position"),
    t::dp::numeric_lookup(106, "automatic_mode", N(kOnOff)),
    t::dp::enum_lookup(110, "slow_mode", N(kOnOff)),
    t::dp::numeric_lookup(112, "button_position", N(kButton)),
};
constexpr t::TuyaDatapointMap kReadMap{ kRead, sizeof(kRead) / sizeof(kRead[0]) };
constexpr t::TuyaDatapointMap kWriteMap{ kWrite, sizeof(kWrite) / sizeof(kWrite[0]) };

constexpr FzConverter kFzDp{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &t::fz_tuya_datapoints }, .user_config = &kReadMap };
const FzConverter* const kFz[] = { &t::kFzTuyaMcuSyncTime, &kFzDp };

// The binary keys take true / false as their ON / OFF.
bool tz_dp(std::string_view key, const Value& input, const TzConverter& self, const PreparedDefinition& def,
           RuntimeContext& ctx, std::span<std::uint8_t> out, std::size_t& out_size) {
    Value v = input;
    if ((key == "automatic_mode" || key == "slow_mode") && input.type == ValueType::Bool) {
        v = Value{}; v.type = ValueType::StringRef; v.str = input.b ? "ON" : "OFF";
    }
    return t::tz_tuya_send_data(key, v, self, def, ctx, out, out_size);
}
constexpr TzConverter kTzDp{ .key = nullptr, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00,
                             .command_id = 0x04, .fn = &tz_dp, .user_config = &kWriteMap };
const TzConverter* const kTz[] = { &kTzDp };

constexpr const char* kStates[] = { "OPEN", "CLOSE", "STOP" };
constexpr const char* kButtonOpts[] = { "UP", "DOWN" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, N(kStates)},
    {"position", ExposeType::Numeric, Access::StateSet, "%", "Position of this cover", nullptr, 0,
     ExposeCategory::State, 0, 100, 0},
    {"charging", ExposeType::Binary, Access::State, nullptr, "Whether the device is being charged via USB-C", nullptr, 0},
    {"automatic_mode", ExposeType::Binary, Access::StateSet, nullptr,
     "When set to `ON`, the device will start pushing in the same direction the window was pushed", nullptr, 0},
    {"slow_mode", ExposeType::Binary, Access::StateSet, nullptr, "Operate the motor slower and quieter than normal",
     nullptr, 0, ExposeCategory::Config},
    {"button_position", ExposeType::Enum, Access::StateSet, nullptr, "Swaps the behavior of the device's physical buttons",
     N(kButtonOpts)},
    {"battery", ExposeType::Numeric, Access::State, "%", "Remaining battery in %", nullptr, 0,
     ExposeCategory::Diagnostic, 0, 100, 0},
};
#undef N
constexpr const char* kModels_ZC_LP01[] = { "TS0601" };
constexpr const char* kManus_ZC_LP01[] = { "_TZ3210_5rta89nj" };
}  // namespace

extern const PreparedDefinition kDef_ZC_LP01{
    .zigbee_models=kModels_ZC_LP01, .zigbee_models_count=sizeof(kModels_ZC_LP01)/sizeof(kModels_ZC_LP01[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kManus_ZC_LP01, .manufacturer_names_count=sizeof(kManus_ZC_LP01)/sizeof(kManus_ZC_LP01[0]),
    .model="ZC-LP01", .vendor="Moes",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(), .on_event=nullptr,
    .config_steps=::zhc::tuya::kConfigStepsTuyaMagicPacket,
    .config_steps_count=::zhc::tuya::kConfigStepsTuyaMagicPacketCount,
};

}  // namespace zhc::devices::moes
