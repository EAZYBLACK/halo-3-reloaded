// shaderpack --dxbc: the shader pack for Direct3D 11. The version 4 pack's layout (dxil.cpp: the same translation,
// tables, keys and helpers) with module format 'DXBC': the HLSL of the Direct3D 12 pack rewritten for shader model
// 5.0 (dxbc_sm5) and compiled by d3dcompiler_47.dll's D3DCompile (Windows only, as the renderer). The Direct3D 11
// device (port/sdk/d3d/d3d11_backend.cpp) binds what each module's reflection (RDEF) names:
//   - textures and samplers compacted per module in their order of declaration, t0.. / s0.. (shader model 5.0 has 128
//     SRV slots but 16 samplers and no register spaces); the device maps each back to its slot of the universal layout
//     by name: xe_tf<fetch>_<2d|3d|cube|stacked> (t 0 / 32 / 64 / 96 + fetch) and xe_tf<fetch>_sampler<v> (s 128 +
//     32 v + fetch);
//   - Direct3D 11 views cannot swizzle: every fetch result goes through xe_swizzle(value, slot) with the slot's
//     swizzle from cbuffer XeSwizzle b6 (the device's, per stage: e_gpu_swizzle bytes, 0x06050403 the identity);
//   - a view per vertex element fetched from t32 up (shader model 5.0 indexes resource arrays by literals only), the
//     memexport buffers u4-u7 (above the four render targets a pixel shader may write), the constant blocks b0-b5;
//   - the device makes short work of a vertex element: it turns the element's format, swizzle and stream (XeVertexFetch) into
//     a plan (d3d11_backend.cpp vertex_plan) that xe_vertex_read reads with one path for all formats;
//   - a fetch is degammaed (xe_degamma) in a branch the textures without gamma skip, and the reciprocals of a texture's
//     size come from the device (XeFetch.derived[n].zw);
//   - fxc's limits: a negation statement as a sign flip (fxc folds `-x` into a select's source as a negate modifier,
//     which shader model 5.0 does not allow there: an internal compiler error), the dispatcher's `continue` out of a
//     switch as `break` + xe_pc (no continue in a switch), HLSL 2021's select / or as macros.
// shaderpack --dx10: the same in shader model 4.0, for Direct3D 10 hardware (dx10_line).
#define TOOL_LIBRARY // shaderpack's entry point is in main.cpp
#include "shaderpack.h"

static const int DXBC_STREAM_BASE = 32;
static const int DXBC_MAX_ELEMENTS = 32; // t32-t63
static const int DXBC_MAX_TEXTURES = 32; // XeSwizzle's slots
static const int DXBC_MAX_SAMPLERS = 16;

// D3DCompile flags: IEEE strictness, optimization level 3, warnings are errors
static const u32 D3DCOMPILE_IEEE_STRICTNESS = 1u << 13;
static const u32 D3DCOMPILE_OPTIMIZATION_LEVEL3 = 1u << 15;
static const u32 D3DCOMPILE_WARNINGS_ARE_ERRORS = 1u << 18;
#if defined(_WIN32)
static const u32 DXBC_COMPILE_FLAGS = D3DCOMPILE_IEEE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3 | D3DCOMPILE_WARNINGS_ARE_ERRORS;
#else
static const u32 DXBC_COMPILE_FLAGS = 0;
#endif

static const char DXBC_PRELUDE[] =
    "#pragma warning(disable : 3557 3577 3595 4008 4714)\n"
    "#define select(c, a, b) ((c) ? (a) : (b))\n"
    "#define or(a, b) ((a) || (b))\n"
    "cbuffer XeSwizzle : register(b6) {\n"
    "\tuint4 xe_swizzles[8];\n"
    "};\n"
    "float xe_swizzle_pick(float4 v, uint c) {\n"
    "\treturn c == 3u ? v.x : (c == 4u ? v.y : (c == 5u ? v.z : (c == 6u ? v.w : (c == 2u ? 1.0 : 0.0))));\n"
    "}\n"
    "float4 xe_swizzle(float4 v, uint slot) {\n"
    "\tuint code = xe_swizzles[slot >> 2u][slot & 3u];\n"
    "\tfloat4 r = v;\n"
    "\t[branch] if (code != 0x06050403u) {\n"
    "\t\tr = float4(xe_swizzle_pick(v, code & 0xFFu), xe_swizzle_pick(v, (code >> 8u) & 0xFFu),\n"
    "\t\t\txe_swizzle_pick(v, (code >> 16u) & 0xFFu), xe_swizzle_pick(v, code >> 24u));\n"
    "\t}\n"
    "\treturn r;\n"
    "}\n";

// XeVertexFetch as the device rewrites it: xe_element[k] = the first word of vertex 0's element, words a vertex, the vertices
// that can be read, flags (bits 0-1 the endian, 2 not 32-bit floats, 3 half floats, 4 signed, 5 "no zero", 6 clamped to -1);
// xe_unpack[k] = per component, after the declaration's swizzle, at bits 8c: the shift that brings its top bit to bit 31, the
// one that brings it down to bit 0, its word (bits 0-1), 4 if it is read, 8 if it is the constant 1; then the exponent's
// scale. xe_denominator[k] = what fixed point is multiplied by.
#define DXBC_VERTEX(BUFFER, LOAD) \
    "float4 xe_vertex_read(" BUFFER " stream, uint4 el, uint4 un, float4 factor, int index) {\n" \
    "\tuint at = el.x + (uint(index) * el.y);\n" \
    LOAD \
    "\t[branch] if ((el.w & 3u) != 0u) w = xe_endian_swap(w, el.w & 3u);\n" \
    "\tuint4 what = un.zzzz >> uint4(0u, 8u, 16u, 24u);\n" \
    "\tbool4 odd = (what & 1u) != 0u;\n" \
    "\tuint4 low = select(odd, w.yyyy, w.xxxx);\n" \
    "\tuint4 high = select(odd, w.wwww, w.zzzz);\n" \
    "\tuint4 word = select((what & 2u) != 0u, high, low);\n" \
    "\tfloat4 v = asfloat(word);\n" \
    "\t[branch] if ((el.w & 4u) != 0u) {\n" \
    "\t\tuint4 top = word << ((un.xxxx >> uint4(0u, 8u, 16u, 24u)) & 31u);\n" \
    "\t\tuint4 down = (un.yyyy >> uint4(0u, 8u, 16u, 24u)) & 31u;\n" \
    "\t\tuint4 raw = top >> down;\n" \
    "\t\t[branch] if ((el.w & 8u) != 0u) {\n" \
    "\t\t\tv = float4(f16tof32(raw.x), f16tof32(raw.y), f16tof32(raw.z), f16tof32(raw.w));\n" \
    "\t\t} else {\n" \
    "\t\t\tint4 below = int4(top) >> down;\n" \
    "\t\t\tv = ((el.w & 16u) != 0u) ? float4(below) : float4(raw);\n" \
    "\t\t\tv = ((el.w & 32u) != 0u) ? ((v * 2.0) + 1.0) : v;\n" \
    "\t\t\tv = v * factor;\n" \
    "\t\t\tv = ((el.w & 64u) != 0u) ? max(v, (float4)-1.0) : v;\n" \
    "\t\t}\n" \
    "\t}\n" \
    "\tv = v * asfloat(un.w);\n" \
    "\tfloat4 fixed_value = select((what & 8u) != 0u, (float4)1.0, (float4)0.0);\n" \
    "\treturn select((what & 4u) != 0u, v, fixed_value);\n" \
    "}\n"
