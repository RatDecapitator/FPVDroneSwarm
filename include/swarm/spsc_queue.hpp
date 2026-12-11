#pragma once

#include <array>
#include <cstddef>
#include <optional>

namespace swarm {

template <typename T, std::size_t Capacity>
class SpscQueue {
public:
    bool push(const T& item) {
        if (size_ == Capacity) {
            return false;
        }
        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % Capacity;
        ++size_;
        return true;
    }

    std::optional<T> pop() {
        if (size_ == 0) {
            return std::nullopt;
        }
        T item = buffer_[head_];
        head_ = (head_ + 1) % Capacity;
        --size_;
        return item;
    }

    std::size_t size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

private:
    std::array<T, Capacity> buffer_{};
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};

}  // namespace swarm