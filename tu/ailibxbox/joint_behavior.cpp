// ailibxbox/joint_behavior.obj: from the records 0xb6060 0xc4650 0xc4968 0xc82c0 0x5541e8 0x558138 0x5581d8 0x558210 0x558338 0x558478 0x5584f0 0x558718 0x558808 0x5588a8 0x558950 0x5589a8 0x558a98 0x558b38 0x558c28 0x558c80 0x558db0 0x558e88 0x558f60 0x559018 0x559190 0x559218 0x5592f0 0x559548 0x559620 0x5596a0
// @address 0x1201eb4 g_joint_data
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x572e80 ?joint_accept@@YAJJPAUinvitation_data@@PAVc_joint_behavior_data@@@Z
// @address 0x572ff8 ?joint_decline@@YA_NPAUinvitation_data@@@Z

// @address 0x56e050 ?__tls_set_g_clump_data_allocator@@YAXPAX@Z
// @address 0x572078 ??0Joint_mutex_group@@QAA@FJP6AFJPBUs_behavior_input@@PBUs_behavior_arguments@@@ZP6AFJPAVc_behavior_state@@3@ZP6AJJ3@ZP6AXJ3PAUjoint_state_datum@@@ZFP6AFJF36@ZFPAUchild_entry@@W4e_joint_type@@P6AFJJ3@ZFFMP6AXJ3J@ZP6AXJ3J@ZP6AXJ3J@ZP6AXJ3@ZP6AXJ3_N@Z7P6AX3@Z@Z
// @address 0x573080 joint_reject

#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include "ai/clump.h"
#include "ai/clump_importance_types.h"
#include "ai/joint_data.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "memory/data_types.h"
#include "ai/joint_behavior.h"
#include "game/game_time_types.h"
#include <math.h>
#include "cache/restricted_memory_regions.h"
#include "objects/objects.h"
#include "ai/actor_dynamic_firing_position.h"
#include "ai/props.h"
#include "memory/data.h"
#include "cseries/maximum.h"
#include "ai/joint_behavior_types.h"
#include "ai/actor_datum.h"
#include "ai/clump_datum.h"
#include "ai/behavior.h"
#include "ai/behavior_info.h"
#include "ai/actor_type_grunt_types.h"
#include "ai/prop_datum.h"
#include "game/game_time_inline.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_state.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_memory_registration.h"
#include "ai/joint_behavior_allocators.h"
#include "ai/prop_view_inline.h"

// TLS slot 0x831df6b4, tagged at the top of this file.
__declspec(thread) s_data_array *g_joint_data;

static __forceinline invitation_data *actor_get_invitation(long actor_index, short invitation_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  return &actor->invitation[invitation_index];
}
static __forceinline bool invitation_valid(const invitation_data *invitation)
{
  return invitation->behavior_index != -1 && invitation->jindex != -1;
}

