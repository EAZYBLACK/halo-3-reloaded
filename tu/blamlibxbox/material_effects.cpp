// blamlibxbox/material_effects.obj: from the records 0xf64d0 0xf6900 0x25e2d8 0x25e3b0 0x25e4c0
// @flags /TP /O2 /Oc
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "game/game_globals.h"
#include "game/materials.h"
#include "cseries/cseries.h"
// @address 0x26f790 ?material_effect_find_material_internal@@YAPAUs_material_effect_material@@PBUs_material_effect@@W4e_material_effect_search@@Vc_global_material_type@@@Z
// @address 0x26f868 material_effect_resolve_effect_type
// @address 0x1067c8 ?material_effect_find_material@@YAPAUs_material_effect_material@@JW4e_effect_type@@W4e_material_effect_search@@Vc_global_material_type@@@Z

#include "effects/material_effects_definition_types.h"
#include "effects/material_effect_search_types.h"
#include "effects/material_effect_types.h"
#include "effects/material_effects.h"
#include "game/materials_definitions.h"
#include "camera/observer_proximity.h"
#include "scenario/scenario.h"

#include "tag_files/tag_groups.h"

static __forceinline long material_effects_fallback_effect_type(long effect_type)
{
    long fallback_type = NONE;
    switch (effect_type)
    {
    case _material_effect_fizzle:
        fallback_type = _material_effect_impact;
        break;
    case _material_effect_overpenetrate:
        fallback_type = _material_effect_impact;
        break;
    case _material_effect_bounce:
        fallback_type = _material_effect_fizzle;
        break;
    case _material_effect_ricochet:
        fallback_type = _material_effect_bounce;
        break;
    case _material_effect_grinding:
        fallback_type = _material_effect_rolling;
        break;
    case _material_effect_biped_jump_land_hard:
        fallback_type = _material_effect_biped_jump_land;
        break;
    }
    return fallback_type;
}
static __forceinline bool material_effects_type_has_effects(long material_effects_index, e_material_effect_search search, long effect_type)
{
    bool result = false;
    s_material_effects_definition *definition = TAG_GET('foot', s_material_effects_definition, material_effects_index);
    if (effect_type < definition->effects.count)
    {
        s_material_effect *material_effect = TAG_BLOCK_GET_ELEMENT(
            &definition->effects, effect_type, s_material_effect);
        if (search == _material_effect_search_sounds)
        {
            if (material_effect->sounds.count > 0)
                result = true;
        }
        else
        {
            if (material_effect->effects.count > 0)
                result = true;
        }
    }
    return result;
}

s_material_effect_material *material_effect_find_material_internal(
    const s_material_effect *effect, e_material_effect_search search_type, c_global_material_type surface_material_type)
{
    bool search_first = (_material_effect_search_sounds == search_type);
    s_material_effect_material *result = NULL;
    long count = search_first ? effect->sounds.count : effect->effects.count;
    c_global_material_type current_material_type = surface_material_type;
    while (!result && current_material_type.get_material(global_game_globals))
    {
        s_global_material_definition *global_material = current_material_type.get_material(global_game_globals);
        for (long material_index = 0; material_index < count; material_index++)
        {
            s_material_effect_material *material;
            if (search_first)
                material = TAG_BLOCK_GET_ELEMENT(&effect->sounds, material_index, s_material_effect_material);
            else
                material = TAG_BLOCK_GET_ELEMENT(&effect->effects, material_index, s_material_effect_material);
            if (material->runtime_material_type == current_material_type)
            {
                result = material;
                break;
            }
        }
        current_material_type = global_material->parent_type;
    }
    return result;
}

long material_effect_resolve_effect_type(long effects_definition_index, e_material_effect_search search_type, long effect_type)
{
    long result = NONE;
    for (long type = effect_type; type != NONE; type = material_effects_fallback_effect_type(type))
    {
        if (material_effects_type_has_effects(effects_definition_index, search_type, type))
        {
            result = type;
            break;
        }
    }
    return result;
}

s_material_effect_material *material_effect_find_material(
    long effects_definition_index, e_effect_type generic_effect_type, e_material_effect_search search_type, c_global_material_type surface_material_type)
{
 s_material_effects_definition *definition=TAG_GET('foot', s_material_effects_definition, effects_definition_index);
 long resolved_effect_type=material_effect_resolve_effect_type(effects_definition_index,search_type,generic_effect_type);
 s_material_effect_material *result=NULL;
 if(resolved_effect_type!=NONE) {
  s_material_effect *effect=TAG_BLOCK_GET_ELEMENT(&definition->effects,resolved_effect_type,s_material_effect);
  result=material_effect_find_material_internal(effect,search_type,surface_material_type);
 }
 return result;
}

