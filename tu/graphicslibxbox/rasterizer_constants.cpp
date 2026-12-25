// graphicslibxbox/rasterizer_constants.obj: from the records 0x14e7f0
// @flags /TP /O2
// @address 0x15e860 ?set_vertex_shader_constant@c_rasterizer@@SAXJJPBTreal_vector4d@@@Z
#include <xtl.h>
#include "rasterizer/rasterizer.h"

void c_rasterizer::set_vertex_shader_constant(long constant_index, long vector_count, const real_vector4d *constant_data)
{
  g_device->SetVertexShaderConstantF(((UINT)constant_index), ((const float *)constant_data), ((DWORD)vector_count));
}
