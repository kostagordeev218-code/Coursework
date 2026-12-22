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

bool floyd_warshall(int n, std::vector<std::vector<long long>>& dist) {
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < n; ++j) {
                if (dist[k][j] == INF) continue;
                long long cand = dist[i][k] + dist[k][j];
                if (cand < dist[i][j]) {
                    dist[i][j] = cand;
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        if (dist[i][i] < 0) {
            return false;
        }
    }
    return true;
}

std::vector<std::vector<long long>> build_matrix(int n, const std::vector<Edge>& edges) {
    std::vector<std::vector<long long>> dist(n, std::vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) {
        dist[i][i] = 0;
    }
    for (const auto& e : edges) {
        if (e.w < dist[e.u][e.v]) {
            dist[e.u][e.v] = e.w;
        }
    }
    return dist;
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
        {1, 2, -2},
        {0, 2, 5}
    };
    int sample_n = 3;
    auto sample_dist = build_matrix(sample_n, sample_edges);

    if (floyd_warshall(sample_n, sample_dist)) {
        std::cout << "Sample graph distance matrix:\n";
        for (int i = 0; i < sample_n; ++i) {
            for (int j = 0; j < sample_n; ++j) {
                if (sample_dist[i][j] == INF) {
                    std::cout << "INF ";
                } else {
                    std::cout << sample_dist[i][j] << " ";
                }
            }
            std::cout << "\n";
        }
    } else {
        std::cout << "Negative cycle detected\n";
    }

    std::mt19937_64 rng(42);
    std::vector<int> sizes = {10, 20, 30, 50, 75, 100, 125, 150, 200};

    std::cout << "\nSparse graphs (m = 2n), avg time in us:\n";
    for (int n : sizes) {
        double total_us = 0.0;
        int runs = 100;
        for (int r = 0; r < runs; ++r) {
            auto edges = generate_graph(n, 2 * n, rng);
            auto dist = build_matrix(n, edges);
            auto start = std::chrono::high_resolution_clock::now();
            floyd_warshall(n, dist);
            auto end = std::chrono::high_resolution_clock::now();
            total_us += std::chrono::duration<double, std::micro>(end - start).count();
        }
        std::cout << "n = " << n << ": " << (total_us / runs) << " us\n";
    }

    std::cout << "\nDense graphs (m = n(n-1)/2), avg time in us:\n";
    for (int n : sizes) {
        double total_us = 0.0;
        int runs = 40;
        int m = n * (n - 1) / 2;
        for (int r = 0; r < runs; ++r) {
            auto edges = generate_graph(n, m, rng);
            auto dist = build_matrix(n, edges);
            auto start = std::chrono::high_resolution_clock::now();
            floyd_warshall(n, dist);
            auto end = std::chrono::high_resolution_clock::now();
            total_us += std::chrono::duration<double, std::micro>(end - start).count();
        }
        std::cout << "n = " << n << ": " << (total_us / runs) << " us\n";
    }

    return 0;
}
