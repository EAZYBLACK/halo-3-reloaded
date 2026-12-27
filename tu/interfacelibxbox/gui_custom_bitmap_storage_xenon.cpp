// interfacelibxbox/gui_custom_bitmap_storage_xenon.obj: from the records 0x4e0be0 0x4ef838 0x4ef958 0x4ef9c8 0x4efd98 0x4eff20
// @flags /TP /O2 /Oc
// @address 0x96d80 XGSetTextureHeader
// @address 0x5bd7b8 D3DResource_Release
#include <stddef.h>
#include "shell/shell_xenon.h"
#include "bitmaps/bitmap_data.h"
// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z
// @address 0x509640 ?initialize@c_gui_custom_bitmap_storage_item@@QAA_NJJ_N@Z
// @address 0x509e00 ?unload_rendered_bitmap@c_gui_custom_bitmap_storage_item@@QAAXXZ
// @address 0x49c140 ?user_interface_malloc_tracked@@YAPAXIPBDJ@Z
// @address 0x17b810 D3DTexture_LockRect
// @address 0x5097d0 ?load_from_file_or_buffer@c_gui_custom_bitmap_storage_item@@QAA_NPBDPBXJPAXJJ@Z
#include <string.h>
#include "multithreading/synchronization.h"
#include "interface/user_interface_memory.h"
#include "text/font_cache.h"
#include "rasterizer/rasterizer.h"
#include "interface/screenshot_capture_storage_types.h"
#include "interface/gui_screens/director/gui_screen_take_screenshot.h"
#include "bitmaps/bitmaps.h"

#include "rasterizer/xenon/rasterizer_xenon_resource.h"

enum
{
    k_gui_custom_bitmap_storage_xenon_critical_section = 0x14
};

#include "interface/gui_custom_bitmap_storage_item.h"

#ifdef HALO3_64BIT
static_assert(sizeof(c_gui_custom_bitmap_storage_item) == 0x94 - 0xc,
    "the storage item and D3D header must fit after the UI datum's 12-byte prefix");
#endif

struct s_gui_custom_bitmap_storage_xenon_rect
{
    long left;
    long top;
    long right;
    long bottom;
};

struct D3DTexture;
struct tagRECT;
#include "rasterizer/xenon/rasterizer_xenon_d3d.h"
#include "rasterizer/xenon/d3dx_texture.h"
//  0x5b4a68 D3DXLoadSurfaceFromFileInMemory

struct ID3DXBuffer
{
    virtual long QueryInterface(void *riid, void **ppvObj) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual void *GetBufferPointer() = 0;
    virtual unsigned long GetBufferSize() = 0;
};




// @address 0x5b9c80 D3DResource_BlockUntilNotBusy
// @address 0x5cac00 D3DXSaveSurfaceToFileInMemory
// @address 0x5baf28 D3DSurface_GetDesc
// @address 0x5c9b50 D3DXGetImageInfoFromFileInMemory

#include "rasterizer/xenon/xg_texture.h"
#include "bitmaps/bitmap_formats.h"

// @address 0x4f9090 saved_film_take_screenshot_start_screenshot
extern "C" void saved_film_take_screenshot_start_screenshot(void)
{
    c_gui_custom_bitmap_storage_item storage;

    long data_trailing = c_saved_film_take_screenshot::m_screenshot_storage.texture_size;
    short width = (short)c_saved_film_take_screenshot::m_screenshot_storage.width;
    uintptr_t data_address = (uintptr_t)c_saved_film_take_screenshot::m_screenshot_storage.buffer;
    long aligned_width = (width + 63) & ~63;
    long height = (short)c_saved_film_take_screenshot::m_screenshot_storage.height;

    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);

    unsigned long format = c_rasterizer::bitmap_format_to_hardware_format(_bitmap_format_a8r8g8b8, false, false, false);

    storage.m_use_compressed_format = false;

    if (XGSetTextureHeader(aligned_width, height, 1, 4, format, 1, 0, -1, 0, storage.m_texture_header, 0, 0) != 0)
    {
        storage.initialize_pointers(aligned_width, height, data_address, data_trailing);
        storage.m_bitmap_ready = true;
    }

    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);

    char *destination = c_saved_film_take_screenshot::m_screenshot_storage.scratch_buffer + 328;
    long limit = c_saved_film_take_screenshot::m_screenshot_storage.secondary_size;
    void *base = c_saved_film_take_screenshot::m_screenshot_storage.secondary_buffer;
    unsigned long output_size = c_saved_film_take_screenshot::m_screenshot_storage.scratch_size;

    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);

    bool result = storage.save_to_file_or_buffer(1, 0, destination, output_size, base, limit, &c_saved_film_take_screenshot::m_screenshot_storage.data_size);

    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);

    c_saved_film_take_screenshot::m_screenshot_storage.valid = result;

    storage.unload_rendered_bitmap();
}

