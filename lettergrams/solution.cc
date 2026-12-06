
#include "lettergrams/solution.h"
#include "lettergrams/constants.h"

#include <cassert>
#include <queue>
#include <utility>

namespace {

constexpr static int dx[4] = {-1, 0, 1, 0};
constexpr static int dy[4] = {0, -1, 0, 1};

// TODO: Move mutable globals
std::vector<std::vector<int64_t>> vis(kGridSize, std::vector<int64_t>(kGridSize, 0));
int64_t iter = 0;

}  // namespace

Solution::Solution() : grid_(Grid<int>(kGridSize, kGridSize, kStarVal)) {}

bool Solution::is_connected() const {
    // Check exactly one connected component
    int components = 0;
    iter++;

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (grid_(i, j) == kBlankVal || grid_(i, j) == kStarVal || vis[i][j] == iter) continue;
            components++;
            std::queue<std::pair<int, int>> Q;
            vis[i][j] = iter;
            Q.push({i, j});
            while (!Q.empty()) {
                auto [x, y] = Q.front();
                Q.pop();
                for (int dir = 0; dir < 4; dir++) {
                    int xx = x + dx[dir];
                    int yy = y + dy[dir];
                    if (!grid_.in_bounds(xx, yy) || grid_(xx, yy) == kBlankVal || vis[xx][yy] == iter) {
                        continue;
                    }
                    vis[xx][yy] = iter;
                    Q.push({xx, yy});
                }
            }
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
