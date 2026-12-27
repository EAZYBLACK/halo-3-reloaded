#ifndef RASTERIZER_RASTERIZER_SYNCHRONIZATION_H
#define RASTERIZER_RASTERIZER_SYNCHRONIZATION_H

// Lets the processor wait until the graphics card has reached the start of the last frame.
class c_cpu_gpu_synchronizer
{
public:
    static unsigned long m_fence;
    static bool m_fence_is_valid;
};

#endif
