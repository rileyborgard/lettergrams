#pragma once

#include <cassert>
#include <vector>

enum class LineType {
    kRow,
    kCol,
};

template <typename T>
struct Grid;

template <typename T, bool IsConst>
struct GridIterator {
    using iterator_category = std::forward_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = T;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using reference = std::conditional_t<IsConst, const T&, T&>;

    GridIterator(Grid<T>& grid, int idx, int stride, int len) : grid_(grid), idx_(idx), stride_(stride), len_(len) {}

    template <bool WasConst, typename = std::enable_if_t<IsConst && !WasConst>>
    GridIterator(const GridIterator<T, WasConst>& other) : grid_(other.grid_), idx_(other.idx_), stride_(other.stride), len_(other.len_) {}

    reference operator*() const { return grid_.arr_[idx_]; }
    pointer operator->() const { return &grid_.arr_[idx_]; }

    GridIterator& operator++() {
        idx_ += stride_;
        return *this;
    }

    GridIterator operator++(int) {
        GridIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    template <bool OtherConst>
    bool operator==(const GridIterator<T, OtherConst>& other) { return idx_ == other.idx_; }

    template <bool OtherConst>
    bool operator!=(const GridIterator<T, OtherConst>& other) { return idx_ != other.idx_; }

private:
    Grid<T>& grid_;
    int idx_;
    int stride_;
    int len_;
};

template <typename T>
struct GridLine {
    using iterator = GridIterator<T, false>;
    using const_iterator = GridIterator<T, true>;

    GridLine(Grid<T>& grid, int start_idx, int stride, int len, LineType type) : grid_(grid), start_idx_(start_idx), stride_(stride), len_(len), type_(type) {}

    LineType type() const { return type_; }

    iterator begin() { return iterator(grid_, start_idx_, stride_, len_); }
    iterator end() { return iterator(grid_, start_idx_ + stride_ * len_, stride_, len_); }

    const_iterator begin() const { return const_iterator(grid_, start_idx_, stride_, len_); }
    const_iterator end() const { return const_iterator(grid_, start_idx_ + stride_ * len_, stride_, len_); }
    const_iterator cbegin() const { return const_iterator(grid_, start_idx_, stride_, len_); }
    const_iterator cend() const { return const_iterator(grid_, start_idx_ + stride_ * len_, stride_, len_); }

private:
    Grid<T>& grid_;
    int start_idx_;
    int stride_;
    int len_;
    LineType type_;
};

template <typename T>
struct Grid {
public:
    Grid(int height, int width, T default_value = T{}) : height_(height), width_(width), arr_(height * width, default_value) {}

    int height() const { return height_; }
    int width() const { return width_; }

    bool in_bounds(int i, int j) const {
        return 0 <= i && i < height_ && 0 <= j && j < width_;
    }

    const T& operator()(int i, int j) const { return arr_[i * width_ + j]; }
    T& operator()(int i, int j) { return arr_[i * width_ + j]; }

    GridLine<T> row(int i) { return GridLine<T>(*this, i * width_, 1, width_, LineType::kRow); }
    GridLine<T> col(int j) { return GridLine<T>(*this, j, width_, height_, LineType::kCol); }

    std::vector<GridLine<T>> lines() {
        std::vector<GridLine<T>> res;
        res.reserve(height_ + width_);
        for (int i = 0; i < height_; i++) {
            res.push_back(row(i));
        }
        for (int j = 0; j < width_; j++) {
            res.push_back(col(j));
        }
        return res;
    }

private:
    int height_;
    int width_;
    std::vector<T> arr_;

    friend class GridIterator<T, false>;
    friend class GridIterator<T, true>;
};
