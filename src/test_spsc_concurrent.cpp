#include "swarm/spsc_queue.hpp"

#include <cassert>
#include <iostream>
#include <optional>
#include <thread>

int main() {
    swarm::SpscQueue<int, 16> queue;

    std::thread producer([&queue]() {
        for (int value = 0; value < 1000; ++value) {
            while (!queue.push(value)) {
                std::this_thread::yield();
            }
        }
    });

    std::thread consumer([&queue]() {
        for (int expected = 0; expected < 1000; ++expected) {
            std::optional<int> value;
            while (!(value = queue.pop())) {
                std::this_thread::yield();
            }
            assert(*value == expected);
        }
    });

    producer.join();
    consumer.join();

    std::cout << "Concurrent test passed: 1000 elements\n";
    return 0;
}
