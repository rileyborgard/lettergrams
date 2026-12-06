#pragma once

#include "lettergrams/constants.h"
#include "lettergrams/letter_tracker.h"
#include "lettergrams/level.h"
#include "lettergrams/solution.h"
#include "lettergrams/dictionary.h"

#include <vector>
#include <cassert>

class SolutionBuilder {
public:
    SolutionBuilder(const Level& level) : level_(level), solution_(Solution{}), tracker_(get_letter_hist(level)), grid_lines_(solution_.lines()) {}

    struct PlacementHandle {
        PlacementHandle(SolutionBuilder& builder, int line_idx, const Row& row) : builder_(builder), tracker_handle_(builder_.tracker_), line_idx_(line_idx), mask_(0) {
            GridLine<int>::iterator it = builder_.grid_lines_[line_idx_].begin();
            for (int i = 0; i < kGridSize; i++, it++) {
                if (*it != kStarVal) {
                    continue;
                }
                [[maybe_unused]] const bool ok = tracker_handle_.claim(row.letters[i]);
                assert(ok);
                mask_ |= (1 << i);
                *it = row.letters[i];
            }
        }
        ~PlacementHandle() {
            GridLine<int>::iterator it = builder_.grid_lines_[line_idx_].begin();
            for (int i = 0; i < kGridSize; i++, it++) {
                if (mask_ >> i & 1) {
                    *it = kStarVal;
                }
            }
        }

    private:
        SolutionBuilder& builder_;
        LetterTracker::Handle tracker_handle_;
        int line_idx_;
        int mask_;
    };

    bool is_consistent(int line, const Row& row) {
        LetterTracker::Handle handle(tracker_);
        GridLine<int>::iterator it = grid_lines_[line].begin();
        for (int i = 0; i < kGridSize; i++, it++) {
            if (*it == kStarVal) {
                if (!handle.claim(row.letters[i])) {
                    return false;
                }
            } else if (*it != row.letters[i]) {
                return false;
            }
        }
        return true;
    }

    LetterTracker& tracker() { return tracker_; }

    const Solution& solution() const { return solution_; }

private:
    Level level_;
    Solution solution_;
    LetterTracker tracker_;
    std::vector<GridLine<int>> grid_lines_;
};
