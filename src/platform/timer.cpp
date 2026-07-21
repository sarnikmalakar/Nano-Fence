#include "timer.hpp"

namespace NanoFence {
namespace Platform {

uint64_t read_hardware_counter() noexcept {
    uint32_t eax, edx;
    
    // LFENCE (Load Fence) acts as a strict execution barrier on x86_64 chips like Haswell.
    // It blocks subsequent instructions from executing speculatively until RDTSC 
    // captures the exact hardware counter value. The "memory" clobber tells the C++
    // compiler to completely drop register caching across this instruction block.
    asm volatile(
        "lfence\n\t"
        "rdtsc\n\t"
        : "=a"(eax), "=d"(edx)
        :
        : "memory"
    );
    
    return (static_cast<uint64_t>(edx) << 32) | eax;
}

uint64_t calibrate_timer_overhead() noexcept {
    constexpr int iterations = 10000;
    uint64_t total_overhead = 0;
    
    for (int i = 0; i < iterations; ++i) {
        uint64_t start = read_hardware_counter();
        uint64_t end = read_hardware_counter();
        if (end > start) {
            total_overhead += (end - start);
        }
    }
    
    return total_overhead / iterations;
}

} // namespace Platform
} // namespace NanoFence