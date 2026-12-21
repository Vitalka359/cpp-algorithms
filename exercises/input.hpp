#pragma once

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace exercises {

template<class Integer>
Integer read_integer(const char* field) {
    std::string token;
    if (!(std::cin >> token)) {
        throw std::invalid_argument(std::string("Expected ") + field + ".");
    }
    const auto end = token.data() + token.size();
    const char* first = token.data();
    // from_chars accepts a leading minus but not a plus.
    if (token[0] == '+' && token.size() > 1 && token[1] >= '0' && token[1] <= '9') {
        ++first;
    }
    Integer value{};
    const auto result = std::from_chars(first, end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument(std::string("Expected ") + field + ", got '" + token + "'.");
    }
    return value;
}

inline std::size_t read_size(const char* field, std::size_t minimum = 0) {
    const auto value = read_integer<std::int64_t>(field);
    if (value < 0 || static_cast<std::uint64_t>(value) < minimum ||
        static_cast<std::uint64_t>(value) > std::numeric_limits<std::size_t>::max()) {
        throw std::invalid_argument(std::string("Invalid ") + field + ": " + std::to_string(value) + ".");
    }
    return static_cast<std::size_t>(value);
}

inline std::size_t read_vertex(const char* field, std::size_t count) {
    const auto vertex = read_integer<std::int64_t>(field);
    if (vertex < 1 || static_cast<std::uint64_t>(vertex) > count) {
        throw std::invalid_argument("Invalid vertex " + std::to_string(vertex) +
                                    ". Expected a vertex in [1, " + std::to_string(count) + "].");
    }
    return static_cast<std::size_t>(vertex - 1);
}

}
