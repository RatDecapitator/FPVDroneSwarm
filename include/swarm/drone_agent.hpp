#pragma once

#include "swarm/event_bus.hpp"

namespace swarm {

class DroneAgent {
public:
    enum class State {
        IDLE,
        ASSIGNED,
        IN_FLIGHT_EARLY,
        IN_FLIGHT_MID,
        IN_FLIGHT_LATE,
        DESTROYED
    };

    DroneAgent(EventBus& bus, int drone_id);

    void update();
    State state() const noexcept;
    int drone_id() const noexcept;

private:
    EventBus& bus_;
    int drone_id_;
    State state_{State::IDLE};
};

}  // namespace swarm