static const char DXBC_VERTEX_SM5[] =
    DXBC_VERTEX("ByteAddressBuffer", "\tuint4 w = (uint(index) < el.z) ? stream.Load4(at << 2u) : (uint4)0u;\n");
static const char DXBC_VERTEX_SM4[] =
    DXBC_VERTEX("Buffer<uint>", "\tuint4 w = uint4(stream.Load(at), stream.Load(at + 1u), stream.Load(at + 2u), stream.Load(at + 3u));\n"
                                "\tw = (uint(index) < el.z) ? w : (uint4)0u;\n");

// xe_pwl_gamma_to_linear as the greatest of its four lines (its curve is convex), without the last step's truncation: at most
// 1 / 1023 off.
static const char DXBC_DEGAMMA[] =
    "float4 xe_degamma(float4 v, uint mask) {\n"
    "\tfloat4 r = v;\n"
    "\t[branch] if (mask != 0u) {\n"
    "\t\tfloat4 g = saturate(v);\n"
    "\t\tfloat4 a = max(g * 0.249266863, (g * 0.498533726) - 0.0625610948);\n"
    "\t\tfloat4 b = max((g * 1.00096225) - 0.251710899, (g * 2.00971407) - 1.00971407);\n"
    "\t\tr = select((mask & uint4(1u, 2u, 4u, 8u)) != 0u, max(a, b), v);\n"
    "\t}\n"
    "\treturn r;\n"
    "}\n";

static Str indent_of(Str l) {
    isize i = 0;
    while (i < l.n && (l.p[i] == '\t' || l.p[i] == ' ')) i += 1;
    return str_to(l, i);
}

// `t<digits>` with an optional .xyzw swizzle: the whole of s
static bool is_temp(Str s) {
    if (s.n < 2 || s.p[0] != 't') return false;
    isize i = 1;
    while (i < s.n && s.p[i] >= '0' && s.p[i] <= '9') i += 1;
    if (i == 1) return false;
    if (i == s.n) return true;
    if (s.p[i] != '.' || i + 1 == s.n) return false;
    for (isize k = i + 1; k < s.n; k++) {
        char c = s.p[k];
        if (c != 'x' && c != 'y' && c != 'z' && c != 'w') return false;
    }
    return true;
}

// the part of s before its first c (s must hold one, as Odin's slice by index_byte required)
static Str until_byte(Str s, char c) {
    isize k = str_index_byte(s, c);
    TOOL_CHECK(k >= 0, "slice out of range");
    return str_to(s, k);
}

// ---- shader model 4.0 (--dx10) ----
//
// For feature levels 10_0 and 10_1:
//   - the vertex streams are typed buffers of words (raw views are optional there), half floats are taken apart by hand;
//   - a vertex shader has 16 output registers: position, two of clip distances and one of the point sprite leave 12 for
//     the 28 interface locations. No retail shader uses more than 12 at once, so the rare ones share (dx10_register);
//   - a tessellation evaluation shader is a vertex shader whose instance p draws patch p as a grid of DX10_SEGMENTS
//     segments an edge;
//   - a memory exporting compute shader is a vertex shader too: vertex v is invocation v, whose stores (12 at
//     most) are its outputs, for the stream output: four words each, then their addresses. The name of its cbuffer b7,
//     XeExport<n>, tells the device how many an invocation makes;
//   - pixel shaders lose hlsl.cpp's test for the Xenos rule 0 * anything = 0 after each multiplication (dx10_light): with
//     it the heaviest need 50 registers, which crashes the compiler of old drivers (Intel GMA 4500: from 43 on);
//   - viewports are whole pixels: the vertex shader moves the picture to the exact one (cbuffer b8: scale, offset).
// The device's side: port/sdk/d3d/d3d11_backend.cpp (level10).
static const int DX10_REGISTERS = 12;
static const int DX10_SEGMENTS = 8; // d3d11_backend.cpp k_patch_segments

static const char DX10_PRELUDE[] =
    "float xe_f16tof32(uint h) {\n"
    "\tuint s = (h & 0x8000u) << 16u;\n"
    "\tuint e = (h >> 10u) & 31u;\n"
    "\tuint m = h & 1023u;\n"
    "\tuint denormal = asuint(float(m) * asfloat(0x33800000u));\n"
    "\tuint normal = ((e == 31u ? 255u : e + 112u) << 23u) | (m << 13u);\n"
    "\treturn asfloat(s | (e == 0u ? denormal : normal));\n"
    "}\n"
    "uint xe_f32tof16(float v) {\n"
    "\tuint b = asuint(v);\n"
    "\tuint s = (b >> 16u) & 0x8000u;\n"
    "\tuint a = b & 0x7FFFFFFFu;\n"
    "\tuint denormal = uint(min(asfloat(a) * 16777216.0, 1024.0));\n"
    "\tuint r = a < 0x38800000u ? denormal : ((a - 0x38000000u) >> 13u);\n"
    "\tr = a >= 0x47800000u ? 0x7C00u : r;\n"
    "\tr = a > 0x7F800000u ? 0x7E00u : r;\n"
    "\treturn s | r;\n"
    "}\n"
    "#define f16tof32 xe_f16tof32\n"
    "#define f32tof16 xe_f32tof16\n";

