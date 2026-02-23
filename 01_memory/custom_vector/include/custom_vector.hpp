#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>

template <typename T>
class CustomVector {
public:
    CustomVector() = default;

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 4 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void reserve(std::size_t new_capacity) {
        if (new_capacity <= capacity_) return;
        auto new_data = std::make_unique<T[]>(new_capacity);
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }

    T& operator[](std::size_t index) {
        if (index >= size_) throw std::out_of_range("CustomVector index out of range");
        return data_[index];
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) throw std::out_of_range("CustomVector index out of range");
        return data_[index];
    }

private:
    std::size_t size_{0};
    std::size_t capacity_{0};
    std::unique_ptr<T[]> data_;
};
