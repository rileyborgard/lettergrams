
#include "lettergrams/level.h"
#include <fstream>

namespace {

std::vector<int> read_points() {
    std::vector<int> points(28, 0);
    std::ifstream in(kPointsPath);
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

}  // namespace

std::vector<int> get_letter_hist(const Level& level) {
    std::vector<int> letter_count(28, 0);
    for (int letter : level.letters) {
        letter_count[letter]++;
    }
    letter_count[kBlankVal] = kGridSize * kGridSize - level.letters.size();
    return letter_count;
}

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

Level read_level(const std::filesystem::path& path) {
    Level level;
    // TODO: Combine points.txt with the level?
    level.points = read_points();
    std::ifstream in(path);
    std::string line;
    level.tiles.assign(kGridSize, std::vector<Tile>(kGridSize, Tile::kBlank));
    for (int iRow = 0; iRow < kGridSize; iRow++) {
        getline(in, line);
        std::stringstream ss(line);
        for (int iCol = 0; iCol < kGridSize; iCol++) {
            Tile tile;
            ss >> tile;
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
