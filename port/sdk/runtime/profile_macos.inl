#include "profile_host.h"
#include <mach/mach.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <objc/message.h>
#include <objc/runtime.h>

void port_profile_host_pause(void) { usleep(50000); }
unsigned long long port_profile_thread_id(void)
{
    uint64_t id = 0;
    pthread_threadid_np(NULL, &id);
    return id;
}
unsigned long long port_profile_thread_cpu(unsigned long long *cycles)
{
    *cycles = 0;
    struct timespec t;
    return clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t) ? ~0ull : t.tv_sec * 1000000ull + t.tv_nsec / 1000;
}

static int gpu_property(CFDictionaryRef stats, CFStringRef key)
{
    CFNumberRef value = (CFNumberRef)CFDictionaryGetValue(stats, key);
    int n = -1;
    return value && CFGetTypeID(value) == CFNumberGetTypeID() &&
           CFNumberGetValue(value, kCFNumberIntType, &n) ? n : -1;
}

static void mac_sensors(profile_host *out)
{
    // NSProcessInfo.thermalState is public system-wide thermal pressure.
    // It does not report degrees or prove that a frequency cap was applied.
    id (*send)(id, SEL) = (id (*)(id, SEL))objc_msgSend;
    id pool = send(send((id)objc_getClass("NSAutoreleasePool"), sel_registerName("alloc")), sel_registerName("init"));
    id info = send((id)objc_getClass("NSProcessInfo"), sel_registerName("processInfo"));
    if (info)
        out->thermal = (int)((long (*)(id, SEL))objc_msgSend)(info, sel_registerName("thermalState"));
    ((void (*)(id, SEL))objc_msgSend)(pool, sel_registerName("drain"));

    io_iterator_t it;
    if (IOServiceGetMatchingServices(MACH_PORT_NULL, IOServiceMatching("IOAccelerator"), &it) != KERN_SUCCESS)
        return;
    io_service_t service;
    while ((service = IOIteratorNext(it))) {
        CFTypeRef stats = IORegistryEntryCreateCFProperty(service, CFSTR("PerformanceStatistics"), NULL, 0);
        IOObjectRelease(service);
        if (!stats) continue;
        if (CFGetTypeID(stats) == CFDictionaryGetTypeID()) {
            int busy = gpu_property(stats, CFSTR("Device Utilization %"));
            if (busy >= 0 && busy <= 100 && busy > out->gpu_busy) {
                out->gpu_busy = busy;
                int mhz = gpu_property(stats, CFSTR("GPU Core Clock(MHz)"));
                int temp = gpu_property(stats, CFSTR("Temperature(C)"));
                out->gpu_mhz = mhz > 0 ? mhz : -1;
                out->gpu_c = temp > 0 && temp < 150 ? temp : -1;
            }
        }
        CFRelease(stats);
    }
    IOObjectRelease(it);
}

void port_profile_host_read(profile_host *out)
{
    mac_sensors(out);
    host_cpu_load_info_data_t cpu;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    mach_port_t host = mach_host_self();
    if (host_statistics(host, HOST_CPU_LOAD_INFO, (host_info_t)&cpu, &count) == KERN_SUCCESS) {
        out->system_busy = (unsigned long long)cpu.cpu_ticks[CPU_STATE_USER] + cpu.cpu_ticks[CPU_STATE_SYSTEM]
                           + cpu.cpu_ticks[CPU_STATE_NICE];
        out->system_total = out->system_busy + cpu.cpu_ticks[CPU_STATE_IDLE];
    }
    mach_port_deallocate(mach_task_self(), host);
    thread_act_array_t threads;
    if (task_threads(mach_task_self(), &threads, &count) != KERN_SUCCESS) return;
    for (unsigned i = 0; i < count; ++i) {
        thread_identifier_info_data_t key;
        thread_basic_info_data_t stat;
        mach_msg_type_number_t ids = THREAD_IDENTIFIER_INFO_COUNT, fields = THREAD_BASIC_INFO_COUNT;
        if (out->count == profile_thread_limit) out->truncated = 1;
        else if (thread_info(threads[i], THREAD_IDENTIFIER_INFO, (thread_info_t)&key, &ids) == KERN_SUCCESS &&
                 thread_info(threads[i], THREAD_BASIC_INFO, (thread_info_t)&stat, &fields) == KERN_SUCCESS) {
            unsigned long long us = (stat.user_time.seconds + stat.system_time.seconds) * 1000000ull
                                    + stat.user_time.microseconds + stat.system_time.microseconds;
            out->threads[out->count++] = (profile_thread){key.thread_id, 0, us};
        }
        mach_port_deallocate(mach_task_self(), threads[i]);
    }
    vm_deallocate(mach_task_self(), (vm_address_t)threads, sizeof(*threads) * count);
}
void port_profile_host_close(void) {}
