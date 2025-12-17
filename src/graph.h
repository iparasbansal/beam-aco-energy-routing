#pragma once
#include <vector>

struct Node {
    double x;
    double y;
};

class Graph {
public:
    int n;
    std::vector<Node> nodes;
    std::vector<std::vector<double>> energy;

    Graph(const std::vector<Node>& nodes);
};