// @address 0x26f978 ?global_material_material_effect_find_material_recursive@@YAPAUs_material_effect_material@@Vc_global_material_type@@W4e_effect_type@@W4e_material_effect_search@@0@Z
s_material_effect_material *global_material_material_effect_find_material_recursive(c_global_material_type object_material_type,
    e_effect_type effect_type, e_material_effect_search search_type, c_global_material_type surface_material_type)
{
    c_global_material_type current_material_type = object_material_type;
    s_material_effect_material *result = NULL;
    while (!result && current_material_type.get_material(global_game_globals))
    {
        s_global_material_definition *material = current_material_type.get_material(global_game_globals);
        if (material->material_effects.index != NONE)
            result = material_effect_find_material(material->material_effects.index, effect_type, search_type, surface_material_type);
        current_material_type = material->parent_type;
    }
    return result;
}


static __forceinline bool material_effects_effect_type_is_looping(e_effect_type effect_type)
{
    bool result = false;
    switch (effect_type)
    {
    case _material_effect_grinding:
    case _material_effect_rolling:
        result = true;
        break;
    }
    return result;
}

// tmp/probe (material audio): HALO3_AUDIO_TRACE=1 logs every material effect lookup ("game: mfx") and dumps the
// globals material table once ("game: matg").
extern "C" int port_audio_trace_enabled(void);
extern "C" unsigned port_audio_trace_time_ms(void);
extern "C" void port_audio_log(const char *text);
static int probe_mfx_enabled()
{
    static int enabled = -1;
    if (enabled < 0) {
        enabled = port_audio_trace_enabled();
        if (enabled) {
            for (long i = 0; i < global_game_globals->global_materials.count(); i++) {
                s_global_material_definition *m = TAG_BLOCK_GET_ELEMENT(&global_game_globals->global_materials, i, s_global_material_definition);
                char text[600];
                long n = 0;
                n += strlen(csnzprintf(text, sizeof(text), "game: matg %ld id=%08lx parent=%d flags=%x foot=%d snd=", i,
                    (unsigned long)m->material_name, (int)m->parent_type.m_index, (unsigned)m->flags, (int)(m->material_effects.index & 0xffff)));
                for (long s = 0; s < 17; s++)
                    n += strlen(csnzprintf(text + n, sizeof(text) - n, "%d%s", m->sounds[s].index == NONE ? -1 : (int)(m->sounds[s].index & 0xffff), s < 16 ? "," : ""));
                csnzprintf(text + n, sizeof(text) - n, " inherit=%lx\n", (unsigned long)m->sweetener_inheritance_flags);
                port_audio_log(text);
            }
        }
    }
    return enabled;
}
static void probe_mfx_trace(bool skip, const real_point3d *point, long foot, c_global_material_type material_type,
    c_global_material_type target, bool underwater, long effect_type, long sweetener_size, const long *out,
    const s_material_effect_material *em, const s_material_effect_material *sm)
{
    if (!probe_mfx_enabled())
        return;
    char text[400];
    csnzprintf(text, sizeof(text),
        "game: mfx %u type=%ld sw=%ld foot=%d mat=%d target=%d uw=%d skip=%d pos=%.2f/%.2f/%.2f em=%d/%d sm=%d/%d out=%d,%d,%d,%d,%d,%d,%d\n",
        port_audio_trace_time_ms(), effect_type, sweetener_size, foot == NONE ? -1 : (int)(foot & 0xffff), (int)material_type.m_index,
        (int)target.m_index, (int)underwater, (int)skip, point->x, point->y, point->z,
        em ? (int)em->runtime_material_type.m_index : -9, em ? (int)em->sweetener_mode : -9,
        sm ? (int)sm->runtime_material_type.m_index : -9, sm ? (int)sm->sweetener_mode : -9,
        (int)(out[0] == NONE ? -1 : out[0] & 0xffff), (int)(out[1] == NONE ? -1 : out[1] & 0xffff), (int)(out[2] == NONE ? -1 : out[2] & 0xffff),
        (int)(out[3] == NONE ? -1 : out[3] & 0xffff), (int)(out[4] == NONE ? -1 : out[4] & 0xffff), (int)(out[5] == NONE ? -1 : out[5] & 0xffff),
        (int)(out[6] == NONE ? -1 : out[6] & 0xffff));
    port_audio_log(text);
}

