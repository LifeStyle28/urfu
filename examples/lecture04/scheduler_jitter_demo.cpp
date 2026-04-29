#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    constexpr int ticks = 200;
    constexpr auto period = std::chrono::milliseconds(10);

    std::vector<long long> jitters_us;
    jitters_us.reserve(ticks);

    bool stop_noise = false;
    std::thread noise([&] {
        std::uint64_t x = 0;
        while (!stop_noise) {
            x = (x * 1664525u) + 1013904223u;
        }
        std::cout << "[noise] stopped, checksum=" << x << '\n';
    });

    auto next = std::chrono::steady_clock::now() + period;
    for (int i = 0; i < ticks; ++i) {
        std::this_thread::sleep_until(next);
        auto now = std::chrono::steady_clock::now();
        auto jitter = std::chrono::duration_cast<std::chrono::microseconds>(now - next).count();
        jitters_us.push_back(jitter);
        next += period;
    }

    stop_noise = true;
    noise.join();

    auto [min_it, max_it] = std::minmax_element(jitters_us.begin(), jitters_us.end());
    long long sum = 0;
    for (auto j : jitters_us) {
        sum += j;
    }
    double avg = static_cast<double>(sum) / static_cast<double>(jitters_us.size());

    std::cout << "ticks=" << ticks << ", period=10ms\n";
    std::cout << "jitter min/avg/max (us): " << *min_it << " / " << avg << " / " << *max_it << '\n';
    return 0;
}
