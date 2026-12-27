// Included by performance.c. The recent-frame ring is free to wrap while this
// independent, bounded timeline follows one multiplayer match across rounds.
enum { match_rows = 1800, match_bytes = 2048 + match_rows * 256 + pp_report_bytes };
static const char last_match[] = "performance-last-match.txt";
static const char match_header[] = "Halo 3 Reloaded | Multiplayer match | ";

typedef struct {
    unsigned long long end, elapsed, process, window, draw, gpu, pipeline, begin, submit;
    unsigned frames, over50, peak, draw_count, gpu_count;
} match_row;

typedef struct {
    int active, stopped, partial, map;
    unsigned cores, width, height, cap, count;
    unsigned long long start, baseline, step;
    char api[32], gpu[128];
    sample peak, longest_pass;
    unsigned pass_samples;
    unsigned long long busiest_end;
    unsigned busiest_process, busiest_window;
    match_row rows[match_rows];
} match_capture;

static match_capture match;
static char *unsaved_match;
static unsigned char match_io;

// Only map transitions, shutdown and an explicit export touch the file. No
// renderer callback acquires this lock. Stop updating the rows before I/O.
static void lock_match_io(void)
{
    while (__atomic_test_and_set(&match_io, __ATOMIC_ACQUIRE)) port_spin_wait_hint();
}

static void unlock_match_io(void) { __atomic_clear(&match_io, __ATOMIC_RELEASE); }

static void match_interrupt(int discard)
{
    if (!match.active || match.stopped || !match.baseline) return;
    if (discard) {
        // Both diagnostics sources were turned off. If re-enabled in this
        // match, only keep the new segment. Leave the previous file alone.
        match.start = match.count = 0;
        reset_deep(0);
        match.peak = (sample){0};
        match.pass_samples = 0;
        match.busiest_window = 0;
        match.step = 1000000;
    }
    match.partial = 1;
    match.baseline = 0;
}

static void match_baseline(unsigned long long now)
{
    if (!match.active || match.stopped || match.baseline) return;
    if (!match.start) {
        match.start = now;
        reset_deep(now);
    }
    match.baseline = now;
    match.cores = live.cores;
    memcpy(match.api, live.api, sizeof(match.api));
    memcpy(match.gpu, live.gpu, sizeof(match.gpu));
    // Do not charge loading or the preceding lobby to the first CPU sample.
    cpu_base = thread_ms();
    process_base = port_gpu_process_cpu_ms();
    cpu_start = now;
    cpu_frames = 0;
}

static void merge_row(match_row *a, const match_row *b)
{
    a->end = b->end;
    a->elapsed += b->elapsed;
    a->frames += b->frames;
    a->over50 += b->over50;
    if (b->peak > a->peak) a->peak = b->peak;
    a->process += b->process;
    a->window += b->window;
    a->draw += b->draw;
    a->draw_count += b->draw_count;
    a->gpu += b->gpu;
    a->gpu_count += b->gpu_count;
    a->pipeline += b->pipeline;
    a->begin += b->begin;
    a->submit += b->submit;
}

// Called inside the single producer's critical section. Compact adjacent rows
// in long games instead of dropping the early part of the match.
static void match_frame(const sample *s)
{
    if (!match.active || match.stopped) return;
    if (!match.baseline) {
        match_baseline(s->end);
        return;
    }
    if (!match.count || match.rows[match.count - 1].elapsed >= match.step) {
        if (match.count == match_rows) {
            for (unsigned i = 0; i < match_rows / 2; ++i) {
                match.rows[i] = match.rows[2*i];
                merge_row(&match.rows[i], &match.rows[2*i + 1]);
            }
            match.step *= 2;
            match.count /= 2;
        }
        match.rows[match.count++] = (match_row){0};
    }
    match_row *row = &match.rows[match.count - 1];
    row->end = s->end;
    row->elapsed += s->interval;
    ++row->frames;
    if (s->interval > 50000) ++row->over50;
    if (s->interval > row->peak) row->peak = s->interval;
    if (s->interval > match.peak.interval) match.peak = *s;
    row->draw += s->cpu;
    row->draw_count += s->cpu_frames;
    row->process += s->process;
    row->window += s->window;
    if (s->window && (!match.busiest_window ||
            (unsigned long long)s->process * match.busiest_window >
            (unsigned long long)match.busiest_process * s->window)) {
        match.busiest_process = s->process;
        match.busiest_window = s->window;
        match.busiest_end = s->end;
    }
    row->pipeline += s->pipeline;
    row->begin += s->begin;
    row->submit += s->submit;
    match.width = live.width;
    match.height = live.height;
    match.cap = live.cap;
}

