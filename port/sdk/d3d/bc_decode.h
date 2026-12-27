#ifndef PORT_D3D_BC_DECODE_H
#define PORT_D3D_BC_DECODE_H

// Block-compressed texels decoded on the CPU, for the images a graphics API does not take as they are: Direct3D 11 wants
// whole blocks (d3d11_backend.cpp), OpenGL has no block-compressed volumes (gl_backend.cpp).
#include "gpu_backend.h"
#include "gpu_crt.h"

namespace {

// Expands a 5:6:5 color.
inline void bc_color565(uint32_t value, uint8_t out[4])
{
    const uint32_t r = (value >> 11) & 31u, g = (value >> 5) & 63u, b = value & 31u;
    out[0] = (uint8_t)(r << 3 | r >> 2);
    out[1] = (uint8_t)(g << 2 | g >> 4);
    out[2] = (uint8_t)(b << 3 | b >> 2);
    out[3] = 255;
}

// The 16 texels of a BC1 color block (8 bytes) as RGBA; `four` forces the four-color mode (BC2, BC3).
inline void bc_decode_color(const uint8_t *block, bool four, uint8_t texels[16][4])
{
    const uint32_t c0 = (uint32_t)block[0] | (uint32_t)block[1] << 8, c1 = (uint32_t)block[2] | (uint32_t)block[3] << 8;
    uint8_t palette[4][4];
    bc_color565(c0, palette[0]);
    bc_color565(c1, palette[1]);
    for (uint32_t c = 0; c < 3; c++) {
        if (four || c0 > c1) {
            palette[2][c] = (uint8_t)((2u * palette[0][c] + palette[1][c] + 1u) / 3u);
            palette[3][c] = (uint8_t)((palette[0][c] + 2u * palette[1][c] + 1u) / 3u);
        } else {
            palette[2][c] = (uint8_t)((palette[0][c] + palette[1][c] + 1u) / 2u);
            palette[3][c] = 0;
        }
    }
    palette[2][3] = 255;
    palette[3][3] = four || c0 > c1 ? 255 : 0; // BC1's three-color mode: index 3 is transparent black
    const uint32_t indices = (uint32_t)block[4] | (uint32_t)block[5] << 8 | (uint32_t)block[6] << 16 |
                             (uint32_t)block[7] << 24;
    for (uint32_t i = 0; i < 16; i++)
        memcpy(texels[i], palette[(indices >> (2u * i)) & 3u], 4);
}

// The 16 values of a BC4 block (8 bytes: two endpoints, 3-bit indices); signed: SNORM endpoints, values -127..127.
inline void bc_decode_channel(const uint8_t *block, bool is_signed, int32_t values[16])
{
    int32_t a0 = block[0], a1 = block[1];
    if (is_signed) {
        a0 = (int8_t)block[0] < -127 ? -127 : (int8_t)block[0];
        a1 = (int8_t)block[1] < -127 ? -127 : (int8_t)block[1];
    }
    int32_t palette[8];
    palette[0] = a0;
    palette[1] = a1;
    if (a0 > a1) {
        for (int32_t i = 1; i < 7; i++)
            palette[i + 1] = (a0 * (7 - i) + a1 * i + (a0 * (7 - i) + a1 * i >= 0 ? 3 : -3)) / 7;
    } else {
        for (int32_t i = 1; i < 5; i++)
            palette[i + 1] = (a0 * (5 - i) + a1 * i + (a0 * (5 - i) + a1 * i >= 0 ? 2 : -2)) / 5;
        palette[6] = is_signed ? -127 : 0;
        palette[7] = is_signed ? 127 : 255;
    }
    uint64_t indices = 0;
    for (uint32_t i = 0; i < 6; i++)
        indices |= (uint64_t)block[2 + i] << (8u * i);
    for (uint32_t i = 0; i < 16; i++)
        values[i] = palette[(indices >> (3u * i)) & 7u];
}

// Decodes a level's blocks (`rows` rows of blocks, `row_pitch` apart) into texels of bc_decoded_format's size per texel,
// `out_pitch` bytes a row, width x height texels.
inline void decode_bc_blocks(uint32_t format, const uint8_t *data, uint32_t row_pitch, uint32_t width, uint32_t height,
                      uint8_t *out, uint32_t out_pitch)
{
    const uint32_t texel_bytes = format == k_gpu_format_bc4_unorm ? 1u
                                 : format == k_gpu_format_bc5_unorm || format == k_gpu_format_bc5_snorm ? 2u
                                                                                                         : 4u;
    const uint32_t block_bytes = format <= k_gpu_format_bc1_rgba_srgb || format == k_gpu_format_bc4_unorm ? 8u : 16u;
    for (uint32_t by = 0; by * 4u < height; by++) {
        for (uint32_t bx = 0; bx * 4u < width; bx++) {
            const uint8_t *block = data + (size_t)by * row_pitch + (size_t)bx * block_bytes;
            uint8_t texels[16][4];
            int32_t channel[2][16];
            switch (format) {
            case k_gpu_format_bc1_rgba_unorm:
            case k_gpu_format_bc1_rgba_srgb: bc_decode_color(block, false, texels); break;
            case k_gpu_format_bc2_unorm:
            case k_gpu_format_bc2_srgb:
                bc_decode_color(block + 8, true, texels);
                for (uint32_t i = 0; i < 16; i++) {
                    const uint32_t alpha = (block[i / 2u] >> (4u * (i & 1u))) & 15u;
                    texels[i][3] = (uint8_t)(alpha * 17u);
                }
                break;
            case k_gpu_format_bc3_unorm:
            case k_gpu_format_bc3_srgb:
                bc_decode_color(block + 8, true, texels);
                bc_decode_channel(block, false, channel[0]);
                for (uint32_t i = 0; i < 16; i++)
                    texels[i][3] = (uint8_t)channel[0][i];
                break;
            case k_gpu_format_bc4_unorm:
                bc_decode_channel(block, false, channel[0]);
                for (uint32_t i = 0; i < 16; i++)
                    texels[i][0] = (uint8_t)channel[0][i];
                break;
            default: // BC5
                bc_decode_channel(block, format == k_gpu_format_bc5_snorm, channel[0]);
                bc_decode_channel(block + 8, format == k_gpu_format_bc5_snorm, channel[1]);
                for (uint32_t i = 0; i < 16; i++) {
                    texels[i][0] = (uint8_t)channel[0][i];
                    texels[i][1] = (uint8_t)channel[1][i];
                }
                break;
            }
            for (uint32_t y = 0; y < 4u && by * 4u + y < height; y++)
                for (uint32_t x = 0; x < 4u && bx * 4u + x < width; x++)
                    memcpy(out + (size_t)(by * 4u + y) * out_pitch + (size_t)(bx * 4u + x) * texel_bytes,
                           texels[y * 4u + x], texel_bytes);
        }
    }
}

} // namespace

#endif
