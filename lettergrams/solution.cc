
#include "lettergrams/solution.h"
#include "lettergrams/constants.h"

#include <cassert>
#include <queue>
#include <utility>

namespace {

int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};

bool in_bounds(int x, int y) {
    return 0 <= x && x < kGridSize && 0 <= y && y < kGridSize;
}

std::vector<std::vector<int64_t>> vis(kGridSize, std::vector<int64_t>(kGridSize, 0));
int64_t iter = 0;

}  // namespace

Solution::Solution(std::vector<std::vector<int>> grid) : grid(std::move(grid)) {}

Solution::Solution(const std::vector<std::string>& strings) {
    grid.assign(kGridSize, std::vector<int>(kGridSize, kBlankVal));
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            char ch = strings[i][j];
            int grid_val = (ch >= 'A' && ch <= 'Z' ? ch - 'A' : ch == '_' ? kBlankVal : ch == '*' ? kStarVal : -1);
            assert(grid_val != -1);
            grid[i][j] = grid_val;
        }
    }
}

bool Solution::is_connected() const {
    // Check exactly one connected component
    int components = 0;
    iter++;

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (grid[i][j] == kBlankVal || grid[i][j] == kStarVal || vis[i][j] == iter) continue;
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
                    if (!in_bounds(xx, yy) || grid[xx][yy] == kBlankVal || vis[xx][yy] == iter) {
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
            int val = solution.grid[i][j];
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
                int val = solutions[s].grid[i][j];
                char c = (val >= 0 && val < 26 ? 'A' + val : val == kStarVal ? '*' : '_');
                out << c << ' ';
            }
            out << "    ";
        }
        out << '\n';
    }
    return out;
}
