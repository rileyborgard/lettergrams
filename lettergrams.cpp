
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
    std::vector<int> points(26, 0);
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

Level read_level(std::string path) {
    Level level;
    std::ifstream in(path);
    std::string line;
    level.tiles.assign(kGridSize, std::vector<Tile>(kGridSize, Tile::kBlank));
    for (int iRow = 0; iRow < kGridSize; iRow++) {
        assert(getline(in, line));
        std::stringstream ss(line);
        for (int iCol = 0; iCol < kGridSize; iCol++) {
            std::string token;
            assert(ss >> token);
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
};

std::ostream& operator<<(std::ostream& out, const Solution& solution) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            int val = solution.grid[i][j];
            char c = (val >= 0 && val < 26 ? 'A' + val : '_');
            out << c << ' ';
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
            if (solution.grid[i][j] == -1) continue;
            int j2 = j;
            word.clear();
            tiles.clear();
            while (j2 < kGridSize && solution.grid[i][j2] != -1) {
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
            while (i2 < kGridSize && solution.grid[i2][j] != -1) {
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

bool is_valid(const Level& level, const std::vector<std::string>& dictionary, const Solution& solution) {
    // Check exactly one connected component
    std::vector<std::vector<int>> vis(kGridSize, std::vector<int>(kGridSize, -1));
    int iter = 0;
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            if (solution.grid[i][j] == -1 || vis[i][j] != -1) continue;
            std::queue<std::pair<int, int>> Q;
            vis[i][j] = iter;
            Q.push({i, j});
            while (!Q.empty()) {
                auto [x, y] = Q.front();
                Q.pop();
                for (int dir = 0; dir < 4; dir++) {
                    int xx = x + dx[dir];
                    int yy = y + dy[dir];
                    if (!in_bounds(xx, yy) || solution.grid[xx][yy] == -1 || vis[xx][yy] == iter) {
                        continue;
                    }
                    vis[xx][yy] = iter;
                    Q.push({xx, yy});
                }
            }
            iter++;
        }
    }
    if (iter != 1) {
        return false;
    }

    // Check all valid words
    std::vector<Segment> segments = extract_segments(level, solution);
    for (const Segment& segment : segments) {
        auto it = std::lower_bound(dictionary.begin(), dictionary.end(), segment.word);
        if (it == dictionary.end() || *it != segment.word) {
            return false;
        }
    }
    return true;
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

std::vector<Row> get_star_strings(const std::vector<Row>& str) {
    std::vector<Row> ans;
    for (const Row& row : str) {
        for (int mask = 0; mask < (1 << kGridSize); mask++) {
            std::vector<int> starred = row.letters;
            for (int i = 0; i < kGridSize; i++) {
                if (mask >> i & 1) {
                    starred[i] = kStarVal;
                }
            }
            ans.push_back(Row{
                .letters = starred,
                .mask = row.mask,
            });
        }
    }
    std::sort(ans.begin(), ans.end());

    {
        int i = 0;
        int j = 0;

        while (i < (int) ans.size()) {
            int or_mask = 0;
            int k = i;
            for (; k < (int) ans.size() && ans[k].letters == ans[i].letters; k++) {
                or_mask |= ans[k].mask;
                k++;
            }
            ans[i].mask = or_mask;
            ans[j++] = ans[i];
            i = k;
        }
        ans.erase(ans.begin() + j, ans.end());
    }

    return ans;
}

std::optional<Solution> find_optimal_solution(const Level& level, const std::vector<std::string>& dictionary, const std::vector<int>& points) {    
    std::cout << "Calculating number of valid rows...\n";
    std::vector<Row> valid_rows = get_valid_rows(level, dictionary);
    std::vector<Row> star_strings = get_star_strings(valid_rows);
    std::cout << "Number of valid rows: " << valid_rows.size() << '\n';
    std::cout << "Number of star strings: " << star_strings.size() << '\n';

    // for (const Row& row : star_strings) {
    //     for (int i = 0; i < kGridSize; i++) {
    //         if (row.letters[i] == kBlankVal) {
    //             std::cout << "_" << (row.mask >> i & 1) << "-";
    //             continue;
    //         } else if (row.letters[i] == kStarVal) {
    //             std::cout << "*" << (row.mask >> i & 1) << "-";
    //             continue;
    //         }
    //         std::cout << ((char) (row.letters[i] + 'A')) << (row.mask >> i & 1) << "-";
    //     }
    //     std::cout << std::endl;
    // }

    // assert(false);

    // Maintain current state of the search
    Solution solution{
        .grid = std::vector<std::vector<int>>(kGridSize, std::vector<int>(kGridSize, kStarVal))
    };

    std::function<bool(int, int)> check_valid_row = [&](int i, int word_row_mask) -> bool {
        auto it = std::lower_bound(star_strings.begin(), star_strings.end(), solution.grid[i]);
        return it != star_strings.end() && it->letters == solution.grid[i] && ((it->mask & word_row_mask) == word_row_mask);
    };
    std::vector<int> scratch(kGridSize, kStarVal);
    std::function<bool(int, int)> check_valid_col = [&](int j, int word_col_mask) -> bool {
        for (int i = 0; i < kGridSize; i++) {
            scratch[i] = solution.grid[i][j];
        }
        auto it = std::lower_bound(star_strings.begin(), star_strings.end(), scratch);
        return it != star_strings.end() && it->letters == scratch && ((it->mask & word_col_mask) == word_col_mask);
    };

    Solution best_solution;
    int best_score = -1;

    struct SortedLetter {
        int letter;
        int score;
        explicit SortedLetter(int letter, int score) : letter(letter), score(score) {}
        bool operator<(const SortedLetter& o) const {
            return score < o.score;
        }
    };

    struct SortedTile {
        int i;
        int j;
        int multiplier;
        bool row_word;
        bool col_word;
        bool operator<(const SortedTile& o) const {
            return multiplier < o.multiplier;
        }
    };

    std::vector<SortedLetter> sorted_letters;
    std::vector<SortedTile> sorted_tiles;

    for (int letter : level.letters) {
        sorted_letters.push_back(SortedLetter{letter, points[letter]});
    }

    // Calculate an "optimistic" multiplier for each square, used to derive an upper bound on the score
    // for a given placement of letters.
    std::vector<std::vector<int>> opt_multiplier(kGridSize, std::vector<int>(kGridSize, 0));
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            int letter_mult = letter_multiplier(level.tiles[i][j]);
            // row
            int word_mult_row = 1;
            for (int k = 0; k < kGridSize; k++) {
                word_mult_row *= word_multiplier(level.tiles[i][k]);
            }
            // col
            int word_mult_col = 1;
            for (int k = 0; k < kGridSize; k++) {
                word_mult_col *= word_multiplier(level.tiles[k][j]);
            }

            int mult_row = letter_mult * word_mult_row;
            int mult_col = letter_mult * word_mult_col;

            // If a tile is placed here it must form a word in its row, its column, or both.
            sorted_tiles.push_back(SortedTile{
                .i = i,
                .j = j,
                .multiplier = mult_row + mult_col,
                .row_word = true,
                .col_word = true,
            });
            sorted_tiles.push_back(SortedTile{
                .i = i,
                .j = j,
                .multiplier = mult_row,
                .row_word = true,
                .col_word = false,
            });
            sorted_tiles.push_back(SortedTile{
                .i = i,
                .j = j,
                .multiplier = mult_col,
                .row_word = false,
                .col_word = true,
            });
        }
    }

    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            sorted_tiles.push_back(SortedTile{i, j, opt_multiplier[i][j]});
        }
    }

    std::stable_sort(sorted_letters.rbegin(), sorted_letters.rend());
    std::stable_sort(sorted_tiles.rbegin(), sorted_tiles.rend());

    std::vector<bool> placed(sorted_letters.size(), false);

    std::vector<int> word_row_mask(kGridSize, 0);
    std::vector<int> word_col_mask(kGridSize, 0);

    int counter = 0;

    auto search = [&](auto& search) -> bool {
        if (counter++ % 100000 == 0) {
            std::cout << solution << std::endl;
        }

        int pos_to_place = 0;
        while (pos_to_place < (int) placed.size() && placed[pos_to_place]) {
            pos_to_place++;
        }

        if (pos_to_place == (int) placed.size()) {
            // All squares decided!
            if (is_valid(level, dictionary, solution)) {
                // TODO: Save, evaluate points if there was an existing solution?
                std::cout << solution << '\n';
                best_solution = solution;
                best_score = 1;
                return true;
            } else {
                return false;
            }
        }

        placed[pos_to_place] = true;

        int selected_letter = sorted_letters[pos_to_place].letter;

        bool found = false;
        for (int tile_to_place = 0; tile_to_place < (int) sorted_tiles.size(); tile_to_place++) {
            const SortedTile& tile = sorted_tiles[tile_to_place];
            if (solution.grid[tile.i][tile.j] != kStarVal) {
                continue;
            }
            solution.grid[tile.i][tile.j] = selected_letter;

            if (tile.row_word) {
                word_row_mask[tile.i] |= (1 << tile.j);
            }
            if (tile.col_word) {
                word_col_mask[tile.j] |= (1 << tile.i);
            }

            if (check_valid_row(tile.i, word_row_mask[tile.i]) && check_valid_col(tile.j, word_col_mask[tile.j])) {
                if (search(search)) {
                    found = true;
                    assert(false);
                }
            }

            solution.grid[tile.i][tile.j] = kStarVal;
            word_row_mask[tile.i] &= ~(1 << tile.j);
            word_col_mask[tile.j] &= ~(1 << tile.i);
        }

        placed[pos_to_place] = false;
        return found;
    };

    if (!search(search)) {
        return std::nullopt;
    }

    solution = best_solution;

    // Replace blanks back with kBlankVal
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            int& val = solution.grid[i][j];
            if (val >= 26) {
                val = kBlankVal;
            }
        }
    }

    if (best_score < 0) {
        return std::nullopt;
    }

    return solution;
}

