#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct Edge {
    int u;
    int v;
    long long w;
};

bool bellman_ford_single(int n, const std::vector<Edge>& edges, int src, std::vector<long long>& dist) {
    dist.assign(n, INF);
    dist[src] = 0;
    for (int iter = 0; iter < n - 1; ++iter) {
        bool updated = false;
        for (const auto& e : edges) {
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) {
            break;
        }
    }
    for (const auto& e : edges) {
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
            return false;
        }
    }
    return true;
}

bool bellman_ford_all_pairs(int n, const std::vector<Edge>& edges, std::vector<std::vector<long long>>& dist_matrix) {
    dist_matrix.assign(n, std::vector<long long>(n, INF));
    for (int src = 0; src < n; ++src) {
        if (!bellman_ford_single(n, edges, src, dist_matrix[src])) {
            return false;
        }
    }
    return true;
}

std::vector<Edge> generate_graph(int n, int m, std::mt19937_64& rng) {
    std::uniform_int_distribution<int> phi_dist(0, 30);
    std::uniform_int_distribution<int> base_dist(1, 20);
    std::uniform_int_distribution<int> vert_dist(0, n - 1);

    std::vector<long long> phi(n);
    for (int i = 0; i < n; ++i) {
        phi[i] = phi_dist(rng);
    }

    std::vector<Edge> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u = vert_dist(rng);
        int v = vert_dist(rng);
        if (u == v) {
            v = (v + 1) % n;
        }
        long long w = base_dist(rng) + phi[u] - phi[v];
        edges.push_back({u, v, w});
    }
    return edges;
}

int main() {
    std::vector<Edge> sample_edges = {
        {0, 1, 4},
        {0, 2, 5},
        {1, 2, -2}
    };
    int sample_n = 3;
    std::vector<long long> sample_dist;

    if (bellman_ford_single(sample_n, sample_edges, 0, sample_dist)) {
        std::cout << "Sample graph distances from vertex 0:\n";
        for (int i = 0; i < sample_n; ++i) {
            if (sample_dist[i] == INF) {
                std::cout << "INF ";
            } else {
                std::cout << sample_dist[i] << " ";
            }
        }
        std::cout << "\n";
    } else {
        std::cout << "Negative cycle detected\n";
    }

    std::mt19937_64 rng(42);
    std::vector<int> sizes = {10, 20, 30, 50, 75, 100, 125, 150, 200};

    std::cout << "\nSparse graphs (m = 2n), avg time in us (single / all pairs):\n";
    for (int n : sizes) {
        double single_us = 0.0;
        double all_us = 0.0;
        int runs = 100;
        for (int r = 0; r < runs; ++r) {
            auto edges = generate_graph(n, 2 * n, rng);
            std::vector<long long> dist;
            std::vector<std::vector<long long>> dist_matrix;

            auto s1 = std::chrono::high_resolution_clock::now();
            bellman_ford_single(n, edges, 0, dist);
            auto e1 = std::chrono::high_resolution_clock::now();
            single_us += std::chrono::duration<double, std::micro>(e1 - s1).count();

            auto s2 = std::chrono::high_resolution_clock::now();
            bellman_ford_all_pairs(n, edges, dist_matrix);
            auto e2 = std::chrono::high_resolution_clock::now();
            all_us += std::chrono::duration<double, std::micro>(e2 - s2).count();
        }
        std::cout << "n = " << n << ": " << (single_us / runs) << " us / " << (all_us / runs) << " us\n";
    }

    std::cout << "\nDense graphs (m = n(n-1)/2), avg time in us (single / all pairs):\n";
    for (int n : sizes) {
        double single_us = 0.0;
        double all_us = 0.0;
        int runs = 40;
        int m = n * (n - 1) / 2;
        for (int r = 0; r < runs; ++r) {
            auto edges = generate_graph(n, m, rng);
            std::vector<long long> dist;
            std::vector<std::vector<long long>> dist_matrix;

            auto s1 = std::chrono::high_resolution_clock::now();
            bellman_ford_single(n, edges, 0, dist);
            auto e1 = std::chrono::high_resolution_clock::now();
            single_us += std::chrono::duration<double, std::micro>(e1 - s1).count();

            auto s2 = std::chrono::high_resolution_clock::now();
            bellman_ford_all_pairs(n, edges, dist_matrix);
            auto e2 = std::chrono::high_resolution_clock::now();
            all_us += std::chrono::duration<double, std::micro>(e2 - s2).count();
        }
        std::cout << "n = " << n << ": " << (single_us / runs) << " us / " << (all_us / runs) << " us\n";
    }

    return 0;
}
