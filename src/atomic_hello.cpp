#include <iostream>
#include <thread>
#include <atomic>

int counter = 0;

void increment() {
    for (int i = 0; i < 100000; ++i) {
        counter++;
    }
}

int main() {
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    std::cout << "counter = " << counter << "\n";
    return 0;
}