namespace {
static __forceinline joint_state_datum *joint_get(long index)
{
    return datum_get<joint_state_datum>(joint_state_data(), index);
}
static __forceinline void invitation_clear(invitation_data *invitation)
{
    invitation->behavior_index = -1;
    invitation->expiration_time = 0;
    invitation->jindex = -1;
    invitation->slot = -1;
    invitation->joint_type = _joint_type_undefined;
}
}
// @address 0xc5e48 ?actor_invitations_update@@YAXJ@Z
void actor_invitations_update(long actor_index)
{
    for (short index = 0; index < 4; index++) {
        invitation_data *invitation = actor_get_invitation(actor_index, index);
        if (invitation_valid(invitation) && invitation->expiration_time != -1 && invitation->expiration_time < game_time_get()) {
            if (invitation->joint_type == _joint_type_invitation)
                joint_decline(invitation);
            invitation_clear(invitation);
        }
    }
}
// @address 0xd4788 ?actor_invited@@YA_NJF@Z
bool actor_invited(long actor_index, short behavior_index)
{
    bool invited = false;
    for (short index = 0; index < 4; index++) {
        invitation_data *invitation = actor_get_invitation(actor_index, index);
        if (invitation->behavior_index == behavior_index && invitation->expiration_time > game_time_get()) {
            invited = true;
            break;
        }
    }
    return invited;
}
// @address 0xd80e0 ?joint_invitation_iterator_next@@YAPAUinvitation_data@@PAUjoint_invitation_iterator@@@Z
invitation_data *joint_invitation_iterator_next(joint_invitation_iterator *iterator)
{
    invitation_data *result = 0;
    if (!iterator->checking_clump) {
        if (iterator->invitation_index < 4) {
            if (iterator->invitation_index == -1) iterator->invitation_index = 0;
            else iterator->invitation_index++;
            while (iterator->invitation_index < 4) {
                invitation_data *invitation = actor_get_invitation(iterator->actor_index, iterator->invitation_index);
                if (invitation_valid(invitation) && invitation->behavior_index == iterator->behavior_index) {
                    result = invitation;
                    break;
                } else {
                    iterator->invitation_index++;
                    continue;
                }
            }
        }
        if (result == 0) {
            iterator->invitation_index = -1;
            iterator->checking_clump = true;
            result = joint_invitation_iterator_next(iterator);
        }
    } else if (iterator->invitation_index < 10) {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), iterator->actor_index);
        if (actor->clump_index != -1) {
            clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), actor->clump_index);
            if (iterator->invitation_index == -1) iterator->invitation_index = 0;
            else iterator->invitation_index++;
            while (iterator->invitation_index < 10) {
                invitation_data *invitation = &clump->invitations[iterator->invitation_index];
                if (invitation_valid(invitation) && invitation->behavior_index == iterator->behavior_index) {
                    result = invitation;
                    break;
                } else {
                    iterator->invitation_index++;
                    continue;
                }
            }
        }
    }
    return result;
}


static __forceinline void joint_behavior_invitation_iterator_new(long actor_index, short type, joint_invitation_iterator *iterator)
{
    iterator->actor_index = actor_index;
    iterator->behavior_index = type;
    iterator->invitation_index = -1;
    iterator->checking_clump = false;
}
// 0xc4650
// @address 0xd4470 ?behavior_surprise_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_surprise_get_desire(long actor_index, const s_behavior_input *, const s_behavior_arguments *)
{
    short desire = _desire_none;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    prop_ref_datum *prop_ref = 0;
    prop_ref_datum *target = 0;
    if (actor->target_prop_index != -1)
        target = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
    if (!actor->suppress_combat) {
        if (actor_invited(actor_index, _surprise_behavior)) {
            joint_invitation_iterator iterator;
            joint_behavior_invitation_iterator_new(actor_index, _surprise_behavior, &iterator);
            invitation_data *invitation;
            while ((invitation = joint_invitation_iterator_next(&iterator)) != 0) {
                joint_state_datum *joint = datum_get<joint_state_datum>(joint_state_data(), actor->invitation[iterator.invitation_index].jindex);
                if (target && joint->surprise.target_object_index == target->object_index) {
                    prop_ref = target;
                    desire = joint->participants[actor->invitation[iterator.invitation_index].slot].joint_priority;
                    break;
                }
                if (actor->combat_status < _actor_combat_status_uninspected) {
                    long prop_ref_index = prop_ref_get_by_object_index(actor_index, joint->surprise.target_object_index, false, _clump_importance_ignore);
                    if (prop_ref_index != -1) {
                        prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), prop_ref_index);
                        desire = joint->participants[actor->invitation[iterator.invitation_index].slot].joint_priority;
                        break;
                    }
                }
                if (invitation->joint_type == _joint_type_invitation)
                    joint_decline(invitation);
            }
        } else if (actor->clump_index != -1 && target) {
            desire = _desire_important;
            prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
            if (prop_ref->line_of_sight < _ai_line_of_sight_from_cover)
                desire = _desire_none;
        }
    }
    if (desire > _desire_none) {
        prop_state *state = prop_state_get(prop_ref);
        prop_view *view = prop_view_get(prop_ref);
        real_vector3d velocity;
        object_get_velocities(prop_ref->object_index, &velocity, 0);
        if (!view || prop_ref->distance <= 1.6f || magnitude3d(&velocity) >= 1.0f || view->awareness_of_me >= 0.31f ||
            actor->situation.highest_prop_class >= _prop_class_potentially_dangerous_enemy || prop_ref->distance > 15.0f || state->flying || pref_unreachable(actor->target_prop_index))
            desire = _desire_none;
    } else {
        desire = _desire_none;
    }
    return desire;
}
void __tls_set_g_clump_data_allocator(void *new_address)
{
  data_set_new_base_address(&clump_data, (s_data_array *)new_address);
}
// @address 0x572ae8 ?actor_find_empty_invitation_index@@YAFJF@Z
short actor_find_empty_invitation_index(long actor_index, short priority)
{
  short invitation_index = -1;
  short lowest_invitation_type = 8;
  short lowest_invitation_index = -1;
  for (short i = 0; i < 4; i++) {
    invitation_data *invitation = actor_get_invitation(actor_index, i);
    if (!invitation_valid(invitation)) {
      invitation_index = i;
      break;
    }
    joint_state_datum *jstate = datum_get<joint_state_datum>(joint_state_data(), invitation->jindex);
    if (jstate->participants[invitation->slot].joint_priority < lowest_invitation_type) {
      lowest_invitation_type = jstate->participants[invitation->slot].joint_priority;
      lowest_invitation_index = i;
    }
  }
  if (invitation_index == -1 && lowest_invitation_type < priority && lowest_invitation_index != -1) {
    invitation_data *invitation = actor_get_invitation(actor_index, lowest_invitation_index);
    if (invitation->joint_type == _joint_type_invitation) joint_decline(invitation);
    invitation_index = lowest_invitation_index;
  }
  return invitation_index;
}

