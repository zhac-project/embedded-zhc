// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "zhc/zcl/decoder.hpp"

#include "zhc/zcl/header.hpp"
#include "zhc/cluster_names.hpp"

namespace zhc {

namespace {

constexpr std::uint16_t CLUSTER_TUYA = 0xEF00;

MessageType classify_foundation_cmd(std::uint8_t command_id) {
    switch (command_id) {
        case CMD_READ_ATTR:          return MessageType::Read;
        case CMD_READ_ATTR_RESPONSE: return MessageType::ReadResponse;
        case CMD_WRITE_ATTR:         return MessageType::Write;
        case CMD_REPORT_ATTR:        return MessageType::AttributeReport;
        default:                     return MessageType::Raw;
    }
}

}  // namespace

bool decode_frame(const InboundApsFrame& frame,
                  std::span<const AttrKeyEntry> known,
                  DecodedMessage& out,
                  bool accept_tuya_data_request) {
    out = DecodedMessage{};

    ZclHeader hdr{};
    std::size_t hlen = 0;
    if (!parse_zcl_header(frame.data, hdr, hlen)) return false;

    const auto body = frame.data.subspan(hlen);

    // Tuya family covers only the DP-stream command ids. Other
    // cluster-specific commands on cluster 0xEF00 (mcuSyncTime, etc.)
    // are classified as normal Zcl so cluster-specific FzConverters
    // match them without going through the DP parser. 0x0A is
    // herdsman's `dataReportAlt`: newer _TZE284_ devices send their
    // datapoints with it, same payload as dataReport (0x02). 0x00 is the
    // device-sent dataRequest (z2m commandDataRequest): a DP frame only for a
    // definition that reads it, and only with the direction bit clear, which
    // is how herdsman reads command 0 (see decode_frame in decoder.hpp).
    const bool is_tuya_dp_cmd =
        hdr.command_id == 0x01 ||
        hdr.command_id == 0x02 ||
        hdr.command_id == 0x06 ||
        hdr.command_id == 0x0A ||
        (accept_tuya_data_request && hdr.command_id == 0x00 && !hdr.direction_server_to_client);
    out.family = (frame.cluster_id == CLUSTER_TUYA &&
                   hdr.cluster_specific && is_tuya_dp_cmd)
                 ? FrameFamily::TuyaDp
                 : FrameFamily::Zcl;
    // Stamp the cluster name so dispatch can filter converters by cluster.
    // cluster_name() labels standard clusters by id and the manufacturer-
    // specific clusters we can resolve unambiguously by (id, manufacturer
    // code); anything ambiguous stays nullptr and dispatch matches it by the
    // frame's cluster id (cluster_name_denotes).
    out.cluster               = cluster_name(frame.cluster_id,
                                             hdr.manufacturer_code,
                                             hdr.manufacturer_specific);
    out.direction             = hdr.direction_server_to_client
                                ? Direction::ServerToClient
                                : Direction::ClientToServer;
    out.command_id            = hdr.command_id;
    out.transaction_sequence  = hdr.transaction_sequence;
    out.manufacturer_specific = hdr.manufacturer_specific;
    out.manufacturer_code     = hdr.manufacturer_code;
    out.src_endpoint          = frame.src_endpoint;
    out.dst_endpoint          = frame.dst_endpoint;
    out.linkquality           = frame.linkquality;
    out.group_id              = frame.group_id;
    out.raw_data              = frame.data;
    out.raw_body              = body;

    out.type = hdr.cluster_specific
               ? MessageType::Command
               : classify_foundation_cmd(hdr.command_id);

    switch (out.type) {
        case MessageType::AttributeReport:
            return parse_report_attributes(body, known,
                                           out.unknown_key_scratch,
                                           sizeof(out.unknown_key_scratch),
                                           out.payload);
        case MessageType::ReadResponse:
            return parse_read_attr_response(body, known,
                                            out.unknown_key_scratch,
                                            sizeof(out.unknown_key_scratch),
                                            out.payload);
        default:
            // Read / Write / Command / Raw — body stays in `raw_data`
            // for cluster-specific or Tuya converters to walk.
            return true;
    }
}

}  // namespace zhc
