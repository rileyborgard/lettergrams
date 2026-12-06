#pragma once

#include "lettergrams/grid.h"

#include <vector>
#include <ostream>

struct Solution {
public:
    Solution();
    Solution(const std::vector<std::string>& strings);

    bool is_connected() const;

    int operator()(int i, int j) const { return grid_(i, j); }
    int& operator()(int i, int j) { return grid_(i, j); }

    friend std::ostream& operator<<(std::ostream& out, const Solution& solution);

    // Print multiple solutions side-by-side
    friend std::ostream& operator<<(std::ostream& out, const std::vector<Solution>& solutions);

private:
    // 0-26 if letter, kBlankVal if left blank
    Grid<int> grid_;
};
