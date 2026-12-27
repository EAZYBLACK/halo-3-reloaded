// blamlibxbox/sound_definitions.obj: from the records 0xf8b88 0xf8c08 0xf9298 0xfa068 0xfa280 0xfa480 0xfa4f8 0x129aa8 0x1f6488 0x1f6600 0x1f66e0 0x1f6820 0x1f6888 0x1f6900 0x1f6a88
// @flags /TP /O2
#include "tag_files/tag_groups.h"
#include "sound/sound_classes.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "memory/datum_index.h"
// @address 0x109f30 ?sound_definition_find_pitch_range_by_pitch@@YAFPAUs_cache_file_sound_definition@@MF@Z
// @address 0x10a148 ?sound_definition_next_permutation@@YAFPAUs_cache_file_sound_definition@@F@Z
// @address 0x206890 ?set_discarded_permutation_index@s_cache_file_sound_pitch_range@@QAAXPAUs_cache_file_sound_definition@@F@Z
#include "game/game_globals.h"
#include "sound/sound_cache_file_definitions.h"
#include "sound/sound_definitions.h"
#include <math.h>
#include "sound/sound_cache_file_gestalt.h"
#include "sound/sound_classes_types.h"
#include "scenario/scenario.h"
#include "sound/sound_globals_reference_types.h"
#include "sound/sound_class_definitions.h"

#include "sound/sound_cache_file_gestalt_globals.h"
#include "sound/sound_definition_inline.h"

// @address 0x39814 ?sound_sample_rate_samples_per_second@@3QBJB
// @rdata 0x82039814..0x820398b4
const long sound_sample_rate_samples_per_second[] = { 22050, 44100, 32000 };
// @rdata-end
static __forceinline long entry_value(const s_cache_file_sound_pitch_range *e, unsigned char flag)
{
    if (flag)
        return e->permutation_info >> 26;
    return (e->permutation_info >> 20) & 63;
}

// @address 0x108ad0 ?sound_definition_get_silence_distance@@YAMJ@Z
// @address 0x109160 ?sound_definition_get_minimum_distance@@YAMJ@Z
static __forceinline s_cache_file_sound_definition *sound_tag_get(unsigned long group, long index)
{
    return (s_cache_file_sound_definition *)global_tag_instances[datum_index_to_absolute_index(index)].definition;
}
// @address 0x108a50 ?sound_definition_get_maximum_distance@@YAMJ@Z
float sound_definition_get_maximum_distance(long sound_definition_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_definition_index);
    const s_sound_definition_playback_parameters *playback = sound_definition_get_playback_parameters(definition);
    float result;
    if (playback->test(_sound_playback_use_class_maximum_distance_bit))
        result = sound_class_get(definition->class_index)->maximum_distance;
    else
        result = sound_definition_get_playback_parameters(definition)->maximum_distance;
    return result;
}

float sound_definition_get_silence_distance(long sound_definition_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_definition_index);
    const s_sound_definition_playback_parameters *playback = sound_definition_get_playback_parameters(definition);
    float result;
    if (playback->test(_sound_playback_use_class_silence_distance_bit))
        result = sound_class_get(definition->class_index)->inner_silence_distance;
    else
        result = sound_definition_get_playback_parameters(definition)->inner_silence_distance;
    return result;
}
float sound_definition_get_minimum_distance(long sound_definition_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_definition_index);
    const s_sound_definition_playback_parameters *playback = sound_definition_get_playback_parameters(definition);
    float result;
    if (playback->test(_sound_playback_use_class_minimum_distance_bit))
        result = sound_class_get(definition->class_index)->minimum_distance;
    else
        result = sound_definition_get_playback_parameters(definition)->minimum_distance;
    return result;
}
namespace sound_definition_detail {
static __forceinline const sound_class_definition *sound_class_get(short index)
{
    s_sound_globals_definition *reference = global_game_globals->sound_globals.count() ? global_game_globals->sound_globals.begin() : 0;
    const sound_classes *classes = (const sound_classes *)global_tag_instances[datum_index_to_absolute_index(reference->sound_classes_reference.index)].definition;
    return &classes->classes[index];
}
}

