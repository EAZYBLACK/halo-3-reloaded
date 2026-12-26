// ailibxbox/prop_dialogue.obj: from the records 0xace68 0x564510 0x564570 0x564678 0x564a18 0x564b68 0x564c58 0x564df8 0x564e60 0x564ed8 0x564f90
// @flags /TP /O2 /Oc
#include "ai/ai_information_data.h"
#include "memory/data_types.h"
#include "memory/tls_globals.h"
#include "cseries/cseries.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "game/game_types.h"
#include "ai/clump_datum.h"
#include "ai/prop_datum.h"
#include "ai/prop_ref_datum.h"
#include "game/game_globals.h"
#include "ai/clump.h"
#include "ai/prop_dialogue.h"
#include "game/game_allegiance.h"
#include "ai/prop_dialogue_event_types.h"
#include "ai/dialogue_state_types.h"
#include "cache/cache_files.h"
#include "scenario/scenario.h"
#include "ai/actor_datum.h"
#include "ai/ai_globals_definition.h"
#include "ai/ai_dialogue.h"
#include "ai/character_definitions.h"
#include "objects/object_datum.h"
#include "memory/data.h"
#include "ai/clump_iterator.h"
#include "ai/actor_prop_ref_iterator.h"
#include "ai/ai_dialogue_definitions.h"
#include "game/game_time_inline.h"
#include "objects/object_header_access.h"
#include "tag_files/tag_groups.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
// @address 0x57e3a0 ?clump_get_first_unit@@YAJJ@Z
// @address 0x57eae8 ?clump_dialogue_allowed@@YA_NJJW4e_dialogue_state@@@Z
// @address 0x57ec88 ?actor_dialogue_allowed@@YAEJJH@Z

// @address 0xac870 ?game_team_is_ally@@YA_NW4e_game_team@@0@Z
#include "ai/prop_ref_flags.h"



struct s_dialogue_object;
#include "ai/dialogue_event.h"

#include "ai/dialogue_option.h"
#include "ai/dialogue_event_types.h"

static __forceinline short prop_dialogue_team_get(short team)
{
    short result = 1;
    if (team == _campaign_team_player || game_team_is_ally((e_game_team)team, _campaign_team_player))
        result = 0;
    else
        result = 1;
    return result;
}

// @address 0x57e3a0 ?clump_get_first_unit@@YAJJ@Z
long clump_get_first_unit(long clump_index) {
 long unit_index=-1;
 clump_actor_iterator iterator;
 clump_actor_iterator_new(&iterator,datum_get<clump_datum>(tls_clump_data(),clump_index));
 for(;;) {
  actor_datum *actor=clump_actor_iterator_next(&iterator);
  if(actor) {
   if(actor->unit_index!=-1) {
    unit_index=actor->unit_index;
    break;
   }
   continue;
  }
  break;
 }
 return unit_index;
}

static __forceinline bool prop_dialogue_object_is_special(long object_index) {
 object_datum *object=object_get(object_index);
 return (object->damage_flags & FLAG(_object_dead_bit))!=0;
}

