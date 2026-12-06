
#include "lettergrams/dictionary.h"

#include <algorithm>
#include <fstream>

bool Row::operator<(const Row& o) const {
    return letters < o.letters;
}

bool Row::operator<(const std::vector<int>& o_letters) const {
    return letters < o_letters;
}

std::vector<std::string> read_dictionary(const std::filesystem::path& path) {
    std::ifstream in(path);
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
            ans.push_back(Row{
                .letters = combination,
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
