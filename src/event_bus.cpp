#include "swarm/event_bus.hpp"

#include <stdexcept>

namespace swarm {
namespace {

std::size_t checked_drone_count(int n) {
    if (n < 0) {
        throw std::invalid_argument("drone count cannot be negative");
    }
    return static_cast<std::size_t>(n);
}

}  // namespace

EventBus::EventBus(int n) : queues_(checked_drone_count(n)) {}

void EventBus::publish(const Event& event) {
    for (auto& queue : queues_) {
        queue.push(event);
    }
}

std::optional<Event> EventBus::poll(int drone_id) {
    if (drone_id < 0 || static_cast<std::size_t>(drone_id) >= queues_.size()) {
        throw std::out_of_range("drone_id is out of range");
    }
    return queues_[static_cast<std::size_t>(drone_id)].pop();
}

std::size_t EventBus::drone_count() const noexcept {
    return queues_.size();
}

}  // namespace swarm
