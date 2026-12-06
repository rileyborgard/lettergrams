
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <cassert>
#include <filesystem>
#include <iostream>
#include <algorithm>
#include <queue>
#include <numeric>
#include <climits>
#include <optional>
#include <utility>

#include "lettergrams/constants.h"
#include "lettergrams/tile.h"
#include "lettergrams/level.h"
#include "lettergrams/letter_tracker.h"
#include "lettergrams/solution.h"
#include "lettergrams/dictionary.h"

// Defer callback
template <typename F>
struct Defer {
    F callback;
    Defer(F&& f) : callback(std::forward<F>(f)) {}
    ~Defer() { callback(); }
};

template <typename F>
Defer<F> make_defer(F&& f) {
    return Defer<F>(std::forward<F>(f));
}

#define DEFER_CONCAT_INNER(x, y) x##y
#define DEFER_CONCAT(x, y) DEFER_CONCAT_INNER(x, y)
#define DEFER(code) auto DEFER_CONCAT(_defer_, __COUNTER__) = make_defer([&]() { code; })

std::vector<std::vector<int>> mult(kGridSize, std::vector<int>(kGridSize, 0));

int get_optimistic_score(const Level& level, const Solution& solution, const std::vector<int>& remaining_letter_counts) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            mult[i][j] = 0;
        }
    }
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (solution(i, j) == kBlankVal) {
                continue;
            }
            int j2 = j;
            int word_mult = 1;
            while (j2 < kGridSize && solution(i, j2) != kBlankVal) {
                word_mult *= word_multiplier(level.tiles[i][j2]);
                j2++;
            }
            if (j2 - j > 1) {
                for (int k = j; k < j2; k++) {
                    mult[i][k] += word_mult * letter_multiplier(level.tiles[i][k]);
                }
            }
            j = j2;
        }
    }
    for (int j = 0; j < kGridSize; j++) {
        for (int i = 0; i < kGridSize; i++) {
            if (solution(i, j) == kBlankVal) {
                continue;
            }
            int i2 = i;
            int word_mult = 1;
            while (i2 < kGridSize && solution(i2, j) != kBlankVal) {
                word_mult *= word_multiplier(level.tiles[i2][j]);
                i2++;
            }
            if (i2 - i > 1) {
                for (int k = i; k < i2; k++) {
                    mult[k][j] += word_mult * letter_multiplier(level.tiles[k][j]);
                }
            }
            i = i2;
        }
    }
    int score = 0;
    std::vector<int> mult_set;
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            const int grid_val = solution(i, j);
            if (grid_val == kBlankVal) {
                continue;
            }
            if (grid_val == kStarVal) {
                mult_set.push_back(mult[i][j]);
                continue;
            }
            score += level.points[grid_val] * mult[i][j];
        }
    }
    std::vector<int> point_set;
    for (int i = 0; i < (int) remaining_letter_counts.size(); i++) {
        for (int count = 0; count < remaining_letter_counts[i]; count++) {
            point_set.push_back(level.points[i]);
        }
    }

    assert(point_set.size() <= mult_set.size());

    std::partial_sort(mult_set.begin(), mult_set.begin() + point_set.size(), mult_set.end(), std::greater<int>());
    std::sort(point_set.begin(), point_set.end(), std::greater<int>());

    for (int i = 0; i < (int) point_set.size(); i++) {
        score += mult_set[i] * point_set[i];
    }
    return score;
}

int get_score(const Level& level, const Solution& solution) {
    return get_optimistic_score(level, solution, std::vector<int>(28, 0));
}

