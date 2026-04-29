#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    constexpr int workers = 4;
    constexpr int iterations = 200000;

    std::atomic<int> atomic_counter{0};
    int guarded_counter = 0;
    std::mutex mtx;
    std::vector<std::thread> pool;

    for (int i = 0; i < workers; ++i) {
        pool.emplace_back([&]() {
            for (int j = 0; j < iterations; ++j) {
                atomic_counter.fetch_add(1, std::memory_order_relaxed);
                std::lock_guard<std::mutex> lock(mtx);
                guarded_counter++;
            }
        });
    }

    for (auto &t : pool) {
        t.join();
    }

    std::cout << "atomic_counter  = " << atomic_counter.load() << '\n';
    std::cout << "guarded_counter = " << guarded_counter << '\n';
    std::cout << "expected        = " << workers * iterations << '\n';
    return 0;
}
