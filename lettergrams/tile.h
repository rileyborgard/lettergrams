#pragma once

#include <cassert>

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
    abort();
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
    abort();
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
    abort();
}
