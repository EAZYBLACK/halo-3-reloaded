#ifndef PORT_D3D_DXBC_ROWS_H
#define PORT_D3D_DXBC_ROWS_H

// The constant buffer rows (16 bytes each) a Direct3D 11 / 10 shader reads, from its DXBC code (shader model 4 and 5): what
// xe_scan_module_rows (vulkan_device.cpp) finds in SPIR-V.
#include "gpu_crt.h"

struct s_dxbc_rows {
    static constexpr uint32_t k_slots = 6; // b0-b5
    uint32_t rows[k_slots][8];             // a bit per row, 256 of them
    uint32_t whole;                        // the slots indexed by registers (bits): any row may be read
    uint32_t declared[k_slots];            // the rows each slot declares

    const uint8_t *words;
    uint32_t end;

    uint32_t word(uint32_t w) const
    {
        uint32_t v;
        memcpy(&v, words + 4u * (size_t)w, 4);
        return v;
    }

    // One operand at *at (before `limit`), the operands its indices are made of too.
    bool operand(uint32_t *at, uint32_t limit, uint32_t depth)
    {
        if (*at >= limit || depth > 4u)
            return false;
        const uint32_t token = word((*at)++);
        for (uint32_t extended = token >> 31; extended != 0;) {
            if (*at >= limit)
                return false;
            extended = word((*at)++) >> 31;
        }
        const uint32_t type = (token >> 12) & 0xffu, dimension = (token >> 20) & 3u;
        if (type == 4u || type == 5u) { // literals of 32 / 64 bits
            const uint32_t components = (token & 3u) == 1u ? 1u : (token & 3u) == 2u ? 4u : 0u;
            *at += components * (type == 5u ? 2u : 1u);
            return components != 0 && *at <= limit;
        }
        uint32_t literal[3] = {};
        bool relative = false;
        for (uint32_t i = 0; i < dimension; i++) {
            const uint32_t kind = (token >> (22u + 3u * i)) & 7u;
            if (kind > 4u)
                return false;
            if (kind != 2u) { // a literal, alone or with a register
                if (*at >= limit)
                    return false;
                literal[i] = word((*at)++);
                if (kind == 1u || kind == 4u) {
                    if (*at >= limit)
                        return false;
                    literal[i] = word((*at)++); // (the low half comes second)
                }
            }
            if (kind >= 2u) {
                relative = true;
                if (!operand(at, limit, depth + 1u))
                    return false;
            }
        }
        if (type == 8u) { // a constant buffer: slot, row
            if (dimension != 2u || ((token >> 22) & 7u) != 0)
                return false;
            if (literal[0] < k_slots) {
                if (relative || literal[1] >= 256u)
                    whole |= 1u << literal[0];
                else
                    rows[literal[0]][literal[1] / 32u] |= 1u << (literal[1] % 32u);
            }
        }
        return true;
    }

    // False when the code is of a form the walk does not know: every row may be read.
    bool scan(const void *code, size_t size)
    {
        memset(this, 0, sizeof(*this));
        const uint8_t *in = (const uint8_t *)code;
        if (in == 0 || size < 36u || memcmp(in, "DXBC", 4) != 0)
            return false;
        words = in;
        const uint32_t parts = word(7);
        for (uint32_t i = 0; i < parts && 36u + 4u * (size_t)i <= size; i++) {
            const size_t part = word(8u + i);
            if (part + 16u > size || (part & 3u) != 0)
                return false;
            if (memcmp(in + part, "SHDR", 4) != 0 && memcmp(in + part, "SHEX", 4) != 0)
                continue;
            words = in + part + 8u;
            end = word(1);
            if (end > (size - part - 8u) / 4u)
                return false;
            for (uint32_t w = 2; w < end;) {
                const uint32_t token = word(w), op = token & 0x7ffu;
                if (op == 53u) { // custom data: its length follows
                    const uint32_t length = w + 1u < end ? word(w + 1u) : 0u;
                    if (length < 2u || length > end - w)
                        return false;
                    w += length;
                    continue;
                }
                const uint32_t length = (token >> 24) & 0x7fu, limit = w + length;
                if (length == 0 || limit > end)
                    return false;
                // declarations (dcl_resource .. dcl_globalFlags, hs_decls .. hs_join_phase, dcl_stream ..
                // dcl_resource_structured, dcl_gsinstances) read nothing
                if (op == 89u && length == 4u && word(w + 2u) < k_slots) // dcl_constantbuffer: operand, slot, rows
                    declared[word(w + 2u)] = word(w + 3u);
                const bool declares = (op >= 88u && op <= 106u) || (op >= 113u && op <= 116u) || (op >= 143u && op <= 162u) ||
                                      op == 206u;
                if (!declares) {
                    uint32_t at = w + 1u;
                    for (uint32_t extended = token >> 31; extended != 0;) {
                        if (at >= limit)
                            return false;
                        extended = word(at++) >> 31;
                    }
                    while (at < limit)
                        if (!operand(&at, limit, 0))
                            return false;
                }
                w = limit;
            }
            return true;
        }
        return false;
    }

    // The rows of blocks b0-b5 a draw with this shader needs: what it reads, and what the device reads to make that
    // (d3d11_backend.cpp): b0 and b3 are small and go whole; b4's derived[n] has the size in fetch constant n's dword 2; b5's
    // elements come from all of its streams.
    void needed(uint32_t out[k_slots][8]) const
    {
        memcpy(out, rows, sizeof(rows));
        for (uint32_t n = 0; n < 32u; n++) {
            const uint32_t row = 48u + n, constant = (6u * n + 2u) / 4u;
            if ((rows[4][row / 32u] >> (row % 32u) & 1u) != 0)
                out[4][constant / 32u] |= 1u << (constant % 32u);
        }
        const uint32_t all = whole | 1u << 0 | 1u << 3;
        for (uint32_t slot = 0; slot < k_slots; slot++)
            if ((all >> slot & 1u) != 0)
                memset(out[slot], 0xff, sizeof(out[slot]));
        out[5][0] |= 0xffffu;
    }
};

#endif
