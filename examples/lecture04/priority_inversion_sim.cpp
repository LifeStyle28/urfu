#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    std::mutex shared_mutex;
    bool low_locked = false;

    std::thread low([&] {
        std::lock_guard<std::mutex> lock(shared_mutex);
        low_locked = true;
        std::cout << "[low] lock acquired, doing long work...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(600));
        std::cout << "[low] lock released\n";
    });

    std::thread high([&] {
        while (!low_locked) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        auto start = std::chrono::steady_clock::now();
        std::cout << "[high] trying to acquire lock\n";
        std::lock_guard<std::mutex> lock(shared_mutex);
        auto end = std::chrono::steady_clock::now();
        auto wait_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        std::cout << "[high] lock acquired after waiting " << wait_ms << " ms\n";
    });

    std::thread medium([&] {
        while (!low_locked) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        auto finish = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
        std::uint64_t spins = 0;
        while (std::chrono::steady_clock::now() < finish) {
            ++spins;
        }
        std::cout << "[medium] CPU-heavy work done, spins=" << spins << '\n';
    });

    low.join();
    high.join();
    medium.join();
    std::cout << "This is a simulation of priority inversion behavior.\n";
    return 0;
}
