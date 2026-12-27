#ifndef SOUND_SOUND_CLASSES_TYPES_H
#define SOUND_SOUND_CLASSES_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"

struct sound_class_definition;

struct sound_classes { long count; TAG_POINTER(sound_class_definition) classes; };

#include "sound/game_sound_definitions.h"

// bits of sound_class_datum::flags
enum
{
    _sound_class_disable_ducker_bit = 0
};

// values of sound_class_datum::ui_suppression_state
enum
{
    _sound_class_ui_suppression_state_normal = 0,
    _sound_class_ui_suppression_state_guide,
    _sound_class_ui_suppression_state_start_menu,
    k_sound_class_ui_suppression_state_count
};

struct sound_class_datum
{
    real_decibel desired_gain_db[5];
    real_decibel gain_db[5];
    float seconds[5];
    unsigned short flags;
    long ui_suppression_state;
};

typedef char sound_class_flags_offset[(offsetof(sound_class_datum, flags) == 0x3c) ? 1 : -1];
typedef char sound_class_ui_suppression_state_offset[(offsetof(sound_class_datum, ui_suppression_state) == 0x40) ? 1 : -1];
typedef char sound_class_datum_size[(sizeof(sound_class_datum) == 0x44) ? 1 : -1];

#include "sound/sound_class_tls.h"

// values of s_cache_file_sound_definition::class_index
enum e_sound_class
{
    _sound_class_projectile_impact = 0,
    _sound_class_projectile_detonation,
    _sound_class_projectile_flyby,
    _sound_class_projectile_detonation_lod,
    _sound_class_weapon_fire,
    _sound_class_weapon_ready,
    _sound_class_weapon_reload,
    _sound_class_weapon_empty,
    _sound_class_weapon_charge,
    _sound_class_weapon_overheat,
    _sound_class_weapon_idle,
    _sound_class_weapon_melee,
    _sound_class_weapon_animation,
    _sound_class_object_impacts,
    _sound_class_particle_impacts,
    _sound_class_weapon_fire_lod,
    _sound_class_effect_unused2,
    _sound_class_effect_unused3,
    _sound_class_footstep,
    _sound_class_unit_dialog,
    _sound_class_unit_animation,
    _sound_class_unit_unused1,
    _sound_class_vehicle_impact,
    _sound_class_vehicle_engine,
    _sound_class_vehicle_animation,
    _sound_class_vehicle_engine_lod,
    _sound_class_device_door,
    _sound_class_device_unused0,
    _sound_class_device_machinery,
    _sound_class_device_stationary,
    _sound_class_device_unused2,
    _sound_class_device_unused3,
    _sound_class_music,
    _sound_class_ambient_nature,
    _sound_class_ambient_machinery,
    _sound_class_ambient_stationary,
    _sound_class_huge_ass,
    _sound_class_object_looping,
    _sound_class_cinematic_music,
    _sound_class_player_unused,
    _sound_class_player_unused0,
    _sound_class_ambient_flock,
    _sound_class_no_pad,
    _sound_class_no_pad_stationary,
    _sound_class_scripted_unused,
    _sound_class_scripted_cortana_mission,
    _sound_class_scripted_cortana_gravemind_channel,
    _sound_class_scripted_mission_dialog,
    _sound_class_scripted_cinematic_dialog,
    _sound_class_scripted_cinematic_foley,
    _sound_class_game_event,
    _sound_class_ui,
    _sound_class_test,
    _sound_class_multilingual_test,
    NUMBER_OF_SOUND_CLASSES
};
extern "C" {
extern bool sound_class_data_valid;
extern const float k_sound_class_minimum_fade_time;
}
static __forceinline sound_class_datum *sound_class_data()
{
    return g_sound_class_data;
}
static __forceinline bool sound_class_data_is_valid()
{
    return g_sound_class_data != 0;
}
static __forceinline void sound_class_data_set(void *data)
{
    g_sound_class_data = (sound_class_datum *)data;
}
static __forceinline bool sound_classes_initialized()
{
    return sound_class_data_valid;
}
static __forceinline void sound_classes_set_initialized(bool initialized)
{
    sound_class_data_valid = initialized;
}

#endif // SOUND_SOUND_CLASSES_TYPES_H
