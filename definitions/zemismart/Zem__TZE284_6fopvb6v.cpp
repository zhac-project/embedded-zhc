// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 3: Zem__TZE284_6fopvb6v cover motor — z2m parity v26.95.0.
// GRADUATED from definitions/zemismart/generated/Zem__TZE284_6fopvb6v.cpp.
// z2m v26.95.0 renamed the motor_direction labels: the inline lookup
// {forward:0, back:1} became valueConverter.tubularMotorDirection,
// {normal:0, reversed:1}. Wire values unchanged; only the published
// strings differ. Renamed for z2m parity (product decision).
// Auto-generated from z2m devices/zemismart.ts (fingerprint TS0601 / _TZE284_6fopvb6v).
#include "definitions/tuya/_shared.hpp"
#include "definitions/tuya/extend.hpp"
namespace zhc::devices::zemismart {
namespace {

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_6fopvb6v_motor_direction_dp5[] = {
    { 0, "normal" },
    { 1, "reversed" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kEnum__TZE284_6fopvb6v_motor_working_mode_dp106[] = {
    { 0, "continuous" },
    { 1, "intermittently" },
};

constexpr ::zhc::tuya::TuyaEnumEntry kH5OnOff[] = { {0, "off"}, {1, "on"} };
constexpr ::zhc::tuya::TuyaEnumEntry kH5SetReset[] = { {0, "RESET"}, {1, "SET"} };
constexpr ::zhc::tuya::TuyaDpMapEntry kEntries__TZE284_6fopvb6v[] = {
    { 5, "motor_direction", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_6fopvb6v_motor_direction_dp5, sizeof(kEnum__TZE284_6fopvb6v_motor_direction_dp5)/sizeof(kEnum__TZE284_6fopvb6v_motor_direction_dp5[0]) },
    { 106, "motor_working_mode", ::zhc::TuyaDpType::Enum, 1, kEnum__TZE284_6fopvb6v_motor_working_mode_dp106, sizeof(kEnum__TZE284_6fopvb6v_motor_working_mode_dp106)/sizeof(kEnum__TZE284_6fopvb6v_motor_working_mode_dp106[0]) },
};
constexpr ::zhc::tuya::TuyaDatapointMap kMap__TZE284_6fopvb6v{ kEntries__TZE284_6fopvb6v, sizeof(kEntries__TZE284_6fopvb6v) / sizeof(kEntries__TZE284_6fopvb6v[0]) };
// z2m tuyaDatapoints 101 / 103 / 104 / 105 (W6-H5 fix 1): valueConverterBasic.lookup {on / SET: true, off / RESET:
// false}. Written through their keyed writers; read only from a Bool datapoint (fz below): z2m's lookup.from finds
// no key for a number (it throws, and publishes nothing).
constexpr ::zhc::tuya::TuyaDpMapEntry kH5Entries[] = {
    { 101, "remote_pair", ::zhc::TuyaDpType::Bool, 1, kH5OnOff, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 103, "upper_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kH5SetReset, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 104, "middle_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kH5SetReset, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
    { 105, "lower_stroke_limit", ::zhc::TuyaDpType::Bool, 1, kH5SetReset, 2, ::zhc::tuya::kTuyaDpFlagBoolEnum },
};
constexpr ::zhc::tuya::TuyaDatapointMap kH5Map{ kH5Entries, 4 };
bool fz_h5_bools(std::span<const TuyaDpRecord> dps, const DecodedMessage&, const FzConverter&, const PreparedDefinition&,
                 RuntimeContext&, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    bool any = false;
    for (const TuyaDpRecord& r : dps) {
        if (r.dp_type != 0x01 || r.value.empty()) continue;
        const bool on = r.value[0] == 1;
        for (const auto& e : kH5Entries) {
            if (e.dp_id != r.dp_id) continue;
            Value x{}; x.type = ValueType::StringRef; x.str = e.enum_table[on ? 1 : 0].label;
            any |= out.put(e.out_key, x);
        }
    }
    return any;
}
constexpr FzConverter kFzH5Bools{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &fz_h5_bools }, .user_config = nullptr };
constexpr FzConverter kFzDp__TZE284_6fopvb6v{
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
    .user_config       = &kMap__TZE284_6fopvb6v,
};
constexpr std::uint8_t kH5DirectionDp = 5;
constexpr FzConverter kFzH5Direction{
    .family = FrameFamily::TuyaDp, .cluster = "manuSpecificTuya", .type_mask = type_bit(MessageType::Command),
    .command_id = WILDCARD_CMD_ID, .attr_id = WILDCARD_ATTR_ID, .endpoint = WILDCARD_ENDPOINT,
    .frame_flags_mask = 0, .frame_flags_value = 0, .direction = Direction::ServerToClient,
    .fn = { .tuya_fn = &::zhc::tuya::fz_tuya_tubular_motor_direction }, .user_config = &kH5DirectionDp };
const FzConverter* const kFz__TZE284_6fopvb6v[] = {
    &::zhc::tuya::kFzTuyaMcuSyncTime,
    &::zhc::tuya::kFzLegacyTuyaCover,   // z2m legacy.fz.tuya_cover first, then the datapoints (W6-H5)
    &kFzH5Direction,   // DP5 tubularMotorDirection: a Bool / string report too (W6-H5)
    &kFzH5Bools,       // DP101 / 103-105 lookups (fix 1)
    &kFzDp__TZE284_6fopvb6v,
};
constexpr TzConverter kTzDp__TZE284_6fopvb6v{
    .key         = nullptr,                // wildcard — claims any mapped key
    .cluster     = "manuSpecificTuya",
    .cluster_id  = 0xEF00,
    .command_id  = 0x00,
    .fn          = &::zhc::tuya::tz_tuya_datapoints,
    .user_config = &kMap__TZE284_6fopvb6v,
};
constexpr TzConverter h5_lookup_tz(const char* key) {
    return TzConverter{ .key = key, .cluster = "manuSpecificTuya", .cluster_id = 0xEF00, .command_id = 0x00,
                        .fn = &::zhc::tuya::tz_tuya_cover_state_ruling, .user_config = &kH5Map };
}
// valueConverterBasic.lookup: getFromLookup (word as given / lower / upper; a Bool or a number throws).
constexpr TzConverter kTzH5RemotePair = h5_lookup_tz("remote_pair"), kTzH5Upper = h5_lookup_tz("upper_stroke_limit"),
                      kTzH5Middle = h5_lookup_tz("middle_stroke_limit"), kTzH5Lower = h5_lookup_tz("lower_stroke_limit");
const TzConverter* const kTz__TZE284_6fopvb6v[] = {
    // z2m legacy.tz.tuya_cover_control for position / state (W6-H5), the datapoints for the rest.
    &::zhc::tuya::kTzLegacyTuyaCoverPosition, &::zhc::tuya::kTzLegacyTuyaCoverState, &kTzH5RemotePair, &kTzH5Upper, &kTzH5Middle, &kTzH5Lower, &kTzDp__TZE284_6fopvb6v,
};
constexpr const char* kM__TZE284_6fopvb6v[] = { "TS0601" };
constexpr const char* kN__TZE284_6fopvb6v[] = { "_TZE284_6fopvb6v" };
}  // namespace

// --- auto-generated by emit_expose_bindings.py ---
constexpr const char* kAutoExposes_motor_direction_values[] = { "normal", "reversed" };
constexpr const char* kAutoExposes_motor_working_mode_values[] = { "continuous", "intermittently" };
constexpr const char* kZmCoverStates[] = {"OPEN", "CLOSE", "STOP"};   // z2m Cover (fix 1)
constexpr const char* kH5PairValues[] = {"on", "off"};
constexpr const char* kH5LimitValues[] = {"SET", "RESET"};
constexpr Expose kAutoExposes[] = {
    // z2m te.coverPosition() (W6-H5; was a Binary state and an action z2m does not expose).
    {"state", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kZmCoverStates, 3},
    {"position", ExposeType::Numeric, Access::StateSet, "%", nullptr, nullptr, 0},
    {"remote_pair", ExposeType::Enum, Access::StateSet, nullptr, "Remote control pairing mode", kH5PairValues, 2},
    {"upper_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, "Set / Reset the upper stroke limit", kH5LimitValues, 2},
    {"middle_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, "Set / Reset the middle stroke limit", kH5LimitValues, 2},
    {"lower_stroke_limit", ExposeType::Enum, Access::StateSet, nullptr, "Set / Reset the lower stroke limit", kH5LimitValues, 2},
    {"motor_direction", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_motor_direction_values, sizeof(kAutoExposes_motor_direction_values)/sizeof(kAutoExposes_motor_direction_values[0])},
    {"motor_working_mode", ExposeType::Enum, Access::StateSet, nullptr, nullptr, kAutoExposes_motor_working_mode_values, sizeof(kAutoExposes_motor_working_mode_values)/sizeof(kAutoExposes_motor_working_mode_values[0])},
};

constexpr BindingSpec kAutoBindings[] = {
    {1, 0xEF00},
};
// --- end auto-generated block ---


constexpr WhiteLabel kWhiteLabels_Zem_TZE284_6fopvb6v[] = {
    {"Zemismart","ZM25R3"},
};
extern const PreparedDefinition kDefZem__TZE284_6fopvb6v{
    .zigbee_models=kM__TZE284_6fopvb6v,.zigbee_models_count=sizeof(kM__TZE284_6fopvb6v)/sizeof(kM__TZE284_6fopvb6v[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=kN__TZE284_6fopvb6v,.manufacturer_names_count=1,
    .model="ZM25R1",.vendor="Zemismart",
    .meta=nullptr,.exposes=kAutoExposes,.exposes_count=sizeof(kAutoExposes)/sizeof(kAutoExposes[0]),
    .white_labels=kWhiteLabels_Zem_TZE284_6fopvb6v, .white_labels_count=sizeof(kWhiteLabels_Zem_TZE284_6fopvb6v)/sizeof(kWhiteLabels_Zem_TZE284_6fopvb6v[0]),
    .from_zigbee=kFz__TZE284_6fopvb6v,
    .from_zigbee_count=sizeof(kFz__TZE284_6fopvb6v)/sizeof(kFz__TZE284_6fopvb6v[0]),
    .to_zigbee=kTz__TZE284_6fopvb6v,
    .to_zigbee_count=sizeof(kTz__TZE284_6fopvb6v)/sizeof(kTz__TZE284_6fopvb6v[0]),
    .configure=::zhc::tuya::extend::tuya_base_configure(),
    .on_event=nullptr,
.bindings=kAutoBindings,.bindings_count=sizeof(kAutoBindings)/sizeof(kAutoBindings[0]),
};
}  // namespace zhc::devices::zemismart
