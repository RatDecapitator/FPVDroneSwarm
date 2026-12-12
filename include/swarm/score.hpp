#pragma once

namespace swarm {

inline double compute_score(
    double w1,
    double w2,
    double p_reach,
    double target_value,
    double context_multiplier,
    double p_destroy,
    double drone_cost) {
    return w1 * p_reach * target_value * context_multiplier * p_destroy -
           w2 * drone_cost;
}

}  // namespace swarm
