#pragma once

#include <vector>

class LetterTracker {
public:
    LetterTracker(std::vector<int> count) : count_(std::move(count)) {}

    bool push_letter(int letter) {
        if (count_[letter] == 0) {
            return false;
        }
        count_[letter]--;
        stack_.push_back(letter);
        return true;
    }

    void rollback(size_t to_stack_size) {
        assert(stack_size() >= to_stack_size);
        while (stack_size() > to_stack_size) {
            int top = stack_.back();
            stack_.pop_back();
            count_[top]++;
        }
    }

    struct Handle {
    public:
        Handle(LetterTracker& tracker) : tracker_(tracker), stack_size_(tracker.stack_size()) {}
        ~Handle() { tracker_.rollback(stack_size_); }

        Handle(const Handle&) = delete;
        Handle& operator=(const Handle&) = delete;
        Handle(Handle&&) = delete;
        Handle& operator=(Handle&&) = delete;

        bool push_letter(int letter) {
            return tracker_.push_letter(letter);
        }

    private:
        LetterTracker& tracker_;
        const int stack_size_;
    };

    const size_t stack_size() const { return stack_.size(); }
    const std::vector<int>& count() const { return count_; }

private:
    std::vector<int> count_;
    std::vector<int> stack_;
};