// @address 0x572c18 ?invite_actor@@YA_NJJJFM@Z
bool invite_actor(long actor_index, long invited_actor_index, long jindex, short priority, float grade)
{
    bool success = false;
    short invitation_index = actor_find_empty_invitation_index(invited_actor_index, _desire_important);
    if (invitation_index != -1) {
        joint_state_datum *joint = joint_get(jindex);
        if (joint->joint_type == _joint_type_invitation) {
            short participant;
            for (participant = 0; participant < 10 && joint->participants[participant].actor_index != -1; participant++) {}
            if (participant < 10) {
                joint->participants[participant].actor_index = invited_actor_index;
                joint->participants[participant].grade = grade;
                joint->participants[participant].joint_priority = _desire_important;
                success = true;
            }
        }
    }
    return success;
}
// @address 0x572cf0 ?joint_submit_invitation_all@@YAXJPAUinvitation_data@@@Z
void joint_submit_invitation_all(long inviting_actor_index, invitation_data *invitation)
{
    // match: 0x572cf0: pointer __restrict qualifier prevents alias reload
    invitation_data *__restrict source = invitation;
    joint_state_datum *joint = joint_get(invitation->jindex);
    for (short participant = 0; participant < 10; participant++) {
        long participant_actor = joint->participants[participant].actor_index;
        if (participant_actor != -1 && participant_actor != inviting_actor_index) {
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), participant_actor);
            short invitation_index = actor_find_empty_invitation_index(participant_actor, joint->participants[participant].joint_priority);
            if (invitation_index != -1) {
                actor->invitation[invitation_index] = *source;
                actor->invitation[invitation_index].slot = participant;
            }
        }
    }
}
namespace {
// match: 0x572358: __restrict keeps the invitation copy as 3 bulk loads then 3 stores; without it each word copies as an interleaved lwz/stw pair
__forceinline void joint_behavior_clump_post_invitation(long index, invitation_data *__restrict invitation) {
    clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), index);
    invitation_data *entry = 0;
    for (short i = 0; i < 10; i++) {
        entry = &clump->invitations[i];
        if (!invitation_valid(entry)) { invitation_data copy = *invitation; *entry = copy; break; }
    }
}
}
static __forceinline short joint_behavior_num_undecided(joint_state_datum *state)
{
    short count = 0;
    for (short i = 0; i < 10; ++i)
        if (state->participants[i].actor_index != -1 && state->participants[i].status == _joint_actor_undecided)
            ++count;
    return count;
}
// @address 0x5721a0 ?joint_state_update@@YAXJ@Z
void joint_state_update(long jindex)
{
    joint_state_datum *state = joint_get(jindex);
    short minimum, maximum;
    bool limits_success = joint_behavior_get_participant_limits(state->behavior_index, &minimum, &maximum);
    switch (state->status) {
    case _joint_status_pending:
        --state->pending_timer;
        if (state->pending_timer <= 0 || (state->joint_type == _joint_type_invitation && joint_behavior_num_undecided(state) == 0) || (state->joint_type == _joint_type_blackboard &&
            state->num_members >= minimum)) {
            if (state->num_members >= minimum) {
                if (state->joint_type == _joint_type_invitation && state->num_members >= maximum)
                    choose_participants(jindex, minimum, maximum);
                state->status = _joint_status_started;
            } else
                state->status = _joint_status_cancelled;
        }
        break;
    }
}

