#ifndef RENDER_METHODS_RENDER_METHOD_SUBMIT_SAMPLERS_H
#define RENDER_METHODS_RENDER_METHOD_SUBMIT_SAMPLERS_H

struct D3DDevice;
struct s_command_buffer_resource_snapshot;
extern "C" void submit_extern_texture(D3DDevice *device, s_command_buffer_resource_snapshot *memory_entry, long index, long sampler);

#endif
