#include <cstdint>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

namespace {
constexpr int kThreads = 4;
constexpr int kIncrementsPerThread = 1000000;
std::int64_t counter = 0;
std::mutex counter_mutex;

void worker() {
    for (int i = 0; i < kIncrementsPerThread; ++i) {
        std::lock_guard<std::mutex> lock(counter_mutex);
        counter++;
    }
}
}  // namespace

int main() {
    std::vector<std::thread> threads;
    threads.reserve(kThreads);

    for (int i = 0; i < kThreads; ++i) {
        threads.emplace_back(worker);
    }
    for (auto &t : threads) {
        t.join();
    }

    const std::int64_t expected = static_cast<std::int64_t>(kThreads) * kIncrementsPerThread;
    std::cout << "Expected: " << expected << '\n';
    std::cout << "Actual:   " << counter << '\n';
    return 0;
}
