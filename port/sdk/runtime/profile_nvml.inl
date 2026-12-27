// Optional NVIDIA library, called only by the sampler. Do not guess which
// device rendered the frame on a machine with more than one NVIDIA GPU.
static struct {
    int tried, opened;
    void *module, *device;
    int (*shutdown)(void);
    int (*util)(void *, unsigned *);
    int (*temp)(void *, unsigned, unsigned *);
    int (*clock)(void *, unsigned, unsigned *);
    int (*limits)(void *, unsigned long long *);
} nv;

static void nv_sample(profile_host *out)
{
    if (!nv.tried) {
        nv.tried = 1;
        nv.module = PROFILE_NV_OPEN();
        if (!nv.module) return;
#define NV_FN(name) PROFILE_SYMBOL(nv.module, "nvml" name)
        int (*init)(void) = (int (*)(void))NV_FN("Init_v2");
        int (*count)(unsigned *) = (int (*)(unsigned *))NV_FN("DeviceGetCount_v2");
        int (*device)(unsigned, void **) = (int (*)(unsigned, void **))NV_FN("DeviceGetHandleByIndex_v2");
        nv.shutdown = (int (*)(void))NV_FN("Shutdown");
        if (!init || !count || !device || !nv.shutdown || init()) return;
        nv.opened = 1;
        unsigned n = 0;
        if (count(&n) || n != 1 || device(0, &nv.device)) return;
        nv.util = (__typeof__(nv.util))NV_FN("DeviceGetUtilizationRates");
        nv.temp = (__typeof__(nv.temp))NV_FN("DeviceGetTemperature");
        nv.clock = (__typeof__(nv.clock))NV_FN("DeviceGetClockInfo");
        nv.limits = (__typeof__(nv.limits))NV_FN("DeviceGetCurrentClocksThrottleReasons");
#undef NV_FN
    }
    if (!nv.device) return;
    unsigned v[2];
    unsigned long long flags;
    if (nv.util && !nv.util(nv.device, v) && v[0] <= 100) out->gpu_busy = (int)v[0];
    if (nv.temp && !nv.temp(nv.device, 0, v) && v[0] < 150) out->gpu_c = (int)v[0];
    if (nv.clock && !nv.clock(nv.device, 0, v)) out->gpu_mhz = (int)v[0];
    // NVML hardware and software thermal slowdown flags, excluding idle and power caps.
    if (nv.limits && !nv.limits(nv.device, &flags)) out->gpu_limit = !!(flags & 0x60ull);
}

static void nv_close(void)
{
    if (nv.opened) nv.shutdown();
    if (nv.module) PROFILE_NV_CLOSE(nv.module);
    memset(&nv, 0, sizeof(nv));
}
