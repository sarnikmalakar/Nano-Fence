# NanoFence

**NanoFence** is a lightweight C++ microbenchmarking suite (built with Google Benchmark and `xmake`) that measures CPU cache hierarchy latency, serialized TSC timing overhead, and TLB eviction behavior on x86-64 Linux.

## Overview & Architecture

```text
src/
├── main.cpp                          # Core-pinned harness & rate counters
├── platform/timer.{hpp,cpp}          # Serialized TSC start/end & calibration
├── core/stats.{hpp,cpp}              # Online variance accumulator (Welford)
└── benchmarks/
    ├── cache_staircase.{hpp,cpp}     # 64B-aligned random pointer chase
    └── pipeline_disruptor.{hpp,cpp}  # TLB eviction & branch stress loops
```

## Key Architectural Features

* **Serialized TSC Timing:** Uses `lfence; rdtsc` (start) and `rdtscp; lfence` (end) with minimum-delta calibration across 10,000 iterations to reject OS jitter.
* **Cache-Line Isolation:** Links `alignas(64)` nodes into a single random cycle to prevent same-line spatial hits and defeat hardware prefetchers.
* **Prefaulted TLB Sweeps:** Allocates and prefaults memory outside the timed loop, using `DoNotOptimize` and `asm volatile` sinks to prevent dead-code elimination.
* **Core-Pinned Harness:** Locks execution to a single core (`sched_setaffinity`) and outputs normalized `ns_per_chase` and `ns_per_page` counters.

## Benchmark

**Run (flat clock, ASLR off, pinned to core 0):**
```bash
sudo cpupower frequency-set -g performance
xmake && setarch $(uname -m) -R taskset -c 0 ./build/linux/x86_64/release/nanofence
```

**Results — Intel Core i3 Haswell @ 3.49 GHz (Timer overhead: `32 cycles`):**

| Benchmark | Size / Stride | Latency | ~Cycles | Regime |
| :--- | :--- | :--- | :--- | :--- |
| `BM_CacheStaircase` | 4–16 KiB | `1.15 ns/chase` | ~4 | L1d hit (32 KiB) |
| `BM_CacheStaircase` | 64 KiB | `3.46 ns/chase` | ~12 | L2 hit (256 KiB) |
| `BM_CacheStaircase` | 256 KiB | `5.32 ns/chase` | ~19 | L2 → L3 transition |
| `BM_CacheStaircase` | 1 MiB | `12.01 ns/chase` | ~42 | L3 hit (3 MiB) |
| `BM_CacheStaircase` | 4 MiB | `45.45 ns/chase` | ~159 | DRAM past L3 |
| `BM_CacheStaircase` | 16 MiB | `77.21 ns/chase` | ~270 | DRAM + STLB miss |
| `BM_TLBEviction` | 4 KiB (100p) | `6.48 ns/page` | ~23 | STLB-resident |
| `BM_TLBEviction` | 2 MiB (100p) | `16.10 ns/page` | ~56 | Sustained TLB eviction |