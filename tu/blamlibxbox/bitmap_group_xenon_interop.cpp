// blamlibxbox/bitmap_group_xenon_interop.obj: from the records 0x2872e0 0x287530 0x2874a8 0x2877e8
// @flags /TP /O2 /Oc
#include <xtl.h>
#include <xgraphics.h>
#include <ppcintrinsics.h>
#include <stdlib.h>
#include "bitmaps/bitmap_data.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_api_interop.h"

struct s_render_texture_format { short width,height; signed char depth,mipmap_count_including_highest,bitmap_type; unsigned char is_high_res_bitmap; long xenon_d3d_format; };

struct s_render_texture_descriptor
{
    s_tag_data base_pixel_data;
    s_tag_data high_res_pixel_data;
    s_render_texture_format format;
};
struct s_tag_d3d_texture : D3DBaseTexture {};
class c_tag_interop_verifier;


namespace
{
    template <typename t_descriptor, typename t_object>
    struct c_typed_tag_interop : s_tag_interop
    {
        __forceinline t_descriptor *get_descriptor() const
        {
            return (t_descriptor *)descriptor;
        }
        __forceinline t_object *get() const
        {
            return (t_object *)address;
        }
    };
}

struct s_render_texture_interleaved_descriptor
{
    s_tag_data base_pixel_data;
    s_tag_data high_res_pixel_data;
    s_render_texture_format interleaved_texture_formats[2];
};
struct s_tag_d3d_texture_interleaved
{
    D3DBaseTexture hardware_format[2];
};

// @address 0x2987a8 ?bitmap_xenon_texture_build_header@@YAXPBUs_render_texture_format@@PAUD3DBaseTexture@@_N@Z
void bitmap_xenon_texture_build_header(const s_render_texture_format *texture,D3DBaseTexture *header,bool packed) {
 D3DFORMAT format=(D3DFORMAT)texture->xenon_d3d_format;
 unsigned char packed_mips=texture->is_high_res_bitmap;
 long mip_offset=packed_mips ? 0 : -1;
 long first_level=0;
 UINT base_size=0;
 UINT mip_size=0;
 switch(texture->bitmap_type) {
 case _bitmap_type_2d:
  XGSetTextureHeader(texture->width >> first_level, texture->height >> first_level, texture->mipmap_count_including_highest - first_level, 4, format, D3DPOOL_DEFAULT, 0,
      mip_offset, 0, (D3DTexture *)header, &base_size, &mip_size);
  break;
 case _bitmap_type_3d:
  XGSetVolumeTextureHeader(texture->width >> first_level, texture->height >> first_level,
      (texture->depth >> first_level) > 1 ? (texture->depth >> first_level) : 1, texture->mipmap_count_including_highest - first_level, 4, format, D3DPOOL_DEFAULT, 0, mip_offset,
      (D3DVolumeTexture *)header, &base_size, &mip_size);
  break;
 case _bitmap_type_cube_map:
  XGSetCubeTextureHeader(texture->width >> first_level, texture->mipmap_count_including_highest - first_level, 4, format, D3DPOOL_DEFAULT, 0,
      mip_offset, (D3DCubeTexture *)header, &base_size, &mip_size);
  break;
 case _bitmap_type_array:
  XGSetArrayTextureHeader(texture->width >> first_level, texture->height >> first_level, texture->depth, texture->mipmap_count_including_highest - first_level, 4,
      format, D3DPOOL_DEFAULT, 0, mip_offset, 0, (D3DArrayTexture *)header, &base_size, &mip_size);
  break;
 // match: 0x2987a8: drops the cmplwi type,3 / bgt bounds check before the type jump table
 default: __assume(0);
 }
 if(packed_mips && !packed) header->Format.dword[4]=(header->Format.dword[4] & ~60u)|(_rotl(1,2)&60);
}

struct s_xenon_texture_interleaved_layout;

// @address 0x2989f8 ?initialize_xenon_texture_interleaved_header_internal@@YAXPBUs_render_texture_format@@PAUD3DBaseTexture@@_N012PAUs_xenon_texture_interleaved_layout@@@Z
static __forceinline bool bitmap_interleaved_tiled(const s_render_texture_format *texture, const s_render_texture_format *texture2)
{
 return !(texture->width>64 || texture2->width>64) ? false : (texture->is_high_res_bitmap!=0 || texture2->is_high_res_bitmap!=0);
}

static __forceinline bool bitmap_interleaved_header_tiled(const s_render_texture_format *texture, bool tiled)
{
 return texture->is_high_res_bitmap!=0 && tiled;
}

