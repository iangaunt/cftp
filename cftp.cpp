#include "random_trees.h"
#include "glauber_dynamics.h"

#include <format>
#include <thread>
#include <fstream>

#include <mpi.h>
#define RUNS 25

int cftp(std::ofstream &file, double lambda, int min_n, int max_n, int step) {
    Graph g;
    std::random_device rd;

    for (int n = min_n; n <= max_n; n += step) {
        std::vector<int> prufer_sequence = create_prufer_sequence(n, 12781358);
        g = prufer_sequence_to_tree(prufer_sequence);
        auto edges = boost::edges(g);
        std::vector<Graph::edge_descriptor> edges_list(edges.first, edges.second);

        long double T_sum = 0;
        for (int i = 0; i < RUNS; i++) {
            T_sum += glauber_cftp(g, rd(), lambda);
        }
        file << n << "," << std::log2(T_sum) << std::endl;
    }

    return 0;
}

void multihread_cftp(int max_n, int num_threads, double lambda) {
    std::ofstream file{std::format("./data/lambda_{}.csv", lambda)};
	std::vector<std::jthread> threads;
    file << "n,T\n";

	for (int i = 0; i < num_threads; i++) {
		threads.emplace_back(
			cftp,
			std::ref(file),
            lambda,
            (i + 1) * 50,
            max_n,
            num_threads * 50
		);
	}
}

int main(int argc, char *argv[]) {
    int max_n = 5000;
    int threads = 64;

	for (double l = 2.0; l < (double) atoi(argv[1]); l += 1.0) {
        multihread_cftp(max_n, threads, l);
    }
	return 0;
}