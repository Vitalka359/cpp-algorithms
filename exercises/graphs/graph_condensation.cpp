#include "judge_io.hpp"

int main() try {
    const auto graph = read_graph(graph_lab::Orientation::directed);
    std::cout << graph_lab::condense(graph).edges.size() << '\n';
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
