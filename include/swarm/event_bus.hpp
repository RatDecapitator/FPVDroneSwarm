#pragma once

#include "swarm/event.hpp"
#include "swarm/spsc_queue.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace swarm {

class EventBus {
public:
    explicit EventBus(int n);

    void publish(const Event& event);
    std::optional<Event> poll(int drone_id);
    std::size_t drone_count() const noexcept;

private:
    std::vector<SpscQueue<Event, 1024>> queues_;
};

}  // namespace swarm
