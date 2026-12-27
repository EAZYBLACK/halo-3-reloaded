#include "profile_host.h"
#include "../d3d/gpu_crt.h"

typedef unsigned long long p_time;
typedef struct { unsigned size, usage, tid, owner, base, delta, flags; } p_entry;
PORT_HOST_IMPORT(unsigned, GetCurrentThreadId, 0, (void));
PORT_HOST_IMPORT(unsigned, GetCurrentProcessId, 0, (void));
PORT_HOST_IMPORT(int, GetThreadTimes, 20, (void *, p_time *, p_time *, p_time *, p_time *));
PORT_HOST_IMPORT(int, QueryThreadCycleTime, 8, (void *, p_time *));
PORT_HOST_IMPORT(int, GetSystemTimes, 12, (p_time *, p_time *, p_time *));
PORT_HOST_IMPORT(void *, CreateToolhelp32Snapshot, 8, (unsigned, unsigned));
PORT_HOST_IMPORT(int, Thread32First, 8, (void *, p_entry *));
PORT_HOST_IMPORT(int, Thread32Next, 8, (void *, p_entry *));
PORT_HOST_IMPORT(void *, OpenThread, 12, (unsigned, int, unsigned));
PORT_HOST_IMPORT(unsigned, GetProcessIdOfThread, 4, (void *));
PORT_HOST_IMPORT(void, Sleep, 4, (unsigned));
PORT_HOST_IMPORT(void *, LoadLibraryExA, 12, (const char *, void *, unsigned));
PORT_HOST_IMPORT(void *, GetProcAddress, 8, (void *, const char *));
PORT_HOST_IMPORT(int, FreeLibrary, 4, (void *));

#define PROFILE_NV_OPEN() host_LoadLibraryExA("nvml.dll", 0, 0x800)
#define PROFILE_NV_CLOSE host_FreeLibrary
#define PROFILE_SYMBOL host_GetProcAddress
#include "profile_nvml.inl"

unsigned long long port_profile_thread_id(void) { return host_GetCurrentThreadId(); }
unsigned long long port_profile_thread_cpu(unsigned long long *cycles)
{
    p_time start, end, k, u;
    void *self = host_GetCurrentThread();
    if (!host_QueryThreadCycleTime(self, cycles)) *cycles = 0;
    return host_GetThreadTimes(self, &start, &end, &k, &u) ? (k + u) / 10 : ~0ull;
}

void port_profile_host_pause(void) { host_Sleep(50); }

typedef struct { unsigned index, max, current, limit, max_idle, idle; } power_info;
typedef struct { char *name; struct { unsigned status; double value; } data; } counter_item;
static struct {
    int tried;
    void *power, *pdh, *query, *counter;
    unsigned (*read_power)(unsigned, void *, unsigned, void *, unsigned);
    unsigned (*collect)(void *);
    unsigned (*get)(void *, unsigned, unsigned *, unsigned *, counter_item *);
    unsigned (*close)(void *);
} sensors;

static void sensors_open(void)
{
    sensors.tried = 1;
    sensors.power = host_LoadLibraryExA("powrprof.dll", 0, 0x800);
    if (sensors.power)
        sensors.read_power = (__typeof__(sensors.read_power))host_GetProcAddress(sensors.power, "CallNtPowerInformation");
    sensors.pdh = host_LoadLibraryExA("pdh.dll", 0, 0x800);
    if (!sensors.pdh) return;
    unsigned (*open)(const char *, size_t, void **);
    unsigned (*add)(void *, const char *, size_t, void **);
#define PDH(dst, name) dst = (__typeof__(dst))host_GetProcAddress(sensors.pdh, "Pdh" name)
    PDH(open, "OpenQueryA");
    PDH(add, "AddEnglishCounterA");
    PDH(sensors.collect, "CollectQueryData");
    PDH(sensors.get, "GetFormattedCounterArrayA");
    PDH(sensors.close, "CloseQuery");
#undef PDH
    if (!open || !add || !sensors.collect || !sensors.get || !sensors.close || open(NULL, 0, &sensors.query)) return;
    if (add(sensors.query, "\\GPU Engine(*)\\Utilization Percentage", 0, &sensors.counter))
        sensors.counter = NULL;
}

// PDH exposes one item per process per engine. Sum within the same physical
// engine, then take the busiest engine. Never store process names or PIDs.
static int engine_usage(void)
{
    if (!sensors.counter || sensors.collect(sensors.query)) return -1;
    unsigned bytes = 0, n = 0;
    sensors.get(sensors.counter, 0x200, &bytes, &n, NULL);
    if (!bytes || bytes > 2u * 1024u * 1024u) return -1;
    counter_item *items = (counter_item *)malloc(bytes);
    if (!items) return -1;
    const char *keys[128];
    double totals[128] = {0}, peak = -1;
    unsigned used = 0;
    if (!sensors.get(sensors.counter, 0x200, &bytes, &n, items)) {
        for (unsigned i = 0; i < n; ++i) {
            const char *p = items[i].name;
            if (!p || items[i].data.status > 1 || !(items[i].data.value >= 0)) continue;
            while (*p && __builtin_strncmp(p, "luid_", 5)) ++p;
            if (!*p) continue;
            unsigned j = 0;
            while (j < used && strcmp(p, keys[j])) ++j;
            if (j == 128) continue;
            if (j == used) keys[used++] = p;
            totals[j] += items[i].data.value;
            if (totals[j] > peak) peak = totals[j];
        }
    }
    free(items);
    return peak < 0 ? -1 : peak > 100 ? 100 : (int)(peak + 0.5);
}

void port_profile_host_read(profile_host *out)
{
    if (!sensors.tried) sensors_open();
    power_info info[256] = {0};
    unsigned n = port_gpu_cpu_count();
    if (sensors.read_power && n && n <= 256 && !sensors.read_power(11, NULL, 0, info, sizeof(info))) {
        unsigned total = 0;
        for (unsigned i = 0; i < n; ++i) total += info[i].current;
        if (total) out->cpu_mhz = (int)(total / n);
        if (info[0].max && info[0].limit) out->cpu_limit = info[0].limit < info[0].max;
    }
    nv_sample(out);
    if (out->gpu_busy < 0) out->gpu_busy = engine_usage();
    p_time idle, k, u;
    if (host_GetSystemTimes(&idle, &k, &u)) {
        out->system_total = k + u;
        out->system_busy = k + u - idle;
    }
    const unsigned pid = host_GetCurrentProcessId();
    void *snapshot = host_CreateToolhelp32Snapshot(4, 0);
    if (snapshot == (void *)-1) return;
    p_entry entry = {.size = sizeof(p_entry)};
    for (int more = host_Thread32First(snapshot, &entry); more; more = host_Thread32Next(snapshot, &entry)) {
        if (entry.owner != pid) continue;
        if (out->count == profile_thread_limit) { out->truncated = 1; break; }
        void *thread = host_OpenThread(0x800, 0, entry.tid);
        if (!thread) continue;
        p_time birth, exit_time;
        if (host_GetProcessIdOfThread(thread) == pid && host_GetThreadTimes(thread, &birth, &exit_time, &k, &u))
            out->threads[out->count++] = (profile_thread){entry.tid, birth, (k + u) / 10};
        host_CloseHandle(thread);
    }
    host_CloseHandle(snapshot);
}

void port_profile_host_close(void)
{
    if (sensors.query && sensors.close) sensors.close(sensors.query);
    if (sensors.pdh) host_FreeLibrary(sensors.pdh);
    if (sensors.power) host_FreeLibrary(sensors.power);
    memset(&sensors, 0, sizeof(sensors));
    nv_close();
}