short sound_definition_find_pitch_range_by_pitch(struct s_cache_file_sound_definition * sound, float pitch, short old_range_index)
{
    short result = -1;
    long count = sound->pitch_range_count;
    unsigned char flag = g_sound_cache_file_gestalt.dont_use_optional_data;
    s_sound_cache_file_gestalt_definition *tables = g_sound_cache_file_gestalt.sound_gestalt;
    if (old_range_index != -1 && old_range_index < count) {
        s_cache_file_sound_pitch_range *e = &tables->pitch_ranges[sound->first_pitch_range_index + old_range_index];
        s_cache_file_sound_pitch_range_parameters *r = &tables->pitch_range_parameters[e->pitch_range_parameter_index];
        if (!(pitch < (float)r->runtime_bend.lower_bound) && !(pitch > (float)r->runtime_bend.upper_bound) && entry_value(e, flag) > 0)
            result = old_range_index;
    }
    if (result == -1) {
        float best = 3.4028234e+38f;
        short i = 0;
        if (count > 0) {

            short base = sound->first_pitch_range_index;
            do {
                s_cache_file_sound_pitch_range *e = &tables->pitch_ranges[i + base];
                if (entry_value(e, flag) > 0) {
                    s_cache_file_sound_pitch_range_parameters *r = &tables->pitch_range_parameters[e->pitch_range_parameter_index];
                    if (!(pitch < (float)r->runtime_bend.lower_bound) && !(pitch > (float)r->runtime_bend.upper_bound))
                    { result = i; break; }
                    float d;
                    float lo = (float)r->bend.upper_bound;
                    if (lo < pitch)
                        d = pitch - lo;
                    else
                        d = (float)r->bend.lower_bound - pitch;
                    if (d < best) { result = i; best = d; }
                }
                i++;

            } while (i < count);
        }
    }
    return result;
}

short sound_definition_next_permutation(struct s_cache_file_sound_definition * sound, short pitch_range_index)
{
    s_cache_file_sound_pitch_range *range =
        &g_sound_cache_file_gestalt.sound_gestalt->pitch_ranges[sound->first_pitch_range_index + pitch_range_index];
    if ((short)range->get_discarded_permutation_index(sound) != -1)
    {
        short permutation = range->get_discarded_permutation_index(sound);
        range->set_discarded_permutation_index(sound, -1);
        range->set_last_permutation_index(sound, permutation);
        return permutation;
    }
    int flags = ::sound_pitch_range_get_runtime_permutation_flags(
        sound, range);
    short permutation = ::sound_definition_next_permutation_deterministic(sound, pitch_range_index,
        range->get_last_permutation_index(sound), (unsigned long *)(&flags), (unsigned long *)(get_local_random_seed_address()), (bool *)(0), 0);
    ::sound_pitch_range_set_runtime_permutation_flags(
        sound, range, flags);
    range->set_last_permutation_index(sound, permutation);
    return permutation;
}

// @address 0x10a348 ?get_last_permutation_index@s_cache_file_sound_pitch_range@@QBAFPAUs_cache_file_sound_definition@@@Z
short s_cache_file_sound_pitch_range::get_last_permutation_index(s_cache_file_sound_definition *owning_sound) const
{
    bool deterministic = sound_definition_detail::sound_class_get(owning_sound->class_index)->is_deterministic();
    long result;
    if (!deterministic)
        result = internal_runtime_last_permutation_index;
    else
        result = -1;
    return (short)result;
}

static __forceinline s_cache_file_sound_pitch_range *sound_definitions_get_pitch_range(s_cache_file_sound_definition *definition, long index)
{
    return &g_sound_cache_file_gestalt.sound_gestalt->pitch_ranges[definition->first_pitch_range_index + index];
}
static __forceinline long sound_definitions_get_permutation_count(const s_cache_file_sound_pitch_range *range)
{
    return g_sound_cache_file_gestalt.dont_use_optional_data ? range->uncompressed_permutation_count : range->permutation_count;
}
static __forceinline s_cache_file_sound_permutation *sound_definitions_get_permutation(s_cache_file_sound_pitch_range *range, long index)
{
    return &g_sound_cache_file_gestalt.sound_gestalt->permutations[range->first_permutation_index + index];
}

// @address 0x139a18 ?set_last_permutation_index@s_cache_file_sound_pitch_range@@QAAXPAUs_cache_file_sound_definition@@F@Z
void s_cache_file_sound_pitch_range::set_last_permutation_index(s_cache_file_sound_definition *owning_sound, short new_last_permutation_index)

