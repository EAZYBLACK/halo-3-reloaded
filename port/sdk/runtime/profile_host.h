#pragma once
// Local process only. OS thread IDs never go into the report.
enum { profile_thread_limit = 128 };
typedef struct {
    unsigned long long id, birth, cpu_us;
} profile_thread;
typedef struct {
    unsigned long long system_busy, system_total;
    double process_ms;
    // -1 if unavailable. Thermal pressure is an OS warning level, not a temperature.
    int cpu_mhz, gpu_mhz, cpu_c, gpu_c, thermal, cpu_limit, gpu_limit, gpu_busy;
    unsigned count, truncated;
    profile_thread threads[profile_thread_limit];
} profile_host;
#ifdef __cplusplus
extern "C" {
#endif
void port_profile_host_read(profile_host *sample);
void port_profile_host_close(void);
void port_profile_host_pause(void);
// Single sampler thread. The CPU-only recorder fixture drives this explicitly.
void port_profile_sample(void);
unsigned long long port_profile_thread_id(void);
unsigned long long port_profile_thread_cpu(unsigned long long *cycles);
#ifdef __cplusplus
}
#endif
