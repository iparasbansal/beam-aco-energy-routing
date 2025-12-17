#include "aco.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>

static int choose_next(
    int cur,
    const Graph& g,
    const std::vector<std::vector<double>>& pheromone,
    const std::vector<bool>& visited,
    double alpha,
    double beta
) {
    int n = g.n;
    std::vector<double> prob(n, 0.0);
    double sum = 0.0;

    for (int j = 0; j < n; j++) {
        if (!visited[j]) {
            prob[j] = std::pow(pheromone[cur][j], alpha) *
                      std::pow(1.0 / g.energy[cur][j], beta);
            sum += prob[j];
        }
    }

    double r = ((double) rand() / RAND_MAX) * sum;
    double acc = 0.0;

    for (int j = 0; j < n; j++) {
        if (!visited[j]) {
            acc += prob[j];
            if (acc >= r)
                return j;
        }
    }
    return -1;
}

ACO::ACO(int ants, int iterations, int beam_width,
         double alpha, double beta, double rho, double Q)
    : ants(ants), iterations(iterations), beam_width(beam_width),
      alpha(alpha), beta(beta), rho(rho), Q(Q),
      best_cost(1e18) {}

void ACO::run(const Graph& graph) {
    srand(time(0));
    int n = graph.n;

    pheromone.assign(n, std::vector<double>(n, 1.0));

    for (int it = 0; it < iterations; it++) {
        std::vector<std::pair<double, std::vector<int>>> solutions;

        for (int k = 0; k < ants; k++) {
            std::vector<bool> visited(n, false);
            std::vector<int> path;

            int cur = rand() % n;
            visited[cur] = true;
            path.push_back(cur);

            double cost = 0.0;

            for (int step = 1; step < n; step++) {
                int nxt = choose_next(cur, graph, pheromone, visited, alpha, beta);
                if (nxt == -1) break;
                cost += graph.energy[cur][nxt];
                cur = nxt;
                visited[cur] = true;
                path.push_back(cur);
            }

            solutions.push_back({cost, path});

            if (cost < best_cost) {
                best_cost = cost;
                best_path = path;
            }
        }

        std::sort(solutions.begin(), solutions.end(),
                  [](auto& a, auto& b) { return a.first < b.first; });

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                pheromone[i][j] *= (1.0 - rho);

        int keep = std::min(beam_width, (int)solutions.size());

        for (int k = 0; k < keep; k++) {
            auto& p = solutions[k].second;
            double c = solutions[k].first;
            for (int i = 0; i + 1 < p.size(); i++) {
                int a = p[i];
                int b = p[i + 1];
                pheromone[a][b] += Q / c;
                pheromone[b][a] += Q / c;
            }
        }
    }
}