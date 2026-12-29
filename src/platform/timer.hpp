#ifndef NANOFENCE_PLATFORM_TIMER_HPP
#define NANOFENCE_PLATFORM_TIMER_HPP

#include <cstdint>

namespace NanoFence {
namespace Platform {

    /**
     * @brief Reads the TSC at the start of a timed region.
     * Uses LFENCE; RDTSC to serialize prior execution and prevent subsequent
     * benchmark instructions from executing before the timestamp is captured.
     */
    uint64_t read_tsc_start() noexcept;

    /**
     * @brief Reads the TSC at the end of a timed region.
     * Uses RDTSCP; LFENCE so all prior instructions finish retiring before
     * the counter is read, and subsequent instructions cannot pull ahead.
     */
    uint64_t read_tsc_end() noexcept;

    /**
     * @brief Computes the minimum back-to-back cycle cost of read_tsc_start()
     * followed by read_tsc_end(). Uses the minimum across iterations to reject
     * right-skewed outliers from SMIs and OS scheduler preemptions.
     */
    uint64_t calibrate_timer_overhead() noexcept;

} // namespace Platform
} // namespace NanoFence

#endif // NANOFENCE_PLATFORM_TIMER_HPP