// @address 0x5722e0 actor_joint_state_update
extern "C" bool actor_joint_state_update(long actor_index, c_joint_behavior_data *data, long jindex, short min_participants, short max_participants)
{
    joint_state_datum *jstate = joint_get(jindex);
    bool result = true;
    if (jstate->status == _joint_status_cancelled || jstate->status == _joint_status_finished)
        result = false;
    else if (jstate->joint_type == _joint_type_invitation && jstate->participants[data->slot].status == _joint_actor_rejected)
        result = false;
    data->jstatus = jstate->status;
    return result;
}

// @address 0x572358 joint_post_invitation
extern "C" bool joint_post_invitation(long initiator_actor_index, c_joint_behavior_data *data, long jindex, long joint_type, short min_participants,
    float wait_seconds, short (*select_actors_func)(long, long, c_behavior_state *))
{
    bool success = false;
    joint_state_datum *joint = joint_get(jindex);
    long duration = 0;
    bool infinite = false;
    if (wait_seconds < 0.0f) infinite = true;
    else duration = maximum<long>(game_seconds_to_ticks_round(wait_seconds), 2);
    invitation_data invitation;
    invitation.jindex = jindex;
    invitation.behavior_index = data->behavior_index;
    invitation.expiration_time = infinite ? -1 : game_time_get() + duration;
    invitation.slot = 0;
    invitation.joint_type = joint_type;
    joint->joint_type = joint_type;
    joint->pending_timer = (short)duration;
    switch (joint_type) {
    case _joint_type_invitation: {
        short participants = select_actors_func(initiator_actor_index, jindex, data);
        success = participants + 1 >= min_participants;
        if (success) joint_submit_invitation_all(initiator_actor_index, &invitation);
        break;
    }
    case _joint_type_blackboard: {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), initiator_actor_index);
        if (actor->clump_index != -1) {
            joint_behavior_clump_post_invitation(actor->clump_index, &invitation);
            joint->status = _joint_status_started;
            joint->clump_index = actor->clump_index;
            success = true;
        }
        break;
    }
    }
    return success;
}

namespace {
static __forceinline long joint_new_internal(long actor_index, short behavior_index)
{
    long joint_index = ::datum_new(joint_state_data());
    if (joint_index != -1) {
        joint_state_datum *joint = joint_get(joint_index);
        for (short participant = 1; participant < 10; participant++) {
            joint->participants[participant].actor_index = -1;
            joint->participants[participant].status = _joint_actor_undecided;
        }
        joint->behavior_index = behavior_index;
        joint->joint_type = _joint_type_undefined;
        joint->status = _joint_status_pending;
        joint->participants[0].actor_index = actor_index;
        joint->participants[0].status = _joint_actor_accepted;
        joint->num_members = 1;
        joint->clump_index = -1;
        joint->pending_timer = 0;
    }
    return joint_index;
}
}
// @address 0x572dc8 ?joint_new@@YAJJFPAVc_joint_behavior_data@@@Z
long joint_new(long actor_index, short behavior_index, c_joint_behavior_data *joint_behavior)
{
    long joint_index = joint_new_internal(actor_index, behavior_index);
    if (joint_index != -1) {
        joint_behavior->initiator = 1;
        joint_behavior->jindex = joint_index;
        joint_behavior->slot = 0;
        joint_behavior->jstatus = _joint_status_pending;
    }
    return joint_index;
}
long joint_accept(long actor_index, invitation_data *invitation, c_joint_behavior_data *joint_behavior)
{
    int result = -1;
    bool has_participant_limit = false;
    short participant_limit;
    joint_state_datum *element = datum_get<joint_state_datum>(joint_state_data(), invitation->jindex);
    Behavior_header *type_definition = global_behavior_info[element->behavior_index].pointer;
    int kind = (short)type_definition->type;
    if (kind == _behavior_type_primitive || kind == _behavior_type_mutex) {
        if (static_cast<Behavior *>(type_definition)->joint != 0) {
            if (kind == _behavior_type_primitive) {
                participant_limit = ((Joint_primitive_behavior *)type_definition)->max_participants;
                has_participant_limit = true;
            } else if (kind == _behavior_type_mutex) {
                participant_limit = ((Joint_primitive_behavior *)type_definition)->max_participants;
                has_participant_limit = true;
            }
        }
    }
    if (has_participant_limit) {
    if (participant_limit == -1 || (element->joint_type == _joint_type_blackboard && element->num_members < participant_limit) || (element->joint_type == _joint_type_invitation &&
        element->status == _joint_status_pending)) {
        if (invitation->jindex != -1) {
            joint_behavior->initiator = 0;
            joint_behavior->jindex = invitation->jindex;
            element->num_members++;
            result = invitation->jindex;
            if (invitation->joint_type == _joint_type_invitation) {
                element->participants[invitation->slot].status = _joint_actor_accepted;
                joint_behavior->slot = invitation->slot;
                invitation->behavior_index = -1;
                invitation->expiration_time = 0;
                invitation->jindex = -1;
                invitation->slot = -1;
                invitation->joint_type = _joint_type_undefined;
            } else {
                joint_behavior->slot = -1;
            }
        }
    }
    }
    return result;
}

