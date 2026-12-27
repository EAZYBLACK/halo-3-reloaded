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
//   - a memory exporting compute shader is a vertex shader too: instance i of vertex v draws the i-th word invocation v
//     writes to one range as a point of an integer render target. The name of its cbuffer b7, XeExport<n>, tells the
//     device the most words an invocation writes;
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

// (without branches: fxc copies it into every place that exports)
static const char DX10_EXPORT[] =
    "static int xe_export_count = 0;\n"
    "static int xe_export_instance = 0;\n"
    "static uint xe_export_word = 0u;\n"
    "static uint xe_export_address = 0xFFFFFFFFu;\n"
    "void xe_export_point(uint entry, uint address, uint value) {\n"
    "\tbool ours = int(entry) == xe_export_target.x;\n"
    "\tbool hit = ours && (xe_export_count == xe_export_instance);\n"
    "\txe_export_word = hit ? value : xe_export_word;\n"
    "\txe_export_address = hit ? address : xe_export_address;\n"
    "\txe_export_count += ours ? 1 : 0;\n"
    "}\n";

static const char DX10_EXPORT_MAIN[] =
    "struct XeExportPoint {\n"
    "\tnointerpolation uint word : XEEXPORTWORD;\n"
    "\tfloat4 position : SV_Position;\n"
    "};\n"
    "XeExportPoint main(uint xe_vertex_id : SV_VertexID, uint xe_instance_id : SV_InstanceID) {\n"
    "\txe_export_instance = int(xe_instance_id);\n"
    "\txe_main(uint3(xe_vertex_id, 0u, 0u));\n"
    "\tint i = int(xe_export_address >> 2u) - xe_export_target.y;\n"
    "\tint row = int(uint(i) / uint(xe_export_target.z));\n"
    "\tfloat2 at = (float2(float(i - (row * xe_export_target.z)), float(row)) + 0.5) * float2(2.0, -2.0);\n"
    "\tat = float2(-1.0, 1.0) + (at / float2(xe_export_target.zw));\n"
    "\tXeExportPoint o;\n"
    "\to.word = xe_export_word;\n"
    "\to.position = float4(xe_export_address == 0xFFFFFFFFu ? (float2)-3.0 : at, 0.0, 1.0);\n"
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
    int exports;   // the places that export (up to four words each)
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
    if (str_has_prefix(left, "float t") && (str_has_prefix(value, "rsqrt(") || str_has_prefix(value, "1.0 / ") || str_has_prefix(value, "log2(")))
        return tfmt("\t%s = clamp(%s, -3.402823e38, 3.402823e38);", left, value);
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
        line = st->exporter ? S(DX10_EXPORT) : S("void xe_export_point(uint entry, uint address, uint value) {}");
    }
    // xe_memexport_write's four buffers: the entry picks the target
    if (str_eq(body, "[branch] if (entry == 0u) xe_memexport_buffers[0].Store(address, value);")) {
        line = S("\txe_export_point(entry, address, value);");
    } else if (str_contains(line, "xe_memexport_buffers[")) {
        if (str_has_prefix(body, "else ") && str_has_suffix(body, "].Store(address, value);")) return false;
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

// The Direct3D 12 module text in shader model 5.0 or 4.0 form (see the top); err when it cannot be (more textures or samplers
// than the device binds).
bool dxbc_module(Str text, Str profile, bool dx10, Str *out, Str *err) {
    *out = {};
    *err = {};
    Array<Str> lines = str_split(text, "\n");
    Array<Str> res = {};
    res.reserve(lines.len + 64);
    Map<Str, isize> tex = {};
    Map<Str, Str> element_temps = {}; // a temporary with an element, or its stream: the element's number
    Map<Str, isize> elements = {};    // the elements fetched, in the order of their views
    isize stream_line = -1;
    int nsmp = 0;
    bool ok = true;
    Dx10_State st = {};
    st.exporter = str_has_prefix(profile, "cs_");
    if (dx10)
        for (Str line : lines)
            if (str_contains(line, "xe_memexport_store(")) st.exports += 1;
    if (st.exports > 0) st.exports -= 1; // (the function itself)
    for (Str line : lines) {
        Str trimmed = str_trim_space(line);
        if (str_has_prefix(line, "#define XE_ROOT_SIGNATURE") || str_eq(trimmed, "[RootSignature(XE_ROOT_SIGNATURE)]")) continue;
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
        // `uint4 tE = xe_element[K];` and `uint tS = tE.x & 15u;`: stream tS is element K's
        {
            Str t = str_trim_space(line);
            isize e = str_index(t, " = xe_element[");
            if (e > 0 && str_has_prefix(t, "uint4 t") && str_has_suffix(t, "];")) {
                isize from = e + (isize)strlen(" = xe_element[");
                element_temps.set(str_sub(t, (isize)strlen("uint4 "), e), str_sub(t, from, t.n - 2));
            } else if (str_has_prefix(t, "uint t") && str_has_suffix(t, ".x & 15u;")) {
                isize eq = str_index(t, " = ");
                if (eq > 0)
                    if (Str *element = element_temps.find(str_sub(t, eq + 3, t.n - (isize)strlen(".x & 15u;"))))
                        element_temps.set(str_sub(t, (isize)strlen("uint "), eq), *element);
            }
        }
        // vertex stream loads: xe_vertex_streams[tS].Load(a) -> xe_vertex_elementK.Load(a)
        for (;;) {
            isize k = str_index(line, "xe_vertex_streams[");
            if (k < 0) break;
            isize start = k + (isize)strlen("xe_vertex_streams[");
            isize close = str_index_byte(str_from(line, start), ']');
            Str *element = close < 0 ? nullptr : element_temps.find(str_sub(line, start, start + close));
            Str rest = close < 0 ? Str{} : str_from(line, start + close);
            if (element == nullptr || !str_has_prefix(rest, "].Load(") || !str_has_suffix(rest, ");")) {
                *err = S("a vertex stream access of another form");
                ok = false;
                break;
            }
            if (elements.find(*element) == nullptr) elements.set(*element, elements.len());
            Str address = str_sub(rest, (isize)strlen("].Load("), rest.n - 2);
            line = tfmt(dx10 ? "%sxe_vertex_element%s.Load((%s) >> 2u);" : "%sxe_vertex_element%s.Load(%s);", str_to(line, k),
                        *element, address);
        }
        if (!ok) break;
        Str ind = indent_of(line);
        Str body = str_from(line, ind.n);
        // `T tN = -(E);` / `T tN = -tM;` -> a sign flip (no negate modifier for fxc to misplace)
        if (str_has_prefix(body, "float") && str_has_suffix(body, ";")) {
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
        res[stream_line] = str_temp_clone(sb.view());
        sb.b.free_all();
    }
    lines.free_all();
    tex.free_all();
    element_temps.free_all();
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
    if (dx10) {
        sb.str(DX10_PRELUDE);
        if (!str_has_prefix(profile, "ps_") && !st.exporter)
            sb.str("cbuffer XeViewport : register(b8) {\n\tfloat4 xe_viewport;\n};\n");
        if (str_has_prefix(profile, "ds_")) {
            sb_fmt(&sb, "#define XE_SEGMENTS %d\n", DX10_SEGMENTS);
            sb.str(DX10_GRID);
        }
        // the entry drawn, its first word, the target's width and height
        if (st.exporter) sb_fmt(&sb, "cbuffer XeExport%d : register(b7) {\n\tint4 xe_export_target;\n};\n", st.exports * 4);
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
static bool dxbc_compile(Str text, Str profile, Str entry, Str name, Slice<u8> *code, Str *err) {
    *code = {};
    *err = dxbc_compiler_error();
    if (err->n > 0) return false;
    ID3DBlob *blob = nullptr, *errors = nullptr;
    HRESULT hr = g_dxbc_compile(text.p, (SIZE_T)text.n, str_cstr(name), nullptr, nullptr, str_cstr(entry), str_cstr(profile),
                                DXBC_COMPILE_FLAGS, 0, &blob, &errors);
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

static bool dxbc_compile(Str, Str, Str, Str, Slice<u8> *code, Str *err) {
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
    if (!dxbc_module(m->text, m->profile, pool->dx10, &text, &cerr)) {
        m->error = afmt("shader model %s: %s", pool->dx10 ? "4.0" : "5.0", cerr);
        return;
    }
    Str profile = dxbc_profile(m->profile, pool->dx10);
    Buf key_text = {};
    key_text.str(pool->dxc_version);
    key_text.byte(0);
    sb_fmt(&key_text, "%08x", DXBC_COMPILE_FLAGS);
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
    bool ok = dxbc_compile(text, profile, m->entry, src, &code, &err);
    free((void *)text.p);
    if (!ok) {
        m->error = err;
        return;
    }
    m->code = code;
    write_entire_file(out, code.data, code.len);
    write_entire_file(cache_path, code.data, code.len);
}
