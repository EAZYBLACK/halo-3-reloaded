#ifndef GAME_GAME_CAMPAIGN_ARMAMENTS_ENCODING_H
#define GAME_GAME_CAMPAIGN_ARMAMENTS_ENCODING_H

class c_bitstream;
struct s_campaign_armaments;

// Typed interface used by game.cpp; the network map bridge takes untyped storage.
extern "C" bool game_campaign_armaments_decode(c_bitstream *bitstream, s_campaign_armaments *armaments_out);
extern "C" void game_campaign_armaments_encode(c_bitstream *bitstream, const s_campaign_armaments *armaments);

#endif // GAME_GAME_CAMPAIGN_ARMAMENTS_ENCODING_H