// @address 0x106398 ?material_effect_find_effects@@YAX_NPBTreal_point3d@@JVc_global_material_type@@20W4e_effect_type@@W4e_sweetener_size@@PAJ@Z
void material_effect_find_effects(bool suppress_visibility_check, const real_point3d *point, long material_effects_definition_index,
    c_global_material_type object_material_type, c_global_material_type surface_material_type, bool calculate_underwater_material_proxy, e_effect_type effect_type,
    e_sweetener_size sweetener_size, long *out_result)
{
    e_effect_type resolved_effect_type;
    if (effect_type == _material_effect_grinding)
        resolved_effect_type = _material_effect_rolling;
    else
        resolved_effect_type = effect_type;
    for (long i = 0; i < 7; i++)
        out_result[i] = NONE;
    if (!suppress_visibility_check)
    {
        float radius = 10.0f;
        switch (effect_type)
        {
        case _material_effect_collision_large:
            radius = 40.0f;
            break;
        case _material_effect_grinding:
        case _material_effect_rolling:
            radius = 15.0f;
            break;
        case _material_effect_impact:
        case _material_effect_overpenetrate:
            radius = 70.0f;
            break;
        case _material_effect_collision_medium:
        case _material_effect_fizzle:
        case _material_effect_attach:
        case _material_effect_bounce:
        case _material_effect_ricochet:
        case _material_effect_collision_damage:
        case _material_effect_melee_impact:
            radius = 20.0f;
            break;
        case _material_effect_biped_walk:
        case _material_effect_biped_run:
        case _material_effect_biped_sliding:
        case _material_effect_biped_shuffle:
        case _material_effect_biped_jump:
        case _material_effect_biped_jump_land:
        case _material_effect_biped_sprint:
        case _material_effect_biped_bodyfall:
        case _material_effect_biped_jump_land_hard:
        case _material_effect_biped_unused_2:
        case _material_effect_collision_small:
            radius = 10.0f;
        }
        if (!active_user_close_to_point_not_deterministic(point, radius, _dont_adjust_for_fov_scale))
            return;
    }
    s_material_effect_material *sound_material = NULL;
    s_material_effect_material *effect_material = NULL;
    if (calculate_underwater_material_proxy)
        surface_material_type = global_material_resolve_underwater_material_proxy(surface_material_type, point);
    s_global_material_definition *material_definition = surface_material_type.get_material(global_game_globals);
    if (material_effects_definition_index != NONE)
    {
        sound_material = material_effect_find_material(material_effects_definition_index, resolved_effect_type, _material_effect_search_sounds, surface_material_type);
        effect_material = material_effect_find_material(material_effects_definition_index, effect_type, _material_effect_search_effects, surface_material_type);
    }
    if (!sound_material)
        sound_material = global_material_material_effect_find_material_recursive(
            object_material_type, resolved_effect_type, _material_effect_search_sounds, surface_material_type);
    if (!effect_material)
        effect_material = global_material_material_effect_find_material_recursive(
            object_material_type, effect_type, _material_effect_search_effects, surface_material_type);
    if (sound_material)
    {
        if (sound_material->sweetener_mode == _sweetener_mode_enabled && sweetener_size != NONE)
        {
            if (material_effects_effect_type_is_looping(effect_type))
            {
                switch (effect_type)
                {
                case _material_effect_grinding:
                case _material_effect_rolling:
                    out_result[1] = material_definition->rolling_sound.index;
                    break;
                }
            }
            else
                out_result[1] = material_definition->effect_sounds[sweetener_size].index;
        }
        long sound_index = sound_material->tag.index;
        long secondary_sound_index = sound_material->secondary_tag.index;
        out_result[2] = secondary_sound_index;
        out_result[0] = sound_index;
    }
    if (effect_material)
    {
        if (effect_material->sweetener_mode == _sweetener_mode_enabled && sweetener_size != NONE)
        {
            if (material_effects_effect_type_is_looping(effect_type))
            {
                switch (effect_type)
                {
                case _material_effect_grinding:
                    out_result[4] = material_definition->grinding_effect.index;
                    break;
                case _material_effect_rolling:
                    out_result[4] = material_definition->rolling_effect.index;
                    break;
                }
            }
            else
                out_result[4] = material_definition->sweetener_effect[sweetener_size].index;
        }
        long effect_index = effect_material->tag.index;
        long secondary_effect_index = effect_material->secondary_tag.index;
        out_result[5] = secondary_effect_index;
        out_result[3] = effect_index;
    }
    if (material_definition && sweetener_size != NONE)
        out_result[6] = material_definition->water_ripple[sweetener_size].index;
    probe_mfx_trace(suppress_visibility_check, point, material_effects_definition_index, object_material_type, surface_material_type, calculate_underwater_material_proxy,
        (long)effect_type, (long)sweetener_size, out_result, sound_material, effect_material);
}