bool c_gui_custom_bitmap_storage_item::initialize(long width, long height, bool use_compressed_format)
{
    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);

    int format = ((use_compressed_format ? -1 : 0) & 5) + 11;
    bool result = false;
    unsigned long hardware_format = c_rasterizer::bitmap_format_to_hardware_format((short)format, true, false, false);

    m_use_compressed_format = use_compressed_format;

    bitmap_2d_initialize(&m_bitmap_data, (short)width, (short)height, 0, (short)format, 48, 1, 0);
    m_bitmap_data.curve = _bitmap_curve_linear;

    unsigned int texture_size = XGSetTextureHeader((short)m_bitmap_data.width, (short)m_bitmap_data.height, 1, 4, hardware_format, 1, 0, -1, 0,
        m_texture_header, 0, 0);

    if (texture_size != 0)
    {
        unsigned int allocation_size = texture_size + 0x1000;
        uintptr_t data_address = reinterpret_cast<uintptr_t>(user_interface_malloc_tracked(allocation_size, 0, 0));

#ifdef HALO3_64BIT
        m_bitmap_pixel_buffer_allocation = reinterpret_cast<void *>(data_address);
#else
        m_bitmap_pixel_buffer_allocation = data_address;
#endif

        if (data_address != 0)
        {
            initialize_pointers(width, height, data_address, allocation_size);
            result = true;
        }
    }

    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);

    return result;
}

// @address 0x509760 ?initialize_pointers@c_gui_custom_bitmap_storage_item@@QAAXJJIJ@Z
void c_gui_custom_bitmap_storage_item::initialize_pointers(long width, long height, uintptr_t buffer, long buffer_length)
{
    unsigned long allocated_size;

    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);
#ifdef HALO3_64BIT
    m_bitmap_pixel_buffer_allocation = reinterpret_cast<void *>(buffer);
#else
    m_bitmap_pixel_buffer_allocation = buffer;
#endif
    m_width = width;
#ifdef HALO3_64BIT
    uintptr_t aligned_address = (buffer + 0xfff) & ~(uintptr_t)0xfff;
    allocated_size = static_cast<unsigned long>(aligned_address);
    m_height = height;
    m_bitmap_pixel_buffer = allocated_size;
    m_bitmap_pixel_buffer_length = static_cast<long>((buffer - aligned_address) + buffer_length);
    XGOffsetResourceAddress(m_texture_header, reinterpret_cast<void *>(aligned_address));
#else
    allocated_size = (buffer + 0xfff) & 0xfffff000;
    m_height = height;
    m_bitmap_pixel_buffer = allocated_size;
    m_bitmap_pixel_buffer_length = (buffer - allocated_size) + buffer_length;
    XGOffsetResourceAddress(m_texture_header, reinterpret_cast<void *>(allocated_size));
#endif
    m_bitmap_initialized = true;
    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);
}

