#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>

namespace exercises {

inline bool valid_index(std::int64_t index, std::size_t count) {
    if (index >= 1 && static_cast<std::uint64_t>(index) <= count) {
        return true;
    }
    std::cerr << "Invalid index " << index << ". Expected an index in [1, " << count << "].\n";
    return false;
}

inline bool valid_range(std::int64_t first, std::int64_t last, std::size_t count) {
    if (first >= 1 && first <= last && static_cast<std::uint64_t>(last) <= count) {
        return true;
    }
    std::cerr << "Invalid range [" << first << ", " << last
              << "]. Expected 1 <= left <= right <= " << count << ".\n";
    return false;
}

}
