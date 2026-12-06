
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <cassert>
#include <iostream>
#include <algorithm>
#include <queue>
#include <numeric>
#include <climits>
#include <optional>
#include <utility>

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

constexpr static int kGridSize = 5;
constexpr static int kBlankVal = 26;
constexpr static int kStarVal = 27;

std::vector<int> get_points() {
    std::vector<int> points(28, 0);
    std::ifstream in("res/points.txt");
    std::string line;
    while (getline(in, line)) {
        std::stringstream ss(line);
        int val;
        ss >> val;
        std::string letter;
        while (ss >> letter) {
            assert(letter.length() == 1);
            assert(letter[0] >= 'A' && letter[0] <= 'Z');
            points[letter[0] - 'A'] = val;
        }
    }
    return points;
}

enum class Tile : uint8_t {
    kBlank,
    kDL,
    kTL,
    kDW,
    kTW,
};

int letter_multiplier(Tile tile) {
    switch (tile) {
        case Tile::kDL:
            return 2;
        case Tile::kTL:
            return 3;
        case Tile::kBlank:
        case Tile::kDW:
        case Tile::kTW:
            return 1;
    }
    assert(false);
}

int word_multiplier(Tile tile) {
    switch (tile) {
        case Tile::kDW:
            return 2;
        case Tile::kTW:
            return 3;
        case Tile::kBlank:
        case Tile::kDL:
        case Tile::kTL:
            return 1;
    }
    assert(false);
}

std::ostream& operator<<(std::ostream& out, const Tile& tile) {
    switch (tile) {
    case Tile::kBlank:
        return out << '_';
    case Tile::kDL:
        return out << 'l';
    case Tile::kTL:
        return out << 'L';
    case Tile::kDW:
        return out << 'w';
    case Tile::kTW:
        return out << 'W';
    }
    __builtin_unreachable();
}

struct Level {
    std::vector<std::vector<Tile>> tiles;
    std::vector<int> letters;
};

std::ostream& operator<<(std::ostream& out, const Level& level) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            out << level.tiles[i][j];
            if (j + 1 < kGridSize) {
                out << ' ';
            }
        }
        out << '\n';
    }
    for (const int letter : level.letters) {
        out << (char) ('A' + letter) << ' ';
    }
    return out;
}

Level read_level(const std::string& path) {
    Level level;
    std::ifstream in(path);
    std::string line;
    level.tiles.assign(kGridSize, std::vector<Tile>(kGridSize, Tile::kBlank));
    for (int iRow = 0; iRow < kGridSize; iRow++) {
        getline(in, line);
	std::cout << "Line: " << line << std::endl;
        std::stringstream ss(line);
        for (int iCol = 0; iCol < kGridSize; iCol++) {
            std::string token;
	    ss >> token;
            Tile tile;
            if (token == "_") {
                tile = Tile::kBlank;
            } else if (token == "l") {
                tile = Tile::kDL;
            } else if (token == "w") {
                tile = Tile::kDW;
            } else if (token == "L") {
                tile = Tile::kTL;
            } else if (token == "W") {
                tile = Tile::kTW;
            } else {
                assert(false);
            }
            level.tiles[iRow][iCol] = tile;
        }
    }
    while (getline(in, line)) {
        std::stringstream ss(line);
        std::string token;
        while (ss >> token) {
            assert(token.length() == 1);
            assert(token[0] >= 'A' && token[0] <= 'Z');
            level.letters.push_back(token[0] - 'A');
        }
    }
    return level;
}

std::vector<std::string> read_dictionary() {
    std::ifstream in("res/dictionary.txt");
    std::string line;
    
    std::vector<std::string> dictionary;
    while (in >> line) {
        std::transform(line.begin(), line.end(), line.begin(), ::toupper);
        dictionary.push_back(line);
    }
    assert(std::is_sorted(dictionary.begin(), dictionary.end()));
    return dictionary;
}

std::vector<int> get_letter_hist(const Level& level) {
    std::vector<int> letter_count(26, 0);
    for (int letter : level.letters) {
        letter_count[letter]++;
    }
    return letter_count;
}

