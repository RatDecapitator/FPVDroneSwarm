#include "swarm/drone_agent.hpp"

namespace swarm {

DroneAgent::DroneAgent(EventBus& bus, int drone_id)
    : bus_(bus), drone_id_(drone_id) {}

void DroneAgent::update() {
    const auto event = bus_.poll(drone_id_);
    if (!event) {
        return;
    }

    switch (event->type) {
    case EventType::TARGET_DETECTED:
        if (state_ == State::IDLE) {
            state_ = State::ASSIGNED;
        }
        break;
    case EventType::TARGET_DESTROYED:
        if (state_ == State::ASSIGNED ||
            state_ == State::IN_FLIGHT_EARLY ||
            state_ == State::IN_FLIGHT_MID ||
            state_ == State::IN_FLIGHT_LATE) {
            state_ = State::IDLE;
        }
        break;
    case EventType::TICK:
        switch (state_) {
        case State::ASSIGNED:
            state_ = State::IN_FLIGHT_EARLY;
            break;
        case State::IN_FLIGHT_EARLY:
            state_ = State::IN_FLIGHT_MID;
            break;
        case State::IN_FLIGHT_MID:
            state_ = State::IN_FLIGHT_LATE;
            break;
        case State::IN_FLIGHT_LATE:
            state_ = State::DESTROYED;
            break;
        case State::IDLE:
        case State::DESTROYED:
            break;
        }
        break;
    case EventType::DRONE_LOST:
        state_ = State::DESTROYED;
        break;
    }
}

DroneAgent::State DroneAgent::state() const noexcept {
    return state_;
}

int DroneAgent::drone_id() const noexcept {
    return drone_id_;
}

}  // namespace swarm
