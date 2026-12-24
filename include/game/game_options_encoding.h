#ifndef INCLUDE_GAME_GAME_OPTIONS_ENCODING_H
#define INCLUDE_GAME_GAME_OPTIONS_ENCODING_H

class c_bitstream;

extern "C" bool game_campaign_armaments_decode(c_bitstream *packet, void *data);
extern "C" void game_campaign_armaments_encode(c_bitstream *stream, const void *entries);
extern "C" unsigned char game_options_decode(c_bitstream *stream, void *data);

#endif // INCLUDE_GAME_GAME_OPTIONS_ENCODING_H
