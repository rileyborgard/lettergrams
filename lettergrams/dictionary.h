#pragma once

#include "lettergrams/level.h"

#include <vector>
#include <ostream>
#include <filesystem>

struct Row {
    // 0-25: letters
    // 26: blank
    // 27: star
    std::vector<int> letters;

    bool operator<(const Row& o) const;
    bool operator<(const std::vector<int>& o_letters) const;
};

std::vector<std::string> read_dictionary(const std::filesystem::path& path);

std::vector<int> get_letter_hist(const Level& level);

void filter_dictionary(const Level& level, std::vector<std::string>& dictionary);

std::ostream& operator<<(std::ostream& out, const Row& row);

std::vector<Row> get_valid_rows(const Level& level, const std::vector<std::string>& dictionary);
