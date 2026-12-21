#include "judge_io.hpp"

int main() try {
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
