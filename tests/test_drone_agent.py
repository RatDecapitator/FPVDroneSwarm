from drone_swarm_py import DroneAgent, Event, EventBus, EventType


def publish(bus, event_type):
    event = Event()
    event.type = event_type
    bus.publish(event)


def test_tick_events_advance_agent_through_flight_states():
    bus = EventBus(1)
    agent = DroneAgent(bus, 0)

    assert agent.state() == DroneAgent.State.IDLE
    assert agent.drone_id() == 0

    publish(bus, EventType.TARGET_DETECTED)
    agent.update()
    assert agent.state() == DroneAgent.State.ASSIGNED

    expected_states = [
        DroneAgent.State.IN_FLIGHT_EARLY,
        DroneAgent.State.IN_FLIGHT_MID,
        DroneAgent.State.IN_FLIGHT_LATE,
        DroneAgent.State.DESTROYED,
    ]
    for expected in expected_states:
        publish(bus, EventType.TICK)
        agent.update()
        assert agent.state() == expected


def test_target_destroyed_returns_active_agent_to_idle():
    bus = EventBus(1)
    agent = DroneAgent(bus, 0)

    publish(bus, EventType.TARGET_DETECTED)
    agent.update()
    publish(bus, EventType.TICK)
    agent.update()
    publish(bus, EventType.TICK)
    agent.update()
    publish(bus, EventType.TARGET_DESTROYED)
    agent.update()

    assert agent.state() == DroneAgent.State.IDLE


def test_drone_lost_destroys_agent_from_any_state():
    states_and_events = [
        (DroneAgent.State.IDLE, []),
        (DroneAgent.State.ASSIGNED, [EventType.TARGET_DETECTED]),
        (
            DroneAgent.State.IN_FLIGHT_EARLY,
            [EventType.TARGET_DETECTED, EventType.TICK],
        ),
        (
            DroneAgent.State.IN_FLIGHT_MID,
            [EventType.TARGET_DETECTED, EventType.TICK, EventType.TICK],
        ),
        (
            DroneAgent.State.IN_FLIGHT_LATE,
            [EventType.TARGET_DETECTED, EventType.TICK, EventType.TICK, EventType.TICK],
        ),
        (
            DroneAgent.State.DESTROYED,
            [
                EventType.TARGET_DETECTED,
                EventType.TICK,
                EventType.TICK,
                EventType.TICK,
                EventType.TICK,
            ],
        ),
    ]

    for expected_state, events in states_and_events:
        bus = EventBus(1)
        agent = DroneAgent(bus, 0)
        for event_type in events:
            publish(bus, event_type)
            agent.update()
        assert agent.state() == expected_state

        publish(bus, EventType.DRONE_LOST)
        agent.update()
        assert agent.state() == DroneAgent.State.DESTROYED
