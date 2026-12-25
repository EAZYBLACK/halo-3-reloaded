#ifndef ANIMATIONS_ANIMATION_CODEC_TYPES_H
#define ANIMATIONS_ANIMATION_CODEC_TYPES_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "math/real_math_types.h"

struct s_animation_codec_header
{
    unsigned char compression_type;
    signed char total_rotated_nodes;
    signed char total_translated_nodes;
    signed char total_scaled_nodes;
    real error_value;
    real compression_rate;
};

// The codecs store signed byte offsets relative to the start of the header.
template<typename t_sample>
struct s_animation_codec_data_offset
{
    int32 byte_offset;

    __forceinline const t_sample *get(const void *header) const
    {
        const void *data = static_cast<const char *>(header) + byte_offset;
        return static_cast<const t_sample *>(data);
    }

    __forceinline const t_sample *get(const void *header, long channel_byte_offset) const
    {
        const void *data = static_cast<const char *>(header) + (channel_byte_offset + byte_offset);
        return static_cast<const t_sample *>(data);
    }
};

struct s_fullframe_codec_header : s_animation_codec_header
{
    s_animation_codec_data_offset<real_point3d> translation_offset;
    s_animation_codec_data_offset<real> scale_offset;
    long rotation_stride;
    long translation_stride;
    long scale_stride;
    __int64 rotations[1];               /* rotation_stride bytes per node */
};

struct s_keyframe_codec_header : s_animation_codec_header
{
    long translation_channels_offset;
    long scale_channels_offset;
    long rotation_key_time_offset;
    long translation_key_time_offset;
    long scale_key_time_offset;
    long rotation_key_payload_offset;
    long translation_key_payload_offset;
    long scale_key_payload_offset;
    unsigned char rotation_channels_padding[4]; /* filler so the inline channel array starts at 0x30; no codec reader uses these bytes */
    unsigned long rotation_channels[1];
};

struct s_static_codec_header : s_animation_codec_header
{
    s_animation_codec_data_offset<real_point3d> translation_offset;
    s_animation_codec_data_offset<real> scale_offset;
};

struct flags256;
struct c_node_component_flags;
typedef void animation_codec_decompress_all_function(const s_animation_codec_header *header, long node_count,
    unsigned long frame0, unsigned long frame1, real w0, real w1, bool root_only,
    const c_node_component_flags *animated, const flags256 *requested,
    c_node_component_flags *flags, real_orientation *orientations);
typedef animation_codec_decompress_all_function *animation_codec_decompress_all_proc;
typedef void (*animation_codec_decompress_translation_proc)(const s_animation_codec_header *header, long node,
    unsigned long frame0, unsigned long frame1, real w0, real w1, real_orientation *orientation);

class c_model_animation_graph;
class c_model_animation;

typedef bool (*animation_codec_compress_proc)(unsigned char codec_type, const c_model_animation_graph *graph,
    c_model_animation *animation, void *data);
typedef void (*animation_codec_byteswap_proc)(s_animation_codec_header *header, long node_count, bool byteswap);

class c_codec_description
{
public:
    const char *name;
    long type;
    long time_value;
    animation_codec_decompress_translation_proc decompress_rotation;
    animation_codec_decompress_translation_proc decompress_translation;
    animation_codec_decompress_translation_proc decompress_scale;
    animation_codec_decompress_translation_proc fast_decompress_rotation;
    animation_codec_decompress_translation_proc fast_decompress_translation;
    animation_codec_decompress_translation_proc fast_decompress_scale;
    animation_codec_decompress_all_proc runtime_whole_frame_orientation_solver;
    animation_codec_decompress_all_proc runtime_sub_frame_orientation_solver;
    animation_codec_compress_proc compressor;
    animation_codec_byteswap_proc byteswapper;
};

typedef char animation_codec_header_size[(sizeof(s_animation_codec_header) == 12) ? 1 : -1];
typedef char animation_codec_compression_rate_offset[(offsetof(s_animation_codec_header, compression_rate) == 8) ? 1 : -1];
typedef char static_codec_translation_offset[(offsetof(s_static_codec_header, translation_offset) == 0xc) ? 1 : -1];
typedef char static_codec_scale_offset[(offsetof(s_static_codec_header, scale_offset) == 0x10) ? 1 : -1];
typedef char static_codec_header_size[(sizeof(s_static_codec_header) == 0x14) ? 1 : -1];
typedef char fullframe_codec_translation_offset[(offsetof(s_fullframe_codec_header, translation_offset) == 0xc) ? 1 : -1];
typedef char fullframe_codec_scale_offset[(offsetof(s_fullframe_codec_header, scale_offset) == 0x10) ? 1 : -1];
typedef char fullframe_codec_rotation_offset[(offsetof(s_fullframe_codec_header, rotations) == 0x20) ? 1 : -1];
typedef char keyframe_codec_channel_offset[(offsetof(s_keyframe_codec_header, rotation_channels) == 0x30) ? 1 : -1];
typedef char animation_codec_definition_size[(sizeof(void *) != 4 || sizeof(c_codec_description) == 52) ? 1 : -1];

extern c_codec_description g_codec_descriptions[];

#endif // ANIMATIONS_ANIMATION_CODEC_TYPES_H
