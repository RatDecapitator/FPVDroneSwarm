from drone_swarm_py import compute_score


def test_compute_score_matches_formula():
    score = compute_score(0.7, 0.3, 0.25, 100, 1.0, 0.3, 10)

    assert score == 2.25


def test_higher_drone_cost_lowers_score():
    lower_cost_score = compute_score(0.7, 0.3, 0.25, 100, 1.0, 0.3, 10)
    higher_cost_score = compute_score(0.7, 0.3, 0.25, 100, 1.0, 0.3, 20)

    assert higher_cost_score < lower_cost_score


def test_higher_reach_probability_raises_score():
    lower_reach_score = compute_score(0.7, 0.3, 0.25, 100, 1.0, 0.3, 10)
    higher_reach_score = compute_score(0.7, 0.3, 0.5, 100, 1.0, 0.3, 10)

    assert higher_reach_score > lower_reach_score