bool c_gui_custom_bitmap_storage_item::load_from_file_or_buffer(const char *filename, const void *buffer, long buffer_length,
    void *d3dx_scratch_buffer, long d3dx_scratch_buffer_length, long aspect_ratio)
{
    bool success = false;

    if (m_bitmap_initialized)
    {
        m_hardware_format_bitmap = c_rasterizer_texture_ref((D3DBaseTexture *)m_texture_header);
        if (m_hardware_format_bitmap.valid())
        {
            // match: 0x5097d0: retain the texture-reference assignment boundary for instruction scheduling.
            (c_rasterizer_texture_ref &)m_bitmap_data.internal_hardware_format = c_rasterizer_texture_ref(m_hardware_format_bitmap);
            m_bitmap_data.flags |= FLAG(_bitmap_hardware_format_is_tracked_externally_bit);

            if (d3dx_scratch_buffer != 0)
            {
                g_shell_allocator_hook.allocator_id = 129;
                g_shell_allocator_hook.base = reinterpret_cast<uintptr_t>(d3dx_scratch_buffer);
                g_shell_allocator_hook.limit = d3dx_scratch_buffer_length;
                g_shell_allocator_hook.used = 0;
                g_shell_allocator_hook.enabled = 1;
            }

            void *surface = D3DTexture_GetSurfaceLevel((D3DTexture *)m_texture_header, 0);
            if (surface != 0)
            {
                float aspect_ratios[3] = { 0.0f, 1.77777f, 1.77777f };
                s_gui_custom_bitmap_storage_xenon_surface_desc desc;
                D3DSurface_GetDesc(surface, &desc);

                s_gui_custom_bitmap_storage_xenon_rect rect;
                rect.left = rect.top = 0;
                rect.right = desc.width;
                rect.bottom = desc.height;

                _D3DLOCKED_RECT locked;
                float target_aspect = aspect_ratios[aspect_ratio];
                s_gui_custom_bitmap_storage_xenon_image_info info;

                if (target_aspect > 0.0f && D3DXGetImageInfoFromFileInMemory(buffer, buffer_length, &info) >= 0)
                {
                    unsigned long image_height = info.height;
                    if (image_height <= 1)
                        image_height = 1;
                    float image_aspect = (float)info.width / (float)image_height;

                    if (image_aspect > 0.0f)
                    {
                        bool needs_clear = false;

                        if (image_aspect > target_aspect)
                        {
                            float ratio = 1.0f - target_aspect / image_aspect;
                            // match: 0x509760: keeps crop = fmuls fr0,fr13,fr0 (dimension first); without it the operands swap
                            __assume(ratio > 0.0f);
                            float crop = (float)desc.height * ratio;
                            rect.top = (rect.top - (long)(crop * -0.5f) + 3) & ~3;
                            rect.bottom = (rect.bottom - (long)(crop * 0.5f)) & ~3;
                            needs_clear = true;
                        }
                        else if (image_aspect < target_aspect)
                        {
                            float ratio = 1.0f - image_aspect / target_aspect;
                            // match: 0x509760: keeps crop = fmuls fr0,fr13,fr0 (dimension first); without it the operands swap
                            __assume(ratio > 0.0f);
                            float crop = (float)desc.width * ratio;
                            rect.left = (rect.left - (long)(crop * -0.5f) + 3) & ~3;
                            rect.right = (rect.right - (long)(crop * 0.5f)) & ~3;
                            needs_clear = true;
                        }

                        if (needs_clear)
                        {
                            D3DTexture_LockRect((D3DTexture *)m_texture_header, 0, &locked, 0, 0);
                            if (locked.pBits != 0)
                            {
                                memset(locked.pBits, 0, m_bitmap_pixel_buffer_length);
                                D3DTexture_UnlockRect((D3DTexture *)m_texture_header, 0);
                            }
                        }
                    }
                }

                long result = D3DXLoadSurfaceFromFileInMemory(surface, 0, &rect, buffer, buffer_length, 0, -1, 0, &info);
                D3DResource_Release(surface);

                if (d3dx_scratch_buffer != 0)
                {
                    g_shell_allocator_hook.allocator_id = 129;
                    g_shell_allocator_hook.base = 0;
                    g_shell_allocator_hook.limit = 0;
                    g_shell_allocator_hook.used = 0;
                    g_shell_allocator_hook.enabled = 0;
                }

                if (result >= 0)
                {
                    int format = ((m_use_compressed_format ? -1 : 0) & 5) + 11;
                    unsigned long hardware_format = c_rasterizer::bitmap_format_to_hardware_format((short)format, true, true, false);
                    XGSetTextureHeader((short)m_bitmap_data.width, (short)m_bitmap_data.height, 1, 4, hardware_format, 1, 0, -1, 0,
                        m_texture_header, 0, 0);
                    XGOffsetResourceAddress(m_texture_header, reinterpret_cast<void *>(m_bitmap_pixel_buffer));
                    m_bitmap_ready = true;
                    success = true;
                }
            }
        }
    }

    return success;
}

