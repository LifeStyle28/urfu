#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

namespace {
std::mutex mtx_a;
std::mutex mtx_b;

void thread_one() {
    std::scoped_lock lock(mtx_a, mtx_b);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::cout << "[thread_one] critical section\n";
}

void thread_two() {
    std::scoped_lock lock(mtx_a, mtx_b);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::cout << "[thread_two] critical section\n";
}
}  // namespace

int main() {
    std::thread t1(thread_one);
    std::thread t2(thread_two);
    t1.join();
    t2.join();
    return 0;
}
