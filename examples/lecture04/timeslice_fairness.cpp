#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    const unsigned workers = std::max(2u, std::thread::hardware_concurrency());
    const auto duration = std::chrono::seconds(2);

    std::atomic<bool> stop{false};
    std::vector<std::uint64_t> counters(workers, 0);
    std::vector<std::thread> threads;
    threads.reserve(workers);

    for (unsigned i = 0; i < workers; ++i) {
        threads.emplace_back([i, &stop, &counters] {
            std::uint64_t local = 0;
            while (!stop.load(std::memory_order_relaxed)) {
                ++local;
            }
            counters[i] = local;
        });
    }

    std::this_thread::sleep_for(duration);
    stop.store(true, std::memory_order_relaxed);

    for (auto &t : threads) {
        t.join();
    }

    std::uint64_t total = 0;
    for (std::uint64_t c : counters) {
        total += c;
    }

    std::cout << "Workers: " << workers << ", run time: 2s\n";
    for (unsigned i = 0; i < workers; ++i) {
        const double share = total == 0 ? 0.0 : (100.0 * static_cast<double>(counters[i]) / static_cast<double>(total));
        std::cout << "thread[" << i << "] iterations=" << counters[i] << " (" << share << "%)\n";
    }
    return 0;
}
