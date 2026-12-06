#pragma once

#include "lettergrams/constants.h"
#include "lettergrams/tile.h"

#include <filesystem>
#include <string>
#include <sstream>
#include <vector>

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

Level read_level(const std::filesystem::path& path) {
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
                abort();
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
