#pragma once

#include <vector>
#include <ostream>

struct Solution {
    // 0-26 if letter, kBlankVal if left blank
    std::vector<std::vector<int>> grid;

    Solution(std::vector<std::vector<int>> grid);
    Solution(const std::vector<std::string>& strings);

    bool is_connected() const;
};

std::ostream& operator<<(std::ostream& out, const Solution& solution);

// Print multiple solutions side-by-side
std::ostream& operator<<(std::ostream& out, const std::vector<Solution>& solutions);