// vertex v of the triangle domain's grid: row r holds 2 r + 1 triangles, wound as the tessellator's
static const char DX10_GRID[] =
    "float3 xe_grid_coord(uint v) {\n"
    "\tint t = int(v / 3u);\n"
    "\tuint c = v % 3u;\n"
    "\tint row = int(sqrt(float(t) + 0.5));\n"
    "\tint k = t - (row * row);\n"
    "\tint column = k >> 1;\n"
    "\tint down = c == 0u ? 0 : ((k & 1) == 0 ? 1 : (c == 1u ? 1 : 0));\n"
    "\tint right = c == 0u ? 0 : ((k & 1) == 0 ? int(c) - 1 : 1);\n"
    "\trow += down;\n"
    "\tcolumn += right;\n"
    "\treturn float3(float(XE_SEGMENTS - row), float(row - column), float(column)) / float(XE_SEGMENTS);\n"
    "}\n";

// (a record: a store's words and its key: the first word's address, 0-2 for 1, 2 or 4 words at bit 28, the range's entry at
// bit 30; ~0: no store. Each place that stores has its own (export_places). The arrays' index has a part only the
// device knows (0), so they are in memory: as registers they would be live through the whole program.)
static const int DX10_EXPORTS = 12;

static const char DX10_EXPORT[] =
    "static uint4 xe_export_values[12] = {(uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u,\n"
    "\t(uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u, (uint4)0u};\n"
    "static uint xe_export_keys[12] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,\n"
    "\t0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};\n"
    "static uint4 xe_export_value = 0u;\n"
    "static uint xe_export_key = 0xFFFFFFFFu;\n"
    "void xe_export_record(uint entry, uint address, uint count, uint4 value) {\n"
    "\txe_export_value = value;\n"
    "\txe_export_key = ((address >> 2u) & 0x0FFFFFFFu) | ((count >> 1u) << 28u) | (entry << 30u);\n"
    "}\n";

static const char DX10_EXPORT_MAIN[] =
    "struct XeExportRecords {\n"
    "\tuint4 values[12] : XEEXPORTVALUE;\n"
    "\tuint4 keys[3] : XEEXPORTKEY;\n"
    "};\n"
    "XeExportRecords main(uint xe_vertex_id : SV_VertexID) {\n"
    "\txe_main(uint3(uint(xe_export_target.x) + xe_vertex_id, 0u, 0u));\n"
    "\tXeExportRecords o;\n"
    "\to.values = xe_export_values;\n"
    "\to.keys[0] = uint4(xe_export_keys[0], xe_export_keys[1], xe_export_keys[2], xe_export_keys[3]);\n"
    "\to.keys[1] = uint4(xe_export_keys[4], xe_export_keys[5], xe_export_keys[6], xe_export_keys[7]);\n"
    "\to.keys[2] = uint4(xe_export_keys[8], xe_export_keys[9], xe_export_keys[10], xe_export_keys[11]);\n"
    "\treturn o;\n"
    "}\n";

// The register of an interface location, -1 when it has none. The retail shaders' sets: 0-11 (the water), 0-8 with
// 16 and 17, 16 with 22, 0 with 24, 26 and 27.
static int dx10_register(int location) {
    if (location < DX10_REGISTERS) return location;
    switch (location) {
    case 16: return 9;
    case 17: return 10;
    case 22: return 0;
    case 24: return 1;
    case 26: return 2;
    case 27: return 3;
    default: return -1;
    }
}

struct Dx10_State {
    u32 locations; // that the module names
    int exports;   // the stores of an invocation (up to four words each)
    bool exporter; // a compute shader
    int positions; // the places that take the viewport
    Str zero;      // dx10_light: the last multiplication's test
};

// A line of a pixel shader without the multiplication's zero test. It matters for 0 * infinity alone (NaN instead of
// 0), so what makes infinities from ordinary numbers stops at the largest float.
static Str dx10_light(Dx10_State *st, Str line) {
    Str body = str_trim_space(line);
    const isize eq = str_index(body, " = ");
    if (eq < 0 || !str_has_suffix(body, ";")) return line;
    Str left = str_to(body, eq), value = str_sub(body, eq + 3, body.n - 1);
    if (str_has_prefix(left, "bool") && str_has_prefix(value, "or(") && str_has_suffix(value, " == 0.0)")) {
        st->zero = str_from(left, str_index_byte(left, ' ') + 1);
        return line; // (unused now)
    }
    if (!str_has_prefix(left, "float")) return line;
    if (st->zero.n > 0 && str_has_prefix(value, "select(") && str_has_prefix(str_from(value, 7), st->zero)) {
        Str rest = str_from(value, 7 + st->zero.n);
        const isize k = str_index(rest, ")0.0), ");
        if (str_has_prefix(rest, ", ((float") && k == 10 && str_has_suffix(rest, ")"))
            return tfmt("\t%s = %s;", left, str_sub(rest, k + 7, rest.n - 1));
        return line;
    }
    const isize scalar = str_index(value, " == 0.0)) ? 0.0 : ");
    if (scalar >= 0 && str_has_prefix(value, "((") && str_contains(value, " == 0.0) || ("))
        return tfmt("\t%s = %s;", left, str_from(value, scalar + (isize)strlen(" == 0.0)) ? 0.0 : ")));
    if (str_has_prefix(left, "float t")) {
        if (str_has_prefix(value, "rsqrt(")) return tfmt("\t%s = min(%s, 3.402823e38);", left, value);
        if (str_has_prefix(value, "log2(")) return tfmt("\t%s = max(%s, -3.402823e38);", left, value);
        if (str_has_prefix(value, "1.0 / ")) return tfmt("\t%s = clamp(%s, -3.402823e38, 3.402823e38);", left, value);
    }
    return line;
}