void initialize_xenon_texture_interleaved_header_internal(const s_render_texture_format *texture, D3DBaseTexture *header, bool packed,
    const s_render_texture_format *texture2, D3DBaseTexture *header2, bool packed2, s_xenon_texture_interleaved_layout *layout)
{
 D3DFORMAT format2=(D3DFORMAT)texture2->xenon_d3d_format;
 short width=texture->width;
 D3DFORMAT format=(D3DFORMAT)texture->xenon_d3d_format;
 bool tiled=bitmap_interleaved_tiled(texture,texture2);
 bool header_tiled=bitmap_interleaved_header_tiled(texture,tiled);
 bool header2_tiled=bitmap_interleaved_header_tiled(texture2,tiled);
 long mip_offset=tiled ? (long)0x80000000 : -1;
 UINT base_size;
 UINT mip_size;
 if(texture->bitmap_type!=_bitmap_type_2d) {
  if(texture->bitmap_type!=_bitmap_type_cube_map) {
   XGSetArrayTextureHeaderPair(0, mip_offset, width, texture->height, texture->depth, texture->mipmap_count_including_highest, 4, format, 0, 0, 0, (D3DTexture *)header,
       texture2->width, texture2->height, texture2->depth, texture2->mipmap_count_including_highest, 4, format2, 0, 0, 0, (D3DTexture *)header2, &base_size, &mip_size);
  } else {
   XGSetCubeTextureHeaderPair(0, mip_offset, width, texture->mipmap_count_including_highest, 4, format, 0, 0, (D3DTexture *)header, texture2->width, texture2->mipmap_count_including_highest, 4, format2,
       0, 0, (D3DTexture *)header2, &base_size, &mip_size);
  }
 } else {
  XGSetTextureHeaderPair(0, mip_offset, width, texture->height, texture->mipmap_count_including_highest, 4, format, 0, 0, 0, (D3DTexture *)header, texture2->width,
      texture2->height, texture2->mipmap_count_including_highest, 4, format2, 0, 0, 0, (D3DTexture *)header2, &base_size, &mip_size);
 }
 if(header_tiled && !packed) header->Format.dword[4]=(header->Format.dword[4] & ~60u)|(_rotl(1,2)&60);
 if(header2_tiled && !packed2) header2->Format.dword[4]=(header2->Format.dword[4] & ~60u)|(_rotl(1,2)&60);
}

namespace
{
    static __forceinline void bitmap_xenon_texture_build_header_inline(
        c_typed_tag_interop<s_render_texture_descriptor, s_tag_d3d_texture> *interop,
        D3DBaseTexture *header)
    {
        s_render_texture_descriptor *descriptor = interop->get_descriptor();
        bitmap_xenon_texture_build_header(&descriptor->format, header, descriptor->high_res_pixel_data.address != 0);
        if (descriptor->format.is_high_res_bitmap != 0)
        {
            if (descriptor->high_res_pixel_data.address != 0)
                XGOffsetBaseTextureAddress(header, descriptor->high_res_pixel_data.address, descriptor->base_pixel_data.address);
            else
                XGOffsetBaseTextureAddress(header, descriptor->base_pixel_data.address, descriptor->base_pixel_data.address);
        }
        else
        {
            XGOffsetResourceAddress(header, descriptor->base_pixel_data.address);
        }
    }
}

// @address 0x298970 ?tag_d3d_texture_fixup@@YA_NPAUs_tag_interop@@PAVc_tag_interop_verifier@@@Z
bool tag_d3d_texture_fixup(s_tag_interop *texture_interop, c_tag_interop_verifier *interop_verifier)
{
    c_typed_tag_interop<s_render_texture_descriptor, s_tag_d3d_texture> *interop =
        (c_typed_tag_interop<s_render_texture_descriptor, s_tag_d3d_texture> *)texture_interop;
    s_render_texture_descriptor *descriptor = interop->get_descriptor();
    s_tag_d3d_texture *texture = interop->get();
    bitmap_xenon_texture_build_header_inline(interop, texture);
    return true;
}

// @address 0x298cb0 tag_d3d_texture_interleaved_fixup
extern "C" bool tag_d3d_texture_interleaved_fixup(s_tag_interop *texture_interleaved_interop, c_tag_interop_verifier *interop_verifier)
{
    c_typed_tag_interop<s_render_texture_interleaved_descriptor, s_tag_d3d_texture_interleaved> *typed_interop =
        (c_typed_tag_interop<s_render_texture_interleaved_descriptor, s_tag_d3d_texture_interleaved> *)texture_interleaved_interop;
    s_render_texture_interleaved_descriptor *descriptor = typed_interop->get_descriptor();
    s_tag_d3d_texture_interleaved *tag_texture_interleaved = typed_interop->get();
    const s_render_texture_format *format0 = &descriptor->interleaved_texture_formats[0];
    const s_render_texture_format *format1 = &descriptor->interleaved_texture_formats[1];
    initialize_xenon_texture_interleaved_header_internal(format0, &tag_texture_interleaved->hardware_format[0], descriptor->high_res_pixel_data.address != 0,
        format1, &tag_texture_interleaved->hardware_format[1], descriptor->high_res_pixel_data.address != 0, 0);
    for (long texture_index = 0; texture_index < 2; texture_index++)
    {
        const s_render_texture_format *format = &descriptor->interleaved_texture_formats[texture_index];
        D3DBaseTexture *texture = &tag_texture_interleaved->hardware_format[texture_index];
        if (format->is_high_res_bitmap)
            XGOffsetBaseTextureAddress(texture, descriptor->high_res_pixel_data.address, descriptor->base_pixel_data.address);
        else
            XGOffsetResourceAddress(texture, descriptor->base_pixel_data.address);
    }
    return true;
}

// @address 0x55a910 ?tag_d3d_texture_teardown@@YA_NPAUs_tag_interop@@@Z
bool tag_d3d_texture_teardown(s_tag_interop *)
{
    return true;
}

// @address 0x55a910 ?tag_d3d_texture_interleaved_teardown@@YA_NPAUs_tag_interop@@@Z
bool tag_d3d_texture_interleaved_teardown(s_tag_interop *)
{
    return true;
}
