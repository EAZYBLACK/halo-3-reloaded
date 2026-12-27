#include "profile_host.h"
#include <dirent.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

#define PROFILE_NV_OPEN() dlopen("libnvidia-ml.so.1", RTLD_LOCAL | RTLD_LAZY)
#define PROFILE_NV_CLOSE dlclose
#define PROFILE_SYMBOL dlsym
#include "profile_nvml.inl"

void port_profile_host_pause(void) { usleep(50000); }
unsigned long long port_profile_thread_id(void) { return (unsigned long long)syscall(SYS_gettid); }
unsigned long long port_profile_thread_cpu(unsigned long long *cycles)
{
    *cycles = 0;
    struct timespec t;
    return clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t) ? ~0ull : t.tv_sec * 1000000ull + t.tv_nsec / 1000;
}

static int read_number(const char *path)
{
    int value;
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    int ok = fscanf(f, "%d", &value) == 1;
    fclose(f);
    return ok ? value : -1;
}

static int last_throttle = -1;
static void linux_sensors(profile_host *out)
{
    int khz = read_number("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
    if (khz > 0) out->cpu_mhz = khz / 1000;
    int throttle = read_number("/sys/devices/system/cpu/cpu0/thermal_throttle/package_throttle_count");
    if (throttle >= 0 && last_throttle >= 0 && throttle >= last_throttle) out->cpu_limit = throttle > last_throttle;
    last_throttle = throttle;
    // AMD APUs (including Steam Deck) expose utilization on the DRM device
    // and clocks/temperature under the matching amdgpu hwmon directory.
    DIR *hw = opendir("/sys/class/hwmon");
    if (!hw) return;
    struct dirent *node;
    while ((node = readdir(hw))) {
        if (strncmp(node->d_name, "hwmon", 5)) continue;
        char path[384], name[64];
        snprintf(path, sizeof(path), "/sys/class/hwmon/%s/name", node->d_name);
        FILE *f = fopen(path, "r");
        if (!f) continue;
        int ok = fscanf(f, "%63s", name);
        fclose(f);
        if (ok != 1) continue;
        snprintf(path, sizeof(path), "/sys/class/hwmon/%s/temp1_input", node->d_name);
        int temp = read_number(path);
        temp = temp >= 0 && temp < 150000 ? temp / 1000 : -1;
        if (!strcmp(name, "k10temp") || !strcmp(name, "coretemp") || !strcmp(name, "zenpower")) {
            if (temp > out->cpu_c) out->cpu_c = temp;
        } else if (!strcmp(name, "amdgpu") && out->gpu_busy < 0) {
            out->gpu_c = temp;
            snprintf(path, sizeof(path), "/sys/class/hwmon/%s/device/gpu_busy_percent", node->d_name);
            int busy = read_number(path);
            if (busy >= 0 && busy <= 100) out->gpu_busy = busy;
            snprintf(path, sizeof(path), "/sys/class/hwmon/%s/freq1_input", node->d_name);
            unsigned long long hz;
            f = fopen(path, "r");
            if (f) {
                if (fscanf(f, "%llu", &hz) == 1 && hz) out->gpu_mhz = (int)(hz / 1000000);
                fclose(f);
            }
            snprintf(path, sizeof(path), "/sys/class/hwmon/%s/temp1_crit_alarm", node->d_name);
            int alarm = read_number(path);
            if (alarm >= 0) out->gpu_limit = !!alarm;
        }
    }
    closedir(hw);
}

void port_profile_host_read(profile_host *out)
{
    nv_sample(out);
    linux_sensors(out);
    FILE *f = fopen("/proc/stat", "r");
    if (f) {
        unsigned long long user, nice, sys, idle, wait, irq, soft, steal;
        if (fscanf(f, "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
                   &user, &nice, &sys, &idle, &wait, &irq, &soft, &steal) == 8) {
            out->system_busy = user + nice + sys + irq + soft + steal;
            out->system_total = out->system_busy + idle + wait;
        }
        fclose(f);
    }
    const long hz = sysconf(_SC_CLK_TCK);
    DIR *dir = hz > 0 ? opendir("/proc/self/task") : NULL;
    if (!dir) return;
    struct dirent *node;
    while ((node = readdir(dir))) {
        if (node->d_name[0] < '0' || node->d_name[0] > '9') continue;
        if (out->count == profile_thread_limit) { out->truncated = 1; break; }
        char path[300], text[1024];
        snprintf(path, sizeof(path), "/proc/self/task/%s/stat", node->d_name);
        f = fopen(path, "r");
        if (!f) continue;
        char *line = fgets(text, sizeof(text), f);
        fclose(f);
        // The comm field may itself contain spaces or parentheses.
        char *tail = line ? strrchr(line, ')') : NULL;
        unsigned long long user, kernel, birth;
        if (tail && sscanf(tail + 1, " %*c %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %llu %llu "
                           "%*s %*s %*s %*s %*s %*s %llu", &user, &kernel, &birth) == 3) {
            out->threads[out->count++] = (profile_thread){strtoull(node->d_name, NULL, 10), birth,
                                                          (user + kernel) * 1000000ull / hz};
        }
    }
    closedir(dir);
}

void port_profile_host_close(void) { last_throttle = -1; nv_close(); }