// One line of the shader model 5.0 text in 4.0 form; false for a line left out.
static bool dx10_line(Dx10_State *st, Str *text, Str *err) {
    Str line = *text;
    Str body = str_trim_space(line);
    // the interface: 12 locations (the struct's others go), every use through the location's register
    if (str_has_prefix(body, "float4 l") && str_contains(body, " : ") && str_has_suffix(body, ";")) {
        int location = 0;
        isize i = (isize)strlen("float4 l");
        const isize digits = i;
        while (i < body.n && body.p[i] >= '0' && body.p[i] <= '9') location = location * 10 + (body.p[i++] - '0');
        if (i > digits && str_has_prefix(str_from(body, i), " : ")) return location < DX10_REGISTERS;
    }
    for (isize at = 0;;) {
        isize k = str_index(str_from(line, at), ".l");
        if (k < 0) break;
        k += at + 2;
        isize end = k;
        int location = 0;
        while (end < line.n && line.p[end] >= '0' && line.p[end] <= '9') location = location * 10 + (line.p[end++] - '0');
        at = end;
        if (end == k) continue;
        const int reg = location < 32 ? dx10_register(location) : -1;
        if (reg < 0) {
            *err = afmt("interface location %d has no register", location);
            return true;
        }
        st->locations |= 1u << location;
        Str head = tfmt("%s%d", str_to(line, k), reg);
        at = head.n;
        line = tfmt("%s%s", head, str_from(line, end));
    }
    if (str_eq(body, "xe_out.position = xe_position;")) {
        line = S("\txe_out.position = float4((xe_position.xy * xe_viewport.xy) + (xe_viewport.zw * xe_position.w), xe_position.zw);");
        st->positions += 1;
    } else if (str_has_prefix(body, "float2 radius = ") && str_has_suffix(body, " * c.position.w;")) { // the point sprites'
        line = tfmt("%s * xe_viewport.xy;", str_to(line, line.n - 1));
        st->positions += 1;
    } else if (str_has_prefix(body, "XeInterface main(XeTessFactors ")) {
        line = S("XeInterface main(uint xe_grid_vertex : SV_VertexID, uint xe_primitive_id : SV_InstanceID) {\n"
                 "\tfloat3 xe_domain = xe_grid_coord(xe_grid_vertex);");
    } else if (str_has_prefix(body, "[domain(") || str_has_prefix(body, "[numthreads(")) {
        return false;
    } else if (str_eq(body, "void main(uint3 xe_global_id : SV_DispatchThreadID) {")) {
        line = S("void xe_main(uint3 xe_global_id) {");
    } else if (str_has_prefix(body, "RWByteAddressBuffer xe_memexport_buffers[4]")) {
        // (a pixel shader's exports are left out)
        line = st->exporter ? S(DX10_EXPORT) : S("void xe_export_record(uint entry, uint address, uint count, uint4 value) {}");
    }
    // xe_memexport_store's words: one record (xe_memexport_write is left without a body)
    if (str_eq(body, "xe_memexport_write(entry, alo + (off << 2u), words.x);")) {
        line = S("\t\txe_export_record(entry, alo + (off << 2u), elem, words);");
    } else if (str_contains(line, "xe_memexport_write(") && !str_has_prefix(body, "void ")) {
        if (str_has_prefix(body, "if (") && str_contains(body, "u < elem) xe_memexport_write(")) return false;
        *err = S("a memory export of another form");
        return true;
    } else if (str_contains(line, "xe_memexport_buffers[")) {
        if (str_has_suffix(body, "].Store(address, value);")) return false;
        *err = S("a memory export of another form");
        return true;
    }
    *text = line;
    return true;
}

static bool dx10_locations_ok(u32 locations) {
    u32 used = 0;
    for (int l = 0; l < 32; l++) {
        if ((locations & (1u << l)) == 0) continue;
        const u32 bit = 1u << dx10_register(l);
        if (used & bit) return false;
        used |= bit;
    }
    return true;
}

// `T tN = ...`: tN, or nothing
static Str declared_temp(Str body, const char *type) {
    if (!str_has_prefix(body, type)) return {};
    Str rest = str_from(body, (isize)strlen(type));
    const isize eq = str_index(rest, " = ");
    if (eq <= 0 || !is_temp(str_to(rest, eq))) return {};
    return str_to(rest, eq);
}

// A size of a 2D texture (or a stack's layer): the fetch constant << 1 | the axis.
//   `uint tD = xe_f[I].c;`, dword 2 of a constant, then `float tN = float(((tD >> 0u | 13u) & 0x1FFFu) + 1u);`
static void note_size(Map<Str, isize> *words, Map<Str, isize> *sizes, Str body) {
    Str name = declared_temp(body, "uint ");
    if (name.n > 0) {
        Str value = str_from(body, str_index(body, " = ") + 3);
        if (!str_has_prefix(value, "xe_f[") || !str_has_suffix(value, ";")) return;
        isize row = 0, i = (isize)strlen("xe_f[");
        while (i < value.n && value.p[i] >= '0' && value.p[i] <= '9') row = row * 10 + (value.p[i++] - '0');
        if (i + 4 != value.n || value.p[i] != ']' || value.p[i + 1] != '.') return;
        const char c = value.p[i + 2];
        const isize dword = row * 4 + (c == 'x' ? 0 : c == 'y' ? 1 : c == 'z' ? 2 : 3);
        if (dword % 6 == 2) words->set(name, dword / 6);
        return;
    }
    name = declared_temp(body, "float ");
    if (name.n == 0) return;
    Str value = str_from(body, str_index(body, " = ") + 3);
    if (!str_has_prefix(value, "float(((t")) return;
    const isize space = str_index_byte(value, ' ');
    isize *fetch = words->find(str_sub(value, (isize)strlen("float((("), space < 8 ? 8 : space));
    if (fetch == nullptr) return;
    Str rest = str_from(value, space);
    if (str_eq(rest, " >> 0u) & 0x1FFFu) + 1u);")) sizes->set(name, *fetch << 1);
    else if (str_eq(rest, " >> 13u) & 0x1FFFu) + 1u);")) sizes->set(name, *fetch << 1 | 1);
}

