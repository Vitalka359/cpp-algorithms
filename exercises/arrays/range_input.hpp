#pragma once

#include "../input.hpp"

namespace exercises {

inline void check_range_input(bool query, std::int64_t first, std::int64_t last_or_value,
                              std::size_t count) {
    if (query) {
        if (first < 1 || last_or_value < first || static_cast<std::uint64_t>(last_or_value) > count) {
            throw std::invalid_argument("Invalid range [" + std::to_string(first) + ", " +
                                        std::to_string(last_or_value) +
                                        "]. Expected 1 <= left <= right <= " + std::to_string(count) + ".");
        }
    } else if (first < 1 || static_cast<std::uint64_t>(first) > count) {
        throw std::invalid_argument("Invalid index " + std::to_string(first) +
                                    ". Expected an index in [1, " + std::to_string(count) + "].");
    }
}

}
