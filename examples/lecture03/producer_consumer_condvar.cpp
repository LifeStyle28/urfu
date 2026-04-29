#include <condition_variable>
#include <cstddef>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

namespace {
constexpr std::size_t kCapacity = 8;
constexpr int kItemsToProduce = 30;

std::queue<int> queue_data;
bool done = false;
std::mutex mtx;
std::condition_variable not_empty;
std::condition_variable not_full;

void producer() {
    for (int value = 1; value <= kItemsToProduce; ++value) {
        std::unique_lock<std::mutex> lock(mtx);
        not_full.wait(lock, [] { return queue_data.size() < kCapacity; });

        queue_data.push(value);
        std::cout << "[producer] pushed " << value << " (size=" << queue_data.size() << ")\n";

        lock.unlock();
        not_empty.notify_one();
    }

    std::lock_guard<std::mutex> lock(mtx);
    done = true;
    not_empty.notify_all();
}

void consumer() {
    long long sum = 0;
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        not_empty.wait(lock, [] { return done || !queue_data.empty(); });

        if (queue_data.empty() && done) {
            break;
        }

        const int value = queue_data.front();
        queue_data.pop();
        std::cout << "[consumer] got    " << value << " (size=" << queue_data.size() << ")\n";
        sum += value;

        lock.unlock();
        not_full.notify_one();
    }

    std::cout << "[consumer] total sum=" << sum << '\n';
}
}  // namespace

int main() {
    std::thread prod(producer);
    std::thread cons(consumer);

    prod.join();
    cons.join();
    return 0;
}