void solve_level(std::string levelPath) {
    std::vector<int> points = get_points();

    Level level = read_level(levelPath);
    std::cout << level << '\n';

    std::vector<std::string> dictionary = read_dictionary();
    filter_dictionary(level, dictionary);

    std::cout << "Filtered dictionary size: " << dictionary.size() << '\n';

    std::optional<Solution> maybe_solution = find_optimal_solution(level, dictionary, points);
    if (!maybe_solution) {
        std::cout << "Failed to find a solution!\n";
        return;
    }

    Solution solution = std::move(*maybe_solution);

    // std::vector<std::string> example_solution = {
    //     "_JARS",
    //     "_E_AH",
    //     "_DAW_",
    //     "_IN__",
    //     "_____",
    // };
    // for (int i = 0; i < kGridSize; i++) {
    //     for (int j = 0; j < kGridSize; j++) {
    //         solution.grid[i][j] = (example_solution[i][j] == '_' ? -1 : example_solution[i][j] - 'A');
    //     }
    // }

    const bool valid = is_valid(level, dictionary, solution);
    if (!valid) {
        std::cout << "Solution is invalid!\n";
        return;
    }
    std::cout << "Score: " << get_score(level, points, solution) << '\n';
}

int main() {
    solve_level("res/level.txt");
}