{
  unsigned char flag;

  // match: preserve the original volatile reads and their memory access order.
  flag = ((const sound_classes *)global_tag_instances[
      // match: 0x139a18: volatile tag-reference read preserves access order.
      DATUM_INDEX_TO_ABSOLUTE_INDEX(((const volatile s_sound_globals_definition *)(
          global_game_globals->sound_globals.count() ? global_game_globals->sound_globals.begin() : 0))->sound_classes_reference.index)].definition)
      ->classes[owning_sound->class_index].external_flags >> _sound_class_deterministic_bit & 1;
  if (flag != 0) {
    return;
  }
  internal_runtime_last_permutation_index = new_last_permutation_index;
  return;
}

static __forceinline s_sound_encoded_dialogue_section *sound_definitions_get_encoded_dialogue(long sound_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_index);
    return TAG_BLOCK_GET_ELEMENT(
        &g_sound_cache_file_gestalt.sound_gestalt->extra_infos[definition->extra_info_index].encoded_dialogue_section, 0,
        s_sound_encoded_dialogue_section);
}
static __forceinline const s_sound_permutation_dialogue_info *sound_definitions_get_dialogue_info(long sound_index, long index)
{
    s_sound_encoded_dialogue_section *section = sound_definitions_get_encoded_dialogue(sound_index);
    return &section->permutation_dialogue_info[index];
}
static __forceinline const unsigned char *sound_definitions_get_mouth_aperture(long sound_index, const s_sound_permutation_dialogue_info *info, short index)
{
    s_sound_encoded_dialogue_section *section = sound_definitions_get_encoded_dialogue(sound_index);
    return &((const unsigned char *)section->encoded_data.address)[info->mouth_data_offset + index];
}
static __forceinline float sound_definitions_pitch_from_cents(float cents)
{
    return (float)exp((double)(cents * 0.0005776227f));
}
// @address 0x2064f8 ?sound_pitch_range_get_default_sample_time@@YAMPAUs_cache_file_sound_definition@@PAUs_cache_file_sound_pitch_range@@K@Z
static __forceinline const s_sound_cache_file_gestalt_definition *sound_definitions_gestalt_get()
{
    return (const s_sound_cache_file_gestalt_definition *)g_sound_cache_file_gestalt.sound_gestalt;
}
float sound_pitch_range_get_default_sample_time(s_cache_file_sound_definition *sound, s_cache_file_sound_pitch_range *range, unsigned long uncompressed_sample_count)
{
    const s_sound_definition_playback_parameters *playback = &sound_definitions_gestalt_get()->playback_parameters[sound->playback_index];
    const s_sound_definition_scale_modifiers *scale = &sound_definitions_gestalt_get()->scale_parameters[sound->scale_index];
    long natural_pitch = (short)sound_definitions_gestalt_get()->pitch_range_parameters[range->pitch_range_parameter_index].natural_pitch;
    short playback_pitch = (short)playback->pitch_lower <= (short)playback->pitch_upper ? (short)playback->pitch_lower : (short)playback->pitch_upper;
    short scale_pitch = (short)scale->pitch_bounds.lower_bound <= (short)scale->pitch_bounds.upper_bound ? (short)scale->pitch_bounds.lower_bound : (short)scale->pitch_bounds.upper_bound;
    float minimum_pitch = sound_definitions_pitch_from_cents((float)(playback_pitch + scale_pitch));
    float natural_pitch_scale = sound_definitions_pitch_from_cents((float)natural_pitch);
    return ((float)uncompressed_sample_count * natural_pitch_scale * 1000.0f) /
        ((float)sound_sample_rate_samples_per_second[sound_definitions_gestalt_get()->codecs[sound->codec_index].sample_rate] * minimum_pitch);
}

// @address 0x206670 ?sound_definition_get_permutation_play_time@@YAMJJJ@Z
float sound_definition_get_permutation_play_time(long sound_index, long pitch_range_index, long permutation_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_index);
    s_cache_file_sound_pitch_range *range = sound_definitions_get_pitch_range(definition, pitch_range_index);
    s_cache_file_sound_permutation *permutation = sound_definitions_get_permutation(range, permutation_index);
    float sample_time = sound_pitch_range_get_default_sample_time(definition, range, permutation->uncompressed_sample_count);
    long natural_pitch = (short)sound_definitions_gestalt_get()->pitch_range_parameters[range->pitch_range_parameter_index].natural_pitch;
    return sample_time * (float)exp((double)((float)natural_pitch * -0.0005776227f));
}

