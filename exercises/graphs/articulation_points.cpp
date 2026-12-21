#include "judge_io.hpp"

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto graph = read_graph(graph_lab::Orientation::undirected);
    const auto result = graph_lab::undirected_connectivity(graph);
    std::cout << result.articulation_points.size() << '\n';
    print_one_based(result.articulation_points);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
