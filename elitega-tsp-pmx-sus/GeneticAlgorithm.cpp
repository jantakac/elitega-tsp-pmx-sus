#include "GeneticAlgorithm.hpp"
#include <numeric>
#include <algorithm>
#include <stdexcept>

GeneticAlgorithm::GeneticAlgorithm(
    const GaConfig& config,
    std::unique_ptr<ISelectionStrategy> selection_strategy,
    std::unique_ptr<ICrossoverStrategy> crossover_strategy,
    std::unique_ptr<IMutationStrategy> mutation_strategy,
    std::unique_ptr<FitnessEvaluator> fitness_evaluator)
    : config_{ config }
	, selection_strategy_{ std::move(selection_strategy) }
	, crossover_strategy_{ std::move(crossover_strategy) }
	, mutation_strategy_{ std::move(mutation_strategy) }
	, fitness_evaluator_{ std::move(fitness_evaluator) } 
{

    if (config_.elitism_count > config_.population_size) {
        throw std::invalid_argument("Elitism count cannot exceed population size.");
    }
    if ((config_.population_size - config_.elitism_count) % 2 != 0) {
        throw std::invalid_argument("Remaining pool (population_size - elitism_count) must be even for crossover pairing.");
    }
}

Population GeneticAlgorithm::initialize(const size_t num_villages, std::mt19937& rng) const
{
    Population population{ config_.population_size };

    std::vector<size_t> base_genes(num_villages);
    std::ranges::iota(base_genes, 0);

    for (size_t i{ 0 }; i < config_.population_size; ++i) {
        std::vector<size_t> genes{ base_genes };
        std::ranges::shuffle(genes, rng);
        population.push_back(Chromosome{ std::move(genes) });
    }

    fitness_evaluator_->evaluate(population);
    population.sort();
    return population;
}

Population GeneticAlgorithm::evolve_generation(Population& current_population, std::mt19937& rng) const
{
    fitness_evaluator_->evaluate(current_population);
    current_population.sort();

    Population next_generation{ config_.population_size };

    const size_t elite_count{ config_.elitism_count };
    for (size_t i{ 0 }; i < elite_count; ++i) {
        next_generation.push_back(current_population[i]);
    }

    const size_t remaining_count{ config_.population_size - elite_count };
    std::vector<Chromosome> parents{ selection_strategy_->select(current_population, remaining_count, rng) };

    std::uniform_real_distribution<double> cross_dist{ 0.0, 1.0 };

    for (size_t i{ 0 }; i < remaining_count; i += 2) {
        Chromosome& p1{ parents[i] };
        Chromosome& p2{ parents[i + 1] };

        if (cross_dist(rng) <= config_.crossover_rate) {
            auto [offspring1, offspring2] = crossover_strategy_->crossover(p1, p2, rng);

            mutation_strategy_->mutate(offspring1, config_.mutation_rate, rng);
            mutation_strategy_->mutate(offspring2, config_.mutation_rate, rng);

            next_generation.push_back(std::move(offspring1));
            next_generation.push_back(std::move(offspring2));
        }
        else {
            mutation_strategy_->mutate(p1, config_.mutation_rate, rng);
            mutation_strategy_->mutate(p2, config_.mutation_rate, rng);

            next_generation.push_back(std::move(p1));
            next_generation.push_back(std::move(p2));
        }
    }

    fitness_evaluator_->evaluate(next_generation);
    next_generation.sort();

    return next_generation;
}
