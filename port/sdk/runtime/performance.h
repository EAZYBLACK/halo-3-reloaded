#pragma once
#include "port_abi.h"
#include "../../../include/main/port_profile.h"

#ifdef __cplusplus
extern "C" {
#endif

// A single display-wide overlay, independent of simulation ticks and player viewports.
enum { PORT_PERF_BINS = 64 };
typedef struct {
    char headline[72], detail[72];
    unsigned peaks[PORT_PERF_BINS]; // five seconds, microseconds, oldest first
    unsigned target_us, ceiling_us;
} port_perf_view;

PORT_MS_ABI int port_perf_read(port_perf_view *out);
PORT_MS_ABI const char *port_perf_export(int save_file);
PORT_MS_ABI void port_perf_map(int map_id, int game_mode);
PORT_MS_ABI void port_perf_match_begin(int map_id);
PORT_MS_ABI void port_perf_match_end(void);
PORT_MS_ABI void port_perf_match_flush(void);
PORT_MS_ABI const char *port_perf_match_export(int save_file);

// Native renderer only. Timestamps are monotonic microseconds. A GPU measurement
// belongs to a retired submission and can arrive several presents late.
typedef struct {
    unsigned serial, timed_serial;
    float gpu_ms;
    const char *pass; // static engine label from an existing GPU pass sample, or null
    unsigned pass_us, pass_draws;
    unsigned width, height, cap;
    const char *api, *gpu;
    unsigned long long begun, submit, ended;
    unsigned begin_us, pipeline_us;
    unsigned draws, pipeline_events;
    unsigned long long vertices, indices;
} port_perf_frame;

int port_perf_enabled(void);
void port_perf_present(const port_perf_frame *frame);
void port_perf_reset(void);

// Renderer calls after a timestamp query has retired, before its slot is recycled.
typedef struct {
    const char *kind;
    unsigned width, height, format, draws, us;
} port_profile_pass;
enum { PORT_PROFILE_PASSES = 500 };
void port_profile_gpu(unsigned serial, const port_profile_pass *passes, unsigned count, int truncated);
void port_profile_shutdown(void);

#ifdef __cplusplus
}
#endif