bool joint_decline(invitation_data *invitation)
{
    joint_state_datum *element = datum_get<joint_state_datum>(joint_state_data(), invitation->jindex);
    element->participants[invitation->slot].actor_index = -1;
    element->participants[invitation->slot].status = _joint_actor_refused;
    invitation->behavior_index = -1;
    invitation->expiration_time = 0;
    invitation->jindex = -1;
    invitation->slot = -1;
    invitation->joint_type = _joint_type_undefined;
    return true;
}


void joint_reject(long jindex, short participant_index)
{
  participant_entry *participant = &datum_get<joint_state_datum>(joint_state_data(), jindex)->participants[participant_index];
  if (participant->status == _joint_actor_undecided) {
    actor_datum *player = datum_get<actor_datum>(tls_actor_data(), participant->actor_index);
    for (short i = 0; i < 4; i++) {
      invitation_data *ref = &player->invitation[i];
      if ((unsigned short)ref->behavior_index != 0xffff && ref->jindex == jindex) {
        if (ref->joint_type == _joint_type_invitation) joint_decline(ref);
        break;
      }
    }
  }
  participant->status = _joint_actor_rejected;
}
// @address 0x5733b0 ?choose_participants@@YAXJFF@Z
void choose_participants(long jindex, short minimum_participants, short maximum_participants)
{
    joint_state_datum *joint = joint_get(jindex);
    short count = joint->num_members;
    while (count > maximum_participants) {
        float lowest_weight = 3.402823466e+38F;
        short lowest_participant = -1;
        for (short participant = 1; participant < 10; participant++) {
            participant_entry *slot = &joint->participants[participant];
            if (slot->actor_index != -1 && slot->status == _joint_actor_accepted && slot->grade < lowest_weight) {
                lowest_weight = slot->grade;
                lowest_participant = participant;
            }
        }
        if (lowest_participant != -1) {
            joint_reject(jindex, lowest_participant);
            count--;
            continue;
        } else break;
    }
}

// 0x558138
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_clump_data_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_register_member(k_game_state_update_region, name, "", size, 0, __tls_set_g_clump_data_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_update_region, m_member_index);
}

// @address 0x572040 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_clump_data_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_clump_data_allocator>::deallocate(void *memory)
{
    clump_data = 0;
    restricted_region_free_member(k_game_state_update_region, m_member_index);
}

