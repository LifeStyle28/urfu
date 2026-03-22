#include <iostream>

enum class Test {
    Cnt = 1,
};

struct Empty{
    Empty() {
        func();
    }
    void func() {
        some_func();
    }
    virtual ~Empty() {}
    virtual void some_func() = 0;
};
struct Derived : public Empty {
   void some_func() override {}
}; // EBO

int main() {
    Derived d;
}
