#ifndef MYSTR_STRING_HPP
#define MYSTR_STRING_HPP

#include <cstddef>
#include <iosfwd>

namespace mystr {

/// Owning, NUL-terminated character string with value semantics.
class String {
public:
    static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    String() noexcept = default;
    String(const char* text);  ///< Throws std::invalid_argument for nullptr.
    String(const char* text, std::size_t length);
    String(const String& other);
    String(String&& other) noexcept;
    String& operator=(String other) noexcept;  ///< Copy and move assignment.
    ~String();

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    const char* c_str() const noexcept { return data_ ? data_ : ""; }

    char& operator[](std::size_t index) noexcept { return data_[index]; }
    const char& operator[](std::size_t index) const noexcept { return data_[index]; }
    char& at(std::size_t index);  ///< Throws std::out_of_range.
    const char& at(std::size_t index) const;

    const char* begin() const noexcept { return c_str(); }
    const char* end() const noexcept { return c_str() + size_; }

    void reserve(std::size_t capacity);
    void push_back(char c);
    void clear() noexcept;
    void swap(String& other) noexcept;
    String& operator+=(const String& other);

    std::size_t find(const String& text, std::size_t from = 0) const noexcept;
    String substr(std::size_t from, std::size_t count = npos) const;

    int compare(const String& other) const noexcept;

private:
    void append(const char* text, std::size_t length);

    char* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;  // excludes the terminator
};

String operator+(String left, const String& right);

inline bool operator==(const String& a, const String& b) noexcept { return a.compare(b) == 0; }
inline bool operator!=(const String& a, const String& b) noexcept { return a.compare(b) != 0; }
inline bool operator<(const String& a, const String& b) noexcept { return a.compare(b) < 0; }
inline bool operator>(const String& a, const String& b) noexcept { return a.compare(b) > 0; }
inline bool operator<=(const String& a, const String& b) noexcept { return a.compare(b) <= 0; }
inline bool operator>=(const String& a, const String& b) noexcept { return a.compare(b) >= 0; }

std::ostream& operator<<(std::ostream& out, const String& text);
std::istream& operator>>(std::istream& in, String& text);  ///< Reads one word.

}  // namespace mystr

#endif
