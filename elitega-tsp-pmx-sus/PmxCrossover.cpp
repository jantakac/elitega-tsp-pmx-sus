#include "PmxCrossover.hpp"
#include <algorithm>
#include <limits>
#include <vector>

std::pair<Chromosome, Chromosome> PmxCrossover::crossover(
    const Chromosome& parent1,
    const Chromosome& parent2,
    std::mt19937& rng) {

    const size_t n{ parent1.genes.size() };
    if (n < 2) {
        return { parent1, parent2 };
    }

    // Select distinct crossover points
    std::uniform_int_distribution<size_t> dist{ 0, n - 1 };
    size_t cp1{ dist(rng) };
    size_t cp2{ dist(rng) };
    if (cp1 > cp2) {
        std::swap(cp1, cp2);
    }
    else if (cp1 == cp2) {
        if (cp2 < n - 1) {
            ++cp2;
        }
        else {
            --cp1;
        }
    }

    constexpr size_t sentinel{ std::numeric_limits<size_t>::max() };

    auto run_pmx = [cp1, cp2, n, sentinel](const Chromosome& p1, const Chromosome& p2) {
        std::vector<size_t> offspring_genes(n, sentinel);
        std::vector<bool> in_offspring(n, false);

        std::vector<size_t> p2_lookup(n);
        for (size_t i{ 0 }; i < n; ++i) {
            p2_lookup[p2.genes[i]] = i;
        }

        for (size_t i{ cp1 }; i <= cp2; ++i) {
            offspring_genes[i] = p1.genes[i];
            in_offspring[p1.genes[i]] = true;
        }

        for (size_t i{ cp1 }; i <= cp2; ++i) {
            const size_t p2_val{ p2.genes[i] };
            if (!in_offspring[p2_val]) {
                size_t curr_val{ p1.genes[i] };
                size_t target_pos{ p2_lookup[curr_val] };

                while (target_pos >= cp1 && target_pos <= cp2) {
                    curr_val = p1.genes[target_pos];
                    target_pos = p2_lookup[curr_val];
                }

                offspring_genes[target_pos] = p2_val;
                in_offspring[p2_val] = true;
            }
        }

        for (size_t i{ 0 }; i < n; ++i) {
            if (offspring_genes[i] == sentinel) {
                offspring_genes[i] = p2.genes[i];
            }
        }

        return Chromosome{ std::move(offspring_genes) };
        };

    return { run_pmx(parent1, parent2), run_pmx(parent2, parent1) };
}