#pragma once

#include "lettergrams/constants.h"
#include "lettergrams/solution.h"

#include <vector>

class SolutionBuilder {
public:
    SolutionBuilder(const Level& level) : level_(level), solution_(Solution{
        .grid = std::vector<std::vector<int>>(kGridSize, std::vector<int>(kGridSize, kStarVal)),
    }) {}

    struct Handle {
        Handle(SolutionBuilder& builder) : builder_(builder) {}

    private:
        SolutionBuilder& builder_;
    };

private:
    Level level_;
    Solution solution_;
};
