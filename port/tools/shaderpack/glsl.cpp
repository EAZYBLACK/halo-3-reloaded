// shaderpack --glsl: the shader pack for OpenGL. The version 4 pack's layout (dxil.cpp: the same translation, tables,
// keys and helpers) with module format 'GLSL': the HLSL of the Direct3D 12 pack rewritten as GLSL 3.30 (glsl_module), so
// the driver compiles it and no compiler is needed here. The rewriting parses each statement of the generated HLSL and
// types its expressions, because GLSL has no scalar to vector conversion on assignment, no vector comparison operators
// and no C casts; a form it does not know stops the build.
//
// A module has no #version line: the OpenGL device (port/sdk/d3d/gl_backend.cpp) puts it in front, with these macros:
//   XE_VARYINGS       fragment: the interface locations (bits) the stage before it writes; the others read zero
//   XE_GEOMETRY       vertex, fragment: a geometry shader stands between them (its outputs have names of their own)
//   XE_LOC<l>         layout(location = ...) of interface location l where the stages before the rasterizer and the
//                     fragment shader are programs of their own (separate shader objects), else nothing
//   XE_SEPARATE       they are: gl_PerVertex is declared again, as such programs must
//   XE_CLIP_CONTROL   glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE) is on; else the last stage before the rasterizer takes
//                     z to -w..w. It always flips y: row 0 of a render target is Direct3D's top row
//   XE_POINTS         fragment: the draw is a point list (gl_PointCoord counts)
//   XE_STREAMS        vertex: the vertex streams that can be bound (4 or 16), a texture unit each
//   XE_HALF_PACKING   packHalf2x16 / unpackHalf2x16 are there (GLSL 4.20, ARB_shading_language_packing)
//   XE_STORAGE        storage buffers are there: memory exports write (GLSL 4.30), else they do nothing, except with
//   XE_EXPORT_POINTS  compute, compiled as a vertex shader: instance i of vertex v draws the i-th word invocation v writes
//                     to one range as a point of an integer render target
//   XE_TESS_LEVEL     tessellation evaluation, compiled as a vertex shader: instance p draws patch p as a grid of that
//                     many segments an edge, for drivers without a tessellator
//   XE_RECTS          vertex, without geometry shaders (OpenGL 3.1): instance r draws the r-th rectangle of a rectangle
//                     list as a strip of four; uniform xe_rect: the first one's three vertices, and the step to the next's
//   XE_VIEWPORT       the last stage before the rasterizer moves the picture to the exact viewport (viewports are whole
//                     pixels before OpenGL 4.1): uniform xe_viewport, scale and offset
// Names the device binds by:
//   uniform blocks    XeSystem, XeFloatVS, XeFloatPS, XeBoolLoop, XeFetch, XeVertexFetch (std140, xenos_spirv_abi.h)
//   samplers          xe_tf<fetch>_<2d|3d|cube|stacked>_s<variant>: OpenGL binds a texture and its sampler as one
//   vertex streams    xe_vertex_stream<s>, usamplerBuffer over GL_R32UI
//   memory exports    storage blocks XeExport<e>
#define TOOL_LIBRARY // shaderpack's entry point is in main.cpp
#include "shaderpack.h"
#include "../xenos_spirv/hlsl_text.h"

namespace {

enum G_Base : u8 { G_Void, G_Bool, G_Int, G_Uint, G_Float };
struct G_Type {
    G_Base base;
    u8 n;
};
struct G_Var {
    G_Type type; // an array's: its elements'
    bool array;
};
struct G_Expr {
    G_Type type;
    Str s;
    bool array;
};

const G_Type VOID_T = {G_Void, 0};
const G_Type BOOL_T = {G_Bool, 1}, INT_T = {G_Int, 1}, UINT_T = {G_Uint, 1}, FLOAT_T = {G_Float, 1};

bool same_type(G_Type a, G_Type b) { return a.base == b.base && a.n == b.n; }

Str type_name(G_Type t) {
    static const char *const scalar[5] = {"void", "bool", "int", "uint", "float"};
    static const char *const vec[5] = {"", "bvec", "ivec", "uvec", "vec"};
    return t.n <= 1 ? S(scalar[t.base]) : tfmt("%s%d", vec[t.base], (int)t.n);
}

// the HLSL type `s` names
bool parse_type(Str s, G_Type *out) {
    static const struct {
        const char *name;
        G_Base base;
    } bases[4] = {{"bool", G_Bool}, {"int", G_Int}, {"uint", G_Uint}, {"float", G_Float}};
    if (str_eq(s, "void")) {
        *out = VOID_T;
        return true;
    }
    for (auto &b : bases) {
        if (!str_has_prefix(s, b.name)) continue;
        Str rest = str_from(s, (isize)strlen(b.name));
        if (rest.n == 0) {
            *out = G_Type{b.base, 1};
            return true;
        }
        if (rest.n == 1 && rest.p[0] >= '2' && rest.p[0] <= '4') {
            *out = G_Type{b.base, (u8)(rest.p[0] - '0')};
            return true;
        }
    }
    return false;
}

// words GLSL keeps for itself that the HLSL uses as names
Str rename_word(Str s) {
    static const char *const words[] = {"layout", "sample", "half", "fixed", "common", "active", "filter", "input", "output", "packed", "buffer", "patch"};
    for (const char *w : words)
        if (str_eq(s, w)) return tfmt("%s_", s);
    return s;
}

struct G_Pair {
    Str name;
    const char *sampler_type;
};

enum G_Token : u8 { T_End, T_Word, T_Number, T_Symbol };

struct Glsl {
    // the line being read
    Str line;
    isize at;
    G_Token kind;
    Str token;
    Map<Str, G_Var> vars;
    Array<G_Pair> samplers;
    Str error;
    u32 outputs, inputs; // the interface locations main writes / reads
    u32 colors;
    bool vertex_streams, memexport, clip, point_size, half_used, or_used;

    void fail_at(const char *what) {
        if (error.n == 0) error = afmt("%s at `%s` in `%s`", what, token, str_trim_space(line));
    }
    bool ok() const { return error.n == 0; }

