// port/sdk/d3d/d3d11_copy.hlsl: the Direct3D 11 backend's graphics passes (d3d11_backend.cpp), d3d12_copy.hlsl's
// copies for shader model 5.0 plus the rectangle clear Direct3D 11.0 lacks (ClearView is 11.1):
//   COPY_COLOR    a rectangle of a color image into a rectangle of a render target, scaled by nearest texel;
//   COPY_PRESENT  the display image onto the back buffer with bilinear filtering (the letterboxed rectangle);
//   COPY_DEPTH    a rectangle of a depth image's depth into another depth image (SV_Depth): Direct3D 11 copies depth /
//                 stencil subresources only whole;
//   COPY_STENCIL  one bit of the same rectangle's stencil (discarded unless the source has bit options.x; the pipeline
//                 replaces only that bit), after the rectangle's stencil was cleared;
//   COPY_BUFFER   R8G8B8A8 texels from a raw buffer (byte offset source_rect.x, source_rect.y texels a row) into the
//                 render target: Direct3D 11 copies no buffer into a texture;
//   COPY_PWL      the source's texels at the same positions through the Xenos 8_8_8_8 <-> 8_8_8_8_GAMMA curves
//                 (PWL_ENCODE 1: linear to PWL codes; 0: codes to linear), pwl_convert.hlsl drawn into a render target
//                 whose format Direct3D 11.0 cannot store to (B8G8R8A8);
//   CLEAR         clear_color into the four render targets (the blend state's write masks pick them) and the depth
//                 clear_depth.x through the vertex depth (depth test always, write on), the stencil by the pipeline's
//                 reference.
// And for Direct3D 10 hardware (d3d11_backend.cpp level10), which has neither compute shaders nor writable buffers:
//   FILL          the vertex shader of the helpers drawn as pixel shaders (d3d11_shaders.py), whose constants are b7;
//   WORDS_LOAD    words of a buffer (from word source_rect.x, source_rect.y a row) into an R32_UINT target;
//   WORDS_POINT   a point of that target: a word a memory exporting shader writes;
//   WORDS_SCATTER its vertex shader: word `id` of the records those shaders leave (dxbc.cpp XeExportRecords), for the
//                 range source_rect.x, from word source_rect.y on, on a target source_rect.z by source_rect.w; options.x:
//                 the records an invocation leaves;
//   WORDS_STORE   the target's words from word source_rect.x on, source_rect.y a row, four a vertex, for the stream output
//                 that writes them back.
// The buffers it reads there are typed (SM4), not raw.
// One vertex shader (vs_main) draws a triangle covering the viewport; the scissor keeps the destination rectangle.
// The constants are b7 (b0-b6 stay the translated shaders'), the sources t0 / t1, the sampler s0.
// Built into d3d11_shaders_dxbc.h with the compute helpers (do not edit that file by hand):
//   python port/sdk/d3d/d3d11_shaders.py (fxc /T vs_5_0 /E vs_main, /T ps_5_0 /E ps_main /D <pass>, /O3 /WX), which
// builds d3d10_shaders_dxbc.h too (vs_4_0 / ps_4_0, /D SM4)

cbuffer copy_constants : register(b7)
{
    int4 source_rect;      // x, y, width, height in source texels
    int4 destination_rect; // x, y, width, height in render target pixels
    uint4 options;         // x: the stencil bit (COPY_STENCIL); y: not 0: gathers a 4x view's sample 0 (COPY_DEPTH,
                           // COPY_STENCIL), y render target pixels a guest pixel; z: its rows too
    float4 clear_color;    // CLEAR
    float4 clear_depth;    // x: the vertex depth (CLEAR; 0 for the copies)
};

