#pragma once

#include <cassert>
#include <istream>

enum class Tile : uint8_t {
    kBlank,
    kDL,
    kTL,
    kDW,
    kTW,
};

int letter_multiplier(Tile tile);

int word_multiplier(Tile tile);

std::ostream& operator<<(std::ostream& out, const Tile& tile);

std::istream& operator>>(std::istream& in, Tile& tile);