// The places of a memory exporting program that store: for each `xe_memexport_store(` line after the function, the record it
// keeps, or -1 when it never stores (the translator writes one wherever the program may export; those after another without
// new data in between find an empty mask). Read from the text in its order, which is the order it runs in from the first
// place that fills the mask on: checked (no loop around it, no jump back), and err otherwise.
static void export_places(Slice<Str> lines, Array<int> *places, Str *err) {
    struct Block {
        bool loop, body; // body: the function's, a case's or a `do {` ... `} while (false);`'s
    };
    Array<Block> blocks = {};
    bool program = false, filled = false, full = false, escaped = false;
    int count = 0;
    isize base = 0; // the blocks around the straight code
    for (isize i = 0; i < lines.len && err->n == 0; i++) {
        Str body = str_trim_space(lines[i]);
        if (!program) {
            program = str_has_prefix(body, "void main(uint3 xe_global_id");
            if (!program) continue;
        }
        const bool fills = str_has_prefix(body, "xe_em_mask = xe_em_mask | ");
        if (fills) {
            isize inner = 0;
            for (isize b = 0; b < blocks.len; b++) {
                if (blocks[b].body) inner = b + 1;
            }
            for (isize b = 0; b < blocks.len; b++)
                if (blocks[b].loop) *err = S("a memory export in a loop");
            if (!filled) base = inner;
            filled = full = true;
        } else if (str_has_prefix(body, "xe_em_mask = ") && !str_eq(body, "xe_em_mask = 0u;")) {
            *err = S("a memory export of another form");
        } else if (str_eq(body, "xe_em_mask = 0u;")) {
            if (blocks.len == base + 1 && !escaped) full = false; // (in the `if (mask != 0u) {` of the straight code)
        } else if (str_contains(body, "xe_memexport_store(")) {
            places->push(full ? count++ : -1);
        }
        if (filled) {
            if (str_has_prefix(body, "case ") || str_has_prefix(body, "continue") || str_has_prefix(body, "for (") ||
                (str_contains(body, "while (") && !str_eq(body, "} while (false);")) ||
                (str_has_prefix(body, "xe_pc = ") && !str_has_prefix(body, "xe_pc = -1;")))
                *err = S("a memory export before a jump");
            if (full && str_contains(body, "break;")) escaped = true;
        }
        // `} else {` closes and opens
        const bool closes = str_has_prefix(body, "}"), opens = str_has_suffix(body, "{");
        if (closes && blocks.len > 0) blocks.len -= 1;
        if (blocks.len < base) base = blocks.len;
        if (opens) {
            // (the loop around `switch (xe_pc)` runs the program's blocks: jumps are looked at above)
            const bool switches = i + 1 < lines.len && str_eq(str_trim_space(lines[i + 1]), "switch (xe_pc) {");
            const bool loop = str_contains(body, "while (") || str_has_prefix(body, "for ("), once = str_eq(body, "do {");
            blocks.push(Block{loop && !switches, blocks.len == 0 || once || str_has_prefix(body, "case ") || str_eq(body, "default: {")});
        }
    }
    if (count > DX10_EXPORTS) *err = S("more memory exports than a vertex has outputs for");
    blocks.free_all();
}

