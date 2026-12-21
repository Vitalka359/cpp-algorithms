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

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count = 0;
    if (!(std::cin >> count) || count == 0) {
        return 1;
    }
    std::vector<std::int64_t> values(count);
    for (std::size_t index = 0; index < count; ++index) {
        std::int64_t value = 0;
        if (!(std::cin >> value)) {
            return 1;
        }
        values[index] = signed_value(index, value);
    }
    exercises::RangeTree tree(values, std::int64_t{0}, std::plus<std::int64_t>{});
    std::size_t operations = 0;
    if (!(std::cin >> operations)) {
        return 1;
    }
    for (std::size_t index = 0; index < operations; ++index) {
        int kind = 0;
        std::int64_t first = 0;
        std::int64_t last_or_value = 0;
        if (!(std::cin >> kind >> first >> last_or_value)) {
            std::cerr << "Expected an operation, an index and a value or range endpoint.\n";
            return 1;
        }
        const bool query = kind == 1;
        const bool valid = query ? exercises::valid_range(first, last_or_value, count)
                                 : exercises::valid_index(first, count);
        if (!valid) {
            return 1;
        }
        const auto offset = static_cast<std::size_t>(first - 1);
        if (query) {
            const auto total = tree.fold(offset, static_cast<std::size_t>(last_or_value));
            std::cout << signed_value(offset, total) << '\n';
        } else {
            tree.set(offset, signed_value(offset, last_or_value));
        }
    }
}
