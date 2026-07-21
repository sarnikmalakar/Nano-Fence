#include <iostream>
#include <benchmark/benchmark.h>
#include "platform/timer.hpp"
#include "benchmarks/cache_staircase.hpp"
#include "benchmarks/pipeline_disruptor.hpp"

static void BM_CacheStaircase(benchmark::State& state) {
    const size_t buffer_bytes = static_cast<size_t>(state.range(0));
    
    NanoFence::Benchmarks::PointerMaze maze = NanoFence::Benchmarks::prepare_pointer_maze(buffer_bytes);
    if (!maze.entry_point) {
        state.SkipWithError("Failed to allocate cache-line aligned buffer!");
        return;
    }

    void** current = static_cast<void**>(maze.entry_point);

    for (auto _ : state) {
        // 16 pointer steps to amortize loop counter overhead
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

    benchmark::ClobberMemory();
    NanoFence::Benchmarks::destroy_pointer_maze(maze);
    state.SetItemsProcessed(state.iterations() * 16);
}

BENCHMARK(BM_CacheStaircase)
    ->RangeMultiplier(4)
    ->Range(4 * 1024, 16 * 1024 * 1024)
    ->Unit(benchmark::kNanosecond);

static void BM_TLBEviction(benchmark::State& state) {
    const size_t stride = static_cast<size_t>(state.range(0));
    for (auto _ : state) {
        uint64_t cycles = NanoFence::Benchmarks::induce_tlb_eviction_stride(stride, 100);
        benchmark::DoNotOptimize(cycles);
    }
}
BENCHMARK(BM_TLBEviction)->Arg(4096)->Arg(2 * 1024 * 1024);

int main(int argc, char** argv) {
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