// @address 0x573158 joint_withdraw
static __forceinline short grow_find_invitation(long actor_index, long joint_index)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    short result = -1;
    for (short index = 0; index < 4; ++index) {
        if (actor->invitation[index].behavior_index != -1 && actor->invitation[index].jindex == joint_index) {
            result = index;
            break;
        }
    }
    return result;
}
extern "C" void joint_withdraw(long actor_index, c_joint_behavior_data *data)
{
    long joint_index = data->jindex;
    joint_state_datum *jstate = datum_get<joint_state_datum>(joint_state_data(), joint_index);
    if (jstate->joint_type == _joint_type_invitation) {
        jstate->participants[data->slot].actor_index = -1;
        jstate->participants[data->slot].status = _joint_actor_refused;
    }
    --jstate->num_members;
    if (jstate->num_members <= 0) {
        switch (jstate->joint_type) {
        case _joint_type_invitation:
            for (short slot = 0; slot < 10; ++slot) {
                if (jstate->participants[slot].actor_index != -1 && jstate->participants[slot].status == _joint_actor_undecided) {
                    long participant_index = jstate->participants[slot].actor_index;
                    actor_datum *actor = (actor_datum *)datum_try_and_get(tls_actor_data(), participant_index);
                    if (actor) {
                        short invitation_index = grow_find_invitation(participant_index, data->jindex);
                        if (invitation_index != -1) {
                            invitation_clear(actor_get_invitation(participant_index, invitation_index));
                        }
                    }
                }
            }
            break;
        case _joint_type_blackboard:
            if (jstate->clump_index != -1) {
                long clump_index = jstate->clump_index;
                clump_datum *clump = datum_get<clump_datum>(tls_clump_data(), clump_index);
                for (short index = 0; index < 10; ++index) {
                    invitation_data *inv = &clump->invitations[index];
                    if (invitation_valid(inv) && inv->jindex == joint_index) {
                        invitation_clear(inv);
                        break;
                    }
                }
            }
            break;
        }
        ::datum_delete(joint_state_data(), joint_index);
    }
}

// @address 0x572580 ?joint_primitive_behavior_activate@@YA_NJPAVc_behavior_state@@@Z
bool joint_primitive_behavior_activate(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = (c_joint_behavior_data *)data;
    bool result = true;
    long index = -1;
    Joint_primitive_behavior *definition =
        (Joint_primitive_behavior *)global_behavior_info[thing->behavior_index].pointer;
    if (definition->joint_activate)
        index = definition->joint_activate(actor_index, thing);
    if (index == -1) {
        result = false;
    } else if (thing->initiator) {
        result = joint_post_invitation(actor_index, thing, index, definition->joint_type, definition->min_participants, definition->wait_seconds, definition->select_actors);
        if (!result)
            joint_primitive_behavior_deactivate(actor_index, thing);
    }
    if (result)
        thing->jstatus = datum_get<joint_state_datum>(joint_state_data(), index)->status;
    return result;
}

// @address 0x572670 ?joint_primitive_behavior_deactivate@@YAXJPAVc_behavior_state@@@Z
void joint_primitive_behavior_deactivate(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = (c_joint_behavior_data *)data;
    joint_state_datum *elem = datum_get<joint_state_datum>(joint_state_data(), thing->jindex);
    if (elem) {
        void (*handler)(long, c_behavior_state *, joint_state_datum *) =
            static_cast<Joint_primitive_behavior *>(global_behavior_info[thing->behavior_index].pointer)->joint_deactivate;
        if (handler)
            handler(actor_index, thing, elem);
        joint_withdraw(actor_index, thing);
    }
}

// @address 0x5727b8 ?joint_primitive_behavior_control@@YAXJPAVc_behavior_state@@@Z
void joint_primitive_behavior_control(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = static_cast<c_joint_behavior_data *>(data);
    void (*handler)(long, c_behavior_state *, joint_state_datum *) =
            static_cast<Joint_primitive_behavior *>(global_behavior_info[thing->behavior_index].pointer)->joint_control;
    if (handler)
        handler(actor_index, thing, joint_get(thing->jindex));
}

// @address 0x572810 ?joint_mutex_group_activate@@YA_NJPAVc_behavior_state@@@Z
bool joint_mutex_group_activate(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = (c_joint_behavior_data *)data;
    bool result = true;
    long index = -1;
    Joint_mutex_group *definition =
        (Joint_mutex_group *)global_behavior_info[thing->behavior_index].pointer;
    if (definition->joint_activate)
        index = definition->joint_activate(actor_index, thing);
    if (index == -1) {
        result = false;
    } else if (thing->initiator) {
        result = joint_post_invitation(actor_index, thing, index, definition->joint_type, definition->min_participants, definition->wait_seconds, definition->select_actors);
        if (!result)
            joint_mutex_group_deactivate(actor_index, thing);
    }
    if (result)
        thing->jstatus = datum_get<joint_state_datum>(joint_state_data(), index)->status;
    return result;
}

