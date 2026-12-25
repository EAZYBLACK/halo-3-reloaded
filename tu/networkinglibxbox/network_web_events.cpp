// networkinglibxbox/network_web_events.obj: from the records 0x445178 0x445278
// @flags /TP /O2 /Oc
// @address 0x43d9a8 network_web_event_report_local_cheater
// @address 0x43daa8 network_web_event_report_remote_cheater
#include <string.h>
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "networking/online/online_xenon.h"
#include "networking/online/online_lsp_service_type.h"
#include "networking/tools/network_web_events.h"
#include "networking/tools/network_webstats.h"
#include "networking/transport/transport_security.h"
#include "networking/logic/cheating_player_types.h"
#include "networking/logic/local_player_types.h"

#pragma pack(push,4)
struct cheating_event
{
    unsigned __int64 machine;
    long local_player_count;
    s_network_web_event_local_player local_players[4];
    cheating_player cheating;
};
struct s_network_web_event_payload_remote_cheater
{
    unsigned __int64 machine_id;
    unsigned __int64 game_instance;
    long local_player_count;
    s_network_web_event_local_player local_players[4];
    cheating_player cheating_remote_player;
};
#pragma pack(pop)
struct s_network_web_event { unsigned long safety_begin; unsigned short major_version,minor_version; long build_number; unsigned long payload_type; char payload[512]; unsigned long safety_end; };

static __forceinline void network_web_event_build(s_network_web_event *event,unsigned long type,const void *payload,long length) {
 memset(event,0,sizeof(*event));
 event->safety_begin=0x626e7765;
 event->major_version=2;
 event->minor_version=0;
 event->build_number=12070;
 event->safety_end=0x656e7765;
 event->payload_type=type;
 memcpy(event->payload,payload,length);
}

extern "C" bool network_web_event_report_local_cheater(const cheating_player *cheating,
    const s_network_web_event_local_player *players, long count) {
 bool success=false;
 if(::online_is_connected_to_live()) {
  cheating_event payload={0};
  payload.machine=transport_secure_address_get_local_machine_id();
  memcpy(&payload.cheating,cheating,sizeof(payload.cheating));
  payload.local_player_count=count;
  if(count>0) memcpy(payload.local_players,players,count*sizeof(s_network_web_event_local_player));
  s_network_web_event event;
  network_web_event_build(&event,0x6c636865,&payload,sizeof(payload));
  success=network_webstats_submit_buffer(online_lsp_service_webstats,&event,sizeof(event),"application/x-halo3event",-1);
 }
 return success;
}

extern "C" bool network_web_event_report_remote_cheater(unsigned __int64 remote_machine_id, const cheating_player *cheating,
    const s_network_web_event_local_player *players, long count)
{
    bool success = false;
    if (::online_is_connected_to_live())
    {
        s_network_web_event_payload_remote_cheater payload = {0};
        payload.machine_id = transport_secure_address_get_local_machine_id();
        payload.game_instance = remote_machine_id;
        memcpy(&payload.cheating_remote_player, cheating, sizeof(payload.cheating_remote_player));
        payload.local_player_count = count;
        if (count > 0)
            memcpy(payload.local_players, players, count * sizeof(s_network_web_event_local_player));
        s_network_web_event event;
        network_web_event_build(&event, 0x72636865, &payload, sizeof(payload));
        success = network_webstats_submit_buffer(online_lsp_service_webstats, &event, sizeof(event), "application/x-halo3event", -1);
    }
    return success;
}
