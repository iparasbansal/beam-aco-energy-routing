#include "graph.h"
#include <cmath>

static double dist(const Node& a, const Node& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

Graph::Graph(const std::vector<Node>& nodes) : nodes(nodes) {
    n = nodes.size();
    energy.assign(n, std::vector<double>(n, 0.0));

    double mass = 1000.0;
    double f_coeff = 0.03;
    double cd = 0.28;
    double area = 2.5;
    double efficiency = 0.85;
    double v = 10.0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            double d = dist(nodes[i], nodes[j]);
            double t = d / v;
            double ff = mass * 9.8 * f_coeff;
            double fw = (cd * area * v * v) / 2.0;
            energy[i][j] = ((ff + fw) * v * t) / efficiency;
        }
    }
}