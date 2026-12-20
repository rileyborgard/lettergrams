
#include "lettergrams/solution.h"
#include "lettergrams/constants.h"

#include <cassert>
#include <utility>

namespace {

constexpr static int dx[4] = {-1, 0, 1, 0};
constexpr static int dy[4] = {0, -1, 0, 1};

}  // namespace

Solution::Solution() : grid_(Grid<int>(kGridSize, kGridSize, kStarVal)) {}

bool Solution::is_connected() const {

    static std::vector<std::vector<int64_t>> vis(kGridSize, std::vector<int64_t>(kGridSize, 0));
    static int64_t iter = 0;

    // Check exactly one connected component
    int components = 0;
    iter++;

    auto dfs = [&](auto dfs, int x, int y) -> void {
        vis[x][y] = iter;
        for (int dir = 0; dir < 4; dir++) {
            int xx = x + dx[dir];
            int yy = y + dy[dir];
            if (!grid_.in_bounds(xx, yy) || grid_(xx, yy) == kBlankVal || vis[xx][yy] == iter) {
                continue;
            }
            dfs(dfs, xx, yy);
        }
    };

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (grid_(i, j) == kBlankVal || grid_(i, j) == kStarVal || vis[i][j] == iter) continue;
            components++;
            dfs(dfs, i, j);
        }
    }
    return components <= 1;
}

std::ostream& operator<<(std::ostream& out, const Solution& solution) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            int val = solution.grid_(i, j);
            char c = (val >= 0 && val < 26 ? 'A' + val : val == kStarVal ? '*' : '_');
            out << c << ' ';
        }
        out << '\n';
    }
    return out;
}

// Print multiple solutions side-by-side
std::ostream& operator<<(std::ostream& out, const std::vector<Solution>& solutions) {
    for (int i = 0; i < kGridSize; i++) {
        for (int s = 0; s < (int) solutions.size(); s++) {
            for (int j = 0; j < kGridSize; j++) {
                int val = solutions[s].grid_(i, j);
                char c = (val >= 0 && val < 26 ? 'A' + val : val == kStarVal ? '*' : '_');
                out << c << ' ';
            }
            out << "    ";
        }
        out << '\n';
    }
    return out;
}