    void next() {
        while (at < line.n && (line.p[at] == ' ' || line.p[at] == '\t')) at++;
        if (at >= line.n || (line.p[at] == '/' && at + 1 < line.n && line.p[at + 1] == '/')) {
            kind = T_End;
            token = {};
            return;
        }
        const isize start = at;
        const char c = line.p[at];
        auto word = [](char x) { return (x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z') || (x >= '0' && x <= '9') || x == '_'; };
        if (c >= '0' && c <= '9') {
            kind = T_Number;
            while (at < line.n && (word(line.p[at]) || line.p[at] == '.')) at++;
        } else if (word(c)) {
            kind = T_Word;
            while (at < line.n && word(line.p[at])) at++;
        } else {
            kind = T_Symbol;
            static const char *const two[] = {"<<", ">>", "<=", ">=", "==", "!=", "&&", "||"};
            at++;
            for (const char *t : two)
                if (at < line.n && c == t[0] && line.p[at] == t[1]) {
                    at++;
                    break;
                }
        }
        token = str_sub(line, start, at);
    }
    void start(Str l) {
        line = l;
        at = 0;
        next();
    }
    bool is(const char *s) const { return kind != T_End && str_eq(token, s); }
    bool take(const char *s) {
        if (!is(s)) return false;
        next();
        return true;
    }
    void expect(const char *s) {
        if (!take(s)) fail_at(str_cstr(tfmt("expected %s", s)));
    }

    // ---- expressions ----

    G_Expr convert(G_Expr e, G_Type to) {
        if (same_type(e.type, to)) return e;
        if (e.type.n != to.n && e.type.n != 1) fail_at("a conversion between vectors of different sizes");
        return G_Expr{to, tfmt("%s(%s)", type_name(to), e.s), false};
    }
    static G_Base common_base(G_Base a, G_Base b) { return a > b ? a : b; }

    // both operands with one base type, scalars kept
    G_Type unify(G_Expr *a, G_Expr *b) {
        const G_Base base = common_base(a->type.base, b->type.base);
        *a = convert(*a, G_Type{base, a->type.n});
        *b = convert(*b, G_Type{base, b->type.n});
        if (a->type.n != b->type.n && a->type.n != 1 && b->type.n != 1) fail_at("operands of different sizes");
        return G_Type{base, tmax(a->type.n, b->type.n)};
    }

    G_Expr binary(Str op, G_Expr a, G_Expr b) {
        if (str_eq(op, "&&") || str_eq(op, "||"))
            return G_Expr{BOOL_T, tfmt("(%s %s %s)", convert(a, BOOL_T).s, op, convert(b, BOOL_T).s), false};
        if (str_eq(op, "<<") || str_eq(op, ">>")) return G_Expr{a.type, tfmt("(%s %s %s)", a.s, op, b.s), false};
        G_Type t = unify(&a, &b);
        static const struct {
            const char *op, *function;
        } compare[6] = {{"<", "lessThan"}, {">", "greaterThan"}, {"<=", "lessThanEqual"}, {">=", "greaterThanEqual"}, {"==", "equal"}, {"!=", "notEqual"}};
        for (auto &c : compare) {
            if (!str_eq(op, c.op)) continue;
            if (t.n == 1) return G_Expr{BOOL_T, tfmt("(%s %s %s)", a.s, op, b.s), false};
            return G_Expr{G_Type{G_Bool, t.n}, tfmt("%s(%s, %s)", c.function, convert(a, t).s, convert(b, t).s), false};
        }
        return G_Expr{t, tfmt("(%s %s %s)", a.s, op, b.s), false};
    }

    static int precedence(Str op) {
        static const struct {
            const char *op;
            int level;
        } levels[] = {{"||", 1}, {"&&", 2}, {"|", 3}, {"^", 4}, {"&", 5}, {"==", 6}, {"!=", 6}, {"<", 7}, {">", 7}, {"<=", 7},
                      {">=", 7}, {"<<", 8}, {">>", 8}, {"+", 9}, {"-", 9}, {"*", 10}, {"/", 10}, {"%", 10}};
        for (auto &l : levels)
            if (str_eq(op, l.op)) return l.level;
        return 0;
    }

    G_Expr expression() {
        G_Expr c = operators(1);
        if (!is("?")) return c;
        next();
        G_Expr a = expression();
        expect(":");
        G_Expr b = expression();
        G_Type t = unify(&a, &b);
        return G_Expr{t, tfmt("(%s ? %s : %s)", convert(c, BOOL_T).s, convert(a, t).s, convert(b, t).s), false};
    }

    G_Expr operators(int level) {
        G_Expr a = unary();
        while (ok() && kind == T_Symbol) {
            const Str op = token;
            const int p = precedence(op);
            if (p < level || p == 0) break;
            next();
            a = binary(op, a, operators(p + 1));
        }
        return a;
    }

    G_Expr unary() {
        if (take("-")) {
            G_Expr e = unary();
            e.s = tfmt("(-%s)", e.s);
            return e;
        }
        if (take("!")) {
            G_Expr e = unary();
            if (e.type.n > 1) return G_Expr{e.type, tfmt("not(%s)", e.s), false};
            return G_Expr{BOOL_T, tfmt("(!%s)", convert(e, BOOL_T).s), false};
        }
        if (is("(")) { // a cast or parentheses
            const isize saved_at = at;
            const Str saved_token = token;
            next();
            G_Type t;
            if (kind == T_Word && parse_type(token, &t)) {
                next();
                if (take(")")) return convert(unary(), t);
            }
            at = saved_at;
            token = saved_token;
            kind = T_Symbol;
            next();
            G_Expr e = expression();
            expect(")");
            return postfix(e);
        }
        return postfix(primary());
    }

    Array<G_Expr> arguments() {
        Array<G_Expr> args = {};
        expect("(");
        while (ok() && !is(")")) {
            args.push(expression());
            if (!take(",")) break;
        }
        expect(")");
        return args;
    }

    G_Expr call(const char *name, G_Type result, const Array<G_Expr> &args) {
        Str s = tfmt("%s(", name);
        for (isize i = 0; i < args.len; i++) s = tfmt("%s%s%s", s, i ? ", " : "", args[i].s);
        return G_Expr{result, tfmt("%s)", s), false};
    }

    G_Expr function(Str name, Array<G_Expr> a) {
        const G_Type t0 = a.len > 0 ? a[0].type : VOID_T;
        G_Type t;
        if (parse_type(name, &t)) { // a constructor
            return call(str_cstr(type_name(t)), t, a);
        }
        if (str_eq(name, "asfloat")) {
            if (t0.base == G_Float) return a[0];
            return call(t0.base == G_Int ? "intBitsToFloat" : "uintBitsToFloat", G_Type{G_Float, t0.n}, a);
        }
        if (str_eq(name, "asuint")) {
            if (t0.base == G_Uint) return a[0];
            if (t0.base == G_Int) return convert(a[0], G_Type{G_Uint, t0.n});
            return call("floatBitsToUint", G_Type{G_Uint, t0.n}, a);
        }
        if (str_eq(name, "select")) {
            if (a.len != 3) fail_at("select's arguments");
            if (!ok()) return a[0];
            const G_Type v = {common_base(a[1].type.base, a[2].type.base), t0.n};
            return G_Expr{v, tfmt("mix(%s, %s, %s)", convert(a[2], v).s, convert(a[1], v).s, a[0].s), false};
        }
        if (str_eq(name, "or")) {
            if (t0.n != 4) fail_at("or of another size");
            or_used = true;
            return call("xe_or", t0, a);
        }
        if (str_eq(name, "any") || str_eq(name, "all")) return call(str_cstr(name), BOOL_T, a);
        if (str_eq(name, "isnan")) return call("isnan", G_Type{G_Bool, t0.n}, a);
        if (str_eq(name, "dot") || str_eq(name, "length")) return call(str_cstr(name), FLOAT_T, a);
        if (str_eq(name, "saturate")) return G_Expr{t0, tfmt("clamp(%s, 0.0, 1.0)", a[0].s), false};
        if (str_eq(name, "f16tof32")) {
            half_used = true;
            return call("xe_half_to_float", FLOAT_T, a);
        }
        if (str_eq(name, "f32tof16")) {
            half_used = true;
            return call("xe_float_to_half", UINT_T, a);
        }
        static const struct {
            const char *hlsl, *glsl;
        } same[] = {{"frac", "fract"}, {"rsqrt", "inversesqrt"}, {"ddx", "dFdx"}, {"ddy", "dFdy"}, {"abs", "abs"}, {"floor", "floor"},
                    {"trunc", "trunc"}, {"exp2", "exp2"}, {"log2", "log2"}, {"sqrt", "sqrt"}, {"sin", "sin"}, {"cos", "cos"}, {"normalize", "normalize"}};
        for (auto &f : same)
            if (str_eq(name, f.hlsl)) return call(f.glsl, t0, a);
        if (str_eq(name, "min") || str_eq(name, "max") || str_eq(name, "clamp") || str_eq(name, "lerp")) {
            // the first argument is the widest; the others may stay scalars
            G_Type w = t0;
            for (const G_Expr &e : a) w = G_Type{common_base(w.base, e.type.base), tmax(w.n, e.type.n)};
            a[0] = convert(a[0], w);
            for (isize i = 1; i < a.len; i++) a[i] = convert(a[i], G_Type{w.base, a[i].type.n});
            if (str_eq(name, "clamp") && a[1].type.n != a[2].type.n) a[1] = convert(a[1], w), a[2] = convert(a[2], w);
            if (str_eq(name, "lerp")) a[1] = convert(a[1], w);
            return call(str_eq(name, "lerp") ? "mix" : str_cstr(name), w, a);
        }
        static const struct {
            const char *name;
            G_Type result, args[3];
        } own[] = {
            {"xe_ubfe", UINT_T, {UINT_T, UINT_T, UINT_T}},
            {"xe_sbfe", INT_T, {UINT_T, UINT_T, UINT_T}},
            {"xe_endian_swap", {G_Uint, 4}, {{G_Uint, 4}, UINT_T, VOID_T}},
            {"xe_vfetch_decode", {G_Float, 4}, {{G_Uint, 4}, {G_Uint, 4}, {G_Float, 4}}},
            {"xe_pwl_gamma_to_linear", {G_Float, 4}, {{G_Float, 4}, VOID_T, VOID_T}},
            {"xe_memexport_store", VOID_T, {{G_Uint, 4}, {G_Float, 4}, UINT_T}},
            {"xe_memexport_write", VOID_T, {UINT_T, UINT_T, UINT_T}},
        };
        for (auto &f : own) {
            if (!str_eq(name, f.name)) continue;
            for (isize i = 0; i < a.len && i < 3; i++) a[i] = convert(a[i], f.args[i]);
            return call(f.name, f.result, a);
        }
        fail_at(str_cstr(tfmt("the function %s", name)));
        return G_Expr{FLOAT_T, S("0.0"), false};
    }

    G_Expr primary() {
        if (kind == T_Number) {
            Str n = token;
            next();
            if (str_has_suffix(n, "u")) return G_Expr{UINT_T, n, false};
            if (!str_has_prefix(n, "0x") && str_index_byte(n, '.') >= 0) return G_Expr{FLOAT_T, n, false};
            return G_Expr{INT_T, n, false};
        }
        if (kind != T_Word) {
            fail_at("an expression");
            return G_Expr{FLOAT_T, S("0.0"), false};
        }
        const Str name = token;
        next();
        if (str_eq(name, "true") || str_eq(name, "false")) return G_Expr{BOOL_T, name, false};
        if (is("(")) return function(name, arguments());
        if (str_has_prefix(name, "xe_tf") && is(".")) return texture(name);
        if (str_eq(name, "xe_vertex_streams")) { // xe_vertex_streams[s].Load(address)
            vertex_streams = true;
            expect("[");
            G_Expr s = convert(expression(), UINT_T);
            expect("]");
            expect(".");
            expect("Load");
            Array<G_Expr> a = arguments();
            return G_Expr{UINT_T, tfmt("xe_stream_load(%s, %s)", s.s, a.len ? convert(a[0], UINT_T).s : S("0u")), false};
        }
        if (str_eq(name, "xe_memexport_buffers")) { // xe_memexport_buffers[e].Store(address, value)
            expect("[");
            const Str e = token;
            next();
            expect("]");
            expect(".");
            expect("Store");
            Array<G_Expr> a = arguments();
            if (a.len != 2) fail_at("Store's arguments");
            if (!ok()) return G_Expr{VOID_T, S(""), false};
            return G_Expr{VOID_T, tfmt("XE_EXPORT_STORE%s(%s, %s)", e, convert(a[0], UINT_T).s, convert(a[1], UINT_T).s), false};
        }
        if (str_eq(name, "xe_in")) {
            expect(".");
            const Str m = token;
            next();
            if (str_eq(m, "position")) return G_Expr{G_Type{G_Float, 4}, S("gl_FragCoord"), false};
            if (str_eq(m, "point_coord")) return G_Expr{G_Type{G_Float, 2}, S("XE_POINT_COORD"), false};
            isize l = -1;
            if (!str_has_prefix(m, "l") || !parse_int(str_from(m, 1), &l) || l < 0 || l > 27) fail_at("an input");
            inputs |= 1u << (l & 31);
            return G_Expr{G_Type{G_Float, 4}, tfmt("xe_in%d", l), false};
        }
        static const struct {
            const char *hlsl, *glsl;
            G_Type type;
        } builtins[] = {{"xe_vertex_id", "XE_VERTEX_ID", UINT_T},
                        {"xe_front_face", "gl_FrontFacing", BOOL_T},
                        {"xe_domain", "XE_TESS_COORD", {G_Float, 3}},
                        {"xe_primitive_id", "uint(XE_PATCH)", UINT_T},
                        {"xe_global_id", "XE_INVOCATION", {G_Uint, 3}}};
        for (auto &b : builtins)
            if (str_eq(name, b.hlsl)) return G_Expr{b.type, S(b.glsl), false};
        if (G_Var *v = vars.find(name)) return G_Expr{v->type, rename_word(name), v->array};
        fail_at(str_cstr(tfmt("the name %s", name)));
        return G_Expr{FLOAT_T, S("0.0"), false};
    }

    // xe_tf3_2d.SampleLevel(xe_tf3_sampler1, coordinates, lod)
    G_Expr texture(Str name) {
        next(); // .
        const Str method = token;
        next();
        expect("(");
        const Str sampler = token;
        next();
        const isize v = str_last_index(sampler, "_sampler");
        if (v < 0) fail_at("a sampler");
        Array<G_Expr> a = {};
        while (ok() && take(",")) a.push(expression());
        expect(")");
        if (!ok()) return G_Expr{G_Type{G_Float, 4}, S("vec4(0.0)"), false};
        const Str pair = tfmt("%s_s%s", name, str_from(sampler, v + (isize)strlen("_sampler")));
        bool found = false;
        for (const G_Pair &p : samplers) found = found || str_eq(p.name, pair);
        if (!found) {
            const char *type = str_has_suffix(name, "_2d") ? "sampler2D" : str_has_suffix(name, "_3d") ? "sampler3D"
                             : str_has_suffix(name, "_cube") ? "samplerCube" : "sampler2DArray";
            samplers.push(G_Pair{pair, type});
        }
        static const struct {
            const char *hlsl, *glsl;
            isize args;
        } methods[4] = {{"Sample", "texture", 1}, {"SampleBias", "texture", 2}, {"SampleLevel", "textureLod", 2}, {"SampleGrad", "textureGrad", 3}};
        for (auto &m : methods) {
            if (!str_eq(method, m.hlsl) || a.len != m.args) continue;
            Str s = tfmt("%s(%s", m.glsl, pair);
            for (const G_Expr &e : a) s = tfmt("%s, %s", s, e.s);
            return G_Expr{G_Type{G_Float, 4}, tfmt("%s)", s), false};
        }
        fail_at(str_cstr(tfmt("the texture method %s", method)));
        return G_Expr{G_Type{G_Float, 4}, S("vec4(0.0)"), false};
    }

    G_Expr postfix(G_Expr e) {
        while (ok()) {
            if (take("[")) {
                G_Expr i = expression();
                expect("]");
                if (e.array) e = G_Expr{e.type, tfmt("%s[%s]", e.s, i.s), false};
                else e = G_Expr{G_Type{e.type.base, 1}, tfmt("%s[%s]", e.s, i.s), false};
            } else if (take(".")) {
                const Str m = token;
                next();
                for (isize i = 0; i < m.n; i++)
                    if (m.p[i] != 'x' && m.p[i] != 'y' && m.p[i] != 'z' && m.p[i] != 'w') fail_at("a member");
                if (m.n > 4 || e.type.n < 2) fail_at("a swizzle");
                e = G_Expr{G_Type{e.type.base, (u8)m.n}, tfmt("%s.%s", e.s, m), false};
            } else {
                break;
            }
        }
        return e;
    }

    // ---- statements ----

    // `xe_out.<member> = <expression>;`
    Str output() {
        expect(".");
        const Str m = token;
        next();
        expect("=");
        G_Expr e = expression();
        expect(";");
        if (!ok()) return S("");
        isize i = -1;
        if (str_eq(m, "position")) return tfmt("XE_POSITION(%s);", convert(e, G_Type{G_Float, 4}).s);
        if (str_eq(m, "clip_distance_0")) {
            clip = true;
            return tfmt("vec4 xe_clip0 = %s; gl_ClipDistance[0] = xe_clip0.x; gl_ClipDistance[1] = xe_clip0.y; gl_ClipDistance[2] = xe_clip0.z; gl_ClipDistance[3] = xe_clip0.w;", e.s);
        }
        if (str_eq(m, "clip_distance_1")) return tfmt("vec2 xe_clip1 = %s; gl_ClipDistance[4] = xe_clip1.x; gl_ClipDistance[5] = xe_clip1.y;", e.s);
        if (str_eq(m, "point_size")) {
            point_size = true;
            return tfmt("gl_PointSize = %s;", convert(e, FLOAT_T).s);
        }
        if (str_eq(m, "depth")) return tfmt("gl_FragDepth = %s;", convert(e, FLOAT_T).s);
        if (str_has_prefix(m, "oC") && parse_int(str_from(m, 2), &i) && i >= 0 && i < 4) {
            colors |= 1u << i;
            return tfmt("xe_color%d = %s;", i, convert(e, G_Type{G_Float, 4}).s);
        }
        if (str_has_prefix(m, "l") && parse_int(str_from(m, 1), &i) && i >= 0 && i < 28) {
            outputs |= 1u << i;
            return tfmt("xe_out%d = %s;", i, convert(e, G_Type{G_Float, 4}).s);
        }
        fail_at(str_cstr(tfmt("the output %s", m)));
        return S("");
    }

    // `<type> <name>[...] = ...;`, the type read
    Str declaration(G_Type t) {
        const Str name = token;
        next();
        if (take("[")) { // float4 r[64] = (float4[64])0;
            const Str count = token;
            next();
            expect("]");
            expect("=");
            vars.set(str_clone(name), G_Var{t, true});
            at = line.n;
            next();
            return tfmt("%s %s[%s]; for (int xe_i = 0; xe_i < %s; xe_i++) %s[xe_i] = %s(0);", type_name(t), name, count, count, name, type_name(t));
        }
        if (take(";")) {
            vars.set(str_clone(name), G_Var{t, false});
            return tfmt("%s %s;", type_name(t), rename_word(name));
        }
        expect("=");
        G_Expr e = expression();
        expect(";");
        vars.set(str_clone(name), G_Var{t, false});
        return tfmt("%s %s = %s;", type_name(t), rename_word(name), convert(e, t).s);
    }

    Str statement() {
        if (kind == T_End) return S("");
        if (take("[")) { // [loop], [branch], [unroll]
            next();
            expect("]");
        }
        if (take("precise")) {
            // (invariant gl_Position is GLSL 3.30's)
        }
        if (take("{")) return tfmt("{%s", rest(statement()));
        if (take("}")) {
            if (take("else")) {
                expect("{");
                return S("} else {");
            }
            if (take("while")) { // a do's
                at = line.n;
                next();
                return S("} while (false);");
            }
            return S("}");
        }
        if (take("else")) return tfmt("else %s", statement());
        if (take("do")) {
            expect("{");
            return S("do {");
        }
        if (is("if") || is("while") || is("switch")) {
            const Str word = token;
            next();
            expect("(");
            G_Expr c = expression();
            expect(")");
            const Str head = tfmt("%s (%s)", word, str_eq(word, "switch") ? c.s : convert(c, BOOL_T).s);
            if (take("{")) return tfmt("%s {", head);
            return tfmt("%s %s", head, statement());
        }
        if (take("case")) {
            const Str n = token;
            next();
            expect(":");
            expect("{");
            return tfmt("case %s: {", n);
        }
        if (take("default")) {
            expect(":");
            return S("default:");
        }
        static const char *const jumps[3] = {"break", "continue", "discard"};
        for (const char *w : jumps)
            if (take(w)) {
                expect(";");
                return tfmt("%s;", w);
            }
        if (take("return")) {
            if (take(";")) return S("return;");
            if (take("xe_out")) {
                expect(";");
                return S("return;");
            }
            G_Expr e = expression();
            expect(";");
            return tfmt("return %s;", e.s);
        }
        if (take("xe_out")) return output();
        G_Type t;
        if (kind == T_Word && parse_type(token, &t)) {
            next();
            return declaration(t);
        }
        G_Expr l = postfix(primary());
        if (take(";")) return tfmt("%s;", l.s);
        expect("=");
        G_Expr e = expression();
        expect(";");
        return tfmt("%s = %s;", l.s, convert(e, l.type).s);
    }
    static Str rest(Str s) { return s.n ? tfmt(" %s", s) : s; }

    // `<type> <name>(<type> <name>, ...) {`: a helper function's first line; false when the line is none
    bool function_header(Str *out) {
        G_Type t;
        if (kind != T_Word || !parse_type(token, &t)) return false;
        const isize saved = at;
        const Str saved_token = token;
        next();
        const Str name = token;
        next();
        if (!is("(")) {
            at = saved;
            token = saved_token;
            kind = T_Word;
            return false;
        }
        next();
        Str s = tfmt("%s %s(", type_name(t), name);
        for (int i = 0; ok() && !is(")"); i++) {
            G_Type p;
            if (!parse_type(token, &p)) fail_at("a parameter");
            next();
            vars.set(str_clone(token), G_Var{p, false});
            s = tfmt("%s%s%s %s", s, i ? ", " : "", type_name(p), rename_word(token));
            next();
            if (!take(",")) break;
        }
        expect(")");
        expect("{");
        *out = tfmt("%s) {", s);
        return true;
    }
};

// ---- the fixed text ----

const char GLSL_PRELUDE[] =
    "layout(std140) uniform XeSystem {\n"
    "\tvec4 xe_ndc_scale;\n"
    "\tvec4 xe_ndc_offset;\n"
    "\tvec4 xe_pixel_scale;\n"
    "\tuvec4 xe_alpha_test;\n"
    "\tvec4 xe_color_exp_bias;\n"
    "\tuvec4 xe_memexport_ranges[4];\n"
    "\tvec4 xe_point;\n"
    "\tuvec4 xe_vertex;\n"
    "\tvec4 xe_tessellation;\n"
    "\tvec4 xe_clip_planes[6];\n"
    "};\n"
    "layout(std140) uniform XeBoolLoop {\n"
    "\tuvec4 xe_b[2];\n"
    "\tuvec4 xe_i[8];\n"
    "};\n"
    "layout(std140) uniform XeFetch {\n"
    "\tuvec4 xe_f[48];\n"
    "\tuvec4 xe_fetch_derived[32];\n"
    "};\n"
    "uint xe_ubfe(uint x, uint offset, uint count) {\n"
    "\treturn count == 0u ? 0u : ((x >> offset) & (0xFFFFFFFFu >> (32u - count)));\n"
    "}\n"
    "int xe_sbfe(uint x, uint offset, uint count) {\n"
    "\treturn count == 0u ? 0 : (int(x << (32u - offset - count)) >> (32u - count));\n"
    "}\n"
    "uvec4 xe_endian_swap(uvec4 w, uint e) {\n"
    "\tuvec4 s1 = ((w & 0x00FF00FFu) << 8u) | ((w >> 8u) & 0x00FF00FFu);\n"
    "\tuvec4 s3 = (w << 16u) | (w >> 16u);\n"
    "\treturn e == 1u ? s1 : e == 2u ? ((s1 << 16u) | (s1 >> 16u)) : e == 3u ? s3 : w;\n"
    "}\n";

// the stage before the rasterizer writes Direct3D's clip space as OpenGL's
const char GLSL_POSITION[] =
    "invariant gl_Position;\n"
    "#ifdef XE_VIEWPORT\n"
    "uniform vec4 xe_viewport;\n"
    "#endif\n"
    "vec4 xe_clip_position(vec4 p) {\n"
    "\tp.y = -p.y;\n"
    "#ifdef XE_VIEWPORT\n"
    "\tp.xy = (p.xy * xe_viewport.xy) + (xe_viewport.zw * p.w);\n"
    "#endif\n"
    "#ifndef XE_CLIP_CONTROL\n"
    "\tp.z = (2.0 * p.z) - p.w;\n"
    "#endif\n"
    "\treturn p;\n"
    "}\n";

const char GLSL_PER_VERTEX[] =
    "#ifdef XE_SEPARATE\n"
    "out gl_PerVertex {\n\tvec4 gl_Position;\n\tfloat gl_PointSize;\n\tfloat gl_ClipDistance[6];\n};\n"
    "#else\n"
    "out float gl_ClipDistance[6];\n"
    "#endif\n";
// the same of the stage before (geometry and tessellation shaders), which AMD's linker wants spelled out as well
const char GLSL_PER_VERTEX_IN[] =
    "#ifdef XE_SEPARATE\n"
    "in gl_PerVertex {\n\tvec4 gl_Position;\n\tfloat gl_PointSize;\n\tfloat gl_ClipDistance[6];\n} gl_in[];\n"
    "#endif\n";

const char GLSL_HALF[] =
    "#ifdef XE_HALF_PACKING\n"
    "float xe_half_to_float(uint h) { return unpackHalf2x16(h & 0xFFFFu).x; }\n"
    "uint xe_float_to_half(float v) { return packHalf2x16(vec2(v, 0.0)) & 0xFFFFu; }\n"
    "#else\n"
    "float xe_half_to_float(uint h) {\n"
    "\tuint s = (h & 0x8000u) << 16u;\n"
    "\tuint e = (h >> 10u) & 31u;\n"
    "\tuint m = h & 1023u;\n"
    "\tif (e == 0u) return (s != 0u ? -1.0 : 1.0) * (float(m) * uintBitsToFloat(0x33800000u));\n"
    "\treturn uintBitsToFloat(s | ((e == 31u ? 255u : e + 112u) << 23u) | (m << 13u));\n"
    "}\n"
    "uint xe_float_to_half(float v) {\n"
    "\tuint b = floatBitsToUint(v);\n"
    "\tuint s = (b >> 16u) & 0x8000u;\n"
    "\tuint a = b & 0x7FFFFFFFu;\n"
    "\tif (a > 0x7F800000u) return s | 0x7E00u;\n"
    "\tif (a >= 0x47800000u) return s | 0x7C00u;\n"
    "\tif (a < 0x38800000u) return s | uint(abs(v) * 16777216.0);\n"
    "\treturn s | ((a - 0x38000000u) >> 13u);\n"
    "}\n"
    "#endif\n";

const char GLSL_VERTEX_FETCH[] =
    "layout(std140) uniform XeVertexFetch {\n"
    "\tuvec4 xe_stream[16];\n"
    "\tuvec4 xe_element[32];\n"
    "\tuvec4 xe_unpack[32];\n"
    "\tvec4 xe_denominator[32];\n"
    "};\n";

// storage blocks 0-3; without storage buffers points of an integer render target (XE_EXPORT_POINTS), else nothing
const char GLSL_MEMEXPORT[] =
    "#ifdef XE_STORAGE\n"
    "layout(std430) buffer XeExport0 { uint xe_export0[]; };\n"
    "layout(std430) buffer XeExport1 { uint xe_export1[]; };\n"
    "layout(std430) buffer XeExport2 { uint xe_export2[]; };\n"
    "layout(std430) buffer XeExport3 { uint xe_export3[]; };\n"
    "#define XE_EXPORT_STORE0(address, value) xe_export0[(address) >> 2u] = (value)\n"
    "#define XE_EXPORT_STORE1(address, value) xe_export1[(address) >> 2u] = (value)\n"
    "#define XE_EXPORT_STORE2(address, value) xe_export2[(address) >> 2u] = (value)\n"
    "#define XE_EXPORT_STORE3(address, value) xe_export3[(address) >> 2u] = (value)\n"
    "#elif defined(XE_EXPORT_POINTS)\n"
    "uniform ivec4 xe_export_target;\n" // the entry drawn, its first word, the target's width and height
    "flat out uint xe_export_word;\n"
    "int xe_export_count = 0;\n"
    "void xe_export_point(int entry, uint address, uint value) {\n"
    "\tif (entry != xe_export_target.x || xe_export_count++ != gl_InstanceID) return;\n"
    "\tint i = int(address >> 2u) - xe_export_target.y;\n"
    "\txe_export_word = value;\n"
    "\tgl_Position = vec4((((vec2(float(i % xe_export_target.z), float(i / xe_export_target.z)) + 0.5) * 2.0) / vec2(xe_export_target.zw)) - 1.0, 0.0, 1.0);\n"
    "}\n"
    "#define XE_EXPORT_STORE0(address, value) xe_export_point(0, address, value)\n"
    "#define XE_EXPORT_STORE1(address, value) xe_export_point(1, address, value)\n"
    "#define XE_EXPORT_STORE2(address, value) xe_export_point(2, address, value)\n"
    "#define XE_EXPORT_STORE3(address, value) xe_export_point(3, address, value)\n"
    "#else\n"
    "#define XE_EXPORT_STORE0(address, value)\n"
    "#define XE_EXPORT_STORE1(address, value)\n"
    "#define XE_EXPORT_STORE2(address, value)\n"
    "#define XE_EXPORT_STORE3(address, value)\n"
    "#endif\n";

// the triangle domain without a tessellator: vertex v of a grid of XE_TESS_LEVEL segments an edge, row r holding 2 r + 1
// triangles, wound as the tessellator's
const char GLSL_TESS_GRID[] =
    "#ifdef XE_TESS_LEVEL\n"
    "vec3 xe_grid_coord() {\n"
    "\tint t = gl_VertexID / 3;\n"
    "\tint c = gl_VertexID % 3;\n"
    "\tint row = int(sqrt(float(t) + 0.5));\n"
    "\tint k = t - (row * row);\n"
    "\tint column = k / 2;\n"
    "\tif ((k & 1) == 0) { if (c != 0) { row++; column += c - 1; } }\n"
    "\telse if (c != 0) { column++; if (c == 1) row++; }\n"
    "\treturn vec3(float(XE_TESS_LEVEL - row), float(row - column), float(column)) / float(XE_TESS_LEVEL);\n"
    "}\n"
    "#define XE_TESS_COORD xe_grid_coord()\n"
    "#define XE_PATCH gl_InstanceID\n"
    "#else\n"
    "#define XE_TESS_COORD gl_TessCoord\n"
    "#define XE_PATCH gl_PrimitiveID\n"
    "layout(triangles, fractional_even_spacing, ccw) in;\n" // Direct3D's clockwise: its domain's v grows downwards
    "#endif\n";

void add_uniform_types(Map<Str, G_Var> *v) {
    static const struct {
        const char *name;
        G_Type type;
        bool array;
    } uniforms[] = {
        {"xe_ndc_scale", {G_Float, 4}, false},    {"xe_ndc_offset", {G_Float, 4}, false},      {"xe_pixel_scale", {G_Float, 4}, false},
        {"xe_alpha_test", {G_Uint, 4}, false},    {"xe_color_exp_bias", {G_Float, 4}, false},  {"xe_memexport_ranges", {G_Uint, 4}, true},
        {"xe_point", {G_Float, 4}, false},        {"xe_vertex", {G_Uint, 4}, false},           {"xe_tessellation", {G_Float, 4}, false},
        {"xe_clip_planes", {G_Float, 4}, true},   {"xe_b", {G_Uint, 4}, true},                 {"xe_i", {G_Uint, 4}, true},
        {"xe_f", {G_Uint, 4}, true},              {"xe_fetch_derived", {G_Uint, 4}, true},     {"xe_c", {G_Float, 4}, true},
        {"xe_stream", {G_Uint, 4}, true},         {"xe_element", {G_Uint, 4}, true},           {"xe_unpack", {G_Uint, 4}, true},
        {"xe_denominator", {G_Float, 4}, true},
    };
    for (auto &u : uniforms) v->set(S(u.name), G_Var{u.type, u.array});
}

bool skip_text(Str *s, const char *text) {
    if (!str_has_prefix(*s, text)) return false;
    *s = str_from(*s, (isize)strlen(text));
    return true;
}

} // namespace

// XE_RECTS' main: the vertex shader (xe_corner_main) for the three vertices of the rectangle, then what
// glsl_helper_rect_gs does with them.
static void rectangle_main(Buf *sb, u32 outputs) {
    sb->str("#ifdef XE_RECTS\n#undef main\nvoid main() {\n\tivec3 ids = xe_rect.xyz + (xe_rect.w * gl_InstanceID);\n\tvec4 p[3];\n");
    for (int l = 0; l < 28; l++)
        if (outputs & (1u << l)) sb_fmt(sb, "\tvec4 v%d[3];\n", l);
    for (int k = 0; k < 3; k++) {
        sb_fmt(sb, "\txe_corner = ids[%d];\n\txe_corner_main();\n\tp[%d] = xe_corner_position;\n", k, k);
        for (int l = 0; l < 28; l++)
            if (outputs & (1u << l)) sb_fmt(sb, "\tv%d[%d] = xe_out%d;\n", l, k, l);
    }
    sb->str("\tvec2 d0 = p[2].xy - p[1].xy;\n\tvec2 d1 = p[0].xy - p[2].xy;\n\tvec2 d2 = p[1].xy - p[0].xy;\n"
            "\tvec3 edge = vec3(dot(d0, d0), dot(d1, d1), dot(d2, d2));\n"
            "\tint a = (edge.x > edge.y && edge.x > edge.z) ? 0 : (edge.y > edge.z ? 1 : 2);\n\tint b = (a + 1) % 3;\n\tint c = (a + 2) % 3;\n"
            "\tbool fourth = gl_VertexID == 3;\n\tint i = gl_VertexID == 0 ? a : (gl_VertexID == 1 ? b : c);\n"
            "\tvec4 q = fourth ? (p[b] - p[a]) + p[c] : p[i];\n");
    for (int l = 0; l < 28; l++)
        if (outputs & (1u << l)) sb_fmt(sb, "\txe_v%d = fourth ? (v%d[b] - v%d[a]) + v%d[c] : v%d[i];\n", l, l, l, l, l);
    for (int d = 0; d < 6; d++) sb_fmt(sb, "\tgl_ClipDistance[%d] = dot(q, xe_clip_planes[%d]);\n", d, d);
    sb->str("\tgl_PointSize = 1.0;\n\tgl_Position = xe_clip_position(q);\n}\n#endif\n");
}

// The Direct3D 12 module text as GLSL (a heap string), or false and *err.
bool glsl_module(Str text, Str profile, Str *out, Str *err) {
    *out = {};
    *err = {};
    const bool vertex = str_has_prefix(profile, "vs_"), domain = str_has_prefix(profile, "ds_"), fragment = str_has_prefix(profile, "ps_"),
               compute = str_has_prefix(profile, "cs_");
    if (!vertex && !domain && !fragment && !compute) {
        *err = S("a stage this has no GLSL for");
        return false;
    }
    // the fixed parts, in hl_assemble's order
    const isize first_line = str_index_byte(text, '\n');
    Str t = str_from(text, first_line + 1);
    bool form = skip_text(&t, HLSL_PRELUDE);
    const bool float_vs = skip_text(&t, HLSL_FLOAT_VS), float_ps = !float_vs && skip_text(&t, HLSL_FLOAT_PS);
    const bool fetches = skip_text(&t, HLSL_VERTEX_FETCH), exports = skip_text(&t, HLSL_MEMEXPORT);
    while (str_has_prefix(t, "Texture") || str_has_prefix(t, "SamplerState ")) t = str_from(t, str_index_byte(t, '\n') + 1);
    form = form && (float_vs || float_ps) && skip_text(&t, "\n") && (skip_text(&t, HLSL_PS_INPUT) || skip_text(&t, HLSL_INTERFACE));
    skip_text(&t, HLSL_TESS_TYPES);
    if (str_has_prefix(t, "struct XePSOutput {")) t = str_from(t, str_index(t, "};\n\n") + 4);
    const isize entry = str_index(t, "[RootSignature(XE_ROOT_SIGNATURE)]\n");
    if (!form || entry < 0) {
        *err = S("the module's fixed text has another form");
        return false;
    }

    Glsl g = {};
    add_uniform_types(&g.vars);
    g.memexport = exports;
    Buf functions = {}, body = {};
    Array<Str> lines = str_split(str_to(t, entry), "\n");
    for (Str line : lines) {
        if (str_trim_space(line).n == 0) continue;
        g.start(line);
        Str s;
        if (!g.function_header(&s)) s = g.statement();
        if (g.ok() && g.kind != T_End) g.fail_at("the end of a statement");
        if (!g.ok()) break;
        isize tabs = 0;
        while (tabs < line.n && line.p[tabs] == '\t') functions.byte('\t'), tabs++;
        functions.str(s);
        functions.byte('\n');
    }
    lines.free_all();
    // main: from after its first line (`... main(...) {`), whose stage inputs are GLSL's own variables
    Str m = str_from(t, entry);
    const isize head = str_index(m, ") {\n");
    m = str_from(m, head + 4);
    skip_text(&m, "\tXeInterface xe_out = (XeInterface)0;\n");
    lines = str_split(m, "\n");
    for (Str line : lines) {
        if (!g.ok()) break;
        if (str_trim_space(line).n == 0 || str_eq(str_trim_space(line), "XePSOutput xe_out;")) continue;
        g.start(line);
        Str s = g.statement();
        if (g.ok() && g.kind != T_End) g.fail_at("the end of a statement");
        isize tabs = 0;
        while (tabs < line.n && line.p[tabs] == '\t') body.byte('\t'), tabs++;
        body.str(s);
        body.byte('\n');
    }
    lines.free_all();
    if (!g.ok()) {
        *err = g.error;
        functions.b.free_all();
        body.b.free_all();
        g.vars.free_all();
        g.samplers.free_all();
        return false;
    }

    Buf sb = {};
    sb_fmt(&sb, "// Xenos microcode -> GLSL (port/tools/shaderpack glsl.cpp), %s\n", profile);
    sb.str(GLSL_PRELUDE);
    // the two float blocks may meet in one program: their members need names of their own
    sb_fmt(&sb, "layout(std140) uniform %s {\n\tvec4 %s[256];\n};\n#define xe_c %s\n", float_vs ? "XeFloatVS" : "XeFloatPS",
           float_vs ? "xe_c_vs" : "xe_c_ps", float_vs ? "xe_c_vs" : "xe_c_ps");
    if (fetches) sb.str(GLSL_VERTEX_FETCH);
    if (exports) sb.str(GLSL_MEMEXPORT);
    if (g.half_used) sb.str(GLSL_HALF);
    if (g.or_used) sb.str("bvec4 xe_or(bvec4 a, bvec4 b) { return bvec4(a.x || b.x, a.y || b.y, a.z || b.z, a.w || b.w); }\n");
    for (const G_Pair &p : g.samplers) sb_fmt(&sb, "uniform %s %s;\n", p.sampler_type, p.name);
    if (g.vertex_streams) {
        for (int s = 0; s < 16; s++) {
            if (s == 4) sb.str("#if XE_STREAMS > 4\n");
            sb_fmt(&sb, "uniform usamplerBuffer xe_vertex_stream%d;\n", s);
        }
        sb.str("#endif\nuint xe_stream_load(uint s, uint address) {\n\tint i = int(address >> 2u);\n\tswitch (s) {\n");
        for (int s = 0; s < 16; s++) {
            if (s == 4) sb.str("#if XE_STREAMS > 4\n");
            sb_fmt(&sb, "\tcase %du: return texelFetch(xe_vertex_stream%d, i).x;\n", s, s);
        }
        sb.str("#endif\n\t}\n\treturn 0u;\n}\n");
    }
    if (vertex || domain) {
        if (domain) {
            sb.str("#ifndef XE_TESS_LEVEL\n");
            sb.str(GLSL_PER_VERTEX_IN);
            sb.str("#endif\n");
            sb.str(GLSL_TESS_GRID);
        }
        for (int l = 0; l < 28; l++)
            if (g.outputs & (1u << l)) sb_fmt(&sb, "#ifndef XE_GEOMETRY\nXE_LOC%d\n#endif\nout vec4 xe_v%d;\n#ifdef XE_RECTS\nvec4 xe_out%d;\n#else\n#define xe_out%d xe_v%d\n#endif\n", l, l, l, l, l);
        if (g.clip) sb.str(GLSL_PER_VERTEX);
        sb.str(GLSL_POSITION);
        // a geometry shader takes Direct3D's clip space and converts what it makes
        if (vertex) sb.str("#ifdef XE_RECTS\nuniform ivec4 xe_rect;\nint xe_corner;\nvec4 xe_corner_position;\n"
                           "#define XE_VERTEX_ID uint(xe_corner)\n#else\n#define XE_VERTEX_ID uint(gl_VertexID)\n#endif\n");
        sb.str("#ifdef XE_GEOMETRY\n#define XE_POSITION(p) gl_Position = p\n#elif defined(XE_RECTS)\n"
               "#define XE_POSITION(p) xe_corner_position = p\n#else\n#define XE_POSITION(p) gl_Position = xe_clip_position(p)\n#endif\n");
    }
    if (fragment) {
        for (int l = 0; l < 28; l++) {
            if ((g.inputs & (1u << l)) == 0) continue;
            sb_fmt(&sb, "#if (XE_VARYINGS & 0x%X) == 0\n#define xe_in%d vec4(0.0)\n#elif defined(XE_GEOMETRY)\nXE_LOC%d in vec4 xe_g%d;\n#define xe_in%d xe_g%d\n#else\nXE_LOC%d in vec4 xe_v%d;\n#define xe_in%d xe_v%d\n#endif\n",
                   1u << l, l, l, l, l, l, l, l, l, l);
        }
        sb.str("#ifdef XE_POINTS\n#define XE_POINT_COORD gl_PointCoord\n#else\n#define XE_POINT_COORD vec2(0.0)\n#endif\n");
        for (int i = 0; i < 4; i++)
            if (g.colors & (1u << i)) sb_fmt(&sb, "layout(location = %d) out vec4 xe_color%d;\n", i, i);
    }
    if (compute)
        sb.str("#ifdef XE_EXPORT_POINTS\n#define XE_INVOCATION uvec3(uint(gl_VertexID), 0u, 0u)\n#else\n"
               "#define XE_INVOCATION gl_GlobalInvocationID\nlayout(local_size_x = 64) in;\n#endif\n");
    sb.str(functions.view());
    if (vertex) sb.str("#ifdef XE_RECTS\n#define main xe_corner_main\n#endif\n");
    sb.str("void main() {\n");
    if (vertex && !g.point_size) sb.str("\tgl_PointSize = 1.0;\n");
    if (compute)
        sb.str("#ifdef XE_EXPORT_POINTS\n\txe_export_word = 0u;\n\tgl_PointSize = 1.0;\n"
               "\tgl_Position = vec4(2.0, 2.0, 2.0, 1.0);\n#endif\n");
    sb.str(body.view());
    if (vertex) rectangle_main(&sb, g.outputs);
    sb.align4(); // (the module table's sizes are multiples of 4)
    for (isize i = sb.len() - 1; i >= 0 && sb.b.data[i] == 0; i--) sb.b.data[i] = '\n';
    functions.b.free_all();
    body.b.free_all();
    g.vars.free_all();
    g.samplers.free_all();
    *out = sb.view();
    return true;
}

// ---- the host modules (hlsl_helpers.cpp's, as GLSL) ----

// The rectangle-list geometry shader for vertex shaders writing `locations` (hlsl_helper_rect_gs).
Str glsl_helper_rect_gs(u32 locations) {
    Buf sb = {};
    sb.str("// rectangle lists: the longest edge picks the strip order, the fourth vertex is v1 - v0 + v2\n");
    sb.str("layout(triangles) in;\nlayout(triangle_strip, max_vertices = 4) out;\n");
    sb.str(GLSL_PER_VERTEX_IN);
    sb.str(GLSL_PER_VERTEX);
    sb.str(GLSL_POSITION);
    for (int l = 0; l < 28; l++)
        if (locations & (1u << l)) sb_fmt(&sb, "in vec4 xe_v%d[];\nXE_LOC%d out vec4 xe_g%d;\n", l, l, l);
    sb.str("void main() {\n\tvec3 edge;\n\tfor (int k = 0; k < 3; k++) {\n");
    sb.str("\t\tvec2 d = gl_in[(2 + k) % 3].gl_Position.xy - gl_in[(1 + k) % 3].gl_Position.xy;\n\t\tedge[k] = dot(d, d);\n\t}\n");
    sb.str("\tint a = (edge.x > edge.y && edge.x > edge.z) ? 0 : (edge.y > edge.z ? 1 : 2);\n\tint b = (a + 1) % 3;\n\tint c = (a + 2) % 3;\n");
    for (int k = 0; k < 4; k++) {
        static const char *const index[3] = {"a", "b", "c"};
        for (int l = 0; l < 28; l++) {
            if ((locations & (1u << l)) == 0) continue;
            if (k < 3) sb_fmt(&sb, "\txe_g%d = xe_v%d[%s];\n", l, l, index[k]);
            else sb_fmt(&sb, "\txe_g%d = (xe_v%d[b] - xe_v%d[a]) + xe_v%d[c];\n", l, l, l, l);
        }
        if (k < 3) sb_fmt(&sb, "\tgl_Position = xe_clip_position(gl_in[%s].gl_Position);\n", index[k]);
        else sb.str("\tgl_Position = xe_clip_position((gl_in[b].gl_Position - gl_in[a].gl_Position) + gl_in[c].gl_Position);\n");
        for (int d = 0; d < 6; d++) {
            if (k < 3) sb_fmt(&sb, "\tgl_ClipDistance[%d] = gl_in[%s].gl_ClipDistance[%d];\n", d, index[k], d);
            else sb_fmt(&sb, "\tgl_ClipDistance[%d] = (gl_in[b].gl_ClipDistance[%d] - gl_in[a].gl_ClipDistance[%d]) + gl_in[c].gl_ClipDistance[%d];\n", d, d, d, d);
        }
        sb.str("\tEmitVertex();\n");
    }
    sb.str("\tEndPrimitive();\n}\n");
    while (sb.len() % 4) sb.byte('\n');
    return sb.view();
}

// OpenGL draws points as sprites itself (caps.point_sprites); the pack's slot holds a pass-through.
Str glsl_helper_point_gs() {
    Buf sb = {};
    sb.str("layout(points) in;\nlayout(points, max_vertices = 1) out;\nout float gl_ClipDistance[6];\nvoid main() {\n"
           "\tgl_Position = gl_in[0].gl_Position;\n");
    for (int d = 0; d < 6; d++) sb_fmt(&sb, "\tgl_ClipDistance[%d] = gl_in[0].gl_ClipDistance[%d];\n", d, d);
    sb.str("\tEmitVertex();\n}\n");
    while (sb.len() % 4) sb.byte('\n');
    return sb.view();
}

// The adaptive tessellation stages (hlsl_helper_tess_vs / _hs): the vertex index is a factor's bits.
Str glsl_helper_tess_vs() {
    Buf sb = {};
    sb.str(GLSL_PRELUDE);
    sb.str(GLSL_PER_VERTEX);
    sb.str("out float xe_edge_factor;\nvoid main() {\n\tuint r = xe_endian_swap(uvec4(uint(gl_VertexID)), floatBitsToUint(xe_tessellation.z)).x;\n"
           "\txe_edge_factor = clamp(uintBitsToFloat(r) + 1.0, xe_tessellation.x, xe_tessellation.y);\n\tgl_Position = vec4(0.0);\n}\n");
    while (sb.len() % 4) sb.byte('\n');
    return sb.view();
}

Str glsl_helper_tess_tcs() {
    Buf sb = {};
    sb.str(GLSL_PER_VERTEX_IN);
    sb.str("#ifdef XE_SEPARATE\nout gl_PerVertex {\n\tvec4 gl_Position;\n\tfloat gl_PointSize;\n\tfloat gl_ClipDistance[6];\n} gl_out[];\n#endif\n");
    sb.str("layout(vertices = 1) out;\nin float xe_edge_factor[];\nvoid main() {\n\tgl_TessLevelOuter[0] = xe_edge_factor[1];\n"
           "\tgl_TessLevelOuter[1] = xe_edge_factor[2];\n\tgl_TessLevelOuter[2] = xe_edge_factor[0];\n"
           "\tgl_TessLevelInner[0] = min(min(xe_edge_factor[0], xe_edge_factor[1]), xe_edge_factor[2]);\n"
           "\tgl_out[gl_InvocationID].gl_Position = vec4(0.0);\n}\n");
    while (sb.len() % 4) sb.byte('\n');
    return sb.view();
}

// One module of the pool for --glsl: helpers are GLSL already, the translated shaders are rewritten.
void glsl_compile_module(Dxil_Compile_Pool *pool, isize i) {
    Dxil_Module *m = &pool->modules[i];
    Str text, err;
    if (str_has_prefix(m->text, "// Xenos microcode -> HLSL")) {
        if (!glsl_module(m->text, m->profile, &text, &err)) {
            m->error = err;
            return;
        }
    } else {
        text = str_clone(m->text);
    }
    write_file(tfmt("%s/glsl/%d.%s.glsl", pool->work, i, str_to(m->profile, 2)), text);
    m->code = Slice<u8>{(u8 *)text.p, text.n};
}