// @address 0x572900 ?joint_mutex_group_deactivate@@YAXJPAVc_behavior_state@@@Z
void joint_mutex_group_deactivate(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = (c_joint_behavior_data *)data;
    joint_state_datum *elem = datum_get<joint_state_datum>(joint_state_data(), thing->jindex);
    if (elem) {
        void (*handler)(long, c_behavior_state *, joint_state_datum *) = ((Joint_mutex_group *)global_behavior_info[thing->behavior_index].pointer)->joint_deactivate;
        if (handler)
            handler(actor_index, thing, elem);
        joint_withdraw(actor_index, thing);
    }
}

// @address 0x572a90 ?joint_mutex_group_debug@@YAXJPAVc_behavior_state@@@Z
void joint_mutex_group_debug(long actor_index, c_behavior_state *data)
{
    c_joint_behavior_data *thing = static_cast<c_joint_behavior_data *>(data);
    void (*handler)(long, c_behavior_state *, joint_state_datum *) = ((Joint_mutex_group *)global_behavior_info[thing->behavior_index].pointer)->joint_deactivate;
    if (handler)
        handler(actor_index, thing, joint_get(thing->jindex));
}

// @address 0x573488 ?joint_behavior_get_participant_limits@@YA_NFPAF0@Z
bool joint_behavior_get_participant_limits(short behavior_index, short *min_participants_ref, short *max_participants_ref)
{
    Behavior_header *definition = global_behavior_info[behavior_index].pointer;
    bool success = false;

    if (((short)definition->type == _behavior_type_primitive || (short)definition->type == _behavior_type_mutex) && static_cast<Behavior *>(definition)->joint)
    {
        if ((short)definition->type == _behavior_type_primitive)
        {
            Joint_mutex_group *group = (Joint_mutex_group *)definition;
            if (min_participants_ref)
                *min_participants_ref = group->min_participants;
            if (max_participants_ref)
                *max_participants_ref = group->max_participants;
            success = true;
        }
        else if ((short)definition->type == _behavior_type_mutex)
        {
            Joint_primitive_behavior *primitive = (Joint_primitive_behavior *)definition;
            if (min_participants_ref)
                *min_participants_ref = primitive->min_participants;
            if (max_participants_ref)
                *max_participants_ref = primitive->max_participants;
            success = true;
        }
    }

    return success;
}

