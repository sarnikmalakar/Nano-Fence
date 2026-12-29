#include "cache_staircase.hpp"
#include <vector>
#include <numeric>
#include <random>
#include <algorithm>
#include <cstdlib>

namespace NanoFence {
namespace Benchmarks {

namespace {
struct alignas(64) Node {
    Node* next;
};
} // namespace

PointerMaze prepare_pointer_maze(size_t buffer_bytes) noexcept {
    const size_t num_nodes = buffer_bytes / sizeof(Node);
    if (num_nodes < 2) return {nullptr, nullptr};

    void* raw = nullptr;
    if (posix_memalign(&raw, 64, num_nodes * sizeof(Node)) != 0) {
        return {nullptr, nullptr};
    }

    Node* nodes = static_cast<Node*>(raw);
    std::vector<size_t> indices(num_nodes);
    std::iota(indices.begin(), indices.end(), 0);

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(indices.begin(), indices.end(), g);

    // Link one random single cycle across distinct 64-byte cache lines.
    for (size_t i = 0; i < num_nodes - 1; ++i) {
        nodes[indices[i]].next = &nodes[indices[i + 1]];
    }
    nodes[indices[num_nodes - 1]].next = &nodes[indices[0]];

    return { reinterpret_cast<void*>(&nodes[indices[0]]), raw };
}

void destroy_pointer_maze(PointerMaze maze) noexcept {
    if (maze.base_ptr) {
        std::free(maze.base_ptr);
    }
}

} // namespace Benchmarks
} // namespace NanoFence