// The Direct3D 12 module text in shader model 5.0 or 4.0 form (see the top); err when it cannot be (more textures or samplers
// than the device binds). `flips`: negations as sign flips (always in 5.0; in 4.0 pixel shaders when fxc fails without).
bool dxbc_module(Str text, Str profile, bool dx10, bool flips, Str *out, Str *err) {
    *out = {};
    *err = {};
    Array<Str> lines = str_split(text, "\n");
    Array<Str> res = {};
    res.reserve(lines.len + 64);
    Map<Str, isize> tex = {};
    Map<Str, isize> size_words = {}, sizes = {}; // (note_size)
    Str element = {}, index = {}; // the vertex fetch being rewritten: its element and the temporary with the vertex's index
    int fetch_step = 0;           // 1 up to the index, 2 up to the decode, 3 up to the result
    Map<Str, isize> elements = {};    // the elements fetched, in the order of their views
    isize stream_line = -1;
    int nsmp = 0;
    bool ok = true;
    Dx10_State st = {};
    st.exporter = str_has_prefix(profile, "cs_");
    Array<int> places = {}; // the record each xe_memexport_store( keeps
    isize place = 0;
    bool program = false;
    if (dx10 && st.exporter) export_places(Slice<Str>{lines.data, lines.len}, &places, err);
    if (err->n > 0) return false;
    for (int p : places)
        if (p >= st.exports) st.exports = p + 1;
    for (Str line : lines) {
        Str trimmed = str_trim_space(line);
        if (str_has_prefix(line, "#define XE_ROOT_SIGNATURE") || str_eq(trimmed, "[RootSignature(XE_ROOT_SIGNATURE)]")) continue;
        if (dx10 && st.exporter) {
            program = program || str_has_prefix(trimmed, "void main(uint3 xe_global_id");
            if (program && str_contains(line, "xe_memexport_store(")) {
                const int p = places[place++];
                if (p < 0) continue;
                const isize store = str_index(line, "xe_memexport_store(");
                line = tfmt("%s{ %s xe_export_values[uint(xe_export_target.y) + %du] = xe_export_value; "
                            "xe_export_keys[uint(xe_export_target.y) + %du] = xe_export_key; }", str_to(line, store),
                            str_from(line, store), p, p);
            }
        }
        if (dx10 && !dx10_line(&st, &line, err)) continue;
        if (dx10 && str_has_prefix(profile, "ps_")) line = dx10_light(&st, line);
        if (err->n > 0) {
            ok = false;
            break;
        }
        if (str_contains(line, ", space0)")) line = str_replace_all(line, S(", space0)"), S(")"));
        // declarations
        if ((str_has_prefix(line, "Texture2D<float4> ") || str_has_prefix(line, "Texture3D<float4> ") ||
             str_has_prefix(line, "TextureCube<float4> ") || str_has_prefix(line, "Texture2DArray<float4> ")) &&
            str_has_suffix(line, ", space1);")) {
            isize sp = str_index_byte(line, ' ');
            Str rest = str_from(line, sp + 1);
            Str name = until_byte(rest, ' ');
            isize slot = tex.len();
            if (slot >= DXBC_MAX_TEXTURES) {
                *err = afmt("more than %d textures", DXBC_MAX_TEXTURES);
                ok = false;
                break;
            }
            tex.set(name, slot);
            line = tfmt("%s %s : register(t%d);", str_to(line, sp), name, slot);
        } else if (str_has_prefix(line, "SamplerState ") && str_has_suffix(line, ", space1);")) {
            Str rest = str_from(line, (isize)strlen("SamplerState "));
            Str name = until_byte(rest, ' ');
            if (nsmp >= DXBC_MAX_SAMPLERS) {
                *err = afmt("more than %d samplers", DXBC_MAX_SAMPLERS);
                ok = false;
                break;
            }
            line = tfmt("SamplerState %s : register(s%d);", name, nsmp);
            nsmp += 1;
        } else if (str_eq(line, "ByteAddressBuffer xe_vertex_streams[16] : register(t0, space2);")) {
            // one view per vertex element the module fetches, declared here once they are known (below): the device binds
            // the element's stream there. Choosing among the 16 streams in the shader took 15 branches per word read.
            stream_line = res.len;
            line = S("");
        } else if (str_eq(line, "RWByteAddressBuffer xe_memexport_buffers[4] : register(u0, space2);")) {
            line = S("RWByteAddressBuffer xe_memexport_buffers[4] : register(u4);");
        }
        // a vertex fetch, from `uint4 tE = xe_element[K];` on: only the index is computed as before, the result is
        // `float4 tN = xe_vertex_read(...);`
        {
            Str t = str_trim_space(line);
            const isize e = str_index(t, " = xe_element[");
            if (e > 0 && str_has_prefix(t, "uint4 t") && str_has_suffix(t, "];")) {
                if (fetch_step != 0) {
                    *err = S("a vertex fetch of another form");
                    ok = false;
                    break;
                }
                element = str_sub(t, e + (isize)strlen(" = xe_element["), t.n - 2);
                fetch_step = 1;
                continue;
            }
            if (fetch_step == 1) {
                if (str_has_prefix(t, "uint")) continue;
                Str name = declared_temp(t, "int ");
                if (name.n > 0 && str_contains(t, " = int(floor(")) {
                    index = name;
                    fetch_step = 2;
                }
            } else if (fetch_step == 2) {
                if (str_contains(t, " = xe_vfetch_decode(")) fetch_step = 3;
                continue;
            } else if (fetch_step == 3) {
                Str name = declared_temp(t, "float4 ");
                if (name.n == 0) continue;
                if (elements.find(element) == nullptr) elements.set(element, elements.len());
                line = tfmt("%sfloat4 %s = xe_vertex_read(xe_vertex_element%s, xe_element[%s], xe_unpack[%s], xe_denominator[%s], %s);",
                            indent_of(line), name, element, element, element, element, index);
                fetch_step = 0;
            }
            if (fetch_step == 0 && str_contains(line, "xe_vertex_streams[")) {
                *err = S("a vertex stream access of another form");
                ok = false;
                break;
            }
        }
        // a division by a texture's size, the choice of the degammaed components
        {
            Str t = str_trim_space(line);
            note_size(&size_words, &sizes, t);
            const isize divide = str_index(t, " / t");
            if (divide > 0 && declared_temp(t, "float ").n > 0 && str_has_suffix(t, ";")) {
                if (isize *size = sizes.find(str_sub(t, divide + 3, t.n - 1)))
                    line = tfmt("%s%s * asfloat(xe_fetch_derived[%d].%s);", indent_of(line), str_to(t, divide), *size >> 1,
                                (*size & 1) != 0 ? "w" : "z");
            }
            const isize gamma = str_index(t, ", xe_pwl_gamma_to_linear(");
            if (gamma > 0 && res.len >= 2) {
                Str name = declared_temp(t, "float4 "), value = str_from(t, gamma + (isize)strlen(", xe_pwl_gamma_to_linear("));
                Str mask = declared_temp(str_trim_space(res[res.len - 2]), "uint "); // `uint tM = xe_fetch_derived[n].x;`
                if (name.n == 0 || mask.n == 0) {
                    *err = S("a gamma fetch of another form");
                    ok = false;
                    break;
                }
                line = tfmt("%sfloat4 %s = xe_degamma(%s, %s);", indent_of(line), name, until_byte(value, ')'), mask);
            }
        }
        if (!ok) break;
        Str ind = indent_of(line);
        Str body = str_from(line, ind.n);
        // `T tN = -(E);` / `T tN = -tM;` -> a sign flip (no negate modifier for fxc to misplace)
        if (flips && str_has_prefix(body, "float") && str_has_suffix(body, ";")) {
            isize eq = str_index(body, " = -");
            if (eq > 0) {
                Str decl = str_to(body, eq);
                Str rhs = str_sub(body, eq + (isize)strlen(" = -"), body.n - 1);
                Str operand = {};
                if (str_has_prefix(rhs, "(") && str_has_suffix(rhs, ")")) {
                    Str inner = str_sub(rhs, 1, rhs.n - 1);
                    int depth = 0;
                    bool balanced = true;
                    for (isize k = 0; k < inner.n; k++) {
                        if (inner.p[k] == '(') depth += 1;
                        if (inner.p[k] == ')') {
                            depth -= 1;
                            if (depth < 0) balanced = false;
                        }
                    }
                    if (balanced && depth == 0) operand = inner;
                } else if (is_temp(rhs)) {
                    operand = rhs;
                }
                Array<Str> parts = str_split(decl, " ");
                if (operand.n > 0 && parts.len == 2 && is_temp(parts[1])) {
                    line = tfmt("%s%s = asfloat(asuint(%s) ^ 0x80000000u);", ind, decl, operand);
                    body = str_from(line, ind.n);
                }
                parts.free_all();
            }
        }
        // `float4 tN = xe_tfF_K.SampleX(...);` -> through the slot's swizzle
        if (str_has_prefix(body, "float4 t") && str_has_suffix(body, ");")) {
            isize eq = str_index(body, " = xe_tf");
            if (eq > 0) {
                Str rhs = str_sub(body, eq + 3, body.n - 1);
                isize dot = str_index(rhs, ".Sample");
                if (dot > 0) {
                    if (isize *slot = tex.find(str_to(rhs, dot))) line = tfmt("%s%s = xe_swizzle(%s, %du);", ind, str_to(body, eq), rhs, *slot);
                }
            }
        }
        res.push(line);
    }
    if (ok && fetch_step != 0) {
        *err = S("a vertex fetch without an end");
        ok = false;
    }
    if (ok && elements.len() > DXBC_MAX_ELEMENTS) {
        *err = afmt("more than %d vertex elements", DXBC_MAX_ELEMENTS);
        ok = false;
    }
    if (ok && elements.len() > 0 && stream_line >= 0) {
        Buf sb = {};
        for (int e = 0; e < 32; e++)
            if (isize *view = elements.find(tfmt("%d", e)))
                sb_fmt(&sb, "%s xe_vertex_element%d : register(t%d);\n", dx10 ? "Buffer<uint>" : "ByteAddressBuffer", e,
                       DXBC_STREAM_BASE + (int)*view);
        sb.str(dx10 ? DXBC_VERTEX_SM4 : DXBC_VERTEX_SM5);
        res[stream_line] = str_temp_clone(sb.view());
        sb.b.free_all();
    }
    lines.free_all();
    tex.free_all();
    size_words.free_all();
    sizes.free_all();
    elements.free_all();
    if (ok && dx10 && (str_has_prefix(profile, "vs_") || str_has_prefix(profile, "ds_")) && st.positions != 1 &&
        str_contains(text, "XeInterface main(")) {
        *err = S("a position written in another form");
        ok = false;
    }
    if (ok && dx10 && !dx10_locations_ok(st.locations)) {
        *err = afmt("interface locations %08x share a register", st.locations);
        ok = false;
    }
    if (!ok) {
        res.free_all();
        return false;
    }
    // the dispatcher: no continue in a switch
    for (isize i = 0; i < res.len; i++) {
        if (!str_eq(str_trim_space(res[i]), "switch (xe_pc) {")) continue;
        Str ind = indent_of(res[i]);
        Str close = tfmt("%s}", ind);
        isize j = i + 1;
        while (j < res.len && !str_eq(res[j], close)) {
            Str st = str_trim_space(res[j]);
            Str pre = indent_of(res[j]);
            if (str_eq(st, "continue;")) res[j] = tfmt("%sbreak;", pre);
            else if (str_eq(st, "break;")) res[j] = tfmt("%sxe_pc = -1; break;", pre);
            j += 1;
        }
        if (j + 1 >= res.len || !str_eq(res[j + 1], tfmt("%sbreak;", ind))) {
            res.free_all();
            *err = S("the dispatcher has another form");
            return false;
        }
        res[j + 1] = tfmt("%sif (xe_pc < 0) break;", ind);
        break;
    }
    Buf sb = {};
    sb.str(DXBC_PRELUDE);
    sb.str(DXBC_DEGAMMA);
    if (dx10) {
        sb.str(DX10_PRELUDE);
        if (!str_has_prefix(profile, "ps_") && !st.exporter)
            sb.str("cbuffer XeViewport : register(b8) {\n\tfloat4 xe_viewport;\n};\n");
        if (str_has_prefix(profile, "ds_")) {
            sb_fmt(&sb, "#define XE_SEGMENTS %d\n", DX10_SEGMENTS);
            sb.str(DX10_GRID);
        }
        // x: the first invocation of the draw, y: 0 (fxc leaves out a buffer that is not read, and its name with it)
        if (st.exporter) sb_fmt(&sb, "cbuffer XeExport%d : register(b7) {\n\tint4 xe_export_target;\n};\n", st.exports);
    }
    for (isize i = 0; i < res.len; i++) {
        sb.str(res[i]);
        if (i + 1 < res.len) sb.byte('\n');
    }
    if (dx10 && st.exporter) sb.str(DX10_EXPORT_MAIN);
    res.free_all();
    *out = sb.view();
    return true;
}

