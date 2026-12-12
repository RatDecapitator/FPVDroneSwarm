#pragma once

#include <vector>

namespace swarm {

class CostMap {
public:
    CostMap(int width, int height);

    int at(int x, int y) const;
    void set(int x, int y, int cost);
    int route_cost(int from_x, int from_y, int to_x, int to_y) const;
    int width() const noexcept;
    int height() const noexcept;

private:
    void validate_coordinates(int x, int y) const;

    int width_;
    int height_;
    std::vector<std::vector<int>> costs_;
};

}  // namespace swarm
