#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    constexpr std::uint64_t rounds = 200000;

    std::mutex mtx;
    std::condition_variable cv;
    bool turn_a = true;
    bool done = false;

    auto start = std::chrono::steady_clock::now();

    std::thread a([&] {
        for (std::uint64_t i = 0; i < rounds; ++i) {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&] { return turn_a; });
            turn_a = false;
            cv.notify_one();
        }
        std::lock_guard<std::mutex> lock(mtx);
        done = true;
        cv.notify_one();
    });

    std::thread b([&] {
        while (true) {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&] { return !turn_a || done; });
            if (done && turn_a) {
                break;
            }
            turn_a = true;
            cv.notify_one();
        }
    });

    a.join();
    b.join();

    auto end = std::chrono::steady_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    double per_handoff = static_cast<double>(ns) / static_cast<double>(rounds * 2);

    std::cout << "Total handoffs: " << rounds * 2 << '\n';
    std::cout << "Elapsed: " << ns << " ns\n";
    std::cout << "Approx cost per handoff: " << per_handoff << " ns\n";
    return 0;
}