// @address 0x57e508 ?prop_dialogue_event_play_allowed@@YA_NJJW4e_prop_dialogue_event@@_NPAF@Z
bool prop_dialogue_event_play_allowed(long clump_index,long prop_index,e_prop_dialogue_event event,bool initial,short *default_dialogue_index) {
 clump_datum *clump=datum_get<clump_datum>(tls_clump_data(),clump_index);
 prop_datum *prop=0;
 short dialogue_index=-1;
 bool allowed=false;
 if(prop_index!=-1) prop=datum_get<prop_datum>(tls_ai_prop_data(),prop_index);
 short team=prop_dialogue_team_get(clump->team_index);
 bool friendly=team==0;
 bool valid=prop && prop->enemy && (friendly || prop->player);
 bool special=false;
 if(prop) special=prop_dialogue_object_is_special(prop->object_index);
 switch(event) {
 case _prop_dialogue_event_sighted:
  if(prop) {
   if(!(prop->dialogue_ability_flags&FLAG(_prop_flag_dialogue_calculated))) prop_calculate_dialogue_flags(clump_index,prop_index);
   if((prop->dialogue_ability_flags&FLAG(_prop_anounce_bit)) && !(prop->dialogue_completed_flags&FLAG(_prop_anounce_bit))) {
    dialogue_index=_dialogue_announce;
   } else if(clump->dialogue_state==_prop_dialogue_state_unacknowledged || clump->dialogue_state==_prop_dialogue_state_never_seen) {
    if(prop->type==_prop_type_enemy) {
     if(!clump->enemy_sighted_vocalized) dialogue_index=_dialogue_sighted_first;
     else if(valid && (!initial || !friendly || clump->behavior_current_state<_group_state_attacking)) dialogue_index=_dialogue_sighted_new;
    }
   } else if(clump->dialogue_state==_prop_dialogue_state_hidden || clump->dialogue_state==_prop_dialogue_state_abandoned) {
    if(valid && (!initial || !friendly || clump->behavior_current_state<_group_state_attacking)) {
     if(prop->prop_class==_prop_class_none) dialogue_index=_dialogue_sighted_new;
     else if(prop->prop_class>_prop_class_dead_enemy && !special) {
      if(clump->dialogue_state==_prop_dialogue_state_abandoned) dialogue_index=_dialogue_found_unit_pursuit;
      else dialogue_index=_dialogue_found_unit;
     }
    }
   }
  }
  break;
 case _prop_dialogue_event_heard:
  if(prop && valid && clump->behavior_current_state<_group_state_attacking) {
   allowed=true;
   if(clump->dialogue_state==_prop_dialogue_state_unacknowledged) dialogue_index=_dialogue_heard_new;
   else dialogue_index=_dialogue_heard_old;
  }
  break;
 case _prop_dialogue_event_lost_contact:
  if(prop && valid && !special && (initial || (prop->prop_class<_prop_class_visible_enemy && (!friendly || clump->behavior_current_state<_group_state_attacking)))) dialogue_index=_dialogue_lost_contact;
  break;
 case _prop_dialogue_event_abandoned:
  if(prop && valid && !special && (!friendly || clump->behavior_current_state<_group_state_attacking)) dialogue_index=_dialogue_abandoned_search_restricted;
  break;
 case _prop_dialogue_event_postcombat:
  if(clump->behavior_current_state==_group_state_postcombat) dialogue_index=_dialogue_postcombat_start;
  break;
 }
 allowed=dialogue_index!=-1;
 if(default_dialogue_index) *default_dialogue_index=dialogue_index;
 return allowed;
}

// @address 0x57e8a8 ?clump_dialogue_event_allowed@@YA_NJJ_NW4e_prop_dialogue_event@@PAFPAW4e_dialogue_state@@@Z
bool clump_dialogue_event_allowed(
    long clump_index, long prop_index, bool initial, e_prop_dialogue_event event, short *dialogue_index_ref, e_dialogue_state *new_state_ref)
{
 clump_datum *clump=datum_get<clump_datum>(tls_clump_data(),clump_index);
 e_dialogue_state next_state=_prop_dialogue_state_none;
 bool allowed=false;
 switch(event) {
 case _prop_dialogue_event_sighted:
  if(clump->dialogue_state!=_prop_dialogue_state_acknowledged) next_state=_prop_dialogue_state_acknowledged;
  allowed=true;
  break;
 case _prop_dialogue_event_heard:
  if(clump->dialogue_state==_prop_dialogue_state_unacknowledged) {
   next_state=_prop_dialogue_state_never_seen;
   allowed=true;
  } else if(clump->dialogue_state==_prop_dialogue_state_never_seen || clump->dialogue_state==_prop_dialogue_state_hidden || clump->dialogue_state==_prop_dialogue_state_abandoned) {
   allowed=true;
  }
  break;
 case _prop_dialogue_event_lost_contact:
  if(clump->dialogue_state==_prop_dialogue_state_acknowledged) {
   next_state=_prop_dialogue_state_hidden;
   allowed=true;
  }
  break;
 case _prop_dialogue_event_abandoned:
  if(clump->dialogue_state==_prop_dialogue_state_hidden) {
   next_state=_prop_dialogue_state_abandoned;
   allowed=true;
  }
  break;
 case _prop_dialogue_event_postcombat:
  if(clump->dialogue_state!=_prop_dialogue_state_unacknowledged && clump->dialogue_state!=_prop_dialogue_state_never_seen) {
   next_state=_prop_dialogue_state_unacknowledged;
   allowed=true;
  }
  break;
 case _prop_dialogue_event_died:
  if(clump->dialogue_state!=_prop_dialogue_state_dead) {
   next_state=_prop_dialogue_state_dead;
   allowed=true;
  }
  break;
 }
 if(allowed) allowed=prop_dialogue_event_play_allowed(clump_index,prop_index,event,initial,dialogue_index_ref);
 if(allowed && new_state_ref) *new_state_ref=next_state;
 return allowed;
}

