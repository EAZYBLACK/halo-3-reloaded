# port/sdk/d3d/d3d11_shaders.py: builds d3d11_shaders_dxbc.h, the Direct3D 11 backend's own shaders as shader model 5.0
# DXBC: d3d11_copy.hlsl's passes and the six compute helpers of the Direct3D 12 backend (their HLSL with the Vulkan
# attributes and root signatures taken out, fxc having no variadic macros, and the constant buffer moved to b7: b0-b6
# stay the translated shaders'), and d3d10_shaders_dxbc.h, the same in shader model 4.0 for Direct3D 10 hardware, its
# helpers pixel shaders that draw what the compute shaders write. Windows, with fxc.exe of a Windows 10 SDK: python d3d11_shaders.py [fxc.exe]
import os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FXC = sys.argv[1] if len(sys.argv) > 1 else r'C:\Program Files (x86)\Windows Kits\10\bin\10.0.22621.0\x64\fxc.exe'

def helper_source(name):
    t = open(os.path.join(HERE, name)).read()
    t = t.replace('#include "helper_binding.hlsli"', open(os.path.join(HERE, 'helper_binding.hlsli')).read())
    out, i = [], 0
    while True:
        k = t.find('XE_VK(', i)
        if k < 0:
            out.append(t[i:])
            break
        line_start = t.rfind('\n', 0, k) + 1
        if t[line_start:k].lstrip().startswith('#define'):
            out.append(t[i:line_start])
            i = t.find('\n', k)
            continue
        out.append(t[i:k])
        j, depth = k + 6, 1
        while depth:
            depth += {'(': 1, ')': -1}.get(t[j], 0)
            j += 1
        i = j
    t = ''.join(out)
    t = re.sub(r'^\s*\[RootSignature\([A-Z_]+\)\]\s*$', '', t, flags=re.M)
    t = re.sub(r'register\(b0\)', 'register(b7)', t)
    # Direct3D 11 views cannot remap components: the stencil plane's view (X24_TYPELESS_G8_UINT) has it in .y
    t = t.replace('Texture2D<uint> stencil :', 'Texture2D<uint2> stencil :')
    t = t.replace('stencil.Load(int3(id.xy, 0))', 'stencil.Load(int3(id.xy, 0)).y')
    return t

# a helper as a pixel shader: the destination is the render target, and what it returns before writing is left alone
def pixel_source(name):
    t = helper_source(name)
    t = re.sub(r'^.*RWTexture2D<float4> destination.*$', '' if 'cbuffer' in t else
               'cbuffer extent : register(b7) { uint4 xe_extent; };', t, flags=re.M)
    t = re.sub(r'^\s*\[numthreads\([^)]*\)\]\s*$', '', t, flags=re.M)
    t = t.replace('destination.GetDimensions(width, height);', 'width = height = 0x7fffffffu;' if 'cbuffer extent' not in t
                  else 'width = xe_extent.x;\n    height = xe_extent.y;')
    first = 'uint2(xe_position.xy) - uint2(rect.xy)' if 'int4 rect;' in t else 'uint2(xe_position.xy)'
    t = t.replace('void main(uint3 id : SV_DispatchThreadID)\n{',
                  'float4 main(float4 xe_position : SV_Position) : SV_Target0\n{\n    const uint3 id = uint3(%s, 0u);' % first)
    t = re.sub(r'\breturn;', '{ discard; return 0.0; }', t)
    t = re.sub(r'destination\[[a-z.]+\] =', 'return', t)
    assert 'destination' not in re.sub(r'//.*', '', t), name
    return t

