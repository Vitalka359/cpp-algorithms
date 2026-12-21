#include "../input.hpp"

#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

namespace {

bool augment(std::size_t left, const std::vector<std::vector<std::size_t>>& adjacency,
             std::vector<std::optional<std::size_t>>& partner, std::vector<bool>& visited) {
    if (visited[left]) {
        return false;
    }
    visited[left] = true;
    for (const auto right : adjacency[left]) {
        if (!partner[right] || augment(*partner[right], adjacency, partner, visited)) {
            partner[right] = left;
            return true;
        }
    }
    return false;
}

}

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto left_count = exercises::read_size("left vertex count");
    const auto right_count = exercises::read_size("right vertex count");
    const auto edges = exercises::read_size("edge count");
    std::vector<std::vector<std::size_t>> adjacency(left_count);
    for (std::size_t index = 0; index < edges; ++index) {
        const auto left = exercises::read_vertex("a left vertex", left_count);
        const auto right = exercises::read_vertex("a right vertex", right_count);
        adjacency[left].push_back(right);
    }

    std::size_t matched = 0;
    std::vector<std::optional<std::size_t>> partner(right_count);
    std::vector<bool> visited(left_count);
    for (std::size_t left = 0; left < left_count; ++left) {
        std::fill(visited.begin(), visited.end(), false);
        if (augment(left, adjacency, partner, visited)) {
            ++matched;
        }
    }
    std::cout << matched << '\n';
    for (std::size_t right = 0; right < right_count; ++right) {
        if (partner[right]) {
            std::cout << *partner[right] + 1 << ' ' << right + 1 << '\n';
        }
    }
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
