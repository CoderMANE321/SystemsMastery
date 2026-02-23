#include "custom_string.hpp"

CustomString::CustomString() : data_(new char[1]{'\0'}), size_(0) {}

CustomString::CustomString(const char* text) : data_(nullptr), size_(std::strlen(text)) {
    data_ = new char[size_ + 1];
    std::memcpy(data_, text, size_ + 1);
}

CustomString::CustomString(const CustomString& other) : data_(new char[other.size_ + 1]), size_(other.size_) {
    std::memcpy(data_, other.data_, size_ + 1);
}

CustomString& CustomString::operator=(const CustomString& other) {
    if (this == &other) return *this;
    auto* fresh = new char[other.size_ + 1];
    std::memcpy(fresh, other.data_, other.size_ + 1);
    delete[] data_;
    data_ = fresh;
    size_ = other.size_;
    return *this;
}

CustomString::CustomString(CustomString&& other) noexcept : data_(other.data_), size_(other.size_) {
    other.data_ = new char[1]{'\0'};
    other.size_ = 0;
}

CustomString& CustomString::operator=(CustomString&& other) noexcept {
    if (this == &other) return *this;
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    other.data_ = new char[1]{'\0'};
    other.size_ = 0;
    return *this;
}

CustomString::~CustomString() {
    delete[] data_;
}

void CustomString::append(const char* suffix) {
    const std::size_t sfx = std::strlen(suffix);
    auto* fresh = new char[size_ + sfx + 1];
    std::memcpy(fresh, data_, size_);
    std::memcpy(fresh + size_, suffix, sfx + 1);
    delete[] data_;
    data_ = fresh;
    size_ += sfx;
}

char CustomString::at(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("CustomString index out of range");
    return data_[index];
}