std::optional<Solution> find_optimal_solution(const Level& level, const std::vector<std::string>& dictionary) {    
    std::cout << "Calculating number of valid rows...\n";
    std::vector<Row> valid_rows = get_valid_rows(level, dictionary);
    std::cout << "Number of valid rows: " << valid_rows.size() << '\n';

    // Maintain current state of the search
    Solution solution{};

    Solution best_solution = solution;
    int best_score = -1;

    std::vector<bool> placed(level.letters.size(), false);

    std::vector<GridLine<int>> grid_lines = solution.lines();
    std::vector<int> decided(grid_lines.size(), 0);
    std::vector<int> choices(grid_lines.size(), 0);

    std::vector<int> letter_count = get_letter_hist(level);
    letter_count.resize(28);
    letter_count[kBlankVal] = kGridSize * kGridSize - (int) level.letters.size();

    LetterTracker tracker(letter_count);

    auto is_consistent = [&](int line, const Row& row) -> bool {
        LetterTracker::Handle handle(tracker);
        GridLine<int>::iterator it = grid_lines[line].begin();
        for (int i = 0; i < kGridSize; i++, it++) {
            if (*it == kStarVal) {
                if (!handle.claim(row.letters[i])) {
                    return false;
                }
            } else if (*it != row.letters[i]) {
                return false;
            }
        }
        return true;
    };
    auto place = [&](int line, const Row& row, LetterTracker::Handle& handle) -> int {
        GridLine<int>::iterator it = grid_lines[line].begin();
        int mask = 0;
        for (int i = 0; i < kGridSize; i++, it++) {
            if (*it != kStarVal) {
                continue;
            }
            [[maybe_unused]] const bool ok = handle.claim(row.letters[i]);
            assert(ok);
            mask |= (1 << i);
            *it = row.letters[i];
        }
        return mask;
    };
    auto unplace = [&](int line, int mask) -> void {
        GridLine<int>::iterator it = grid_lines[line].begin();
        for (int i = 0; i < kGridSize; i++, it++) {
            if (mask >> i & 1) {
                *it = kStarVal;
            }
        }
    };

    auto should_explore = [&](int line, const Row& row, int& optimistic_score) -> bool {
        if (!is_consistent(line, row)) {
            return false;
        }
        LetterTracker::Handle handle(tracker);
        int mask = place(line, row, handle);
        DEFER({
            unplace(line, mask);
        });

        if (!solution.is_connected()) {
            return false;
        }
        optimistic_score = get_optimistic_score(level, solution, tracker.count());
        if (optimistic_score <= best_score) {
            return false;
        }
        return true;
    };

    int upper_bound_score = get_optimistic_score(level, solution, tracker.count());
    std::cout << "Upper bound on score: " << upper_bound_score << std::endl;

    int counter = 0;

    auto search = [&](auto& search) -> bool {
        if (++counter % 100 == 0) {
            std::cout << std::vector<Solution>{best_solution, solution} << "Best score found: " << best_score << "\n" << std::endl;
        }

        // For each row and column, count how many possible valid rows.
        // Pick the row / column with the fewest possible options remaining
        // If one has zero options remaining, backtrack.
        int best_cnt = INT_MAX;
        int best_line = -1;
        int optimistic_score = 0;

        std::fill(choices.begin(), choices.end(), 0);
        for (int line = 0; line < (int) grid_lines.size(); line++) {
            if (decided[line]) {
                continue;
            }
            for (const Row& row : valid_rows) {
                if (should_explore(line, row, optimistic_score)) {
                    choices[line]++;
                }
            }
            if (choices[line] == 0) {
                return false;
            }
            if (choices[line] < best_cnt) {
                best_line = line;
                best_cnt = choices[line];
            }
        }

        if (best_line == -1) {
            // All decided
            const int score = get_score(level, solution);
            if (score > best_score) {
                best_solution = solution;
                best_score = score;
                std::cout << solution << "Score: " << score << '\n' << std::endl;
                return true;
            }
            return false;
        }

        std::vector<std::pair<int, Row>> sorted_rows;
        for (const Row& row : valid_rows) {
            if (should_explore(best_line, row, optimistic_score)) {
                sorted_rows.push_back({optimistic_score, row});
            }
        }
        std::stable_sort(sorted_rows.begin(), sorted_rows.end(), [&](const std::pair<int, Row>& a, const std::pair<int, Row>& b) -> bool {
            return a.first > b.first;
        });

        bool found = false;

        decided[best_line] = true;
        for (const auto& [_, row] : sorted_rows) {
            LetterTracker::Handle handle(tracker);
            int mask = place(best_line, row, handle);
            DEFER({
                unplace(best_line, mask);
            });
            if (search(search)) {
                found = true;
            }
        }
        decided[best_line] = false;

        return found;
    };

    if (!search(search)) {
        return std::nullopt;
    }

    return best_solution;
}

void solve_level(const std::filesystem::path& level_path) {
    Level level = read_level(level_path);
    std::cout << "Level:\n" << level << std::endl;

    std::vector<std::string> dictionary = read_dictionary(kDictionaryPath);
    filter_dictionary(level, dictionary);

    std::cout << "Filtered dictionary size: " << dictionary.size() << std::endl;

    std::optional<Solution> maybe_solution = find_optimal_solution(level, dictionary);
    if (!maybe_solution) {
        std::cout << "Failed to find a solution!" << std::endl;
        return;
    }

    Solution solution = std::move(*maybe_solution);

    std::cout << solution;
    std::cout << "Score: " << get_score(level, solution) << '\n';
}

int main() {
    solve_level(kLevelPath);
}
