#include "range_input.hpp"
#include "range_tree.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count = 0;
    if (!(std::cin >> count) || count == 0) {
        return 1;
    }
    std::vector<int> values(count);
    for (auto& value : values) {
        if (!(std::cin >> value)) {
            return 1;
        }
    }
    exercises::RangeTree tree(values, std::numeric_limits<int>::max(),
                             [](int left, int right) { return std::min(left, right); });
    std::string operation;
    std::int64_t first = 0;
    int last_or_value = 0;
    while (std::cin >> operation) {
        if (!(std::cin >> first >> last_or_value)) {
            std::cerr << "Expected an index and a value or range endpoint.\n";
            return 1;
        }
        const bool query = operation == "min";
        const bool valid = query ? exercises::valid_range(first, last_or_value, count)
                                 : exercises::valid_index(first, count);
        if (!valid) {
            return 1;
        }
        const auto offset = static_cast<std::size_t>(first - 1);
        if (query) {
            std::cout << tree.fold(offset, static_cast<std::size_t>(last_or_value)) << '\n';
        } else {
            tree.set(offset, last_or_value);
        }
    }
}
