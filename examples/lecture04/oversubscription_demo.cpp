#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

std::uint64_t run_experiment(unsigned workers, std::chrono::seconds duration) {
    std::atomic<bool> stop{false};
    std::vector<std::uint64_t> counters(workers, 0);
    std::vector<std::thread> threads;
    threads.reserve(workers);

    for (unsigned i = 0; i < workers; ++i) {
        threads.emplace_back([i, &stop, &counters] {
            std::uint64_t local = 0;
            while (!stop.load(std::memory_order_relaxed)) {
                local += 1;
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
    return total;
}

int main() {
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    const auto duration = std::chrono::seconds(2);

    const std::vector<unsigned> scenarios = {cores, cores * 40, cores * 80};
    std::cout << "hardware_concurrency=" << cores << '\n';

    for (unsigned workers : scenarios) {
        const std::uint64_t total = run_experiment(workers, duration);
        std::cout << "workers=" << workers << ", total_iterations=" << total << '\n';
    }

    std::cout << "Compare totals: if workers >> cores, useful work often drops.\n";
    return 0;
}
