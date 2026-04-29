#include <chrono>
#include <iostream>
#include <shared_mutex>
#include <thread>
#include <vector>
#include <syncstream>

namespace {
constexpr int kReaderThreads = 30;
int shared_value = 0;
std::shared_mutex rwlock;

void writer() {
    for (int i = 0; i < 60; ++i) {
        {
            std::unique_lock<std::shared_mutex> lock(rwlock);
            ++shared_value;
            std::cout << "[writer] updated value -> " << shared_value << '\n';
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

void reader(int id) {
    for (int i = 0; i < 80; ++i) {
        {
            std::shared_lock<std::shared_mutex> lock(rwlock);
            std::std::cout << "[reader " << id << "] sees value " << shared_value << '\n';
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
}  // namespace

int main() {
    std::thread writer_thread(writer);
    std::vector<std::thread> readers;
    readers.reserve(kReaderThreads);

    for (int i = 0; i < kReaderThreads; ++i) {
        readers.emplace_back(reader, i);
    }

    writer_thread.join();
    for (auto &t : readers) {
        t.join();
    }
    return 0;
}
