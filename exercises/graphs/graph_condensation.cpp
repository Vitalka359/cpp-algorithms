#include "judge_io.hpp"

int main() try {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto graph = read_graph(graph_lab::Orientation::directed);
    std::cout << graph_lab::condense(graph).edges.size() << '\n';
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
