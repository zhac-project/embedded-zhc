// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Honyar U86Z223A10-ZJU01(GD) — per-socket hand port (z2m v26.139.0 parity).
// Smart power socket 10A with USB (with power monitoring)
// z2m-source: honyar.ts #U86Z223A10-ZJU01(GD)
//   fromZigbee [fz.on_off, fz.electrical_measurement, fz.metering], toZigbee [tz.on_off]
//   endpoint {l1: 1, l2: 2}, meta {multiEndpoint, multiEndpointSkip: [energy, current, voltage, power]}
//   configure: tuya.configureMagicPacket; bind genOnOff + haElectricalMeasurement + seMetering on 1,
//              genOnOff on 2; activePower {10, 3600, 10}, rmsCurrent {10, 3600, 50},
//              rmsVoltage {10, 3600, 10}, currentSummDelivered {10, 3600, 257} on 1; saves
//              seMetering divisor 1000 and acVoltage / acCurrent / acPower divisors 10 / 1000 / 10.
//
// state_l1 / state_l2 per socket; the meter (endpoint 1) publishes bare power / current / voltage /
// energy scaled by the saved divisors (power also from seMetering instantaneousDemand, as fz.metering;
// z2m neither reports nor reads it). z2m's readMeteringMultiplierDivisor is not ported: its result is
// overwritten by the saved divisor right after. The hub sends the magic packet after the binds and
// reports (its configure order); z2m sends it first.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/lumi/_shared.hpp"
#include "definitions/tuya/_shared.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::honyar {
namespace {
constexpr ::zhc::lumi::LumiPowerCalibration kPower{10, 1000, 10};
// The saved seMetering divisor (pinned): energy / 1000, instantaneousDemand × 1000 / 1000.
constexpr ::zhc::generic::MeterPin kMeterPin[] = { {0x0302, 1, 1000, 0} };
constexpr ::zhc::generic::MeterPins kMeter{kMeterPin, sizeof(kMeterPin) / sizeof(kMeterPin[0])};
constexpr FzConverter kFzPower{
    .family=FrameFamily::Zcl, .cluster="haElectricalMeasurement",
    .type_mask=type_bit(MessageType::AttributeReport) | type_bit(MessageType::ReadResponse),
    .command_id=WILDCARD_CMD_ID, .attr_id=WILDCARD_ATTR_ID, .endpoint=WILDCARD_ENDPOINT,
    .frame_flags_mask=0, .frame_flags_value=0, .direction=Direction::ServerToClient,
    .fn={.zcl_fn=&::zhc::lumi::fz_lumi_power}, .user_config=&kPower };
constexpr FzConverter kFzMeter = ::zhc::generic::metering_fz(&kMeter);

const FzConverter* const kFz_U86Z223A10_ZJU01_GD_[] = {
    &::zhc::generic::kFzOnOff,
    &kFzPower,
    &kFzMeter,
};
static constexpr const auto& kTz_U86Z223A10_ZJU01_GD_ = ::zhc::shared_tables::kTbl_TzPtr_19d4b7010b2f;
constexpr const char* kModels_U86Z223A10_ZJU01_GD_[] = { "HY0157" };

static constexpr const auto& kEndpoints_U86Z223A10_ZJU01_GD_ = ::zhc::shared_tables::kTbl_EndpointLabel_d0ebf47e9301;
constexpr const char* kSkip_U86Z223A10_ZJU01_GD_[] = { "energy", "current", "voltage", "power" };
constexpr Expose kExposes_U86Z223A10_ZJU01_GD_[] = {
    {"state_l1", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"state_l2", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
};
static constexpr const auto& kBindings_U86Z223A10_ZJU01_GD_ = ::zhc::shared_tables::kTbl_BindingSpec_2689c244db98;
constexpr ReportingSpec kReports_U86Z223A10_ZJU01_GD_[] = {
    {1, 0x0B04, 0x050B, 0x29, 10, 3600, 10, 0},
    {1, 0x0B04, 0x0508, 0x21, 10, 3600, 50, 0},
    {1, 0x0B04, 0x0505, 0x21, 10, 3600, 10, 0},
    {1, 0x0702, 0x0000, 0x25, 10, 3600, 257, 0},
};
constexpr ConfigStep kMeterSteps_Def_U86Z223A10_ZJU01_GD_[] = {
    {::zhc::ConfigStepOp::Read, 1, 0x0000, 0x00, 0, ::zhc::tuya::kTuyaMagicPacketAttrs,
     sizeof(::zhc::tuya::kTuyaMagicPacketAttrs), 0},   // = kConfigStepsTuyaMagicPacket (tuyaBase configure)
    ZHC_METER_READ_EP(1, 0x0702, ::zhc::generic::kReadMeteringScale),
};
}  // namespace

extern const PreparedDefinition kDef_U86Z223A10_ZJU01_GD_{
    .zigbee_models=kModels_U86Z223A10_ZJU01_GD_, .zigbee_models_count=sizeof(kModels_U86Z223A10_ZJU01_GD_)/sizeof(kModels_U86Z223A10_ZJU01_GD_[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="U86Z223A10-ZJU01(GD)", .vendor="Honyar",
    .meta=nullptr, .exposes=kExposes_U86Z223A10_ZJU01_GD_, .exposes_count=sizeof(kExposes_U86Z223A10_ZJU01_GD_)/sizeof(kExposes_U86Z223A10_ZJU01_GD_[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz_U86Z223A10_ZJU01_GD_, .from_zigbee_count=sizeof(kFz_U86Z223A10_ZJU01_GD_)/sizeof(kFz_U86Z223A10_ZJU01_GD_[0]),
    .to_zigbee=kTz_U86Z223A10_ZJU01_GD_, .to_zigbee_count=sizeof(kTz_U86Z223A10_ZJU01_GD_)/sizeof(kTz_U86Z223A10_ZJU01_GD_[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBindings_U86Z223A10_ZJU01_GD_, .bindings_count=sizeof(kBindings_U86Z223A10_ZJU01_GD_)/sizeof(kBindings_U86Z223A10_ZJU01_GD_[0]),
    .reports=kReports_U86Z223A10_ZJU01_GD_, .reports_count=sizeof(kReports_U86Z223A10_ZJU01_GD_)/sizeof(kReports_U86Z223A10_ZJU01_GD_[0]),
    .config_steps=kMeterSteps_Def_U86Z223A10_ZJU01_GD_,
    .config_steps_count=sizeof(kMeterSteps_Def_U86Z223A10_ZJU01_GD_)/sizeof(kMeterSteps_Def_U86Z223A10_ZJU01_GD_[0]),
    .endpoint_map=kEndpoints_U86Z223A10_ZJU01_GD_, .endpoint_map_count=sizeof(kEndpoints_U86Z223A10_ZJU01_GD_)/sizeof(kEndpoints_U86Z223A10_ZJU01_GD_[0]),
    .endpoint_skip_keys=kSkip_U86Z223A10_ZJU01_GD_,
    .endpoint_skip_keys_count=sizeof(kSkip_U86Z223A10_ZJU01_GD_)/sizeof(kSkip_U86Z223A10_ZJU01_GD_[0]),
};

}  // namespace zhc::devices::honyar
