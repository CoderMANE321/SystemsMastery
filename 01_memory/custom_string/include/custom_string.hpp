#pragma once

#include <cstddef>
#include <cstring>
#include <stdexcept>

class CustomString {
public:
    CustomString();
    explicit CustomString(const char* text);
    CustomString(const CustomString& other);
    CustomString& operator=(const CustomString& other);
    CustomString(CustomString&& other) noexcept;
    CustomString& operator=(CustomString&& other) noexcept;
    ~CustomString();

    const char* c_str() const noexcept { return data_; }
    std::size_t size() const noexcept { return size_; }

    void append(const char* suffix);
    char at(std::size_t index) const;

private:
    char* data_;
    std::size_t size_;
};
