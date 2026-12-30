#include "string.hpp"

#include <algorithm>
#include <cstring>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace mystr {

constexpr std::size_t String::npos;

namespace {

const char* require_text(const char* text)
{
    if (text == nullptr) {
        throw std::invalid_argument("String: null pointer");
    }
    return text;
}

}  // namespace

String::String(const char* text) : String(text, std::strlen(require_text(text))) {}

String::String(const char* text, std::size_t length)
{
    if (length > 0) {
        append(require_text(text), length);
    }
}

String::String(const String& other) : String(other.data_, other.size_) {}

String::String(String&& other) noexcept
{
    swap(other);
}

String& String::operator=(String other) noexcept
{
    swap(other);
    return *this;
}

String::~String()
{
    delete[] data_;
}

char& String::at(std::size_t index)
{
    return const_cast<char&>(static_cast<const String&>(*this).at(index));
}

const char& String::at(std::size_t index) const
{
    if (index >= size_) {
        throw std::out_of_range("String::at");
    }
    return data_[index];
}

void String::reserve(std::size_t capacity)
{
    if (capacity <= capacity_) {
        return;
    }
    char* data = new char[capacity + 1];
    if (size_ > 0) {
        std::memcpy(data, data_, size_);
    }
    data[size_] = '\0';
    delete[] data_;
    data_ = data;
    capacity_ = capacity;
}

void String::append(const char* text, std::size_t length)
{
    if (length == 0) {
        return;
    }
    const std::size_t needed = size_ + length;
    if (needed > capacity_) {
        // Build in new storage first: text may point into this string.
        String grown;
        grown.reserve(std::max(needed, capacity_ * 2));
        if (size_ > 0) {
            std::memcpy(grown.data_, data_, size_);
        }
        std::memcpy(grown.data_ + size_, text, length);
        swap(grown);
    } else {
        std::memmove(data_ + size_, text, length);
    }
    size_ = needed;
    data_[size_] = '\0';
}

void String::push_back(char c)
{
    append(&c, 1);
}

void String::clear() noexcept
{
    size_ = 0;
    if (data_ != nullptr) {
        data_[0] = '\0';
    }
}

void String::swap(String& other) noexcept
{
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

String& String::operator+=(const String& other)
{
    append(other.data_, other.size_);
    return *this;
}

std::size_t String::find(const String& text, std::size_t from) const noexcept
{
    if (from > size_) {
        return npos;
    }
    const char* match = std::search(begin() + from, end(), text.begin(), text.end());
    if (match == end() && !text.empty()) {
        return npos;
    }
    return static_cast<std::size_t>(match - begin());
}

String String::substr(std::size_t from, std::size_t count) const
{
    if (from > size_) {
        throw std::out_of_range("String::substr");
    }
    return String(c_str() + from, std::min(count, size_ - from));
}

int String::compare(const String& other) const noexcept
{
    const int order = std::memcmp(c_str(), other.c_str(), std::min(size_, other.size_));
    if (order != 0) {
        return order;
    }
    return size_ < other.size_ ? -1 : (size_ > other.size_ ? 1 : 0);
}

String operator+(String left, const String& right)
{
    left += right;
    return left;
}

std::ostream& operator<<(std::ostream& out, const String& text)
{
    return out.write(text.c_str(), static_cast<std::streamsize>(text.size()));
}

std::istream& operator>>(std::istream& in, String& text)
{
    std::istream::sentry ready(in);  // skips leading whitespace
    if (!ready) {
        return in;
    }
    String word;
    for (int c = in.peek(); c != std::istream::traits_type::eof(); c = in.peek()) {
        if (std::isspace(static_cast<char>(c), in.getloc())) {
            break;
        }
        word.push_back(static_cast<char>(in.get()));
    }
    if (word.empty()) {
        in.setstate(std::ios::failbit);
    } else {
        text.swap(word);
    }
    return in;
}

}  // namespace mystr
