from drone_swarm_py import SpscQueueInt16


def test_empty_initially():
    q = SpscQueueInt16()
    assert q.empty() is True
    assert q.size() == 0


def test_push_one():
    q = SpscQueueInt16()
    assert q.push(42) is True
    assert q.empty() is False
    assert q.size() == 1


def test_pop_one():
    q = SpscQueueInt16()
    q.push(42)
    assert q.pop() == 42
    assert q.empty() is True
    assert q.size() == 0


def test_pop_empty_returns_none():
    q = SpscQueueInt16()
    assert q.pop() is None


def test_fifo_order():
    q = SpscQueueInt16()
    q.push(1)
    q.push(2)
    q.push(3)
    assert q.pop() == 1
    assert q.pop() == 2
    assert q.pop() == 3


def test_push_until_full():
    q = SpscQueueInt16()
    for i in range(16):
        assert q.push(i) is True
    assert q.push(999) is False
    assert q.size() == 16


def test_push_after_full_when_space():
    q = SpscQueueInt16()
    for i in range(16):
        q.push(i)
    q.pop()
    assert q.push(999) is True
    assert q.size() == 16