// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Canonical ZCL cluster-id → z2m cluster-name table. Both the ESP-IDF
// adapter and the host fixture runner must stay in sync here; when they
// drift, FzConverter selectors (.cluster = "foo") silently stop
// matching for any cluster the decoder can't label. The Mi-Cube rotate
// regression (missing 0x000C / genAnalogInput) was caused by exactly
// that split.
//
// Add new clusters in numeric order. Returning `nullptr` for an unknown
// id is intentional — callers then leave `msg.cluster` null, and dispatch
// hands the frame only to converters whose cluster name stands for its id
// (`cluster_name_denotes` below; `cluster_match` in src/runtime/dispatch.cpp).

#include <cstdint>
#include <cstring>

namespace zhc {

inline const char* cluster_id_to_name(std::uint16_t cluster_id) {
    switch (cluster_id) {
        // General / ZCL foundation
        case 0x0000: return "genBasic";
        case 0x0001: return "genPowerCfg";
        case 0x0002: return "genDeviceTempCfg";
        case 0x0003: return "genIdentify";
        case 0x0004: return "genGroups";
        case 0x0005: return "genScenes";
        case 0x0006: return "genOnOff";
        case 0x0007: return "genOnOffSwitchCfg";
        case 0x0008: return "genLevelCtrl";
        case 0x0009: return "genAlarms";
        case 0x000A: return "genTime";
        case 0x000C: return "genAnalogInput";
        case 0x000D: return "genAnalogOutput";
        case 0x000E: return "genAnalogValue";
        case 0x000F: return "genBinaryInput";
        case 0x0010: return "genBinaryOutput";
        case 0x0011: return "genBinaryValue";
        case 0x0012: return "genMultistateInput";
        case 0x0013: return "genMultistateOutput";
        case 0x0014: return "genMultistateValue";
        case 0x0019: return "genOta";

        // Closures
        case 0x0101: return "closuresDoorLock";
        case 0x0102: return "closuresWindowCovering";

        // HVAC
        case 0x0201: return "hvacThermostat";
        case 0x0202: return "hvacFanCtrl";
        case 0x0204: return "hvacUserInterfaceCfg";

        // Lighting
        case 0x0300: return "lightingColorCtrl";
        case 0x0301: return "lightingBallastCfg";

        // Measurement & sensing
        case 0x0400: return "msIlluminanceMeasurement";
        case 0x0401: return "msIlluminanceLevelSensing";
        case 0x0402: return "msTemperatureMeasurement";
        case 0x0403: return "msPressureMeasurement";
        case 0x0404: return "msFlowMeasurement";
        case 0x0405: return "msRelativeHumidity";
        case 0x0406: return "msOccupancySensing";
        case 0x0408: return "msSoilMoisture";
        // 0x0409 (pHMeasurement) + 0x040A — abused by BYUN M415 gas/smoke
        // sensors as the alarm-CLEAR channel. z2m byun.ts decodes
        // `byun_smoke_false` from pHMeasurement measuredValue==0 and
        // `byun_gas_false` from the raw 0x040A frame (data[0]==0x18). Named
        // here so the vendor Fz selectors (definitions/byun/_shared.cpp)
        // match by cluster string.
        case 0x0409: return "pHMeasurement";
        case 0x040A: return "byunGasRaw";  // BYUN M415-5C gas-clear raw cluster (1034)
        case 0x040C: return "msCarbonMonoxide";
        case 0x040D: return "msCO2";
        case 0x042A: return "pm25Measurement";
        case 0x042B: return "msFormaldehyde";

        // Security & safety
        case 0x0500: return "ssIasZone";
        case 0x0501: return "ssIasAce";
        case 0x0502: return "ssIasWd";

        // Smart energy
        case 0x0702: return "seMetering";
        case 0x0704: return "seTunneling";

        // Home automation
        case 0x0B01: return "haMeterIdentification";
        case 0x0B02: return "haApplianceEventsAlerts";
        case 0x0B04: return "haElectricalMeasurement";
        case 0x0B05: return "haDiagnostic";

        // 0x6604 — Ensystec Leak-Protect custom cluster (z2m deviceAddCustomCluster
        // "EnsystecLeakProtect", manufacturerCode 0x6666). Named so its attributes
        // (0x6601 onLine collides with genOnOff's custom electricValveConnection)
        // reach only the converter for this cluster.
        case 0x6604: return "ensystecLeakProtect";

        // Vendor-specific
        // Herdsman's names: 0xE001 manuSpecificTuya3 (powerOnBehavior 0xD010,
        // switchMode 0xD020, switchType 0xD030, TS011F threshold commands),
        // 0xE002 manuSpecificTuya2 (z2m tuyaBase custom cluster: Linptech
        // TS0225 settings, Ekaza alarm attributes).
        case 0xE001: return "manuSpecificTuya3";
        case 0xE002: return "manuSpecificTuya2";
        case 0xE004: return "zosungIRControl";    // Tuya/Moes UFO-R11 — IR learn/control
        case 0xED00: return "zosungIRTransmit";   // Tuya/Moes UFO-R11 — chunked IR file transfer
        case 0xEF00: return "manuSpecificTuya";
        case 0xFC00: return "manuSpecificPhilips";
        // 0xFC11 (64529) — Woolley BSD29/BSD59 smart-plug metering cluster.
        // z2m decodes it as the raw decimal cluster "64529" with attrs
        // 0x7006/0x7005/0x7004 (power/voltage/current, each /1000). Named
        // here so the vendor Fz selector matches by cluster string.
        case 0xFC11: return "manuSpecificWoolley";
        case 0xFCC0: return "manuSpecificLumi";
        case 0xFCCC: return "manuSpecificClusterAduroSmart";  // Terncy / AduroSmart vendor cluster
        case 0xFF01: return "manuSpecificLumiFF01";
        case 0xFF02: return "manuSpecificLumiFF02";
        // 0xFE05 (65029) — J.XUAN WSZ01 wireless-switch button cluster.
        // z2m's fz.WSZ01_on_off_action reads attr id 1 (decimal key "1")
        // from this manuSpecific cluster's attributeReport and maps
        // 0..3 → release/single/double/hold into `action`. Named here so
        // the vendor Fz selector (kFzWsz01Action) matches by cluster string.
        case 0xFE05: return "manuSpecificJxuan";
        // 0xFF0C (65292) — Third Reality smart-scale cluster. Attr 0x0001
        // `readWeight` (INT16 grams) plus five commands (tare, start/stop
        // reporting, set weight, unit convert). Named here so only the vendor
        // converter decodes it.
        case 0xFF0C: return "3rScaleSensorcluster";
        // 0xFF17 / 0xFF23 — Schneider custom clusters (z2m
        // addSchneiderLightSwitchConfigurationCluster /
        // addHeatingCoolingOutputClusterServer; no other vendor uses the ids).
        // herdsman resolves a custom cluster by id even when the frame has no
        // manufacturer code, and Schneider devices do drop it (EER53000), so the
        // profile-wide form is labelled too. Unnamed, their attr 0x0000 failed
        // open into genOnOff / metering converters (bogus `state`).
        case 0xFF17: return "manuSpecificSchneiderLightSwitchConfiguration";
        case 0xFF23: return "heatingCoolingOutputClusterServer";

        default:     return nullptr;
    }
}

// Manufacturer-code-aware cluster label (REPORT.md §2.4 #1 follow-up, safe
// subset). Non-manufacturer frames fall through to the id table above. For
// manufacturer-specific frames we label ONLY the clusters we can resolve
// unambiguously:
//   • collision ids that carry a distinct manufacturerCode (0xFC01, 0xFC03,
//     0x0000, 0xFF16, 0xFCA0, 0xFF03) — keyed on (id, mfg code); a
//     non-matching code stays fail-open;
//   • custom clusters whose id is unique across every vendor — keyed by id.
// Everything else — the existing-table collisions 0xFC00/0xFC11/0xFF01, and
// orvibo 0x0017 / sdevices 0x0B05 which carry no usable discriminator — is left
// UNLABELLED (nullptr; dispatch then matches converters by the frame's id, see
// cluster_name_denotes) rather than risk mislabelling a vendor.
// manufacturerCode values are z2m / zigbee-herdsman constants.
inline const char* cluster_name(std::uint16_t cluster_id,
                                std::uint16_t manufacturer_code,
                                bool manufacturer_specific) {
    if (manufacturer_specific) {
        switch (cluster_id) {
            case 0x0000:  // vsmartSwitchControl overlays standard genBasic
                if (manufacturer_code == 0x1379) return "vsmartSwitchControl";
                break;
            case 0xFC01:  // Niko / Legrand / Ubisys share this id
                if (manufacturer_code == 0x125F) return "manuSpecificNikoState";
                if (manufacturer_code == 0x1021) return "manuSpecificLegrandDevices";
                if (manufacturer_code == 0x10F2) return "manuSpecificUbisysDimmerSetup";
                break;
            case 0xFC03:  // Develco / Yandex / Philips share this id
                if (manufacturer_code == 0x100B) return "manuSpecificPhilips2";   // Signify (Hue state, W4)
                if (manufacturer_code == 0x1015) return "manuSpecificDevelcoAirQuality";
                if (manufacturer_code == 0x132F) return "manuSpecificYandex";
                if (manufacturer_code == 0x140A) return "manuSpecificYandex";   // Yandex "old" code (relays, switches)
                break;
            case 0xFF16:  // Schneider cycle time (CCTFR6000, EKO07259)
                if (manufacturer_code == 0x105E) return "schneiderCycleTime";
                break;
            case 0xFF17:  // Schneider light-switch configuration (NH3516A, CCT5010)
            case 0xFF23:  // Schneider heating/cooling output (S520619)
                if (manufacturer_code == 0x105E) return cluster_id_to_name(cluster_id);
                break;
            case 0xFD00:  // HaloSmartLabs haloDeviceStatus / haloControl / haloSensors (halo_smart_labs.ts, code 0x1201)
                if (manufacturer_code == 0x1201) return "haloDeviceStatus";
                break;
            case 0xFD01:
                if (manufacturer_code == 0x1201) return "haloControl";
                break;
            case 0xFD02:
                if (manufacturer_code == 0x1201) return "haloSensors";
                break;
            case 0xFD03:
                if (manufacturer_code == 0x1201) return "haloWeather";
                break;
            case 0xFCA0:  // Bosch boschEnergyDevice (BMCT-RZ, BSP-FZ2, BSP-FD)
                if (manufacturer_code == 0x1209) return "boschEnergyDevice";
                break;
            case 0xFF03:  // Third Reality 3rDualPlugSpecialcluster / 3rPlugGen3Specialcluster:
                          // one label for both (same id + code); other vendors' 0xFF03 stay unlabelled
                if (manufacturer_code == 0x1407) return "3rDualPlugSpecialcluster";
                break;
            // Aqara FP400 (lumi.ts fp400Clusters, code 0x115F); 0xFC0A is otherwise Yokis' (no collision known).
            case 0xFC0A:
                if (manufacturer_code == 0x115F) return "aqaraFp400Config";
                return "manuSpecificYokisPilotWire";
            case 0xFC0B:
                if (manufacturer_code == 0x115F) return "aqaraFp400Radar";
                break;
            case 0xFC0C:
                if (manufacturer_code == 0x115F) return "aqaraFp400Location";
                break;
            // Unique-id custom clusters (no cross-vendor collision):
            case 0xFC31:  // Inovelli (code 0x122F, z2m lib/inovelli.ts custom clusters)
                if (manufacturer_code == 0x122F) return "manuSpecificInovelli";
                break;
            case 0xFC32:
                if (manufacturer_code == 0x122F) return "manuSpecificInovelliMMWave";
                break;
            case 0xFC21:  // Shelly light level (code 0x1490, z2m shelly.ts shellyLightLevel)
                if (manufacturer_code == 0x1490) return "shellyLightLevel";
                break;
            case 0xFC40: return "manuSpecificLegrandDevices2";
            case 0xFC42: return "manuSpecificSiglisZigfred";
            case 0xFC7B: return "perenioSpecific";
            case 0xFC81: return "heimanSpecificAirQuality";
            case 0xFC90: return "heimanClusterSpecial";
            case 0xFEE7: return "aminaControlCluster";
        }
        // Unresolved manufacturer-specific frame → leave unlabelled.
        return nullptr;
    }
    return cluster_id_to_name(cluster_id);
}

// Vendor clusters that reach dispatch unlabelled: labelled above only with the
// vendor's manufacturer code, or never (the id is shared by several vendors).
// Dispatch gives an unlabelled frame only to converters whose cluster name
// stands for the frame's id — zigbee-herdsman resolves a device's custom
// cluster by id the same way — so a converter bound to such a cluster needs
// its {id, name} here (tests/test_dispatch_cluster_match.cpp checks every
// registered converter). Ids from z2m / zigbee-herdsman.
struct VendorCluster {
    std::uint16_t id;
    const char*   name;
};
inline constexpr VendorCluster kVendorClusters[] = {
    // Labelled above with the vendor's manufacturer code only.
    {0x0000, "vsmartSwitchControl"},
    {0xFC01, "manuSpecificNikoState"},
    {0xFC01, "manuSpecificLegrandDevices"},
    {0xFC01, "manuSpecificUbisysDimmerSetup"},
    {0xFC03, "manuSpecificDevelcoAirQuality"},
    {0xFC03, "manuSpecificYandex"},
    {0xFC03, "manuSpecificPhilips2"},              // Signify 0x100B (Hue state blob)
    {0xFC0A, "manuSpecificYokisPilotWire"},
    {0xFC0A, "aqaraFp400Config"},
    {0xFC0B, "aqaraFp400Radar"},
    {0xFC0C, "aqaraFp400Location"},
    {0xFC40, "manuSpecificLegrandDevices2"},
    {0xFC42, "manuSpecificSiglisZigfred"},
    {0xFC7B, "perenioSpecific"},
    {0xFC81, "heimanSpecificAirQuality"},
    {0xFC90, "heimanClusterSpecial"},
    {0xFCA0, "boschEnergyDevice"},
    {0xFEE7, "aminaControlCluster"},
    {0xFF03, "3rDualPlugSpecialcluster"},
    {0xFF16, "schneiderCycleTime"},
    {0xFD00, "haloDeviceStatus"},                  // HaloSmartLabs (code 0x1201, W6-T7b)
    {0xFD01, "haloControl"},
    {0xFD02, "haloSensors"},
    {0xFD03, "haloWeather"},                       // HALO+ weather radio (W6-T7c3)
    // Never labelled.
    {0x0017, "manuSpecificOrvibo"},
    {0x0080, "aqaraFp400Sensitivity"},             // Aqara FP400 (no manufacturer code)
    {0x070D, "dailySchedule"},                     // EDFLab ZIGBEE_ERL (z2m edflab.ts custom cluster, W6-T7b)
    {0x0415, "sprutLeakController"},               // Sprut.device Neptun.Smart (z2m teploluxe.ts custom
    {0x0416, "sprutLeakLine"},                     //   clusters, code 0x6666, on herdsman's msOzone /
    {0x6600, "sprutDevice"},                       //   msSulfurDioxide ids; 0x0415 also msOzone below)
    {0x6602, "sprutNoise"},                        // Wiren Board WB-MSW noise (z2m wirenboard.ts custom cluster, code 0x6666)
    {0x0415, "msOzone"},                           // herdsman msOzone (EFEKTA Air Quality Station 2o)
    {0x001B, "haApplianceControl"},                // Futurehome Charge (code 0x133D attributes)
    {0xE003, "repenicPrivateE003"},
    {0xFC00, "manuSpecificNikoConfig"},
    {0xFC01, "aircubeAirQuality"},                 // StuckAtPrototype AirCube (no manufacturer code)
    {0xFC00, "manuSpecificSalusIt600"},            // Salus iT600 (Computime code 0x1078)
    {0xFC02, "manuSpecificYokisInput"},
    {0xFC03, "manuSpecificYokisEntryConfigurator"},
    {0xFC04, "manuSpecificYokisSubSystem"},
    {0xFC04, "manuSpecificSalus"},                 // Salus FC600 holdType (z2m salus_controls.ts custom cluster, code 0x1078)
    {0xFC04, "visaConfiguration"},                 // Schneider Wiser
    {0xFC04, "manuSpecificSchneiderFanSwitchConfiguration"},   // Schneider fan controller / sockets (0x105E)
    {0xFC06, "manuSpecificYokisLightControl"},
    {0xFC07, "manuSpecificYokisDimmer"},
    {0xFC09, "manuSpecificYokisChannel"},
    {0xFC0B, "manuSpecificYokisTemperatureMeasurement"},   // Yokis TLC / TLM / GALET (code 0x132D)
    {0xFC10, "h2ActionEvent"},                     // Coselig
    {0xFE05, "65029"},                             // Tuya U86KCJ-ZP / TS0026 scene keys (z2m raw cluster 65029)
    {0xFC7F, "ikeaDots64639"},                     // IKEA dots remotes fw 1.0.012 raw frames (z2m cluster 64639)
    {0xFF55, "ikeaParasoll65365"},                 // IKEA PARASOLL fw 20230406 raw frames (z2m cluster 65365)
    {0xFC80, "tradfriButton"},                     // IKEA dots remotes (code 0x117C)
    {0xFC7D, "manuSpecificIkeaAirPurifier"},       // IKEA STARKVIND E2007 (code 0x117C, W6-T7c3)
    {0xFF03, "sunricherFF03"},                     // Sunricher Pro remotes raw frames (z2m cluster 65283)
    {0xFF03, "sunricherRemote"},                   // Sunricher SR-ZG2856-Pro (z2m custom cluster)
    {0xFF03, "candeoRotaryRemoteControl"},         // Candeo C-ZB-SR5BR
    {0xFE00, "adeo65024"},                         // ADEO 83633204 raw click frames (z2m cluster 65024)
    {0xFCC1, "accelerometerMeasurement"},          // AduroSmart 81910 (code 4653)
    {0xFCCF, "manuSpecificSDevices"},              // Sber
    {0xFF00, "manuSpecificOrvibo2"},
    {0xFF01, "manuSpecificSinope"},
    {0xFF01, "3rMotionV2SpecialCluster"},          // Third Reality 3RMS26Z (code 0x1407)
    {0xFF01, "3rSoilGen2SpecialCluster"},          // Third Reality 3RSM0347Z (code 0x1407)
    // Third Reality per-model custom clusters (third_reality.ts deviceAddCustomCluster, W6-T7b3); herdsman
    // resolves each by id on its own device, whatever code the frame carries.
    {0xFF01, "3rWaterSensorcluster"},              // 3RWS18BZ (code 0x1233)
    {0xFF01, "3rDoorSpecialCluster"},              // 3RDS17BZ (code 0x1233)
    {0xFF01, "3rSpecialCluster"},                  // 3RTHS0324Z (code 0x1407)
    {0xFF01, "3r24gRadarcluster"},                 // 3RPS01083Z (code 0x1407)
    {0x042E, "3rAirQualitySensorCluster"},         // 3RAQ1096Z (code 0x1407)
    {0x042E, "3r60gRadarSpecialCluster"},          // 3RPL01084Z (code 0x1407)
    {0xFFF1, "3rSmartBlindGen2SpecialCluster"},    // 3RSB02015Z (code 0x1233)
    {0xFFF1, "3rVirationSpecialcluster"},          // 3RVS01031Z (code 0x1233)
    {0xFFF2, "3rWateringSpecialCluster"},          // 3RWK0148Z (code 0x1407)
    {0xFF04, "3rColorLightSpecialCluster"},        // 3RCB01057Z (code 0x1407)
    {0xFC00, "r3Specialcluster"},                  // 3RSNL02043Z (code 0x130D)
    {0xFD79, "gewissLed"},                         // Gewiss GWA1201 / GWA1231 / GWA1221 LED (code 0x1994, W6-T7b3)
    {0xFF65, "SlackyDiyCustomCluster"},            // Slacky-DIY router tx power (code 0x6565)
    {0xFF66, "liXeePrivate"},
    {0xFC21, "shellyLightLevel"},                  // Shelly BLU H&T / door-window light level
    {0xFC12, "customSonoffSnzb01m"},               // SONOFF SNZB-01M key_action_event (z2m deviceAddCustomCluster, no code)
    {0xFC31, "manuSpecificInovelli"},              // Inovelli (code 0x122F)
    {0xFC32, "manuSpecificInovelliMMWave"},
};

// True when converter cluster `name` stands for cluster `cluster_id`: the id's
// label in cluster_id_to_name() (a manufacturer-specific genBasic or 0xFCC0
// frame stays genBasic / manuSpecificLumi) or one of the vendor clusters above.
inline bool cluster_name_denotes(std::uint16_t cluster_id, const char* name) {
    const char* label = cluster_id_to_name(cluster_id);
    if (label && std::strcmp(label, name) == 0) return true;
    for (const VendorCluster& v : kVendorClusters) {
        if (v.id == cluster_id && std::strcmp(v.name, name) == 0) return true;
    }
    return false;
}

}  // namespace zhc