// @address 0x572710 ?joint_primitive_behavior_perform@@YA_NJPAVc_behavior_state@@@Z
bool joint_primitive_behavior_perform(long actor_index, c_behavior_state *state)
{
    c_joint_behavior_data *data = (c_joint_behavior_data *)state;
    joint_state_datum *j = joint_get(data->jindex);
    bool result = false;
    Joint_primitive_behavior *definition =
        (Joint_primitive_behavior *)global_behavior_info[data->behavior_index].pointer;
    if (actor_joint_state_update(actor_index, data, data->jindex, definition->min_participants, definition->max_participants)) {
        if (definition->joint_perform) result = definition->joint_perform(actor_index, state, j);
        else result = true;
    }
    return result;
}
static __forceinline c_joint_behavior_data *grow_actor_behavior_state_get(actor_datum *actor, short layer)
{
    c_joint_behavior_data *result = 0;
    if (layer >= 0 && layer < 8)
        result = (c_joint_behavior_data *)(actor->behavior_state_data + actor->behavior_state_offsets[layer]);
    return result;
}
// @address 0x5729a0 ?joint_mutex_group_decide@@YAFJFPAVc_behavior_state@@@Z
short joint_mutex_group_decide(long actor_index, short layer, c_behavior_state *new_data)
{
    short result = -1;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    c_joint_behavior_data *data = grow_actor_behavior_state_get(actor, layer);
    Joint_mutex_group *definition = (Joint_mutex_group *)global_behavior_info[data->behavior_index].pointer;
    if (actor_joint_state_update(actor_index, data, data->jindex, definition->min_participants, definition->max_participants)) {
        joint_state_datum *j = joint_get(data->jindex);
        result = definition->joint_decide(actor_index, layer, new_data, j);
    }
    return result;
}
Joint_mutex_group::Joint_mutex_group(
    short behavior_index_arg,
    long condition_flags,
    short (*get_desire_fn)(long, const s_behavior_input *, const s_behavior_arguments *),
    short (*next_fn)(long, c_behavior_state *, c_behavior_state *),
    long (*activate_fn)(long, c_behavior_state *),
    void (*deactivate_fn)(long, c_behavior_state *, joint_state_datum *),
    short layer_behavior_index_arg,
    short (*decide_fn)(long, short, c_behavior_state *, joint_state_datum *),
    short num_children,
    child_entry *children_arg,
    e_joint_type joint_type,
    short (*select_actors)(long, long, c_behavior_state *),
    short min_participants,
    short max_participants,
    float wait_seconds,
    void (*flush_actor)(long, c_behavior_state *, long),
    void (*flush_prop_fn)(long, c_behavior_state *, long),
    void (*flush_object)(long, c_behavior_state *, long),
    void (*flush_structure_indices)(long, c_behavior_state *),
    void (*flush_firing_position_indices)(long, c_behavior_state *, bool),
    void (*behavior_debug)(long, c_behavior_state *, joint_state_datum *),
    void (*clear_non_deterministic_behavior_state)(c_behavior_state *))
{
    // match: 0x572078: this constructor initializes presearch_behavior exclusively.
    __assume(this == &presearch_behavior);
    (void)behavior_index_arg;
    (void)condition_flags;
    (void)get_desire_fn;
    (void)next_fn;
    (void)activate_fn;
    (void)deactivate_fn;
    (void)layer_behavior_index_arg;
    (void)decide_fn;
    (void)num_children;
    (void)children_arg;
    (void)joint_type;
    (void)select_actors;
    (void)min_participants;
    (void)max_participants;
    (void)wait_seconds;
    (void)flush_actor;
    (void)flush_prop_fn;
    (void)flush_object;
    (void)flush_structure_indices;
    (void)flush_firing_position_indices;
    (void)behavior_debug;
    (void)clear_non_deterministic_behavior_state;
    Joint_mutex_group *definition = &presearch_behavior;
    definition->wait_seconds = 5e+01f;
    definition->index = _presearch_behavior;
    definition->type = _behavior_type_mutex;
    definition->condition_flags = BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_alert), k_behavior_riding_or_not);
    definition->disallowed = -2;
    definition->get_desire = behavior_presearch_get_desire;
    definition->next = behavior_presearch_next;
    definition->Behavior::activate = joint_mutex_group_activate;
    definition->Behavior::deactivate = joint_mutex_group_deactivate;
    definition->parent = -1;
    definition->clear_non_deterministic_behavior_state = 0;
    definition->flush_actor = 0;
    definition->flush_prop = behavior_presearch_flush_prop;
    definition->flush_object = 0;
    definition->flush_structure_indices = 0;
    definition->flush_firing_position_indices = 0;
    definition->behavior_debug = joint_mutex_group_debug;
    definition->Mutex_group::decide = joint_mutex_group_decide;
    definition->num_children = 6;
    definition->children = behavior_presearch_children;
    definition->joint_activate = behavior_presearch_activate;
    definition->joint_deactivate = behavior_presearch_deactivate;
    definition->joint_decide = behavior_presearch_decide;
    definition->select_actors = 0;
    definition->min_participants = 1;
    definition->max_participants = 10;
    definition->joint = true;
    definition->joint_type = _joint_type_blackboard;
    definition->update = 0;
}

// Registers a dynamic-firing-set member in region 1 and publishes its base through the joint data slot (the
// thread-local g_joint_data, not the allocator's own slot); the allocation records the member index and thread index.
// @address 0x573508 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_joint_data_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_joint_data_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_update_region], name, "", size, 0,
        __tls_set_g_joint_data_allocator, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_update_region, member_index);
    data_set_new_base_address(&joint_state_data(), (s_data_array *)address);
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_update_region, member_index);
}

extern "C" {
joint_clump_allocation_manager g_ai_clumps_allocator;
joint_state_allocation_manager g_ai_joint_state_allocator;
}


// @address 0x572a90 ?joint_primitive_behavior_debug@@YAXJPAVc_behavior_state@@@Z
void joint_primitive_behavior_debug(long actor_index, c_behavior_state *state)
{
    c_joint_behavior_data *data = static_cast<c_joint_behavior_data *>(state);
    Joint_primitive_behavior *definition = static_cast<Joint_primitive_behavior *>(global_behavior_info[data->behavior_index].pointer);
    if (definition->joint_behavior_debug)
        definition->joint_behavior_debug(actor_index, data, joint_get(data->jindex));
}
