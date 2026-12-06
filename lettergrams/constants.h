#pragma once

#include <filesystem>

constexpr static int kGridSize = 5;
constexpr static int kBlankVal = 26;
constexpr static int kStarVal = 27;

const static std::filesystem::path kLevelPath = "lettergrams/res/level.txt";
const static std::filesystem::path kPointsPath = "lettergrams/res/points.txt";
const static std::filesystem::path kDictionaryPath = "lettergrams/res/dictionary.txt";
