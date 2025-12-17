#pragma once
#include "graph.h"
#include <vector>

class ACO {
public:
    int ants;
    int iterations;
    int beam_width;
    double alpha;
    double beta;
    double rho;
    double Q;

    std::vector<std::vector<double>> pheromone;
    std::vector<int> best_path;
    double best_cost;

    ACO(int ants, int iterations, int beam_width,
        double alpha, double beta, double rho, double Q);

    void run(const Graph& graph);
};