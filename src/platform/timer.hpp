#ifndef NANOFENCE_PLATFORM_TIMER_HPP
#define NANOFENCE_PLATFORM_TIMER_HPP

#include <cstdint>

namespace NanoFence {
namespace Platform {

    /**
     * @brief Reads the hardware timestamp counter (TSC) with absolute pipeline serialization.
     * Guarantees that the CPU cannot execute benchmarks out of order across this line.
     */
    uint64_t read_hardware_counter() noexcept;

    /**
     * @brief Computes the baseline clock cycle cost introduced by the timing instructions themselves.
     * Allows NanoFence to subtract its own "timer tax" for pure nanosecond telemetry.
     */
    uint64_t calibrate_timer_overhead() noexcept;

} // namespace Platform
} // namespace NanoFence

#endif // NANOFENCE_PLATFORM_TIMER_HPP