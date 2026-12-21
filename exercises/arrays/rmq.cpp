#include "range_input.hpp"
#include "range_tree.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto count = exercises::read_size("array size", 1);
    std::vector<int> values(count);
    for (auto& value : values) {
        value = exercises::read_integer<int>("an array element");
    }
    exercises::RangeTree tree(values, std::numeric_limits<int>::max(),
                             [](int left, int right) { return std::min(left, right); });
    std::string operation;
    while (std::cin >> operation) {
        const bool query = operation == "min";
        if (!query && operation != "set") {
            throw std::invalid_argument("Unknown operation: " + operation + ".");
        }
        const auto first = exercises::read_integer<std::int64_t>("an index");
        const auto last_or_value = exercises::read_integer<int>(
            query ? "a range endpoint" : "an update value");
        exercises::check_range_input(query, first, last_or_value, count);
        const auto offset = static_cast<std::size_t>(first - 1);
        if (query) {
            std::cout << tree.fold(offset, static_cast<std::size_t>(last_or_value)) << '\n';
        } else {
            tree.set(offset, last_or_value);
        }
    }
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
