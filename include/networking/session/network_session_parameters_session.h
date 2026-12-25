#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_SESSION_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_SESSION_H

// Functions defined in tu/networkinglibxbox/network_session_parameters_session.cpp that other units call.

#include "networking/session/network_session_parameters_base.h"

class c_bitstream;

bool remote_join_data_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
void remote_join_data_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
void session_size_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
bool session_size_decode_function(c_bitstream *bitstream,void *update_message,long update_message_size);
void session_mode_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
bool session_mode_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
bool host_frame_quality_decode_function(c_bitstream *stream, unsigned long *out);

#endif // NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_SESSION_H
