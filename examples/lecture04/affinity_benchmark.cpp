#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

#if defined(__linux__)
#include <pthread.h>
#include <sched.h>
#endif

namespace {
std::uint64_t heavy_work(std::uint64_t iters) {
    std::uint64_t x = 0x12345678ULL;
    for (std::uint64_t i = 0; i < iters; ++i) {
        x ^= (x << 7);
        x ^= (x >> 9);
        x += i * 2654435761ULL;
    }
    return x;
}

#if defined(__linux__)
bool pin_current_thread_to_core(int core_id) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    return pthread_setaffinity_np(pthread_self(), sizeof(cpuset), &cpuset) == 0;
}
#endif
}  // namespace

int main() {
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    const std::uint64_t iters = 200000000ULL;

    auto run_once = [&](bool pinned) {
        auto start = std::chrono::steady_clock::now();
        std::uint64_t checksum = 0;
        std::vector<std::thread> threads;
        threads.reserve(cores);

        for (unsigned i = 0; i < cores; ++i) {
            threads.emplace_back([&, i] {
#if defined(__linux__)
                if (pinned) {
                    pin_current_thread_to_core(static_cast<int>(i));
                }
#else
                (void)pinned;
#endif
                checksum ^= heavy_work(iters / cores);
            });
        }
        for (auto &t : threads) {
            t.join();
        }
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        std::cout << "pinned=" << (pinned ? "yes" : "no") << ", elapsed_ms=" << ms
                  << ", checksum=" << checksum << '\n';
    };

#if defined(__linux__)
    std::cout << "Affinity benchmark on Linux\n";
#else
    std::cout << "Affinity API not available in this demo on this OS; run still useful as baseline.\n";
#endif
    run_once(false);
    run_once(true);
    return 0;
}
