#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <optional>

namespace swarm {

template <typename T, std::size_t Capacity>
class SpscQueue {
public:
    bool push(const T& item) {
        const std::size_t tail = tail_.load(std::memory_order_relaxed);
        const std::size_t head = head_.load(std::memory_order_acquire);
        if (tail - head >= Capacity) {
            return false;
        }
        buffer_[tail % Capacity] = item;
        tail_.store(tail + 1, std::memory_order_release);
        return true;
    }

    std::optional<T> pop() {
        const std::size_t head = head_.load(std::memory_order_relaxed);
        const std::size_t tail = tail_.load(std::memory_order_acquire);
        if (head == tail) {
            return std::nullopt;
        }
        T item = buffer_[head % Capacity];
        head_.store(head + 1, std::memory_order_release);
        return item;
    }

    std::size_t size() const {
        const std::size_t tail = tail_.load(std::memory_order_acquire);
        const std::size_t head = head_.load(std::memory_order_acquire);
        const std::size_t diff = tail - head;
        return diff <= Capacity ? diff : 0;
    }

    bool empty() const {
        return size() == 0;
    }

private:
    std::array<T, Capacity> buffer_{};
    std::atomic<std::size_t> head_{0};
    std::atomic<std::size_t> tail_{0};
};

}  // namespace swarm