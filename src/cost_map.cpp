#include "swarm/cost_map.hpp"

#include <cstdlib>
#include <limits>
#include <stdexcept>

namespace swarm {
namespace {

int validate_dimension(int dimension) {
    if (dimension <= 0) {
        throw std::invalid_argument("map dimensions must be positive");
    }
    return dimension;
}

}  // namespace

CostMap::CostMap(int width, int height)
    : width_(validate_dimension(width)),
      height_(validate_dimension(height)),
      costs_(static_cast<std::size_t>(height_),
             std::vector<int>(static_cast<std::size_t>(width_), 0)) {}

int CostMap::at(int x, int y) const {
    validate_coordinates(x, y);
    return costs_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
}

void CostMap::set(int x, int y, int cost) {
    validate_coordinates(x, y);
    if (cost < 0 || cost > 10) {
        throw std::invalid_argument("cost must be between 0 and 10");
    }
    costs_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = cost;
}

int CostMap::route_cost(int from_x, int from_y, int to_x, int to_y) const {
    validate_coordinates(from_x, from_y);
    validate_coordinates(to_x, to_y);

    int x = from_x;
    int y = from_y;
    const int step_x = from_x < to_x ? 1 : -1;
    const int step_y = from_y < to_y ? 1 : -1;
    const long long delta_x = std::llabs(static_cast<long long>(to_x) - from_x);
    const long long delta_y = -std::llabs(static_cast<long long>(to_y) - from_y);
    long long error = delta_x + delta_y;
    long long total = 0;

    while (true) {
        const int cell_cost =
            costs_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
        total += cell_cost;
        if (total > std::numeric_limits<int>::max()) {
            throw std::overflow_error("route cost exceeds the int range");
        }

        if (x == to_x && y == to_y) {
            break;
        }

        const long long twice_error = 2 * error;
        if (twice_error >= delta_y) {
            error += delta_y;
            x += step_x;
        }
        if (twice_error <= delta_x) {
            error += delta_x;
            y += step_y;
        }
    }

    return static_cast<int>(total);
}

int CostMap::width() const noexcept {
    return width_;
}

int CostMap::height() const noexcept {
    return height_;
}

void CostMap::validate_coordinates(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        throw std::out_of_range("coordinates are outside the map");
    }
}

}  // namespace swarm
