#include "SusSelection.hpp"
#include <random>

std::vector<Chromosome> SusSelection::select(
    const Population& population,
    const size_t num_to_select,
    std::mt19937& rng) {

    if (population.size() == 0 || num_to_select == 0) {
        return {};
    }

    const auto& individuals{ population.get_individuals() };
    std::vector<Chromosome> selected;
    selected.reserve(num_to_select);

    double total_fitness{ 0.0 };
    for (const auto& ind : individuals) {
        total_fitness += ind.fitness;
    }

    if (total_fitness <= 0.0) {
        std::uniform_int_distribution<size_t> dist{ 0, individuals.size() - 1 };
        for (size_t i{ 0 }; i < num_to_select; ++i) {
            selected.push_back(individuals[dist(rng)]);
        }
        return selected;
    }

    const double pointer_distance{ total_fitness / static_cast<double>(num_to_select) };

    std::uniform_real_distribution<double> start_dist{ 0.0, pointer_distance };
    const double start_pointer{ start_dist(rng) };

    size_t current_ind_idx{ 0 };
    double accumulated_fitness{ individuals[0].fitness };

    for (size_t i{ 0 }; i < num_to_select; ++i) {
        const double target_pointer{ start_pointer + static_cast<double>(i) * pointer_distance };

        while (accumulated_fitness < target_pointer && current_ind_idx < individuals.size() - 1) {
            ++current_ind_idx;
            accumulated_fitness += individuals[current_ind_idx].fitness;
        }
        selected.push_back(individuals[current_ind_idx]);
    }

    return selected;
}