// Timestamp queries can retire in the next second or after the final whistle.
// The caller already matched the submission and rejected partial GPU frames.
static void match_gpu(const sample *s)
{
    if (!match.active || !match.count || !match.baseline || s->end <= match.baseline ||
        s->end > match.rows[match.count - 1].end) return;
    unsigned i = match.count - 1;
    while (i && s->end <= match.rows[i - 1].end) --i;
    match.rows[i].gpu += (unsigned)s->gpu;
    ++match.rows[i].gpu_count;
    if (match.peak.end == s->end) match.peak.gpu = s->gpu;
    if (s->pass) {
        if (!match.pass_samples || s->pass_us > match.longest_pass.pass_us) match.longest_pass = *s;
        ++match.pass_samples;
    }
}

static char *match_report(void)
{
    match_row total = {0};
    for (unsigned i = 0; i < match.count; ++i) merge_row(&total, &match.rows[i]);
    const sample *worst = &match.peak;
    char cpu[24], busiest[24], draw[24], gpu[24], peak_gpu[24], peak_cpu[80] = "n/a";
    cpu_percent(cpu, total.process, total.window, match.cores);
    cpu_percent(busiest, match.busiest_process, match.busiest_window, match.cores);
    if (match.busiest_window)
        snprintf(peak_cpu, sizeof(peak_cpu), "%s over %.2f s ending at %.2f s", busiest,
                 match.busiest_window / 1e6, (match.busiest_end - match.start) / 1e6);
    average(draw, total.draw, total.draw_count);
    average(gpu, total.gpu, total.gpu_count);
    average(peak_gpu, worst->gpu < 0 ? 0u : (unsigned)worst->gpu, worst->gpu >= 0);
    char pass[192] = {0};
    if (match.pass_samples) {
        const sample *p = &match.longest_pass;
        snprintf(pass, sizeof(pass), "Longest sampled GPU pass (across %u frames) %.48s %.2f ms at %.2f s, %u draws\n",
                 match.pass_samples, p->pass, p->pass_us / 1000.0, (p->end - match.start) / 1e6, p->pass_draws);
    }
    const char *version = port_config_release_version();
    const size_t bytes = 2048 + match.count * 256u + (deep.frames ? pp_report_bytes : 0);
    char *report = (char *)malloc(bytes);
    if (!report) return NULL;
    size_t len = (size_t)snprintf(report, PORT_CLIPBOARD_MAX,
        "%s%s | %s | %s | %s | %u logical CPUs\n"
        "Map ID %d | %s%.2f s, %u frames, %.1f FPS, %u over 50 ms\n"
        "Game CPU %s (%.2f s sampled) | Busiest CPU sample %s\n"
        "Mean draw CPU %s/frame | GPU %s (%u samples)\n"
        "Worst frame %.2f ms at %.2f s | GPU %s | Draw span %.2f ms, begin %.2f ms, pipeline %.2f ms, submit/present %.2f ms\n"
        "%sLast display %ux%u, cap %u, VSync %d, interpolation %d, distance %.0fx, AF %ux, AA %u, sharpening %u, shadows %u/%u, AO %u, reflections %u",
        match_header, *version ? version : "(unversioned)", platform(), match.api, match.gpu, match.cores,
        match.map, match.partial ? "partial capture, " : "", total.elapsed / 1e6, total.frames,
        total.frames * 1e6 / total.elapsed, total.over50, cpu, total.window / 1e6, peak_cpu, draw, gpu, total.gpu_count,
        worst->interval / 1000.0, (worst->end - match.start) / 1e6, peak_gpu, worst->draw / 1000.0,
        worst->begin / 1000.0, worst->pipeline / 1000.0, worst->submit / 1000.0, pass, match.width, match.height, match.cap,
        port_config_vsync(), port_config_frame_interpolation(), (double)port_config_draw_distance(),
        port_config_anisotropy(), port_config_antialiasing(), port_config_sharpening(), port_config_shadow_resolution(),
        port_config_shadow_quality(), port_config_ambient_occlusion(), port_config_reflections());
    if (len >= PORT_CLIPBOARD_MAX - 1) {
        free(report);
        return NULL;
    }
    profile_summary(report, &len, &deep);
    len += (size_t)snprintf(report + len, bytes - len,
        "\n\nGame CPU is time used by all game threads as a percentage of available logical CPUs.\n"
        "Draw CPU is a subset. GPU runs concurrently. These timings do not add up to frame time.\n"
        "CPU windows are sampled about twice a second and counted in the row where they end.\n"
        "Times in milliseconds from the first captured frame. Long games combine adjacent rows.\n"
        "Blank CPU or GPU means unavailable. Draw span includes waits. Begin, pipeline and submit/present are elapsed totals and can overlap it.\n"
        "end_ms,elapsed_ms,frames,fps,peak_ms,over_50ms,game_cpu_pct,cpu_window_ms,draw_cpu_ms_per_frame,gpu_ms_per_frame,gpu_samples,begin_ms,pipeline_ms,submit_present_ms\n");
    for (unsigned i = 0; i < match.count; ++i) {
        const match_row *row = &match.rows[i];
        char usage[24] = "", render[24] = "", device[24] = "";
        if (row->window && match.cores)
            snprintf(usage, sizeof(usage), "%.2f", 100.0 * row->process / row->window / match.cores);
        if (row->draw_count) snprintf(render, sizeof(render), "%.3f", row->draw / 1000.0 / row->draw_count);
        if (row->gpu_count) snprintf(device, sizeof(device), "%.3f", row->gpu / 1000.0 / row->gpu_count);
        const size_t remain = bytes - len;
        const int written = snprintf(report + len, remain,
            "%.1f,%.1f,%u,%.2f,%.3f,%u,%s,%.1f,%s,%s,%u,%.2f,%.2f,%.2f\n",
            (row->end - match.start) / 1000.0, row->elapsed / 1000.0, row->frames, row->frames * 1e6 / row->elapsed,
            row->peak / 1000.0, row->over50, usage, row->window / 1000.0, render, device, row->gpu_count,
            row->begin / 1000.0, row->pipeline / 1000.0, row->submit / 1000.0);
        if (written < 0 || (size_t)written >= remain - 1) {
            free(report);
            return NULL;
        }
        len += (size_t)written;
    }
    if (!append_profile(report, bytes, &len, &deep, match.start)) {
        free(report);
        return NULL;
    }
    return report;
}

