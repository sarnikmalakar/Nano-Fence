# NanoFence ⚡

> **Bare-metal C++20 microarchitectural evaluator measuring hardware execution boundaries, memory latency staircases, and TLB eviction penalties.**

---

## Overview & Architecture

**NanoFence** is a bare-metal microarchitectural evaluator built in modern **C++20** and **x86_64 inline assembly**. Designed for systems engineers, low-latency core developers, and infrastructure teams, NanoFence accurately evaluates physical silicon performance—measuring **L1/L2/L3 cache latency cliffs**, **TLB page-walk penalties**, and **instruction pipeline serialization overhead**—by eliminating OS jitter, power-state dynamic switching, and speculative execution side effects.

### Key Architectural Features

* **Hardware Serialized Timestamping (`LFENCE + RDTSC`):** Uses inline assembly execution barriers around hardware cycle counters to prevent out-of-order CPU pipelines from speculatively reordering timer operations.
* **Prefetcher-Blind Pointer Maze:** Constructs randomized cyclic ring graphs over cache-line aligned allocations (`posix_memalign`), completely breaking hardware stream prefetchers to isolate raw memory subsystem latency.
* **TLB Thrashing Analysis:** Evaluates virtual-to-physical address translation penalties across standard 4 KiB pages versus 2 MiB huge-page boundaries.
* **Register-Only Analytics Engine:** Employs **Welford’s Algorithm** for online mean and variance calculations directly within CPU registers, keeping statistical metric collection cache-invisible.
* **Hardware Determinism Harness:** Includes automated shell automation to lock CPU frequency governors to `performance`, disable Intel Turbo Boost, and freeze Address Space Layout Randomization (ASLR).

---

## Empirical Benchmark Results & OS State Comparison

The traces below demonstrate why kernel-level state locking is mandatory for microbenchmarking. The data was captured back-to-back on an x86_64 Haswell architecture host running Ubuntu Linux.

### Microarchitectural Summary Table

| Working Set Size / Test | Target Hardware Component | Deterministic State (`disable_turbo.sh`) | Standard OS State (`enable_turbo.sh`) | Performance Impact / Jitter |
| :--- | :--- | :--- | :--- | :--- |
| **Timer Cost** | Serialized `RDTSC` | **33 cycles** | **162 cycles** | **~4.9x higher timer latency** |
| **4 KiB** | L1 Data Cache | **18.4 ns** (869M ops/s) | **81.4 ns** (196M ops/s) | **~4.4x latency degradation** |
| **16 KiB** | L1 Data Cache Boundary | **18.4 ns** (867M ops/s) | **82.1 ns** (195M ops/s) | **~4.4x latency degradation** |
| **64 KiB** | L2 Unified Cache | **38.0 ns** (421M ops/s) | **172.0 ns** (92M ops/s) | **~4.5x latency degradation** |
| **262 KiB** | L2 Cache Boundary | **62.7 ns** (255M ops/s) | **296.0 ns** (54M ops/s) | **~4.7x latency degradation** |
| **1048 KiB (1 MB)** | L3 Unified Cache | **161.0 ns** (99M ops/s) | **719.0 ns** (22M ops/s) | **~4.5x latency degradation** |
| **4194 KiB (4 MB)** | L3 Cache Boundary | **534.0 ns** (29M ops/s) | **1421.0 ns** (11M ops/s) | **~2.6x latency degradation** |
| **16777 KiB (16 MB)** | Main Memory (DRAM) | **1090.0 ns** (14M ops/s) | **2223.0 ns** (7M ops/s) | **~2.0x latency degradation** |
| **TLB Eviction (2 MB)** | Page-Table Walker | **237,827.0 ns** | **1,025,277.0 ns** | **~4.3x translation penalty** |

---

### Terminal Execution Traces

#### 1. Deterministic Mode (`sudo ./scripts/disable_turbo.sh`)
* **System State:** Governor locked to `performance` | Intel Turbo Boost `disabled` | ASLR `disabled`
* **Hardware Timer Overhead:** `33 clock cycles`

```text
BM_CacheStaircase/4096               18.4 ns         18.4 ns   items_per_second=869.217M/s
BM_CacheStaircase/16384              18.4 ns         18.4 ns   items_per_second=867.890M/s
BM_CacheStaircase/65536              38.0 ns         38.0 ns   items_per_second=421.145M/s
BM_CacheStaircase/262144             62.7 ns         62.7 ns   items_per_second=255.123M/s
BM_CacheStaircase/1048576             161 ns          161 ns   items_per_second=99.3387M/s
BM_CacheStaircase/4194304             534 ns          534 ns   items_per_second=29.9556M/s
BM_CacheStaircase/16777216           1090 ns         1089 ns   items_per_second=14.6867M/s
BM_TLBEviction/4096                   811 ns          811 ns
BM_TLBEviction/2097152             237827 ns       237765 ns
```



#### 2. Standard OS Mode (`sudo ./scripts/enable_turbo.sh`)
* **System State:** Governor set to `powersave` | Intel Turbo Boost `enabled` | ASLR `enabled`
* **Hardware Timer Overhead:** `162 clock cycles`

```text
BM_CacheStaircase/4096               81.4 ns         81.4 ns   items_per_second=196.629M/s
BM_CacheStaircase/16384              82.1 ns         82.0 ns   items_per_second=195.083M/s
BM_CacheStaircase/65536               172 ns          172 ns   items_per_second=92.8874M/s
BM_CacheStaircase/262144              296 ns          296 ns   items_per_second=54.0823M/s
BM_CacheStaircase/1048576             719 ns          719 ns   items_per_second=22.2497M/s
BM_CacheStaircase/4194304            1421 ns         1420 ns   items_per_second=11.2676M/s
BM_CacheStaircase/16777216           2223 ns         2223 ns   items_per_second=7.19846M/s
BM_TLBEviction/4096                  3620 ns         3619 ns
BM_TLBEviction/2097152            1025277 ns      1024629 ns