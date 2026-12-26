// ailibxbox/character_definitions.obj: from the records 0xadcf0 0xae150 0xafb40 0xafbc8 0xafe20 0xb4630 0xb6668 0xbbff0 0xbefb0 0xbf010 0xbf098 0xc0430 0xc1cd0 0xc3490 0xc3870 0xc8f30 0xcb3c0 0xd2588 0xe9a90 0x518ed8 0x518f20 0x519000 0x5190e0 0x5191c0
// @flags /TP /O2
#include "game/game_time_types.h"
#include "ai/character_behavior_properties.h"
#include "ai/character_weapon_properties.h"
#include "game/game_globals.h"
#include "memory/tls_globals.h"
#include "game/game_globals_storage.h"
#include "objects/object_header.h"
// @address 0xbdad0 ?character_definition_general_properties_get@@YAPAUcharacter_general_properties@@J@Z
// @address 0xbdf30 ?character_definition_movement_properties_get@@YAPAUcharacter_movement_properties@@J@Z
// @address 0xc4418 ?character_definition_charge_multi_properties_get@@YAPAUcharacter_charge_properties@@J@Z
// @address 0xc6450 ?character_vehicle_properties_get@@YAPAUcharacter_vehicle_properties@@JJ@Z
// @address 0xceda0 ?actor_grenade_properties_get@@YAPAUcharacter_grenade_properties@@J@Z
// @address 0xcee00 ?character_grenade_properties_get@@YAPAUcharacter_grenade_properties@@JF@Z
// @address 0xcee88 ?character_definition_engage_multi_properties_get@@YAPAUcharacter_engage_properties@@J@Z
// @address 0xd1af8 ?actor_firing_pattern_properties_get@@YAPAUcharacter_firing_pattern_properties@@J@Z
// @address 0xd3698 ?character_definition_cover_multi_properties_get@@YAPAUcharacter_cover_properties@@J@Z
// @address 0xd8d50 ?character_definition_retreat_multi_properties_get@@YAPAUcharacter_retreat_properties@@J@Z
// @address 0xdb1e0 ?character_definition_presearch_multi_properties_get@@YAPAUcharacter_presearch_properties@@J@Z
// @address 0xe2358 ?character_definition_search_multi_properties_get@@YAPAUcharacter_search_properties@@J@Z
// @address 0xf98e8 ?character_definition_vitality_properties_get@@YAPAUcharacter_vitality_properties@@J@Z
// @address 0x532d18 ?character_definition_morph_properties_get@@YAPAUcharacter_morph_properties@@J@Z
// @address 0x532d60 ?character_definition_swarm_multi_properties_get@@YAPAUcharacter_swarm_properties@@J@Z
// @address 0x532e40 ?character_definition_ready_multi_properties_get@@YAPAUcharacter_ready_properties@@J@Z
// @address 0x532f20 ?character_definition_combatform_multi_properties_get@@YAPAUcharacter_combatform_properties@@J@Z
// @address 0x533000 actor_charge_difficulty_limits_get
// @address 0xc4ef0 exp
#include "ai/actors.h"
#include "ai/actor_datum.h"
#include "ai/character_definitions.h"
#include "ai/character_properties_types.h"
#include "ai/styles.h"
#include "tag_files/tag_types.h"
#include "ai/perception_mode_types.h"
#include "ai/actor_perception.h"
#include "cache/cache_files.h"
#include "tag_files/tag_groups.h"
#include "memory/data.h"
#include "game/game.h"
#include "game/game_time_inline.h"
#include "scenario/scenario.h"
#include "ai/character_morph_properties.h"

#include "ai/character_firing_pattern_properties.h"
#include "ai/character_perception.h"
#include "ai/actor_type_flood_types.h"
#include "ai/ai_globals_definition.h"
#include "ai/character_idle_properties.h"
#include "ai/character_evasion_properties.h"
#include "units/unit_types.h"
#include <math.h>


