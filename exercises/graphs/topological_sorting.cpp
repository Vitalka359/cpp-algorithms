#include "judge_io.hpp"

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto graph = read_graph(graph_lab::Orientation::directed);
    const auto order = graph_lab::topological_order(graph);
    if (!order) {
        std::cout << "-1\n";
        return 0;
    }
    print_one_based(*order);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