JOBS = [
    ('k_d3d11_copy_vs', 'd3d11_copy.hlsl', 'vs_5_0', 'vs_main', []),
    ('k_d3d11_copy_color', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_COLOR']),
    ('k_d3d11_copy_present', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_PRESENT']),
    ('k_d3d11_copy_depth', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_DEPTH']),
    ('k_d3d11_copy_stencil', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_STENCIL']),
    ('k_d3d11_copy_buffer', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_BUFFER']),
    ('k_d3d11_clear', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['CLEAR']),
    ('k_d3d11_copy_pwl_decode', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_PWL', 'PWL_ENCODE=0']),
    ('k_d3d11_copy_pwl_encode', 'd3d11_copy.hlsl', 'ps_5_0', 'ps_main', ['COPY_PWL', 'PWL_ENCODE=1']),
    ('k_d3d11_edram_7e3', 'edram_7e3.hlsl', 'cs_5_0', 'main', []),
    ('k_d3d11_pwl_decode', 'pwl_convert.hlsl', 'cs_5_0', 'main', ['PWL_ENCODE=0']),
    ('k_d3d11_pwl_encode', 'pwl_convert.hlsl', 'cs_5_0', 'main', ['PWL_ENCODE=1']),
    ('k_d3d11_depth_pack_20e4', 'depth_pack.hlsl', 'cs_5_0', 'main', []),
    ('k_d3d11_depth_pack_unorm24', 'depth_pack.hlsl', 'cs_5_0', 'main', ['DEPTH_PACK_UNORM24']),
    ('k_d3d11_display_gamma', 'display_gamma.hlsl', 'cs_5_0', 'main', []),
    ('k_d3d11_resolve_scale', 'resolve_scale.hlsl', 'cs_5_0', 'main', []),
    ('k_d3d11_resolve_downscale', 'resolve_downscale.hlsl', 'cs_5_0', 'main', []),
]

JOBS_10 = [(name.replace('d3d11', 'd3d10'), src, profile.replace('5_0', '4_0'), entry, defines + ['SM4'])
           for name, src, profile, entry, defines in JOBS if src == 'd3d11_copy.hlsl'] + [
    ('k_d3d10_fill_vs', 'd3d11_copy.hlsl', 'vs_4_0', 'vs_main', ['FILL', 'SM4']),
    ('k_d3d10_words_load', 'd3d11_copy.hlsl', 'ps_4_0', 'ps_main', ['WORDS_LOAD', 'SM4']),
    ('k_d3d10_words_point', 'd3d11_copy.hlsl', 'ps_4_0', 'ps_main', ['WORDS_POINT', 'SM4']),
    ('k_d3d10_words_scatter', 'd3d11_copy.hlsl', 'vs_4_0', 'words_main', ['WORDS_SCATTER', 'SM4']),
    ('k_d3d10_words_store', 'd3d11_copy.hlsl', 'vs_4_0', 'words_main', ['WORDS_STORE', 'SM4']),
    ('k_d3d10_edram_7e3', 'edram_7e3.hlsl', 'ps_4_0', 'main', []),
    ('k_d3d10_depth_pack_20e4', 'depth_pack.hlsl', 'ps_4_0', 'main', []),
    ('k_d3d10_depth_pack_unorm24', 'depth_pack.hlsl', 'ps_4_0', 'main', ['DEPTH_PACK_UNORM24']),
    ('k_d3d10_display_gamma', 'display_gamma.hlsl', 'ps_4_0', 'main', []),
    ('k_d3d10_resolve_scale', 'resolve_scale.hlsl', 'ps_4_0', 'main', []),
    ('k_d3d10_resolve_downscale', 'resolve_downscale.hlsl', 'ps_4_0', 'main', []),
]

def build(jobs, header, model):
    lines = ['// Generated by port/sdk/d3d/d3d11_shaders.py; do not edit.',
             '// Shader model %s DXBC (fxc /O3 /WX): the Direct3D 11 backend\'s own passes (d3d11_backend.cpp).' % model,
             '#pragma once', '#include <stdint.h>', '']
    with tempfile.TemporaryDirectory() as tmp:
        for name, src, profile, entry, defines in jobs:
            text = open(os.path.join(HERE, src)).read() if src == 'd3d11_copy.hlsl' else pixel_source(src) if profile.startswith('ps') else helper_source(src)
            path = os.path.join(tmp, src)
            open(path, 'w').write(text)
            out = os.path.join(tmp, name + '.dxbc')
            cmd = [FXC, '/nologo', '/T', profile, '/E', entry, '/O3', '/WX', '/Fo', out, path]
            for d in defines:
                cmd[1:1] = ['/D', d]
            r = subprocess.run(cmd, capture_output=True, text=True)
            if r.returncode != 0:
                sys.exit('%s: %s' % (name, r.stdout + r.stderr))
            code = open(out, 'rb').read()
            lines.append(('// %s %s %s %s' % (src, profile, entry, ' '.join('-D ' + d for d in defines))).rstrip())
            lines.append('static const uint8_t %s_dxbc[%d] = {' % (name, len(code)))
            for k in range(0, len(code), 24):
                lines.append('    ' + ', '.join('0x%02x' % b for b in code[k:k + 24]) + ',')
            lines.append('};')
            lines.append('')
    open(os.path.join(HERE, header), 'w', newline='\n').write('\n'.join(lines))
    print('%s: %d shaders' % (header, len(jobs)))

build(JOBS, 'd3d11_shaders_dxbc.h', '5.0')
build(JOBS_10, 'd3d10_shaders_dxbc.h', '4.0')