// A DXIL profile (vs_6_0) as its shader model 5.0 one (vs_5_0), or 4.0 (without hull, domain and compute shaders).
Str dxbc_profile(Str profile, bool dx10) {
    if (dx10) {
        if (str_has_prefix(profile, "ds_") || str_has_prefix(profile, "cs_")) return S("vs_4_0");
        return afmt("%s_4_0", str_to(profile, 2));
    }
    if (str_has_suffix(profile, "_6_0")) return afmt("%s_5_0", str_to(profile, profile.n - 4));
    return profile;
}

// The DXBC container of a shader model 5.0 module: magic, size, a shader part (SHDR / SHEX) and its reflection (RDEF:
// the Direct3D 11 device binds by it).
Str dxbc_check_container(Slice<u8> c) {
    if (c.len < 32 || memcmp(c.data, "DXBC", 4) != 0) return S("not a DXBC container");
    if ((isize)le32_at(c.data + 24) != c.len) return S("container size mismatch");
    isize n = (isize)le32_at(c.data + 28);
    if (32 + 4 * n > c.len) return S("bad part table");
    bool shader = false, rdef = false;
    for (isize k = 0; k < n; k++) {
        isize o = (isize)le32_at(c.data + 32 + 4 * k);
        if (o + 8 > c.len) return S("bad part offset");
        const u8 *p = c.data + o;
        if (!memcmp(p, "SHDR", 4) || !memcmp(p, "SHEX", 4)) shader = true;
        else if (!memcmp(p, "RDEF", 4)) rdef = true;
    }
    if (!shader) return S("no shader part");
    if (!rdef) return S("no reflection part");
    return S("");
}

// ---- D3DCompile (d3dcompiler_47.dll: the fxc compiler; in System32 from Windows 8.1, else beside shaderpack.exe) ----

