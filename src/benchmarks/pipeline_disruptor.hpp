#ifndef NANOFENCE_BENCHMARKS_PIPELINE_DISRUPTOR_HPP
#define NANOFENCE_BENCHMARKS_PIPELINE_DISRUPTOR_HPP

#include <cstddef>
#include <cstdint>

namespace NanoFence {
namespace Benchmarks {

    // Forces Translation Lookaside Buffer (TLB) misses across 2MB page boundaries
    uint64_t induce_tlb_eviction_stride(size_t stride_bytes, size_t iterations) noexcept;

    // Blinds the Branch Target Buffer (BTB) using unpredictable entropy arrays
    uint64_t execute_chaotic_branch_loop(const uint8_t* entropy_buffer, size_t length) noexcept;

} // namespace Benchmarks
} // namespace NanoFence

#endif // NANOFENCE_BENCHMARKS_PIPELINE_DISRUPTOR_HPP