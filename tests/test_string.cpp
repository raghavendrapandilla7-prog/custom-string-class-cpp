#include "string.hpp"

#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

using mystr::String;

static int checks = 0;
static int failures = 0;

#define CHECK(cond) do { \
    ++checks; \
    if (!(cond)) { \
        ++failures; \
        std::cout << __FILE__ << ':' << __LINE__ << ": " << #cond << '\n'; \
    } \
} while (0)

#define CHECK_THROWS(expr, type) do { \
    bool caught = false; \
    try { (void)(expr); } catch (const type&) { caught = true; } \
    CHECK(caught && #expr); \
} while (0)

static_assert(std::is_nothrow_move_constructible<String>::value, "move must not throw");

static void test_ownership()
{
    String a("hello");
    String b(a);
    b[0] = 'J';
    CHECK(a == "hello" && b == "Jello");

    const char* storage = b.c_str();
    String c(std::move(b));
    CHECK(c.c_str() == storage && b.empty() && std::strcmp(b.c_str(), "") == 0);
    b = c;
    CHECK(b == c && b.c_str() != c.c_str());

    String& alias = c;
    c = alias;
    CHECK(c == "Jello");
    c = std::move(alias);
    CHECK(c == "Jello");
}

static void test_empty()
{
    String empty;
    String copy(empty);
    CHECK(copy.empty() && copy == "" && (copy + empty).size() == 0);
    copy += "x";
    CHECK(copy == "x");
    copy.clear();
    CHECK(copy.empty() && std::strlen(copy.c_str()) == 0);
}

static void test_append()
{
    String s("abc");
    for (int i = 0; i < 5; ++i) {
        s += s;  // self append, with and without reallocation
    }
    CHECK(s.size() == 96 && s.substr(93) == "abc" && std::strlen(s.c_str()) == 96);

    String reserved("ab");
    reserved.reserve(10);
    const char* storage = reserved.c_str();
    reserved += reserved;
    CHECK(reserved == "abab" && reserved.c_str() == storage && reserved.capacity() == 10);
    CHECK("1" + String("2") + "3" == "123");
}

static void test_compare_and_search()
{
    CHECK(String("abc") < "abd" && String("ab") < "abc" && String("b") > "abc");
    CHECK(String("a\0b", 3) != "a" && String("a\0b", 3).size() == 3);

    const String s("banana");
    CHECK(s.find("ana") == 1 && s.find("ana", 2) == 3 && s.find("ana", 4) == String::npos);
    CHECK(s.find("") == 0 && s.find("", 6) == 6 && s.find("", 7) == String::npos);
    CHECK(s.substr(2, 3) == "nan" && s.substr(6).empty());
}

static void test_errors()
{
    String s("abc");
    CHECK_THROWS(String(nullptr), std::invalid_argument);
    CHECK_THROWS(s.at(3), std::out_of_range);
    CHECK_THROWS(s.substr(4), std::out_of_range);
}

static void test_streams()
{
    std::istringstream in("  first second");
    String a, b, c("kept");
    in >> a >> b;
    CHECK(a == "first" && b == "second");
    in >> c;
    CHECK(!in && c == "kept");

    std::ostringstream out;
    out << a << '-' << b;
    CHECK(out.str() == "first-second");
}

int main()
{
    test_ownership();
    test_empty();
    test_append();
    test_compare_and_search();
    test_errors();
    test_streams();
    std::cout << checks << " checks, " << failures << " failures\n";
    return failures != 0;
}
