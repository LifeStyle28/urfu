#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

namespace {
std::mutex mtx_a;
std::mutex mtx_b;
std::mutex mtx;

void thread_one() {
    std::lock_guard<std::mutex> lock_a(mtx_a);
    std::cout << "[thread_one] locked A\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "[thread_one] trying to lock B\n";
    std::lock_guard<std::mutex> lock_b(mtx_b);
    std::cout << "[thread_one] locked B\n";
}

void thread_two() {
    std::lock_guard<std::mutex> lock_b(mtx_b);
    std::cout << "[thread_two] locked B\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "[thread_two] trying to lock A\n";
    std::lock_guard<std::mutex> lock_a(mtx_a);
    std::cout << "[thread_two] locked A\n";
}

void foo()
{
    std::unique_lock l(mtx);

    std::thread t([&]{
        l.unlock();
        {
            std::lock_guard l(mtx);
        }
        l.lock();
    });
    t.join();
}

}  // namespace

int main() {
    foo();
    return 0;
}