// @address 0x57e9f8 ?prop_dialogue_event_internal@@YAXJJW4e_prop_dialogue_event@@FM@Z
void prop_dialogue_event_internal(long actor_index,long prop_ref_index,e_prop_dialogue_event event,short dialogue_index,float delay) {
 actor_datum *actor=datum_get<actor_datum>(tls_actor_data(),actor_index);
 prop_ref_datum *prop_ref=datum_get<prop_ref_datum>(tls_prop_ref_data(),prop_ref_index);
 short allowed_dialogue_index;
 if(clump_dialogue_event_allowed(actor->clump_index,prop_ref->prop_index,true,event,&allowed_dialogue_index,0)) {
  if(event>prop_ref->dialogue_event) {
   short ticks=(short)game_seconds_to_ticks_round(delay);
   if(dialogue_index==-1) dialogue_index=allowed_dialogue_index;
   prop_ref->dialogue_event=(signed char)event;
   prop_ref->dialogue_index=(unsigned char)dialogue_index;
   prop_ref->dialogue_ticks=(unsigned char)ticks;
  }
 }
}

// @address 0x57eae8 ?clump_dialogue_allowed@@YA_NJJW4e_dialogue_state@@@Z
bool clump_dialogue_allowed(long clump_index,long prop_index,e_dialogue_state state) {
 bool allowed=false;
 if(state==_prop_dialogue_state_none) allowed=true;
 else if(clump_index!=-1) {
  clump_datum *clump=datum_get<clump_datum>(tls_clump_data(),clump_index);
  prop_datum *prop=0;
  if(prop_index!=-1) prop=datum_get<prop_datum>(tls_ai_prop_data(),prop_index);
  short team=prop_dialogue_team_get(clump->team_index);
  bool friendly=team==0;
  bool valid=prop && prop->enemy && (friendly || prop->player);
  if(clump->dialogue_state==state && (!prop || valid)) {
   allowed=true;
   if(friendly) {
    switch(state) {
    case _prop_dialogue_state_unacknowledged: case _prop_dialogue_state_never_seen: case _prop_dialogue_state_hidden: case _prop_dialogue_state_abandoned: allowed=clump->behavior_current_state<_group_state_attacking; break;
    case _prop_dialogue_state_acknowledged: allowed=clump->behavior_current_state>=_group_state_attacking; break;
    }
   }
  }
 }
 return allowed;
}

