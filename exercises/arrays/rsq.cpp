#include "range_input.hpp"
#include "range_tree.hpp"

#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

std::int64_t signed_sum(std::uint64_t total) {
    constexpr auto signed_max = static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());
    if (total <= signed_max) {
        return static_cast<std::int64_t>(total);
    }
    if (total == signed_max + 1) {
        return std::numeric_limits<std::int64_t>::min();
    }
    return -static_cast<std::int64_t>(std::uint64_t{0} - total);
}

}

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto count = exercises::read_size("array size", 1);
    std::vector<std::uint64_t> values(count);
    for (auto& value : values) {
        const auto input = exercises::read_integer<std::int64_t>("an array element");
        value = static_cast<std::uint64_t>(input);
    }
    exercises::RangeTree tree(values, std::uint64_t{0}, std::plus<std::uint64_t>{});
    std::string operation;
    while (std::cin >> operation) {
        const bool query = operation == "sum";
        if (!query && operation != "set") {
            throw std::invalid_argument("Unknown operation: " + operation + ".");
        }
        const auto first = exercises::read_integer<std::int64_t>("an index");
        const auto last_or_value = exercises::read_integer<std::int64_t>(
            query ? "a range endpoint" : "an update value");
        exercises::check_range_input(query, first, last_or_value, count);
        const auto offset = static_cast<std::size_t>(first - 1);
        if (query) {
            const auto total = tree.fold(offset, static_cast<std::size_t>(last_or_value));
            std::cout << signed_sum(total) << '\n';
        } else {
            tree.set(offset, static_cast<std::uint64_t>(last_or_value));
        }
    }
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
