#ifndef NANOFENCE_BENCHMARKS_CACHE_STAIRCASE_HPP
#define NANOFENCE_BENCHMARKS_CACHE_STAIRCASE_HPP

#include <cstddef>
#include <cstdint>

namespace NanoFence {
namespace Benchmarks {

    struct PointerMaze {
        void* entry_point; // Hot entry point for pointer chasing loop
        void* base_ptr;    // Exact heap root for std::free()
    };

    // Allocates and randomizes a cyclic pointer chain over a target buffer size
    PointerMaze prepare_pointer_maze(size_t buffer_bytes) noexcept;
    
    // Safely frees the allocated pointer maze memory
    void destroy_pointer_maze(PointerMaze maze) noexcept;

} // namespace Benchmarks
} // namespace NanoFence

#endif // NANOFENCE_BENCHMARKS_CACHE_STAIRCASE_HPP