#if defined(_WIN32)
namespace {
struct ID3DBlob_Vtbl {
    HRESULT(WINAPI *QueryInterface)(void *self, const void *riid, void **out);
    ULONG(WINAPI *AddRef)(void *self);
    ULONG(WINAPI *Release)(void *self);
    void *(WINAPI *GetBufferPointer)(void *self);
    SIZE_T(WINAPI *GetBufferSize)(void *self);
};
struct ID3DBlob {
    ID3DBlob_Vtbl *vtbl;
};
typedef HRESULT(WINAPI *D3DCompile_Proc)(const void *src, SIZE_T size, const char *name, const void *defines, void *include,
                                         const char *entry, const char *target, UINT flags1, UINT flags2, ID3DBlob **code,
                                         ID3DBlob **errors);
INIT_ONCE g_dxbc_once = INIT_ONCE_STATIC_INIT;
D3DCompile_Proc g_dxbc_compile;
const char *g_dxbc_error;

BOOL CALLBACK dxbc_open(PINIT_ONCE, PVOID, PVOID *) {
    HMODULE lib = LoadLibraryW(L"d3dcompiler_47.dll");
    if (!lib) {
        g_dxbc_error = "d3dcompiler_47.dll is not installed (it ships with Windows 8.1 and later; put it beside shaderpack.exe)";
        return TRUE;
    }
    FARPROC sym = GetProcAddress(lib, "D3DCompile");
    if (!sym) {
        g_dxbc_error = "d3dcompiler_47.dll has no D3DCompile";
        return TRUE;
    }
    g_dxbc_compile = (D3DCompile_Proc)(void *)sym;
    return TRUE;
}
} // namespace

// "" when the compiler can be used, else why not. D3DCompile is safe to call from several threads.
Str dxbc_compiler_error() {
    InitOnceExecuteOnce(&g_dxbc_once, dxbc_open, nullptr, nullptr);
    return g_dxbc_error ? S(g_dxbc_error) : S("");
}

// Compiles one module: its DXBC container (a heap buffer), or false and the compiler's diagnostics.
static bool dxbc_compile(Str text, Str profile, Str entry, Str name, u32 flags, Slice<u8> *code, Str *err) {
    *code = {};
    *err = dxbc_compiler_error();
    if (err->n > 0) return false;
    ID3DBlob *blob = nullptr, *errors = nullptr;
    HRESULT hr = g_dxbc_compile(text.p, (SIZE_T)text.n, str_cstr(name), nullptr, nullptr, str_cstr(entry), str_cstr(profile),
                                flags, 0, &blob, &errors);
    if (errors) {
        const char *p = (const char *)errors->vtbl->GetBufferPointer(errors);
        isize n = (isize)errors->vtbl->GetBufferSize(errors);
        if (hr < 0 || !blob) *err = str_clone(Str{p, tmin<isize>(n, 600)});
        errors->vtbl->Release(errors);
    }
    if (hr < 0 || !blob) {
        if (blob) blob->vtbl->Release(blob);
        if (err->n == 0) *err = afmt("D3DCompile failed: %08x", (u32)hr);
        return false;
    }
    const u8 *p = (const u8 *)blob->vtbl->GetBufferPointer(blob);
    isize n = (isize)blob->vtbl->GetBufferSize(blob);
    u8 *copy = (u8 *)mem_alloc(n ? (size_t)n : 1);
    memcpy(copy, p, (size_t)n);
    blob->vtbl->Release(blob);
    *code = Slice<u8>{copy, n};
    return true;
}
#else
// the Direct3D 11 pack is built on Windows only (d3dcompiler_47.dll)
Str dxbc_compiler_error() { return S("the Direct3D 11 shader pack is built on Windows only (d3dcompiler_47.dll)"); }

static bool dxbc_compile(Str, Str, Str, Str, u32, Slice<u8> *code, Str *err) {
    *code = {};
    *err = dxbc_compiler_error();
    return false;
}
#endif

// One module of the pool (dxil_compile_module for --dxbc): the text in shader model 5.0 form, compiled by D3DCompile,
// cached by the compiler, its flags, the profile and the text (as --dxil caches by DXC's version).
void dxbc_compile_module(Dxil_Compile_Pool *pool, isize i) {
    Dxil_Module *m = &pool->modules[i];
    Str text, cerr;
    // a pixel shader in shader model 4.0 is for cards that need every instruction saved: fxc may join multiplications and
    // additions there (never in a vertex shader: passes over the same geometry must meet the same depths), and negates in
    // the instructions themselves unless that fails (below)
    const bool light = pool->dx10 && str_has_prefix(m->profile, "ps_");
    const u32 flags = light ? DXBC_COMPILE_FLAGS & ~D3DCOMPILE_IEEE_STRICTNESS : DXBC_COMPILE_FLAGS;
    bool flips = !light;
again:
    if (!dxbc_module(m->text, m->profile, pool->dx10, flips, &text, &cerr)) {
        m->error = afmt("shader model %s: %s", pool->dx10 ? "4.0" : "5.0", cerr);
        return;
    }
    Str profile = dxbc_profile(m->profile, pool->dx10);
    Buf key_text = {};
    key_text.str(pool->dxc_version);
    key_text.byte(0);
    sb_fmt(&key_text, "%08x", flags);
    key_text.byte(0);
    key_text.str(profile);
    key_text.byte(0);
    key_text.str(m->entry);
    key_text.byte(0);
    key_text.str(text);
    Xxh128 h = xxh3_128(key_text.b.data, (size_t)key_text.b.len);
    key_text.b.free_all();
    Str cache_path = tfmt("%s/cache/%016x%016x.dxbc", pool->work, h.hi, h.lo);
    Str src = tfmt("%s/hlsl/%d.hlsl", pool->work, i);
    Str out = tfmt("%s/dxil/%d.dxbc", pool->work, i);
    write_file(src, text);
    if (!opts.rebuild) {
        Array<u8> data;
        if (read_entire_file(cache_path, &data)) {
            m->code = data.slice();
            m->cached = true;
            free((void *)text.p);
            return;
        }
    }
    Slice<u8> code;
    Str err;
    bool ok = dxbc_compile(text, profile, m->entry, src, flags, &code, &err);
    free((void *)text.p);
    if (!ok && !flips) {
        flips = true;
        goto again;
    }
    if (!ok) {
        m->error = err;
        return;
    }
    m->code = code;
    write_entire_file(out, code.data, code.len);
    write_entire_file(cache_path, code.data, code.len);
}
