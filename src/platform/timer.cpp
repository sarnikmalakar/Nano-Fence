#include "timer.hpp"
#include <limits>

namespace NanoFence {
namespace Platform {

uint64_t read_tsc_start() noexcept {
    uint32_t eax, edx;

    asm volatile(
        "lfence\n\t"
        "rdtsc\n\t"
        : "=a"(eax), "=d"(edx)
        :
        : "memory"
    );

    return (static_cast<uint64_t>(edx) << 32) | eax;
}

uint64_t read_tsc_end() noexcept {
    uint32_t eax, edx;

    // RDTSCP writes the IA32_TSC_AUX MSR into ECX/RCX, so "rcx" must be clobbered.
    asm volatile(
        "rdtscp\n\t"
        "lfence\n\t"
        : "=a"(eax), "=d"(edx)
        :
        : "rcx", "memory"
    );

    return (static_cast<uint64_t>(edx) << 32) | eax;
}

uint64_t calibrate_timer_overhead() noexcept {
    constexpr int warmup_iterations = 1000;
    constexpr int iterations = 10000;

    // Warm up the instruction cache and pipeline before recording minimums.
    for (int i = 0; i < warmup_iterations; ++i) {
        volatile uint64_t s = read_tsc_start();
        volatile uint64_t e = read_tsc_end();
        (void)s;
        (void)e;
    }

    uint64_t min_overhead = std::numeric_limits<uint64_t>::max();

    for (int i = 0; i < iterations; ++i) {
        uint64_t start = read_tsc_start();
        uint64_t end = read_tsc_end();
        if (end > start) {
            uint64_t delta = end - start;
            if (delta < min_overhead) {
                min_overhead = delta;
            }
        }
    }

    return (min_overhead == std::numeric_limits<uint64_t>::max()) ? 0 : min_overhead;
}

} // namespace Platform
} // namespace NanoFence