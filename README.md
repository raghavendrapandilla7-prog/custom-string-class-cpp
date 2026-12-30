# Custom String Class in C++

A C++14 string class that manages its own memory. It is a learning project that shows deep
copying, move semantics, operator overloading and exception safety. For production code,
use `std::string`.

```cpp
#include "string.hpp"

mystr::String name("Embedded");
name += " C++";
if (name.find("C++") != mystr::String::npos) {
    std::cout << name.substr(0, 8) << '\n';   // Embedded
}
```

## Features

- Copy and move construction, and copy-and-swap assignment that is safe for self-assignment
- `+`, `+=`, `[]`, all comparison operators, `<<` and `>>`
- `at`, `find`, `substr`, `reserve`, `push_back`, `clear` and `swap`
- Growth by doubling, so repeated appends take amortised constant time per character
- Safe self-append (`s += s`), even when the storage moves
- If an append runs out of memory, the original string is unchanged

`at` and `substr` throw `std::out_of_range`. As with `std::string`, `operator[]` does not check
its index. Constructing from a null pointer throws `std::invalid_argument`.

## Build and test

```sh
make test   # needs g++ or clang++ with C++14
```

The tests run with AddressSanitizer and UndefinedBehaviorSanitizer to catch leaks and
invalid memory access. To use the class, add `include/string.hpp` and `src/string.cpp` to
your build.

## License

[MIT](LICENSE)
