#ifndef RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H
#define RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H

union real_vector4d;

#if !defined(_XBOX) || defined(__clang__)
extern "C" void get_extern_constant(long extern_index, real_vector4d *constant);
#else
extern "C" long get_extern_constant(long index, real_vector4d *value);
#endif

#endif // RASTERIZER_RASTERIZER_SHADER_PARAMETER_CALLS_H
