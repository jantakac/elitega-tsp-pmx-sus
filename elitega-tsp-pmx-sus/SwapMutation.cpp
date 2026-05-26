#include "SwapMutation.hpp"

void SwapMutation::mutate(Chromosome& chromosome, const double mutation_rate, std::mt19937& rng) {
    if (chromosome.genes.size() < 2) {
        return;
    }

    if (std::uniform_real_distribution<double> prob_dist{ 0.0, 1.0 }; prob_dist(rng) > mutation_rate) {
        return;
    }

    std::uniform_int_distribution<size_t> index_dist{ 0, chromosome.genes.size() - 1 };
    const size_t idx1{ index_dist(rng) };
    size_t idx2{ index_dist(rng) };

    while (idx1 == idx2) {
        idx2 = index_dist(rng);
    }

    std::swap(chromosome.genes[idx1], chromosome.genes[idx2]);
}