// @address 0x509ba0 ?save_to_file_or_buffer@c_gui_custom_bitmap_storage_item@@QAA_NJJPAXK0JPAK@Z
bool c_gui_custom_bitmap_storage_item::save_to_file_or_buffer(long, long, void *output_destination, unsigned long output_size,
    void *d3dx_scratch_buffer, long d3dx_scratch_buffer_length, unsigned long *out_size)
{
    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);

    bool result = false;

    if (m_bitmap_initialized && m_bitmap_ready)
    {
        g_shell_allocator_hook.allocator_id = 129;
        g_shell_allocator_hook.base = reinterpret_cast<uintptr_t>(d3dx_scratch_buffer);
        g_shell_allocator_hook.limit = d3dx_scratch_buffer_length;
        g_shell_allocator_hook.used = 0;
        g_shell_allocator_hook.enabled = 1;

        void *surface = D3DTexture_GetSurfaceLevel((D3DTexture *)m_texture_header, 0);
        if (surface != 0)
        {
            ID3DXBuffer *buffer = 0;

            if (out_size != 0)
            {
                *out_size = 0;
            }

            if (D3DXSaveSurfaceToFileInMemory(&buffer, 1, surface, 0, 0) >= 0)
            {
                if (out_size != 0)
                {
                    *out_size = buffer->GetBufferSize();
                }

                if (output_size >= buffer->GetBufferSize())
                {
                    memcpy(output_destination, buffer->GetBufferPointer(), buffer->GetBufferSize());
                    result = true;
                }

                buffer->Release();
            }

            D3DResource_Release(surface);

            g_shell_allocator_hook.allocator_id = 129;
            g_shell_allocator_hook.base = 0;
            g_shell_allocator_hook.limit = 0;
            g_shell_allocator_hook.used = 0;
            g_shell_allocator_hook.enabled = 0;
        }
    }

    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);

    return result;
}


// @address 0x509d28 ?clear@c_gui_custom_bitmap_storage_item@@QAAXXZ
void c_gui_custom_bitmap_storage_item::clear()
{
    internal_critical_section_enter(k_gui_custom_bitmap_storage_xenon_critical_section);

    if (m_hardware_format_bitmap.valid())
    {
        D3DResource_BlockUntilNotBusy(m_hardware_format_bitmap.get_d3d_texture());
        c_rasterizer_texture_ref::release(m_hardware_format_bitmap);
        (c_rasterizer_texture_ref &)m_bitmap_data.internal_hardware_format = m_hardware_format_bitmap;
    }

    m_bitmap_ready = false;

    internal_critical_section_leave(k_gui_custom_bitmap_storage_xenon_critical_section);
}

typedef char gui_bitmap_allocator_id_offset[(offsetof(s_allocator_hook, allocator_id) == 4) ? 1 : -1];
typedef char gui_bitmap_allocator_size[(sizeof(void *) != 4 || ((sizeof(s_allocator_hook) == 0x14) )) ? 1 : -1];

typedef char bitmap_storage_xenon_texture_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_custom_bitmap_storage_item, m_hardware_format_bitmap) == 0x40))) ? 1 : -1];
typedef char bitmap_storage_xenon_request_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_custom_bitmap_storage_item, m_bitmap_pixel_buffer_allocation) == 0x48))) ? 1 : -1];
typedef char bitmap_storage_xenon_item_size[(sizeof(void *) != 4 || ((sizeof(c_gui_custom_bitmap_storage_item) == 0x88))) ? 1 : -1];