#if defined(COPY_COLOR) || defined(COPY_PRESENT) || defined(COPY_PWL)
Texture2D<float4> source : register(t0);
#endif
#ifdef COPY_PRESENT
SamplerState linear_clamp : register(s0);
#endif
#ifdef COPY_DEPTH
Texture2D<float> source_depth : register(t0);
#endif
#if defined(SM4) && (defined(COPY_BUFFER) || defined(WORDS_LOAD))
Buffer<uint> source_buffer : register(t0);
uint source_word(uint address) { return source_buffer.Load(address >> 2); }
#elif defined(COPY_BUFFER)
ByteAddressBuffer source_buffer : register(t0);
uint source_word(uint address) { return source_buffer.Load(address); }
#endif
#ifdef WORDS_STORE
Texture2D<uint> source_words : register(t0);
#endif
#ifdef COPY_STENCIL
Texture2D<uint2> source_stencil : register(t1); // X24_TYPELESS_G8_UINT / X32_TYPELESS_G8X24_UINT: the stencil in .y
#endif

int2 source_texel(float2 position)
{
    int2 at = int2(position) - destination_rect.xy;
    if (options.y != 0u) {
        // depth_sample0 (vulkan_device.cpp): each pair of guest pixels comes from every other pair of the source
        const uint2 pixel = uint2(at) / options.y, within = uint2(at) % options.y;
        const uint2 sampled = (((pixel & ~1u) << 1u) | (pixel & 1u)) * options.y + within;
        at = int2(sampled.x, options.z != 0u ? (int)sampled.y : at.y);
    }
    return source_rect.xy + at;
}

float4 vs_main(uint id : SV_VertexID) : SV_Position
{
    const float2 corner = float2((id << 1) & 2u, id & 2u);
#ifdef FILL
    return float4(corner * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
#else
    return float4(corner * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), clear_depth.x, 1.0f);
#endif
}