character_general_properties *character_definition_general_properties_get(long character_definition_index)
{
  character_general_properties *result = 0;
  while (character_definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
    if (definition->general.count > 0) {
      result = (character_general_properties *)definition->general.address;
      break;
    }
    character_definition_index = definition->parent_reference.index;
  }
  return result;
}

character_movement_properties *character_definition_movement_properties_get(long character_definition_index)
{
    character_movement_properties *result = 0;
    while (character_definition_index != -1) {
        character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
        if (definition->movement.count > 0) {
            result = (character_movement_properties *)definition->movement.address;
            break;
        }
        character_definition_index = definition->parent_reference.index;
    }
    return result;
}

character_charge_properties *character_definition_charge_multi_properties_get(long actor_index)
{
  character_charge_properties *result = 0;
  short variant = _style_attitude_normal;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *representation = (style_definition *)actor_get_task_style(actor_index);
  if (representation) {
    variant = representation->attitude;
  }
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->charge.count > 0) {
      if (variant < definition->charge.count) {
        result = &((character_charge_properties *)definition->charge.address)[variant];
      } else {
        result = (character_charge_properties *)definition->charge.address;
      }
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

static __forceinline character_vehicle_properties *character_find_entry(character_definition *definition, long key)
{
    for (short i = 0; i < definition->vehicles.count; i++) {
        character_vehicle_properties *entry = &((character_vehicle_properties *)definition->vehicles.address)[i];
        if (entry->key == key) {
            return entry;
        }
    }
    return 0;
}

static __forceinline character_grenade_properties *character_find_grenade_entry(character_definition *definition, short identifier)
{
    for (short i = 0; i < definition->grenades.count; i++) {
        character_grenade_properties *element = &((character_grenade_properties *)definition->grenades.address)[i];
        if (element->grenade_type == identifier) {
            return element;
        }
    }
    return 0;
}

static __forceinline character_weapon_properties *character_find_weapon_entry(character_definition *definition, long weapon_definition_index)
{
    for (short i = 0; i < definition->weapon.count; i++) {
        character_weapon_properties *properties = &((character_weapon_properties *)definition->weapon.address)[i];
        if (properties->weapon_definition_index == weapon_definition_index) {
            return properties;
        }
    }
    return 0;
}

static __forceinline character_firing_pattern_properties *character_find_firing_pattern_entry(character_definition *definition, long target)
{
    for (short i = 0; i < definition->firing_pattern.count; i++) {
        character_firing_pattern_properties *entry = &((character_firing_pattern_properties *)definition->firing_pattern.address)[i];
        if (entry->weapon.index == target) {
            return entry;
        }
    }
    return 0;
}

character_vehicle_properties *character_vehicle_properties_get(long actor_index, long unit_definition_index)
{
    character_vehicle_properties *result = 0;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    int tag_index = actor->character_definition_index;
    while (tag_index != -1) {
        character_definition *definition = TAG_GET('char', character_definition, tag_index);
        result = character_find_entry(definition, unit_definition_index);
        if (result) {
            break;
        }
        tag_index = definition->parent_reference.index;
    }
    return result;
}

// 0xbbff0
character_idle_properties *character_definition_idle_multi_properties_get(long actor_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  long definition_index = actor->character_definition_index;
  character_idle_properties *result = 0;
  short variant = _style_attitude_normal;
  style_definition *style = (style_definition *)actor_get_task_style(actor_index);
  if (style)
    variant = style->attitude;
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->idle.count > 0) {
      if (variant < definition->idle.count)
        result = &((character_idle_properties *)definition->idle.address)[variant];
      else
        result = (character_idle_properties *)definition->idle.address;
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_grenade_properties *actor_grenade_properties_get(long actor_index)
{
  character_grenade_properties *result = 0;
  actor_datum *player = datum_get<actor_datum>(tls_actor_data(), actor_index);
  if (player->unit_index != -1) {
    short weapon_index = OBJECT_GET(player->unit_index, unit_datum, _object_mask_unit)->unit.current_grenade_index;
    if (weapon_index != -1)
      result = character_grenade_properties_get(player->character_definition_index, weapon_index);
  }
  return result;
}

character_grenade_properties *character_grenade_properties_get(long character_definition_index, short identifier)
{
    character_grenade_properties *result = 0;

    if (character_definition_index != -1) {
        do {
            character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
            result = character_find_grenade_entry(definition, identifier);
            if (result) {
                break;
            }
            character_definition_index = definition->parent_reference.index;
        } while (character_definition_index != -1);
    }
    return result;
}

character_engage_properties *character_definition_engage_multi_properties_get(long actor_index)
{
  character_engage_properties *result = 0;
  short variant = _style_attitude_normal;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *representation = (style_definition *)actor_get_task_style(actor_index);
  if (representation) {
    variant = representation->attitude;
  }
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->engage.count > 0) {
      if (variant < definition->engage.count) {
        result = &((character_engage_properties *)definition->engage.address)[variant];
      } else {
        result = (character_engage_properties *)definition->engage.address;
      }
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

// 0xc0430
character_weapon_properties *character_weapon_properties_get(long actor_index, long weapon_definition_index)
{
  character_weapon_properties *result = 0;
  while (actor_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, actor_index);
    result = character_find_weapon_entry(definition, weapon_definition_index);
    if (result) {
      break;
    }
    actor_index = definition->parent_reference.index;
  }
  return result;
}

character_firing_pattern_properties *actor_firing_pattern_properties_get(long actor_index)
{
  character_firing_pattern_properties *result = 0;
  long weapon = actor_get_weapon(actor_index);
  if (weapon != -1) {
    actor_datum *player = datum_get<actor_datum>(tls_actor_data(), actor_index);
    object_datum *object = object_get(weapon);
    character_firing_pattern_properties *found = 0;
    long base = player->character_definition_index;
    long target = object->definition_index;
    if (base != -1) {
      do {
        character_definition *definition = TAG_GET('char', character_definition, base);
        found = character_find_firing_pattern_entry(definition, target);
        if (found) {
          break;
        }
        base = definition->parent_reference.index;
      } while (base != -1);
    }
    result = found;
  }
  return result;
}

// 0xc3490
character_evasion_properties *character_definition_evasion_multi_properties_get(long actor_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  long definition_index = actor->character_definition_index;
  character_evasion_properties *result = 0;
  short variant = _style_attitude_normal;
  style_definition *style = (style_definition *)actor_get_task_style(actor_index);
  if (style)
    variant = style->attitude;
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->evasion.count > 0) {
      if (variant < definition->evasion.count)
        result = &((character_evasion_properties *)definition->evasion.address)[variant];
      else
        result = (character_evasion_properties *)definition->evasion.address;
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_cover_properties *character_definition_cover_multi_properties_get(long actor_index)
{
  character_cover_properties *result = 0;
  short variant = _style_attitude_normal;
  long tag_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *variant_def = (style_definition *)actor_get_task_style(actor_index);
  if (variant_def)
    variant = variant_def->attitude;
  while (tag_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, tag_index);
    if (definition->cover.count > 0) {
      if (variant < definition->cover.count)
        result = &((character_cover_properties *)definition->cover.address)[variant];
      else
        result = (character_cover_properties *)definition->cover.address;
      break;
    }
    tag_index = definition->parent_reference.index;
  }
  return result;
}

character_retreat_properties *character_definition_retreat_multi_properties_get(long actor_index)
{
  character_retreat_properties *result = 0;
  short variant = _style_attitude_normal;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *representation = (style_definition *)actor_get_task_style(actor_index);
  if (representation) {
    variant = representation->attitude;
  }
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->retreat.count > 0) {
      if (variant < definition->retreat.count) {
        result = &((character_retreat_properties *)definition->retreat.address)[variant];
      } else {
        result = (character_retreat_properties *)definition->retreat.address;
      }
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_presearch_properties *character_definition_presearch_multi_properties_get(long actor_index)
{
  character_presearch_properties *result = 0;
  short variant = _style_attitude_normal;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *representation = (style_definition *)actor_get_task_style(actor_index);
  if (representation) {
    variant = representation->attitude;
  }
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->presearch.count > 0) {
      if (variant < definition->presearch.count) {
        result = &((character_presearch_properties *)definition->presearch.address)[variant];
      } else {
        result = (character_presearch_properties *)definition->presearch.address;
      }
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_search_properties *character_definition_search_multi_properties_get(long actor_index)
{
  character_search_properties *result = 0;
  short index = 0;
  long tag_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *variant = (style_definition *)actor_get_task_style(actor_index);
  if (variant)
    index = variant->attitude;
  while (tag_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, tag_index);
    if (definition->search.count > 0) {
      if (index < definition->search.count)
        result = &((character_search_properties *)definition->search.address)[index];
      else
        result = (character_search_properties *)definition->search.address;
      break;
    }
    tag_index = definition->parent_reference.index;
  }
  return result;
}


// @address 0xbf9a8 actor_emotion_update
extern "C" void actor_emotion_update(unsigned short actor_index)
{
  actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
  short level = actor->situation.highest_prop_class;
  actor->instantaneous_danger = 0.0f;
  s_game_globals *globals = global_game_globals;
  if (globals != 0 && globals->ai_globals.s_tag_block::count > 0) {
    s_ai_globals_definition *ai = (s_ai_globals_definition *)globals->ai_globals.address;
    if (level >= _prop_class_damaging_enemy) {
      float first = 0.25f;
      float second = 0.25f;
      character_vitality_properties *vitality = character_definition_vitality_properties_get(actor->character_definition_index);
      if (vitality != 0) {
        if (vitality->extended_body_damage_threshold > 0.0f)
          first = vitality->extended_body_damage_threshold;
        if (vitality->extended_shield_damage_threshold > 0.0f)
          second = vitality->extended_shield_damage_threshold;
      }
      if (actor->recent_body_damage > first)
        actor->instantaneous_danger = ai->danger_body_extended_damage;
      else if (actor->recent_body_damage > 0.0f)
        actor->instantaneous_danger = ai->danger_body_damage;
      else if (actor->recent_shield_damage > second)
        actor->instantaneous_danger = ai->danger_shield_extended_damage;
      else
        actor->instantaneous_danger = ai->danger_shield_damage;
    } else if (level >= _prop_class_very_close_enemy) {
      actor->instantaneous_danger = ai->danger_extremely_close;
    } else if (level >= _prop_class_attacking_enemy) {
      actor->instantaneous_danger = ai->danger_shooting_at;
    } else if (level >= _prop_class_dangerous_enemy) {
      actor->instantaneous_danger = ai->danger_shooting_near;
    } else if (level >= _prop_class_potentially_dangerous_enemy) {
      actor->instantaneous_danger = ai->danger_broadly_facing;
    } else {
      actor->instantaneous_danger = 0.0f;
    }
  }
  float decay;
  if (actor->instantaneous_danger > actor->perceived_danger) {
    long ticks = game_seconds_to_ticks_round(0.25f);
    decay = (float)exp((double)(-0.6931472f / (float)ticks));
  } else {
    long ticks = game_seconds_to_ticks_round(1.0f);
    decay = (float)exp((double)(-0.6931472f / (float)ticks));
  }
  actor->perceived_danger = actor->perceived_danger + (actor->instantaneous_danger - actor->perceived_danger) * (1.0f - decay);
  if (actor->combat_status >= _actor_combat_status_alert)
    actor->state_mode = _actor_mode_combat;
  else if (actor->combat_status >= _actor_combat_status_idle)
    actor->state_mode = _actor_mode_alert;
  else
    actor->state_mode = _actor_mode_asleep;
}

character_vitality_properties *character_definition_vitality_properties_get(long character_definition_index)
{
  character_vitality_properties *result = 0;
  while (character_definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
    if (definition->vitality.count > 0) {
      result = (character_vitality_properties *)definition->vitality.address;
      break;
    }
    character_definition_index = definition->parent_reference.index;
  }
  return result;
}

character_morph_properties *character_definition_morph_properties_get(long character_definition_index)
{
  character_morph_properties *result = 0;

  while (character_definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, character_definition_index);
    if (definition->morph.count > 0) {
      result = (character_morph_properties *)definition->morph.address;
      break;
    }
    character_definition_index = definition->parent_reference.index;
  }
  return result;
}

character_swarm_properties *character_definition_swarm_multi_properties_get(long actor_index)
{
  character_swarm_properties *result = 0;
  short variant = _style_attitude_normal;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  style_definition *representation = (style_definition *)actor_get_task_style(actor_index);
  if (representation) {
    variant = representation->attitude;
  }
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->swarm.count > 0) {
      if (variant < definition->swarm.count) {
        result = &((character_swarm_properties *)definition->swarm.address)[variant];
      } else {
        result = (character_swarm_properties *)definition->swarm.address;
      }
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_ready_properties *character_definition_ready_multi_properties_get(long actor_index)
{
  character_ready_properties *result = 0;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  short entry_index = 0;
  style_definition *selector = (style_definition *)actor_get_task_style(actor_index);
  if (selector)
    entry_index = selector->attitude;
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->ready.count > 0) {
      if (entry_index < definition->ready.count)
        result = &((character_ready_properties *)definition->ready.address)[entry_index];
      else
        result = (character_ready_properties *)definition->ready.address;
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_combatform_properties *character_definition_combatform_multi_properties_get(long actor_index)
{
  character_combatform_properties *result = 0;
  long definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  short entry_index = 0;
  style_definition *selector = (style_definition *)actor_get_task_style(actor_index);
  if (selector)
    entry_index = selector->attitude;
  while (definition_index != -1) {
    character_definition *definition = TAG_GET('char', character_definition, definition_index);
    if (definition->combatform.count > 0) {
      if (entry_index < definition->combatform.count)
        result = &((character_combatform_properties *)definition->combatform.address)[entry_index];
      else
        result = (character_combatform_properties *)definition->combatform.address;
      break;
    }
    definition_index = definition->parent_reference.index;
  }
  return result;
}

character_charge_difficulty_limits *actor_charge_difficulty_limits_get(long actor_index)
{
  character_charge_properties *charge = character_definition_charge_multi_properties_get(actor_index);
  character_charge_difficulty_limits *result = 0;
  if (charge && charge->entry_count > 0) {
    short difficulty = tls_game_globals()->options.game_mode == _game_mode_campaign ? tls_game_globals()->options.campaign_difficulty : _campaign_difficulty_level_normal;
    if (difficulty < charge->entry_count)
      return &charge->entries[difficulty];
    result = charge->entries;
  }
  return result;
}

// @address 0xbfc00 actor_perception_properties_get
character_perception_properties *actor_perception_properties_get(int actor_index)
{
  int definition_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->character_definition_index;
  int mode = actor_get_perception_mode(actor_index);
  character_perception_properties *result = 0;
  if (definition_index != -1) {
    do {
      character_definition *definition = TAG_GET('char', character_definition, definition_index);
      if (mode < definition->perception.count)
        return &((character_perception_properties *)definition->perception.address)[mode];
      if (definition->perception.count > 0) {
        result = (character_perception_properties *)definition->perception.address;
        break;
      }
      definition_index = definition->parent_reference.index;
    } while (definition_index != -1);
  }
  return result;
}

// @address 0xbf920 ?actor_weapon_properties_get@@YAPAUcharacter_weapon_properties@@J@Z
character_weapon_properties *actor_weapon_properties_get(long actor_index)
{
    character_weapon_properties *result = 0;
    long weapon_index = actor_get_weapon(actor_index);
    if (weapon_index != -1) {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        object_datum *weapon = object_get(weapon_index);
        result = character_weapon_properties_get(actor->character_definition_index, weapon->definition_index);
    }
    return result;
}
