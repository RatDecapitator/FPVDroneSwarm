import pytest

from drone_swarm_py import CostMap


def test_cost_map_initializes_zeroes_and_reports_dimensions():
    cost_map = CostMap(20, 20)

    assert cost_map.width() == 20
    assert cost_map.height() == 20
    assert cost_map.at(0, 0) == 0
    assert cost_map.at(19, 19) == 0


def test_set_and_at_round_trip():
    cost_map = CostMap(20, 20)

    cost_map.set(4, 7, 10)

    assert cost_map.at(4, 7) == 10


@pytest.mark.parametrize("x,y", [(-1, 0), (0, -1), (20, 0), (0, 20)])
def test_at_and_set_reject_coordinates_outside_map(x, y):
    cost_map = CostMap(20, 20)

    with pytest.raises(IndexError):
        cost_map.at(x, y)
    with pytest.raises(IndexError):
        cost_map.set(x, y, 1)


@pytest.mark.parametrize("cost", [-1, 11])
def test_set_rejects_cost_outside_range(cost):
    cost_map = CostMap(20, 20)

    with pytest.raises(ValueError):
        cost_map.set(0, 0, cost)


def test_route_cost_sums_cells_on_horizontal_line_including_endpoints():
    cost_map = CostMap(20, 20)
    cost_map.set(2, 5, 1)
    cost_map.set(3, 5, 2)
    cost_map.set(4, 5, 3)

    assert cost_map.route_cost(2, 5, 4, 5) == 6


def test_route_cost_sums_cells_on_diagonal_line():
    cost_map = CostMap(20, 20)
    cost_map.set(1, 1, 2)
    cost_map.set(2, 2, 3)
    cost_map.set(3, 3, 4)

    assert cost_map.route_cost(1, 1, 3, 3) == 9


def test_route_cost_rejects_endpoints_outside_map():
    cost_map = CostMap(20, 20)

    with pytest.raises(IndexError):
        cost_map.route_cost(-1, 0, 1, 1)
