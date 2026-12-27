#ifndef SOUND_GAME_AUDIBILITY_H
#define SOUND_GAME_AUDIBILITY_H

struct s_game_audibility;

// the clusters of one structure bsp, and the room each one belongs to
struct s_audibility_cluster_rooms { long count; short *values; };

struct c_game_audibility { const s_game_audibility *m_new_audibility; s_audibility_cluster_rooms m_cluster_reference_to_room_index[16]; };
typedef char audibility_cluster_rooms_size[(sizeof(void *) != 4 || sizeof(s_audibility_cluster_rooms) == 8) ? 1 : -1];
typedef char game_audibility_size[(sizeof(void *) != 4 || sizeof(c_game_audibility) == 0x84) ? 1 : -1];

#endif
