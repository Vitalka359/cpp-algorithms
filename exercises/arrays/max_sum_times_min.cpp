#include "../input.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto count = exercises::read_size("array size", 1);
    std::vector<std::int64_t> values(count);
    std::vector<std::int64_t> prefix(count + 1);
    for (std::size_t index = 0; index < count; ++index) {
        values[index] = exercises::read_integer<std::int64_t>("an array element");
        prefix[index + 1] = prefix[index] + values[index];
    }

    struct Candidate {
        std::size_t start;
        std::int64_t minimum;
    };
    std::vector<Candidate> stack;
    std::int64_t best = 0;
    std::size_t best_first = 1;
    std::size_t best_last = 1;
    for (std::size_t end = 0; end <= count; ++end) {
        const auto value = end < count ? values[end] : std::int64_t{-1};
        auto start = end;
        while (!stack.empty() && stack.back().minimum >= value) {
            const auto candidate = stack.back();
            stack.pop_back();
            start = candidate.start;
            const auto score = candidate.minimum * (prefix[end] - prefix[start]);
            if (score > best) {
                best = score;
                best_first = start + 1;
                best_last = end;
            }
        }
        if (end < count) {
            stack.push_back({start, value});
        }
    }
    std::cout << best << '\n' << best_first << ' ' << best_last << '\n';
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