void filter_dictionary(const Level& level, std::vector<std::string>& dictionary) {
    std::vector<int> letter_count = get_letter_hist(level);

    dictionary.erase(std::remove_if(dictionary.begin(), dictionary.end(), [&](const std::string& word) -> bool {
        bool valid = true;
        for (char c : word) {
            if (--letter_count[c - 'A'] < 0) {
                valid = false;
            }
        }
        for (char c : word) {
            ++letter_count[c - 'A'];
        }
        return !valid;
    }), dictionary.end());
}

int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};

struct Solution {
    // 0-26 if letter, kBlankVal if left blank
    std::vector<std::vector<int>> grid;

    Solution(std::vector<std::vector<int>> grid) : grid(std::move(grid)) {}
    Solution(const std::vector<std::string>& strings) {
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
};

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

bool in_bounds(int x, int y) {
    return 0 <= x && x < kGridSize && 0 <= y && y < kGridSize;
}

struct Segment {
    std::string word;
    std::vector<Tile> tiles;

    int get_score(const std::vector<int>& points) const {
        bool dw = false, tw = false;
        assert(word.length() == tiles.size());

        int score = 0;

        for (int i = 0; i < (int) word.length(); i++) {
            const int p = points[word[i] - 'A'];
            if (tiles[i] == Tile::kTW) {
                tw = true;
                score += p;
            } else if (tiles[i] == Tile::kDW) {
                dw = true;
                score += p;
            } else if (tiles[i] == Tile::kTL) {
                score += 3 * p;
            } else if (tiles[i] == Tile::kDL) {
                score += 2 * p;
            } else {
                assert(tiles[i] == Tile::kBlank);
                score += p;
            }
        }
        if (dw) score *= 2;
        if (tw) score *= 3;
        return score;
    }
};

std::vector<Segment> extract_segments(const Level& level, const Solution& solution) {
    std::vector<Segment> segments;

    std::string word;
    std::vector<Tile> tiles;

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (solution.grid[i][j] == kBlankVal) continue;
            int j2 = j;
            word.clear();
            tiles.clear();
            while (j2 < kGridSize && solution.grid[i][j2] != kBlankVal) {
                word.push_back((char) ('A' + solution.grid[i][j2]));
                tiles.push_back(level.tiles[i][j2]);
                j2++;
            }
            if (word.length() > 1) {
                segments.push_back(Segment{word, tiles});
            }
            j = j2;
        }
    }
    for (int j = 0; j < kGridSize; j++) {
        for (int i = 0; i < kGridSize; i++) {
            if (solution.grid[i][j] == -1) continue;
            int i2 = i;
            word.clear();
            tiles.clear();
            while (i2 < kGridSize && solution.grid[i2][j] != kBlankVal) {
                word.push_back((char) ('A' + solution.grid[i2][j]));
                tiles.push_back(level.tiles[i2][j]);
                i2++;
            }
            if (word.length() > 1) {
                segments.push_back(Segment{word, tiles});
            }
            i = i2;
        }
    }
    return segments;
}

std::vector<std::vector<int64_t>> vis(kGridSize, std::vector<int64_t>(kGridSize, 0));
int64_t iter = 0;

