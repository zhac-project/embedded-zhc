// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
// Tier 2: Repenic Ltd. RS-T03AZG smart plug with power monitoring (zigbeeModels
// RS-T03AZG, RS-R03AZG; new in z2m v26.126.0..v26.133.0).
// m.onOff (no power-on behaviour) + m.electricityMeter() (power, voltage,
// current from haElectricalMeasurement, energy from seMetering) +
// remote_mode: repenicPrivateE00B 0xE00B attr 0x0000 enum8 {load 0, remote 1},
// read and written without a manufacturer code.
// 0xE00B has no name in zhc/cluster_names.hpp; since D1 its frames reach only the cluster-less converter, which
// the unnamed gate keeps on unnamed, non-manufacturer frames (W6-T3: genOnOff / seMetering are no longer wrapped,
// so their manufacturer-specific frames decode as z2m's).
// Meter reporting: z2m scales each change by the divisor/multiplier it reads at
// configure time; the rows below assume 1/1 (power 5, voltage 5, current and
// energy 1 raw unit).
// z2m-source: repenic_ltd.ts #RS-T03AZG.
#include "definitions/_generic/_shared.hpp"
#include "definitions/_generic/metering.hpp"
#include "definitions/_shared_tables/tables.hpp"

namespace zhc::devices::repenic_ltd {
namespace {

namespace g = ::zhc::generic;

// The unnamed-cluster gate (repenicPrivateE00B 0xE00B): frames of unnamed clusters only, non-manufacturer-specific.
// Named converters need no wrapper (W6-T3; a named gate dropped manufacturer-specific frames, D1 M-3).
bool fz_gated(const DecodedMessage& msg, const FzConverter& self, const PreparedDefinition& def,
              RuntimeContext& ctx, FixedPayload<ZHC_FIXED_PAYLOAD_CAP>& out) {
    if (msg.cluster != nullptr || msg.manufacturer_specific) return false;
    const auto* inner = static_cast<const FzConverter*>(self.user_config);
    return inner->fn.zcl_fn(msg, *inner, def, ctx, out);
}
constexpr FzConverter gated(const FzConverter* inner) {
    FzConverter c = g::zcl_attr_fz(nullptr, nullptr);
    c.fn.zcl_fn = fz_gated;
    c.user_config = inner;
    return c;
}

constexpr g::ZclWriteLookup kRemoteModes[] = { {"load", 0}, {"remote", 1} };
constexpr g::ZclAttrRow kRemoteRows[] = {
    { 0x0000, "remote_mode", 1, kRemoteModes, sizeof(kRemoteModes)/sizeof(kRemoteModes[0]) },
};
constexpr g::ZclAttrMap kRemoteMap{ kRemoteRows, sizeof(kRemoteRows)/sizeof(kRemoteRows[0]) };
constexpr FzConverter kFzRemoteRaw = g::zcl_attr_fz(nullptr, &kRemoteMap);
constexpr FzConverter kFzRemote = gated(&kFzRemoteRaw);
constexpr g::ZclWriteSpec kRemoteSpec{
    "remote_mode", 0x0000, 0x30, 0, kRemoteModes, sizeof(kRemoteModes)/sizeof(kRemoteModes[0]) };
constexpr TzConverter kTzRemote = g::zcl_write_tz("repenicPrivateE00B", 0xE00B, &kRemoteSpec);

const FzConverter* const kFz[] = {
    &g::kFzOnOff,
    &g::kFzMetering,
    &g::kFzElectricalMeasurement,
    &kFzRemote,
};
const TzConverter* const kTz[] = {
    &g::kTzOnOff,
    &kTzRemote,
};
constexpr const char* kRemoteLabels[] = { "load", "remote" };
constexpr Expose kExp[] = {
    {"state", ExposeType::Binary, Access::StateSet, nullptr, nullptr, nullptr, 0},
    {"power", ExposeType::Numeric, Access::State, "W", nullptr, nullptr, 0},
    {"voltage", ExposeType::Numeric, Access::State, "V", nullptr, nullptr, 0},
    {"current", ExposeType::Numeric, Access::State, "A", nullptr, nullptr, 0},
    {"energy", ExposeType::Numeric, Access::State, "kWh", nullptr, nullptr, 0},
    {"remote_mode", ExposeType::Enum, Access::StateSet, nullptr,
     "Remote controller mode: with load or remote only", kRemoteLabels, 2},
};
constexpr const char* kM[] = { "RS-T03AZG", "RS-R03AZG" };
static constexpr const auto& kBind = ::zhc::shared_tables::kTbl_BindingSpec_746d9436dcef;
constexpr ReportingSpec kRep[] = {
    {1, 0x0006, 0x0000, 0x10, 0, 65000, 1, 0},    // onOff MIN..MAX
    ZHC_METER_REPORTS_DEFAULT,
};
static constexpr const auto& kMeterSteps_Def_RS_T03AZG = ::zhc::shared_tables::kTbl_ConfigStep_b46e42596c31;
}  // namespace

extern const PreparedDefinition kDef_RS_T03AZG{
    .zigbee_models=kM, .zigbee_models_count=sizeof(kM)/sizeof(kM[0]),
    .manufacturer_name_prefix=nullptr,
    .manufacturer_names=nullptr, .manufacturer_names_count=0,
    .model="RS-T03AZG", .vendor="RepenicLtd",
    .meta=nullptr, .exposes=kExp, .exposes_count=sizeof(kExp)/sizeof(kExp[0]),
    .white_labels=nullptr, .white_labels_count=0,
    .from_zigbee=kFz, .from_zigbee_count=sizeof(kFz)/sizeof(kFz[0]),
    .to_zigbee=kTz, .to_zigbee_count=sizeof(kTz)/sizeof(kTz[0]),
    .configure=nullptr, .on_event=nullptr,
    .bindings=kBind, .bindings_count=sizeof(kBind)/sizeof(kBind[0]),
    .bindings_optional_count=2,
    .reports=kRep, .reports_count=sizeof(kRep)/sizeof(kRep[0]),
    .config_steps=kMeterSteps_Def_RS_T03AZG,
    .config_steps_count=sizeof(kMeterSteps_Def_RS_T03AZG)/sizeof(kMeterSteps_Def_RS_T03AZG[0]),
};

}  // namespace zhc::devices::repenic_ltd
