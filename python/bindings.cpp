#include <pybind11/stl.h>
#include "swarm/event.hpp"
#include "swarm/event_bus.hpp"
#include "swarm/drone_agent.hpp"
#include "swarm/score.hpp"
#include "swarm/spsc_queue.hpp"
#include "swarm/cost_map.hpp"

namespace py = pybind11;

PYBIND11_MODULE(drone_swarm_py, m) {
    m.def("compute_score", &swarm::compute_score);

    py::enum_<swarm::EventType>(m, "EventType")
        .value("TARGET_DETECTED", swarm::EventType::TARGET_DETECTED)
        .value("TARGET_DESTROYED", swarm::EventType::TARGET_DESTROYED)
        .value("DRONE_LOST", swarm::EventType::DRONE_LOST)
        .value("TICK", swarm::EventType::TICK);

    py::class_<swarm::Event>(m, "Event")
        .def(py::init<>())
        .def_readwrite("type", &swarm::Event::type)
        .def_readwrite("timestamp_ms", &swarm::Event::timestamp_ms)
        .def_readwrite("target_id", &swarm::Event::target_id)
        .def_readwrite("x", &swarm::Event::x)
        .def_readwrite("y", &swarm::Event::y);

    py::class_<swarm::SpscQueue<int, 16>>(m, "SpscQueueInt16")
        .def(py::init<>())
        .def("push", &swarm::SpscQueue<int, 16>::push)
        .def("pop", &swarm::SpscQueue<int, 16>::pop)
        .def("size", &swarm::SpscQueue<int, 16>::size)
        .def("empty", &swarm::SpscQueue<int, 16>::empty);

    py::class_<swarm::EventBus>(m, "EventBus")
        .def(py::init<int>())
        .def("publish", &swarm::EventBus::publish)
        .def("poll", &swarm::EventBus::poll)
        .def("drone_count", &swarm::EventBus::drone_count);

    py::class_<swarm::DroneAgent> drone_agent(m, "DroneAgent");
    drone_agent
        .def(py::init<swarm::EventBus&, int>(), py::keep_alive<1, 2>())
        .def("update", &swarm::DroneAgent::update)
        .def("state", &swarm::DroneAgent::state)
        .def("drone_id", &swarm::DroneAgent::drone_id);

    py::enum_<swarm::DroneAgent::State>(drone_agent, "State")
        .value("IDLE", swarm::DroneAgent::State::IDLE)
        .value("ASSIGNED", swarm::DroneAgent::State::ASSIGNED)
        .value("IN_FLIGHT_EARLY", swarm::DroneAgent::State::IN_FLIGHT_EARLY)
        .value("IN_FLIGHT_MID", swarm::DroneAgent::State::IN_FLIGHT_MID)
        .value("IN_FLIGHT_LATE", swarm::DroneAgent::State::IN_FLIGHT_LATE)
        .value("DESTROYED", swarm::DroneAgent::State::DESTROYED);

    py::class_<swarm::CostMap>(m, "CostMap")
        .def(py::init<int, int>())
        .def("at", &swarm::CostMap::at)
        .def("set", &swarm::CostMap::set)
        .def("route_cost", &swarm::CostMap::route_cost)
        .def("width", &swarm::CostMap::width)
        .def("height", &swarm::CostMap::height);
}