unsigned char actor_dialogue_allowed(long actor_index,long prop_ref_index,int state) {
 bool allowed=false;
 actor_datum *actor=datum_get<actor_datum>(tls_actor_data(),actor_index);
 if(actor->clump_index!=-1) {
  long prop_index=-1;
  if(prop_ref_index!=-1) prop_index=datum_get<prop_ref_datum>(tls_prop_ref_data(),prop_ref_index)->prop_index;
  allowed=clump_dialogue_allowed(actor->clump_index,prop_index,(e_dialogue_state)state);
 }
 return allowed;
}
// @address 0x57ecf0 ?actor_dialogue_event@@YA_NJFJPAUai_information_data@@@Z
bool actor_dialogue_event(long actor_index,short dialogue_index,long cause_object_index,ai_information_data *information) {
 bool result=0;
 long unit_index=datum_get<actor_datum>(tls_actor_data(),actor_index)->unit_index;
 if(unit_index!=-1) {
  c_dialogue_event dialogue_event(dialogue_index,unit_index,cause_object_index,-1,-1,0);
  dialogue_event.required_state=_prop_dialogue_state_none;
  result=::ai_dialogue_event(&dialogue_event);
 }
 return result;
}
// @address 0x57ed68 ?actor_dialogue_event@@YA_NJFJW4e_dialogue_state@@PAUai_information_data@@@Z
bool actor_dialogue_event(long actor_index,short dialogue_index,long cause_object_index,e_dialogue_state state,ai_information_data *information) {
 bool result=false;
 actor_datum *actor=datum_get<actor_datum>(tls_actor_data(),actor_index);
 if(actor->unit_index!=-1) {
  bool allowed;
  if(state!=_prop_dialogue_state_none) {
   allowed=false;
   if(actor->clump_index!=-1) allowed=clump_dialogue_allowed(actor->clump_index,-1,state);
  }
  if(state==_prop_dialogue_state_none || allowed) {
   c_dialogue_event dialogue_event(dialogue_index,actor->unit_index,cause_object_index,-1,-1,0);
   dialogue_event.required_state=(int)state;
   result=::ai_dialogue_event(&dialogue_event);
  }
 }
 return result;
}
// @address 0x57ee20 ?actor_dialogue_prop_event@@YA_NJFJW4e_dialogue_state@@PAUai_information_data@@@Z
bool actor_dialogue_prop_event(long actor_index,short dialogue_index,long cause_prop_ref_index,e_dialogue_state state,ai_information_data *information_data) {
 bool result=false;
 actor_datum *actor=datum_get<actor_datum>(tls_actor_data(),actor_index);
 if(actor->unit_index!=-1 && actor_dialogue_allowed(actor_index,cause_prop_ref_index,state)) {
  prop_ref_datum *prop_ref=datum_get<prop_ref_datum>(tls_prop_ref_data(),cause_prop_ref_index);
  c_dialogue_event dialogue_event(dialogue_index,actor->unit_index,prop_ref->object_index,-1,-1,0);
  dialogue_event.required_state=(int)state;
  result=::ai_dialogue_event(&dialogue_event);
 }
 return result;
}

