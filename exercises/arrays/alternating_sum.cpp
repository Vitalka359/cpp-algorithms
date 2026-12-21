#include "range_input.hpp"
#include "range_tree.hpp"

#include <cstdint>
#include <functional>
#include <iostream>

namespace {

std::int64_t signed_value(std::size_t index, std::int64_t value) {
    return index % 2 == 0 ? value : -value;
}

}

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto count = exercises::read_size("array size", 1);
    std::vector<std::int64_t> values(count);
    for (std::size_t index = 0; index < count; ++index) {
        const auto value = exercises::read_integer<std::int64_t>("an array element");
        values[index] = signed_value(index, value);
    }
    exercises::RangeTree tree(values, std::int64_t{0}, std::plus<std::int64_t>{});
    const auto operations = exercises::read_size("operation count");
    for (std::size_t index = 0; index < operations; ++index) {
        const auto kind = exercises::read_integer<int>("an operation");
        const bool query = kind == 1;
        const auto first = exercises::read_integer<std::int64_t>("an index");
        const auto last_or_value = exercises::read_integer<std::int64_t>(
            query ? "a range endpoint" : "an update value");
        exercises::check_range_input(query, first, last_or_value, count);
        const auto offset = static_cast<std::size_t>(first - 1);
        if (query) {
            const auto total = tree.fold(offset, static_cast<std::size_t>(last_or_value));
            std::cout << signed_value(offset, total) << '\n';
        } else {
            tree.set(offset, signed_value(offset, last_or_value));
        }
    }
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
