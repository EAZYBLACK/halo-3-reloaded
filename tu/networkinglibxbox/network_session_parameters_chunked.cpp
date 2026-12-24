// networkinglibxbox/network_session_parameters_chunked.obj: from the records 0x444520 0x444590
// @compiler xdk6130
// @flags /TP /O2
#include "memory/bitstream.h"

#include "networking/session/network_session_parameters_chunked_types.h"

// @address 0x45b450 network_session_parameters_chunked_update_encode
extern "C" void network_session_parameters_chunked_update_encode(c_bitstream *packet, const s_network_session_parameter_chunked_change_request *request)
{
    packet->write_integer("chunk-index", request->index, 9);
    packet->write_raw_data("chunk-data", request->payload, 1024);
    if (request->index == 0)
    {
        packet->write_integer("chunk-count", request->count, 9);
        packet->write_integer("transmit-size", request->encoded_size, 16);
        packet->write_integer("transmit-checksum", request->encoded_checksum, 32);
    }
}

// @address 0x45b300 network_session_parameters_chunked_update_decode
extern "C" bool network_session_parameters_chunked_update_decode(c_bitstream *packet, s_network_session_parameter_chunked_change_request *request)
{
    request->index = packet->read_integer("chunk-index", 9);
    packet->read_raw_data("chunk-data", request->payload, 1024);
    if (request->index == 0)
    {
        request->count = packet->read_integer("chunk-count", 9);
        request->encoded_size = packet->read_integer("transmit-size", 16);
        request->encoded_checksum = packet->read_integer("transmit-checksum", 32);
    }
    bool valid = true;
    valid = valid && request->index >= 0;
    if (request->index == 0)
    {
        valid = valid && request->count > 0;
        valid = valid && request->encoded_size > 0;
    }
    return valid && !packet->error_occurred();
}