// match: 0xbcc48: the actor list is read one inline level deep, like actor_prop_ref_iterator_new;
// the shared clump_actor_iterator_next (zero levels, needed by behavior.cpp) moves its registers.
static __forceinline actor_datum *prop_dialogue_actor_iterator_next(clump_actor_iterator *iterator) {
 actor_datum *actor=0;
 if(iterator->next_index!=-1) {
  actor=datum_get<actor_datum>(tls_actor_data(),iterator->next_index);
  iterator->index=iterator->next_index;
  iterator->next_index=actor->clump_next_actor_index;
 }
 return actor;
}
// @address 0xbcc48 ?clump_dialogue_update@@YAXJ@Z
void clump_dialogue_update(long clump_index) {
 ai_dialogue_definitions *globals=0;
 if(global_game_globals && global_game_globals->ai_globals.count()>0) {
  long index=global_game_globals->ai_globals.begin()->dialogue_globals;
  if(index!=-1) globals=TAG_GET('adlg',ai_dialogue_definitions,index);
 }
 if(!globals) return;
 clump_datum *clump=datum_get<clump_datum>(tls_clump_data(),clump_index);
 e_prop_dialogue_event event=_prop_dialogue_event_none;
 e_dialogue_state next_state=_prop_dialogue_state_none;
 clump_actor_iterator actors;
 clump_actor_iterator_new(&actors,datum_get<clump_datum>(tls_clump_data(),clump_index));
 while(actor_datum *actor=prop_dialogue_actor_iterator_next(&actors)) {
  actor_prop_ref_iterator refs;
  actor_prop_ref_iterator_new(&refs,actors.index);
  while(prop_ref_datum *ref=actor_prop_ref_iterator_next(&refs)) {
   if(ref->dialogue_ticks && --ref->dialogue_ticks==0) {
    ref->flags.set(_prop_ref_process_event_bit,true);
    if(ref->dialogue_event>event) {
     e_dialogue_state state=_prop_dialogue_state_none;
     if(clump_dialogue_event_allowed(clump_index,ref->prop_index,false,(e_prop_dialogue_event)ref->dialogue_event,0,&state)) {
      event=(e_prop_dialogue_event)ref->dialogue_event;
      next_state=state;
     }
    }
   }
  }
 }
 if(event>_prop_dialogue_event_none) {
  c_dialogue_option options[100];
  short option_count=0;
  clump_actor_iterator_new(&actors,datum_get<clump_datum>(tls_clump_data(),clump_index));
  while(actor_datum *actor=prop_dialogue_actor_iterator_next(&actors)) {
   if(actor->unit_index!=-1) {
    actor_prop_ref_iterator refs;
    actor_prop_ref_iterator_new(&refs,actors.index);
    while(prop_ref_datum *ref=actor_prop_ref_iterator_next(&refs)) {
     if(ref->dialogue_event==event && clump_dialogue_event_allowed(clump_index,ref->prop_index,false,(e_prop_dialogue_event)ref->dialogue_event,0,0)) {
      ai_information_data information={0};
      ai_information_data *information_pointer=0;
      if(ref->dialogue_event==_prop_dialogue_event_sighted) {
       information.information_type=_ai_information_target_knowledge;
       information.target_knowledge.object_index=ref->object_index;
       information_pointer=&information;
      }
      if(ref->dialogue_index) {
       c_dialogue_event dialogue_event((signed char)ref->dialogue_index,actor->unit_index,ref->object_index,-1,-1,information_pointer);
       ai_dialogue_event_aggregate_options(&dialogue_event,options,&option_count,100);
      }
      ref->flags.set(_prop_ref_process_event_bit,true);
     }
    }
   }
  }
  if(option_count>0) {
   short selected=ai_dialogue_event(options,option_count);
   if(selected!=-1 && event==_prop_dialogue_event_sighted) {
    c_dialogue_option *option=&options[selected];
    if(option->event.subject_actor && option->event.cause_object_index!=-1) {
     long prop_index=clump_get_clump_prop(clump_index,option->event.cause_object_index);
     if(prop_index!=-1) (datum_get<prop_datum>(tls_ai_prop_data(),prop_index))->dialogue_completed_flags|=FLAG(_prop_anounce_bit);
    }
    clump->enemy_sighted_vocalized=true;
   }
  }
  if(next_state>_prop_dialogue_state_none) clump->dialogue_state=next_state;
 }
 clump_actor_iterator_new(&actors,datum_get<clump_datum>(tls_clump_data(),clump_index));
 while(actor_datum *actor=prop_dialogue_actor_iterator_next(&actors)) {
  float *dialogue=0;
  long character_index=actor->character_definition_index;
  while(character_index!=-1) {
   character_definition *character=TAG_GET('char',character_definition,character_index);
   if(character->vocalization.count>0) { dialogue=(float *)character->vocalization.address; break; }
   character_index=character->parent_reference.index;
  }
  float probability=0.1f;
  if(dialogue && !(dialogue[0]<0.1f)) probability=dialogue[0];
  actor_prop_ref_iterator refs;
  actor_prop_ref_iterator_new(&refs,actors.index);
  while(prop_ref_datum *ref=actor_prop_ref_iterator_next(&refs)) {
   if(ref->flags.test(_prop_ref_process_event_bit)) {
    bool clear=true;
    if(ref->dialogue_index==_dialogue_announce) {
     prop_datum *prop=datum_get<prop_datum>(tls_ai_prop_data(),ref->prop_index);
     if(!(prop->dialogue_completed_flags&FLAG(_prop_anounce_bit))) {
      if(!(_real_random_range(tls_random_seed(),0.0f,1.0f)<probability)) {
       clear=false;
       ref->dialogue_ticks=(unsigned char)game_seconds_to_ticks_round(1.0f);
      }
     }
    }
    if(clear) { ref->dialogue_event=_prop_dialogue_event_none; ref->dialogue_index=_dialogue_none; }
   }
   ref->flags.set(_prop_ref_process_event_bit,false);
  }
 }
 if(clump->first_actor_index!=-1) {
  actor_datum *actor=datum_get<actor_datum>(tls_actor_data(),clump->first_actor_index);
  if(actor->unit_index!=-1) {
   clump_prop_iterator props;
   clump_prop_iterator_new(&props,datum_get<clump_datum>(tls_clump_data(),clump_index));
   while(prop_datum *prop=clump_prop_iterator_next(&props)) {
    long index=props.index;
    if(prop->enemy) {
     if((prop->dialogue_ability_flags&FLAG(_prop_remind_bit)) && !(prop->dialogue_completed_flags&FLAG(_prop_remind_bit)) && (prop->flags&FLAG(_prop_flag_has_fired_upon_us)) && prop->prop_class>=_prop_class_nearby_enemy && prop->prop_class<=_prop_class_attacking_enemy) {
      if(prop->remind_timer>0) --prop->remind_timer;
      if(prop->remind_timer==0) {
       if(clump_dialogue_allowed(clump_index,index,_prop_dialogue_state_acknowledged)) {
        c_dialogue_event dialogue_event(_dialogue_remind,actor->unit_index,prop->object_index,-1,-1,0);
        ai_dialogue_event(&dialogue_event);
        prop->dialogue_completed_flags|=FLAG(_prop_remind_bit);
       } else prop->remind_timer=(short)game_seconds_to_ticks_round(3.0f);
      }
     }
     if(prop->prop_class>=_prop_class_visible_enemy) {
      bool allowed=true;
      if(prop->actor_index!=-1) allowed=(datum_get<actor_datum>(tls_actor_data(),prop->actor_index))->combat_status>=_actor_combat_status_active;
      if(allowed) {
       if(prop->comment_timer>0) --prop->comment_timer;
       if(prop->comment_timer==0) {
        if(clump_dialogue_allowed(clump_index,index,_prop_dialogue_state_acknowledged)) {
         c_dialogue_event dialogue_event(_dialogue_strike,actor->unit_index,prop->object_index,-1,-1,0);
         ai_dialogue_event(&dialogue_event);
        }
        float seconds=_real_random_range(tls_random_seed(),globals->strike_delay_min,globals->strike_delay_max);
        if(!(seconds<=0.0f)) prop->comment_timer=(short)game_seconds_to_ticks_round(seconds);
        else prop->comment_timer=-1;
       }
      }
     }
    }
   }
  }
 }
}


// @address 0x57e400 ?prop_calculate_dialogue_flags@@YAXJJ@Z
void prop_calculate_dialogue_flags(long clump_index, long prop_index) {
 prop_datum *prop=datum_get<prop_datum>(tls_ai_prop_data(),prop_index);
 prop->dialogue_ability_flags=0;
 long unit_index=clump_get_first_unit(clump_index);
 if(unit_index!=-1) {
  c_dialogue_event visible_event(_dialogue_announce,unit_index,prop->object_index,-1,-1,0);
  c_dialogue_event hostile_event(_dialogue_remind,unit_index,prop->object_index,-1,-1,0);
  if(ai_dialogue_test(&visible_event)) prop->dialogue_ability_flags|=FLAG(_prop_anounce_bit);
  else prop->dialogue_ability_flags&=~FLAG(_prop_anounce_bit);
  if(ai_dialogue_test(&hostile_event)) prop->dialogue_ability_flags|=FLAG(_prop_remind_bit);
  else prop->dialogue_ability_flags&=~FLAG(_prop_remind_bit);
 }
 prop->dialogue_ability_flags|=FLAG(_prop_flag_dialogue_calculated);
}
