#include <iostream>
#include <cstdlib>
#include <sched.h>
#include <benchmark/benchmark.h>
#include "platform/timer.hpp"
#include "benchmarks/cache_staircase.hpp"
#include "benchmarks/pipeline_disruptor.hpp"

static void pin_to_core(int core_id) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    sched_setaffinity(0, sizeof(cpu_set_t), &cpuset);
}

static void BM_CacheStaircase(benchmark::State& state) {
    const size_t buffer_bytes = static_cast<size_t>(state.range(0));

    NanoFence::Benchmarks::PointerMaze maze = NanoFence::Benchmarks::prepare_pointer_maze(buffer_bytes);
    if (!maze.entry_point) {
        state.SkipWithError("Failed to allocate cache-line aligned buffer!");
        return;
    }

    void** current = static_cast<void**>(maze.entry_point);

    for (auto _ : state) {
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);
        current = static_cast<void**>(*current);

        benchmark::DoNotOptimize(current);
    }

    NanoFence::Benchmarks::destroy_pointer_maze(maze);
    state.SetItemsProcessed(state.iterations() * 16);
    state.counters["ns_per_chase"] = benchmark::Counter(
        static_cast<double>(state.iterations() * 16),
        benchmark::Counter::kIsRate | benchmark::Counter::kInvert
    );
}

BENCHMARK(BM_CacheStaircase)
    ->RangeMultiplier(4)
    ->Range(4 * 1024, 16 * 1024 * 1024)
    ->Unit(benchmark::kNanosecond);

static void BM_TLBEviction(benchmark::State& state) {
    const size_t stride = static_cast<size_t>(state.range(0));
    constexpr size_t num_pages = 100;
    const size_t total_size = stride * num_pages;

    void* raw_mem = nullptr;
    if (posix_memalign(&raw_mem, 4096, total_size) != 0) {
        state.SkipWithError("Failed to allocate TLB eviction buffer!");
        return;
    }

    uint8_t* bytes = static_cast<uint8_t*>(raw_mem);
    // Prefault once outside the timed loop
    for (size_t i = 0; i < num_pages; ++i) {
        bytes[i * stride] = 0;
    }

    uint64_t accumulator = 0;
    for (auto _ : state) {
        for (size_t i = 0; i < num_pages; ++i) {
            bytes[i * stride] += 1;
            accumulator += bytes[i * stride];
        }
        benchmark::DoNotOptimize(accumulator);
    }

    std::free(raw_mem);
    state.SetItemsProcessed(state.iterations() * num_pages);
    state.counters["ns_per_page"] = benchmark::Counter(
        static_cast<double>(state.iterations() * num_pages),
        benchmark::Counter::kIsRate | benchmark::Counter::kInvert
    );
}
BENCHMARK(BM_TLBEviction)->Arg(4096)->Arg(2 * 1024 * 1024);

int main(int argc, char** argv) {
    pin_to_core(0);

    std::cout << "========================================================\n";
    std::cout << "   NanoFence: Microarchitectural Subsystem Evaluator    \n";
    std::cout << "========================================================\n";

    uint64_t timer_tax = NanoFence::Platform::calibrate_timer_overhead();
    std::cout << "[+] Hardware Serialized Timer Cost: " << timer_tax << " clock cycles.\n\n";

    ::benchmark::Initialize(&argc, argv);
    if (::benchmark::ReportUnrecognizedArguments(argc, argv)) return 1;
    ::benchmark::RunSpecifiedBenchmarks();

    return 0;
}