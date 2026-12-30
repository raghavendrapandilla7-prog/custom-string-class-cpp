CXX      ?= g++
CXXFLAGS ?= -g -O1
CXXFLAGS += -std=c++14 -Wall -Wextra -Wpedantic -Werror -Iinclude
SANITIZE := -fsanitize=address,undefined -fno-sanitize-recover

.PHONY: test clean
test: build/test_string
	./build/test_string

build/test_string: src/string.cpp tests/test_string.cpp include/string.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SANITIZE) src/string.cpp tests/test_string.cpp -o $@

clean:
	rm -rf build