bool is_connected(const Solution& solution) {
    // Check exactly one connected component
    int components = 0;
    iter++;

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (solution.grid[i][j] == kBlankVal || solution.grid[i][j] == kStarVal || vis[i][j] == iter) continue;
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
                    if (!in_bounds(xx, yy) || solution.grid[xx][yy] == kBlankVal || vis[xx][yy] == iter) {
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

bool is_valid(const Level& level, const std::vector<std::string>& dictionary, const Solution& solution) {
    if (!is_connected(solution)) {
        std::cerr << "Not connected!" << std::endl;
        return false;
    }

    // Check all valid words
    std::vector<Segment> segments = extract_segments(level, solution);
    for (const Segment& segment : segments) {
        if (segment.word.size() == 1) continue;
        auto it = std::lower_bound(dictionary.begin(), dictionary.end(), segment.word);
        if (it == dictionary.end() || *it != segment.word) {
            std::cerr << "Not a word: " << segment.word << std::endl;
            return false;
        }
    }
    return true;
}

std::vector<std::vector<int>> mult(kGridSize, std::vector<int>(kGridSize, 0));

int get_optimistic_score(const Level& level, const std::vector<int>& points, const Solution& solution, const std::vector<int>& remaining_letter_counts) {

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            mult[i][j] = 0;
        }
    }
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (solution.grid[i][j] == kBlankVal) {
                continue;
            }
            int j2 = j;
            int word_mult = 1;
            while (j2 < kGridSize && solution.grid[i][j2] != kBlankVal) {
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
            if (solution.grid[i][j] == kBlankVal) {
                continue;
            }
            int i2 = i;
            int word_mult = 1;
            while (i2 < kGridSize && solution.grid[i2][j] != kBlankVal) {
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
            const int grid_val = solution.grid[i][j];
            if (grid_val == kBlankVal) {
                continue;
            }
            if (grid_val == kStarVal) {
                mult_set.push_back(mult[i][j]);
                continue;
            }
            score += points[grid_val] * mult[i][j];
        }
    }
    std::vector<int> point_set;
    for (int i = 0; i < (int) remaining_letter_counts.size(); i++) {
        for (int count = 0; count < remaining_letter_counts[i]; count++) {
            point_set.push_back(points[i]);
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

int get_score(const Level& level, const std::vector<int>& points, const Solution& solution) {
    std::vector<Segment> segments = extract_segments(level, solution);
    int score = 0;
    for (const Segment& segment : segments) {
        score += segment.get_score(points);
    }
    return score;
}

struct Row {
    // 0-25: letters
    // 26: blank
    // 27: star
    std::vector<int> letters;
    // bit i set if this row can form a word with the i-th letter
    int mask;

    bool operator<(const Row& o) const {
        return letters < o.letters;
    }
    bool operator<(const std::vector<int>& o_letters) const {
        return letters < o_letters;
    }
};

std::ostream& operator<<(std::ostream& out, const Row& row) {
    for (int i = 0; i < (int) row.letters.size(); i++) {
        char ch = row.letters[i];
        out << (char) (ch < 26 ? ('A' + ch) : ch == kBlankVal ? '_' : ch == kStarVal ? '*' : '?') << ' ';
    }
    return out;
}

std::vector<Row> get_valid_rows(const Level& level, const std::vector<std::string>& dictionary) {

    std::vector<int> combination(kGridSize, 0);

    std::vector<int> letter_count = get_letter_hist(level);

    std::vector<Row> ans;

    std::string word;
    while (true) {
        bool valid = true;

        // Check all words are in dictionary
        for (int i = 0; i < kGridSize && valid; i++) {
            if (combination[i] == 26) continue;
            int i2 = i;
            word.clear();
            while (i2 < kGridSize && combination[i2] < 26) {
                word.push_back((char) ('A' + combination[i2]));
                i2++;
            }
            if (word.length() > 1) {
                auto it = std::lower_bound(dictionary.begin(), dictionary.end(), word);
                if (it == dictionary.end() || *it != word) {
                    valid = false;
                    break;
                }
            }
            i = i2;
        }

        // Check letter counts
        for (int i = 0; i < kGridSize; i++) {
            if (combination[i] == 26) continue;
            if (--letter_count[combination[i]] < 0) {
                valid = false;
            }
        }
        // Add back
        for (int i = 0; i < kGridSize; i++) {
            if (combination[i] == 26) continue;
            ++letter_count[combination[i]];
        }

        if (valid) {
            int mask = 0;
            for (int i = 0; i < kGridSize; i++) {
                if (combination[i] != 26 && ((i > 0 && combination[i - 1] != 26) || (i + 1 < kGridSize && combination[i + 1] != 26))) {
                    mask |= (1 << i);
                }
            }
            ans.push_back(Row{
                .letters = combination,
                .mask = mask,
            });
        }

        // Advance combination
        int idx = 0;
        while (idx < kGridSize && combination[idx] == 26) {
            combination[idx] = 0;
            idx++;
        }
        if (idx == kGridSize) break;
        combination[idx]++;
    }
    return ans;
}

std::optional<Solution> find_optimal_solution(const Level& level, const std::vector<std::string>& dictionary, const std::vector<int>& points) {    
    std::cout << "Calculating number of valid rows...\n";
    std::vector<Row> valid_rows = get_valid_rows(level, dictionary);
    std::cout << "Number of valid rows: " << valid_rows.size() << '\n';

    // Maintain current state of the search
    Solution solution{
        std::vector<std::vector<int>>(kGridSize, std::vector<int>(kGridSize, kStarVal))
    };

    Solution best_solution = solution;
    int best_score = -1;

    std::vector<bool> placed(level.letters.size(), false);

    std::vector<int> row_decided(kGridSize, 0);
    std::vector<int> col_decided(kGridSize, 0);
    std::vector<int> row_choices(kGridSize, 0);
    std::vector<int> col_choices(kGridSize, 0);

    // 26 + blank + starval
    std::vector<int> letter_count(28, 0);
    for (int letter : level.letters) {
        letter_count[letter]++;
    }
    letter_count[kBlankVal] = kGridSize * kGridSize - (int) level.letters.size();

    std::vector<int> letter_stack;
    auto push_letter = [&](int letter) -> bool {
        if (letter_count[letter] == 0) {
            return false;
        }
        letter_count[letter]--;
        letter_stack.push_back(letter);
        return true;
    };
    auto rollback = [&](int level) -> void {
        assert((int) letter_stack.size() >= level);
        while ((int) letter_stack.size() > level) {
            int top = letter_stack.back();
            letter_stack.pop_back();
            letter_count[top]++;
        }
    };

    auto is_row_consistent = [&](int i, const Row& row) -> bool {
        const int level = letter_stack.size();
        DEFER({
            rollback(level);
        });
        for (int j = 0; j < kGridSize; j++) {
            const int grid_val = solution.grid[i][j];
            if (grid_val == kStarVal) {
                if (!push_letter(row.letters[j])) {
                    return false;
                }
            } else if (grid_val != row.letters[j]) {
                return false;
            }
        }
        return true;
    };
    auto is_col_consistent = [&](int j, const Row& col) -> bool {
        const int level = letter_stack.size();
        DEFER({
            rollback(level);
        });
        for (int i = 0; i < kGridSize; i++) {
            const int grid_val = solution.grid[i][j];
            if (grid_val == kStarVal) {
                if (!push_letter(col.letters[i])) {
                    return false;
                }
            } else if (grid_val != col.letters[i]) {
                return false;
            }
        }
        return true;
    };
    auto is_consistent = [&](int idx, bool is_row, const Row& row) -> bool {
        return is_row ? is_row_consistent(idx, row) : is_col_consistent(idx, row);
    };
    auto place_row = [&](int i, const Row& row) -> void {
        for (int j = 0; j < kGridSize; j++) {
            int& grid_val = solution.grid[i][j];
            if (grid_val != kStarVal) {
                continue;
            }
	    const bool ok = push_letter(row.letters[j]);
	    assert(ok);
            grid_val = row.letters[j];
        }
    };
    auto place_col = [&](int j, const Row& col) -> void {
        for (int i = 0; i < kGridSize; i++) {
            int& grid_val = solution.grid[i][j];
            if (grid_val != kStarVal) {
                continue;
            }
	    const bool ok = push_letter(col.letters[i]);
	    assert(ok);
            grid_val = col.letters[i];
        }
    };
    auto place = [&](int idx, bool is_row, const Row& row) -> void {
        is_row ? place_row(idx, row) : place_col(idx, row);
    };
    auto unplace_row = [&](int i) -> void {
        for (int j = 0; j < kGridSize; j++) {
            if (!col_decided[j]) {
                solution.grid[i][j] = kStarVal;
            }
        }
    };
    auto unplace_col = [&](int j) -> void {
        for (int i = 0; i < kGridSize; i++) {
            if (!row_decided[i]) {
                solution.grid[i][j] = kStarVal;
            }
        }
    };
    auto unplace = [&](int idx, bool is_row, int level) -> void {
        is_row ? unplace_row(idx) : unplace_col(idx);
        rollback(level);
    };

    auto should_explore = [&](int idx, bool is_row, const Row& row, int& optimistic_score) -> bool {
        if (!is_consistent(idx, is_row, row)) {
            return false;
        }
        int stack_size = letter_stack.size();
        place(idx, is_row, row);
        DEFER({
            unplace(idx, is_row, stack_size);
        });

        if (!is_connected(solution)) {
            return false;
        }
        optimistic_score = get_optimistic_score(level, points, solution, letter_count);
        if (optimistic_score <= best_score) {
            return false;
        }
        return true;
    };

    int upper_bound_score = get_optimistic_score(level, points, solution, letter_count);
    std::cout << "Upper bound on score: " << upper_bound_score << std::endl;

    int counter = 0;

    auto search = [&](auto& search) -> bool {
        if (++counter % 100 == 0) {
            std::cout << std::vector<Solution>{best_solution, solution} << "Best score found: " << best_score << "\n" << std::endl;
        }

        // For each row and column, count how many possible valid rows.
        // Pick the row / column with the fewest possible options remaining
        // If one has zero options remaining, backtrack.
        int best_idx = -1;
        int best_cnt = INT_MAX;
        bool is_row = true;
        int optimistic_score = 0;

        row_choices.assign(kGridSize, 0);
        for (int i = 0; i < kGridSize; i++) {
            if (row_decided[i]) continue;
            for (const Row& row : valid_rows) {
                if (should_explore(i, true, row, optimistic_score)) {
                    row_choices[i]++;
                }
            }
            if (row_choices[i] == 0) {
                return false;
            }
            if (row_choices[i] < best_cnt) {
                best_idx = i;
                best_cnt = row_choices[i];
                is_row = true;
            }
        }

        col_choices.assign(kGridSize, 0);
        for (int j = 0; j < kGridSize; j++) {
            if (col_decided[j]) continue;
            for (const Row& row : valid_rows) {
                if (should_explore(j, false, row, optimistic_score)) {
                    col_choices[j]++;
                }
            }
            if (col_choices[j] == 0) {
                return false;
            }
            if (col_choices[j] < best_cnt) {
                best_idx = j;
                best_cnt = col_choices[j];
                is_row = false;
            }
        }

        if (best_idx == -1) {
            // All decided
            assert(is_valid(level, dictionary, solution));
            const int score = get_score(level, points, solution);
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
            if (should_explore(best_idx, is_row, row, optimistic_score)) {
                sorted_rows.push_back({optimistic_score, row});
            }
        }
        std::sort(sorted_rows.begin(), sorted_rows.end(), [&](const std::pair<int, Row>& a, const std::pair<int, Row>& b) -> bool {
            return a.first > b.first;
        });

        bool found = false;

        (is_row ? row_decided : col_decided)[best_idx] = true;
        for (const auto& [_, row] : sorted_rows) {
            int stack_size = letter_stack.size();
            place(best_idx, is_row, row);
            DEFER({
                unplace(best_idx, is_row, stack_size);
            });
            if (search(search)) {
                found = true;
            }
        }
        (is_row ? row_decided : col_decided)[best_idx] = false;

        return found;
    };

    if (!search(search)) {
        return std::nullopt;
    }

    return best_solution;
}

void solve_level(std::string level_path) {
    std::vector<int> points = get_points();

    Level level = read_level(level_path);
    std::cout << "Level:\n" << level << std::endl;

    std::vector<std::string> dictionary = read_dictionary();
    filter_dictionary(level, dictionary);

    std::cout << "Filtered dictionary size: " << dictionary.size() << std::endl;

    std::optional<Solution> maybe_solution = find_optimal_solution(level, dictionary, points);
    if (!maybe_solution) {
        std::cout << "Failed to find a solution!" << std::endl;
        return;
    }

    Solution solution = std::move(*maybe_solution);

    const bool valid = is_valid(level, dictionary, solution);
    if (!valid) {
        std::cout << "Solution is invalid!\n";
        return;
    }
    std::cout << solution;
    std::cout << "Score: " << get_score(level, points, solution) << '\n';
}

int main() {
    solve_level("res/level.txt");
}
