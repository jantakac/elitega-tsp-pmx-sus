#include "FitnessEvaluator.hpp"

FitnessEvaluator::FitnessEvaluator(const DistanceMatrix& distance_matrix)
    : distance_matrix_{ distance_matrix } {
}

void FitnessEvaluator::evaluate(Chromosome& chromosome) const {
    if (chromosome.genes.empty()) {
        chromosome.total_distance = 0;
        chromosome.fitness = 0.0;
        return;
    }

    uint32_t total_dist{ 0 };
    const size_t num_genes{ chromosome.genes.size() };

    for (size_t i{ 0 }; i < num_genes - 1; ++i) {
        total_dist += distance_matrix_.get_distance(chromosome.genes[i], chromosome.genes[i + 1]);
    }

    total_dist += distance_matrix_.get_distance(chromosome.genes[num_genes - 1], chromosome.genes[0]);

    chromosome.total_distance = total_dist;

    if (total_dist == 0) {
        chromosome.fitness = 0.0;
    }
    else {
        chromosome.fitness = 1.0 / static_cast<double>(total_dist);
    }
}

void FitnessEvaluator::evaluate(Population& population) const {
    for (auto& chromosome : population.get_individuals()) {
        evaluate(chromosome);
    }
}