#if defined(COPY_COLOR)
float4 ps_main(float4 position : SV_Position) : SV_Target0
{
    const float2 scale = float2(source_rect.zw) / float2(destination_rect.zw);
    const int2 texel = source_rect.xy + int2(floor((position.xy - float2(destination_rect.xy)) * scale));
    return source.Load(int3(texel, 0));
}
#elif defined(COPY_PRESENT)
float4 ps_main(float4 position : SV_Position) : SV_Target0
{
    const float2 uv = (position.xy - float2(destination_rect.xy)) / float2(destination_rect.zw);
    return float4(source.SampleLevel(linear_clamp, uv, 0.0f).rgb, 1.0f);
}
#elif defined(COPY_DEPTH)
float ps_main(float4 position : SV_Position) : SV_Depth
{
    return source_depth.Load(int3(source_texel(position.xy), 0));
}
#elif defined(COPY_STENCIL)
void ps_main(float4 position : SV_Position)
{
    if (((source_stencil.Load(int3(source_texel(position.xy), 0)).y >> options.x) & 1u) == 0u)
        discard;
}
#elif defined(COPY_BUFFER)
float4 ps_main(float4 position : SV_Position) : SV_Target0
{
    const uint2 p = uint2(position.xy) - uint2(destination_rect.xy);
    const uint word = source_word((uint)source_rect.x + (p.y * (uint)source_rect.y + p.x) * 4u);
    return float4(uint4(word, word >> 8, word >> 16, word >> 24) & 0xffu) / 255.0f;
}
#elif defined(WORDS_LOAD)
uint ps_main(float4 position : SV_Position) : SV_Target0
{
    const uint2 p = uint2(position.xy);
    return source_word(((uint)source_rect.x + p.y * (uint)source_rect.y + p.x) * 4u);
}
#elif defined(WORDS_POINT)
uint ps_main(nointerpolation uint word : XEEXPORTWORD) : SV_Target0
{
    return word;
}
#elif defined(WORDS_SCATTER)
Buffer<uint> records : register(t0);
struct s_word {
    nointerpolation uint word : XEEXPORTWORD;
    float4 position : SV_Position;
};
s_word words_main(uint id : SV_VertexID)
{
    const uint each = options.x * 4u, first = (id / each) * 60u, record = (id % each) >> 2u, word = id & 3u;
    const uint key = records.Load(first + 48u + record);
    const bool ours = key != 0xffffffffu && (key >> 30u) == (uint)source_rect.x && word < (1u << ((key >> 28u) & 3u));
    const int at = (int)((key & 0x0fffffffu) + word) - source_rect.y;
    const int row = (int)((uint)at / (uint)source_rect.z);
    const float2 place = (float2(float(at - row * source_rect.z), float(row)) + 0.5f) * float2(2.0f, -2.0f);
    s_word o;
    o.word = records.Load(first + record * 4u + word);
    o.position = float4(ours && at >= 0 ? float2(-1.0f, 1.0f) + place / float2(source_rect.zw) : (float2)-3.0f, 0.0f, 1.0f);
    return o;
}
#elif defined(WORDS_STORE)
uint4 words_main(uint id : SV_VertexID) : XEWORDS
{
    const uint first = (uint)source_rect.x + id * 4u;
    const int2 at = int2(first % (uint)source_rect.y, first / (uint)source_rect.y);
    return uint4(source_words.Load(int3(at, 0)), source_words.Load(int3(at.x + 1, at.y, 0)),
                 source_words.Load(int3(at.x + 2, at.y, 0)), source_words.Load(int3(at.x + 3, at.y, 0)));
}
#elif defined(COPY_PWL)
// pwl_convert.hlsl's curves (xenia's PWLGammaToLinear / LinearToPWLGamma)
float pwl_to_linear(float gamma)
{
    gamma = saturate(gamma);
    float scale, offset;
    if (gamma >= 96.0 / 255.0) {
        if (gamma >= 192.0 / 255.0) { scale = 8.0 / 1024.0; offset = -1024.0; }
        else                        { scale = 4.0 / 1024.0; offset = -256.0; }
    } else {
        if (gamma >= 64.0 / 255.0)  { scale = 2.0 / 1024.0; offset = -64.0; }
        else                        { scale = 1.0 / 1024.0; offset = 0.0; }
    }
    float value = gamma * ((255.0 * 1024.0) * scale) + offset;
    value += trunc(value * scale);
    return value * (1.0 / 1023.0);
}

float linear_to_pwl(float value)
{
    value = saturate(value);
    float scale, offset;
    if (value >= 128.0 / 1023.0) {
        if (value >= 512.0 / 1023.0) { scale = 1023.0 / 8.0; offset = 128.0 / 255.0; }
        else                          { scale = 1023.0 / 4.0; offset = 64.0 / 255.0; }
    } else {
        if (value >= 64.0 / 1023.0)  { scale = 1023.0 / 2.0; offset = 32.0 / 255.0; }
        else                          { scale = 1023.0; offset = 0.0; }
    }
    return trunc(value * scale + 1.0 / 64.0) * (1.0 / 255.0) + offset;
}

float4 ps_main(float4 position : SV_Position) : SV_Target0
{
    float4 color = source.Load(int3(int2(position.xy), 0));
#if PWL_ENCODE
    color.rgb = float3(linear_to_pwl(color.r), linear_to_pwl(color.g), linear_to_pwl(color.b));
#else
    color.rgb = float3(pwl_to_linear(color.r), pwl_to_linear(color.g), pwl_to_linear(color.b));
#endif
    return color;
}
#elif defined(CLEAR)
struct s_clear_output {
    float4 c0 : SV_Target0;
    float4 c1 : SV_Target1;
    float4 c2 : SV_Target2;
    float4 c3 : SV_Target3;
};
s_clear_output ps_main(float4 position : SV_Position)
{
    s_clear_output o;
    o.c0 = clear_color;
    o.c1 = clear_color;
    o.c2 = clear_color;
    o.c3 = clear_color;
    return o;
}
#endif
