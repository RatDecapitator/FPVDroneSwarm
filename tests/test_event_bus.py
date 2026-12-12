import pytest

from drone_swarm_py import Event, EventBus, EventType


def test_publish_fans_out_independent_event_copies():
    bus = EventBus(2)
    event = Event()
    event.type = EventType.TARGET_DETECTED
    event.target_id = 42

    bus.publish(event)
    event.target_id = 99

    assert bus.drone_count() == 2
    assert bus.poll(0).target_id == 42
    assert bus.poll(1).target_id == 42
    assert bus.poll(0) is None


def test_publish_drops_events_for_full_queues_without_blocking():
    bus = EventBus(1)
    event = Event()

    for target_id in range(1024):
        event.target_id = target_id
        bus.publish(event)

    event.target_id = 2048
    bus.publish(event)

    assert bus.poll(0).target_id == 0
    assert bus.poll(0).target_id == 1


def test_poll_rejects_invalid_drone_id():
    bus = EventBus(1)

    with pytest.raises(IndexError):
        bus.poll(-1)