// @address 0x206750 ?sound_permutation_get_real_mouth_aperture@@YAMJFFF@Z
float sound_permutation_get_real_mouth_aperture(long sound_definition_index, short pitch_range_index, short permutation_index, short estimated_tick_index)
{
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_definition_index);
    s_cache_file_sound_pitch_range *pitch_range = sound_definitions_get_pitch_range(definition, pitch_range_index);
    if (permutation_index >= 0 && permutation_index < sound_definitions_get_permutation_count(pitch_range))
    {
        s_cache_file_sound_permutation *permutation = sound_definitions_get_permutation(pitch_range, permutation_index);
        const s_sound_permutation_dialogue_info *dialogue_info = sound_definitions_get_dialogue_info(sound_definition_index, permutation->permutation_info_index);
        if (dialogue_info->mouth_data_size > 0)
        {
            estimated_tick_index = (short)((estimated_tick_index > 0 ? estimated_tick_index : 0) < dialogue_info->mouth_data_size - 1
                    ? (estimated_tick_index > 0 ? estimated_tick_index : 0)
                    : dialogue_info->mouth_data_size - 1);
            return (float)*sound_definitions_get_mouth_aperture(sound_definition_index, dialogue_info, estimated_tick_index) * (1.0f / 255.0f);
        }
    }
    return 0.0f;
}

void s_cache_file_sound_pitch_range::set_discarded_permutation_index(s_cache_file_sound_definition *owning_sound,short new_discarded_permutation_index)

{
  s_sound_globals_definition *globals_reference;
  unsigned char flag;
  
  if (global_game_globals->sound_globals.count()) {
    globals_reference = global_game_globals->sound_globals.begin();
  }
  else {
    globals_reference = 0;
  }
  // match: preserve the original volatile reads and their memory access order.
  // match: 0x206890: volatile class flags read preserves access order.
  flag = ((const volatile sound_classes *)global_tag_instances[
      // match: 0x206890: volatile tag-reference read preserves access order.
      ((const volatile s_sound_globals_definition *)globals_reference)->sound_classes_reference.index & 0xffffU].definition)
      ->classes[((const s_cache_file_sound_definition *)owning_sound)->class_index].external_flags >> _sound_class_deterministic_bit & 1;
  if (flag != 0) {
    return;
  }
  internal_runtime_discarded_permutation_index = new_discarded_permutation_index;
  return;
}

// @address 0x2068f8 ?get_discarded_permutation_index@s_cache_file_sound_pitch_range@@QBAFPAUs_cache_file_sound_definition@@@Z
short s_cache_file_sound_pitch_range::get_discarded_permutation_index(s_cache_file_sound_definition *owning_sound) const
{
    bool deterministic = sound_definition_detail::sound_class_get(owning_sound->class_index)->is_deterministic();
    long result;
    if (!deterministic)
        result = internal_runtime_discarded_permutation_index;
    else
        result = -1;
    return (short)result;
}

// @address 0x206970 ?get_first_deterministic_flag_index@s_cache_file_sound_pitch_range@@QBAJPAUs_cache_file_sound_definition@@@Z
long s_cache_file_sound_pitch_range::get_first_deterministic_flag_index(s_cache_file_sound_definition *owning_sound) const

{
  s_sound_globals_definition *sound_globals_entry;
  unsigned short flags;
  unsigned char b;
  
  if (global_game_globals->sound_globals.count()) {
    sound_globals_entry = global_game_globals->sound_globals.begin();
  }
  else {
    sound_globals_entry = 0;
  }
  // match: 0x206970: preserve the original volatile tag-reference read.
  flags = ((const sound_classes *)global_tag_instances[
      // match: 0x206970: volatile tag-reference read preserves access order.
      DATUM_INDEX_TO_ABSOLUTE_INDEX(((const volatile s_sound_globals_definition *)sound_globals_entry)->sound_classes_reference.index)].definition)
      ->classes[owning_sound->class_index].external_flags;
  b = (flags >> _sound_class_deterministic_bit) & 1;
  if (b && (internal_first_flag_index != 0xffff)) {
    return (unsigned int)internal_first_flag_index;
  }
  return 0xffffffffffffffff;
}

