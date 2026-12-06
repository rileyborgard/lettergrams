#pragma once

#include "lettergrams/constants.h"
#include "lettergrams/tile.h"

#include <iostream>
#include <filesystem>
#include <string>
#include <sstream>
#include <vector>

struct Level {
    std::vector<std::vector<Tile>> tiles;
    std::vector<int> letters;
    std::vector<int> points;
};

std::vector<int> get_letter_hist(const Level& level);

std::ostream& operator<<(std::ostream& out, const Level& level);

Level read_level(const std::filesystem::path& path);
