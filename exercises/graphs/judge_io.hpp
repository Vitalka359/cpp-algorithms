#pragma once

#include "../input.hpp"
#include "graph_lab/graph.hpp"

#include <iostream>

inline graph_lab::Graph read_graph(graph_lab::Orientation orientation) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const auto vertex_count = exercises::read_size("vertex count");
    const auto edge_count = exercises::read_size("edge count");
    graph_lab::Graph graph(vertex_count, orientation);
    for (std::size_t index = 0; index < edge_count; ++index) {
        const auto from = exercises::read_vertex("an edge source", vertex_count);
        const auto to = exercises::read_vertex("an edge destination", vertex_count);
        graph.add_edge(from, to);
    }
    return graph;
}

inline void print_one_based(const std::vector<std::size_t>& values) {
    const char* separator = "";
    for (const auto value : values) {
        std::cout << separator << value + 1;
        separator = " ";
    }
    std::cout << '\n';
}
