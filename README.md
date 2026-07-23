# CubeSat QMR (Quadruple Modular Redundancy) on Raspberry Pi 5

![Platform](https://img.shields.io/badge/Platform-Raspberry%20Pi%205-red)
![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![License](https://img.shields.io/badge/License-MIT-green)

A deterministic, real-time, software-based Quadruple Modular Redundancy (QMR) voting architecture designed for High-Performance COTS hardware in CubeSat On-Board Computers (OBC).

Developed to mitigate Single Event Upsets (SEU / Bit-Flip Errors) induced by cosmic radiation in Low Earth Orbit (LEO).

---

## 🔬 Benchmark & Hardware Performance

Validated on **Raspberry Pi 5 (Quad-core ARM Cortex-A76)** using C++17 optimizations (`-O3`) and Linux kernel profiling tools (`perf stat`).

| Metric | Result | Engineering Interpretation |
| :--- | :--- | :--- |
| **Total Test Runs** | `100,000` | Simulated SEU fault injection loops |
| **Fault Isolation Rate** | **%100** | Zero lock-up, successfully isolated SEU |
| **Avg Voting Latency** | **31.20 ns** | Ultra-low overhead for Real-Time Flight Software |
| **Hardware IPC** | `1.78 insn/cycle` | High execution efficiency on ARM architecture |
| **Branch Misses** | `%0.42` | Highly deterministic execution flow |

---

## ⚙️ Architecture & Multi-Threading Support

The system leverages POSIX threads (`pthread`) pinned to hardware CPU cores using `pthread_setaffinity_np` to simulate hardware-level core isolation on the Pi 5's quad-core SoC.

[ GNC / Telemetry Data ]
│
┌───────┼───────┬───────┐
▼       ▼       ▼       ▼
Core 0  Core 1  Core 2  Core 3  <-- (Pinned via POSIX Core Affinity)
│       │(SEU)  │       │
│     [BitFlip] │       │
└───────┬───────┴───────┘
▼
[ C++ QMR Voter ]  <-- (3/4 Majority Consensus)
│
▼
[ Isolated Telemetry ] (Faulty core quarantined in ~31 ns)


---

## 🛠️ Build and Execution

To reproduce the hardware benchmarks on your Linux/Raspberry Pi environment:

```bash
# Compile Single-Core Benchmark (100k Loops)
g++ -O3 qmr_benchmark.cpp -o qmr_bench
./qmr_bench

# Compile POSIX Multi-Threaded Parallel Execution
g++ -O3 -pthread qmr_multithread.cpp -o qmr_mt
./qmr_mt

# Hardware Level Profiling
perf stat ./qmr_bench
