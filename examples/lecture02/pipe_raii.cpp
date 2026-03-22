// examples/lecture02/pipe_raii.cpp
// Пример RAII‑обёртки для pipe в C++.

#include <unistd.h>
#include <stdexcept>
#include <array>
#include <iostream>
#include <string>

class Pipe {
public:
    Pipe() {
        if (pipe(fds.data()) == -1) {
            throw std::runtime_error("pipe failed");
        }
    }

    ~Pipe() {
        close_fd(0);
        close_fd(1);
    }

    Pipe(const Pipe &) = delete;
    Pipe &operator=(const Pipe &) = delete;

    Pipe(Pipe &&other) noexcept {
        fds = other.fds;
        other.fds[0] = -1;
        other.fds[1] = -1;
    }

    Pipe &operator=(Pipe &&other) noexcept {
        if (this != &other) {
            close_fd(0);
            close_fd(1);
            fds = other.fds;
            other.fds[0] = -1;
            other.fds[1] = -1;
        }
        return *this;
    }

    int readEnd() const { return fds[0]; }
    int writeEnd() const { return fds[1]; }

private:
    std::array<int, 2> fds{{-1, -1}};

    void close_fd(int idx) {
        if (fds[idx] != -1) {
            close(fds[idx]);
            fds[idx] = -1;
        }
    }
};

int main() {
    try {
        Pipe p;

        const std::string msg = "Hello from C++ Pipe!";
        if (write(p.writeEnd(), msg.c_str(), msg.size()) < 0) {
            throw std::runtime_error("write failed");
        }

        char buf[128];
        ssize_t n = read(p.readEnd(), buf, sizeof(buf) - 1);
        if (n < 0) {
            throw std::runtime_error("read failed");
        }
        buf[n] = '\0';
        std::cout << "Read from pipe: " << buf << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

