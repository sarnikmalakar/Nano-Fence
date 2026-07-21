#include "benchmarks/pipeline_disruptor.hpp"
#include "platform/timer.hpp"
#include <cstdlib>
#include <vector>

namespace NanoFence {
namespace Benchmarks {

uint64_t induce_tlb_eviction_stride(size_t stride_bytes, size_t iterations) noexcept {
    size_t total_size = stride_bytes * iterations;
    void* raw_mem = nullptr;
    
    if (posix_memalign(&raw_mem, 64, total_size) != 0) return 0;
    
    uint8_t* bytes = static_cast<uint8_t*>(raw_mem);
    uint64_t accumulator = 0;

    uint64_t start = Platform::read_hardware_counter();
    for (size_t i = 0; i < iterations; ++i) {
        // Jump across large memory page boundaries
        bytes[i * stride_bytes] += 1;
        accumulator += bytes[i * stride_bytes];
    }
    uint64_t end = Platform::read_hardware_counter();

    std::free(raw_mem);
    return (end > start) ? (end - start) : 0;
}

uint64_t execute_chaotic_branch_loop(const uint8_t* entropy_buffer, size_t length) noexcept {
    if (!entropy_buffer || length == 0) return 0;

    uint64_t value = 0;
    uint64_t start = Platform::read_hardware_counter();
    
    for (size_t i = 0; i < length; ++i) {
        // High-entropy conditional branch to blind Branch Target Buffer (BTB)
        if (entropy_buffer[i] & 0x01) {
            value += entropy_buffer[i];
        } else {
            value ^= entropy_buffer[i];
        }
    }
    
    uint64_t end = Platform::read_hardware_counter();
    return (end > start) ? (end - start) : value;
}

} // namespace Benchmarks
} // namespace NanoFence