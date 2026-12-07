#include "SystemLoad.h"

#include <algorithm>
#include <chrono>
#include <thread>
#include <sys/resource.h>

#if defined (__APPLE__)
 #include <CoreFoundation/CoreFoundation.h>
 #include <IOKit/IOKitLib.h>
#endif

namespace SystemLoad
{
    double cpuShare()
    {
        static double lastUsed = -1.0;
        static std::chrono::steady_clock::time_point lastAt;

        rusage u {};
        if (getrusage (RUSAGE_SELF, &u) != 0) return 0.0;
        const double used = (double) u.ru_utime.tv_sec + (double) u.ru_utime.tv_usec * 1e-6
                          + (double) u.ru_stime.tv_sec + (double) u.ru_stime.tv_usec * 1e-6;
        const auto now = std::chrono::steady_clock::now();
        double share = 0.0;
        if (lastUsed >= 0.0)
        {
            const double wall = std::chrono::duration<double> (now - lastAt).count();
            const double cores = (double) std::max (1u, std::thread::hardware_concurrency());
            if (wall > 0.0) share = (used - lastUsed) / (wall * cores);
        }
        lastUsed = used; lastAt = now;
        return std::min (1.0, std::max (0.0, share));
    }

    double gpuShare()
    {
       #if defined (__APPLE__)
        io_iterator_t it = 0;
        if (IOServiceGetMatchingServices (0, IOServiceMatching ("IOAccelerator"), &it) != KERN_SUCCESS) return -1.0;
        double best = -1.0;
        for (io_object_t e = IOIteratorNext (it); e != 0; e = IOIteratorNext (it))
        {
            if (auto stats = (CFDictionaryRef) IORegistryEntryCreateCFProperty (e, CFSTR ("PerformanceStatistics"), kCFAllocatorDefault, 0))
            {
                if (CFGetTypeID (stats) == CFDictionaryGetTypeID())
                {
                    auto n = (CFNumberRef) CFDictionaryGetValue (stats, CFSTR ("Device Utilization %"));
                    double v = 0.0;
                    if (n != nullptr && CFGetTypeID (n) == CFNumberGetTypeID() && CFNumberGetValue (n, kCFNumberDoubleType, &v))
                        best = std::max (best, v / 100.0);
                }
                CFRelease (stats);
            }
            IOObjectRelease (e);
        }
        IOObjectRelease (it);
        return best < 0.0 ? -1.0 : std::min (1.0, best);
       #else
        return -1.0;
       #endif
    }
}