PORT_MS_ABI void port_perf_match_begin(int map_id)
{
    lock_match_io();
    const int partial = !port_perf_enabled();
    while (!enter()) port_spin_wait_hint();
    memset(&match, 0, __builtin_offsetof(match_capture, rows));
    match.active = 1;
    match.partial = partial;
    match.map = map_id;
    match.step = 1000000;
    leave();
    unlock_match_io();
}

PORT_MS_ABI void port_perf_match_end(void)
{
    while (!enter()) port_spin_wait_hint();
    if (match.active && !match.stopped) {
        if (!port_perf_enabled()) match_interrupt(1);
        match.stopped = 1;
    }
    leave();
}

// Called with match_io held. Detach from the renderer before formatting or
// flushing the local report. Failed writes keep the newest report in memory.
static void finish_match(int leaving)
{
    while (!enter()) port_spin_wait_hint();
    const int ready = match.active && (leaving || match.stopped);
    if (ready && !port_perf_enabled()) match_interrupt(1);
    if (ready) match.active = 0;
    leave();
    if (ready && match.count) {
        char *report = match_report();
        if (!report) return;
        free(unsaved_match);
        unsaved_match = report;
    }
    // A failed write can be retried on a subsequent export or orderly exit.
    if (unsaved_match && !port_storage_data_write(last_match, unsaved_match, (unsigned)strlen(unsaved_match))) {
        free(unsaved_match);
        unsaved_match = NULL;
    }
}

PORT_MS_ABI void port_perf_match_flush(void)
{
    lock_match_io();
    finish_match(1);
    unlock_match_io();
}

static const char *export_match(int save_file)
{
    // On restart there is no active game or overlay. Read the previous match
    // directly, never fall back to the rolling menu history.
    char *file = unsaved_match;
    unsigned size = 0;
    if (file) size = (unsigned)strlen(file);
    else {
        file = (char *)malloc(match_bytes + 1u);
        if (!file) return "Not enough memory for the last match report.";
        unsigned error = port_storage_data_read(last_match, file, match_bytes, &size);
        if (error || size > match_bytes) {
            free(file);
            return error == 2 ? "No match saved. Enable Performance Profiling and play a multiplayer match."
                              : "Could not read the last match report.";
        }
        file[size] = 0;
    }
    const char *message = "The last match report is incomplete or unreadable.";
    unsigned head = 0;
    while (head + 1 < size && head < PORT_CLIPBOARD_MAX && !(file[head] == '\n' && file[head + 1] == '\n')) ++head;
    if (head >= sizeof(match_header) && head < PORT_CLIPBOARD_MAX && head + 1 < size &&
        !memcmp(file, match_header, sizeof(match_header) - 1) && strlen(file) == size && file[size-1] == '\n') {
        if (save_file) {
            if (port_storage_data_write("performance-match.txt", file, size))
                message = "Could not save the match report. Try Copy Last Match Summary.";
            else
                message = saved_notice("performance-match.txt");
        } else {
            char text[PORT_CLIPBOARD_MAX];
            memcpy(text, file, head);
            text[head] = 0;
            message = port_clipboard_set(text) ? "Last match summary copied. Paste it into your bug report."
                                               : "Clipboard unavailable. Use Save Last Match Report instead.";
        }
    }
    if (file != unsaved_match) free(file);
    return message;
}

PORT_MS_ABI const char *port_perf_match_export(int save_file)
{
    lock_match_io();
    finish_match(0);
    const char *message = export_match(save_file);
    unlock_match_io();
    return message;
}
