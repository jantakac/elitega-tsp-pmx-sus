#pragma once
#include "Population.hpp"
#include "ISelectionStrategy.hpp"
#include "ICrossoverStrategy.hpp"
#include "IMutationStrategy.hpp"
#include "FitnessEvaluator.hpp"
#include <memory>
#include <random>

struct GaConfig {
    size_t population_size{ 200 };
    double mutation_rate{ 0.05 };
    double crossover_rate{ 0.85 };
    size_t elitism_count{ 10 };
};

class GeneticAlgorithm {
public:
    GeneticAlgorithm(
        const GaConfig& config,
        std::unique_ptr<ISelectionStrategy> selection_strategy,
        std::unique_ptr<ICrossoverStrategy> crossover_strategy,
        std::unique_ptr<IMutationStrategy> mutation_strategy,
        std::unique_ptr<FitnessEvaluator> fitness_evaluator);

    [[nodiscard]] Population initialize(size_t num_villages, std::mt19937& rng) const;
    [[nodiscard]] Population evolve_generation(Population& current_population, std::mt19937& rng) const;

private:
    GaConfig config_;
    std::unique_ptr<ISelectionStrategy> selection_strategy_;
    std::unique_ptr<ICrossoverStrategy> crossover_strategy_;
    std::unique_ptr<IMutationStrategy> mutation_strategy_;
    std::unique_ptr<FitnessEvaluator> fitness_evaluator_;
};