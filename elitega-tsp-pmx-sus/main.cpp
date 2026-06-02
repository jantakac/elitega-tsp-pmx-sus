#include "DataLoader.hpp"
#include "GeneticAlgorithm.hpp"
#include "SusSelection.hpp"
#include "PmxCrossover.hpp"
#include "SwapMutation.hpp"
#include <iostream>
#include <memory>
#include <random>
#include <filesystem>
#include <format>
#include <windows.h>

int main() {
#if defined(_WIN32) || defined(_WIN64)
    SetConsoleOutputCP(CP_UTF8);
#endif
	std::ios_base::sync_with_stdio(false);
    try {
        const std::filesystem::path ids_path{ "S_CZA_0315_0001_J.txt" };
        const std::filesystem::path names_path{ "S_CZA_0315_0001_N.txt" };
        const std::filesystem::path distances_path{ "S_CZA_0315_0002_D.txt" };

        std::cout << "Loading input files...\n";
        auto [villages, distance_matrix] = DataLoader::load_data(ids_path, names_path, distances_path);
        const size_t num_villages{ villages.size() };
        std::cout << std::format("Loaded {} villages successfully.\n", num_villages);

        constexpr GaConfig config{
            .population_size = 300,
            .mutation_rate = 0.05,
            .crossover_rate = 0.85,
            .elitism_count = 10
        };

        constexpr size_t max_generations{ 2000 };
        constexpr size_t stagnation_limit{ 300 };

        std::random_device rd;
        std::mt19937 rng{ rd() };

        auto selection{ std::make_unique<SusSelection>() };
        auto crossover{ std::make_unique<PmxCrossover>() };
        auto mutation{ std::make_unique<SwapMutation>() };
        auto evaluator{ std::make_unique<FitnessEvaluator>(distance_matrix) };

        GeneticAlgorithm ga{
            config,
            std::move(selection),
            std::move(crossover),
            std::move(mutation),
            std::move(evaluator)
        };

        std::cout << "Generating initial population...\n";
        Population population{ ga.initialize(num_villages, rng) };

        Chromosome best_ever{ population.get_best() };
        size_t stagnation_counter{ 0 };

        std::cout << std::format("Initial Best Distance: {}\n\n", best_ever.total_distance);
        std::cout << "Evolution started...\n";

        for (size_t gen{ 1 }; gen <= max_generations; ++gen) {
            population = ga.evolve_generation(population, rng);
            const Chromosome& current_best{ population.get_best() };

            if (current_best.total_distance < best_ever.total_distance) {
                best_ever = current_best;
                stagnation_counter = 0;
                std::cout << std::format("[Gen {}] Optimization: {} units\n", gen, best_ever.total_distance);
            }
            else {
                ++stagnation_counter;
            }

            if (stagnation_counter >= stagnation_limit) {
                std::cout << std::format("\nStagnation threshold of {} generations met. Halting evolution at Gen {}.\n", stagnation_limit, gen);
                break;
            }

            if (gen % 100 == 0) {
                std::cout << std::format("[Gen {}] Baseline best: {}\n", gen, current_best.total_distance);
            }
        }

        std::cout << "\n======================================================\n";
        std::cout << "                  OPTIMIZED TSP TOUR                  \n";
        std::cout << "======================================================\n";
        std::cout << std::format("Optimal Path Total Distance: {} units\n\n", best_ever.total_distance);
        std::cout << "Route Progression:\n";

        for (size_t idx{ 0 }; idx < best_ever.genes.size(); ++idx) {
            const size_t village_idx{ best_ever.genes[idx] };
            const auto& village{ villages[village_idx] };
            std::cout << std::format("  {:03} -> ID: {:04} | Place: {}\n", idx + 1, village.id, village.name);
        }

        const size_t start_village_idx{ best_ever.genes[0] };
        const auto& start_village{ villages[start_village_idx] };
        std::cout << std::format("  Return -> ID: {:04} | Place: {}\n", start_village.id, start_village.name);
        std::cout << "======================================================\n";

    }
    catch (const std::exception& e) {
        std::cerr << std::format("Fatal Execution Error: {}\n", e.what());
        return 1;
    }
    std::cout << "Press Enter to exit...\n";
    std::cin.get();
    return 0;
}