// @address 0x2071d8 sound_definition_get_permutation_play_time_for_language
extern "C" {
float sound_definition_get_permutation_play_time_for_language(long sound_index, long pitch_range_index, long permutation_index, long block_index)
{
    const s_sound_language_info *block = &g_sound_cache_file_gestalt.sound_gestalt->language_durations[block_index];
    s_cache_file_sound_definition *definition = sound_tag_get('snd!', sound_index);
    long sample_offset = block->pitch_ranges_info[definition->first_language_duration_pitch_range_index + pitch_range_index].first_permutation_language_index;
    unsigned short sample_count = block->permutations_info[sample_offset + permutation_index];
    s_cache_file_sound_pitch_range *range = sound_definitions_get_pitch_range(definition, pitch_range_index);
    long natural_pitch = (short)sound_definitions_gestalt_get()->pitch_range_parameters[range->pitch_range_parameter_index].natural_pitch;
    float sample_time = (float)sample_count * (1.0f / 30.0f);
    float pitch = (float)exp((double)((float)natural_pitch * -0.0005776227f));
    return pitch * sample_time * 1000.0f;
}
}

extern "C" {
// @address 0x10a3c0 ?sound_definition_next_permutation_deterministic@@YAFPAUs_cache_file_sound_definition@@FFPAK1PA_N_N@Z

}
// PowerPC slw gives 0 for a shift count of 32..63; x86 shl takes the count mod 32, so 1 << 32 is 1 there. A pitch
// range has up to 63 permutations and its played flags are one 32-bit word: with 32 permutations "every permutation
// played" ((1 << 32) - 1, all ones on the Xbox) became 0 and the flags reset on every pick (GAME-CHANGES F111).
#if defined(__clang__)
#define SOUND_PERMUTATION_BIT(n) ((unsigned long)(n) < 32 ? 1UL << (n) : 0UL)
#else
#define SOUND_PERMUTATION_BIT(n) (1UL << (n))
#endif
short sound_definition_next_permutation_deterministic(struct s_cache_file_sound_definition *definition, short pitch_range_index,
    short last_permutation_index, unsigned long *permutation_flags, unsigned long *seed, bool *exhausted, bool invert_skip)
{
    s_cache_file_sound_pitch_range *range = sound_definitions_get_pitch_range(definition, pitch_range_index);
    int packed = g_sound_cache_file_gestalt.dont_use_optional_data;
    s_sound_cache_file_gestalt_definition *gestalt = g_sound_cache_file_gestalt.sound_gestalt;
    long count = (((unsigned int)packed) ? (range->permutation_info >> 26) : ((range->permutation_info >> 20) & 63));
    long maximum_attempts;
    long attempts;
    short permutation_index;
    if (exhausted) *exhausted = 0;
    maximum_attempts = count * 2;
    attempts = 0;
    float half = 0.5f;
    float one = 1.0f;
    float scale = 1.5259022e-05f;
    for (;;) {
        long reset_count;
        unsigned char multiple;
        float skip_fraction;
        permutation_index = random_range(seed, 0, (short)count);
        reset_count = (((unsigned int)packed) ? (range->permutation_info >> 26) : ((range->permutation_info >> 20) & 63));
        if (((SOUND_PERMUTATION_BIT(reset_count) - 1) & ~*((int *)permutation_flags)) == 0) {
            *((int *)permutation_flags) = 0;
            multiple = reset_count > 1;
            if (multiple && last_permutation_index != -1)
                *((int *)permutation_flags) = SOUND_PERMUTATION_BIT(last_permutation_index);
            last_permutation_index = -1;
        }
        if ((*((int *)permutation_flags) & SOUND_PERMUTATION_BIT((short)permutation_index)) == 0) {
            *((int *)permutation_flags) |= SOUND_PERMUTATION_BIT((short)permutation_index);
            if (exhausted && ((SOUND_PERMUTATION_BIT(count) - 1) & ~*((int *)permutation_flags)) == 0)
                *exhausted = 1;
            skip_fraction =
                (float)gestalt->permutations[((long)(range->permutation_info << 12) >> 12) + (short)permutation_index]
                    .encoded_skip_fraction *
                scale;
            if (invert_skip && !(skip_fraction < half))
                skip_fraction = one - skip_fraction;
            {
                unsigned long random = random_seed_next(seed);
                if (skip_fraction <= (float)(random >> 16) * scale) break;
            }
            ++attempts;
            if (attempts == maximum_attempts) break;
        }
    }
    return permutation_index;
}
