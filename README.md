# Forge — C++20 Build & Test Automation Framework

A **production-grade, multi-threaded build and test automation framework** written in Modern C++20. Forge automates the process of compiling code and running test suites in parallel — similar to a lightweight local CI/CD engine.

Built to demonstrate systems-level C++ skills relevant to automation engineering roles in the semiconductor and hardware industry.

---

## Demo

```
╔══════════════════════════════════════════╗
║   Forge — Build & Test Framework v1.0.0  ║
║   Modern C++20 Automation Engine         ║
╚══════════════════════════════════════════╝

Mode      : LIVE
Threads   : 8

┌─ BUILD PHASE ─────────────────────────────┐
  [BUILD] PASS     CoreLib        (1.25s)
  [BUILD] PASS     NetworkModule  (1.46s)
  [BUILD] PASS     FirmwareTests  (0.98s)

┌─ TEST PHASE ──────────────────────────────┐
  [TEST]  PASS     UnitTests::Core     (0.51s)
  [TEST]  PASS     UnitTests::Network  (0.67s)
  [TEST]  PASS     IntegrationTests    (1.40s)
  [TEST]  SKIP     PerformanceBench

╔══════════════════ SUMMARY ═══════════════════╗
║  Build : 3 passed, 0 failed                  ║
║  Tests : 3 passed, 0 failed, 1 skipped       ║
║  Wall time : 2.87s  |  Test time : 2.58s     ║
║  Parallelism : 8 threads                     ║
╚══════════════════════════════════════════════╝
✔ All jobs completed successfully.
```

---

## Features

- **Custom ThreadPool** — built from scratch using `std::future`, `std::packaged_task`, and `std::condition_variable` for parallel job execution
- **Phase-based pipeline** — sequential build phase followed by a parallel test phase
- **Per-job verdicts** — `PASS`, `FAIL`, `SKIP`, `TIMEOUT` with `stop_on_fail` support
- **Thread-safe logger** — mutex-guarded console and file output with color-coded severity levels and millisecond timestamps
- **Zero-dependency JSON config parser** — no external libraries, reads build targets and test suites from a config file
- **CLI interface** — full argument parser with short/long flags, defaults, dry-run mode, and pattern filtering

---

## Project Structure

```
Forge/
├── CMakeLists.txt           # CMake build (C++20)
├── config/
│   └── abt.json             # Build targets and test suite definitions
├── include/
│   ├── framework.hpp        # Core engine — ThreadPool + Framework
│   ├── logger.hpp           # Thread-safe logger
│   ├── config.hpp           # JSON config parser
│   └── cli.hpp              # CLI argument parser
├── src/
│   └── main.cpp             # Entry point
└── logs/                    # Runtime log output
```

---

## Build & Run

### Prerequisites
- GCC 11+ or Clang 13+ with C++20 support
- CMake 3.20+
- Linux / macOS / WSL2

### Build
```bash
# Using CMake
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4

# Or directly with g++
mkdir build
g++ -std=c++20 -O2 -Iinclude src/main.cpp -lpthread -o build/abt
```

### Run
```bash
# Basic run
./build/abt

# 8 parallel jobs
./build/abt -c config/abt.json -j 8

# Dry run — simulate without executing
./build/abt --dry-run --verbose

# Filter jobs by pattern
./build/abt --filter "Unit"

# Help
./build/abt --help
```

---

## Configuration

Edit `config/abt.json` to define your build targets and test suites:

```json
{
  "jobs": "8",
  "dry_run": "false",
  "stop_on_fail": "false",

  "build_targets": [
    {
      "name": "CoreLib",
      "build_cmd": "cmake --build build/ --target CoreLib",
      "enabled": "true"
    }
  ],

  "test_suites": [
    {
      "name": "UnitTests::Core",
      "run_cmd": "./build/tests/unit_core",
      "timeout": "60",
      "enabled": "true"
    }
  ]
}
```

---

## Key C++ Concepts Demonstrated

| Concept | Where Used |
|---|---|
| `std::thread`, `std::mutex`, `std::condition_variable` | ThreadPool worker management |
| `std::future`, `std::packaged_task`, `std::bind` | Job submission and result collection |
| `std::invoke_result_t`, variadic templates | Type-safe ThreadPool `submit()` |
| RAII | ThreadPool destructor, lock guards throughout |
| `if constexpr` | Compile-time branching in logger |
| `std::string_view`, structured bindings | Modern C++17/20 idioms |
| `std::filesystem` | Config file path validation |
| `std::chrono` | High-resolution job timing |

---

## CLI Options

```
  -h, --help              Show help message
  -c, --config <value>    Path to config file       (default: config/abt.json)
  -j, --jobs <value>      Parallel job count        (default: 4)
  -v, --verbose           Enable verbose logging
  -n, --dry-run           Simulate without running
  -f, --filter <value>    Filter jobs by pattern
```

