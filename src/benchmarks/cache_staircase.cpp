#include "cache_staircase.hpp"
#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <cstdlib>

namespace NanoFence {
namespace Benchmarks {

PointerMaze prepare_pointer_maze(size_t buffer_bytes) noexcept {
    size_t num_elements = buffer_bytes / sizeof(void*);
    if (num_elements < 2) return {nullptr, nullptr};

    void** buffer = nullptr;
    // 64-byte alignment to match Intel cache line size
    if (posix_memalign(reinterpret_cast<void**>(&buffer), 64, buffer_bytes) != 0) {
        return {nullptr, nullptr};
    }

    std::vector<size_t> indices(num_elements);
    std::iota(indices.begin(), indices.end(), 0);

    // Shatter stride prefetch patterns using a random permutation vector
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(indices.begin(), indices.end(), g);

    // Build the cyclic pointer ring graph
    for (size_t i = 0; i < num_elements - 1; ++i) {
        buffer[indices[i]] = &buffer[indices[i + 1]];
    }
    buffer[indices[num_elements - 1]] = &buffer[indices[0]];

    return { reinterpret_cast<void*>(&buffer[indices[0]]), static_cast<void*>(buffer) };
}

void destroy_pointer_maze(PointerMaze maze) noexcept {
    if (maze.base_ptr) {
        std::free(maze.base_ptr); // Clean, crash-free heap deallocation
    }
}

} // namespace Benchmarks
} // namespace NanoFence