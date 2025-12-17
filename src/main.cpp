#include "graph.h"
#include "aco.h"
#include <iostream>
#include <fstream>

int main() {
    std::ifstream in("data/nodes.txt");
    if (!in) {
        std::cout << "nodes.txt not found\n";
        return 1;
    }

    int n;
    in >> n;

    std::vector<Node> nodes(n);
    for (int i = 0; i < n; i++)
        in >> nodes[i].x >> nodes[i].y;

    Graph graph(nodes);

    ACO aco(
        30,
        100,
        5,
        1.0,
        2.0,
        0.5,
        100.0
    );

    aco.run(graph);

    std::cout << "Best Energy Cost: " << aco.best_cost << "\n";
    std::cout << "Best Path: ";
    for (int v : aco.best_path)
        std::cout << v << " ";
    std::cout << "\n";

    return 0;
}