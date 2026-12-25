#ifndef RENDER_RENDER_OBJECT_GLOBALS_TYPES_H
#define RENDER_RENDER_OBJECT_GLOBALS_TYPES_H

#include <stddef.h>
struct render_lighting;
struct s_render_object_info;
struct s_shield_impact_parameters;
struct s_shader_extern_info;

struct s_mesh_part_counter {
  unsigned long upper : 16;
  unsigned long count : 15;
  unsigned long flag : 1;
};

struct s_object_render_context {              // 0x10 bytes
  s_mesh_part_counter mesh_parts;
  union {
    long lod_transparency;
    struct {
      unsigned char model_alpha;
      // PC port: byte 1 receives 0xFF / LOD fade values from lod_transparency_word; bool triggers Clang !range !{0, 2} UB.
      unsigned char instance_alpha;
    };
  };
  const render_lighting *lighting;
  const s_shader_extern_info *shader_extern_info;
};

struct s_context_mesh_part {
  long flags;
  s_render_object_info *info;
  unsigned long *subpart_bitvector;
  unsigned short part_index;
  unsigned short mesh_index;
  unsigned short region_index;
  long render_method_template_index;
  const s_shield_impact_parameters *shield_impact_parameters;
};

struct s_render_object_globals {
#ifdef HALO3_64BIT
  s_object_render_context object_render_contexts[2048];
  long object_render_context_count;
  s_context_mesh_part context_mesh_parts[16384];
#else
  s_object_render_context object_render_contexts[1024];
  long object_render_context_count;
  s_context_mesh_part context_mesh_parts[8192];
#endif
  long total_context_mesh_part_count;
  bool currently_adding_to_context;
  long marker_index;
  long object_render_context_starting_index[6];
  long context_mesh_part_starting_index[6];
};

typedef char render_object_context_size[(sizeof(void *) != 4 || ((sizeof(s_object_render_context) == 0x10))) ? 1 : -1];
typedef char render_context_mesh_part_size[(sizeof(void *) != 4 || ((sizeof(s_context_mesh_part) == 0x1c))) ? 1 : -1];
typedef char render_context_mesh_part_method_offset[(sizeof(void *) != 4 || ((offsetof(s_context_mesh_part, render_method_template_index) == 0x14))) ? 1 : -1];
typedef char render_object_globals_size[(sizeof(void *) != 4 || ((sizeof(s_render_object_globals) == 0x3c040))) ? 1 : -1];
typedef char render_object_globals_parts_offset[(sizeof(void *) != 4 || ((offsetof(s_render_object_globals, context_mesh_parts) == 0x4004))) ? 1 : -1];
typedef char render_object_globals_marker_offset[(sizeof(void *) != 4 || ((offsetof(s_render_object_globals, marker_index) == 0x3c00c))) ? 1 : -1];

#endif
